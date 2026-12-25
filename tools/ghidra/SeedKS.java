// After analysis: turn stored Thumb pointers to undiscovered push{..lr} code into functions, then re-analyse.
// @category KS
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
public class SeedKS extends GhidraScript {
 public void run() throws Exception {
  Memory m=currentProgram.getMemory(); MemoryBlock f=m.getBlock("APP"); int c=0;
  for(MemoryBlock b:new MemoryBlock[]{f,m.getBlock("RAM")}) for(Address a=b.getStart();a.compareTo(b.getEnd().subtract(4))<0;a=a.add(4)){
   if(getInstructionContaining(a)!=null)continue;
   long v=Integer.toUnsignedLong(m.getInt(a)); if((v&1)==0||v<f.getStart().getOffset()+0x130||v>f.getEnd().getOffset())continue;
   Address t=toAddr(v&~1L); if(getInstructionContaining(t)!=null||getFunctionAt(t)!=null)continue;
   int h=m.getShort(t)&0xffff; if((h&0xff00)!=0xb500&&h!=0xe92d)continue;
   if(disassemble(t)&&createFunction(t,null)!=null)c++;
  }
  println("seeded "+c); analyzeChanges(currentProgram);
  fixTables(m);
  java.nio.file.Path sw=getScriptArgs().length>0?java.nio.file.Path.of(getScriptArgs()[0]).resolve("switches.txt"):null;
  if(sw==null||!java.nio.file.Files.exists(sw))return;
  java.util.List<String> L=java.nio.file.Files.readAllLines(sw);
  for(int pass=0;pass<4;pass++){ // tables can be nested, so new code may uncover more
   for(String l:L){ String[] w=l.split(" "); Address a=toAddr(w[0]); var i=getInstructionAt(a); if(i==null)continue;
    java.util.ArrayList<Address> t=new java.util.ArrayList<>();
    for(int k=1;k<w.length;k++){Address x=toAddr(w[k]);t.add(x);if(getInstructionAt(x)==null)disassemble(x);i.addOperandReference(0,x,ghidra.program.model.symbol.RefType.COMPUTED_JUMP,ghidra.program.model.symbol.SourceType.USER_DEFINED);}
    var fn=getFunctionContaining(a); if(fn==null)continue;
    ghidra.app.cmd.function.CreateFunctionCmd.fixupFunctionBody(currentProgram,fn,monitor);
    new ghidra.program.model.pcode.JumpTable(a,t,true,0).writeOverride(fn);
   }
   analyzeChanges(currentProgram);
  }
 }
 // Chained "cmp rN,#n; bcs; tbb [pc,rN]" tables can be misread, which cuts the function short. For functions that did not
 // decompile cleanly, read the targets from the table itself. Everything else is left to Ghidra.
 void fixTables(Memory m)throws Exception{
  var d=new ghidra.app.decompiler.DecompInterface(); var o=new ghidra.app.decompiler.DecompileOptions(); int c=0;
  o.grabFromProgram(currentProgram); o.setRespectReadOnly(true); d.setOptions(o); d.openProgram(currentProgram); // same settings as ExportKS
  for(var fn:currentProgram.getFunctionManager().getFunctions(true)){
   var tables=new java.util.ArrayList<ghidra.program.model.listing.Instruction>();
   for(var i:currentProgram.getListing().getInstructions(fn.getBody(),true))if(i.getMnemonicString().matches("tb[bh]"))tables.add(i);
   if(tables.isEmpty())continue;
   var q=d.decompileFunction(fn,30,monitor);
   if(q.decompileCompleted()&&!q.getDecompiledFunction().getC().matches("(?s).*(halt_baddata|Could not recover jumptable).*"))continue;
   for(var i:tables){
    var b=i.getPrevious(); var k=b==null?null:b.getPrevious(); if(k==null||!k.getMnemonicString().startsWith("cmp"))continue;
    String j=b.getMnemonicString(); var n=k.getScalar(1); var r=k.getRegister(0);
    if(n==null||r==null||!i.toString().contains(","+r.getName())||!j.matches("(bcs|bhi)(\\.w)?"))continue;
    int cnt=(int)n.getUnsignedValue()+(j.startsWith("bhi")?1:0); boolean h=i.getMnemonicString().equals("tbh"); Address base=i.getAddress().add(4);
    var t=new java.util.ArrayList<Address>();
    for(int x=0;x<cnt;x++){int v=h?m.getShort(base.add(2*x))&0xffff:m.getByte(base.add(x))&0xff; t.add(base.add(2L*v));}
    i.setFlowOverride(ghidra.program.model.listing.FlowOverride.NONE);
    for(var z:i.getReferencesFrom())if(z.getReferenceType().isJump())currentProgram.getReferenceManager().delete(z);
    for(Address x:t){if(getInstructionAt(x)==null)disassemble(x);i.addOperandReference(0,x,ghidra.program.model.symbol.RefType.COMPUTED_JUMP,ghidra.program.model.symbol.SourceType.USER_DEFINED);}
    ghidra.app.cmd.function.CreateFunctionCmd.fixupFunctionBody(currentProgram,fn,monitor);
    new ghidra.program.model.pcode.JumpTable(i.getAddress(),t,true,0).writeOverride(fn); c++;
   }
  }
  d.dispose(); println("jump tables corrected "+c); if(c>0)analyzeChanges(currentProgram);
 }
}
