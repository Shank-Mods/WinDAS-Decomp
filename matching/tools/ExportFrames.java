// Track B (matching prep): export every function's stack frame, Ghidra's prototype guess, and the
// raw data facts (defined data, symbols, references) that tools/data_map.py merges into data_map.csv.
//
// Usage (postScript, on a COPY of ghidra/project, run with -process windas.exe.bak -noanalysis):
//   ExportFrames.java <frames_out_dir> <aux_out_dir> [nodecomp]
// Writes:
//   <frames_out_dir>/<addr>_<name>.txt     one per .text function (thunks included, marked)
//   <frames_out_dir>/frames_summary.csv    one row per function
//   <aux_out_dir>/ghidra_protos.tsv        Ghidra calling convention / purge / params per function
//   <aux_out_dir>/ghidra_data.tsv          defined data items in .rdata/.data
//   <aux_out_dir>/ghidra_syms.tsv          symbols (labels) in .rdata/.data
//   <aux_out_dir>/ghidra_refs.tsv          every reference whose target is in .rdata/.data
//
// Stack offsets: Ghidra's x86 convention, relative to ESP at function entry (0 = return address,
// +4 = first stack argument). For EBP frames (push ebp / mov ebp,esp) EBP = entry ESP - 4, so
// [ebp - X] is Ghidra offset -(X + 4); the files print both.
//@category WinDAS

import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.DataType;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.pcode.*;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.nio.charset.StandardCharsets;
import java.util.*;

public class ExportFrames extends GhidraScript {

    Listing listing;
    FunctionManager fm;
    ReferenceManager rm;

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        File framesDir = new File(args[0]);
        File auxDir = new File(args[1]);
        boolean decomp = !(args.length > 2 && args[2].equals("nodecomp"));
        framesDir.mkdirs();
        auxDir.mkdirs();
        for (File f : framesDir.listFiles()) if (f.getName().endsWith(".txt")) f.delete();

        listing = currentProgram.getListing();
        fm = currentProgram.getFunctionManager();
        rm = currentProgram.getReferenceManager();

        DecompInterface di = null;
        if (decomp) {
            di = new DecompInterface();
            di.setOptions(new DecompileOptions());
            di.toggleCCode(false);
            di.toggleSyntaxTree(true);
            di.setSimplificationStyle("decompile");
            di.openProgram(currentProgram);
        }

        StringBuilder sum = new StringBuilder(
            "addr,name,thunk,ghidra_cc,purge,ghidra_nparams,frame_kind,eh,eh_handler,eh_data,"
            + "sub_esp,push_ecx_alloc,alloca_probe,saved_regs,ghidra_local_size,ghidra_param_size,"
            + "n_stack_vars,n_decomp_stack_locals,ret_imm_values\n");
        StringBuilder protos = new StringBuilder(
            "addr\tname\tcc\tpurge\tvarargs\tret_type\tret_len\tparams\tsignature\n");

