// Set up memory, RAM contents, parameter labels and vector functions. Args: work directory, base address.
// @category KS
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import com.google.gson.*;
import java.io.*; import java.math.BigInteger; import java.nio.file.*;
public class ImportKS extends GhidraScript {
 public void run() throws Exception {
  Path w=Path.of(getScriptArgs()[0]); Memory mem=currentProgram.getMemory(); long B=Long.decode(getScriptArgs()[1]); Address base=toAddr(B);
  MemoryBlock fl=mem.getBlock(base); fl.setName("APP"); fl.setRead(true); fl.setWrite(false); fl.setExecute(true);
  byte[] ram=Files.readAllBytes(w.resolve("ram.bin"));
  mem.createInitializedBlock("RAM",toAddr(0x20000000L),new ByteArrayInputStream(ram),ram.length,monitor,false).setWrite(true);
  long[][] io={{0x40000000L,0x30000},{0x42000000L,0x600000},{0xe000e000L,0x2000}}; int k=0;
  for(long[] r:io){MemoryBlock m=mem.createUninitializedBlock("IO"+(k++),toAddr(r[0]),r[1],false);m.setWrite(true);m.setVolatile(true);}
  if(B>0x08000000L)mem.createUninitializedBlock("BOOT",toAddr(0x08000000L),B-0x08000000L,false).setWrite(false);
  currentProgram.getProgramContext().setValue(currentProgram.getRegister("TMode"),base,fl.getEnd(),BigInteger.ONE);
  for(JsonElement e:JsonParser.parseString(Files.readString(w.resolve("params.json"))).getAsJsonArray()){
   JsonObject r=e.getAsJsonObject(); Address a=toAddr(Long.decode(r.get("address").getAsString()));
   if(getSymbolAt(a)==null) createLabel(a,"p_"+r.get("name").getAsString().replaceAll("[^A-Za-z0-9_]","_"),true);
   int wd=r.get("width").getAsInt(); DataType t=wd==1?SignedByteDataType.dataType:wd==2?ShortDataType.dataType:wd==4?IntegerDataType.dataType:null;
   if(t!=null&&getDataAt(a)==null)try{createData(a,t);}catch(Exception x){}
  }
  fixSwitches(mem,fl);
  for(int n=0;n<(B<=0x08003000L?48:76);n++){long v=Integer.toUnsignedLong(mem.getInt(base.add(n*4)));createData(base.add(n*4),DWordDataType.dataType);
   if(n>0&&(v&1)!=0&&v>=B&&v<=fl.getEnd().getOffset())mk(v&~1L,n==1?"Reset":"vec"+(n-16)+"_");}
  // function pointers held in RAM or flash that point at a push instruction
  Path s=w.resolve("symbols.json");
  if(Files.exists(s))for(var e:JsonParser.parseString(Files.readString(s)).getAsJsonObject().entrySet()){
   Address a=toAddr(Long.decode(e.getKey())); String nm=e.getValue().getAsString();
   if(a.getOffset()<0x20000000L){mk(a.getOffset(),null);var f=getFunctionAt(a);if(f!=null)f.setName(nm,SourceType.USER_DEFINED);}
   else createLabel(a,nm,true,SourceType.USER_DEFINED);
  }
 }
 void mk(long v,String pre)throws Exception{Address a=toAddr(v);if(getInstructionAt(a)==null)disassemble(a);if(getFunctionAt(a)==null)createFunction(a,pre==null?null:pre+(pre.equals("Reset")?"":a.toString()));}
 // Cortex-M0 builds call a helper that reads a case table placed right after the call. In this analysis copy only,
 // turn each such call into the equivalent "tbb [pc,r3]" instruction, which Ghidra understands. SeedKS adds the case targets.
 void fixSwitches(Memory m,MemoryBlock f)throws Exception{
  byte[] h={0x30,(byte)0xb4,0x74,0x46,0x64,0x1e,0x25,0x78,0x64,0x1c,(byte)0xab,0x42,0x04,(byte)0xd3,0x63,0x5d,0x5b,0x00,(byte)0xe3,0x18,0x30,(byte)0xbc,0x18,0x47};
  Address t=m.findBytes(f.getStart(),h,null,true,monitor); if(t==null)return; int c=0;
  StringBuilder o=new StringBuilder();
  for(Address a=f.getStart();a.compareTo(f.getEnd().subtract(6))<0;a=a.add(2)){
   int x=m.getShort(a)&0xffff,y=m.getShort(a.add(2))&0xffff; if((x&0xf800)!=0xf000||(y&0xd000)!=0xd000)continue;
   int S=x>>10&1,i1=1-((y>>13&1)^S),i2=1-((y>>11&1)^S); long v=(long)S<<24|(long)i1<<23|(long)i2<<22|(long)(x&0x3ff)<<12|(long)(y&0x7ff)<<1; if(S==1)v-=1L<<25;
   if(a.getOffset()+4+v!=t.getOffset())continue;
   Address L=a.add(4); int n=m.getByte(L)&0xff; byte[] q=new byte[n+1]; m.getBytes(L.add(1),q);
   o.append(a); for(byte z:q)o.append(' ').append(L.add(2*(z&0xff))); o.append('\n');
   m.setBytes(a,new byte[]{(byte)0xdf,(byte)0xe8,0x03,(byte)0xf0}); m.setBytes(L,q); m.setByte(L.add(n+1),(byte)0); c++;
   createData(L,new ArrayDataType(ByteDataType.dataType,n+2,1));
  }
  Files.writeString(Path.of(getScriptArgs()[0]).resolve("switches.txt"),o.toString()); println("switch tables "+c);
 }
}
