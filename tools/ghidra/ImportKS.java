// Set up memory, RAM contents, parameter labels and vector functions. Args: work directory.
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
  Path w=Path.of(getScriptArgs()[0]); Memory mem=currentProgram.getMemory(); Address base=toAddr(0x08008000L);
  MemoryBlock fl=mem.getBlock(base); fl.setName("APP"); fl.setRead(true); fl.setWrite(false); fl.setExecute(true);
  byte[] ram=Files.readAllBytes(w.resolve("ram.bin"));
  mem.createInitializedBlock("RAM",toAddr(0x20000000L),new ByteArrayInputStream(ram),ram.length,monitor,false).setWrite(true);
  long[][] io={{0x40000000L,0x30000},{0x42000000L,0x600000},{0xe000e000L,0x2000}}; int k=0;
  for(long[] r:io){MemoryBlock m=mem.createUninitializedBlock("IO"+(k++),toAddr(r[0]),r[1],false);m.setWrite(true);m.setVolatile(true);}
  mem.createUninitializedBlock("BOOT",toAddr(0x08000000L),0x8000,false).setWrite(false);
  currentProgram.getProgramContext().setValue(currentProgram.getRegister("TMode"),base,fl.getEnd(),BigInteger.ONE);
  for(JsonElement e:JsonParser.parseString(Files.readString(w.resolve("params.json"))).getAsJsonArray()){
   JsonObject r=e.getAsJsonObject(); Address a=toAddr(Long.decode(r.get("address").getAsString()));
   if(getSymbolAt(a)==null) createLabel(a,"p_"+r.get("name").getAsString().replaceAll("[^A-Za-z0-9_]","_"),true);
   int wd=r.get("width").getAsInt(); DataType t=wd==1?SignedByteDataType.dataType:wd==2?ShortDataType.dataType:wd==4?IntegerDataType.dataType:null;
   if(t!=null&&getDataAt(a)==null)try{createData(a,t);}catch(Exception x){}
  }
  for(int n=0;n<76;n++){long v=Integer.toUnsignedLong(mem.getInt(base.add(n*4)));createData(base.add(n*4),DWordDataType.dataType);
   if(n>0&&(v&1)!=0&&v>=0x08008000L&&v<=fl.getEnd().getOffset())mk(v&~1L,n==1?"Reset":"vec"+(n-16)+"_");}
  // function pointers held in RAM or flash that point at a push instruction
  Path s=w.resolve("symbols.json");
  if(Files.exists(s))for(var e:JsonParser.parseString(Files.readString(s)).getAsJsonObject().entrySet()){
   Address a=toAddr(Long.decode(e.getKey())); String nm=e.getValue().getAsString();
   if(a.getOffset()<0x20000000L){mk(a.getOffset(),null);var f=getFunctionAt(a);if(f!=null)f.setName(nm,SourceType.USER_DEFINED);}
   else createLabel(a,nm,true,SourceType.USER_DEFINED);
  }
 }
 void mk(long v,String pre)throws Exception{Address a=toAddr(v);if(getInstructionAt(a)==null)disassemble(a);if(getFunctionAt(a)==null)createFunction(a,pre==null?null:pre+(pre.equals("Reset")?"":a.toString()));}
}