        int n = 0;
        for (Function f : fm.getFunctions(true)) {
            if (monitor.isCancelled()) break;
            if (f.isExternal()) continue;
            Address ep = f.getEntryPoint();
            MemoryBlock blk = currentProgram.getMemory().getBlock(ep);
            if (blk == null || !blk.getName().equals(".text")) continue;
            n++;
            String full = f.getName(true);
            String addr = hex(ep);

            Prologue pr = scanPrologue(f);
            String rets = retImms(f);

            // ---- Ghidra prototype
            StringBuilder ps = new StringBuilder();
            for (Parameter p : f.getParameters()) {
                if (ps.length() > 0) ps.append("; ");
                ps.append(p.getOrdinal()).append(":").append(p.getName()).append(":")
                  .append(p.getDataType().getDisplayName()).append(":").append(p.getLength())
                  .append(":").append(p.getVariableStorage().toString());
            }
            DataType rt = f.getReturnType();
            protos.append(addr).append('\t').append(full).append('\t').append(f.getCallingConventionName())
                .append('\t').append(f.getStackPurgeSize()).append('\t').append(f.hasVarArgs())
                .append('\t').append(rt.getDisplayName()).append('\t').append(rt.getLength())
                .append('\t').append(ps).append('\t')
                .append(f.getSignature().getPrototypeString().replace('\t', ' ')).append('\n');

            // ---- frame file
            StackFrame sf = f.getStackFrame();
            StringBuilder t = new StringBuilder();
            t.append("function   ").append(full).append("\n");
            t.append("entry      ").append(addr).append("   body ").append(f.getBody().getNumAddresses())
             .append(" bytes").append(f.isThunk() ? "   THUNK" : "").append("\n");
            t.append("ghidra cc  ").append(f.getCallingConventionName()).append("   purge ")
             .append(f.getStackPurgeSize()).append("   ret imm: ").append(rets.isEmpty() ? "-" : rets).append("\n");
            t.append("signature  ").append(f.getSignature().getPrototypeString()).append("\n");
            t.append("\n[prologue]  (from the instructions at the entry point)\n");
            t.append("frame kind ").append(pr.kind).append("\n");
            t.append("eh         ").append(pr.eh);
            if (!pr.eh.equals("none")) t.append("   handler ").append(pr.ehHandler).append("   data ").append(pr.ehData)
                .append(pr.eh.equals("cxx") ? " (FuncInfo)" : pr.eh.equals("seh") ? " (scopetable)" : "");
            t.append("\n");
            t.append("sub esp    ").append(pr.subEsp < 0 ? "-" : String.format("0x%x (%d)", pr.subEsp, pr.subEsp));
            if (pr.allocaProbe) t.append("   via __alloca_probe");
            if (pr.pushEcxAlloc > 0) t.append("   push ecx x").append(pr.pushEcxAlloc).append(" (4-byte local slots)");
            t.append("\n");
            t.append("saved regs ").append(pr.saved.isEmpty() ? "-" : String.join(" ", pr.saved)).append("  (push order)\n");
            t.append("prologue   ").append(pr.text).append("\n");

            t.append("\n[ghidra stack frame]\n");
            t.append(String.format("frame size 0x%x   local size 0x%x   param size 0x%x   param offset %d   return addr offset %d\n",
                sf.getFrameSize(), sf.getLocalSize(), sf.getParameterSize(), sf.getParameterOffset(),
                sf.getReturnAddressOffset()));

            t.append("\n[parameters]  ordinal  name  type  size  storage\n");
            for (Parameter p : f.getParameters()) {
                t.append(String.format("  %d  %-20s %-24s %3d  %s\n", p.getOrdinal(), p.getName(),
                    p.getDataType().getDisplayName(), p.getLength(), p.getVariableStorage()));
            }
            t.append("\n[stack variables]  ghidra_off  ebp_off  size  type  name   (listing stack frame, exact instruction offsets)\n");
            Variable[] svs = sf.getStackVariables();
            Arrays.sort(svs, (a, b) -> Integer.compare(a.getStackOffset(), b.getStackOffset()));
            for (Variable v : svs) {
                int off = v.getStackOffset();
                String ebp = pr.kind.equals("ebp") ? ebpRel(off + 4) : "";
                t.append(String.format("  %6s  %9s  %4d  %-24s %s%s\n", sgn(off), ebp, v.getLength(),
                    v.getDataType().getDisplayName(), v.getName(),
                    (v instanceof Parameter) ? "  (param)" : ""));
            }

            int nDec = 0;
            if (di != null && !f.isThunk()) {
                StringBuilder d = new StringBuilder();
                try {
                    DecompileResults r = di.decompileFunction(f, 60, monitor);
                    if (r != null && r.decompileCompleted() && r.getHighFunction() != null) {
                        HighFunction hf = r.getHighFunction();
                        List<String[]> rows = new ArrayList<>();
                        Iterator<HighSymbol> it = hf.getLocalSymbolMap().getSymbols();
                        while (it.hasNext()) {
                            HighSymbol hs = it.next();
                            VariableStorage vs = hs.getStorage();
                            if (vs == null || !vs.isStackStorage()) continue;
                            int off = vs.getStackOffset();
                            rows.add(new String[]{String.format("%08d", off + 100000000), sgn(off),
                                pr.kind.equals("ebp") ? ebpRel(off + 4) : "",
                                Integer.toString(hs.getSize()), hs.getDataType().getDisplayName(), hs.getName(),
                                hs.isParameter() ? "  (param)" : ""});
                        }
                        rows.sort(Comparator.comparing(a -> a[0]));
                        for (String[] row : rows) {
                            d.append(String.format("  %6s  %9s  %4s  %-24s %s%s\n", row[1], row[2], row[3], row[4], row[5], row[6]));
                            if (row[6].isEmpty()) nDec++;
                        }
                    } else {
                        d.append("  (decompile failed)\n");
                    }
                } catch (Exception e) {
                    d.append("  (decompile error: ").append(e.getMessage()).append(")\n");
                }
                t.append("\n[decompiler stack symbols]  ghidra_off  ebp_off  size  type  name   (decompiler's view: merged/typed, may differ)\n");
                t.append(d);
            }

            String fname = addr + "_" + full.replaceAll("[^A-Za-z0-9_]", "_") + ".txt";
            write(new File(framesDir, fname), t.toString());

            sum.append(addr).append(',').append(csv(full)).append(',').append(f.isThunk()).append(',')
               .append(f.getCallingConventionName()).append(',').append(f.getStackPurgeSize()).append(',')
               .append(f.getParameterCount()).append(',').append(pr.kind).append(',').append(pr.eh).append(',')
               .append(pr.ehHandler).append(',').append(pr.ehData).append(',')
               .append(pr.subEsp < 0 ? "" : String.format("0x%x", pr.subEsp)).append(',')
               .append(pr.pushEcxAlloc).append(',').append(pr.allocaProbe).append(',')
               .append(String.join(" ", pr.saved)).append(',')
               .append(String.format("0x%x", sf.getLocalSize())).append(',')
               .append(String.format("0x%x", sf.getParameterSize())).append(',')
               .append(svs.length).append(',').append(nDec).append(',').append(rets.replace(',', ' ')).append('\n');
        }
        write(new File(framesDir, "frames_summary.csv"), sum.toString());
        write(new File(auxDir, "ghidra_protos.tsv"), protos.toString());
        if (di != null) di.dispose();

