// Seeds function starts (and optional names) into a Morrowind.exe Ghidra
// program, re-runs analysis, then exports every function's entry, size and
// name as TSV.
//
// Arguments: <seeds.tsv> <out.tsv>
//   seeds.tsv: one function per line, "0xADDRESS" or "0xADDRESS<TAB>name"
//   out.tsv:   "0xADDRESS<TAB>size<TAB>name" for every function in the program
//
// Used by tools/ghidra_import.sh. The Ghidra project holds a copy of the game
// binary, so keep it outside the repository.
//
// @category MorrowindDecomp
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;

import java.io.FileWriter;
import java.io.PrintWriter;
import java.nio.file.Files;
import java.nio.file.Paths;

public class MwSeedAndExport extends GhidraScript {

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            printerr("usage: MwSeedAndExport <seeds.tsv> <out.tsv>");
            return;
        }
        int created = 0, named = 0, failed = 0;
        for (String raw : Files.readAllLines(Paths.get(args[0]))) {
            String line = raw.trim();
            if (line.isEmpty() || line.startsWith("#")) {
                continue;
            }
            String[] f = line.split("\t");
            Address a = toAddr(Long.decode(f[0]));
            Function fn = getFunctionAt(a);
            if (fn == null) {
                disassemble(a);
                fn = createFunction(a, null);
                if (fn == null) {
                    failed++;
                    continue;
                }
                created++;
            }
            if (f.length > 1 && !f[1].isEmpty()) {
                try {
                    fn.setName(f[1], SourceType.IMPORTED);
                    named++;
                }
                catch (Exception e) {
                    printerr("could not name " + f[0] + " " + f[1] + ": " + e.getMessage());
                }
            }
        }
        println("seeded: created " + created + ", named " + named + ", failed " + failed);
        analyzeChanges(currentProgram);

        int n = 0;
        try (PrintWriter w = new PrintWriter(new FileWriter(args[1]))) {
            for (Function fn : currentProgram.getFunctionManager().getFunctions(true)) {
                if (fn.isExternal()) {
                    continue;
                }
                w.printf("0x%08x\t%d\t%s%n", fn.getEntryPoint().getOffset(),
                    fn.getBody().getNumAddresses(), fn.getName());
                n++;
            }
        }
        println("exported " + n + " functions to " + args[1]);
    }
}
