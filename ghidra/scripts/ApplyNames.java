// Apply ghidra/names.tsv (generated from NAMES.md by tools/resolve_names.py).
// Each line: hexaddr <TAB> Name or Class::Method <TAB> confidence
// Functions are renamed (and placed in a class namespace); other addresses get a primary label.
// Confidence goes into a plate comment so readers of decomp/raw see it.
// Usage (postScript, before ExportAll): ApplyNames.java <repo_root>
//@category WinDAS

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;

public class ApplyNames extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        Path tsv = Paths.get(args.length > 0 ? args[0] : ".", "ghidra", "names.tsv");
        SymbolTable st = currentProgram.getSymbolTable();
        FunctionManager fm = currentProgram.getFunctionManager();
        Listing listing = currentProgram.getListing();
        int fn = 0, lbl = 0, bad = 0;
        for (String line : Files.readAllLines(tsv, StandardCharsets.UTF_8)) {
            if (line.isBlank()) continue;
            String[] p = line.split("\t");
            Address a = toAddr(Long.parseLong(p[0], 16));
            String full = p[1];
            String conf = p.length > 2 ? p[2] : "?";
            Namespace ns = currentProgram.getGlobalNamespace();
            String name = full;
            int i = full.lastIndexOf("::");
            if (i > 0) {
                String cls = full.substring(0, i);
                name = full.substring(i + 2);
                Namespace parent = currentProgram.getGlobalNamespace();
                for (String part : cls.split("::")) {
                    Namespace ex = st.getNamespace(part, parent);
                    parent = (ex != null) ? ex : st.createClass(parent, part, SourceType.USER_DEFINED);
                }
                ns = parent;
            }
            try {
                Function f = fm.getFunctionAt(a);
                if (f != null) {
                    f.setParentNamespace(ns);
                    f.setName(name, SourceType.USER_DEFINED);
                    fn++;
                } else {
                    Symbol s = st.createLabel(a, name, ns, SourceType.USER_DEFINED);
                    s.setPrimary();
                    lbl++;
                }
                String plate = "NAMES.md: " + full + "  [" + conf + "]";
                listing.setComment(a, CodeUnit.PLATE_COMMENT, plate);
            } catch (Exception e) {
                bad++;
                println("ApplyNames: failed " + p[0] + " " + full + ": " + e.getMessage());
            }
        }
        println(String.format("APPLYNAMES: %d functions, %d labels, %d failed", fn, lbl, bad));
    }
}
