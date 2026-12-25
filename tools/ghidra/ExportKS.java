// Write automatic decompilation, listing and call/data cross-references. Args: output directory.
// @category KS
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*; import java.nio.file.*;
public class ExportKS extends GhidraScript {
 public void run() throws Exception {
  Path o=Path.of(getScriptArgs()[0]); DecompInterface d=new DecompInterface(); DecompileOptions q0=new DecompileOptions(); q0.grabFromProgram(currentProgram); q0.setRespectReadOnly(true); q0.setMaxWidth(150); d.setOptions(q0); d.openProgram(currentProgram); int ok=0,bad=0,cut=0;
  try(PrintWriter c=new PrintWriter(o.resolve("decompiled.c").toFile());PrintWriter l=new PrintWriter(o.resolve("listing.asm").toFile());PrintWriter x=new PrintWriter(o.resolve("functions.tsv").toFile());PrintWriter r=new PrintWriter(o.resolve("ramrefs.tsv").toFile())){
   c.println("/* Automatic Ghidra output, not original source. Types, names and control flow may be wrong. */");
   for(Function f:currentProgram.getFunctionManager().getFunctions(true)){
    var q=d.decompileFunction(f,30,monitor); c.println("\n/* ==== "+f.getEntryPoint()+" "+f.getName()+" ==== */");
    if(q.decompileCompleted()){String t=q.getDecompiledFunction().getC();c.println(t);ok++;if(t.contains("halt_baddata")){cut++;println("cut short: "+f.getEntryPoint());}}else{c.println("/* failed */");bad++;}
    StringBuilder a=new StringBuilder(),b=new StringBuilder(); for(Function g:f.getCallingFunctions(monitor))a.append(g.getName()).append(' '); for(Function g:f.getCalledFunctions(monitor))b.append(g.getName()).append(' ');
    x.println(f.getEntryPoint()+"\t"+f.getName()+"\t"+f.getBody().getNumAddresses()+"\t"+a+"\t"+b);
   }
   for(Instruction i:currentProgram.getListing().getInstructions(true)){l.println(i.getAddress()+"  "+i);
    for(Reference z:i.getReferencesFrom()){long t=z.getToAddress().getOffset(); if(t>=0x20000000L&&t<0x20020000L||t>=0x40000000L&&t<0x60000000L){Function f=getFunctionContaining(i.getAddress());r.println(z.getToAddress()+"\t"+z.getReferenceType()+"\t"+i.getAddress()+"\t"+(f==null?"-":f.getName()));}}}
  }
  println("exported "+ok+" failed "+bad+" cut short "+cut);
 }
}
