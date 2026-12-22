// Delink windas.exe into relocatable COFF objects with the ghidra-delinker-extension
// (github.com/boricj/ghidra-delinker-extension, v0.9.3 for Ghidra 12.2).
//
// Usage (postScript, on a COPY of ghidra/project, opened with -process):
//   DelinkWindas.java <outDir> <listFile> [all|none]
// listFile lines:  <hexaddr>\t<outname>            -> one .obj per function
//              or  @<objname>\t<hexaddr|start-end>,...  -> one .obj per group (e.g. a translation unit);
//                  start-end (end exclusive) adds a raw range, e.g. a function plus its jump tables
// Writes <outDir>/relocs.tsv (every synthesized relocation in .text/.rdata/.data) and
// <outDir>/obj/<outname>.obj.
//@category WinDAS

import ghidra.app.plugin.core.analysis.AutoAnalysisManager;
import ghidra.app.script.GhidraScript;
import ghidra.app.services.Analyzer;
import ghidra.app.util.Option;
import ghidra.app.util.SymbolPreference;
import ghidra.app.util.exporter.Exporter;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.relocobj.Relocation;
import ghidra.program.model.relocobj.RelocationTable;
import ghidra.program.model.symbol.*;
import ghidra.util.classfinder.ClassSearcher;
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class DelinkWindas extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] a = getScriptArgs();
        File out = new File(a[0]);
        File objDir = new File(out, "obj");
        objDir.mkdirs();
        List<String> lines = Files.readAllLines(Paths.get(a[1]));
        boolean synth = a.length < 3 || !a[2].equals("none");

        AddressSet all = new AddressSet();
        for (String bn : new String[] {".text", ".rdata", ".data"}) {
            MemoryBlock b = currentProgram.getMemory().getBlock(bn);
            if (b != null) all.add(b.getStart(), b.getEnd());
        }
        if (synth) {
            AutoAnalysisManager aam = AutoAnalysisManager.getAnalysisManager(currentProgram);
            Analyzer an = aam.getAnalyzer("Relocation table synthesizer");
            if (an == null) { println("DELINK: analyzer not found (extension not loaded?)"); return; }
            long t0 = System.currentTimeMillis();
            aam.scheduleOneTimeAnalysis(an, all);
            aam.waitForAnalysis(null, monitor);
            println("DELINK: synthesizer done in " + (System.currentTimeMillis() - t0) / 1000 + " s");
        }

        // Overloaded MFC42 imports share one demangled name (e.g. CString::CString x6), which the
        // COFF exporter rejects as duplicate symbols. Make them unique with the import ordinal.
        ExternalManager xm = currentProgram.getExternalManager();
        Map<String, List<ExternalLocation>> byName = new HashMap<>();
        SymbolIterator xs = currentProgram.getSymbolTable().getExternalSymbols();
        while (xs.hasNext()) {
            Symbol sym = xs.next();
            ExternalLocation xl = xm.getExternalLocation(sym);
            if (xl != null) byName.computeIfAbsent(sym.getName(true), k -> new ArrayList<>()).add(xl);
        }
        int renamed = 0;
        for (List<ExternalLocation> l : byName.values()) {
            if (l.size() < 2) continue;
            for (ExternalLocation xl : l) {
                String orig = xl.getOriginalImportedName();
                String tag = orig != null ? orig.replace("Ordinal_", "ord") : Integer.toString(renamed);
                xl.getSymbol().setName(xl.getSymbol().getName() + "_" + tag, SourceType.USER_DEFINED);
                renamed++;
            }
        }
        println("DELINK: renamed " + renamed + " overloaded imports");
        // Same for program functions sharing one name (e.g. two CEcsPort::CEcsPort overloads): add _<addr>.
        Map<String, List<Function>> fnByName = new HashMap<>();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true))
            fnByName.computeIfAbsent(f.getSymbol().getName(true), k -> new ArrayList<>()).add(f);
        int frenamed = 0;
        for (List<Function> l : fnByName.values()) {
            if (l.size() < 2) continue;
            for (Function f : l) {
                if (f.isThunk()) continue;
                f.getSymbol().setName(f.getName() + "_" + f.getEntryPoint(), SourceType.USER_DEFINED);
                frenamed++;
            }
        }
        println("DELINK: renamed " + frenamed + " same-name functions (suffix _<addr>)");
        if (a.length > 3) {
            SymbolIterator si = currentProgram.getSymbolTable().getAllSymbols(true);
            while (si.hasNext()) {
                Symbol s = si.next();
                if (s.getName(true).contains(a[3]))
                    println("DELINK-DBG: " + s.getName(true) + " | " + s.getSymbolType() + " | " + s.getAddress() + " | ext=" + s.isExternal() + " | src=" + s.getSource());
            }
        }

        RelocationTable rt = RelocationTable.get(currentProgram);
        try (PrintWriter pw = new PrintWriter(new FileWriter(new File(out, "relocs.tsv")))) {
            pw.println("addr\tkind\twidth\ttarget\taddend\ttarget_symbol");
            Iterator<Relocation> it = rt.getRelocations(all);
            int n = 0;
            while (it.hasNext()) {
                Relocation r = it.next();
                Address t = r.getTarget();
                Symbol s = t == null ? null : currentProgram.getSymbolTable().getPrimarySymbol(t);
                pw.println(r.getAddress() + "\t" + r.getClass().getSimpleName().replace("Relocation", "") + "\t" +
                    r.getWidth() + "\t" + t + "\t" + r.getAddend() + "\t" + (s == null ? "" : s.getName(true)));
                n++;
            }
            println("DELINK: relocs " + n);
        }

        Exporter ex = null;
        for (Exporter e : ClassSearcher.getInstances(Exporter.class))
            if (e.getName().equals("COFF relocatable object")) ex = e;
        if (ex == null) { println("DELINK: COFF exporter not found"); return; }
        List<Option> opts = new ArrayList<>(ex.getOptions(() -> currentProgram));
        // MSVC-mangled names: avoids duplicate demangled names for overloaded MFC42 imports
        // (e.g. two CString::CString ordinals) and gives objdiff/link-compatible symbol names.
        for (Option o : opts)
            if (o.getName().contains("Symbol name preference")) o.setValue(SymbolPreference.MSVC);
        ex.setOptions(opts);

        FunctionManager fm = currentProgram.getFunctionManager();
        AddressFactory af = currentProgram.getAddressFactory();
        int ok = 0, fail = 0;
        for (String line : lines) {
            line = line.trim();
            if (line.isEmpty() || line.startsWith("#")) continue;
            String[] p = line.split("\t");
            AddressSet set = new AddressSet();
            String name;
            if (p[0].startsWith("@")) {
                name = p[0].substring(1);
                for (String h : p[1].split(",")) {
                    h = h.trim();
                    if (h.contains("-")) {  // explicit range start-end (end exclusive): body + jump tables
                        String[] r = h.split("-");
                        set.add(af.getAddress(r[0]), af.getAddress(r[1]).subtract(1));
                        continue;
                    }
                    Function f = fm.getFunctionAt(af.getAddress(h));
                    if (f != null) set.add(f.getBody());
                }
            } else {
                name = p[1];
                Function f = fm.getFunctionAt(af.getAddress(p[0]));
                if (f == null) { println("DELINK: no function at " + p[0]); fail++; continue; }
                set.add(f.getBody());
            }
            if (monitor.isCancelled()) break;
            try {
                if (ex.export(new File(objDir, name + ".obj"), currentProgram, set, monitor)) ok++;
                else { fail++; println("DELINK: export returned false " + name + ": " + ex.getMessageLog().toString().replace("\n", " | ")); }
            } catch (Exception e) {
                fail++;
                println("DELINK: export failed " + name + ": " + e);
            }
        }
        println("DELINK: exported " + ok + " objects, " + fail + " failures");
    }
}
