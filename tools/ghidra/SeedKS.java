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
 }
}