        exportData(auxDir);
        println("EXPORTFRAMES: " + n + " functions");
    }

    // ------------------------------------------------------------------ prologue
    static class Prologue {
        String kind = "esp";
        String eh = "none";
        String ehHandler = "";
        String ehData = "";
        int subEsp = -1;
        int pushEcxAlloc = 0;
        boolean allocaProbe = false;
        List<String> saved = new ArrayList<>();
        String text = "";
    }

    Prologue scanPrologue(Function f) {
        Prologue p = new Prologue();
        if (f.isThunk()) { p.kind = "thunk"; return p; }
        InstructionIterator it = listing.getInstructions(f.getEntryPoint(), true);
        List<Instruction> ins = new ArrayList<>();
        while (it.hasNext() && ins.size() < 24) {
            Instruction i = it.next();
            if (!f.getBody().contains(i.getAddress())) break;
            ins.add(i);
        }
        StringBuilder txt = new StringBuilder();
        int i = 0;
        long pendingEax = Long.MIN_VALUE;
        List<Long> pushImms = new ArrayList<>();
        boolean sawFs = false;
        for (; i < ins.size(); i++) {
            Instruction in = ins.get(i);
            String s = in.toString();
            String m = in.getMnemonicString();
            boolean consumed = true;
            if (i == 0 && s.equals("PUSH EBP") && i + 1 < ins.size() && ins.get(i + 1).toString().equals("MOV EBP,ESP")) {
                p.kind = "ebp";
                txt.append(s).append(" | ").append(ins.get(i + 1)).append(" | ");
                i++;
                continue;
            }
            if (m.equals("PUSH") && in.getNumOperands() == 1 && in.getScalar(0) != null && !sawFs
                    && ((pushImms.isEmpty() && in.getScalar(0).getSignedValue() == -1)
                        || (!pushImms.isEmpty() && pushImms.size() < 3))) {
                pushImms.add(in.getScalar(0).getSignedValue());
            } else if (m.equals("MOV") && s.startsWith("MOV EAX,FS:[0x0]")) {
                sawFs = true;
            } else if (sawFs && s.equals("PUSH EAX") && p.eh.equals("none")) {
                // the push of the previous fs:[0]
                classifyEh(p, pushImms);
            } else if (s.startsWith("MOV dword ptr FS:[0x0],ESP")) {
                // EH registration complete
            } else if (m.equals("SUB") && s.startsWith("SUB ESP,") && in.getScalar(1) != null) {
                p.subEsp = (int) in.getScalar(1).getValue();
            } else if (m.equals("MOV") && s.startsWith("MOV EAX,0x") && in.getScalar(1) != null) {
                pendingEax = in.getScalar(1).getValue();
            } else if (m.equals("CALL") && pendingEax != Long.MIN_VALUE) {
                Address[] fl = in.getFlows();
                String tn = (fl.length > 0 && fm.getFunctionAt(fl[0]) != null) ? fm.getFunctionAt(fl[0]).getName() : "";
                if (tn.contains("alloca") || tn.contains("chkstk") || isAllocaProbe(fl.length > 0 ? fl[0] : null)) {
                    p.subEsp = (int) pendingEax;
                    p.allocaProbe = true;
                    pendingEax = Long.MIN_VALUE;
                } else consumed = false;
            } else if (s.equals("PUSH ECX") && p.saved.isEmpty()) {
                p.pushEcxAlloc++;
            } else if (s.equals("PUSH EBX") || s.equals("PUSH ESI") || s.equals("PUSH EDI") || s.equals("PUSH EBP")) {
                p.saved.add(s.substring(5).toLowerCase());
            } else {
                consumed = false;
            }
            if (!consumed) break;
            txt.append(s).append(" | ");
        }
        if (sawFs && p.eh.equals("none")) classifyEh(p, pushImms);
        // leftover pushed immediates that were not EH (e.g. push of an argument) mean we went too far; ignore
        p.text = txt.length() > 3 ? txt.substring(0, txt.length() - 3) : "";
        return p;
    }

    void classifyEh(Prologue p, List<Long> imms) {
        // C++ EH:  push -1 / push handler        (handler = mov eax,FuncInfo ; jmp __CxxFrameHandler)
        // SEH3:    push -1 / push scopetable / push _except_handler3
        if (imms.size() >= 3 && imms.get(imms.size() - 3) == -1) {
            p.eh = "seh";
            p.ehData = String.format("%08x", imms.get(imms.size() - 2));
            p.ehHandler = String.format("%08x", imms.get(imms.size() - 1));
        } else if (imms.size() >= 2 && imms.get(imms.size() - 2) == -1) {
            p.eh = "cxx";
            long h = imms.get(imms.size() - 1);
            p.ehHandler = String.format("%08x", h);
            Instruction hi = listing.getInstructionAt(toAddr(h));
            if (hi != null && hi.getMnemonicString().equals("MOV") && hi.getScalar(1) != null)
                p.ehData = String.format("%08x", hi.getScalar(1).getValue());
        } else {
            p.eh = "fs0?";
        }
    }

    boolean isAllocaProbe(Address a) {
        if (a == null) return false;
        Instruction i = listing.getInstructionAt(a);
        // VC6 __alloca_probe begins: push ecx / cmp eax,0x1000 / lea ecx,[esp+8]
        if (i == null || !i.toString().equals("PUSH ECX")) return false;
        Instruction j = i.getNext();
        return j != null && j.toString().startsWith("CMP EAX,0x1000");
    }

    String retImms(Function f) {
        TreeSet<String> s = new TreeSet<>();
        InstructionIterator it = listing.getInstructions(f.getBody(), true);
        while (it.hasNext()) {
            Instruction i = it.next();
            if (i.getMnemonicString().equals("RET")) {
                Scalar sc = i.getNumOperands() > 0 ? i.getScalar(0) : null;
                s.add(sc == null ? "0" : Long.toString(sc.getValue()));
            }
        }
        return String.join(",", s);
    }

    // ------------------------------------------------------------------ data
    void exportData(File auxDir) throws IOException {
        AddressSet set = new AddressSet();
        for (MemoryBlock b : currentProgram.getMemory().getBlocks()) {
            if (b.getName().equals(".rdata") || b.getName().equals(".data")) set.add(b.getStart(), b.getEnd());
        }
        StringBuilder d = new StringBuilder("addr\tlen\ttype\tlabel\tvalue\n");
        DataIterator dit = listing.getDefinedData(set, true);
        while (dit.hasNext()) {
            Data x = dit.next();
            String v = x.getDefaultValueRepresentation();
            if (v == null) v = "";
            v = v.replace("\t", "\\t").replace("\n", "\\n").replace("\r", "\\r");
            if (v.length() > 200) v = v.substring(0, 200) + "...";
            Symbol ps = currentProgram.getSymbolTable().getPrimarySymbol(x.getAddress());
            d.append(hex(x.getAddress())).append('\t').append(x.getLength()).append('\t')
             .append(x.getDataType().getDisplayName()).append('\t')
             .append(ps == null ? "" : ps.getName(true)).append('\t').append(v).append('\n');
        }
        write(new File(auxDir, "ghidra_data.tsv"), d.toString());

        StringBuilder s = new StringBuilder("addr\tname\tsource\tprimary\n");
        SymbolIterator sit = currentProgram.getSymbolTable().getSymbolIterator(set.getMinAddress(), true);
        while (sit.hasNext()) {
            Symbol y = sit.next();
            if (!set.contains(y.getAddress())) { if (y.getAddress().compareTo(set.getMaxAddress()) > 0) break; continue; }
            s.append(hex(y.getAddress())).append('\t').append(y.getName(true)).append('\t')
             .append(y.getSource()).append('\t').append(y.isPrimary()).append('\n');
        }
        write(new File(auxDir, "ghidra_syms.tsv"), s.toString());

        StringBuilder r = new StringBuilder("to\tfrom\tfrom_func\ttype\n");
        AddressIterator ai = rm.getReferenceDestinationIterator(set, true);
        while (ai.hasNext()) {
            Address to = ai.next();
            for (Reference ref : rm.getReferencesTo(to)) {
                Address from = ref.getFromAddress();
                Function cf = fm.getFunctionContaining(from);
                r.append(hex(to)).append('\t').append(from.isMemoryAddress() ? hex(from) : from.toString()).append('\t')
                 .append(cf == null ? "" : hex(cf.getEntryPoint()) + " " + cf.getName(true)).append('\t')
                 .append(ref.getReferenceType()).append('\n');
            }
        }
        write(new File(auxDir, "ghidra_refs.tsv"), r.toString());
    }

    // ------------------------------------------------------------------ util
    static String hex(Address a) { return String.format("%08x", a.getOffset()); }
    static String sgn(int v) { return v < 0 ? String.format("-0x%x", -v) : String.format("0x%x", v); }
    static String ebpRel(int v) { return v < 0 ? String.format("ebp-0x%x", -v) : String.format("ebp+0x%x", v); }
    static String csv(String s) { return s.contains(",") || s.contains("\"") ? "\"" + s.replace("\"", "\"\"") + "\"" : s; }

    void write(File f, String s) throws IOException {
        try (Writer w = new OutputStreamWriter(new FileOutputStream(f), StandardCharsets.UTF_8)) { w.write(s); }
    }
}
