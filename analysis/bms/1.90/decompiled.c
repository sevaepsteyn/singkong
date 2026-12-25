/* Automatic Ghidra output, not original source. Types, names and control flow may be wrong. */

/* ==== 080030d0 FUN_080030d0 ==== */

/* WARNING: Removing unreachable block (ram,0x080030e8) */
/* WARNING: Removing unreachable block (ram,0x080030fa) */

void FUN_080030d0(void)

{
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x8004a06)(&DAT_08014c28,0x20000000,0x5bc);
  return;
}



/* ==== 08003128 FUN_08003128 ==== */

undefined4 FUN_08003128(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  if (param_2 == 100) {
    uVar1 = FUN_080033bc();
    return uVar1;
  }
  if (param_2 == 0x75) {
    uVar1 = FUN_080033bc();
    return uVar1;
  }
  if (param_2 == 0x78) {
    uVar1 = FUN_08003428();
    return uVar1;
  }
  if (param_2 == 99) {
    uVar1 = FUN_080047b4();
    return uVar1;
  }
  if (param_2 == 0x73) {
    uVar1 = FUN_080047c4();
    return uVar1;
  }
  return 0;
}



/* ==== 08003160 FUN_08003160 ==== */

undefined8 FUN_08003160(undefined4 param_1,undefined4 param_2)

{
  return CONCAT44(param_2,param_1);
}



/* ==== 08003164 FUN_08003164 ==== */

void FUN_08003164(void)

{
  return;
}



/* ==== 08003168 FUN_08003168 ==== */

/* WARNING: Removing unreachable block (ram,0x08003196) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08003168(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined4 uVar5;
  uint uVar6;
  uint extraout_r1;
  uint uVar7;
  uint uVar8;
  undefined4 extraout_r2;
  ushort *puVar9;
  int iVar10;
  undefined4 extraout_r3;
  int iVar11;
  uint uVar12;
  undefined2 *puVar13;
  int iVar14;
  uint uVar15;
  undefined8 uVar16;
  undefined4 uStack_70;
  undefined4 uStack_58;
  undefined1 auStack_54 [52];
  undefined4 uStack_20;
  undefined4 *puStack_1c;
  undefined4 uStack_18;
  
  uVar5 = FUN_0800494c();
  FUN_08003160(uVar5,extraout_r2);
  FUN_080127c4();
  uVar16 = FUN_0800498a();
  FUN_08003164();
  FUN_080049f8((int)uVar16,(int)((ulonglong)uVar16 >> 0x20));
  puStack_1c = (undefined4 *)getProcessStackPointer();
  uStack_18 = 0x8003187;
  uStack_20 = *puStack_1c;
  uStack_58 = puStack_1c[1];
  uVar12 = puStack_1c[4];
  uVar5 = puStack_1c[5];
  iVar14 = puStack_1c[6];
  uVar15 = puStack_1c[7];
  FUN_080032d4(auStack_54,&LAB_08012118,&LAB_08012108);
  FUN_0800cd8c(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_0801211c,uStack_20);
  FUN_0800cd8c(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_08012128,uStack_58);
  FUN_0800cd8c(auStack_54,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012134,uVar12);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012140,uVar5);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012154,iVar14);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012168,uVar15);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_0801217c,uStack_18);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_08010c50();
  uVar8 = extraout_r1;
  uStack_70 = extraout_r3;
  do {
    *(char *)(uVar12 + 9) = (char)uVar8;
    *(int *)(uVar12 + 0x14) = iVar14;
    bVar1 = *(byte *)(iVar14 + *(int *)(iVar14 + 0x44));
    uVar12 = (uint)bVar1;
    *(char *)(uVar12 + 0xc) = (char)(uVar8 >> 8);
    uVar7 = uVar8 + 0xa4;
    uVar4 = (undefined1)uStack_70;
    *(undefined1 *)(uVar8 + 99) = uVar4;
    *(uint *)(uVar12 + 0x34) = uVar7;
    *(undefined4 *)((uVar7 >> 8) + 0x54) = uStack_70;
    *(ushort *)(uVar7 * 2) = (ushort)bVar1;
    *(undefined1 *)(uVar8 + 0xb5) = uVar4;
    *(uint *)(uVar12 + 0x34) = uVar7;
    *(undefined1 *)(uVar8 + 0xb5) = uVar4;
    *(uint *)(uVar12 + 0x34) = uVar7;
    *(undefined2 *)(uVar8 + 0xc4) = 100;
    *(char *)(iVar14 + 9) = (char)uVar7;
    *(ushort *)(uVar7 * 2) = (ushort)bVar1;
    uVar6 = uVar15 >> 0x15;
    uVar8 = uVar7;
    for (iVar11 = 1; iVar11 < (int)uVar7; iVar11 = iVar11 + 1) {
      puVar9 = (ushort *)(iVar11 * 4 + uVar6);
      uVar2 = *puVar9;
      uVar8 = (uint)uVar2;
      uVar3 = puVar9[1];
      uStack_70 = *(undefined4 *)puVar9;
      iVar10 = iVar11;
      while ((iVar10 = iVar10 + -1, -1 < iVar10 && (puVar13 = (undefined2 *)(iVar10 * 4 + uVar6), (short)puVar13[1] < (short)uVar3))) {
        puVar13[2] = *puVar13;
        puVar13[3] = puVar13[1];
      }
      iVar10 = iVar10 * 4 + uVar6;
      *(ushort *)(iVar10 + 4) = uVar2;
      *(ushort *)(iVar10 + 6) = uVar3;
    }
  } while( true );
}



/* ==== 0800317a FUN_0800317a ==== */

/* WARNING: Removing unreachable block (ram,0x08003196) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800317a(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  uint uVar5;
  uint extraout_r1;
  uint uVar6;
  uint uVar7;
  ushort *puVar8;
  int iVar9;
  undefined4 extraout_r3;
  int iVar10;
  uint uVar11;
  undefined2 *puVar12;
  undefined4 uVar13;
  int iVar14;
  uint uVar15;
  undefined4 uStack_70;
  undefined4 uStack_58;
  undefined1 auStack_54 [52];
  undefined4 uStack_20;
  undefined4 *puStack_1c;
  undefined4 uStack_18;
  
  FUN_08003164();
  FUN_080049f8(param_1,param_2);
  puStack_1c = (undefined4 *)getProcessStackPointer();
  uStack_18 = 0x8003187;
  uStack_20 = *puStack_1c;
  uStack_58 = puStack_1c[1];
  uVar11 = puStack_1c[4];
  uVar13 = puStack_1c[5];
  iVar14 = puStack_1c[6];
  uVar15 = puStack_1c[7];
  FUN_080032d4(auStack_54,&LAB_08012118,&LAB_08012108);
  FUN_0800cd8c(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_0801211c,uStack_20);
  FUN_0800cd8c(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_08012128,uStack_58);
  FUN_0800cd8c(auStack_54,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012134,uVar11);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012140,uVar13);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012154,iVar14);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012168,uVar15);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_0801217c,uStack_18);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_08010c50();
  uVar7 = extraout_r1;
  uStack_70 = extraout_r3;
  do {
    *(char *)(uVar11 + 9) = (char)uVar7;
    *(int *)(uVar11 + 0x14) = iVar14;
    bVar1 = *(byte *)(iVar14 + *(int *)(iVar14 + 0x44));
    uVar11 = (uint)bVar1;
    *(char *)(uVar11 + 0xc) = (char)(uVar7 >> 8);
    uVar6 = uVar7 + 0xa4;
    uVar4 = (undefined1)uStack_70;
    *(undefined1 *)(uVar7 + 99) = uVar4;
    *(uint *)(uVar11 + 0x34) = uVar6;
    *(undefined4 *)((uVar6 >> 8) + 0x54) = uStack_70;
    *(ushort *)(uVar6 * 2) = (ushort)bVar1;
    *(undefined1 *)(uVar7 + 0xb5) = uVar4;
    *(uint *)(uVar11 + 0x34) = uVar6;
    *(undefined1 *)(uVar7 + 0xb5) = uVar4;
    *(uint *)(uVar11 + 0x34) = uVar6;
    *(undefined2 *)(uVar7 + 0xc4) = 100;
    *(char *)(iVar14 + 9) = (char)uVar6;
    *(ushort *)(uVar6 * 2) = (ushort)bVar1;
    uVar5 = uVar15 >> 0x15;
    uVar7 = uVar6;
    for (iVar10 = 1; iVar10 < (int)uVar6; iVar10 = iVar10 + 1) {
      puVar8 = (ushort *)(iVar10 * 4 + uVar5);
      uVar2 = *puVar8;
      uVar7 = (uint)uVar2;
      uVar3 = puVar8[1];
      uStack_70 = *(undefined4 *)puVar8;
      iVar9 = iVar10;
      while ((iVar9 = iVar9 + -1, -1 < iVar9 && (puVar12 = (undefined2 *)(iVar9 * 4 + uVar5), (short)puVar12[1] < (short)uVar3))) {
        puVar12[2] = *puVar12;
        puVar12[3] = puVar12[1];
      }
      iVar9 = iVar9 * 4 + uVar5;
      *(ushort *)(iVar9 + 4) = uVar2;
      *(ushort *)(iVar9 + 6) = uVar3;
    }
  } while( true );
}



/* ==== 08003188 vec-13_08003188 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec_13_08003188(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  uint uVar5;
  uint extraout_r1;
  uint uVar6;
  uint uVar7;
  ushort *puVar8;
  int iVar9;
  undefined4 extraout_r3;
  int iVar10;
  uint uVar11;
  undefined2 *puVar12;
  undefined4 uVar13;
  int iVar14;
  uint uVar15;
  uint unaff_lr;
  undefined4 uStack_70;
  undefined4 uStack_58;
  undefined1 auStack_54 [52];
  undefined4 uStack_20;
  undefined4 *puStack_1c;
  
  if ((unaff_lr & 4) == 0) {
    puStack_1c = (undefined4 *)getMainStackPointer();
  }
  else {
    puStack_1c = (undefined4 *)getProcessStackPointer();
  }
  uStack_20 = *puStack_1c;
  uStack_58 = puStack_1c[1];
  uVar11 = puStack_1c[4];
  uVar13 = puStack_1c[5];
  iVar14 = puStack_1c[6];
  uVar15 = puStack_1c[7];
  FUN_080032d4(auStack_54,&LAB_08012118,&LAB_08012108);
  FUN_0800cd8c(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_0801211c,uStack_20);
  FUN_0800cd8c(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_08012128,uStack_58);
  FUN_0800cd8c(auStack_54,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012134,uVar11);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012140,uVar13);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012154,iVar14);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012168,uVar15);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_0801217c,unaff_lr);
  FUN_0800cd8c(&uStack_58,0x32);
  FUN_08010c50();
  uVar7 = extraout_r1;
  uStack_70 = extraout_r3;
  do {
    *(char *)(uVar11 + 9) = (char)uVar7;
    *(int *)(uVar11 + 0x14) = iVar14;
    bVar1 = *(byte *)(iVar14 + *(int *)(iVar14 + 0x44));
    uVar11 = (uint)bVar1;
    *(char *)(uVar11 + 0xc) = (char)(uVar7 >> 8);
    uVar6 = uVar7 + 0xa4;
    uVar4 = (undefined1)uStack_70;
    *(undefined1 *)(uVar7 + 99) = uVar4;
    *(uint *)(uVar11 + 0x34) = uVar6;
    *(undefined4 *)((uVar6 >> 8) + 0x54) = uStack_70;
    *(ushort *)(uVar6 * 2) = (ushort)bVar1;
    *(undefined1 *)(uVar7 + 0xb5) = uVar4;
    *(uint *)(uVar11 + 0x34) = uVar6;
    *(undefined1 *)(uVar7 + 0xb5) = uVar4;
    *(uint *)(uVar11 + 0x34) = uVar6;
    *(undefined2 *)(uVar7 + 0xc4) = 100;
    *(char *)(iVar14 + 9) = (char)uVar6;
    *(ushort *)(uVar6 * 2) = (ushort)bVar1;
    uVar5 = uVar15 >> 0x15;
    uVar7 = uVar6;
    for (iVar10 = 1; iVar10 < (int)uVar6; iVar10 = iVar10 + 1) {
      puVar8 = (ushort *)(iVar10 * 4 + uVar5);
      uVar2 = *puVar8;
      uVar7 = (uint)uVar2;
      uVar3 = puVar8[1];
      uStack_70 = *(undefined4 *)puVar8;
      iVar9 = iVar10;
      while ((iVar9 = iVar9 + -1, -1 < iVar9 && (puVar12 = (undefined2 *)(iVar9 * 4 + uVar5), (short)puVar12[1] < (short)uVar3))) {
        puVar12[2] = *puVar12;
        puVar12[3] = puVar12[1];
      }
      iVar9 = iVar9 * 4 + uVar5;
      *(ushort *)(iVar9 + 4) = uVar2;
      *(ushort *)(iVar9 + 6) = uVar3;
    }
  } while( true );
}



/* ==== 080031a4 FUN_080031a4 ==== */

void FUN_080031a4(void)

{
  bool bVar1;
  char cVar2;
  undefined4 in_stack_00000000;
  undefined4 in_stack_00000004;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 in_stack_0000001c;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setProcessStackPointer(*DAT_20000128 + 0x20);
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setThreadModePrivileged(1);
    bVar1 = (bool)isThreadMode();
    if (bVar1) {
      cVar2 = isUsingMainStack();
      setStackMode(cVar2 == '\x01');
    }
  }
  InstructionSynchronizationBarrier(0xf);
  enableIRQinterrupts();
                    /* WARNING: Could not recover jumptable at 0x080031c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(in_stack_00000000,in_stack_00000004,in_stack_0000001c);
  return;
}



/* ==== 080031cc FUN_080031cc ==== */

undefined4 FUN_080031cc(void)

{
  bool bVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar2 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  return uVar2;
}



/* ==== 080031d4 FUN_080031d4 ==== */

void FUN_080031d4(uint param_1)

{
  bool bVar1;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    enableIRQinterrupts((param_1 & 1) == 1);
  }
  return;
}



/* ==== 080031da vec-2_080031da ==== */

int vec_2_080031da(void)

{
  bool bVar1;
  int iVar2;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  undefined4 unaff_r6;
  undefined4 unaff_r7;
  undefined4 unaff_r8;
  undefined4 unaff_r9;
  undefined4 unaff_r10;
  undefined4 unaff_r11;
  
  iVar2 = getProcessStackPointer();
  *DAT_20000128 = iVar2 + -0x20;
  *(undefined4 *)(iVar2 + -0x20) = unaff_r4;
  *(undefined4 *)(iVar2 + -0x1c) = unaff_r5;
  *(undefined4 *)(iVar2 + -0x18) = unaff_r6;
  *(undefined4 *)(iVar2 + -0x14) = unaff_r7;
  *(undefined4 *)(iVar2 + -0x10) = unaff_r8;
  *(undefined4 *)(iVar2 + -0xc) = unaff_r9;
  *(undefined4 *)(iVar2 + -8) = unaff_r10;
  *(undefined4 *)(iVar2 + -4) = unaff_r11;
  disableIRQinterrupts();
  FUN_0801381c(iVar2);
  enableIRQinterrupts();
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setProcessStackPointer(*DAT_20000128 + 0x20);
  }
  return *DAT_20000128 + 0x10;
}



/* ==== 0800321c FUN_0800321c ==== */

void FUN_0800321c(undefined4 *param_1,undefined4 *param_2,uint param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  bool bVar5;
  
  for (; 0xf < param_3; param_3 = param_3 - 0x10) {
    uVar1 = *param_2;
    uVar2 = param_2[1];
    uVar3 = param_2[2];
    uVar4 = param_2[3];
    param_2 = param_2 + 4;
    *param_1 = uVar1;
    param_1[1] = uVar2;
    param_1[2] = uVar3;
    param_1[3] = uVar4;
    param_1 = param_1 + 4;
  }
  if (7 < param_3) {
    uVar1 = *param_2;
    uVar2 = param_2[1];
    param_2 = param_2 + 2;
    *param_1 = uVar1;
    param_1[1] = uVar2;
    param_1 = param_1 + 2;
    param_3 = param_3 - 8;
  }
  if (3 < param_3) {
    uVar1 = *param_2;
    param_2 = param_2 + 1;
    *param_1 = uVar1;
    param_1 = param_1 + 1;
    param_3 = param_3 - 4;
  }
  while (bVar5 = param_3 != 0, param_3 = param_3 - 1, bVar5) {
    *(undefined1 *)param_1 = *(undefined1 *)param_2;
    param_2 = (undefined4 *)((int)param_2 + 1);
    param_1 = (undefined4 *)((int)param_1 + 1);
  }
  return;
}



/* ==== 08003254 Reset ==== */

/* WARNING: Removing unreachable block (ram,0x080030e8) */
/* WARNING: Removing unreachable block (ram,0x080030fa) */

void Reset(void)

{
  FUN_0800c2a8();
  FUN_080030d0();
  FUN_08003168();
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x8004a06)(&DAT_08014c28,0x20000000,0x5bc);
  return;
}



/* ==== 0800326e vec0_0800326e ==== */

void vec0_0800326e(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08003278 vec5_08003278 ==== */

void vec5_08003278(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800327a vec6_0800327a ==== */

void vec6_0800327a(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08003280 vec9_08003280 ==== */

void vec9_08003280(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08003286 vec12_08003286 ==== */

void vec12_08003286(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08003288 vec13_08003288 ==== */

void vec13_08003288(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800328a vec14_0800328a ==== */

void vec14_0800328a(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800328c vec15_0800328c ==== */

void vec15_0800328c(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800328e vec16_0800328e ==== */

void vec16_0800328e(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08003290 vec17_08003290 ==== */

void vec17_08003290(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800329e vec24_0800329e ==== */

void vec24_0800329e(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080032a0 vec25_080032a0 ==== */

void vec25_080032a0(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080032a2 vec26_080032a2 ==== */

void vec26_080032a2(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080032a4 vec27_080032a4 ==== */

void vec27_080032a4(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080032a6 vec28_080032a6 ==== */

void vec28_080032a6(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080032a8 vec29_080032a8 ==== */

void vec29_080032a8(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080032aa vec30_080032aa ==== */

void vec30_080032aa(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080032b0 FUN_080032b0 ==== */

undefined8 FUN_080032b0(void)

{
  return 0x20007928200070d8;
}



/* ==== 080032d4 FUN_080032d4 ==== */

void FUN_080032d4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_20;
  undefined4 uStack_1c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  local_20 = param_1;
  uStack_1c = param_4;
  uStack_8 = param_3;
  uStack_4 = param_4;
  FUN_0800476e(param_2,&local_20,&uStack_8,0x8004795);
  FUN_08004794(0,&local_20);
  return;
}



/* ==== 080032fc FUN_080032fc ==== */

undefined4 FUN_080032fc(undefined4 *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  code *pcVar4;
  
  iVar1 = 0;
  do {
    param_1[8] = iVar1;
LAB_08003306:
    iVar1 = (*(code *)param_1[3])(param_1);
    if (iVar1 == 0) {
LAB_08003364:
      return param_1[8];
    }
    if (iVar1 != 0x25) {
      pcVar4 = (code *)param_1[1];
      uVar3 = param_1[2];
      goto LAB_0800335c;
    }
    uVar3 = 0;
    iVar1 = (*(code *)param_1[3])(param_1);
    if (iVar1 == 0) goto LAB_08003364;
    if (iVar1 - 0x41U < 0x1a) {
      uVar3 = 0x800;
      iVar1 = iVar1 + 0x20;
    }
    *param_1 = uVar3;
    iVar2 = FUN_08003128(param_1,iVar1,param_2);
    if (iVar2 != 0) {
      if (iVar2 == 1) {
        param_2 = param_2 + 4;
      }
      else {
        param_2 = (param_2 + 7U & 0xfffffff8) + 8;
      }
      goto LAB_08003306;
    }
    pcVar4 = (code *)param_1[1];
    uVar3 = param_1[2];
LAB_0800335c:
    (*pcVar4)(iVar1,uVar3);
    iVar1 = param_1[8] + 1;
  } while( true );
}



/* ==== 08003368 FUN_08003368 ==== */

byte * FUN_08003368(byte *param_1,undefined1 *param_2,uint param_3)

{
  uint uVar1;
  undefined1 *puVar2;
  
  if (param_3 == 1) {
    uVar1 = 1;
  }
  else {
    if ((int)((uint)*param_1 << 0x1a) < 0) {
      param_3 = *(uint *)(param_1 + 0x1c);
    }
    for (uVar1 = 0; (uVar1 < param_3 && (param_2[uVar1] != '\0')); uVar1 = uVar1 + 1) {
    }
  }
  puVar2 = param_2 + uVar1;
  *(uint *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) - uVar1;
  *(uint *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + uVar1;
  for (; param_2 < puVar2; param_2 = param_2 + 1) {
    (**(code **)(param_1 + 4))(*param_2,*(undefined4 *)(param_1 + 8));
  }
  return param_1;
}



/* ==== 080033bc FUN_080033bc ==== */

void FUN_080033bc(int *param_1,int param_2,int *param_3)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  undefined *puVar5;
  undefined8 uVar6;
  int *piVar7;
  
  uVar4 = 0;
  iVar1 = *param_3;
  puVar5 = &UNK_08003418;
  piVar2 = param_1;
  if (param_2 != 0x75) {
    if (iVar1 < 0) {
      iVar1 = -iVar1;
      puVar5 = &DAT_0800341c;
    }
    else {
      piVar2 = (int *)*param_1;
      if ((int)piVar2 << 0x1e < 0) {
        puVar5 = &UNK_08003420;
      }
      else {
        piVar2 = (int *)((int)piVar2 << 0x1d);
        if (-1 < (int)piVar2) goto LAB_080033f2;
        puVar5 = &UNK_08003424;
      }
    }
    uVar4 = 1;
  }
LAB_080033f2:
  iVar3 = 0;
  piVar7 = param_1;
  while (iVar1 != 0) {
    uVar6 = FUN_080047cc(iVar1,piVar2);
    piVar2 = (int *)((int)((ulonglong)uVar6 >> 0x20) + 0x30);
    *(char *)((int)param_1 + iVar3 + 0x24) = (char)piVar2;
    iVar3 = iVar3 + 1;
    iVar1 = (int)uVar6;
  }
  FUN_080046b4(piVar7,iVar3,puVar5,uVar4,piVar7,param_2,param_3);
  return;
}



/* ==== 08003428 FUN_08003428 ==== */

void FUN_08003428(ushort *param_1,int param_2,uint *param_3)

{
  uint uVar1;
  int iVar2;
  undefined *puVar3;
  undefined4 uVar4;
  
  uVar1 = *param_3;
  if ((int)((uint)*param_1 << 0x14) < 0) {
    puVar3 = &DAT_08014a88;
  }
  else {
    puVar3 = (undefined *)0x8014a9c;
  }
  iVar2 = 0;
  for (; uVar1 != 0; uVar1 = uVar1 >> 4) {
    *(undefined *)((int)param_1 + iVar2 + 0x24) = puVar3[uVar1 & 0xf];
    iVar2 = iVar2 + 1;
  }
  uVar4 = 0;
  if ((((int)((uint)(byte)*param_1 << 0x1c) < 0) && (param_2 != 0x70)) && (iVar2 != 0)) {
    uVar4 = 2;
    puVar3 = puVar3 + 0x11;
  }
  FUN_080046b4(param_1,iVar2,puVar3,uVar4);
  return;
}



/* ==== 08003480 FUN_08003480 ==== */

int FUN_08003480(uint *param_1,uint *param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  if ((((uint)param_1 | (uint)param_2) & 3) == 0) {
    while (3 < param_3) {
      uVar1 = *param_1;
      param_1 = param_1 + 1;
      uVar3 = *param_2;
      param_2 = param_2 + 1;
      param_3 = param_3 - 4;
      if (uVar1 != uVar3) {
        if ((uVar3 << 0x18 | (uVar3 >> 8 & 0xff) << 0x10 | (uVar3 >> 0x10 & 0xff) << 8 | uVar3 >> 0x18) <
            (uVar1 << 0x18 | (uVar1 >> 8 & 0xff) << 0x10 | (uVar1 >> 0x10 & 0xff) << 8 | uVar1 >> 0x18)) {
          return 1;
        }
        return -1;
      }
    }
  }
  if (param_3 == 0) {
    return 0;
  }
  if ((param_3 & 1) == 0) goto LAB_080034ba;
  param_3 = param_3 + 1;
  while( true ) {
    uVar1 = *param_1;
    uVar3 = *param_2;
    param_1 = (uint *)((int)param_1 + 1);
    param_2 = (uint *)((int)param_2 + 1);
    iVar2 = (uint)(byte)uVar1 - (uint)(byte)uVar3;
    if (iVar2 != 0) {
      return iVar2;
    }
    param_3 = param_3 - 2;
    if (param_3 == 0) break;
LAB_080034ba:
    uVar1 = *param_1;
    uVar3 = *param_2;
    param_1 = (uint *)((int)param_1 + 1);
    param_2 = (uint *)((int)param_2 + 1);
    iVar2 = (uint)(byte)uVar1 - (uint)(byte)uVar3;
    if (iVar2 != 0) {
      return iVar2;
    }
  }
  return 0;
}



/* ==== 080034dc FUN_080034dc ==== */

void FUN_080034dc(uint *param_1,uint *param_2)

{
  char cVar1;
  uint uVar2;
  
  if ((((uint)param_1 | (uint)param_2) & 3) == 0) {
    while( true ) {
      uVar2 = *param_2;
      param_2 = param_2 + 1;
      if ((uVar2 + 0xfefefeff & ~uVar2 & 0x80808080) != 0) break;
      *param_1 = uVar2;
      param_1 = param_1 + 1;
    }
    while( true ) {
      *(char *)param_1 = (char)uVar2;
      param_1 = (uint *)((int)param_1 + 1);
      if ((uVar2 & 0xff) == 0) break;
      uVar2 = uVar2 >> 8;
    }
  }
  else {
    do {
      uVar2 = *param_2;
      *(char *)param_1 = (char)uVar2;
      if ((char)uVar2 == '\0') {
        return;
      }
      cVar1 = *(char *)((int)param_2 + 1);
      param_2 = (uint *)((int)param_2 + 2);
      *(char *)((int)param_1 + 1) = cVar1;
      param_1 = (uint *)((int)param_1 + 2);
    } while (cVar1 != '\0');
  }
  return;
}



/* ==== 08003528 FUN_08003528 ==== */

int FUN_08003528(uint *param_1)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  
  pcVar3 = (char *)((int)param_1 + 1);
  while (((uint)param_1 & 3) != 0) {
    uVar2 = *param_1;
    param_1 = (uint *)((int)param_1 + 1);
    if ((char)uVar2 == '\0') {
      return (int)param_1 - (int)pcVar3;
    }
  }
  do {
    uVar2 = *param_1;
    param_1 = param_1 + 1;
    uVar2 = uVar2 + 0xfefefeff & ~uVar2;
  } while ((uVar2 & 0x80808080) == 0);
  iVar1 = (int)param_1 - (int)pcVar3;
  if ((uVar2 & 0x80) != 0) {
    return iVar1 + -3;
  }
  if ((uVar2 & 0x8080) == 0) {
    if ((uVar2 & 0x808080) != 0) {
      return iVar1 + -1;
    }
  }
  else {
    iVar1 = iVar1 + -2;
  }
  return iVar1;
}



/* ==== 0800356c FUN_0800356c ==== */

int FUN_0800356c(uint *param_1,uint *param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  if ((((uint)param_1 | (uint)param_2) & 3) == 0) {
    while (3 < param_3) {
      uVar2 = *param_1;
      param_1 = param_1 + 1;
      uVar3 = *param_2;
      param_2 = param_2 + 1;
      uVar4 = uVar2 + 0xfefefeff & ~uVar2;
      param_3 = param_3 - 4;
      if ((uVar4 & 0x80808080) != 0) {
        iVar1 = (uVar2 & 0xff) - (uVar3 & 0xff);
        if ((((uVar4 & 0x80) == 0 && iVar1 == 0) && (iVar1 = (uVar2 & 0xffff) - (uVar3 & 0xffff), (uVar4 & 0x8080) == 0 && iVar1 == 0)) &&
           (iVar1 = (uVar2 & 0xffffff) - (uVar3 & 0xffffff), (uVar4 & 0x808080) == 0 && iVar1 == 0)) {
          iVar1 = (uVar2 >> 0x18) - (uVar3 >> 0x18);
        }
        return iVar1;
      }
      if (uVar2 != uVar3) {
        if ((uVar3 << 0x18 | (uVar3 >> 8 & 0xff) << 0x10 | (uVar3 >> 0x10 & 0xff) << 8 | uVar3 >> 0x18) <
            (uVar2 << 0x18 | (uVar2 >> 8 & 0xff) << 0x10 | (uVar2 >> 0x10 & 0xff) << 8 | uVar2 >> 0x18)) {
          return 1;
        }
        return -1;
      }
    }
  }
  if (param_3 == 0) {
    return 0;
  }
  while( true ) {
    uVar2 = (uint)(byte)*param_1;
    uVar3 = (uint)(byte)*param_2;
    if (((uVar2 == 0) || (uVar2 != uVar3)) || (param_3 == 1)) break;
    uVar2 = (uint)*(byte *)((int)param_1 + 1);
    uVar3 = (uint)*(byte *)((int)param_2 + 1);
    param_1 = (uint *)((int)param_1 + 2);
    param_2 = (uint *)((int)param_2 + 2);
    if (((uVar2 == 0) || (uVar2 != uVar3)) || (param_3 = param_3 - 2, param_3 == 0)) break;
  }
  return uVar2 - uVar3;
}



/* ==== 0800360c FUN_0800360c ==== */

void FUN_0800360c(uint *param_1,undefined1 *param_2,uint param_3)

{
  undefined1 uVar1;
  uint *puVar2;
  undefined1 *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  if (3 < param_3) {
    puVar2 = param_1;
    puVar3 = param_2;
    uVar4 = param_3;
    if (((uint)param_1 & 3) != 0) {
      puVar3 = param_2 + 1;
      *(undefined1 *)param_1 = *param_2;
      puVar2 = (uint *)((int)param_1 + 1);
      uVar4 = param_3 - 1;
      if (((uint)puVar2 & 3) != 0) {
        uVar1 = *puVar3;
        puVar3 = param_2 + 2;
        *(undefined1 *)puVar2 = uVar1;
        puVar2 = (uint *)((int)param_1 + 2);
        uVar4 = param_3 - 2;
        if (((uint)puVar2 & 3) != 0) {
          uVar1 = *puVar3;
          puVar3 = param_2 + 3;
          *(undefined1 *)puVar2 = uVar1;
          puVar2 = (uint *)((int)param_1 + 3);
          uVar4 = param_3 - 3;
        }
      }
    }
    param_3 = uVar4;
    param_1 = puVar2;
    uVar4 = (uint)puVar3 & 3;
    if (uVar4 == 0) {
      FUN_0800321c();
      return;
    }
    puVar2 = (uint *)(puVar3 + -uVar4);
    uVar7 = uVar4 * -8 + 0x20;
    uVar6 = *puVar2;
    for (; puVar2 = puVar2 + 1, 3 < param_3; param_3 = param_3 - 4) {
      uVar5 = *puVar2;
      *param_1 = uVar5 << (uVar7 & 0xff) | uVar6 >> uVar4 * 8;
      param_1 = param_1 + 1;
      uVar6 = uVar5;
    }
    param_2 = (undefined1 *)((int)puVar2 - (uVar7 >> 3));
  }
  if (-1 < (int)(param_3 - 1)) {
    *(undefined1 *)param_1 = *param_2;
    if (-1 < (int)(param_3 - 2)) {
      *(undefined1 *)((int)param_1 + 1) = param_2[1];
      if (-1 < (int)(param_3 - 3)) {
        *(undefined1 *)((int)param_1 + 2) = param_2[2];
        return;
      }
    }
  }
  return;
}



/* ==== 0800368e FUN_0800368e ==== */

void FUN_0800368e(undefined4 param_1,undefined4 param_2,byte param_3)

{
  FUN_080036ba(param_1,param_2,(uint)param_3 * 0x1010101);
  return;
}



/* ==== 080036ba FUN_080036ba ==== */

void FUN_080036ba(undefined4 *param_1,uint param_2,undefined4 param_3)

{
  if (param_2 != 0) {
    if (((uint)param_1 & 1) != 0) {
      *(char *)param_1 = (char)param_3;
      param_1 = (undefined4 *)((int)param_1 + 1);
      param_2 = param_2 - 1;
    }
    if ((1 < param_2) && ((int)param_1 << 0x1e < 0)) {
      *(short *)param_1 = (short)param_3;
      param_1 = (undefined4 *)((int)param_1 + 2);
      param_2 = param_2 - 2;
    }
  }
  for (; 3 < param_2; param_2 = param_2 - 4) {
    *param_1 = param_3;
    param_1 = param_1 + 1;
  }
  if ((int)(param_2 << 0x1e) < 0) {
    *(short *)param_1 = (short)param_3;
    param_1 = (undefined4 *)((int)param_1 + 2);
  }
  if ((param_2 & 1) != 0) {
    *(char *)param_1 = (char)param_3;
  }
  return;
}



/* ==== 080036dc FUN_080036dc ==== */

void FUN_080036dc(undefined4 *param_1,uint param_2)

{
  for (; 3 < param_2; param_2 = param_2 - 4) {
    *param_1 = 0;
    param_1 = param_1 + 1;
  }
  if ((int)(param_2 << 0x1e) < 0) {
    *(undefined2 *)param_1 = 0;
    param_1 = (undefined4 *)((int)param_1 + 2);
  }
  if ((param_2 & 1) != 0) {
    *(undefined1 *)param_1 = 0;
  }
  return;
}



/* ==== 080036e0 FUN_080036e0 ==== */

/* WARNING: Removing unreachable block (ram,0x08003824) */
/* WARNING: Removing unreachable block (ram,0x0800381e) */
/* WARNING: Removing unreachable block (ram,0x0800382e) */

longlong FUN_080036e0(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  bool bVar12;
  
  iVar6 = 0;
  if (param_2 <= param_1 >> 4) {
    if (param_2 <= param_1 >> 8) {
      uVar5 = param_2 << 6;
      iVar6 = -0x4000000;
      uVar7 = param_1 >> 8;
      if (uVar5 <= uVar7) {
        uVar5 = param_2 << 0xc;
        iVar6 = -0x100000;
        if (uVar5 <= uVar7) {
          uVar5 = param_2 << 0x12;
          iVar6 = -0x4000;
          if (uVar5 <= uVar7) {
            uVar5 = param_2 << 0x18;
            if (uVar5 == 0) {
              return (ulonglong)param_1 << 0x20;
            }
            iVar6 = -0x100;
          }
        }
      }
      while( true ) {
        bVar8 = uVar5 <= param_1 >> 7;
        uVar7 = param_1;
        if (bVar8) {
          uVar7 = param_1 + uVar5 * -0x80;
        }
        bVar9 = uVar5 <= uVar7 >> 6;
        uVar1 = uVar7;
        if (bVar9) {
          uVar1 = uVar7 + uVar5 * -0x40;
        }
        bVar10 = uVar5 <= uVar1 >> 5;
        uVar2 = uVar1;
        if (bVar10) {
          uVar2 = uVar1 + uVar5 * -0x20;
        }
        bVar11 = uVar5 <= uVar2 >> 4;
        uVar3 = uVar2;
        if (bVar11) {
          uVar3 = uVar2 + uVar5 * -0x10;
        }
        bVar12 = uVar5 <= uVar3 >> 3;
        uVar4 = uVar3;
        if (bVar12) {
          uVar4 = uVar3 + uVar5 * -8;
        }
        uVar7 = ((((iVar6 * 2 + (uint)(bVar8 && uVar5 * 0x80 <= param_1)) * 2 + (uint)(bVar9 && uVar5 * 0x40 <= uVar7)) * 2 +
                 (uint)(bVar10 && uVar5 * 0x20 <= uVar1)) * 2 + (uint)(bVar11 && uVar5 * 0x10 <= uVar2)) * 2 + (uint)(bVar12 && uVar5 * 8 <= uVar3);
        bVar8 = uVar5 <= uVar4 >> 2;
        param_1 = uVar4;
        if (bVar8) {
          param_1 = uVar4 + uVar5 * -4;
        }
        bVar8 = bVar8 && uVar5 * 4 <= uVar4;
        iVar6 = uVar7 * 2 + (uint)bVar8;
        if (!CARRY4(uVar7,uVar7) && !CARRY4(uVar7 * 2,(uint)bVar8)) break;
        uVar5 = uVar5 >> 6;
      }
      bVar8 = uVar5 <= param_1 >> 1;
      uVar7 = param_1;
      if (bVar8) {
        uVar7 = param_1 + uVar5 * -2;
      }
      uVar1 = uVar7 - uVar5;
      if (uVar5 > uVar7) {
        uVar1 = uVar7;
      }
      return CONCAT44(uVar1,(iVar6 * 2 + (uint)(bVar8 && uVar5 * 2 <= param_1)) * 2 + (uint)(uVar5 <= uVar7));
    }
    bVar8 = param_2 <= param_1 >> 7;
    uVar5 = param_1;
    if (bVar8) {
      uVar5 = param_1 + param_2 * -0x80;
    }
    bVar9 = param_2 * 0x80 <= param_1;
    bVar10 = param_2 <= uVar5 >> 6;
    uVar7 = uVar5;
    if (bVar10) {
      uVar7 = uVar5 + param_2 * -0x40;
    }
    bVar11 = param_2 <= uVar7 >> 5;
    uVar1 = uVar7;
    if (bVar11) {
      uVar1 = uVar7 + param_2 * -0x20;
    }
    bVar12 = param_2 <= uVar1 >> 4;
    param_1 = uVar1;
    if (bVar12) {
      param_1 = uVar1 + param_2 * -0x10;
    }
    iVar6 = (((uint)(bVar8 && bVar9) * 2 + (uint)(bVar10 && param_2 * 0x40 <= uVar5)) * 2 + (uint)(bVar11 && param_2 * 0x20 <= uVar7)) * 2 +
            (uint)(bVar12 && param_2 * 0x10 <= uVar1);
  }
  bVar8 = param_2 <= param_1 >> 3;
  uVar5 = param_1;
  if (bVar8) {
    uVar5 = param_1 + param_2 * -8;
  }
  bVar9 = param_2 <= uVar5 >> 2;
  uVar7 = uVar5;
  if (bVar9) {
    uVar7 = uVar5 + param_2 * -4;
  }
  bVar10 = param_2 <= uVar7 >> 1;
  uVar1 = uVar7;
  if (bVar10) {
    uVar1 = uVar7 + param_2 * -2;
  }
  uVar2 = uVar1 - param_2;
  if (param_2 > uVar1) {
    uVar2 = uVar1;
  }
  return CONCAT44(uVar2,(((iVar6 * 2 + (uint)(bVar8 && param_2 * 8 <= param_1)) * 2 + (uint)(bVar9 && param_2 * 4 <= uVar5)) * 2 +
                        (uint)(bVar10 && param_2 * 2 <= uVar7)) * 2 + (uint)(param_2 <= uVar1));
}



/* ==== 080036f4 FUN_080036f4 ==== */

longlong FUN_080036f4(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  
  if ((int)(param_1 | param_2) < 0) {
    iVar3 = (int)param_2 >> 0x1f;
    if (-iVar3 != 0) {
      param_2 = -param_2;
    }
    uVar5 = (int)param_1 >> 0x20;
    if (((int)param_1 >> 0x1f & 1U) != 0) {
      param_1 = -param_1;
    }
    uVar5 = uVar5 ^ -iVar3;
    iVar3 = 0;
    if (param_1 >> 4 < param_2) goto LAB_080037e8;
    uVar1 = param_2;
    if (param_1 >> 8 < param_2) goto LAB_080037b8;
LAB_08003792:
    param_2 = uVar1 << 6;
    iVar3 = -0x4000000;
    uVar4 = param_1 >> 8;
    if (param_2 <= uVar4) {
      param_2 = uVar1 << 0xc;
      iVar3 = -0x100000;
      if (param_2 <= uVar4) {
        param_2 = uVar1 << 0x12;
        iVar3 = -0x4000;
        if (param_2 <= uVar4) {
          param_2 = uVar1 << 0x18;
          if (param_2 == 0) {
            if ((uVar5 & 1) != 0) {
              param_1 = -param_1;
            }
            return (ulonglong)param_1 << 0x20;
          }
          iVar3 = -0x100;
        }
      }
    }
LAB_080037b8:
    while( true ) {
      bVar7 = param_2 <= param_1 >> 7;
      uVar1 = param_1;
      if (bVar7) {
        uVar1 = param_1 + param_2 * -0x80;
      }
      bVar6 = param_2 * 0x80 <= param_1;
      bVar8 = param_2 <= uVar1 >> 6;
      uVar4 = uVar1;
      if (bVar8) {
        uVar4 = uVar1 + param_2 * -0x40;
      }
      bVar9 = param_2 <= uVar4 >> 5;
      uVar2 = uVar4;
      if (bVar9) {
        uVar2 = uVar4 + param_2 * -0x20;
      }
      bVar10 = param_2 <= uVar2 >> 4;
      param_1 = uVar2;
      if (bVar10) {
        param_1 = uVar2 + param_2 * -0x10;
      }
      iVar3 = (((iVar3 * 2 + (uint)(bVar7 && bVar6)) * 2 + (uint)(bVar8 && param_2 * 0x40 <= uVar1)) * 2 + (uint)(bVar9 && param_2 * 0x20 <= uVar4)) *
              2 + (uint)(bVar10 && param_2 * 0x10 <= uVar2);
LAB_080037e8:
      bVar7 = param_2 <= param_1 >> 3;
      uVar1 = param_1;
      if (bVar7) {
        uVar1 = param_1 + param_2 * -8;
      }
      uVar4 = iVar3 * 2 + (uint)(bVar7 && param_2 * 8 <= param_1);
      bVar7 = param_2 <= uVar1 >> 2;
      param_1 = uVar1;
      if (bVar7) {
        param_1 = uVar1 + param_2 * -4;
      }
      bVar7 = bVar7 && param_2 * 4 <= uVar1;
      iVar3 = uVar4 * 2 + (uint)bVar7;
      if (!CARRY4(uVar4,uVar4) && !CARRY4(uVar4 * 2,(uint)bVar7)) break;
      param_2 = param_2 >> 6;
    }
    bVar7 = param_2 <= param_1 >> 1;
    uVar1 = param_1;
    if (bVar7) {
      uVar1 = param_1 + param_2 * -2;
    }
    uVar4 = uVar1 - param_2;
    if (param_2 > uVar1) {
      uVar4 = uVar1;
    }
    iVar3 = (iVar3 * 2 + (uint)(bVar7 && param_2 * 2 <= param_1)) * 2 + (uint)(param_2 <= uVar1);
    if ((uVar5 & 1) != 0) {
      iVar3 = -iVar3;
    }
    if ((int)uVar5 >> 1 < 0) {
      uVar4 = -uVar4;
    }
    return CONCAT44(uVar4,iVar3);
  }
  iVar3 = 0;
  if (param_1 >> 1 < param_2) goto LAB_08003766;
  if (param_2 <= param_1 >> 4) {
    if (param_2 <= param_1 >> 8) {
      uVar5 = 0;
      uVar1 = param_2;
      goto LAB_08003792;
    }
    bVar7 = param_2 <= param_1 >> 7;
    uVar5 = param_1;
    if (bVar7) {
      uVar5 = param_1 + param_2 * -0x80;
    }
    bVar6 = param_2 * 0x80 <= param_1;
    bVar8 = param_2 <= uVar5 >> 6;
    uVar1 = uVar5;
    if (bVar8) {
      uVar1 = uVar5 + param_2 * -0x40;
    }
    bVar9 = param_2 <= uVar1 >> 5;
    uVar4 = uVar1;
    if (bVar9) {
      uVar4 = uVar1 + param_2 * -0x20;
    }
    bVar10 = param_2 <= uVar4 >> 4;
    param_1 = uVar4;
    if (bVar10) {
      param_1 = uVar4 + param_2 * -0x10;
    }
    iVar3 = (((uint)(bVar7 && bVar6) * 2 + (uint)(bVar8 && param_2 * 0x40 <= uVar5)) * 2 + (uint)(bVar9 && param_2 * 0x20 <= uVar1)) * 2 +
            (uint)(bVar10 && param_2 * 0x10 <= uVar4);
  }
  bVar7 = param_2 <= param_1 >> 3;
  uVar5 = param_1;
  if (bVar7) {
    uVar5 = param_1 + param_2 * -8;
  }
  bVar6 = param_2 * 8 <= param_1;
  bVar8 = param_2 <= uVar5 >> 2;
  uVar1 = uVar5;
  if (bVar8) {
    uVar1 = uVar5 + param_2 * -4;
  }
  bVar9 = param_2 <= uVar1 >> 1;
  param_1 = uVar1;
  if (bVar9) {
    param_1 = uVar1 + param_2 * -2;
  }
  iVar3 = ((iVar3 * 2 + (uint)(bVar7 && bVar6)) * 2 + (uint)(bVar8 && param_2 * 4 <= uVar5)) * 2 + (uint)(bVar9 && param_2 * 2 <= uVar1);
LAB_08003766:
  uVar5 = param_1 - param_2;
  if (param_2 > param_1) {
    uVar5 = param_1;
  }
  return CONCAT44(uVar5,iVar3 * 2 + (uint)(param_2 <= param_1));
}



/* ==== 08003840 FUN_08003840 ==== */

uint FUN_08003840(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  bool bVar3;
  
  uVar1 = param_2 & 0x80000000;
  uVar2 = param_2 & ~uVar1;
  if (((uVar2 << 1 ^ uVar2) & 0x7fffffff) >> 0x15 == 0) {
    if ((int)(uVar2 << 0xb) < 0) {
      param_2 = param_2 & (~uVar1 | 0x80000000);
      if (param_1 == 0 && (param_2 & 0xfffff) == 0) {
        return param_2 & 0xff8fffff;
      }
      uVar1 = 0x7fc00000;
    }
  }
  else {
    uVar2 = uVar2 + 0xc8000000;
    if (0xfffff < (int)uVar2) {
      if (((param_1 & 0x10000000) != 0) && (((param_1 & 0xfffffff) != 0 || (-1 < (int)((param_1 & 0x20000000) * 4 + -0x40000000))))) {
        bVar3 = 0xdfffffff < param_1;
        param_1 = param_1 + 0x20000000;
        uVar2 = uVar2 + bVar3;
      }
      if (uVar2 < 0xff00000) {
        uVar2 = uVar2 << 3 | uVar1;
        uVar1 = param_1 >> 0x1d;
      }
      else {
        uVar2 = 0x7f800000;
      }
      return uVar1 | uVar2;
    }
  }
  return uVar1;
}



/* ==== 080038bc FUN_080038bc ==== */

undefined8 FUN_080038bc(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  bool bVar8;
  
  uVar6 = param_1 - param_3;
  iVar2 = (param_2 - param_4) - (uint)(param_1 < param_3);
  if (param_2 <= param_4 && (uint)(param_3 <= param_1) <= param_2 - param_4) {
    bVar8 = param_1 < uVar6;
    param_1 = param_1 - uVar6;
    param_2 = (param_2 - iVar2) - (uint)bVar8;
    bVar8 = CARRY4(param_3,uVar6);
    param_3 = param_3 + uVar6;
    param_4 = param_4 + iVar2 + (uint)bVar8;
  }
  uVar3 = param_2 >> 0x14;
  uVar6 = uVar3 - (param_4 >> 0x14);
  if ((~uVar3 & 0x7ff) == 0) {
    uVar6 = param_2 * 2 + (uint)(param_1 != 0);
    uVar3 = param_4 * 2 + (uint)(param_3 != 0);
    if ((0xffe00000 < uVar6) || (0xffe00000 < uVar3)) {
      return 0x7ff8000000000000;
    }
    if (uVar6 == uVar3) {
      if (param_2 != param_4) {
        return 0x7ff8000000000000;
      }
    }
    else {
      if (uVar6 == 0xffe00000) goto LAB_08003948;
      param_1 = param_3;
      param_2 = param_4;
    }
    return CONCAT44(param_2,param_1);
  }
  if ((param_4 >> 0x14 & 0x7ff) == 0) {
    if ((uVar3 & 0x7ff) != 0) goto LAB_08003948;
    param_2 = param_2 & 0x80000000;
  }
  else {
    uVar3 = uVar3 * 0x100000;
    param_2 = param_2 & ~uVar3;
    uVar4 = param_4 & 0x1fffff | 0x100000;
    uVar1 = 0x20 - uVar6;
    if ((int)uVar1 < 0) {
      param_3 = uVar4 * 2 + (uint)(param_3 != 0);
      uVar1 = 0x1f - (uVar6 - 0x20);
      if ((int)uVar1 < 0) {
        uVar1 = 0;
      }
      else {
        uVar4 = uVar4 >> (uVar6 - 0x20 & 0xff);
        bVar8 = CARRY4(uVar4,param_1);
        param_1 = uVar4 + param_1;
        param_2 = param_2 + bVar8;
      }
      if (param_2 >> 0x14 == 0) goto LAB_0800391a;
LAB_0800396a:
      uVar6 = param_1 & 1;
      param_1 = param_1 >> 1 | param_2 << 0x1f;
      param_2 = (param_2 + 0x100000 >> 1) + uVar3;
      if (uVar6 != 0) {
        bVar8 = 0xfffffffe < param_1;
        param_1 = param_1 + 1;
        param_2 = param_2 + bVar8;
        if (param_3 << (uVar1 & 0xff) == 0) goto LAB_0800392a;
      }
    }
    else {
      uVar7 = param_3 >> (uVar6 & 0xff);
      bVar8 = CARRY4(uVar7,param_1);
      uVar7 = uVar7 + param_1;
      uVar5 = uVar4 << (uVar1 & 0xff);
      param_1 = uVar5 + uVar7;
      param_2 = param_2 + bVar8 + (uVar4 >> (uVar6 & 0xff)) + (uint)CARRY4(uVar5,uVar7);
      if (param_2 >> 0x14 != 0) goto LAB_0800396a;
LAB_0800391a:
      param_2 = param_2 + uVar3;
      param_3 = param_3 << (uVar1 & 0xff);
      if (-1 < (int)param_3) goto LAB_08003948;
      bVar8 = 0xfffffffe < param_1;
      param_1 = param_1 + 1;
      param_2 = param_2 + bVar8;
      if ((param_3 & 0x7fffffff) != 0) goto LAB_08003948;
LAB_0800392a:
      param_1 = param_1 & 0xfffffffe;
    }
    if (param_2 << 1 < 0xffe00000) goto LAB_08003948;
    if ((int)(param_2 + 0xa0000000) < 0) {
      param_2 = 0xfff00000;
    }
    else {
      param_2 = 0x7ff00000;
    }
  }
  param_1 = 0;
LAB_08003948:
  return CONCAT44(param_2,param_1);
}



/* ==== 080039de FUN_080039de ==== */

undefined8 FUN_080039de(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  bool bVar13;
  
  uVar4 = param_1 - param_3;
  if (param_2 <= param_4 && (uint)(param_3 <= param_1) <= param_2 - param_4) {
    uVar11 = (param_2 - param_4) - (uint)(param_1 < param_3) ^ 0x80000000;
    bVar13 = param_1 < uVar4;
    param_1 = param_1 - uVar4;
    param_2 = (param_2 - uVar11) - (uint)bVar13;
    bVar13 = CARRY4(param_3,uVar4);
    param_3 = param_3 + uVar4;
    param_4 = param_4 + uVar11 + (uint)bVar13;
  }
  uVar4 = param_2 >> 0x14;
  uVar11 = uVar4 - (param_4 >> 0x14);
  if ((~uVar4 & 0x7ff) == 0) {
    uVar4 = param_2 * 2 + (uint)(param_1 != 0);
    uVar11 = param_4 * 2 + (uint)(param_3 != 0);
    if ((uVar4 < 0xffe00001) && (uVar11 < 0xffe00001)) {
      if (uVar4 == uVar11) {
        if (param_2 == param_4) goto LAB_08003bae;
      }
      else if (uVar4 != 0xffe00000) {
        param_2 = param_4 ^ 0x80000000;
        goto LAB_08003a9e;
      }
LAB_08003baa:
      param_3 = param_1;
    }
    else {
LAB_08003bae:
      param_3 = 0;
      param_2 = 0x7ff80000;
    }
    goto LAB_08003a9e;
  }
  if ((param_4 >> 0x14 & 0x7ff) == 0) {
    if ((uVar4 & 0x7ff) != 0) goto LAB_08003baa;
    param_3 = 0;
LAB_08003b64:
    param_2 = 0;
    goto LAB_08003a9e;
  }
  uVar8 = uVar4 * 0x100000;
  uVar7 = param_2 & ~uVar8;
  uVar3 = -param_3;
  iVar9 = (-0x100000 - (param_4 & 0xfffff)) - (uint)(param_3 != 0);
  uVar5 = 0x20 - uVar11;
  if (uVar11 < 0x21) {
    uVar12 = uVar3 >> (uVar11 & 0xff);
    uVar1 = uVar12 + param_1;
    uVar10 = iVar9 << (uVar5 & 0xff);
    uVar2 = uVar10 + uVar1;
    iVar9 = uVar7 + CARRY4(uVar12,param_1) + (iVar9 >> (uVar11 & 0xff)) + (uint)CARRY4(uVar10,uVar1);
    if (-1 < iVar9) goto LAB_08003a4a;
LAB_08003a78:
    bVar13 = CARRY4(uVar2,uVar2);
    uVar2 = uVar2 * 2;
    iVar9 = iVar9 * 2 + (uint)bVar13;
    uVar11 = uVar5 + 1 & 0xff;
    uVar7 = uVar3 << uVar11;
    if (uVar11 == 0 && uVar5 == 0xffffffff || uVar11 != 0 && (uVar3 << uVar11 - 1 & 0x80000000) != 0) {
      uVar2 = uVar2 + 1;
    }
    uVar11 = iVar9 + uVar4 * 0x200000;
    if ((uVar11 >> 0x14 & 1) == 0) {
      uVar11 = iVar9 + 0x200000;
      if ((uVar11 == 0) && (param_3 = 0, uVar2 == 0)) goto LAB_08003b64;
      uVar4 = uVar4 & 0xfffff7ff;
      iVar9 = uVar4 - 2;
      uVar3 = uVar2;
      if (uVar11 == 0) {
        if (uVar2 >> 0x10 == 0) {
          uVar3 = 0;
          iVar9 = uVar4 - 0x22;
          uVar11 = uVar2;
        }
        else {
          uVar3 = uVar2 << 0x10;
          iVar9 = uVar4 - 0x12;
          uVar11 = uVar2 >> 0x10;
        }
      }
      iVar6 = 0;
      uVar4 = uVar11;
      if (uVar11 >> 0xd == 0) {
        uVar4 = uVar11 << 8;
        iVar6 = 8;
        if ((uVar11 & 0xffffff) >> 5 == 0) {
          uVar4 = uVar11 << 0xd;
          iVar6 = 0xd;
        }
      }
      if (uVar4 >> 0x11 == 0) {
        uVar4 = uVar4 << 4;
        iVar6 = iVar6 + 4;
      }
      if (uVar4 >> 0x13 == 0) {
        uVar4 = uVar4 << 2;
        iVar6 = iVar6 + 2;
      }
      if (uVar4 >> 0x14 == 0) {
        uVar4 = uVar4 << 1;
        iVar6 = iVar6 + 1;
      }
      param_2 = (uVar3 >> (0x20U - iVar6 & 0xff) | uVar4) + (param_2 & 0x80000000) + (iVar9 - iVar6) * 0x100000;
      param_3 = uVar3 << iVar6;
      if (-1 < iVar9 - iVar6) goto LAB_08003a9e;
      param_2 = param_2 + 0x60000000;
LAB_08003b52:
      param_2 = param_2 & 0x80000000;
      param_3 = 0;
      goto LAB_08003a9e;
    }
    if (uVar11 >> 0x15 == 0) {
      param_3 = uVar2 >> 1 | (uint)bVar13 * -0x80000000;
      param_2 = (iVar9 >> 1) + uVar8;
      if (param_2 * 2 == 0) {
        if (param_3 == 0) goto LAB_08003b64;
      }
      else if (0x1fffff < param_2 * 2) goto LAB_08003a9e;
      goto LAB_08003b52;
    }
    param_2 = iVar9 + uVar8;
    uVar4 = uVar7 >> 0x1f;
  }
  else {
    uVar3 = (iVar9 * 2 + (uint)CARRY4(uVar3,uVar3)) * 2;
    if (param_3 * -2 != 0) {
      uVar3 = uVar3 + 1;
    }
    uVar5 = 0x1e - (uVar11 - 0x20);
    if ((int)uVar5 < 1) {
      param_2 = uVar7 + uVar8;
      param_3 = param_1;
      goto LAB_08003a9e;
    }
    uVar11 = iVar9 >> (uVar11 - 0x20 & 0xff);
    uVar2 = uVar11 + param_1;
    iVar9 = ((int)uVar11 >> 0x1f) + uVar7 + (uint)CARRY4(uVar11,param_1);
    if (iVar9 < 0) goto LAB_08003a78;
LAB_08003a4a:
    param_2 = iVar9 + uVar8;
    uVar7 = uVar3 << (uVar5 & 0xff);
    param_3 = uVar2;
    if (-1 < (int)uVar7) goto LAB_08003a9e;
    uVar4 = 1;
  }
  param_3 = uVar2 + uVar4;
  if (CARRY4(uVar2,uVar4)) {
    param_2 = param_2 + 1;
  }
  else if (uVar7 == 0x80000000) {
    param_3 = param_3 & 0xfffffffe;
  }
LAB_08003a9e:
  return CONCAT44(param_2,param_3);
}



/* ==== 08003bb4 FUN_08003bb4 ==== */

void FUN_08003bb4(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

{
  if ((int)(param_2 ^ param_4) < 0) {
    FUN_080039de();
    return;
  }
  FUN_080038bc();
  return;
}



/* ==== 08003bce FUN_08003bce ==== */

void FUN_08003bce(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

{
  if ((int)(param_2 ^ param_4) < 0) {
    FUN_080038bc();
    return;
  }
  FUN_080039de();
  return;
}



/* ==== 08003be4 FUN_08003be4 ==== */

void FUN_08003be4(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

{
  if ((int)(param_2 ^ 0x80000000 ^ param_4) < 0) {
    FUN_080039de();
    return;
  }
  FUN_080038bc();
  return;
}



/* ==== 08003c14 FUN_08003c14 ==== */

/* WARNING: Removing unreachable block (ram,0x08003cb8) */

undefined8 FUN_08003c14(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  bool bVar24;
  bool bVar25;
  uint local_40;
  uint local_38;
  uint local_34;
  
  uVar9 = 0x7ff0000;
  uVar5 = param_2 >> 4 & 0x7ff0000;
  uVar17 = param_4 >> 4 & 0x7ff0000;
  bVar24 = (~uVar5 & 0x7ff0000) == 0;
  do {
    if (bVar24) {
      uVar9 = param_2 * 2 + (uint)CARRY4(param_1,param_1);
      if ((0xffdfffff < uVar9 && (uint)((param_1 & 0x7fffffff) == 0) <= -uVar9 - 0x200000) ||
         (uVar9 = param_4 * 2 + (uint)CARRY4(param_3,param_3), 0xffdfffff < uVar9 && (uint)((param_3 & 0x7fffffff) == 0) <= -uVar9 - 0x200000))
      goto LAB_08003fe8;
      if ((param_2 & 0x7fffffff) != 0x7ff00000) goto LAB_08003fe0;
      if ((param_4 & 0x7fffffff) == 0x7ff00000) goto LAB_08003fe8;
      if ((int)(param_4 ^ param_2) < 0) {
        param_2 = param_2 | 0x80000000;
      }
      else {
        param_2 = param_2 & 0x7fffffff;
      }
      goto LAB_08003fa0;
    }
    uVar10 = uVar9 & ~uVar17;
    bVar24 = true;
    uVar9 = 0;
  } while (uVar10 == 0);
  bVar24 = uVar17 == 0;
  while (!bVar24) {
    bVar24 = true;
    if (uVar5 != 0) goto code_r0x08003c34;
  }
  if ((param_2 & 0x7ff00000) != 0) {
    param_2 = (param_2 ^ param_4 | 0x7fffffff) ^ 0xfffff;
    goto LAB_0800401a;
  }
  if ((param_4 & 0x7ff00000) != 0) goto LAB_08003fe0;
LAB_08003fe8:
  param_1 = 0;
  param_2 = 0x7ff80000;
LAB_08003fa0:
  return CONCAT44(param_2,param_1);
LAB_08003fe0:
  param_2 = (param_2 ^ param_4) & 0x80000000;
LAB_0800401a:
  param_1 = 0;
  goto LAB_08003fa0;
code_r0x08003c34:
  iVar1 = (int)(param_2 ^ param_4) >> 0x1f;
  iVar6 = ((-iVar1 | uVar5) - uVar17) + 0x3fc0000;
  uVar5 = param_2 << 0xb | param_1 >> 0x15 | 0x80000000;
  uVar7 = param_4 << 0xb | param_3 >> 0x15 | 0x80000000;
  uVar9 = uVar7 >> 0x10;
  uVar17 = (param_3 & 0x1fffff) >> 5;
  uVar4 = uVar7 & ~(uVar9 << 0x10);
  uVar3 = param_3 << 0xb & ~(uVar17 << 0x10);
  uVar10 = (uint)(byte)(&DAT_08014a30)[uVar7 >> 0x18];
  iVar2 = ((0x800000 - (uVar10 * uVar9 + uVar10)) * uVar10 >> 0x13) + 2;
  uVar10 = 0x20000000 - (iVar2 * (uVar7 >> 0xd) + iVar2);
  uVar7 = uVar10 >> 0x10;
  uVar10 = iVar2 * uVar7 + (iVar2 * (uVar10 & ~(uVar7 << 0x10)) >> 0x10) >> 6;
  uVar20 = (param_1 & 0x1fffff) << 10 | (param_1 >> 0x15) << 0x1f;
  uVar7 = (uVar5 >> 0x10) * uVar10 >> 0x10;
  uVar11 = uVar20 - uVar17 * uVar7;
  local_34 = uVar4 * uVar7 >> 0x10;
  uVar12 = uVar3 * uVar7;
  local_38 = uVar12 >> 0x10 | uVar4 * uVar7 * 0x10000;
  if ((uVar12 & 0xffff) != 0) {
    bVar24 = 0xfffffffe < local_38;
    local_38 = local_38 + 1;
    local_34 = local_34 + bVar24;
  }
  uVar13 = uVar11 - local_38;
  uVar11 = ((((uVar5 >> 1) - uVar9 * uVar7) - (uint)(uVar20 < uVar17 * uVar7)) - local_34) - (uint)(uVar11 < local_38);
  uVar5 = (uVar11 >> 2) * uVar10 >> 0x10;
  local_34 = uVar9 * uVar5 >> 0xd;
  uVar20 = uVar17 * uVar5;
  local_38 = uVar20 >> 0xd | uVar9 * uVar5 * 0x80000;
  uVar8 = uVar12 * -0x10000 + uVar20 * -0x80000;
  if (uVar12 * -0x10000 < uVar20 * 0x80000) {
    bVar24 = 0xfffffffe < local_38;
    local_38 = local_38 + 1;
    local_34 = local_34 + bVar24;
  }
  bVar24 = uVar13 < local_38;
  uVar13 = uVar13 - local_38;
  iVar2 = uVar11 - local_34;
  local_34 = uVar4 * uVar5 >> 0x1d;
  uVar11 = uVar3 * uVar5;
  local_38 = uVar11 >> 0x1d | uVar4 * uVar5 * 8;
  if (uVar8 < uVar11 * 8) {
    bVar25 = 0xfffffffe < local_38;
    local_38 = local_38 + 1;
    local_34 = local_34 + bVar25;
  }
  uVar12 = uVar13 - local_38;
  uVar21 = uVar12 * 0x4000000 | uVar8 + uVar11 * -8 >> 6;
  uVar11 = (((iVar2 - (uint)bVar24) - local_34) - (uint)(uVar13 < local_38)) * 0x4000000 | uVar12 >> 6;
  uVar12 = (uVar11 >> 0xf) * uVar10;
  uVar20 = uVar12 >> 0x10;
  uVar8 = uVar21 - uVar17 * uVar20;
  local_34 = uVar4 * uVar20 >> 0x10;
  uVar13 = uVar3 * uVar20;
  local_38 = uVar13 >> 0x10 | uVar4 * uVar20 * 0x10000;
  if ((uVar13 & 0xffff) != 0) {
    bVar24 = 0xfffffffe < local_38;
    local_38 = local_38 + 1;
    local_34 = local_34 + bVar24;
  }
  uVar14 = uVar8 - local_38;
  uVar8 = (((uVar11 - uVar9 * uVar20) - (uint)(uVar21 < uVar17 * uVar20)) - local_34) - (uint)(uVar8 < local_38);
  uVar11 = (uVar8 >> 2) * uVar10 >> 0x10;
  uVar10 = uVar9 * uVar11 >> 0xd;
  uVar15 = uVar17 * uVar11;
  uVar21 = uVar15 >> 0xd | uVar9 * uVar11 * 0x80000;
  uVar16 = uVar13 * -0x10000 + uVar15 * -0x80000;
  if (uVar13 * -0x10000 < uVar15 * 0x80000) {
    bVar24 = 0xfffffffe < uVar21;
    uVar21 = uVar21 + 1;
    uVar10 = uVar10 + bVar24;
  }
  uVar22 = uVar14 - uVar21;
  uVar18 = uVar4 * uVar11 >> 0x1d;
  uVar15 = uVar3 * uVar11;
  uVar13 = uVar15 >> 0x1d | uVar4 * uVar11 * 8;
  if (uVar16 < uVar15 * 8) {
    bVar24 = 0xfffffffe < uVar13;
    uVar13 = uVar13 + 1;
    uVar18 = uVar18 + bVar24;
  }
  uVar23 = uVar22 - uVar13;
  uVar19 = uVar11 * 0x200 + uVar20 * 0x400000;
  uVar15 = uVar23 * 0x4000000 | uVar16 + uVar15 * -8 >> 6;
  uVar4 = uVar9 << 0x10 | uVar4;
  uVar9 = uVar15 * 2;
  uVar3 = uVar17 << 0x10 | uVar3;
  uVar10 = (((((uVar8 - uVar10) - (uint)(uVar14 < uVar21)) - uVar18) - (uint)(uVar22 < uVar13)) * 0x4000000 | uVar23 >> 6) * 2 +
           (uint)CARRY4(uVar15,uVar15);
  uVar8 = (uVar10 - uVar4) - (uint)(uVar9 < uVar3);
  uVar17 = uVar10;
  if (uVar8 < uVar10) {
    uVar17 = uVar8;
    uVar9 = uVar9 - uVar3;
  }
  local_40 = (uint)(uVar8 < uVar10);
  uVar10 = uVar9 * 2;
  uVar9 = uVar17 * 2 + (uint)CARRY4(uVar9,uVar9);
  iVar2 = local_40 * 2;
  uVar8 = (uVar9 - uVar4) - (uint)(uVar10 < uVar3);
  if (((int)uVar17 < 0) || (uVar8 < uVar9)) {
    iVar2 = iVar2 + 1;
    uVar9 = uVar8;
    uVar10 = uVar10 - uVar3;
  }
  uVar17 = uVar10 * 2;
  uVar10 = uVar9 * 2 + (uint)CARRY4(uVar10,uVar10);
  iVar2 = iVar2 * 2;
  uVar4 = (uVar10 - uVar4) - (uint)(uVar17 < uVar3);
  if (((int)uVar9 < 0) || (uVar4 < uVar10)) {
    iVar2 = iVar2 + 1;
    uVar10 = uVar4;
    uVar17 = uVar17 - uVar3;
  }
  if (uVar10 != 0 || uVar17 != 0) {
    uVar19 = uVar19 | 1;
  }
  param_1 = 0;
  uVar9 = iVar2 * 0x200 + uVar19;
  uVar5 = uVar7 * 0x10000 + uVar5 * 8 + (uVar12 >> 0x1a) + (uint)CARRY4(uVar11 * 0x200,uVar20 * 0x400000) + (uint)CARRY4(iVar2 * 0x200,uVar19);
  iVar2 = 2;
  if (-1 < (int)uVar5) {
    bVar24 = CARRY4(uVar9,uVar9);
    uVar9 = uVar9 * 2;
    iVar2 = 1;
    uVar5 = uVar5 * 2 + (uint)bVar24;
  }
  uVar17 = (uVar5 >> 0xb) + (iVar2 + (iVar6 >> 0x10)) * 0x100000;
  uVar5 = uVar9 >> 0xb | uVar5 << 0x15;
  param_2 = iVar1 * -0x80000000 ^ uVar17;
  if ((uVar9 * 0x200000 != 0) && ((uVar9 * 0x200000 & 0x80000000) != 0)) {
    bVar24 = 0xfffffffe < uVar5;
    uVar5 = uVar5 + 1;
    param_2 = param_2 + bVar24;
    if ((uVar9 & 0x3ff) == 0) {
      uVar5 = uVar5 & 0xfffffffe;
    }
  }
  if ((((int)uVar17 < 0) || ((uVar17 & 0x7ff00000) == 0)) || ((~uVar17 & 0x7ff00000) == 0)) {
    if (iVar6 < 0x4000001) {
      param_2 = param_2 + 0x60000000 & 0x80000000;
    }
    else {
      param_2 = (param_2 + 0xa0000000 | 0x7fffffff) ^ 0xfffff;
    }
  }
  else {
    param_1 = uVar5;
  }
  goto LAB_08003fa0;
}



/* ==== 08004044 FUN_08004044 ==== */

void FUN_08004044(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  FUN_08003c14(param_3,param_4,param_1,param_2);
  return;
}



/* ==== 0800405c FUN_0800405c ==== */

uint FUN_0800405c(uint param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = param_1 >> 0x15 | param_2 << 0xb;
  uVar3 = param_2 >> 0x14;
  if ((uVar3 == 0) || (uVar2 = uVar2 | 0x80000000, -1 < (int)uVar3)) {
    uVar3 = 0x41e - uVar3;
    if (0 < (int)uVar3) {
      if ((int)uVar3 < 0x100) {
        return uVar2 >> (uVar3 & 0xff);
      }
      return 0;
    }
  }
  else {
    if ((uVar3 & 0x7ff) == 0) {
      uVar2 = param_1 >> 0x15 | param_2 << 0xb & 0x7fffffffU;
    }
    uVar3 = 0x41e - (uVar3 & 0x7ff);
    if (-1 < (int)uVar3) {
      uVar2 = uVar2 >> (uVar3 & 0xff);
      uVar1 = -uVar2;
      if (0xff < (int)uVar3) {
        return 0;
      }
      if (uVar2 == 0 || (int)uVar1 < 0) {
        return uVar1;
      }
    }
  }
  if (param_2 * 2 + (uint)(param_1 != 0) < 0xffe00001) {
    return ~(param_2 >> 0x1f) ^ 0x80000000;
  }
  return 0;
}



/* ==== 080040c8 FUN_080040c8 ==== */

uint FUN_080040c8(uint param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  uVar1 = param_1 >> 0x15 | param_2 << 0xb;
  iVar2 = param_2 >> 0x14;
  if ((iVar2 == 0) || (uVar1 = uVar1 | 0x80000000, -1 < iVar2)) {
    uVar3 = 0x41e - iVar2;
    if ((int)uVar3 < 0) {
      if (param_2 * 2 + (uint)(param_1 != 0) < 0xffe00001) {
        return ~(param_2 >> 0x1f);
      }
    }
    else if ((int)uVar3 < 0x100) {
      return uVar1 >> (uVar3 & 0xff);
    }
  }
  return 0;
}



/* ==== 08004152 FUN_08004152 ==== */

undefined8 FUN_08004152(uint param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = param_1 & 0x80000000;
  if (uVar1 != 0) {
    param_1 = -param_1;
  }
  iVar2 = 0x1f;
  if (param_1 >> 0x10 == 0) {
    iVar2 = 0xf;
    param_1 = param_1 << 0x10;
    if (param_1 == 0) {
      return 0;
    }
  }
  if (param_1 >> 0x18 == 0) {
    param_1 = param_1 << 8;
    iVar2 = iVar2 + -8;
  }
  if (param_1 >> 0x1c == 0) {
    param_1 = param_1 << 4;
    iVar2 = iVar2 + -4;
  }
  if (param_1 >> 0x1e == 0) {
    param_1 = param_1 << 2;
    iVar2 = iVar2 + -2;
  }
  if (-1 < (int)param_1) {
    param_1 = param_1 << 1;
    iVar2 = iVar2 + -1;
  }
  return CONCAT44(((int)param_1 >> 0xb) + iVar2 * 0x100000 + (uVar1 | 0x40000000),param_1 << 0x15);
}



/* ==== 08004162 FUN_08004162 ==== */

undefined8 FUN_08004162(uint param_1)

{
  int iVar1;
  
  iVar1 = 0x1f;
  if (param_1 >> 0x10 == 0) {
    iVar1 = 0xf;
    param_1 = param_1 << 0x10;
    if (param_1 == 0) {
      return 0;
    }
  }
  if (param_1 >> 0x18 == 0) {
    param_1 = param_1 << 8;
    iVar1 = iVar1 + -8;
  }
  if (param_1 >> 0x1c == 0) {
    param_1 = param_1 << 4;
    iVar1 = iVar1 + -4;
  }
  if (param_1 >> 0x1e == 0) {
    param_1 = param_1 << 2;
    iVar1 = iVar1 + -2;
  }
  if (-1 < (int)param_1) {
    param_1 = param_1 << 1;
    iVar1 = iVar1 + -1;
  }
  return CONCAT44(((int)param_1 >> 0xb) + iVar1 * 0x100000 + 0x40000000,param_1 << 0x15);
}



/* ==== 08004168 FUN_08004168 ==== */

undefined8 FUN_08004168(uint param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  uint uVar19;
  bool bVar20;
  
  uVar6 = 0x7ff0000;
  bVar20 = (~(param_2 >> 4) & 0x7ff0000) == 0;
  do {
    if (bVar20) {
      uVar6 = param_2 * 2 + (uint)CARRY4(param_1,param_1);
      if ((((uVar6 < 0xffe00000 || -uVar6 - 0x200000 < (uint)((param_1 & 0x7fffffff) == 0)) &&
           (uVar6 = param_4 * 2 + (uint)CARRY4(param_3,param_3), uVar6 < 0xffe00000 || -uVar6 - 0x200000 < (uint)((param_3 & 0x7fffffff) == 0))) &&
          (0x1fffff < param_2 << 1)) && (0x1fffff < param_4 << 1)) {
        uVar6 = 0;
        uVar8 = (param_2 ^ param_4) & 0x80000000 | 0x7ff00000;
      }
      else {
        uVar6 = 0;
        uVar8 = 0x7ff80000;
      }
      goto LAB_0800434c;
    }
    bVar20 = true;
  } while ((~(param_4 >> 4) & 0x7ff0000) == 0);
  iVar1 = (int)(param_2 ^ param_4) >> 0x1f;
  uVar8 = param_4 >> 4 & 0x7ff0000;
  bVar20 = uVar8 == 0;
  do {
    if (bVar20) {
      uVar6 = 0;
      uVar8 = iVar1 * -0x80000000;
      goto LAB_0800434c;
    }
    uVar6 = uVar6 << 4;
    bVar20 = true;
  } while ((param_2 & uVar6) == 0);
  iVar9 = uVar8 + (-iVar1 | param_2 >> 4 & 0x7ff0000) + -0x3fc0000;
  uVar4 = param_4 & 0x1fffff | 0x100000;
  uVar8 = param_2 & 0x1fffff | 0x100000;
  uVar6 = uVar8 >> 10;
  uVar8 = (uVar8 << 4 | param_1 >> 0x1c) & ~(uVar6 << 0xe);
  uVar2 = (param_1 & 0xfffffff) >> 0xe;
  uVar10 = param_1 & 0xfffffff & ~(uVar2 << 0xe);
  uVar5 = uVar4 >> 10;
  uVar14 = (uVar4 << 4 | param_3 >> 0x1c) & ~(uVar5 << 0xe);
  uVar4 = (param_3 & 0xfffffff) >> 0xe;
  uVar18 = param_3 & 0xfffffff & ~(uVar4 << 0xe);
  uVar19 = ((uVar4 + uVar18) * (uVar2 + uVar10) - uVar4 * uVar2) - uVar18 * uVar10;
  uVar15 = uVar18 * uVar10 * 0x10;
  iVar16 = (uVar19 >> 0xe) + uVar4 * uVar2;
  uVar19 = uVar19 * 0x40000;
  if (CARRY4(uVar15,uVar19)) {
    iVar16 = iVar16 + 1;
  }
  uVar7 = iVar16 << 1;
  if (uVar15 + uVar19 != 0) {
    uVar7 = uVar7 | 1;
  }
  uVar15 = uVar14 * uVar10 * 2 + uVar18 * uVar8 * 2 + uVar7;
  uVar19 = uVar5 * uVar2;
  uVar2 = ((uVar5 + uVar14) * (uVar2 + uVar10) - uVar14 * uVar10) - uVar19;
  uVar10 = uVar4 * uVar6;
  uVar4 = ((uVar6 + uVar8) * (uVar4 + uVar18) - uVar18 * uVar8) - uVar10;
  if ((uVar15 & 0x1f) == 0) {
    uVar15 = uVar15 >> 5;
  }
  else {
    uVar15 = uVar15 >> 5 | 1;
  }
  uVar18 = uVar19 * 0x1000000 + uVar15;
  uVar7 = uVar10 * 0x1000000 + uVar18;
  uVar11 = uVar2 * 0x400;
  uVar12 = uVar11 + uVar7;
  uVar3 = uVar4 * 0x400;
  uVar13 = uVar3 + uVar12;
  uVar4 = (uVar4 >> 0x16) +
          (uVar2 >> 0x16) + (uVar10 >> 8) + (uVar19 >> 8) + (uint)CARRY4(uVar19 * 0x1000000,uVar15) + (uint)CARRY4(uVar10 * 0x1000000,uVar18) +
          (uint)CARRY4(uVar11,uVar7) + (uint)CARRY4(uVar3,uVar12);
  uVar2 = uVar5 * uVar6;
  uVar10 = uVar14 * uVar8;
  uVar6 = ((uVar5 + uVar14) * (uVar6 + uVar8) - uVar2) - uVar10;
  uVar8 = uVar6 * 0x40;
  uVar5 = uVar8 + uVar4;
  uVar19 = uVar2 * 0x100000 + uVar5;
  uVar8 = (uVar2 >> 0xc) + (uVar6 >> 0x1a) + (uint)CARRY4(uVar8,uVar4) + (uint)CARRY4(uVar2 * 0x100000,uVar5);
  uVar4 = uVar10 * 0x1000000 + uVar13;
  uVar2 = (uVar10 >> 8) + uVar19 + (uint)CARRY4(uVar10 * 0x1000000,uVar13);
  if (uVar2 < uVar19) {
    uVar8 = uVar8 + 1;
  }
  if (uVar8 < 0x200) {
    iVar16 = 0x14;
    iVar17 = -4;
  }
  else {
    iVar16 = 0x15;
    iVar17 = -3;
  }
  uVar19 = 0x20 - iVar16;
  uVar5 = iVar17 + (iVar9 >> 0x10);
  uVar6 = uVar4 >> iVar16 | uVar2 << (uVar19 & 0xff);
  uVar8 = (uVar2 >> iVar16 | uVar8 << (uVar19 & 0xff)) + uVar5 * 0x100000 ^ iVar1 * -0x80000000;
  uVar4 = uVar4 << (uVar19 & 0xff);
  if ((uVar4 != 0) && ((uVar4 & 0x80000000) != 0)) {
    bVar20 = 0xfffffffe < uVar6;
    uVar6 = uVar6 + 1;
    uVar8 = uVar8 + bVar20;
    if ((uVar4 & 0x7fffffff) == 0) {
      uVar6 = uVar6 & 0xfffffffe;
    }
  }
  if (0x7fd < uVar5) {
    if (iVar9 < 0x4000000) {
      uVar8 = uVar8 + 0x60000000 & 0x80000000;
    }
    else {
      uVar8 = (uVar8 + 0xa0000000 | 0x7fffffff) ^ 0xfffff;
    }
    uVar6 = 0;
  }
LAB_0800434c:
  return CONCAT44(uVar8,uVar6);
}



/* ==== 080043b0 FUN_080043b0 ==== */

longlong FUN_080043b0(int param_1,uint param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = (param_2 & 0x7fffffff) >> 0x14;
  uVar2 = 0x7ff;
  iVar1 = 0;
  if ((((uVar3 == 0) || (uVar2 = uVar3 ^ 0x7ff, uVar2 == 0)) || ((int)uVar2 <= param_3)) || (param_3 <= (int)-uVar3)) {
    if (uVar3 == 0) {
      return (ulonglong)(param_2 & 0x80000000) << 0x20;
    }
    if (uVar2 == 0) {
      if (param_1 == 0 && (param_2 & 0xfffff) == 0) {
        return CONCAT44(param_2,param_1);
      }
      return 0x7ff8000000000000;
    }
    param_2 = param_2 & 0x80000000;
    if (-1 < param_3) {
      return (ulonglong)(param_2 | 0x7ff00000) << 0x20;
    }
  }
  else {
    param_2 = param_2 + param_3 * 0x100000;
    iVar1 = param_1;
  }
  return CONCAT44(param_2,iVar1);
}



/* ==== 08004410 FUN_08004410 ==== */

longlong FUN_08004410(uint param_1)

{
  int iVar1;
  int iVar2;
  
  if (param_1 * 2 + 0x1000000 >> 0x19 != 0) {
    iVar1 = (int)param_1 >> 3;
    iVar2 = iVar1 + 0x38000000;
    if (iVar1 < 0) {
      iVar2 = iVar1 + -0x38000000;
    }
    return CONCAT44(iVar2,param_1 << 0x1d);
  }
  if ((int)((param_1 + 0x800000) * 0x100) < 0) {
    if (param_1 * 2 != 0) {
      return (ulonglong)(param_1 & 0x80000000) << 0x20;
    }
  }
  else {
    if ((param_1 & 0x7fffff) != 0) {
      return 0x7ff8000000000000;
    }
    param_1 = param_1 | 0x700000;
  }
  return (ulonglong)param_1 << 0x20;
}



/* ==== 08004464 FUN_08004464 ==== */

uint FUN_08004464(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  
  uVar8 = param_1 >> 7 & 0xff0000 | 0x100;
  uVar1 = param_1 ^ param_2;
  uVar3 = param_1 >> 7 & 0xff0000;
  uVar5 = param_2 >> 7 & 0xff0000;
  if ((((uVar3 != 0) && (uVar5 != 0)) && (uVar3 != 0xff0000)) && (uVar5 != 0xff0000)) {
    if ((int)uVar1 < 0) {
      uVar3 = uVar8;
    }
    uVar8 = param_2 & 0xffffff | 0x800000;
    uVar1 = param_1 & 0xffffff | 0x800000;
    iVar4 = (uVar3 - uVar5) + 0x7d0000;
    iVar6 = (uint)(byte)(&UNK_08014baf)[-(uVar8 >> 0x11)] * 2;
    uVar3 = (iVar4 >> 0x10) + iVar4;
    if (uVar1 < uVar8) {
      uVar1 = uVar1 << 1;
    }
    else {
      uVar3 = uVar3 + 1;
    }
    uVar5 = -uVar8;
    iVar4 = (iVar6 * ((int)(iVar6 * uVar5) >> 4) >> 0x15) + (uint)(byte)(&UNK_08014baf)[-(uVar8 >> 0x11)] * 0x100;
    uVar2 = iVar4 * (uVar1 >> 8) >> 0x14;
    uVar1 = uVar2 * uVar5 + uVar1 * 0x800;
    uVar7 = iVar4 * (uVar1 >> 8) >> 0x13;
    iVar4 = uVar2 * 0x1000 + uVar7;
    uVar1 = uVar7 * uVar5 + uVar1 * 0x1000;
    if (uVar8 <= uVar1) {
      uVar1 = uVar1 + uVar5;
      iVar4 = iVar4 + 1;
    }
    uVar2 = uVar3 * 0x800000 + iVar4;
    if (((uVar1 != 0) && (CARRY4(uVar5,uVar1 * 2))) && (uVar2 = uVar2 + 1, uVar1 * 2 == uVar8)) {
      uVar2 = uVar2 & 0xfffffffe;
    }
    if (0xfbffff < uVar3) {
      if ((int)uVar3 < 1) {
        if ((uVar3 & 0xff) >> 4 != 0) {
          uVar2 = uVar2 + 0x60000000 & 0x80000000;
        }
      }
      else if (uVar2 * 2 + 0x1000000 < 0xfe000000) {
        if ((int)(uVar2 + 0xa0000000) < 0) {
          return 0xff800000;
        }
        return 0x7f800000;
      }
    }
    return uVar2;
  }
  if ((int)uVar1 < 0) {
    uVar3 = uVar8;
  }
  uVar8 = 0x7fc00000;
  if ((uVar3 < 0xff0000) && (uVar5 < 0xff0000)) {
    if (uVar5 == 0) {
      if (uVar3 >> 0x10 == 0) {
        return 0x7fc00000;
      }
      return (uVar3 | 0xff) << 0x17;
    }
    uVar8 = uVar1 & 0x80000000;
  }
  else if (((param_1 * 2 < 0xff000001) && (param_2 = param_2 * 2, param_2 < 0xff000001)) && ((param_1 * 2 != 0xff000000 || (param_2 != 0xff000000))))
  {
    if (param_2 == 0xff000000) {
      param_1 = 0;
    }
    else {
      param_1 = param_1 & 0x7fffffff;
    }
    return uVar3 << 0x17 | param_1;
  }
  return uVar8;
}



/* ==== 080045c4 FUN_080045c4 ==== */

uint FUN_080045c4(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = param_1 << 8;
  uVar2 = (int)param_1 >> 0x17;
  if ((uVar2 == 0) || (uVar1 = uVar1 | 0x80000000, -1 < (int)uVar2)) {
    if ((int)(0x9e - uVar2) < 1) {
LAB_080045fa:
      if (param_1 * 2 < 0xff000001) {
        return ~((int)param_1 >> 0x1f) ^ 0x80000000;
      }
      return 0;
    }
    uVar1 = uVar1 >> (0x9e - uVar2 & 0xff);
  }
  else {
    if ((uVar2 & 0xff) == 0) {
      uVar1 = (param_1 & 0x7fffff) << 8;
    }
    uVar2 = 0x9e - (uVar2 & 0xff);
    if (((int)uVar2 < 0) || (uVar2 = uVar1 >> (uVar2 & 0xff), uVar1 = -uVar2, uVar2 != 0 && -1 < (int)uVar1)) goto LAB_080045fa;
  }
  return uVar1;
}



/* ==== 08004610 FUN_08004610 ==== */

uint FUN_08004610(int param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = param_1 << 8;
  iVar2 = param_1 >> 0x17;
  if ((iVar2 == 0) || (uVar1 = uVar1 | 0x80000000, -1 < iVar2)) {
    if (-1 < (int)(0x9eU - iVar2)) {
      return uVar1 >> (0x9eU - iVar2 & 0xff);
    }
    if ((uint)(param_1 * 2) < 0xff000001) {
      return ~(param_1 >> 0x1f);
    }
  }
  return 0;
}



/* ==== 08004688 FUN_08004688 ==== */

uint FUN_08004688(uint param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = param_1 & 0x80000000;
  if (uVar1 != 0) {
    param_1 = -param_1;
  }
  iVar2 = 0x1f;
  if (param_1 >> 0x10 == 0) {
    iVar2 = 0xf;
    param_1 = param_1 << 0x10;
    if (param_1 == 0) {
      return 0;
    }
  }
  if (param_1 >> 0x18 == 0) {
    param_1 = param_1 << 8;
    iVar2 = iVar2 + -8;
  }
  if (param_1 >> 0x1c == 0) {
    param_1 = param_1 << 4;
    iVar2 = iVar2 + -4;
  }
  if (param_1 >> 0x1e == 0) {
    param_1 = param_1 << 2;
    iVar2 = iVar2 + -2;
  }
  if (-1 < (int)param_1) {
    param_1 = param_1 << 1;
    iVar2 = iVar2 + -1;
  }
  uVar1 = ((int)param_1 >> 8) + iVar2 * 0x800000 + (uVar1 | 0x40000000);
  if (((param_1 & 0x80) != 0) && (uVar1 = uVar1 + 1, (param_1 & 0x7f) == 0)) {
    uVar1 = uVar1 & 0xfffffffe;
  }
  return uVar1;
}



/* ==== 08004698 FUN_08004698 ==== */

uint FUN_08004698(uint param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0x1f;
  if (param_1 >> 0x10 == 0) {
    iVar2 = 0xf;
    param_1 = param_1 << 0x10;
    if (param_1 == 0) {
      return 0;
    }
  }
  if (param_1 >> 0x18 == 0) {
    param_1 = param_1 << 8;
    iVar2 = iVar2 + -8;
  }
  if (param_1 >> 0x1c == 0) {
    param_1 = param_1 << 4;
    iVar2 = iVar2 + -4;
  }
  if (param_1 >> 0x1e == 0) {
    param_1 = param_1 << 2;
    iVar2 = iVar2 + -2;
  }
  if (-1 < (int)param_1) {
    param_1 = param_1 << 1;
    iVar2 = iVar2 + -1;
  }
  uVar1 = ((int)param_1 >> 8) + iVar2 * 0x800000 + 0x40000000;
  if (((param_1 & 0x80) != 0) && (uVar1 = uVar1 + 1, (param_1 & 0x7f) == 0)) {
    uVar1 = uVar1 & 0xfffffffe;
  }
  return uVar1;
}



/* ==== 080046a8 FUN_080046a8 ==== */

void FUN_080046a8(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_080048e8();
  *puVar1 = param_1;
  return;
}



/* ==== 080046b4 FUN_080046b4 ==== */

undefined4 FUN_080046b4(uint *param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  if ((int)(*param_1 << 0x1a) < 0) {
    uVar1 = param_1[7];
    *param_1 = *param_1 & 0xffffffef;
  }
  else {
    uVar1 = 1;
  }
  if (param_2 < (int)uVar1) {
    iVar4 = uVar1 - param_2;
  }
  else {
    iVar4 = 0;
  }
  param_1[6] = param_1[6] - (iVar4 + param_2 + param_4);
  for (iVar3 = 0; iVar3 < param_4; iVar3 = iVar3 + 1) {
    (*(code *)param_1[1])(*(undefined1 *)(param_3 + iVar3),param_1[2]);
    param_1[8] = param_1[8] + 1;
  }
  while (0 < iVar4) {
    (*(code *)param_1[1])(0x30,param_1[2]);
    param_1[8] = param_1[8] + 1;
    iVar4 = iVar4 + -1;
  }
  while (0 < param_2) {
    (*(code *)param_1[1])(*(byte *)((int)param_1 + param_2 + 0x23),param_1[2]);
    param_1[8] = param_1[8] + 1;
    param_2 = param_2 + -1;
  }
  if ((int)((uint)(byte)*param_1 << 0x18) < 0) {
    uVar2 = 2;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 0800476e FUN_0800476e ==== */

void FUN_0800476e(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 auStack_40 [4];
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 *local_34;
  undefined4 local_30;
  undefined4 local_2c;
  
  local_2c = 0;
  local_34 = &LAB_08004764_1;
  local_3c = param_4;
  local_38 = param_2;
  local_30 = param_1;
  FUN_080032fc(auStack_40,param_3);
  return;
}



/* ==== 08004794 FUN_08004794 ==== */

void FUN_08004794(undefined1 param_1,undefined4 *param_2)

{
  undefined1 *puVar1;
  
  puVar1 = (undefined1 *)*param_2;
  *puVar1 = param_1;
  *param_2 = puVar1 + 1;
  return;
}



/* ==== 080047b4 FUN_080047b4 ==== */

undefined4 FUN_080047b4(int param_1,undefined4 param_2,undefined1 *param_3)

{
  *(undefined1 *)(param_1 + 0x24) = *param_3;
  *(undefined1 *)(param_1 + 0x25) = 0;
  if (*(int *)(param_1 + 0x14) == 0) {
    FUN_08003368(param_1,(undefined1 *)(param_1 + 0x24),1);
  }
  return 1;
}



/* ==== 080047c4 FUN_080047c4 ==== */

undefined4 FUN_080047c4(int param_1,undefined4 param_2,undefined4 *param_3)

{
  if (*(int *)(param_1 + 0x14) == 0) {
    FUN_08003368(param_1,*param_3,0xffffffff);
  }
  return 1;
}



/* ==== 080047cc FUN_080047cc ==== */

uint FUN_080047cc(uint param_1)

{
  uint uVar1;
  
  uVar1 = param_1 - (param_1 >> 2);
  uVar1 = (uVar1 >> 4) + uVar1;
  uVar1 = (uVar1 >> 8) + uVar1;
  uVar1 = (uVar1 >> 0x10) + uVar1 >> 3;
  for (param_1 = param_1 + uVar1 * -10; 9 < param_1; param_1 = param_1 - 10) {
    uVar1 = uVar1 + 1;
  }
  return uVar1;
}



/* ==== 080047f4 FUN_080047f4 ==== */

uint FUN_080047f4(uint param_1,uint param_2,uint param_3,uint param_4,uint param_5)

{
  uint uVar1;
  bool bVar2;
  byte in_Q;
  
  if (((0xffe00000 < param_2 * 2) || (((param_2 * 2 == 0xffe00000 && (param_1 != 0)) || (0xffe00000 < param_4 * 2)))) ||
     ((param_4 * 2 == 0xffe00000 && (param_3 != 0)))) {
    if ((param_5 & 0xd0000) == 0) {
      uVar1 = FUN_08004920();
      return uVar1;
    }
    uVar1 = FUN_080048f0(0,param_5,param_3,param_4,param_4);
    return uVar1;
  }
  if ((int)(param_2 | param_4) < 0) {
    if (param_4 == param_2) {
      if (param_1 <= param_3) {
        return ((byte)((param_3 == param_1) << 3 | 4U | in_Q) & 0xd) << 0x1b;
      }
      uVar1 = ((byte)((param_3 == param_1) << 3 | in_Q) & 0xd) << 0x1b;
    }
    else {
      uVar1 = ((byte)((param_2 <= param_4) << 2 | in_Q) & 0xd) << 0x1b;
      if (param_2 <= param_4) {
        return uVar1;
      }
    }
    return uVar1 | 0x80000000;
  }
  if (param_2 != param_4) {
    return (uint)(byte)(((int)(param_2 - param_4) < 0) << 4 | (param_4 <= param_2) << 2 | SBORROW4(param_2,param_4) << 1 | in_Q) << 0x1b;
  }
  bVar2 = (int)(param_1 - param_3) < 0;
  if (param_1 == param_3) {
    return (uint)(byte)(bVar2 << 4 | 8U | (param_3 <= param_1) << 2 | SBORROW4(param_1,param_3) << 1 | in_Q) << 0x1b;
  }
  return (uint)(byte)(bVar2 << 4 | (param_3 <= param_1) << 2 | SBORROW4(param_1,param_3) << 1 | in_Q) << 0x1b;
}



/* ==== 08004884 FUN_08004884 ==== */

uint FUN_08004884(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  bool bVar2;
  byte in_Q;
  
  if ((0xff000000 < param_1 * 2) || (0xff000000 < param_2 * 2)) {
    if ((param_3 & 0xd0000) == 0) {
      uVar1 = FUN_08004934();
      return uVar1;
    }
    uVar1 = FUN_080048f0(0,param_3);
    return uVar1;
  }
  if ((int)(param_1 | param_2) < 0) {
    if (param_2 < param_1) {
      uVar1 = ((byte)((param_2 == param_1) << 3 | in_Q) & 0xd) << 0x1b | 0x80000000;
    }
    else {
      uVar1 = ((byte)((param_2 == param_1) << 3 | 4U | in_Q) & 0xd) << 0x1b;
    }
    return uVar1;
  }
  bVar2 = (int)(param_1 - param_2) < 0;
  if (param_1 < param_2) {
    return (uint)(byte)(bVar2 << 4 | (param_1 == param_2) << 3 | SBORROW4(param_1,param_2) << 1 | in_Q) << 0x1b;
  }
  return (uint)(byte)(bVar2 << 4 | (param_1 == param_2) << 3 | 4U | SBORROW4(param_1,param_2) << 1 | in_Q) << 0x1b;
}



/* ==== 080048e8 FUN_080048e8 ==== */

undefined * FUN_080048e8(void)

{
  return &DAT_20007078;
}



/* ==== 080048f0 FUN_080048f0 ==== */

uint FUN_080048f0(undefined4 param_1,uint param_2)

{
  byte in_Q;
  
  if (-1 < (int)(param_2 << 0xb)) {
    return 0;
  }
  if ((param_2 & 0x7ffff) >> 0x10 == 0) {
    return (in_Q & 1) << 0x1b | 0x30000000;
  }
  return ~(param_2 << 0xf) << 1;
}



/* ==== 08004920 FUN_08004920 ==== */

void FUN_08004920(void)

{
  undefined4 in_stack_00000000;
  
  FUN_0800499a(0,0x7ff80000,in_stack_00000000);
  return;
}



/* ==== 08004934 FUN_08004934 ==== */

void FUN_08004934(void)

{
  FUN_0800499a(0x7fc00000);
  return;
}



/* ==== 08004944 FUN_08004944 ==== */

undefined * FUN_08004944(void)

{
  return &DAT_20007078;
}



/* ==== 0800494c FUN_0800494c ==== */

void FUN_0800494c(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 unaff_lr;
  uint *puVar3;
  
  uVar1 = FUN_08004944();
  *(undefined4 *)((uVar1 & 0xfffffff8) + 0x5c) = unaff_lr;
  puVar3 = (uint *)((uVar1 & 0xfffffff8) + 0x58);
  *puVar3 = uVar1;
  FUN_080032b0();
  puVar2 = (undefined4 *)*puVar3;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  puVar2[8] = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0;
  return;
}



/* ==== 0800498a FUN_0800498a ==== */

void FUN_0800498a(undefined4 param_1)

{
  FUN_0800317a(param_1);
  return;
}



/* ==== 0800499a FUN_0800499a ==== */

undefined8 FUN_0800499a(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  
  uVar1 = param_3 & 0xf;
  if (uVar1 == 9) {
    param_1 = FUN_080048f0(8,param_3);
    goto LAB_080049c8;
  }
  if (uVar1 == 10) {
    if (-1 < (int)(param_3 << 0x19)) goto LAB_080049c8;
  }
  else {
    if (uVar1 != 8) goto LAB_080049c8;
    if (-1 < (int)(param_3 << 0x19)) {
      if ((int)(param_3 << 0x1b) < 0) {
        param_2 = (param_1 & 0xfffffff) >> 3 | param_1 & 0xff000000;
        param_1 = param_1 << 0x1d;
      }
      else {
        param_1 = param_1 >> 0x1d | (param_2 & 0xffffff) << 3 | param_2 & 0xff000000;
      }
      goto LAB_080049c8;
    }
  }
  param_1 = 0x80000000;
LAB_080049c8:
  return CONCAT44(param_2,param_1);
}



/* ==== 080049f8 FUN_080049f8 ==== */

void FUN_080049f8(void)

{
  software_bkpt(0xab);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08004a5c FUN_08004a5c ==== */

void FUN_08004a5c(int param_1,int param_2)

{
  undefined8 uVar1;
  
  uVar1 = FUN_08004162(param_1 * 0x100 + param_2);
  FUN_08004168((int)uVar1,(int)((ulonglong)uVar1 >> 0x20),0x33333333,0x4066e333);
  return;
}



/* ==== 08004a78 FUN_08004a78 ==== */

void FUN_08004a78(int param_1,int param_2)

{
  undefined8 uVar1;
  
  uVar1 = FUN_08004162(param_1 * 0x100 + param_2);
  FUN_08004168((int)uVar1,(int)((ulonglong)uVar1 >> 0x20),0xd70a3d71,0x3ff770a3);
  return;
}



/* ==== 08004a94 FUN_08004a94 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_08004a94(undefined4 param_1,uint param_2,ushort *param_3)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 0;
  FUN_08007c74(0x16);
  DAT_40045002 = 8;
  DAT_40045006 = 0;
  DAT_40045000 = DAT_40045000 & 0xfe | 1;
  DAT_40045008 = (undefined1)param_1;
  for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1) {
    DAT_40045000 = DAT_40045000 | 0x80;
    do {
      iVar2 = FUN_08007dd4(0x16);
    } while (iVar2 == 0);
    FUN_08007ae8(0x16);
    *param_3 = _DAT_4004500e;
    iVar4 = (uint)_DAT_4004500e + iVar4;
    param_3 = param_3 + 1;
  }
  uVar1 = FUN_080036e0(iVar4,param_2);
  return CONCAT44(param_1,(uint)uVar1);
}



/* ==== 08004afc FUN_08004afc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08004afc(void)

{
  byte bVar1;
  
  FUN_08007c74(0x16);
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 | 1;
  DAT_40045000 = 0;
  FUN_08007ae8(0x16);
  FUN_08010bac(0x16);
  _DAT_40040050 = _DAT_40040050 | 7;
  DAT_40045002 = 0;
  DAT_40045004 = 0;
  DAT_40045006 = 0;
  DAT_4004500b = 0xff;
  DAT_4004500a = 0;
  DAT_40045000 = 0x29;
  return;
}



/* ==== 08004b64 FUN_08004b64 ==== */

void FUN_08004b64(void)

{
  DAT_40045000 = DAT_40045000 & 0xfe;
  return;
}



/* ==== 08004b74 FUN_08004b74 ==== */

void FUN_08004b74(void)

{
  DAT_40045000 = DAT_40045000 & 0x7f;
  FUN_08007c74(0x16);
  FUN_08007ae8(0x16);
  FUN_08010bac(0x16);
  return;
}



/* ==== 08004be4 FUN_08004be4 ==== */

void FUN_08004be4(void)

{
  DAT_20007044 = DAT_20007044 + 1;
  if ((DAT_20007044 & 0x3f) == 0) {
    DAT_20007047 = 1;
  }
  if ((DAT_20007044 & 0xff) == 0) {
    DAT_20007047 = 2;
  }
  if (999 < DAT_20007044) {
    DAT_20007047 = 3;
    DAT_20007044 = 0;
  }
  return;
}



/* ==== 08004c18 FUN_08004c18 ==== */

byte FUN_08004c18(void)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  
  bVar3 = 0;
  FUN_08009fe4();
  FUN_0800a024();
  FUN_0800af38(8);
  bVar2 = 0;
  do {
    FUN_08009fd8();
    FUN_08006ed2();
    iVar1 = FUN_0800926c(3,8);
    bVar3 = bVar3 << 1 | iVar1 != 0;
    FUN_08009fe4();
    FUN_08006ed2();
    bVar2 = bVar2 + 1;
  } while (bVar2 < 8);
  FUN_0800a024();
  FUN_0800af38(8);
  return bVar3;
}



/* ==== 08004c68 FUN_08004c68 ==== */

void FUN_08004c68(uint *param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  uint uVar6;
  ushort uVar7;
  bool bVar8;
  
  FUN_08004d5e();
  FUN_08006e9c(0x50);
  uVar7 = 0;
  do {
    uVar6 = FUN_08004d3c();
    if (uVar6 >> 7 == 0) break;
    FUN_0800af38(0x5e4);
    bVar8 = uVar7 < 100;
    uVar7 = uVar7 + 1;
  } while (bVar8);
  FUN_08010b38();
  FUN_08004da8(0x71);
  FUN_08009d30();
  FUN_08004c18();
  FUN_0800a650();
  uVar1 = FUN_08004c18();
  FUN_0800a650();
  uVar2 = FUN_08004c18();
  FUN_0800a650();
  uVar3 = FUN_08004c18();
  FUN_0800a650();
  uVar4 = FUN_08004c18();
  FUN_0800a650();
  uVar5 = FUN_08004c18();
  FUN_0800a940();
  FUN_0800bf90();
  *param_1 = (uint)(uint3)(CONCAT21(CONCAT11(uVar1,uVar2),uVar3) >> 4);
  param_1[1] = CONCAT21(CONCAT11(uVar3,uVar4),uVar5) & 0xfffff;
  return;
}



/* ==== 08004d3c FUN_08004d3c ==== */

undefined4 FUN_08004d3c(void)

{
  undefined4 uVar1;
  
  FUN_08010b38();
  FUN_08004da8(0x71);
  FUN_08009d30();
  uVar1 = FUN_08004c18();
  FUN_0800a940();
  FUN_0800bf90();
  return uVar1;
}



/* ==== 08004d5e FUN_08004d5e ==== */

void FUN_08004d5e(void)

{
  FUN_08010b38();
  FUN_08004da8(0x70);
  FUN_08009d30();
  FUN_08004da8(0xac);
  FUN_08009d30();
  FUN_08004da8(0x33);
  FUN_08009d30();
  FUN_08004da8(0);
  FUN_08009d30();
  FUN_0800bf90();
  return;
}



/* ==== 08004d92 FUN_08004d92 ==== */

void FUN_08004d92(void)

{
  FUN_0800865a(0x1b);
  FUN_0800865a(0x1c);
  FUN_0800865a(0x1e);
  return;
}



/* ==== 08004da8 FUN_08004da8 ==== */

void FUN_08004da8(uint param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    FUN_08009fe4();
    FUN_08006eb6();
    if ((param_1 & 0x80) == 0) {
      FUN_0800a048();
    }
    else {
      FUN_0800a032();
    }
    FUN_08009fd8();
    FUN_08006eb6();
    bVar1 = bVar1 + 1;
    param_1 = (param_1 & 0x7f) << 1;
  } while (bVar1 < 8);
  FUN_08009fe4();
  FUN_0800af38(8);
  FUN_0800a024();
  FUN_0800af38(8);
  return;
}



/* ==== 08004df0 FUN_08004df0 ==== */

void FUN_08004df0(void)

{
  FUN_08008d70(&DAT_20006f78,0,0x9c);
  FUN_08008d70(&DAT_20007014,0,9);
  FUN_08008d70(&DAT_2000701d,0,10);
  FUN_08008d70(&DAT_20007027,0,0x18);
  FUN_080112b4();
  return;
}



/* ==== 0800501c FUN_0800501c ==== */

void FUN_0800501c(void)

{
  FUN_080106f0(0xf0,0x20);
  return;
}



/* ==== 08005028 FUN_08005028 ==== */

void FUN_08005028(void)

{
  uint uVar1;
  int extraout_r1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = FUN_08012018();
  if (uVar1 < 0xc2c80001) {
    if (DAT_200001ac == '\0') {
      DAT_200001b4 = DAT_200001b4 + 1;
      FUN_080036e0(DAT_200001b4,5);
      if (extraout_r1 != 0) {
        return;
      }
      if ((DAT_200002e1 & 0x3f) >> 4 == 0) {
        DAT_200001b6 = DAT_200001b6 + 1;
        if (DAT_200001b6 < 0xb) {
          uVar1 = 0;
          do {
            if (DAT_200001ec <= uVar1) {
              DAT_200001b4 = 0;
              FUN_08011f80();
              return;
            }
            uVar3 = (uint)DAT_200002e6;
            uVar2 = (uint)DAT_200001b0;
            if ((((((int)(uVar2 - 500) < (int)uVar3) && (uVar2 < (ushort)(&DAT_20006738)[uVar1])) &&
                 (uVar3 + DAT_200001b2 < (uint)(ushort)(&DAT_20006738)[uVar1])) ||
                ((0x1067 < (ushort)(&DAT_20006738)[uVar1] && (uVar2 + DAT_200001b2 < (uint)(ushort)(&DAT_20006738)[uVar1])))) &&
               ((ushort)(&DAT_20006738)[uVar1] < 0x10cc)) {
              uVar2 = DAT_200001b8 | 1 << uVar1;
LAB_08005132:
              DAT_200001b8._0_2_ = (undefined2)uVar2;
              DAT_200001bc = (undefined2)DAT_200001b8;
              DAT_200001b8._2_2_ = (undefined2)(uVar2 >> 0x10);
              DAT_200001be = DAT_200001b8._2_2_;
              DAT_200001b8 = uVar2;
            }
            else if (((ushort)(&DAT_20006738)[uVar1] + 5 < uVar2) || ((ushort)(&DAT_20006738)[uVar1] + 5 < uVar3 + DAT_200001b2)) {
              uVar2 = DAT_200001b8 & ~(1 << uVar1);
              goto LAB_08005132;
            }
            uVar1 = uVar1 + 1 & 0xff;
          } while( true );
        }
        if (0xf < DAT_200001b6) {
          DAT_200001b6 = 0;
        }
      }
      else {
        if (DAT_200001ae == DAT_200002e1) {
          return;
        }
        DAT_200001ae = DAT_200002e1;
      }
      goto LAB_08005082;
    }
    if ((byte)(DAT_200001ac + 1U) < 0xd) {
      DAT_200001ac = DAT_200001ac + '\x01';
      return;
    }
  }
  else if (DAT_200001b8 == 0) {
    return;
  }
  DAT_200001ac = '\0';
LAB_08005082:
  FUN_08009f64();
  return;
}



/* ==== 08005178 FUN_08005178 ==== */

void FUN_08005178(void)

{
  undefined4 uVar1;
  
  DAT_200001b0 = 0xed8;
  DAT_200001b2 = 0x32;
  DAT_20000358 = 0x9c4;
  DAT_2000035a = 1;
  DAT_20000328 = 0x14;
  DAT_20000329 = 0x50;
  DAT_2000032a = 0x1e;
  DAT_2000032b = 0x50;
  DAT_2000032c = 0x1e;
  DAT_2000032d = 0x14;
  DAT_2000032e = 3;
  uVar1 = FUN_08009ff0();
  DAT_2000032f = FUN_080036e0(uVar1,0x19);
  FUN_0800360c(&DAT_20006692,&DAT_08014934,0x1a);
  FUN_0800360c(&DAT_200066c2,&DAT_0801494e,0x1c);
  FUN_0800360c(&DAT_200066ac,&DAT_0801496a,0x16);
  DAT_200001d2 = 10;
  DAT_200002f0 = 0x2120;
  DAT_200002ee = 100;
  return;
}



/* ==== 08005224 FUN_08005224 ==== */

void FUN_08005224(void)

{
  undefined4 uVar1;
  undefined8 uVar2;
  
  DAT_2000046c = DAT_2000046c + 1;
  if (0xfa < DAT_2000046c) {
    DAT_2000046c = 0xfa;
    uVar1 = FUN_08014670(DAT_200001dc,0x42c80000);
    FUN_08004464(uVar1,DAT_200001e4);
    uVar2 = FUN_08004410();
    FUN_08003bb4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),0,0x3fe00000);
    DAT_200001f0 = FUN_080040c8();
    if ((((int)((uint)DAT_200002df << 0x1a) < 0) || (DAT_200001d2 <= DAT_200001f0)) || ((int)((uint)DAT_200002e3 << 0x18) < 0)) {
      if (-1 < (int)((uint)DAT_200002df << 0x1a)) {
        if (DAT_200001f0 < DAT_200001d2) {
          return;
        }
        if (-1 < (int)((uint)DAT_200002e3 << 0x18)) {
          return;
        }
      }
      DAT_200002e3 = DAT_200002e3 & 0x7f;
    }
    else {
      DAT_200002e3 = DAT_200002e3 | 0x80;
    }
  }
  return;
}



/* ==== 080052c0 FUN_080052c0 ==== */

void FUN_080052c0(void)

{
  uint uVar1;
  
  if (DAT_200065ba == 0x20) {
    DAT_200002ea = DAT_200065bc;
  }
  else {
    DAT_200002ea = 500;
  }
  uVar1 = (uint)DAT_200002e6;
  if (uVar1 + DAT_200002ea < (uint)DAT_200002f6) {
    DAT_200002d2 = DAT_200002d2 + 1;
    if (DAT_200002d2 < 0x65) {
      if (99 < DAT_200002d2) {
        DAT_200002e2 = DAT_200002e2 | 0x40;
      }
      goto LAB_0800530a;
    }
    DAT_200002d2 = 0;
  }
  else {
    DAT_200002d1 = 0;
  }
  DAT_200002e2 = DAT_200002e2 & 0xbf;
LAB_0800530a:
  if ((-1 < (int)((uint)DAT_200002e0 << 0x18)) && (-1 < (int)((uint)DAT_200002e1 << 0x1b))) {
    if (((uint)DAT_200002f6 <= uVar1 + 0x5dc) && (0x833 < uVar1)) {
      DAT_200002d1 = 0;
      DAT_200002a6 = DAT_200002a6 & 0xfe;
      return;
    }
    DAT_200002a6 = DAT_200002a6 | 1;
    DAT_200002d1 = DAT_200002d1 + 1;
    if (0x3b < DAT_200002d1) {
      DAT_200002d1 = 0;
      DAT_200002e1 = DAT_200002e1 | 0x10;
      FUN_0800b138(7,1);
    }
  }
  return;
}



/* ==== 08005370 FUN_08005370 ==== */

void FUN_08005370(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  undefined4 local_50;
  undefined4 local_4c;
  int local_1c [2];
  
  uVar3 = FUN_08012018();
  if (0x43fa0000 < (int)uVar3) {
    DAT_20006606 = 0;
  }
  uVar4 = FUN_0800b180(0);
  uVar4 = uVar4 | DAT_2000034e;
  DAT_2000034e = (byte)uVar4;
  if (((DAT_20006d29 == '\0') && (DAT_20006d09 == '\0')) && (-1 < (int)(uVar4 << 0x1e))) {
    uVar4 = FUN_0800b180(1);
    uVar8 = (uint)DAT_2000034e;
    DAT_2000034e = (byte)(uVar4 | uVar8);
    if (((DAT_20006cf1 == '\0') || (DAT_20006d59 == '\0')) && (-1 < (int)((uVar4 | uVar8) << 0x1d))) {
      return;
    }
    if ((DAT_20006cf1 != '\0') && (DAT_20006d59 != '\0')) {
      local_1c[0] = 1;
      FUN_0800af94(0x3eb);
    }
    FUN_08007658(0x3eb,local_1c);
    if (((int)((uint)DAT_2000034e << 0x1d) < 0) || (((local_1c[0] != 0 && ((int)uVar3 < 0x42c80001)) && (uVar3 < 0xc2c80001)))) {
      if (DAT_200002e6 - 1 < 0x8fb) {
        if ((byte)(DAT_20000336 + 1) < 4) {
          DAT_20000336 = DAT_20000336 + 1;
          return;
        }
        DAT_20000336 = '\0';
        FUN_0800b490(3);
        FUN_08009fa4(0x14);
        FUN_08009fa4(0x10);
        FUN_08008348();
        do {
          FUN_08010244();
          uVar3 = DAT_e000ed10;
          DAT_e000ed10 = uVar3 | 4;
          WaitForInterrupt();
        } while (DAT_20000060 < 1);
        FUN_08010244();
        DAT_2000034e = 0;
        FUN_08009fa4(0x14);
        FUN_08009fa4(0x10);
        uVar5 = FUN_0800b0e8(0x14,0x3c,0);
        FUN_0800b138(0xd,uVar5);
        uVar5 = FUN_0800b0e8(0x14,0x3c,0);
        uVar6 = 0x1a;
        goto LAB_080055dc;
      }
      DAT_20000336 = '\0';
      DAT_20006604 = DAT_200002fc;
      FUN_0800b490(0);
      DAT_20000344 = 0;
      while ((((FUN_0800831c(), DAT_20000060 < 1 && (DAT_20000064 < 1)) && (DAT_20000068 == 0)) && ((DAT_20000078 < 1 && (DAT_2000007c == 0))))) {
        uVar4 = DAT_e000ed10;
        DAT_e000ed10 = uVar4 | 4;
        WaitForInterrupt();
        if ((0 < DAT_20000060) || ((0 < DAT_20000064 || (0 < DAT_20000078)))) break;
        FUN_08010244();
        DAT_20000344 = DAT_20000344 + 1;
        if (0xe0f < DAT_20000344) break;
      }
      FUN_08008348();
      FUN_0801025c();
      FUN_080032d4(&local_50,&DAT_080057b0,&DAT_080057a8);
      FUN_0800cd8c(&local_50,0x32);
      FUN_08009a00(0x60);
      uVar1 = FUN_08006e7c();
      local_50 = CONCAT31(local_50._1_3_,uVar1);
      FUN_08009a00(0x50);
      uVar1 = FUN_08006e7c();
      local_50._0_2_ = CONCAT11(uVar1,(undefined1)local_50);
      FUN_08009a00(0x40);
      uVar1 = FUN_08006e7c();
      local_50._0_3_ = CONCAT12(uVar1,(undefined2)local_50);
      FUN_08009a00(0x20);
      uVar1 = FUN_08006e7c();
      local_50 = CONCAT13(uVar1,(undefined3)local_50);
      FUN_08009a00(0x10);
      uVar1 = FUN_08006e7c();
      local_4c = CONCAT31(local_4c._1_3_,uVar1);
      FUN_08009a00(0);
      uVar1 = FUN_08006e7c();
      local_4c._0_2_ = CONCAT11(uVar1,(undefined1)local_4c);
      FUN_08011194();
      FUN_08014670(DAT_20006fe0,0x42c80000);
      uVar2 = FUN_08004610();
      uVar5 = FUN_08004698(uVar2);
      FUN_08014670(uVar5,DAT_20000300);
      DAT_200002fc = FUN_08004610();
      DAT_20006606 = DAT_20006606 + (DAT_20006604 - DAT_200002fc);
      iVar7 = FUN_0801287c(local_50,local_4c);
      iVar7 = iVar7 - DAT_20006600;
      if (iVar7 < 1) {
        iVar7 = 0;
        DAT_20006606 = 0;
      }
      uVar4 = (uint)DAT_20006610;
      if (iVar7 < 0x15181) {
        DAT_20006608 = 7;
        if ((int)uVar4 < DAT_20006606 * 10) {
          DAT_20006608 = 6;
        }
      }
      else {
        FUN_08009a00(0x60);
        DAT_200065f8._2_1_ = FUN_08006e7c();
        FUN_08009a00(0x50);
        DAT_200065f8._3_1_ = FUN_08006e7c();
        FUN_08009a00(0x40);
        DAT_200065fc = FUN_08006e7c();
        FUN_08009a00(0x20);
        DAT_200065fd = FUN_08006e7c();
        FUN_08009a00(0x10);
        DAT_200065fe = FUN_08006e7c();
        FUN_08009a00(0);
        DAT_200065ff = FUN_08006e7c();
        if (DAT_20006606 * 10 < (int)uVar4) {
          DAT_20006608 = 5;
        }
        DAT_20006606 = 0;
      }
      FUN_08008b08();
      uVar5 = FUN_0800b0e8(0x14,0x3c,0);
      FUN_0800b138(0xd,uVar5);
      uVar5 = FUN_0800b0e8(0x14,0x3c,0);
      FUN_0800b138(0x1a,uVar5);
      DAT_2000034e = 0;
      DAT_20000330 = 0;
      DAT_200001f4 = 1;
      FUN_0800b0c8(0x8010785);
      if (0x42c7ffff < (int)uVar3) {
        return;
      }
      if (0xc2c7ffff < uVar3) {
        return;
      }
      if (DAT_200002dd != '\0') {
        return;
      }
      if (DAT_200002de != '\0') {
        return;
      }
      if (DAT_200002e1 != '\0') {
        return;
      }
      DAT_20000334 = 1;
      uVar5 = FUN_0800b0e8(0x14,0x14,0);
      uVar6 = 0x11;
    }
    else {
      if (DAT_20006cf1 == '\0') {
        return;
      }
      if (DAT_20006d59 == '\0') {
        return;
      }
      uVar5 = FUN_0800b0e8(0x14,0x3c,0);
      FUN_0800b138(0xd,uVar5);
      uVar5 = FUN_0800b0e8(0x14,0x3c,0);
      uVar6 = 0x1a;
    }
    FUN_0800b138(uVar6,uVar5);
  }
  else {
    local_50 = 0;
    if ((DAT_200002e6 - 1 < 0x8fb) && ((int)(uVar4 << 0x1e) < 0)) {
      if ((byte)(DAT_20000335 + 1) < 4) {
        DAT_20000335 = DAT_20000335 + 1;
        return;
      }
      DAT_20000335 = '\0';
      FUN_0800b490(3);
      FUN_08009fa4(0x14);
      FUN_08009fa4(0x10);
      FUN_08008348();
      do {
        FUN_08010244();
        uVar3 = DAT_e000ed10;
        DAT_e000ed10 = uVar3 | 4;
        WaitForInterrupt();
      } while (DAT_20000060 < 1);
      FUN_08010244();
      DAT_2000034e = 0;
      FUN_08009fa4(0x14);
      FUN_08009fa4(0x10);
      uVar5 = FUN_0800b0e8(0x14,0x3c,0);
      FUN_0800b138(0xd,uVar5);
      uVar5 = FUN_0800b0e8(0x14,0x3c,0);
      FUN_0800b138(0x1a,uVar5);
      uVar5 = FUN_0800b0e8(0x14,0x3c,0);
      FUN_0800b138(0x1c,uVar5);
      uVar5 = FUN_0800b0e8(0x14,0x3c,0);
      uVar6 = 0x1d;
    }
    else {
      DAT_20000335 = '\0';
      FUN_0800b490(2);
      FUN_08009fa4(0x14);
      FUN_08009fa4(0x10);
      FUN_08008348();
      while( true ) {
        FUN_08010244();
        uVar3 = DAT_e000ed10;
        DAT_e000ed10 = uVar3 | 4;
        WaitForInterrupt();
        if ((0 < DAT_20000060) || (0 < DAT_20000064)) break;
        if ((DAT_20000068 != 0) || ((0 < DAT_20000078 || (DAT_2000007c != 0)))) break;
      }
      FUN_08010244();
      DAT_2000034e = 0;
      FUN_08009fa4(0x14);
      FUN_08009fa4(0x10);
      uVar5 = FUN_0800b0e8(0x14,0x3c,0);
      uVar6 = 0xd;
    }
LAB_080055dc:
    FUN_0800b138(uVar6,uVar5);
    FUN_0801025c();
    DAT_20000330 = 0;
    DAT_200001f4 = 1;
    FUN_0800b0c8(0x8010785);
  }
  return;
}



/* ==== 080058bc FUN_080058bc ==== */

void FUN_080058bc(void)

{
  undefined4 uVar1;
  uint uVar2;
  undefined *puVar3;
  char cVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  
  uVar1 = FUN_08012018();
  uVar2 = (uint)DAT_200001d6;
  if (uVar2 < 0x28b) {
    if (10 < uVar2) {
      if (uVar2 < 0x6f) {
        uVar5 = FUN_08004152(uVar2 * uVar2 + -10);
        uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0xeb1c432d,0x3f2a36e2);
        uVar5 = FUN_08003be4((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x33333333,0x408f3f33);
        uVar6 = FUN_08004162(DAT_200001d8);
        uVar5 = FUN_08004168((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
        uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0xd2f1a9fc,0x3f50624d);
        FUN_08003bb4((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x3fe00000);
      }
      else {
        uVar5 = FUN_08004152(uVar2 * uVar2 + -10);
        uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0xd2f1a9fc,0x3f40624d);
        uVar5 = FUN_08003be4((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x33333333,0x408f3f33);
        uVar6 = FUN_08004162(DAT_200001d8);
        uVar5 = FUN_08004168((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
        FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0xd2f1a9fc,0x3f50624d);
      }
      DAT_200001e4 = FUN_08003840();
    }
    puVar3 = (undefined *)FUN_08012018();
    cVar4 = &UNK_4247ffff < puVar3;
    if (0x4247ffff < (int)puVar3) {
      uVar5 = FUN_08004410(uVar1);
      uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x9999999a,0x3fb99999);
      uVar5 = FUN_08003c14((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x40420000);
      uVar6 = FUN_08004410(DAT_200004a0);
      FUN_08003bb4((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
      DAT_200004a0 = FUN_08003840();
      uVar1 = FUN_080045c4();
      FUN_0800af94(0x3ee,uVar1);
      uVar5 = FUN_08004410(DAT_200001e4);
      uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x40220000);
      uVar6 = FUN_08004410(DAT_200004a0);
      uVar6 = FUN_08004168((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),0x47ae147b,0x3f847ae1);
      FUN_080144d4((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
      if (cVar4 != '\0') {
        uVar5 = FUN_08004162(DAT_200001d8);
        uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x33333333,0x40203333);
        uVar6 = FUN_08004410(DAT_200004a0);
        uVar6 = FUN_08004168((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),0x47ae147b,0x3f847ae1);
        FUN_080144d4((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
        if (cVar4 != '\0') {
          return;
        }
      }
      DAT_200004a0 = 0;
      FUN_0800af94(0x3ee);
      DAT_200001d6 = DAT_200001d6 + 1;
      DAT_2000022c = 0x800741d;
      DAT_20000228 = 10;
      DAT_2000022a = DAT_200001d6;
    }
  }
  return;
}



/* ==== 08005a70 FUN_08005a70 ==== */

undefined4 FUN_08005a70(undefined4 param_1,uint param_2)

{
  int iVar1;
  
  if (1 < param_2) {
    FUN_0800360c(&DAT_20006770,param_1,param_2);
    for (iVar1 = 0; iVar1 < (int)param_2; iVar1 = iVar1 + 1) {
      FUN_0800cdd4((&DAT_20006770)[iVar1]);
    }
  }
  return 0;
}



/* ==== 08005a9c FUN_08005a9c ==== */

undefined4 FUN_08005a9c(int param_1,uint param_2)

{
  uint uVar1;
  
  if (1 < param_2) {
    for (uVar1 = 0; uVar1 < param_2; uVar1 = uVar1 + 1 & 0xff) {
      FUN_0800cc0c(*(undefined1 *)(param_1 + uVar1));
    }
  }
  return 0;
}



/* ==== 08005abc FUN_08005abc ==== */

undefined4 FUN_08005abc(int param_1,uint param_2)

{
  uint uVar1;
  
  if (1 < param_2) {
    for (uVar1 = 0; uVar1 < param_2; uVar1 = uVar1 + 1 & 0xff) {
      FUN_0800cc0c(*(undefined1 *)(param_1 + uVar1));
    }
  }
  return 0;
}



/* ==== 08005adc FUN_08005adc ==== */
/* failed */

/* ==== 08005b84 FUN_08005b84 ==== */

void FUN_08005b84(code *UNRECOVERED_JUMPTABLE,undefined4 param_2)

{
  if (UNRECOVERED_JUMPTABLE == (code *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x08005b8a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(param_2);
  return;
}



/* ==== 08005b90 FUN_08005b90 ==== */

byte FUN_08005b90(void)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if (((uint)DAT_200002e4 & 1 << uVar1) != 0) {
      return DAT_200002e4;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 4);
  return 0;
}



/* ==== 08005e6c FUN_08005e6c ==== */

void FUN_08005e6c(void)

{
  ushort uVar1;
  undefined4 uVar2;
  uint uVar3;
  char cVar4;
  
  DAT_200002f6 = 0;
  for (uVar3 = 0; uVar3 < DAT_200001ec; uVar3 = uVar3 + 1 & 0xff) {
    FUN_08014670((&DAT_20006f78)[uVar3],0x447a0000);
    uVar1 = FUN_08004610();
    uVar1 = FUN_080036f4((uint)DAT_2000034a * (uint)uVar1,0xce4);
    (&DAT_20006738)[uVar3] = uVar1;
    if (((DAT_200002f6 < uVar1) && (DAT_200001bc == 0)) && (DAT_200001be == 0)) {
      DAT_200002f8 = uVar1;
    }
    DAT_200002f6 = DAT_200002f8;
    uVar2 = FUN_08004698();
    cVar4 = '\x01';
    FUN_0801461c(uVar2,DAT_20000314);
    if (((cVar4 == '\0') && (DAT_200001bc == 0)) && (DAT_200001be == 0)) {
      if ((&DAT_20006738)[uVar3] != 0) {
        DAT_20000314 = FUN_08004698();
        DAT_200002fa = FUN_08004610();
      }
    }
    else if (DAT_200002fa != 0) {
      DAT_20000314 = FUN_08004698();
    }
  }
  DAT_2000030c = DAT_2000030c + 1;
  if (DAT_2000030c < 0x12d) {
    DAT_20000310 = FUN_0801453c(DAT_20000310,DAT_20000314);
  }
  else {
    DAT_2000030c = 0;
    FUN_08004464(DAT_20000310,0x43960000);
    DAT_200002e6 = FUN_08004610();
    DAT_20000310 = 0;
    DAT_20000314 = 0x461c3c00;
  }
  if ((DAT_200001bc == 0) && (DAT_200001be == 0)) {
    DAT_200002ab = 1;
  }
  else {
    DAT_200002ab = 0;
  }
  DAT_200002ac = DAT_200002ab;
  return;
}



/* ==== 080060a4 FUN_080060a4 ==== */

undefined4 FUN_080060a4(void)

{
  int iVar1;
  undefined1 auStack_38 [44];
  
  iVar1 = FUN_0800356c(&DAT_200003b1,"KSC02",5);
  if (((iVar1 != 0) || (0x19 < DAT_200003b6 - 0x41)) || (0x19 < DAT_200003b7 - 0x41)) {
    FUN_08010244();
    FUN_08007348(0x3c,auStack_38,0x14);
    FUN_0800356c(auStack_38,"KSC02",5);
    if ((DAT_200001d6 < 2) && (1800000 < DAT_200065c0)) {
      DAT_200065c0 = 0;
      FUN_08009ed8(0x6e);
    }
    if ((0xefff < DAT_200065c8) || (DAT_200065cd != -0x45)) {
      DAT_200065cd = -0x45;
      DAT_200065c8 = 0;
      FUN_08009ed8(0x76);
      FUN_08009ed8(0x7b);
    }
    if (2000 < DAT_20006610) {
      DAT_20006610 = 300;
      FUN_08009ed8(0x80);
    }
  }
  return 0;
}



/* ==== 080064a0 FUN_080064a0 ==== */

void FUN_080064a0(void)

{
  DAT_200066e6 = 0;
  DAT_200066e4 = 0;
  DAT_200066e2 = 0;
  DAT_200066e0 = 0;
  DAT_200066de = 0;
  FUN_0800741c(100);
  FUN_0800741c(0x66,0);
  FUN_0800741c(0x68,0);
  FUN_0800741c(0x6a,0);
  FUN_0800741c(0x6c,0);
  return;
}



/* ==== 080064dc FUN_080064dc ==== */

void FUN_080064dc(void)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  int extraout_r1;
  int extraout_r1_00;
  undefined4 uVar7;
  undefined1 uVar8;
  bool bVar9;
  undefined1 uVar10;
  char cVar11;
  bool bVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  uVar2 = FUN_08012018();
  local_18 = 0;
  DAT_20000464 = DAT_20000464 + 1;
  if (DAT_20000464 < 100) goto LAB_08006b50;
  DAT_20000464 = 0;
  if (DAT_20000468 + 10 < (uint)DAT_200002fc) {
    DAT_20000468 = DAT_20000468 + 3;
  }
  else if (DAT_200002fc + 10 < (uint)DAT_20000468) {
    DAT_20000468 = DAT_20000468 - 3;
  }
  else {
    DAT_20000468 = DAT_200002fc;
  }
  uVar3 = 0x47435000;
  if ((int)uVar2 < 0x47435001) {
    uVar3 = 0xc7c35000;
    if (0xc7c35000 < uVar2) goto LAB_0800652a;
  }
  else {
LAB_0800652a:
    uVar2 = uVar3;
  }
  FUN_08007658(0x3ef,&local_18);
  uVar4 = FUN_08014670(uVar2,DAT_20000478);
  uVar4 = FUN_08004464(uVar4,0x48afc800);
  DAT_20000498 = FUN_0801453c(uVar4,DAT_20000498);
  DAT_20000474 = FUN_08010134(DAT_20000468);
  if ((int)uVar2 < 0x3f800001) {
    if (0xc0000000 < uVar2) {
      if (0x7fffff < (int)DAT_20000474) {
        DAT_2000047c = FUN_08004464(DAT_20000498);
      }
      if (0x3f8ccccc < DAT_2000047c) {
        uVar13 = FUN_08004410();
        uVar13 = FUN_08003c14(0,0x3ff00000,(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
        FUN_08003be4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0,0x40000000);
        DAT_20000478 = FUN_08003840();
        iVar6 = 0x3f800000;
        if (0x3f800000 < DAT_20000478) goto LAB_080065da;
        goto LAB_080065d0;
      }
    }
    DAT_20000478 = 0x3f800000;
  }
  else {
    if (0x7fffff < (int)DAT_20000474) {
      DAT_2000047c = FUN_08004464(DAT_20000498);
    }
    iVar6 = 0x3f800000;
    if (DAT_2000047c < 0x3f800000) {
      DAT_20000478 = FUN_0801453c();
      iVar6 = 0x3fe66666;
      if (DAT_20000478 < 0x3fe66667) goto LAB_080065da;
    }
LAB_080065d0:
    DAT_20000478 = iVar6;
  }
LAB_080065da:
  DAT_20000484 = DAT_20000484 + 1;
  uVar10 = 199 < DAT_20000484;
  uVar8 = DAT_20000484 == 200;
  if ((bool)uVar10) {
    DAT_20000484 = 200;
  }
  else {
    uVar3 = FUN_08010134(DAT_200002fc);
    DAT_20000474 = uVar3;
    DAT_20000498 = uVar3;
    uVar4 = FUN_08004698(DAT_200001d8);
    FUN_0801461c(uVar4,uVar3);
    if ((bool)uVar10 && !(bool)uVar8) {
      if ((int)DAT_20000474 < 0x800000) {
        DAT_20000498 = 0;
      }
    }
    else {
      DAT_20000498 = DAT_200001e4;
    }
  }
  if (((DAT_20000468 - 6000 < 0x8fd) && (DAT_200002f6 < 0x1037)) && (2999 < DAT_200002e6)) {
    if (((DAT_20000468 - 0x1900 < 0x6a5) && (uVar2 < 0xc3fa0000)) && ((int)uVar2 < 0x43fa0000)) {
      uVar13 = FUN_08004410(DAT_200001e4);
      uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x33333333,0x3fc33333);
      uVar3 = FUN_08014790(DAT_20000498,DAT_20000474);
      cVar11 = '\0';
      uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
      FUN_080144d4((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      if (cVar11 == '\0') {
        if ((int)DAT_2000048c < 0x3ecccccd) {
          if ((int)DAT_2000048c < 0x3f000000) goto LAB_080068aa;
        }
        else {
          DAT_2000048c = 0x3ba3d70a;
LAB_080068aa:
          uVar13 = FUN_08004410(DAT_2000048c);
          FUN_08003bb4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x47ae147b,0x3f747ae1);
          DAT_2000048c = FUN_08003840();
        }
        uVar3 = DAT_2000048c;
        FUN_08014670(DAT_20000474);
        uVar13 = FUN_08004410();
        uVar14 = FUN_08004410(uVar3);
        uVar4 = 0;
        uVar7 = 0x3ff00000;
        goto LAB_08006746;
      }
    }
LAB_08006984:
    DAT_2000048c = 0x3ba3d70a;
  }
  else if ((int)uVar2 < 0x42c80001) {
    if (uVar2 < 0xc2c80001) {
      DAT_20000478 = 0x3f800000;
      uVar13 = FUN_08004410(DAT_200001e4);
      uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x9999999a,0x3fa99999);
      uVar3 = FUN_08014790(DAT_20000498,DAT_20000474);
      cVar11 = '\0';
      uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
      FUN_080144d4((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      if (cVar11 == '\0') {
        cVar11 = 0x3effffff < DAT_2000048c;
        if (0x3f000000 < (int)DAT_2000048c) {
          DAT_2000048c = 0x3a83126f;
        }
        uVar13 = FUN_08004410(DAT_2000048c);
        uVar14 = FUN_08003be4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x9999999a,0x3fe99999);
        goto LAB_080067d2;
      }
      uVar13 = FUN_08004410(DAT_200001e4);
      uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0xeb851eb8,0x3f9eb851);
      uVar3 = FUN_08014790(DAT_20000498,DAT_20000474);
      cVar11 = '\0';
      uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
      FUN_080144d4((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      if (cVar11 != '\0') {
        if ((((uint)DAT_20000468 < DAT_200065c4 + 0x28) || (0xc2c7ffff < uVar2)) || (0x43f9ffff < (int)uVar2)) goto LAB_08006984;
        local_18 = 1;
        FUN_0800af94(0x3ef);
        DAT_20000498 = DAT_200001e4;
        goto LAB_08006986;
      }
LAB_0800681c:
      cVar11 = 0x3f333332 < DAT_2000048c;
      if (0x3f333333 < (int)DAT_2000048c) {
        DAT_2000048c = 0x3ba3d70a;
      }
      uVar13 = FUN_08004410(DAT_2000048c);
      uVar4 = (undefined4)((ulonglong)uVar13 >> 0x20);
      uVar14 = FUN_08003be4((int)uVar13,uVar4,0x9999999a,0x3fe99999);
      FUN_08014470((int)uVar13,uVar4,(int)uVar14,(int)((ulonglong)uVar14 >> 0x20));
      if (cVar11 == '\0') {
        uVar13 = FUN_08004410(DAT_2000048c);
        FUN_08003bb4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0xd2f1a9fc,0x3f50624d);
        DAT_2000048c = FUN_08003840();
      }
      uVar3 = DAT_2000048c;
      FUN_08014670(DAT_20000474);
      uVar13 = FUN_08004410();
LAB_08006738:
      uVar14 = FUN_08004410(uVar3);
      uVar4 = 0x9999999a;
      uVar7 = 0x3fe99999;
LAB_08006746:
      local_1c = (undefined4)((ulonglong)uVar13 >> 0x20);
      local_20 = (undefined4)uVar13;
      uVar13 = FUN_08003be4((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),uVar4,uVar7);
      uVar14 = FUN_08004410(DAT_20000498);
      uVar13 = FUN_08004168((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      FUN_08003bb4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),local_20,local_1c);
      DAT_20000498 = FUN_08003840();
    }
    else {
      if (uVar2 < 0xc4fa0000) {
        uVar13 = FUN_08004410(DAT_200001e4);
        uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x9999999a,0x3fa99999);
        uVar3 = FUN_08014790(DAT_20000498,DAT_20000474);
        cVar11 = '\0';
        uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
        FUN_080144d4((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
        if (cVar11 == '\0') goto LAB_0800681c;
        goto LAB_08006678;
      }
      DAT_2000048c = 0x3ba3d70a;
      DAT_20000478 = 0x3f800000;
    }
  }
  else {
    if (0x44bb7fff < (int)uVar2) goto LAB_08006984;
    uVar13 = FUN_08004410(DAT_200001e4);
    uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x47ae147b,0x3fa47ae1);
    uVar3 = FUN_08014790(DAT_20000498,DAT_20000474);
    cVar11 = '\0';
    uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
    FUN_080144d4((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
LAB_08006678:
    if (cVar11 == '\0') {
      cVar11 = 0x3f333332 < DAT_2000048c;
      if (0x3f333333 < (int)DAT_2000048c) {
        DAT_2000048c = 0x3ba3d70a;
      }
      uVar13 = FUN_08004410(DAT_2000048c);
      uVar14 = FUN_08003be4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x9999999a,0x3fe99999);
LAB_080067d2:
      FUN_08014470((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),(int)uVar14,(int)((ulonglong)uVar14 >> 0x20));
      if (cVar11 == '\0') {
        uVar13 = FUN_08004410(DAT_2000048c);
        FUN_08003bb4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0xd2f1a9fc,0x3f50624d);
        DAT_2000048c = FUN_08003840();
      }
      uVar3 = DAT_2000048c;
      FUN_08014670(DAT_20000474);
      uVar13 = FUN_08004410();
      goto LAB_08006738;
    }
  }
LAB_08006986:
  bVar12 = 0x7fffff < DAT_20000498;
  bVar9 = DAT_20000498 == 0x800000;
  if ((int)DAT_20000498 < 0x800000) {
    DAT_20000498 = 0;
  }
  else {
    FUN_08014720(DAT_20000498,DAT_200001e4);
    if (bVar12 && !bVar9) {
      if (((DAT_200065c4 <= DAT_20000468) && (0x1054 < DAT_200002f6)) && ((int)uVar2 < 0x43fa0000)) {
        DAT_20000498 = DAT_200001e4;
      }
    }
    else {
      DAT_20000498 = DAT_200001e4;
      if (((DAT_200065c4 + 0x32 <= (uint)DAT_20000468) && (uVar2 + 0xbd37ffff < 0x14dffff)) &&
         (uVar3 = DAT_200065c4 + 0x14, DAT_200065c4 = (ushort)uVar3, 0x20a7 < (uVar3 & 0xffff))) {
        DAT_200065c4 = 0x2076;
      }
    }
  }
  uVar1 = FUN_080036e0((uint)DAT_200002fc * 10,0x14);
  uVar3 = 0;
  do {
    if ((uint)(ushort)(&DAT_08014a34)[uVar3 * 2] <= (uint)uVar1) break;
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x15);
  if (uVar3 == 0x15) {
    uVar3 = 0;
  }
  else if (uVar3 == 0) {
    uVar3 = 1000;
  }
  else {
    iVar6 = FUN_080036f4(((uint)uVar1 - (uint)(ushort)(&DAT_08014a34)[uVar3 * 2]) * 0x32,
                         (uint)*(ushort *)(&DAT_08014a30 + uVar3 * 4) - (uint)(ushort)(&DAT_08014a34)[uVar3 * 2]);
    uVar3 = iVar6 + (uint)*(ushort *)(&UNK_08014a36 + uVar3 * 4) & 0xffff;
  }
  uVar4 = FUN_08004698(uVar3);
  uVar4 = FUN_08014670(uVar4,DAT_200001e4);
  DAT_20000494 = FUN_08004464(uVar4,0x447a0000);
  DAT_20000490 = DAT_20000490 + 1;
  if (DAT_20000490 < 0x1e) {
    DAT_200001dc = DAT_20000494;
    DAT_20000498 = DAT_20000494;
    DAT_2000049c = DAT_20000494;
  }
  if ((int)uVar2 < 0x42c80001) {
    cVar11 = 0xc2c7ffff < uVar2;
    if (uVar2 < 0xc2c80001) {
      FUN_0801461c(DAT_200001dc,DAT_20000494);
      if (cVar11 == '\0') {
        DAT_2000045c = '\x01';
      }
      if (DAT_2000046a < uVar3) {
        DAT_2000049c = DAT_20000494;
        DAT_2000045c = '\x01';
        DAT_2000046a = (ushort)uVar3;
      }
      if ((uVar3 + 3 < (uint)DAT_2000046a) || (uVar3 == 0)) goto LAB_08006ad8;
    }
    else {
      DAT_2000045c = '\0';
      if (DAT_2000046a < uVar3) {
        DAT_2000046a = (ushort)uVar3;
      }
      if (uVar3 + 3 < (uint)DAT_2000046a) {
LAB_08006ad8:
        DAT_2000046a = (ushort)uVar3;
        DAT_2000049c = DAT_20000494;
      }
    }
  }
  else {
    DAT_2000045c = '\0';
    uVar5 = (uint)DAT_2000046a;
    if (uVar3 < uVar5) {
      uVar3 = uVar5;
    }
    if (uVar5 + 3 < uVar3) goto LAB_08006ad8;
  }
  uVar3 = DAT_20000490;
  FUN_080036e0(DAT_20000490,0x50);
  cVar11 = DAT_2000045c;
  if ((extraout_r1 == 0 && DAT_2000045c == '\0') || ((FUN_080036e0(uVar3,0xb4), extraout_r1_00 == 0 && (cVar11 == '\x01')))) {
    DAT_20000490 = 0x1e;
    FUN_08014790(DAT_200001dc,DAT_2000049c);
    uVar1 = FUN_080045c4();
    cVar11 = 0xfffa < uVar1;
    if (((short)uVar1 < -5) && (FUN_0801461c(DAT_200001dc,DAT_200001e4), cVar11 == '\0')) {
      DAT_200001dc = FUN_0801453c(DAT_200001dc,0x40a00000);
    }
    else if (((short)uVar1 < 6) || ((int)DAT_200001dc < 0x40a00000)) {
      DAT_200001dc = DAT_2000049c;
      DAT_2000045c = '\0';
    }
    else {
      DAT_200001dc = FUN_08014790(DAT_200001dc);
    }
  }
  FUN_08005224();
  FUN_080058bc();
LAB_08006b50:
  DAT_20000466 = DAT_20000466 + 1;
  if ((DAT_20000466 < 1000) || (uVar2 < 0x80800000)) {
    DAT_20000488 = 0;
  }
  else {
    DAT_20000466 = 0;
    uVar13 = FUN_08004410(uVar2);
    uVar14 = FUN_08004162(DAT_200002fc);
    uVar14 = FUN_08004168((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),0x47ae147b,0xbf847ae1);
    uVar13 = FUN_08004168((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
    FUN_08003c14((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0,0x40ac2000);
    uVar4 = FUN_08003840();
    DAT_20000488 = uVar4;
    uVar7 = FUN_08004698(DAT_200065c0);
    FUN_0801453c(uVar7,uVar4);
    DAT_200065c0 = FUN_08004610();
  }
  return;
}



/* ==== 08006d90 FUN_08006d90 ==== */

void FUN_08006d90(undefined4 param_1,undefined4 param_2,int param_3,uint param_4,int *param_5,int param_6)

{
  undefined4 uVar1;
  ushort uVar2;
  undefined4 extraout_r3;
  uint uVar3;
  int extraout_r3_00;
  int iVar4;
  
  iVar4 = (param_4 & 0xff) * 2;
  uVar1 = FUN_08012368(iVar4,param_2,param_3,param_1);
  DAT_20006d78 = 0x7e;
  DAT_20006d79 = 0x32;
  DAT_20006d7a = 0x35;
  FUN_0800781e(extraout_r3,&DAT_20006d7b);
  DAT_20006d7d = 0x34;
  DAT_20006d7e = 0x36;
  FUN_0800781e(param_2,&DAT_20006d7f);
  FUN_080077f8(uVar1,&DAT_20006d81);
  uVar3 = 0;
  while (uVar3 < param_4) {
    FUN_0800781e(*(undefined1 *)(param_3 + uVar3),&DAT_20006d85 + uVar3 * 2);
    uVar3 = extraout_r3_00 + 1U & 0xffff;
  }
  uVar2 = 0;
  for (uVar3 = 0; uVar3 < iVar4 + 0xcU; uVar3 = uVar3 + 1 & 0xffff) {
    uVar2 = (byte)(&DAT_20006d79)[uVar3] + uVar2;
  }
  FUN_080077f8(~uVar2 + 1,&DAT_20006d85 + iVar4);
  (&DAT_20006d89)[iVar4] = 0xd;
  *param_5 = iVar4 + 0x12;
  for (uVar3 = 0; (int)uVar3 < *param_5; uVar3 = uVar3 + 1 & 0xffff) {
    *(undefined1 *)(param_6 + uVar3) = (&DAT_20006d78)[uVar3];
  }
  return;
}



/* ==== 08006e40 FUN_08006e40 ==== */

void FUN_08006e40(void)

{
  undefined4 uVar1;
  
  FUN_08010244();
  FUN_0800a060();
  FUN_08010244();
  uVar1 = FUN_0800b0e8(0x14,0x14,0);
  FUN_0800b138(0x1d,uVar1);
  FUN_08011b4c(0);
  FUN_08009f64();
  DAT_2000704c = 0;
  DAT_20007050 = 0;
  FUN_08011194();
  return;
}



/* ==== 08006e7c FUN_08006e7c ==== */

uint FUN_08006e7c(uint param_1)

{
  return (param_1 & 0xf) + (param_1 >> 4) * 10 & 0xff;
}



/* ==== 08006e8c FUN_08006e8c ==== */

uint FUN_08006e8c(undefined4 param_1)

{
  undefined8 uVar1;
  
  uVar1 = FUN_080036e0(param_1,10);
  return (int)((ulonglong)uVar1 >> 0x20) + (int)uVar1 * 0x10 & 0xff;
}



/* ==== 08006e9c FUN_08006e9c ==== */

void FUN_08006e9c(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 extraout_r1;
  undefined4 extraout_r2;
  int extraout_r3;
  
  while (0 < param_1) {
    FUN_0800af38(1000,param_2,param_3,param_1 + -1);
    param_1 = extraout_r3;
    param_2 = extraout_r1;
    param_3 = extraout_r2;
  }
  return;
}



/* ==== 08006eb6 FUN_08006eb6 ==== */

void FUN_08006eb6(void)

{
  thunk_FUN_08006efe(1);
  thunk_FUN_08006efe(1);
  thunk_FUN_08006efe(1);
  thunk_FUN_08006efe(1);
  return;
}



/* ==== 08006ed2 FUN_08006ed2 ==== */

void FUN_08006ed2(void)

{
  thunk_FUN_08006efe(1);
  thunk_FUN_08006efe(1);
  thunk_FUN_08006efe(1);
  thunk_FUN_08006efe(1);
  thunk_FUN_08006efe(1);
  return;
}



/* ==== 08006ef4 thunk_FUN_08006efe ==== */

void thunk_FUN_08006efe(int param_1)

{
  int iVar1;
  uint uVar2;
  
  while (iVar1 = param_1 + -1, 0 < param_1) {
    uVar2 = 0;
    do {
      uVar2 = uVar2 + 1;
      param_1 = iVar1;
    } while (uVar2 < 2);
  }
  return;
}



/* ==== 08006efe FUN_08006efe ==== */

void FUN_08006efe(int param_1)

{
  int iVar1;
  uint uVar2;
  
  while (iVar1 = param_1 + -1, 0 < param_1) {
    uVar2 = 0;
    do {
      uVar2 = uVar2 + 1;
      param_1 = iVar1;
    } while (uVar2 < 2);
  }
  return;
}



/* ==== 08006f08 FUN_08006f08 ==== */

void FUN_08006f08(void)

{
  FUN_08008610();
  FUN_0800501c();
  FUN_08009284(0,10,1);
  FUN_080083cc();
  FUN_08004afc();
  FUN_0800af4c(0);
  FUN_0800b150(0);
  FUN_0800b018(1);
  FUN_0800afe4(1);
  FUN_080075fc(1);
  FUN_08008798();
  FUN_0800879c();
  FUN_080082a4(1,0x7fff);
  FUN_0800c5b8(1,0x20);
  FUN_08008628();
  FUN_08008636();
  FUN_0800864c();
  FUN_0800cca8(DAT_20000458,0x1c200);
  FUN_0800cdec(0xb);
  FUN_0800cb4c(DAT_20000458,0x2580);
  FUN_0800cc24(8);
  FUN_08007632(1);
  FUN_0800a060();
  DAT_20007043 = 3;
  FUN_08010e44();
  DAT_20000254 = 0;
  FUN_0800b150();
  FUN_0800cdd4(0x76);
  return;
}



/* ==== 08006fc0 FUN_08006fc0 ==== */

void FUN_08006fc0(void)

{
  if ((((int)((uint)DAT_200002a4 * 0x2000000) < 0) || (DAT_200001cc == '\x01')) || (DAT_20000304 < 0xc2480000)) {
    DAT_200002c4 = 0;
    DAT_200002c5 = 0;
    DAT_200002c6 = 0;
    DAT_200002e3 = DAT_200002e3 & 0xfd;
    return;
  }
  if (DAT_200002f2 < DAT_200066a0) {
    DAT_200002c4 = 0;
    if ((-1 < (int)((uint)DAT_200002e3 << 0x1e)) || (DAT_200002c6 = DAT_200002c6 + 1, DAT_200002c6 < 5)) goto LAB_0800703a;
    DAT_200002e3 = DAT_200002e3 & 0xfd;
  }
  else {
    DAT_200002c6 = 0;
    if (((int)((uint)DAT_200002e3 << 0x1e) < 0) || (DAT_200002c4 = DAT_200002c4 + 1, DAT_200002c4 < 4)) goto LAB_0800703a;
    DAT_200002e3 = DAT_200002e3 | 2;
  }
  DAT_200002c6 = 0;
  DAT_200002c4 = 0;
LAB_0800703a:
  if ((((int)((uint)DAT_200002de << 0x1e) < 0) || (0x7fffff < (int)DAT_20000304)) || (DAT_200002f2 < DAT_200066d2)) {
    DAT_200002c5 = 0;
    return;
  }
  if ((byte)(DAT_200002c5 + 1) < 4) {
    DAT_200002c5 = DAT_200002c5 + 1;
    return;
  }
  DAT_200002c5 = 0;
  DAT_200002de = DAT_200002de | 2;
  return;
}



/* ==== 08007080 FUN_08007080 ==== */

void FUN_08007080(void)

{
  if (((int)((uint)DAT_200002a4 * 0x1000000) < 0) || (0x42c80000 < DAT_20000304)) {
    DAT_200002ca = 0;
    DAT_200002cb = 0;
    DAT_200002cc = 0;
    DAT_200002e3 = DAT_200002e3 & 0xf7;
    return;
  }
  if ((int)DAT_200066a4 < (int)(uint)DAT_200002f4) {
    DAT_200002ca = 0;
    if ((-1 < (int)((uint)DAT_200002e3 << 0x1c)) || (DAT_200002cc = DAT_200002cc + 1, DAT_200002cc < 5)) goto LAB_080070f4;
    DAT_200002e3 = DAT_200002e3 & 0xf7;
  }
  else {
    DAT_200002cc = 0;
    if (((int)((uint)DAT_200002e3 << 0x1c) < 0) || (DAT_200002ca = DAT_200002ca + 1, DAT_200002ca < 4)) goto LAB_080070f4;
    DAT_200002e3 = DAT_200002e3 | 8;
  }
  DAT_200002cc = 0;
  DAT_200002ca = 0;
LAB_080070f4:
  if ((((int)((uint)DAT_200002de << 0x1c) < 0) || (0x7fffff < DAT_20000304)) || ((int)DAT_200066d6 < (int)(uint)DAT_200002f4)) {
    DAT_200002cb = 0;
    return;
  }
  if ((byte)(DAT_200002cb + 1) < 4) {
    DAT_200002cb = DAT_200002cb + 1;
    return;
  }
  DAT_200002cb = 0;
  DAT_200002de = DAT_200002de | 8;
  return;
}



/* ==== 08007140 FUN_08007140 ==== */

void FUN_08007140(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  uVar2 = DAT_20000304;
  uVar4 = 1;
  if (-1 < (int)((uint)DAT_200002dd * 0x4000000)) {
    uVar3 = 0;
    uVar1 = FUN_08004688((int)DAT_200066ce);
    uVar1 = FUN_08014670(uVar1,0x447a0000);
    FUN_08014720(uVar1,uVar2);
    if (!(bool)uVar4 || (bool)uVar3) {
      DAT_200002bf = DAT_200002bf + 1;
      if ((uint)DAT_2000032e * 0x19 < (uint)DAT_200002bf * 2) {
        DAT_200002bf = 0;
        DAT_200002df = DAT_200002df & 0xfb;
        DAT_200002dd = DAT_200002dd & 0xfa | 0x20;
        DAT_200002de = DAT_200002de & 0x7f;
        FUN_080112cc(2);
        if (DAT_20006cb1 == '\0') {
          DAT_200002a9 = DAT_200002a9 + '\x01';
        }
        else {
          DAT_200002a9 = '\0';
        }
        uVar2 = FUN_0800b0e8(0x14,0x32,0);
        FUN_0800b138(5,uVar2);
      }
      return;
    }
  }
  DAT_200002bf = 0;
  return;
}



/* ==== 080071e8 FUN_080071e8 ==== */

void FUN_080071e8(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  
  uVar1 = DAT_20000304;
  uVar4 = 1;
  if ((int)((uint)DAT_200002a4 * 0x4000000) < 0) {
    DAT_200002bc = 0;
    DAT_200002be = 0;
    DAT_200002e2 = DAT_200002e2 & 0xdf;
  }
  else {
    FUN_08004688((int)DAT_2000669c);
    FUN_08004410();
    uVar3 = 1;
    uVar5 = FUN_08004168();
    uVar6 = FUN_08004410(uVar1);
    uVar2 = (undefined4)((ulonglong)uVar6 >> 0x20);
    FUN_08014470((int)uVar6,uVar2,(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
    if ((bool)uVar4 && !(bool)uVar3) {
      DAT_200002bc = 0;
      if (((int)((uint)DAT_200002e2 << 0x1a) < 0) && (DAT_200002be = DAT_200002be + 1, 10 < DAT_200002be)) {
        DAT_200002be = 0;
        DAT_200002e2 = DAT_200002e2 & 0xdf;
      }
    }
    else {
      DAT_200002be = 0;
      if ((-1 < (int)((uint)DAT_200002e2 << 0x1a)) && (DAT_200002bc = DAT_200002bc + 1, 9 < DAT_200002bc)) {
        DAT_200002bc = 0;
        DAT_200002e2 = DAT_200002e2 | 0x20;
        DAT_200065e2 = FUN_080045c4(uVar1);
      }
    }
    uVar4 = (DAT_200002dd & 0x40) != 0;
    if (-1 < (int)((uint)DAT_200002dd << 0x1a)) {
      FUN_08004688((int)DAT_200066cc);
      FUN_08004410();
      uVar3 = 1;
      uVar5 = FUN_08004168();
      FUN_08014470((int)uVar6,uVar2,(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
      if (!(bool)uVar4 || (bool)uVar3) {
        if ((byte)(DAT_200002bd + 1) <= DAT_2000032d) {
          DAT_200002bd = DAT_200002bd + 1;
          return;
        }
        DAT_200002bd = 0;
        DAT_200002df = DAT_200002df & 0xfb;
        DAT_200002dd = DAT_200002dd & 0xfa | 0x20;
        DAT_200002de = DAT_200002de & 0x7f;
        DAT_20000288 = &LAB_08006c04_1;
        FUN_08005b84(&LAB_08006c04_1,4);
        DAT_20000288 = (undefined1 *)0x0;
        DAT_200065e2 = FUN_080045c4(uVar1);
        if (DAT_20006cb1 == '\0') {
          DAT_200002a9 = DAT_200002a9 + '\x01';
        }
        else {
          DAT_200002a9 = '\0';
        }
        uVar1 = FUN_0800b0e8(0x14,0x14,0);
        FUN_0800b138(5,uVar1);
        return;
      }
    }
  }
  DAT_200002bd = 0;
  return;
}



/* ==== 08007348 FUN_08007348 ==== */

void FUN_08007348(int param_1,undefined1 *param_2,uint param_3)

{
  undefined1 *puVar1;
  
  puVar1 = (undefined1 *)(param_1 + 0x8500200);
  while (param_3 != 0) {
    *param_2 = *puVar1;
    puVar1 = puVar1 + 1;
    param_2 = param_2 + 1;
    param_3 = param_3 - 1 & 0xff;
  }
  return;
}



/* ==== 08007368 FUN_08007368 ==== */

undefined1 FUN_08007368(int param_1)

{
  return *(undefined1 *)(param_1 + 0x8500200);
}



/* ==== 08007374 FUN_08007374 ==== */

undefined4 FUN_08007374(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined1 *puVar2;
  undefined4 local_10;
  
  puVar2 = (undefined1 *)(param_1 + 0x8500200);
  local_10 = param_4;
  FUN_08010f64(100);
  uVar1 = 0;
  do {
    *(undefined1 *)((int)&local_10 + uVar1) = *puVar2;
    uVar1 = uVar1 + 1 & 0xff;
    puVar2 = puVar2 + 1;
  } while (uVar1 < 4);
  return local_10;
}



/* ==== 0800739c FUN_0800739c ==== */

undefined2 FUN_0800739c(int param_1)

{
  return *(undefined2 *)(param_1 + 0x8500200);
}



/* ==== 080073a8 FUN_080073a8 ==== */

bool FUN_080073a8(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = FUN_08014338(param_1 + 0x8500200,param_3,param_2);
  return iVar1 != 0;
}



/* ==== 080073c4 FUN_080073c4 ==== */

undefined4 FUN_080073c4(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_14;
  
  local_14 = param_2;
  FUN_08014338(param_1 + 0x8500200,1,&local_14,param_4,param_1);
  if (*(char *)((param_1 & 0xff) + 0x8500200) == (char)local_14) {
    return 0;
  }
  return 1;
}



/* ==== 080073f0 FUN_080073f0 ==== */

undefined4 FUN_080073f0(int param_1,undefined4 param_2)

{
  uint uVar1;
  undefined4 local_18;
  
  uVar1 = 0;
  local_18 = param_2;
  do {
    FUN_08010f64(100);
    FUN_08014338(param_1 + 0x8500200 + uVar1,1,(int)&local_18 + uVar1);
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 4);
  return 1;
}



/* ==== 0800741c FUN_0800741c ==== */

undefined4 FUN_0800741c(int param_1,undefined4 param_2)

{
  undefined4 local_c;
  
  local_c = param_2;
  FUN_08010244();
  disableIRQinterrupts();
  FUN_08014338((short *)(param_1 + 0x8500200),2,&local_c);
  enableIRQinterrupts();
  if (*(short *)(param_1 + 0x8500200) == (short)local_c) {
    return 0;
  }
  return 1;
}



/* ==== 08007478 FUN_08007478 ==== */

undefined4 FUN_08007478(uint param_1,uint param_2)

{
  int iVar1;
  int extraout_r3;
  
  while( true ) {
    if (param_2 <= param_1) {
      return 1;
    }
    DAT_40021001 = 0xac;
    iVar1 = FUN_080074a8(param_1);
    if (iVar1 != 0) break;
    param_1 = extraout_r3 + 0x200;
  }
  return 0;
}



/* ==== 080074a8 FUN_080074a8 ==== */

undefined4 FUN_080074a8(undefined4 *param_1)

{
  uint uVar1;
  int iVar2;
  
  DAT_4002000c = 0x10;
  DAT_40020020 = 0xf1;
  DAT_40020004 = 0x55;
  DAT_40020008 = 0xaa;
  *param_1 = 0xffffffff;
  do {
    uVar1 = DAT_40020000;
  } while ((uVar1 & 1) == 0);
  uVar1 = DAT_40020000;
  DAT_40020000 = uVar1 | 1;
  DAT_4002000c = 0;
  DAT_40020020 = 0;
  iVar2 = DAT_40020000;
  if (iVar2 << 0x1d < 0) {
    return 1;
  }
  return 0;
}



/* ==== 080074e8 FUN_080074e8 ==== */

void FUN_080074e8(int param_1,int param_2)

{
  int iVar1;
  byte bVar2;
  
  if (param_1 == 0) {
    if (param_2 != 0) {
      *(undefined1 *)(param_2 + 8) = 0xaa;
      *(undefined1 *)(param_2 + 9) = 0x55;
      bVar2 = 0;
      for (iVar1 = 0; iVar1 < *(int *)(param_2 + 4) + -1; iVar1 = iVar1 + 1) {
        bVar2 = bVar2 ^ *(byte *)(param_2 + iVar1 + 8);
      }
      *(byte *)(*(int *)(param_2 + 4) + param_2 + 7) = bVar2;
      for (iVar1 = 0; iVar1 < *(int *)(param_2 + 4); iVar1 = iVar1 + 1) {
        FUN_0800cc0c(*(undefined1 *)(param_2 + iVar1 + 8));
      }
    }
  }
  else if ((param_1 == 1) && (param_2 != 0)) {
    *(undefined1 *)(param_2 + 8) = 0xaa;
    *(undefined1 *)(param_2 + 9) = 0x55;
    bVar2 = 0;
    for (iVar1 = 0; iVar1 < *(int *)(param_2 + 4) + -1; iVar1 = iVar1 + 1) {
      bVar2 = bVar2 ^ *(byte *)(param_2 + iVar1 + 8);
    }
    *(byte *)(*(int *)(param_2 + 4) + param_2 + 7) = bVar2;
    for (iVar1 = 0; iVar1 < *(int *)(param_2 + 4); iVar1 = iVar1 + 1) {
      FUN_0800cdd4(*(undefined1 *)(param_2 + iVar1 + 8));
    }
    return;
  }
  return;
}



/* ==== 080075fc FUN_080075fc ==== */

void FUN_080075fc(int param_1)

{
  if (param_1 == 0) {
    FUN_08009284(0,3,1);
    FUN_08007e58(4,1);
    FUN_080080d0(4);
    return;
  }
  if (param_1 == 1) {
    FUN_08009284(0,3,1);
    FUN_08008156(4);
  }
  return;
}



/* ==== 08007632 FUN_08007632 ==== */

void FUN_08007632(int param_1)

{
  FUN_08009284(2,6,4);
  if (param_1 == 0) {
    FUN_08009258(2,6);
    return;
  }
  switchD_08009298::caseD_4a(2,6);
  return;
}



/* ==== 08007658 FUN_08007658 ==== */

void FUN_08007658(int param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  
  if (param_1 - 1000U < 9) {
    uVar1 = *(undefined4 *)(&DAT_200060b4 + param_1 * 4);
  }
  else {
    uVar1 = 0;
  }
  *param_2 = uVar1;
  return;
}



/* ==== 08007680 FUN_08007680 ==== */

void FUN_08007680(undefined2 *param_1)

{
  undefined2 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined8 uVar5;
  
  uVar2 = (uint)DAT_20000418;
  uVar3 = FUN_08004698(DAT_2000041a & 0xf);
  if ((int)(uVar2 * 0x1000000) < 0) {
    uVar4 = FUN_08014670(uVar3,DAT_200003e8);
    uVar3 = DAT_200003ec;
  }
  else {
    uVar4 = FUN_08014670(uVar3,DAT_200003e0);
    uVar3 = DAT_200003e4;
  }
  FUN_0801453c(uVar4,uVar3);
  uVar5 = FUN_08004410();
  FUN_08003bb4((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x3fe00000);
  uVar1 = FUN_0800405c();
  *param_1 = uVar1;
  return;
}



/* ==== 080076d4 FUN_080076d4 ==== */

void FUN_080076d4(void)

{
  if (DAT_20000200 != (code *)0x0) {
    (*DAT_20000200)();
    DAT_20000200 = (code *)0x0;
  }
  return;
}



/* ==== 080076ec FUN_080076ec ==== */

void FUN_080076ec(void)

{
  int iVar1;
  
  iVar1 = FUN_0800926c(0,3);
  if (iVar1 == 0) {
    if (DAT_20006c81 == '\0') {
      DAT_20006c81 = '\x01';
      DAT_20006c78 = 0;
    }
    else if ((DAT_20006c81 == '\x01') && (1000 < DAT_20006c78)) {
      DAT_20006c7f = 1;
      DAT_20006c81 = '\0';
    }
  }
  iVar1 = FUN_0800926c(0,3);
  if (iVar1 != 0) {
    if (DAT_20006c81 == '\x01') {
      DAT_20006c81 = '\0';
      if (DAT_20006c83 == '\0') {
        DAT_20006c83 = 1;
        DAT_20006c7c = 0;
        return;
      }
      if (DAT_20006c7c < 0x1c2) {
        DAT_20006c83 = 0;
        DAT_20006c80 = 1;
        return;
      }
    }
    else if ((DAT_20006c83 == '\x01') && (200 < DAT_20006c7c)) {
      DAT_20006c83 = '\0';
      DAT_20006c7e = 1;
    }
  }
  return;
}



/* ==== 08007768 FUN_08007768 ==== */

void FUN_08007768(void)

{
  int iVar1;
  
  if ((int)((uint)DAT_200002dd * 0x1000000) < 0) {
    DAT_200002ec = 0;
  }
  else {
    iVar1 = FUN_0800926c(1,5);
    if ((iVar1 == 0) && (iVar1 = FUN_0800926c(2,7), -1 < iVar1 << 0x18)) {
      DAT_200002ec = 0;
      DAT_20000254 = 5;
      DAT_200002df = DAT_200002df & 0xf9;
      DAT_200002dd = DAT_200002dd & 0xfa | 0x80;
      FUN_080112cc(2);
      FUN_080112cc(1);
      FUN_0800b0c8(0x8010785);
      DAT_20000224 = 0x800741d;
      DAT_200066de = DAT_200066de + 1;
      DAT_20000222 = DAT_200066de;
      DAT_20000220 = 0x6c;
      return;
    }
  }
  return;
}



/* ==== 080077f8 FUN_080077f8 ==== */

void FUN_080077f8(uint param_1,int param_2)

{
  uint uVar1;
  char cVar2;
  int iVar3;
  
  uVar1 = 0;
  do {
    cVar2 = (char)(param_1 & 0xf);
    if ((param_1 & 0xf) < 10) {
      cVar2 = cVar2 + '0';
    }
    else {
      cVar2 = cVar2 + '7';
    }
    iVar3 = 3 - uVar1;
    param_1 = param_1 >> 4;
    uVar1 = uVar1 + 1 & 0xff;
    *(char *)(param_2 + iVar3) = cVar2;
  } while (uVar1 < 4);
  return;
}



/* ==== 0800781e FUN_0800781e ==== */

void FUN_0800781e(uint param_1,char *param_2)

{
  char cVar1;
  
  cVar1 = (char)(param_1 >> 4);
  if (param_1 >> 4 < 10) {
    cVar1 = cVar1 + '0';
  }
  else {
    cVar1 = cVar1 + '7';
  }
  *param_2 = cVar1;
  cVar1 = (char)(param_1 & 0xf);
  if ((param_1 & 0xf) < 10) {
    cVar1 = cVar1 + '0';
  }
  else {
    cVar1 = cVar1 + '7';
  }
  param_2[1] = cVar1;
  return;
}



/* ==== 08007894 FUN_08007894 ==== */

void FUN_08007894(void)

{
  char cVar1;
  bool bVar2;
  
  cVar1 = '\x02';
  do {
    bVar2 = cVar1 != '\0';
    cVar1 = cVar1 + -1;
  } while (bVar2);
  return;
}



/* ==== 080078a8 FUN_080078a8 ==== */

void FUN_080078a8(void)

{
  FUN_08009258(3,0xb);
  FUN_08007894();
  switchD_08009298::caseD_4a(3,10);
  FUN_08007894();
  switchD_08009298::caseD_4a(3,0xb);
  FUN_08007894();
  FUN_08009258(3,0xb);
  FUN_08007894();
  return;
}



/* ==== 080078dc FUN_080078dc ==== */

undefined4 FUN_080078dc(uint param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_080079d0();
  if (iVar1 != 0) {
    FUN_08007982(0xa0);
    iVar1 = FUN_08007a52();
    if (iVar1 != 0) {
      FUN_08007982(param_1 >> 8);
      FUN_08007a52();
      FUN_08007982(param_1 & 0xff);
      FUN_08007a52();
      FUN_080079d0();
      FUN_08007982(0xa1);
      FUN_08007a52();
      uVar2 = FUN_08007932();
      FUN_080078a8();
      FUN_08007a1e();
      return uVar2;
    }
  }
  FUN_08007a1e();
  return 0;
}



/* ==== 08007932 FUN_08007932 ==== */

uint FUN_08007932(void)

{
  int iVar1;
  uint unaff_r4;
  char cVar2;
  char cVar3;
  
  switchD_08009298::caseD_4a(3,10);
  cVar2 = '\b';
  while (cVar3 = cVar2 + -1, cVar2 != '\0') {
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    FUN_08009258(3,0xb);
    FUN_08007894();
    switchD_08009298::caseD_4a(3,0xb);
    FUN_08007894();
    iVar1 = FUN_0800926c(3,10);
    cVar2 = cVar3;
    if (iVar1 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08009258(3,0xb);
  return unaff_r4;
}



/* ==== 08007982 FUN_08007982 ==== */

void FUN_08007982(uint param_1)

{
  char cVar1;
  
  cVar1 = '\b';
  while (cVar1 != '\0') {
    FUN_08009258(3,0xb);
    if ((int)(param_1 << 0x18) < 0) {
      switchD_08009298::caseD_4a(3,10);
    }
    else {
      FUN_08009258(3,10);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08007894();
    switchD_08009298::caseD_4a(3,0xb);
    FUN_08007894();
    cVar1 = cVar1 + -1;
  }
  FUN_08009258(3,0xb);
  return;
}



/* ==== 080079d0 FUN_080079d0 ==== */

undefined4 FUN_080079d0(void)

{
  int iVar1;
  
  switchD_08009298::caseD_4a(3,10);
  switchD_08009298::caseD_4a(3,0xb);
  FUN_08007894();
  iVar1 = FUN_0800926c(3,10);
  if (iVar1 != 0) {
    FUN_08009258(3,10);
    FUN_08007894();
    iVar1 = FUN_0800926c(3,10);
    if (iVar1 == 0) {
      FUN_08009258(3,10);
      FUN_08007894();
      return 1;
    }
  }
  return 0;
}



/* ==== 08007a1e FUN_08007a1e ==== */

void FUN_08007a1e(void)

{
  FUN_08009258(3,0xb);
  FUN_08007894();
  FUN_08009258(3,10);
  FUN_08007894();
  switchD_08009298::caseD_4a(3,0xb);
  FUN_08007894();
  switchD_08009298::caseD_4a(3,10);
  FUN_08007894();
  return;
}



/* ==== 08007a52 FUN_08007a52 ==== */

undefined4 FUN_08007a52(void)

{
  int iVar1;
  
  FUN_08009258(3,0xb);
  FUN_08007894();
  switchD_08009298::caseD_4a(3,10);
  FUN_08007894();
  switchD_08009298::caseD_4a(3,0xb);
  FUN_08007894();
  iVar1 = FUN_0800926c(3,10);
  if (iVar1 == 0) {
    FUN_08009258(3,0xb);
    return 1;
  }
  FUN_08009258(3,0xb);
  return 0;
}



/* ==== 08007a9c FUN_08007a9c ==== */

undefined4 FUN_08007a9c(uint param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_080079d0();
  if (iVar1 != 0) {
    FUN_08007982(0xa0);
    iVar1 = FUN_08007a52();
    if (iVar1 != 0) {
      FUN_08007982(param_1 >> 8);
      FUN_08007a52();
      FUN_08007982(param_1 & 0xff);
      FUN_08007a52();
      FUN_08007982(param_2);
      FUN_08007a52();
      FUN_08007a1e();
      return 1;
    }
  }
  FUN_08007a1e();
  return 0;
}



/* ==== 08007ae8 FUN_08007ae8 ==== */

void FUN_08007ae8(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006000;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006001;
  }
  puVar1[(param_1 % 0x20) * 4] = 0;
  return;
}



/* ==== 08007b14 FUN_08007b14 ==== */

void FUN_08007b14(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006000;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006001;
  }
  puVar1[(param_1 % 0x20) * 4] = 0;
  return;
}



/* ==== 08007b40 FUN_08007b40 ==== */

void FUN_08007b40(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006000;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006001;
  }
  puVar1[(param_1 % 0x20) * 4] = 0;
  return;
}



/* ==== 08007b6c FUN_08007b6c ==== */

void FUN_08007b6c(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006000;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006001;
  }
  puVar1[(param_1 % 0x20) * 4] = 0;
  return;
}



/* ==== 08007b98 FUN_08007b98 ==== */

void FUN_08007b98(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006000;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006001;
  }
  puVar1[(param_1 % 0x20) * 4] = 0;
  return;
}



/* ==== 08007bc4 FUN_08007bc4 ==== */

void FUN_08007bc4(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006000;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006001;
  }
  puVar1[(param_1 % 0x20) * 4] = 0;
  return;
}



/* ==== 08007bf0 FUN_08007bf0 ==== */

void FUN_08007bf0(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006000;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006001;
  }
  puVar1[(param_1 % 0x20) * 4] = 0;
  return;
}



/* ==== 08007c1c FUN_08007c1c ==== */

void FUN_08007c1c(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006000;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006001;
  }
  puVar1[(param_1 % 0x20) * 4] = 0;
  return;
}



/* ==== 08007c48 FUN_08007c48 ==== */

void FUN_08007c48(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006000;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006001;
  }
  puVar1[(param_1 % 0x20) * 4] = 0;
  return;
}



/* ==== 08007c74 FUN_08007c74 ==== */

void FUN_08007c74(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006100;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006101;
  }
  puVar1[(param_1 % 0x20) * 4] = 1;
  return;
}



/* ==== 08007ca0 FUN_08007ca0 ==== */

void FUN_08007ca0(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006100;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006101;
  }
  puVar1[(param_1 % 0x20) * 4] = 1;
  return;
}



/* ==== 08007ccc FUN_08007ccc ==== */

void FUN_08007ccc(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006100;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006101;
  }
  puVar1[(param_1 % 0x20) * 4] = 1;
  return;
}



/* ==== 08007cf8 FUN_08007cf8 ==== */

void FUN_08007cf8(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006100;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006101;
  }
  puVar1[(param_1 % 0x20) * 4] = 1;
  return;
}



/* ==== 08007d24 FUN_08007d24 ==== */

void FUN_08007d24(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006100;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006101;
  }
  puVar1[(param_1 % 0x20) * 4] = 0;
  return;
}



/* ==== 08007d50 FUN_08007d50 ==== */

void FUN_08007d50(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006100;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006101;
  }
  puVar1[(param_1 % 0x20) * 4] = 0;
  return;
}



/* ==== 08007d7c FUN_08007d7c ==== */

void FUN_08007d7c(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006100;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006101;
  }
  puVar1[(param_1 % 0x20) * 4] = 0;
  return;
}



/* ==== 08007da8 FUN_08007da8 ==== */

void FUN_08007da8(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006100;
  }
  else {
    if (0x3f < param_1) {
      return;
    }
    puVar1 = &DAT_40006101;
  }
  puVar1[(param_1 % 0x20) * 4] = 0;
  return;
}



/* ==== 08007dd4 FUN_08007dd4 ==== */

undefined1 FUN_08007dd4(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006000;
  }
  else {
    if (0x3f < param_1) {
      return 0;
    }
    puVar1 = &DAT_40006001;
  }
  return puVar1[(param_1 % 0x20) * 4];
}



/* ==== 08007e00 FUN_08007e00 ==== */

undefined1 FUN_08007e00(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006000;
  }
  else {
    if (0x3f < param_1) {
      return 0;
    }
    puVar1 = &DAT_40006001;
  }
  return puVar1[(param_1 % 0x20) * 4];
}



/* ==== 08007e2c FUN_08007e2c ==== */

undefined1 FUN_08007e2c(int param_1)

{
  undefined *puVar1;
  
  if (param_1 < 0x20) {
    puVar1 = &DAT_40006000;
  }
  else {
    if (0x3f < param_1) {
      return 0;
    }
    puVar1 = &DAT_40006001;
  }
  return puVar1[(param_1 % 0x20) * 4];
}



/* ==== 08007e58 FUN_08007e58 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007e58(uint param_1,uint param_2)

{
  byte bVar1;
  uint uVar2;
  
  uVar2 = param_2 & 1;
  if ((param_1 & 1) != 0) {
    DAT_400409e0 = 5;
    _DAT_40040014 = _DAT_40040014 | 0x20;
    _DAT_40040054 = _DAT_40040054 & 0xffdf;
    FUN_08007ca0(1);
    FUN_08007b14(1);
    DAT_40045b39 = DAT_40045b39 & 0xfe | (byte)uVar2;
    DAT_40045b38 = DAT_40045b38 & 0xfe | (byte)((param_2 & 3) >> 1);
  }
  param_2 = param_2 & 2;
  if ((int)(param_1 * 0x40000000) < 0) {
    DAT_400409e1 = 6;
    _DAT_40040014 = _DAT_40040014 | 0x400;
    _DAT_40040054 = _DAT_40040054 & 0xfbff;
    FUN_08007ca0(2);
    FUN_08007b14(2);
    DAT_40045b39 = DAT_40045b39 & 0xfd | (byte)(uVar2 << 1);
    DAT_40045b38 = DAT_40045b38 & 0xfd | (byte)param_2;
  }
  if ((int)(param_1 << 0x1d) < 0) {
    DAT_400409e2 = 3;
    _DAT_40040010 = _DAT_40040010 | 8;
    _DAT_40040050 = _DAT_40040050 & 0xfff7;
    FUN_08007ca0(3);
    FUN_08007b14(3);
    DAT_40045b39 = DAT_40045b39 & 0xfb | (byte)(uVar2 << 2);
    DAT_40045b38 = DAT_40045b38 & 0xfb | (byte)(param_2 << 1);
  }
  if ((int)(param_1 << 0x1c) < 0) {
    DAT_400409e3 = 0;
    _DAT_40040010 = _DAT_40040010 | 0x10;
    _DAT_40040050 = _DAT_40040050 & 0xffef;
    FUN_08007ca0(4);
    FUN_08007b14(4);
    DAT_40045b39 = DAT_40045b39 & 0xf7 | (byte)(uVar2 << 3);
    DAT_40045b38 = DAT_40045b38 & 0xf7 | (byte)(param_2 << 2);
  }
  if ((int)(param_1 << 0x1b) < 0) {
    DAT_400409e4 = 1;
    _DAT_40040016 = _DAT_40040016 | 2;
    _DAT_40040056 = _DAT_40040056 & 0xfffd;
    FUN_08007ca0(0x21);
    FUN_08007b14(0x21);
    DAT_40045b39 = DAT_40045b39 & 0xef | (byte)(uVar2 << 4);
    DAT_40045b38 = DAT_40045b38 & 0xef | (byte)(param_2 << 3);
  }
  if ((int)(param_1 << 0x1a) < 0) {
    DAT_400409e5 = 4;
    _DAT_40040016 = _DAT_40040016 | 0x100;
    _DAT_40040056 = _DAT_40040056 & 0xfeff;
    FUN_08007ca0(0x22);
    FUN_08007b14(0x22);
    DAT_40045b39 = DAT_40045b39 & 0xdf | (byte)(uVar2 << 5);
    DAT_40045b38 = DAT_40045b38 & 0xdf | (byte)(param_2 << 4);
  }
  if ((int)(param_1 << 0x19) < 0) {
    DAT_400409e6 = 3;
    _DAT_4004001e = _DAT_4004001e | 4;
    _DAT_4004004e = _DAT_4004004e & 0xfffb;
    FUN_08007ca0(0x23);
    FUN_08007b14(0x23);
    DAT_40045b39 = DAT_40045b39 & 0xbf | (byte)(uVar2 << 6);
    DAT_40045b38 = DAT_40045b38 & 0xbf | (byte)(param_2 << 5);
  }
  if ((int)(param_1 << 0x18) < 0) {
    DAT_400409e7 = 2;
    _DAT_40040012 = _DAT_40040012 | 0x20;
    _DAT_40040052 = _DAT_40040052 & 0xffdf;
    FUN_08007ca0(0x24);
    FUN_08007b14(0x24);
    DAT_40045b39 = DAT_40045b39 & 0x7f | (byte)(uVar2 << 7);
    DAT_40045b38 = DAT_40045b38 & 0x7f | (byte)(param_2 << 6);
  }
  for (bVar1 = 0; bVar1 < 2; bVar1 = bVar1 + 1) {
  }
  return;
}



/* ==== 080080d0 FUN_080080d0 ==== */

void FUN_080080d0(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_08007b14(1);
    FUN_08007d24(1);
  }
  if ((int)(param_1 << 0x1e) < 0) {
    FUN_08007b14(2);
    FUN_08007d24(2);
  }
  if ((int)(param_1 << 0x1d) < 0) {
    FUN_08007b14(3);
    FUN_08007d24(3);
  }
  if ((int)(param_1 << 0x1c) < 0) {
    FUN_08007b14(4);
    FUN_08007d24(4);
  }
  if ((int)(param_1 << 0x1b) < 0) {
    FUN_08007b14(0x21);
    FUN_08007d24(0x21);
  }
  if ((int)(param_1 << 0x1a) < 0) {
    FUN_08007b14(0x22);
    FUN_08007d24(0x22);
  }
  if ((int)(param_1 << 0x19) < 0) {
    FUN_08007b14(0x23);
    FUN_08007d24(0x23);
  }
  if ((int)(param_1 << 0x18) < 0) {
    FUN_08007b14(0x24);
    FUN_08007d24(0x24);
  }
  return;
}



/* ==== 08008156 FUN_08008156 ==== */

void FUN_08008156(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_08007ca0(1);
    FUN_08007b14(1);
  }
  if ((int)(param_1 << 0x1e) < 0) {
    FUN_08007ca0(2);
    FUN_08007b14(2);
  }
  if ((int)(param_1 << 0x1d) < 0) {
    FUN_08007ca0(3);
    FUN_08007b14(3);
  }
  if ((int)(param_1 << 0x1c) < 0) {
    FUN_08007ca0(4);
    FUN_08007b14(4);
  }
  if ((int)(param_1 << 0x1b) < 0) {
    FUN_08007ca0(0x21);
    FUN_08007b14(0x21);
  }
  if ((int)(param_1 << 0x1a) < 0) {
    FUN_08007ca0(1);
    FUN_08007b14(0x22);
  }
  if ((int)(param_1 << 0x19) < 0) {
    FUN_08007ca0(0x23);
    FUN_08007b14(0x23);
  }
  if ((int)(param_1 << 0x18) < 0) {
    FUN_08007ca0(0x24);
    FUN_08007b14(0x24);
  }
  return;
}



/* ==== 080081dc vec18_080081dc ==== */

void vec18_080081dc(void)

{
  FUN_08007c48(0x12);
  if (0 < DAT_20000034) {
    DAT_20000034 = DAT_20000034 + -1;
  }
  DAT_20000120 = DAT_20000120 + 1;
  if (0x13 < DAT_20000120) {
    DAT_20000120 = 0;
    FUN_0800c854();
  }
  return;
}



/* ==== 08008210 vec19_08008210 ==== */

void vec19_08008210(void)

{
  FUN_08007c48(0x13);
  DAT_20000114 = DAT_20000114 + 1;
  DAT_20000164 = DAT_20000164 + 1;
  return;
}



/* ==== 08008234 vec20_08008234 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec20_08008234(void)

{
  FUN_08007c48(0x14);
  DAT_20000118 = DAT_20000118 + 1;
  if ((_DAT_40041da4 & 1) == 0) {
    DAT_2000010c = _DAT_40041f64 + 1;
  }
  else {
    DAT_2000010c = _DAT_40041f64 + 0x10001;
  }
  return;
}



/* ==== 0800826c vec21_0800826c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec21_0800826c(void)

{
  FUN_08007c48(0x15);
  DAT_2000011c = DAT_2000011c + 1;
  if ((_DAT_40041da6 & 1) == 0) {
    DAT_20000110 = _DAT_40041f66 + 1;
  }
  else {
    DAT_20000110 = _DAT_40041f66 + 0x10001;
  }
  return;
}



/* ==== 080082a4 FUN_080082a4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080082a4(int param_1,undefined2 param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 0x80;
  if (param_1 == 0) {
    DAT_4004047c = 0;
  }
  else if (param_1 == 1) {
    DAT_4004047c = 1;
    bVar1 = DAT_40020423;
    DAT_40020423 = bVar1 | 0x10;
  }
  else if (param_1 == 2) {
    DAT_4004047c = 0xa2;
  }
  else if (param_1 == 3) {
    DAT_4004047c = 0x82;
  }
  else if (param_1 == 4) {
    DAT_4004047c = 0xc2;
  }
  else if (param_1 == 5) {
    DAT_4004047c = 3;
  }
  else if (param_1 == 6) {
    DAT_4004047c = 0x43;
  }
  _DAT_40044f50 = 0;
  FUN_08007ccc(0x37);
  FUN_08007b6c(0x37);
  _DAT_40044f50 = param_2;
  return;
}



/* ==== 0800831c FUN_0800831c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800831c(void)

{
  FUN_08007b6c(0x37);
  FUN_08010bc4(0x37);
  FUN_08007d50(0x37);
  _DAT_40044f50 = _DAT_40044f50 | 0x8000;
  do {
  } while (-1 < (int)((uint)_DAT_40044f50 << 0x10));
  return;
}



/* ==== 08008348 FUN_08008348 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008348(void)

{
  FUN_08007ccc(0x37);
  FUN_08007b6c(0x37);
  FUN_08010bc4(0x37);
  _DAT_40044f50 = _DAT_40044f50 & 0x7fff;
  return;
}



/* ==== 0800836c FUN_0800836c ==== */

void FUN_0800836c(void)

{
  uint uVar1;
  
  FUN_08009284(3,9,4);
  switchD_08009298::caseD_4a(3,9);
  FUN_080085e8();
  FUN_08006e9c(500);
  uVar1 = FUN_08004d3c();
  if ((uVar1 & 0x1f) >> 3 != 3) {
    FUN_08004d92();
    FUN_08006e9c(10);
  }
  return;
}



/* ==== 080083a4 FUN_080083a4 ==== */

undefined4 FUN_080083a4(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  do {
    iVar2 = iVar1 + 1;
    (&DAT_20007054)[iVar1] = (&DAT_08014884)[iVar1 * 5];
    iVar1 = iVar2;
  } while (iVar2 < 9);
  return 1;
}



/* ==== 080083cc FUN_080083cc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080083cc(void)

{
  FUN_08009284(0,0,4);
  FUN_08009284(0,1,4);
  FUN_08009284(0,2,4);
  _DAT_40040000 = _DAT_40040000 | 7;
  return;
}



/* ==== 0800840c FUN_0800840c ==== */

void FUN_0800840c(void)

{
  undefined2 uVar1;
  uint uVar2;
  
  if (DAT_200003b7 - 0x41 < 0x16) {
    uVar2 = 0;
    do {
      if ((uint)(byte)(&DAT_080149ae)[uVar2 * 4] == (uint)DAT_200003b7) {
        DAT_200001d8 = ((byte)s_222408____200003b9[0] - 0x30) * *(short *)(&DAT_080149ac + uVar2 * 4);
        DAT_200001e4 = FUN_08004698();
        break;
      }
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < 0xc);
  }
  else {
    DAT_200001d8 = 1000;
    DAT_200001e4 = 0x447a0000;
  }
  uVar1 = FUN_08004610(DAT_200001e4);
  FUN_0800741c(8,uVar1);
  FUN_0800741c(0xc,DAT_200001d8);
  return;
}



/* ==== 08008480 FUN_08008480 ==== */

void FUN_08008480(void)

{
  DAT_20006838 = 0;
  DAT_2000683c = 0;
  DAT_20006840 = 0;
  DAT_20006842 = 0;
  DAT_2000684c = &DAT_20000370;
  DAT_20006850 = 0;
  DAT_20006846 = 0;
  DAT_20006844 = 0;
  DAT_20006848 = 0;
  DAT_20006847 = 0;
  return;
}



/* ==== 080084a4 FUN_080084a4 ==== */

void FUN_080084a4(void)

{
  if (DAT_200003dc == '\0') {
    DAT_200003dc = '\x01';
    DAT_20000400 = 0xff;
  }
  else {
    if (((((DAT_200002dd & 0xea) != 0) || ((DAT_200002de & 0x7a) != 0)) || ((DAT_200002e1 & 0x50) != 0)) && ((int)((uint)DAT_200003f8 << 0x1e) < 0)) {
      DAT_200002df = DAT_200002df & 0xfb;
      FUN_080112cc(2);
      DAT_20000400 = DAT_20000400 & 0xfd | 0xfc;
    }
    if (((((DAT_200002dd & 0x15) != 0) || ((DAT_200002de & 0xf5) != 0)) || ((int)((uint)DAT_200002e1 << 0x1b) < 0)) && ((DAT_200003f8 & 1) != 0)) {
      DAT_200002df = DAT_200002df & 0xfd;
      FUN_080112cc(1);
      DAT_20000400 = DAT_20000400 & 0xfe | 0xfc;
    }
    DAT_20000400 = DAT_20000400 | 0xfc;
  }
  DAT_20000401 = 0;
  DAT_20000402 = 0xc0;
  DAT_20000403 = 0xcc;
  DAT_20000404 = 0xfd;
  DAT_20000405 = 0xfd;
  DAT_20000406 = 0xfc;
  DAT_20000407 = 0;
  DAT_20000408 = 0x10;
  DAT_20000409 = 0xcc;
  DAT_2000040a = 0x8c;
  DAT_2000040b = 0xf;
  DAT_2000040c = 0x84;
  DAT_2000040d = 0;
  DAT_2000040e = 0x10;
  DAT_2000040f = 0;
  DAT_20000410 = 0x8c;
  DAT_20000411 = 0xf;
  DAT_20000412 = 0x84;
  DAT_20000413 = 0;
  DAT_20000414 = 0x10;
  DAT_20000415 = 0;
  DAT_20000416 = 0x8c;
  DAT_20000417 = 0xf;
  DAT_20000418 = 0xff;
  DAT_20000419 = 0x2f;
  DAT_2000041b = 0xf;
  DAT_2000041c = 0xff;
  DAT_2000041d = 0;
  DAT_2000041e = 0;
  DAT_2000041f = 0;
  DAT_20000420 = 0;
  DAT_20000421 = 0xf;
  DAT_20000422 = 0xff;
  DAT_20000423 = 0;
  DAT_20000424 = 0;
  DAT_20000425 = 0;
  DAT_20000426 = 0;
  DAT_20000427 = 0xf;
  DAT_20000428 = 0xff;
  DAT_20000429 = 0;
  DAT_2000042a = 0;
  DAT_2000042b = 0;
  DAT_2000042c = 0;
  DAT_2000042d = 0xf;
  DAT_2000042e = 0xff;
  DAT_2000042f = 0;
  return;
}



/* ==== 080085e8 FUN_080085e8 ==== */

void FUN_080085e8(void)

{
  FUN_08009284(3,7,4);
  switchD_08009298::caseD_4a(3,7);
  FUN_08009284(3,8,4);
  switchD_08009298::caseD_4a(3,8);
  return;
}



/* ==== 08008610 FUN_08008610 ==== */

void FUN_08008610(void)

{
  FUN_08009284(3,0xb,5);
  FUN_08009284(3,10,5);
  return;
}



/* ==== 08008628 FUN_08008628 ==== */

void FUN_08008628(void)

{
  FUN_08009284(2,9,4);
  return;
}



/* ==== 08008636 FUN_08008636 ==== */

void FUN_08008636(void)

{
  FUN_08009284(2,8,4);
  FUN_08009258(2,8);
  return;
}



/* ==== 0800864c FUN_0800864c ==== */

void FUN_0800864c(void)

{
  FUN_08009284(2,7,0);
  return;
}



/* ==== 0800865a FUN_0800865a ==== */

void FUN_0800865a(uint param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  FUN_08010b38();
  FUN_08004da8(0x70);
  FUN_08009d30();
  FUN_08004da8(param_1);
  FUN_08009d30();
  FUN_08004da8(0);
  FUN_08009d30();
  FUN_08004da8(0);
  FUN_08009d30();
  FUN_0800bf90();
  FUN_08006e9c(5);
  FUN_08010b38();
  FUN_08004da8(0x71);
  FUN_08009d30();
  FUN_08004c18();
  FUN_0800a650();
  uVar1 = FUN_08004c18();
  FUN_0800a650();
  uVar2 = FUN_08004c18();
  FUN_0800a940();
  FUN_0800bf90();
  FUN_08006e9c(10);
  FUN_08010b38();
  FUN_08004da8(0x70);
  FUN_08009d30();
  FUN_08004da8(param_1 | 0xb0);
  FUN_08009d30();
  FUN_08004da8(uVar1);
  FUN_08009d30();
  FUN_08004da8(uVar2);
  FUN_08009d30();
  FUN_0800bf90();
  return;
}



/* ==== 080086fc FUN_080086fc ==== */

void FUN_080086fc(void)

{
  if (DAT_20006c84 == '\x01') {
    if (0xfffa < DAT_20006c78) {
      DAT_20006c74 = 0;
      DAT_20006c78 = 0;
      DAT_20006c7a = 0;
      DAT_20006c7c = 0;
    }
    DAT_20006c74 = DAT_20006c74 + 1;
    DAT_20006c78 = DAT_20006c78 + 1;
    DAT_20006c7a = DAT_20006c7a + 1;
    DAT_20006c7c = DAT_20006c7c + 1;
  }
  return;
}



/* ==== 08008738 FUN_08008738 ==== */

undefined1 FUN_08008738(void)

{
  undefined1 uVar1;
  
  if ((DAT_20006c84 == '\x01') && (10 < DAT_20006c74)) {
    DAT_20006c74 = 0;
    FUN_080076ec();
    uVar1 = FUN_08008760();
    return uVar1;
  }
  return 0xff;
}



/* ==== 08008760 FUN_08008760 ==== */

undefined4 FUN_08008760(void)

{
  if (DAT_20006c7e == '\x01') {
    DAT_20006c7e = 0;
    DAT_20006c84 = 0;
    return 0;
  }
  if (DAT_20006c7f == '\x01') {
    DAT_20006c7f = 0;
    DAT_20006c84 = 0;
    return 1;
  }
  if (DAT_20006c80 == '\x01') {
    DAT_20006c80 = 0;
    DAT_20006c84 = 0;
    return 2;
  }
  return 0xffffffff;
}



/* ==== 08008798 FUN_08008798 ==== */

void FUN_08008798(void)

{
  return;
}



/* ==== 0800879c FUN_0800879c ==== */

void FUN_0800879c(void)

{
  DAT_20006c74 = 0;
  DAT_20006c78 = 0;
  DAT_20006c7a = 0;
  DAT_20006c7c = 0;
  DAT_20006c7e = 0;
  DAT_20006c7f = 0;
  DAT_20006c80 = 0;
  DAT_20006c81 = 0;
  DAT_20006c82 = 0;
  DAT_20006c83 = 0;
  DAT_20006c84 = 0;
  return;
}



/* ==== 080088b4 FUN_080088b4 ==== */

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x080088c2) */
/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x080088c2) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080088b4(byte *param_1)

{
  char cVar1;
  byte bVar2;
  undefined4 uVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *extraout_r3;
  byte *extraout_r3_00;
  undefined1 *puVar7;
  byte *pbVar8;
  undefined1 *unaff_r6;
  uint unaff_r7;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  undefined4 in_cr4;
  undefined4 in_cr6;
  undefined4 in_cr7;
  undefined8 in_d0;
  undefined8 in_d4;
  undefined8 unaff_d13;
  undefined8 in_d23;
  undefined8 in_d24;
  
  pbVar8 = &DAT_00000100;
  bVar11 = false;
  pbVar5 = (byte *)0x0;
  pbVar4 = &DAT_40040000;
  puVar7 = &DAT_20000254;
  bVar9 = (int)param_1 < 0;
  bVar10 = param_1 == (byte *)0x0;
  if (param_1 < (byte *)0x7) {
    bVar2 = param_1[0x80088c7];
  }
  else {
    bVar2 = 0x12;
  }
  pbVar6 = (byte *)((uint)bVar2 * 2);
  switch(bVar2) {
  case 0:
  case 1:
switchD_080088c2_caseD_2:
switchD_080088c2_caseD_3:
    pbVar5 = (byte *)0x12;
switchD_080088c2_caseD_4:
switchD_080088c2_caseD_5:
    pbVar6 = (byte *)(uint)DAT_20000257;
switchD_080088c2_caseD_6:
    bVar11 = (byte *)0xc7 < pbVar6;
    bVar10 = pbVar6 == (byte *)0xc8;
switchD_080088c2_caseD_7:
    if (bVar11 && !bVar10) {
switchD_080088c2_caseD_8:
      DAT_20000257 = (byte)pbVar5;
    }
switchD_080088c2_caseD_9:
    pbVar6 = (byte *)(uint)DAT_20000257;
switchD_080088c2_caseD_a:
    pbVar6 = pbVar6 + 1;
switchD_080088c2_caseD_b:
    pbVar6 = (byte *)((uint)pbVar6 & 0xff);
switchD_080088c2_caseD_c:
    DAT_20000257 = (byte)pbVar6;
switchD_080088c2_caseD_d:
    bVar11 = (byte *)0x13 < pbVar6;
    bVar10 = pbVar6 == &BusFault;
switchD_080088c2_caseD_e:
    if (bVar11 && !bVar10) {
switchD_080088c2_caseD_22:
      pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_080088c2_caseD_23:
      pbVar6 = (byte *)((uint)pbVar6 & 0xfffffeff);
switchD_080088c2_caseD_24:
    }
    else {
switchD_080088c2_caseD_f:
      pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_080088c2_caseD_10:
      pbVar6 = (byte *)((uint)pbVar6 | 0x100);
    }
switchD_080088c2_caseD_11:
    _DAT_40040004 = (ushort)pbVar6;
switchD_080088c2_caseD_12:
    pbVar6 = (byte *)(uint)DAT_20000258;
switchD_080088c2_caseD_13:
    bVar10 = pbVar6 == param_1;
switchD_080088c2_caseD_14:
    if (!bVar10) {
switchD_080088c2_caseD_15:
      DAT_20000258 = (byte)param_1;
switchD_080088c2_caseD_16:
      DAT_20000260 = pbVar5;
    }
switchD_080088c2_caseD_17:
    pbVar6 = (byte *)(uint)DAT_20000254;
switchD_080088c2_caseD_18:
    param_1 = (byte *)0x1;
switchD_080088c2_caseD_19:
    param_1 = (byte *)((int)param_1 << 9);
switchD_080088c2_caseD_1a:
    DAT_20000255 = SUB41(pbVar6,0);
switchD_080088c2_caseD_1b:
    bVar11 = pbVar6 != (byte *)0x0;
    bVar10 = pbVar6 == (byte *)0x1;
switchD_080088c2_caseD_1c:
    if (!bVar11 || bVar10) {
switchD_080088c2_caseD_1f:
      pbVar5 = (byte *)(uint)_DAT_40040004;
switchD_080088c2_caseD_20:
      pbVar5 = (byte *)((uint)pbVar5 & ~(uint)param_1);
switchD_080088c2_caseD_21:
    }
    else {
switchD_080088c2_caseD_1d:
      bVar11 = &Reset < pbVar6;
      bVar10 = pbVar6 == (byte *)0x5;
switchD_080088c2_caseD_1e:
      if (bVar11 && !bVar10) goto switchD_080088c2_caseD_1f;
switchD_080088c2_caseD_25:
      pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_080088c2_caseD_26:
      pbVar6 = (byte *)((uint)pbVar6 & 0xfffffeff);
switchD_080088c2_caseD_27:
      _DAT_40040004 = (ushort)pbVar6;
switchD_080088c2_caseD_28:
      pbVar8 = &DAT_20000254;
switchD_080088c2_caseD_29:
      pbVar6 = (byte *)(uint)DAT_20000259;
switchD_080088c2_caseD_2a:
      unaff_r7 = (uint)*pbVar8;
switchD_080088c2_caseD_2b:
      unaff_r7 = unaff_r7 - 2;
switchD_080088c2_caseD_2c:
      bVar10 = pbVar6 == (byte *)0x0;
switchD_080088c2_caseD_2d:
      if (!bVar10) {
switchD_080088c2_caseD_2e:
        pbVar8 = (byte *)0x4b;
switchD_080088c2_caseD_2f:
        pbVar8 = (byte *)((int)pbVar8 << 3);
switchD_080088c2_caseD_30:
        unaff_r6 = (undefined1 *)0x64;
switchD_080088c2_caseD_31:
        bVar10 = pbVar6 == (byte *)0x1;
switchD_080088c2_caseD_32:
        if (bVar10) {
switchD_080088c2_caseD_59:
          bVar11 = 2 < unaff_r7;
          bVar10 = unaff_r7 == 3;
switchD_080088c2_caseD_5a:
          if (!bVar11 || bVar10) {
switchD_080088c2_caseD_5b:
            pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_080088c2_caseD_5c:
            pbVar6 = (byte *)((uint)pbVar6 | (uint)param_1);
switchD_080088c2_caseD_5d:
            _DAT_40040004 = (ushort)pbVar6;
          }
switchD_080088c2_caseD_5e:
          pbVar6 = (byte *)(uint)DAT_20000258;
switchD_080088c2_caseD_5f:
          bVar10 = pbVar6 == (byte *)0x2;
switchD_080088c2_caseD_60:
          if (bVar10) {
switchD_080088c2_caseD_6b:
            DAT_2000025c = (ushort)pbVar8;
switchD_080088c2_caseD_6c:
          }
          else {
switchD_080088c2_caseD_61:
            bVar10 = pbVar6 == (byte *)0x3;
switchD_080088c2_caseD_62:
            if (bVar10) goto switchD_080088c2_caseD_6b;
switchD_080088c2_caseD_63:
            DAT_2000025c = (ushort)unaff_r6;
          }
switchD_080088c2_caseD_64:
          pbVar8 = (byte *)(uint)DAT_2000025c;
switchD_080088c2_caseD_65:
          pbVar6 = DAT_20000260;
switchD_080088c2_caseD_66:
          bVar11 = pbVar8 <= pbVar6;
switchD_080088c2_caseD_67:
          if (!bVar11) {
            return;
          }
switchD_080088c2_caseD_68:
          pbVar6 = (byte *)0x2;
switchD_080088c2_caseD_69:
          DAT_20000259 = (byte)pbVar6;
switchD_080088c2_caseD_6a:
        }
        else {
switchD_080088c2_caseD_33:
          bVar10 = pbVar6 == (byte *)0x2;
switchD_080088c2_caseD_34:
          if (bVar10) {
switchD_080088c2_caseD_6f:
            pbVar8 = (byte *)0xff;
switchD_080088c2_caseD_70:
            pbVar6 = DAT_20000260;
switchD_080088c2_caseD_71:
            pbVar8 = pbVar8 + 0x2d;
switchD_080088c2_caseD_72:
            bVar11 = pbVar8 <= pbVar6;
switchD_080088c2_caseD_73:
            if (!bVar11) {
              return;
            }
switchD_080088c2_caseD_74:
            pbVar6 = (byte *)0x3;
            goto switchD_080088c2_caseD_75;
          }
switchD_080088c2_caseD_35:
          bVar10 = pbVar6 == (byte *)0x3;
switchD_080088c2_caseD_36:
          if (!bVar10) {
            return;
          }
switchD_080088c2_caseD_37:
          bVar11 = 2 < unaff_r7;
          bVar10 = unaff_r7 == 3;
switchD_080088c2_caseD_38:
          if (!bVar11 || bVar10) {
switchD_080088c2_caseD_39:
            pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_080088c2_caseD_3a:
            pbVar6 = (byte *)((uint)pbVar6 | (uint)param_1);
switchD_080088c2_caseD_3b:
            _DAT_40040004 = (ushort)pbVar6;
          }
switchD_080088c2_caseD_3c:
          pbVar6 = (byte *)(uint)DAT_20000258;
switchD_080088c2_caseD_3d:
          bVar10 = pbVar6 == (byte *)0x2;
switchD_080088c2_caseD_3e:
          if (bVar10) {
switchD_080088c2_caseD_7c:
            DAT_2000025c = (ushort)pbVar8;
switchD_080088c2_caseD_7d:
          }
          else {
switchD_080088c2_caseD_3f:
            bVar10 = pbVar6 == (byte *)0x3;
switchD_080088c2_caseD_40:
            if (!bVar10) {
switchD_080088c2_caseD_41:
              bVar10 = pbVar6 == &Reset;
switchD_080088c2_caseD_42:
              if (bVar10) goto switchD_080088c2_caseD_7c;
            }
switchD_080088c2_caseD_43:
            DAT_2000025c = (ushort)unaff_r6;
          }
switchD_080088c2_caseD_44:
          pbVar8 = (byte *)(uint)DAT_2000025c;
switchD_080088c2_caseD_45:
          pbVar6 = DAT_20000260;
switchD_080088c2_caseD_46:
          bVar11 = pbVar8 <= pbVar6;
switchD_080088c2_caseD_47:
          if (!bVar11) {
            return;
          }
switchD_080088c2_caseD_48:
          DAT_20000259 = (byte)pbVar5;
        }
switchD_080088c2_caseD_49:
        DAT_20000260 = pbVar5;
switchD_080088c2_caseD_4a:
        bVar11 = 2 < unaff_r7;
        bVar10 = unaff_r7 == 3;
switchD_080088c2_caseD_4b:
        if (bVar11 && !bVar10) {
switchD_080088c2_caseD_4c:
          return;
        }
        goto switchD_080088c2_caseD_1f;
      }
switchD_080088c2_caseD_4d:
      bVar11 = 2 < unaff_r7;
      bVar10 = unaff_r7 == 3;
switchD_080088c2_caseD_4e:
      if (!bVar11 || bVar10) {
switchD_080088c2_caseD_4f:
        pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_080088c2_caseD_50:
        pbVar6 = (byte *)((uint)pbVar6 & ~(uint)param_1);
switchD_080088c2_caseD_51:
        _DAT_40040004 = (ushort)pbVar6;
      }
switchD_080088c2_caseD_52:
      pbVar8 = (byte *)0x7d;
switchD_080088c2_caseD_53:
      pbVar6 = DAT_20000260;
switchD_080088c2_caseD_54:
      pbVar8 = (byte *)((int)pbVar8 << 3);
switchD_080088c2_caseD_55:
      bVar11 = pbVar8 <= pbVar6;
switchD_080088c2_caseD_56:
      if (!bVar11) {
        return;
      }
switchD_080088c2_caseD_57:
      pbVar6 = (byte *)0x1;
switchD_080088c2_caseD_58:
switchD_080088c2_caseD_75:
      DAT_20000259 = (byte)pbVar6;
switchD_080088c2_caseD_76:
      DAT_20000260 = pbVar5;
switchD_080088c2_caseD_77:
      bVar11 = 2 < unaff_r7;
      bVar10 = unaff_r7 == 3;
switchD_080088c2_caseD_78:
      if (bVar11 && !bVar10) {
        return;
      }
switchD_080088c2_caseD_79:
      pbVar5 = (byte *)(uint)_DAT_40040004;
switchD_080088c2_caseD_7a:
      pbVar5 = (byte *)((uint)pbVar5 | (uint)param_1);
switchD_080088c2_caseD_7b:
    }
switchD_080088c2_caseD_6d:
    _DAT_40040004 = (ushort)pbVar5;
switchD_080088c2_caseD_6e:
    return;
  case 2:
    goto switchD_080088c2_caseD_2;
  case 3:
    goto switchD_080088c2_caseD_3;
  case 4:
    goto switchD_080088c2_caseD_4;
  case 5:
    goto switchD_080088c2_caseD_5;
  case 6:
    goto switchD_080088c2_caseD_6;
  case 7:
    goto switchD_080088c2_caseD_7;
  case 8:
    goto switchD_080088c2_caseD_8;
  case 9:
    goto switchD_080088c2_caseD_9;
  case 10:
    goto switchD_080088c2_caseD_a;
  case 0xb:
    goto switchD_080088c2_caseD_b;
  case 0xc:
    goto switchD_080088c2_caseD_c;
  case 0xd:
    goto switchD_080088c2_caseD_d;
  case 0xe:
    goto switchD_080088c2_caseD_e;
  case 0xf:
    goto switchD_080088c2_caseD_f;
  case 0x10:
    goto switchD_080088c2_caseD_10;
  case 0x11:
    goto switchD_080088c2_caseD_11;
  case 0x12:
    goto switchD_080088c2_caseD_12;
  case 0x13:
    goto switchD_080088c2_caseD_13;
  case 0x14:
    goto switchD_080088c2_caseD_14;
  case 0x15:
    goto switchD_080088c2_caseD_15;
  case 0x16:
    goto switchD_080088c2_caseD_16;
  case 0x17:
    goto switchD_080088c2_caseD_17;
  case 0x18:
    goto switchD_080088c2_caseD_18;
  case 0x19:
    goto switchD_080088c2_caseD_19;
  case 0x1a:
    goto switchD_080088c2_caseD_1a;
  case 0x1b:
    goto switchD_080088c2_caseD_1b;
  case 0x1c:
    goto switchD_080088c2_caseD_1c;
  case 0x1d:
    goto switchD_080088c2_caseD_1d;
  case 0x1e:
    goto switchD_080088c2_caseD_1e;
  case 0x1f:
    goto switchD_080088c2_caseD_1f;
  case 0x20:
    goto switchD_080088c2_caseD_20;
  case 0x21:
    goto switchD_080088c2_caseD_21;
  case 0x22:
    goto switchD_080088c2_caseD_22;
  case 0x23:
    goto switchD_080088c2_caseD_23;
  case 0x24:
    goto switchD_080088c2_caseD_24;
  case 0x25:
    goto switchD_080088c2_caseD_25;
  case 0x26:
    goto switchD_080088c2_caseD_26;
  case 0x27:
    goto switchD_080088c2_caseD_27;
  case 0x28:
    goto switchD_080088c2_caseD_28;
  case 0x29:
    goto switchD_080088c2_caseD_29;
  case 0x2a:
    goto switchD_080088c2_caseD_2a;
  case 0x2b:
    goto switchD_080088c2_caseD_2b;
  case 0x2c:
    goto switchD_080088c2_caseD_2c;
  case 0x2d:
    goto switchD_080088c2_caseD_2d;
  case 0x2e:
    goto switchD_080088c2_caseD_2e;
  case 0x2f:
    goto switchD_080088c2_caseD_2f;
  case 0x30:
    goto switchD_080088c2_caseD_30;
  case 0x31:
    goto switchD_080088c2_caseD_31;
  case 0x32:
    goto switchD_080088c2_caseD_32;
  case 0x33:
    goto switchD_080088c2_caseD_33;
  case 0x34:
    goto switchD_080088c2_caseD_34;
  case 0x35:
    goto switchD_080088c2_caseD_35;
  case 0x36:
    goto switchD_080088c2_caseD_36;
  case 0x37:
    goto switchD_080088c2_caseD_37;
  case 0x38:
    goto switchD_080088c2_caseD_38;
  case 0x39:
    goto switchD_080088c2_caseD_39;
  case 0x3a:
    goto switchD_080088c2_caseD_3a;
  case 0x3b:
    goto switchD_080088c2_caseD_3b;
  case 0x3c:
    goto switchD_080088c2_caseD_3c;
  case 0x3d:
    goto switchD_080088c2_caseD_3d;
  case 0x3e:
    goto switchD_080088c2_caseD_3e;
  case 0x3f:
    goto switchD_080088c2_caseD_3f;
  case 0x40:
    goto switchD_080088c2_caseD_40;
  case 0x41:
    goto switchD_080088c2_caseD_41;
  case 0x42:
    goto switchD_080088c2_caseD_42;
  case 0x43:
    goto switchD_080088c2_caseD_43;
  case 0x44:
    goto switchD_080088c2_caseD_44;
  case 0x45:
    goto switchD_080088c2_caseD_45;
  case 0x46:
    goto switchD_080088c2_caseD_46;
  case 0x47:
    goto switchD_080088c2_caseD_47;
  case 0x48:
    goto switchD_080088c2_caseD_48;
  case 0x49:
    goto switchD_080088c2_caseD_49;
  case 0x4a:
    goto switchD_080088c2_caseD_4a;
  case 0x4b:
    goto switchD_080088c2_caseD_4b;
  case 0x4c:
    goto switchD_080088c2_caseD_4c;
  case 0x4d:
    goto switchD_080088c2_caseD_4d;
  case 0x4e:
    goto switchD_080088c2_caseD_4e;
  case 0x4f:
    goto switchD_080088c2_caseD_4f;
  case 0x50:
    goto switchD_080088c2_caseD_50;
  case 0x51:
    goto switchD_080088c2_caseD_51;
  case 0x52:
    goto switchD_080088c2_caseD_52;
  case 0x53:
    goto switchD_080088c2_caseD_53;
  case 0x54:
    goto switchD_080088c2_caseD_54;
  case 0x55:
    goto switchD_080088c2_caseD_55;
  case 0x56:
    goto switchD_080088c2_caseD_56;
  case 0x57:
    goto switchD_080088c2_caseD_57;
  case 0x58:
    goto switchD_080088c2_caseD_58;
  case 0x59:
    goto switchD_080088c2_caseD_59;
  case 0x5a:
    goto switchD_080088c2_caseD_5a;
  case 0x5b:
    goto switchD_080088c2_caseD_5b;
  case 0x5c:
    goto switchD_080088c2_caseD_5c;
  case 0x5d:
    goto switchD_080088c2_caseD_5d;
  case 0x5e:
    goto switchD_080088c2_caseD_5e;
  case 0x5f:
    goto switchD_080088c2_caseD_5f;
  case 0x60:
    goto switchD_080088c2_caseD_60;
  case 0x61:
    goto switchD_080088c2_caseD_61;
  case 0x62:
    goto switchD_080088c2_caseD_62;
  case 99:
    goto switchD_080088c2_caseD_63;
  case 100:
    goto switchD_080088c2_caseD_64;
  case 0x65:
    goto switchD_080088c2_caseD_65;
  case 0x66:
    goto switchD_080088c2_caseD_66;
  case 0x67:
    goto switchD_080088c2_caseD_67;
  case 0x68:
    goto switchD_080088c2_caseD_68;
  case 0x69:
    goto switchD_080088c2_caseD_69;
  case 0x6a:
    goto switchD_080088c2_caseD_6a;
  case 0x6b:
    goto switchD_080088c2_caseD_6b;
  case 0x6c:
    goto switchD_080088c2_caseD_6c;
  case 0x6d:
    goto switchD_080088c2_caseD_6d;
  case 0x6e:
    goto switchD_080088c2_caseD_6e;
  case 0x6f:
    goto switchD_080088c2_caseD_6f;
  case 0x70:
    goto switchD_080088c2_caseD_70;
  case 0x71:
    goto switchD_080088c2_caseD_71;
  case 0x72:
    goto switchD_080088c2_caseD_72;
  case 0x73:
    goto switchD_080088c2_caseD_73;
  case 0x74:
    goto switchD_080088c2_caseD_74;
  case 0x75:
    goto switchD_080088c2_caseD_75;
  case 0x76:
    goto switchD_080088c2_caseD_76;
  case 0x77:
    goto switchD_080088c2_caseD_77;
  case 0x78:
    goto switchD_080088c2_caseD_78;
  case 0x79:
    goto switchD_080088c2_caseD_79;
  case 0x7a:
    goto switchD_080088c2_caseD_7a;
  case 0x7b:
    goto switchD_080088c2_caseD_7b;
  case 0x7c:
    goto switchD_080088c2_caseD_7c;
  case 0x7d:
    goto switchD_080088c2_caseD_7d;
  case 0x7e:
  case 0x7f:
switchD_080088c2_caseD_80:
switchD_080088c2_caseD_81:
switchD_080088c2_caseD_82:
switchD_080088c2_caseD_83:
switchD_080088c2_caseD_84:
    pbVar4 = &DAT_200002dd;
switchD_080088c2_caseD_85:
    pbVar6 = (byte *)(uint)*pbVar4;
switchD_080088c2_caseD_86:
    pbVar5 = &DAT_200002de;
switchD_080088c2_caseD_87:
    param_1 = &DAT_20000254;
switchD_080088c2_caseD_88:
    bVar10 = pbVar6 == (byte *)0x0;
switchD_080088c2_caseD_89:
    if (bVar10) {
switchD_080088c2_caseD_8a:
      pbVar6 = (byte *)(uint)*pbVar5;
switchD_080088c2_caseD_8b:
      bVar10 = pbVar6 == (byte *)0x0;
switchD_080088c2_caseD_8c:
      if (!bVar10) goto switchD_080088c2_caseD_8d;
switchD_080088c2_caseD_9a:
      pbVar4 = &DAT_200002e1;
switchD_080088c2_caseD_9b:
      pbVar4 = (byte *)(uint)*pbVar4;
switchD_080088c2_caseD_9c:
      bVar10 = pbVar4 == (byte *)0x0;
switchD_080088c2_caseD_9d:
      if (bVar10) {
switchD_080088c2_caseD_a0:
        pbVar4 = &DAT_200002df;
switchD_080088c2_caseD_a1:
        pbVar4 = (byte *)(uint)*pbVar4;
switchD_080088c2_caseD_a2:
        bVar9 = (int)pbVar4 << 0x1a < 0;
switchD_080088c2_caseD_a3:
        if (bVar9) {
switchD_080088c2_caseD_a4:
          pbVar4 = (byte *)0x1;
switchD_080088c2_caseD_a5:
        }
        else {
switchD_080088c2_caseD_a6:
          pbVar4 = &DAT_200002e2;
switchD_080088c2_caseD_a7:
          pbVar4 = (byte *)(uint)*pbVar4;
switchD_080088c2_caseD_a8:
          bVar10 = pbVar4 == (byte *)0x0;
switchD_080088c2_caseD_a9:
          if (bVar10) {
switchD_080088c2_caseD_aa:
            pbVar4 = &DAT_200002e3;
switchD_080088c2_caseD_ab:
            pbVar4 = (byte *)(uint)*pbVar4;
switchD_080088c2_caseD_ac:
            bVar10 = pbVar4 == (byte *)0x0;
switchD_080088c2_caseD_ad:
            if (bVar10) goto switchD_080088c2_caseD_af;
          }
switchD_080088c2_caseD_ae:
          pbVar4 = (byte *)0x2;
        }
      }
      else {
switchD_080088c2_caseD_9e:
        pbVar4 = &Reset;
switchD_080088c2_caseD_9f:
      }
switchD_080088c2_caseD_af:
      *param_1 = (byte)pbVar4;
    }
    else {
switchD_080088c2_caseD_8d:
      pbVar6 = (byte *)(uint)*pbVar4;
switchD_080088c2_caseD_8e:
      bVar10 = (uint)pbVar6 >> 6 == 0;
switchD_080088c2_caseD_8f:
      if (!bVar10) {
switchD_080088c2_caseD_90:
        pbVar4 = (byte *)0x5;
switchD_080088c2_caseD_91:
        goto switchD_080088c2_caseD_af;
      }
switchD_080088c2_caseD_92:
      pbVar4 = (byte *)(uint)*pbVar4;
switchD_080088c2_caseD_93:
      bVar10 = ((uint)pbVar4 & 0x3f) == 0;
switchD_080088c2_caseD_94:
      if (!bVar10) {
switchD_080088c2_caseD_98:
        pbVar4 = (byte *)0x3;
switchD_080088c2_caseD_99:
        goto switchD_080088c2_caseD_af;
      }
switchD_080088c2_caseD_95:
      pbVar4 = (byte *)(uint)*pbVar5;
switchD_080088c2_caseD_96:
      bVar10 = ((uint)pbVar4 & 0x7f) == 0;
switchD_080088c2_caseD_97:
      if (!bVar10) goto switchD_080088c2_caseD_98;
    }
switchD_080088c2_caseD_b0:
    param_1 = (byte *)(uint)*param_1;
switchD_080088c2_caseD_b1:
    FUN_080088b4(param_1);
switchD_080088c2_caseD_b3:
    return;
  case 0x80:
    goto switchD_080088c2_caseD_80;
  case 0x81:
    goto switchD_080088c2_caseD_81;
  case 0x82:
    goto switchD_080088c2_caseD_82;
  case 0x83:
    goto switchD_080088c2_caseD_83;
  case 0x84:
    goto switchD_080088c2_caseD_84;
  case 0x85:
    goto switchD_080088c2_caseD_85;
  case 0x86:
    goto switchD_080088c2_caseD_86;
  case 0x87:
    goto switchD_080088c2_caseD_87;
  case 0x88:
    goto switchD_080088c2_caseD_88;
  case 0x89:
    goto switchD_080088c2_caseD_89;
  case 0x8a:
    goto switchD_080088c2_caseD_8a;
  case 0x8b:
    goto switchD_080088c2_caseD_8b;
  case 0x8c:
    goto switchD_080088c2_caseD_8c;
  case 0x8d:
    goto switchD_080088c2_caseD_8d;
  case 0x8e:
    goto switchD_080088c2_caseD_8e;
  case 0x8f:
    goto switchD_080088c2_caseD_8f;
  case 0x90:
    goto switchD_080088c2_caseD_90;
  case 0x91:
    goto switchD_080088c2_caseD_91;
  case 0x92:
    goto switchD_080088c2_caseD_92;
  case 0x93:
    goto switchD_080088c2_caseD_93;
  case 0x94:
    goto switchD_080088c2_caseD_94;
  case 0x95:
    goto switchD_080088c2_caseD_95;
  case 0x96:
    goto switchD_080088c2_caseD_96;
  case 0x97:
    goto switchD_080088c2_caseD_97;
  case 0x98:
    goto switchD_080088c2_caseD_98;
  case 0x99:
    goto switchD_080088c2_caseD_99;
  case 0x9a:
    goto switchD_080088c2_caseD_9a;
  case 0x9b:
    goto switchD_080088c2_caseD_9b;
  case 0x9c:
    goto switchD_080088c2_caseD_9c;
  case 0x9d:
    goto switchD_080088c2_caseD_9d;
  case 0x9e:
    goto switchD_080088c2_caseD_9e;
  case 0x9f:
    goto switchD_080088c2_caseD_9f;
  case 0xa0:
    goto switchD_080088c2_caseD_a0;
  case 0xa1:
    goto switchD_080088c2_caseD_a1;
  case 0xa2:
    goto switchD_080088c2_caseD_a2;
  case 0xa3:
    goto switchD_080088c2_caseD_a3;
  case 0xa4:
    goto switchD_080088c2_caseD_a4;
  case 0xa5:
    goto switchD_080088c2_caseD_a5;
  case 0xa6:
    goto switchD_080088c2_caseD_a6;
  case 0xa7:
    goto switchD_080088c2_caseD_a7;
  case 0xa8:
    goto switchD_080088c2_caseD_a8;
  case 0xa9:
    goto switchD_080088c2_caseD_a9;
  case 0xaa:
    goto switchD_080088c2_caseD_aa;
  case 0xab:
    goto switchD_080088c2_caseD_ab;
  case 0xac:
    goto switchD_080088c2_caseD_ac;
  case 0xad:
    goto switchD_080088c2_caseD_ad;
  case 0xae:
    goto switchD_080088c2_caseD_ae;
  case 0xaf:
    goto switchD_080088c2_caseD_af;
  case 0xb0:
    goto switchD_080088c2_caseD_b0;
  case 0xb1:
    goto switchD_080088c2_caseD_b1;
  case 0xb2:
    FloatVectorPairwiseAdd(in_d4,in_d0,2);
  case 0xb4:
switchD_080088c2_caseD_b5:
switchD_080088c2_caseD_b6:
switchD_080088c2_caseD_b7:
switchD_080088c2_caseD_b8:
switchD_080088c2_caseD_b9:
switchD_080088c2_caseD_ba:
switchD_080088c2_caseD_bb:
switchD_080088c2_caseD_bc:
switchD_080088c2_caseD_bd:
switchD_080088c2_caseD_be:
switchD_080088c2_caseD_bf:
switchD_080088c2_caseD_c0:
switchD_080088c2_caseD_c1:
switchD_080088c2_caseD_c2:
switchD_080088c2_caseD_c3:
switchD_080088c2_caseD_c4:
    param_1 = (byte *)0x0;
switchD_080088c2_caseD_c5:
    param_1 = (byte *)((uint)param_1 >> 0x1c);
switchD_080088c2_caseD_c6:
switchD_080088c2_caseD_c7:
switchD_080088c2_caseD_c8:
switchD_080088c2_caseD_c9:
switchD_080088c2_caseD_ca:
    param_1 = (byte *)~(uint)param_1;
switchD_080088c2_caseD_cb:
    param_1 = param_1 + 1;
switchD_080088c2_caseD_cc:
    pbVar4 = (byte *)0x0;
switchD_080088c2_caseD_cd:
switchD_080088c2_caseD_ce:
    param_1 = (byte *)((int)param_1 << 0xc);
switchD_080088c2_caseD_cf:
    pbVar4 = (byte *)((uint)pbVar4 >> 0x14);
switchD_080088c2_caseD_d0:
    param_1 = param_1 + (int)pbVar4;
switchD_080088c2_caseD_d1:
    puVar7 = (undefined1 *)((uint)param_1 & 0xffff);
switchD_080088c2_caseD_d2:
    param_1 = (byte *)((uint)puVar7 >> 8);
switchD_080088c2_caseD_d3:
    pbVar4 = &DAT_200003af;
switchD_080088c2_caseD_d4:
    FUN_0800781e(param_1,pbVar4);
    pbVar6 = extraout_r3;
switchD_080088c2_caseD_d6:
    pbVar8 = &DAT_200003af;
    break;
  case 0xb3:
    goto switchD_080088c2_caseD_b3;
  case 0xb5:
    goto switchD_080088c2_caseD_b5;
  case 0xb6:
    goto switchD_080088c2_caseD_b6;
  case 0xb7:
    goto switchD_080088c2_caseD_b7;
  case 0xb8:
    goto switchD_080088c2_caseD_b8;
  case 0xb9:
    goto switchD_080088c2_caseD_b9;
  case 0xba:
    goto switchD_080088c2_caseD_ba;
  case 0xbb:
    goto switchD_080088c2_caseD_bb;
  case 0xbc:
    goto switchD_080088c2_caseD_bc;
  case 0xbd:
    goto switchD_080088c2_caseD_bd;
  case 0xbe:
    goto switchD_080088c2_caseD_be;
  case 0xbf:
    goto switchD_080088c2_caseD_bf;
  case 0xc0:
    goto switchD_080088c2_caseD_c0;
  case 0xc1:
    goto switchD_080088c2_caseD_c1;
  case 0xc2:
    goto switchD_080088c2_caseD_c2;
  case 0xc3:
    goto switchD_080088c2_caseD_c3;
  case 0xc4:
    goto switchD_080088c2_caseD_c4;
  case 0xc5:
    goto switchD_080088c2_caseD_c5;
  case 0xc6:
    goto switchD_080088c2_caseD_c6;
  case 199:
    goto switchD_080088c2_caseD_c7;
  case 200:
    goto switchD_080088c2_caseD_c8;
  case 0xc9:
    goto switchD_080088c2_caseD_c9;
  case 0xca:
    goto switchD_080088c2_caseD_ca;
  case 0xcb:
    goto switchD_080088c2_caseD_cb;
  case 0xcc:
    goto switchD_080088c2_caseD_cc;
  case 0xcd:
    goto switchD_080088c2_caseD_cd;
  case 0xce:
    goto switchD_080088c2_caseD_ce;
  case 0xcf:
    goto switchD_080088c2_caseD_cf;
  case 0xd0:
    goto switchD_080088c2_caseD_d0;
  case 0xd1:
    goto switchD_080088c2_caseD_d1;
  case 0xd2:
    goto switchD_080088c2_caseD_d2;
  case 0xd3:
    goto switchD_080088c2_caseD_d3;
  case 0xd4:
    goto switchD_080088c2_caseD_d4;
  case 0xd5:
    coprocessor_function2(0xd,0xd,0,in_cr4,in_cr6,in_cr7);
    break;
  case 0xd6:
    goto switchD_080088c2_caseD_d6;
  case 0xd8:
    goto switchD_080088c2_caseD_d8;
  case 0xd9:
    goto switchD_080088c2_caseD_d9;
  case 0xda:
    goto switchD_080088c2_caseD_da;
  case 0xdb:
    goto switchD_080088c2_caseD_db;
  case 0xdc:
    goto switchD_080088c2_caseD_dc;
  case 0xdd:
    goto switchD_080088c2_caseD_dd;
  case 0xde:
    VectorComplexMultiplyAccumulateByElement(in_d23,unaff_d13,in_d24,0,4);
    goto switchD_080088c2_caseD_e0;
  case 0xdf:
    goto switchD_080088c2_caseD_df;
  case 0xe0:
    goto switchD_080088c2_caseD_e0;
  case 0xe1:
    goto switchD_080088c2_caseD_e1;
  case 0xe2:
    goto switchD_080088c2_caseD_e2;
  case 0xe3:
    goto switchD_080088c2_caseD_e3;
  case 0xe4:
  case 0xe5:
code_r0x08008a92:
switchD_080088c2_caseD_e7:
switchD_080088c2_caseD_e8:
    param_1 = &DAT_200003f8;
switchD_080088c2_caseD_e9:
    unaff_r6 = &DAT_200002a4;
switchD_080088c2_caseD_ea:
    param_1 = (byte *)(uint)*param_1;
switchD_080088c2_caseD_eb:
    puVar7 = unaff_r6;
    unaff_r6 = puVar7;
switchD_080088c2_caseD_ec:
    param_1 = (byte *)((int)param_1 << 0x1e);
switchD_080088c2_caseD_ed:
switchD_080088c2_caseD_ee:
    puVar7 = puVar7 + 0x20;
switchD_080088c2_caseD_ef:
    bVar9 = (int)param_1 < 0;
switchD_080088c2_caseD_f0:
    if (bVar9) {
switchD_080088c2_caseD_f1:
      puVar7[0x12] = 0;
switchD_080088c2_caseD_f2:
      unaff_r6[6] = 0;
switchD_080088c2_caseD_f3:
LAB_08008af6:
      puVar7[0x1b] = puVar7[0x1b] & 0x7f;
      return;
    }
switchD_080088c2_caseD_f4:
    pbVar4 = (byte *)0x7;
switchD_080088c2_caseD_f5:
    param_1 = (byte *)0x2;
switchD_080088c2_caseD_f6:
    param_1 = (byte *)FUN_0800926c(param_1,pbVar4);
switchD_080088c2_caseD_f8:
    param_1 = (byte *)((int)param_1 << 0x18);
switchD_080088c2_caseD_f9:
    pbVar4 = (byte *)0x1;
switchD_080088c2_caseD_fa:
    bVar9 = (int)param_1 < 0;
switchD_080088c2_caseD_fb:
    if (bVar9) {
      cVar1 = puVar7[0x11];
      puVar7[0x11] = cVar1 + 1U;
      if (4 < (byte)(cVar1 + 1U)) {
        puVar7[0x12] = 0;
        puVar7[0x11] = 0;
        unaff_r6[6] = (char)pbVar4;
        goto LAB_08008af6;
      }
    }
    else {
switchD_080088c2_caseD_fc:
      puVar7[0x11] = 0;
switchD_080088c2_caseD_fd:
      param_1 = (byte *)(uint)(byte)puVar7[0x12];
switchD_080088c2_caseD_fe:
      bVar10 = param_1 == (byte *)0x0;
switchD_080088c2_caseD_ff:
      if (bVar10) {
        puVar7[0x12] = (char)pbVar4;
        puVar7[0x1b] = puVar7[0x1b] | 0x80;
        uVar3 = FUN_0800b0e8(0x14,8,0);
        FUN_0800b138(0x18,uVar3);
      }
    }
    return;
  case 0xe6:
    goto code_r0x08008a92;
  case 0xe7:
    goto switchD_080088c2_caseD_e7;
  case 0xe8:
    goto switchD_080088c2_caseD_e8;
  case 0xe9:
    goto switchD_080088c2_caseD_e9;
  case 0xea:
    goto switchD_080088c2_caseD_ea;
  case 0xeb:
    goto switchD_080088c2_caseD_eb;
  case 0xec:
    goto switchD_080088c2_caseD_ec;
  case 0xed:
    goto switchD_080088c2_caseD_ed;
  case 0xee:
    goto switchD_080088c2_caseD_ee;
  case 0xef:
    goto switchD_080088c2_caseD_ef;
  case 0xf0:
    goto switchD_080088c2_caseD_f0;
  case 0xf1:
    goto switchD_080088c2_caseD_f1;
  case 0xf2:
    goto switchD_080088c2_caseD_f2;
  case 0xf3:
    goto switchD_080088c2_caseD_f3;
  case 0xf4:
    goto switchD_080088c2_caseD_f4;
  case 0xf5:
    goto switchD_080088c2_caseD_f5;
  case 0xf6:
    goto switchD_080088c2_caseD_f6;
  case 0xf7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf8:
    goto switchD_080088c2_caseD_f8;
  case 0xf9:
    goto switchD_080088c2_caseD_f9;
  case 0xfa:
    goto switchD_080088c2_caseD_fa;
  case 0xfb:
    goto switchD_080088c2_caseD_fb;
  case 0xfc:
    goto switchD_080088c2_caseD_fc;
  case 0xfd:
    goto switchD_080088c2_caseD_fd;
  case 0xfe:
    goto switchD_080088c2_caseD_fe;
  case 0xff:
    goto switchD_080088c2_caseD_ff;
  }
  param_1 = (byte *)(uint)*pbVar8;
switchD_080088c2_caseD_d8:
  pbVar6[9] = (byte)param_1;
switchD_080088c2_caseD_d9:
  param_1 = (byte *)(uint)pbVar8[1];
switchD_080088c2_caseD_da:
  pbVar6[10] = (byte)param_1;
switchD_080088c2_caseD_db:
  param_1 = (byte *)((uint)puVar7 & 0xff);
switchD_080088c2_caseD_dc:
  pbVar4 = pbVar8;
  pbVar8 = pbVar4;
switchD_080088c2_caseD_dd:
  FUN_0800781e(param_1,pbVar4);
  pbVar6 = extraout_r3_00;
switchD_080088c2_caseD_df:
  param_1 = (byte *)(uint)*pbVar8;
switchD_080088c2_caseD_e0:
  pbVar6[0xb] = (byte)param_1;
switchD_080088c2_caseD_e1:
  param_1 = (byte *)(uint)pbVar8[1];
switchD_080088c2_caseD_e2:
  pbVar6[0xc] = (byte)param_1;
switchD_080088c2_caseD_e3:
  return;
}



/* ==== 080089cc caseD_83 ==== */

void switchD_080088c2::caseD_83(void)

{
  if ((DAT_200002dd == 0) && (DAT_200002de == 0)) {
    if (DAT_200002e1 == '\0') {
      if ((int)((uint)DAT_200002df << 0x1a) < 0) {
        DAT_20000254 = 1;
      }
      else if ((DAT_200002e2 != '\0') || (DAT_20000254 = 0, DAT_200002e3 != '\0')) {
        DAT_20000254 = 2;
      }
    }
    else {
      DAT_20000254 = 4;
    }
  }
  else if (DAT_200002dd >> 6 == 0) {
    if (((DAT_200002dd & 0x3f) != 0) || ((DAT_200002de & 0x7f) != 0)) {
      DAT_20000254 = 3;
    }
  }
  else {
    DAT_20000254 = 5;
  }
  FUN_080088b4(DAT_20000254);
  return;
}



/* ==== 08008a4c caseD_c3 ==== */

void switchD_080088c2::caseD_c3(undefined4 param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int extraout_r3;
  int extraout_r3_00;
  
  uVar2 = (param_2 & 0xfff) >> 8;
  uVar1 = (~(param_2 + ((param_2 & 0xff) >> 4) + uVar2) + 1) * 0x1000 + (param_2 & 0xfff);
  FUN_0800781e((uVar1 & 0xffff) >> 8,&DAT_200003af,uVar2,param_1);
  *(undefined1 *)(extraout_r3 + 9) = DAT_200003af;
  *(undefined1 *)(extraout_r3 + 10) = DAT_200003b0;
  FUN_0800781e(uVar1 & 0xff,&DAT_200003af);
  *(undefined1 *)(extraout_r3_00 + 0xb) = DAT_200003af;
  *(undefined1 *)(extraout_r3_00 + 0xc) = DAT_200003b0;
  return;
}



/* ==== 08008b08 FUN_08008b08 ==== */

void FUN_08008b08(void)

{
  int iVar1;
  uint uVar2;
  ushort uVar3;
  undefined4 in_r3;
  uint uVar4;
  
  iVar1 = FUN_08012018();
  if ((DAT_200002e2 != '\0') || (DAT_20006618 = 0, DAT_200002e3 != '\0')) {
    DAT_20006618 = 1;
  }
  uVar4 = (uint)DAT_200001ec;
  for (uVar2 = 0; uVar2 < uVar4; uVar2 = uVar2 + 1 & 0xff) {
    *(undefined2 *)(&DAT_2000661a + uVar2 * 2) = (&DAT_20006738)[uVar2];
  }
  uVar2 = 0;
  do {
    uVar3 = (&DAT_20006760)[uVar2];
    if (uVar3 < 0x91b) goto LAB_08008b80;
    uVar4 = uVar2;
    while( true ) {
      uVar2 = uVar4 + 1 & 0xff;
      (&DAT_2000665c)[uVar4] = uVar3;
      if (7 < uVar2) {
        DAT_20006668 = DAT_2000031c;
        DAT_2000666a = DAT_2000031e;
        if (iVar1 - 0x800000U < 0x451c4000) {
          iVar1 = FUN_0801453c(iVar1,&DAT_42480000);
        }
        else if (iVar1 + 0x7f800000U < 0x451c4000) {
          iVar1 = FUN_08014790(iVar1,&DAT_42480000,&DAT_42480000,iVar1 + 0x7f800000U,in_r3);
        }
        FUN_08004464(iVar1,0x41200000);
        DAT_20006670 = FUN_080045c4();
        DAT_20006672 = DAT_200002fc;
        DAT_20006674 = FUN_08004610(DAT_200001dc);
        DAT_20006676 = DAT_200002a5;
        DAT_20006678 = FUN_08004610(DAT_200001e4);
        DAT_20006684 = DAT_200002e3;
        DAT_20006683 = DAT_200002e2;
        DAT_20006682 = DAT_200002e1;
        DAT_20006681 = DAT_200002e0;
        DAT_20006680 = DAT_200002df;
        DAT_2000667f = DAT_200002de;
        DAT_2000667e = DAT_200002dd;
        DAT_2000667c = DAT_200001d8;
        DAT_2000667a = DAT_200001d6;
        DAT_20006686 = DAT_200001bc;
        DAT_2000668a = DAT_200001ec;
        DAT_20006688 = DAT_200001be;
        return;
      }
      if (uVar2 < 4) break;
LAB_08008b80:
      uVar3 = 0;
      uVar4 = uVar2;
    }
  } while( true );
}



/* ==== 08008ca8 FUN_08008ca8 ==== */

void FUN_08008ca8(void)

{
  undefined4 uVar1;
  
  if (DAT_2000031c < DAT_200066a6) {
    DAT_200002cd = 0;
    if ((-1 < (int)((uint)DAT_200002e3 << 0x19)) || (DAT_200002cf = DAT_200002cf + 1, DAT_200002cf < 5)) goto LAB_08008cf8;
    DAT_200002e3 = DAT_200002e3 & 0xbf;
  }
  else {
    DAT_200002cf = 0;
    if (((int)((uint)DAT_200002e3 << 0x19) < 0) || (DAT_200002cd = DAT_200002cd + 1, DAT_200002cd < 4)) goto LAB_08008cf8;
    DAT_200002e3 = DAT_200002e3 | 0x40;
  }
  DAT_200002cf = 0;
  DAT_200002cd = 0;
LAB_08008cf8:
  if (((int)((uint)DAT_200002de << 0x1b) < 0) || (DAT_2000031c < DAT_200066d8)) {
    DAT_200002ce = 0;
    return;
  }
  DAT_200002ce = DAT_200002ce + 1;
  if (3 < DAT_200002ce) {
    DAT_200002ce = 0;
    if ((int)DAT_20000304 < 0x42c80001) {
      if (DAT_20000304 < 0xc2c80001) {
        DAT_200002ce = 0;
        return;
      }
      DAT_200002df = DAT_200002df & 0xfb;
      uVar1 = 2;
    }
    else {
      DAT_20000327 = 2;
      DAT_200002df = DAT_200002df & 0xfc;
      uVar1 = 1;
    }
    DAT_200002de = DAT_200002de | 0x10;
    FUN_080112cc(uVar1);
  }
  return;
}



/* ==== 08008d70 FUN_08008d70 ==== */

void FUN_08008d70(undefined1 *param_1,undefined1 param_2,uint param_3)

{
  uint uVar1;
  
  for (uVar1 = 0; uVar1 < param_3; uVar1 = uVar1 + 1 & 0xff) {
    *param_1 = param_2;
    param_1 = param_1 + 1;
  }
  return;
}



/* ==== 08008d84 FUN_08008d84 ==== */

void FUN_08008d84(void)

{
  undefined2 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined8 uVar7;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 8;
  FUN_08004a94(2,8,&local_28);
  uVar2 = FUN_08004698();
  uVar3 = FUN_08004698(DAT_20000348);
  uVar3 = FUN_08004464(uVar3,0x457ff000);
  iVar4 = FUN_08014670(uVar3,uVar2);
  if (iVar4 + 0xbe7fffffU < 0x3c53fff) {
    DAT_200002a7 = DAT_200002a7 & 0xfd;
  }
  else {
    DAT_200002a7 = DAT_200002a7 | 2;
  }
  uVar2 = FUN_08014790(0x454e4000,iVar4);
  uVar3 = FUN_08014670(iVar4,0x461c4000);
  uVar2 = FUN_08004464(uVar3,uVar2);
  FUN_08004464(uVar2,0x461c4000);
  FUN_08004410();
  uVar7 = FUN_080126d8();
  uVar7 = FUN_08003c14((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40aad600);
  uVar7 = FUN_08003bb4((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0xdcb5db83,0x3f6b79e1);
  uVar7 = FUN_08003c14(0,0x3ff00000,(int)uVar7,(int)((ulonglong)uVar7 >> 0x20));
  FUN_08004168((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40240000);
  DAT_2000031e = FUN_080040c8();
  uVar7 = FUN_08004162();
  uVar7 = FUN_08003bce((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40a55700);
  uVar7 = FUN_08004168((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0x9999999a,0x3fb99999);
  uVar7 = FUN_08003bce((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40410000);
  uVar7 = FUN_08004168((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40508000);
  uVar7 = FUN_08003c14((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x403f0000);
  FUN_08003bb4((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40440000);
  uVar1 = FUN_080040c8();
  iVar5 = FUN_08004698(uVar1);
  if (0x42000000 < iVar5) {
    uVar2 = FUN_08014790(iVar4,0x44c80000);
    uVar2 = FUN_08014670(uVar2,uVar2);
    uVar2 = FUN_08004464(uVar2,0x4805b100);
    iVar5 = FUN_0801453c(uVar2,iVar5);
  }
  uVar2 = FUN_08014670(iVar5,0x41200000);
  FUN_0801453c(uVar2,0x452ab000);
  DAT_2000031e = FUN_08004610();
  uVar6 = 0;
  do {
    iVar4 = uVar6 * 2;
    uVar6 = uVar6 + 1 & 0xff;
    *(undefined2 *)((int)&local_28 + iVar4) = 0;
  } while (uVar6 < 8);
  FUN_08004a94(1,local_18,&local_28);
  uVar2 = FUN_08004698();
  uVar3 = FUN_08004698(DAT_20000348);
  uVar3 = FUN_08004464(uVar3,0x457ff000);
  iVar4 = FUN_08014670(uVar3,uVar2);
  if (iVar4 + 0xbe7fffffU < 0x3c53fff) {
    DAT_200002a7 = DAT_200002a7 & 0xfe;
  }
  else {
    DAT_200002a7 = DAT_200002a7 | 1;
  }
  local_18 = FUN_08014790(0x454e4000,iVar4);
  uVar2 = FUN_08014670(iVar4,0x461c4000);
  uVar2 = FUN_08004464(uVar2,local_18);
  FUN_08004464(uVar2,0x461c4000);
  FUN_08004410();
  uVar7 = FUN_080126d8();
  uVar7 = FUN_08003c14((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40aad600);
  uVar7 = FUN_08003bb4((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0xdcb5db83,0x3f6b79e1);
  uVar7 = FUN_08003c14(0,0x3ff00000,(int)uVar7,(int)((ulonglong)uVar7 >> 0x20));
  FUN_08004168((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40240000);
  DAT_2000031c = FUN_080040c8();
  uVar7 = FUN_08004162();
  uVar7 = FUN_08003bce((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40a55700);
  uVar7 = FUN_08004168((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0x9999999a,0x3fb99999);
  uVar7 = FUN_08003bce((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40410000);
  uVar7 = FUN_08004168((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40508000);
  uVar7 = FUN_08003c14((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x403f0000);
  FUN_08003bb4((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40440000);
  uVar1 = FUN_080040c8();
  iVar5 = FUN_08004698(uVar1);
  if (0x42000000 < iVar5) {
    uVar2 = FUN_08014790(iVar4,0x44c80000);
    uVar2 = FUN_08014670(uVar2,uVar2);
    uVar2 = FUN_08004464(uVar2,0x4805b100);
    iVar5 = FUN_0801453c(uVar2,iVar5);
  }
  uVar2 = FUN_08014670(iVar5,0x41200000);
  FUN_0801453c(uVar2,0x452ab000);
  DAT_2000031c = FUN_08004610();
  return;
}



/* ==== 08009024 FUN_08009024 ==== */

void FUN_08009024(void)

{
  int iVar1;
  
  if ((-1 < (int)((uint)DAT_200002e1 << 0x1d)) &&
     (((iVar1 = FUN_08005b90(), iVar1 == 0 && (DAT_200002a7 == '\0')) || (DAT_200002d4 = DAT_200002d4 + 1, 9 < DAT_200002d4)))) {
    DAT_200002d4 = 0;
  }
  return;
}



/* ==== 08009258 FUN_08009258 ==== */

void FUN_08009258(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040070) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 0800926c FUN_0800926c ==== */

uint FUN_0800926c(int param_1,uint param_2)

{
  return (uint)*(ushort *)(param_1 * 2 + 0x40040080) & 1 << (param_2 & 0xff) & 0xffffU;
}



/* ==== 08009284 FUN_08009284 ==== */

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x08009298) */
/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x08009298) */

ulonglong FUN_08009284(int param_1,uint param_2,ushort *param_3)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  byte bVar3;
  ushort *puVar4;
  undefined4 uVar5;
  ushort *puVar6;
  uint uVar7;
  uint uVar8;
  ushort *puVar9;
  ushort *puVar10;
  ushort *puVar11;
  uint unaff_r6;
  uint unaff_r7;
  undefined1 *unaff_r11;
  bool bVar12;
  bool bVar13;
  ushort **ppuVar14;
  longlong lVar15;
  undefined4 in_s8;
  undefined4 in_s10;
  char in_stack_000008fd;
  ushort *puStack_24;
  ushort *puStack_20;
  ushort *puStack_1c;
  
  ppuVar14 = (ushort **)((int)register0x00000054 + -0xc);
  uVar7 = 1 << (param_2 & 0xff);
  puVar6 = (ushort *)(uVar7 & 0xffff);
  puVar11 = (ushort *)&DAT_40040000;
  uVar8 = param_1 * 2;
  puVar4 = (ushort *)(&DAT_40040000 + uVar8);
  bVar13 = 0xbffbffbf < uVar8;
  puVar10 = (ushort *)(uVar8 + 0x40040040);
  bVar12 = param_3 == (ushort *)0x0;
  if (param_3 < (ushort *)0x7) {
    bVar3 = *(byte *)((int)param_3 + 0x800929d);
  }
  else {
    bVar3 = 0x23;
  }
  puVar9 = (ushort *)((uint)bVar3 * 2);
  switch(bVar3) {
  case 0:
  case 1:
switchD_08009298_caseD_2:
    puVar10 = (ushort *)&Reserved2;
switchD_08009298_caseD_3:
switchD_08009298_caseD_4:
switchD_08009298_caseD_5:
    param_3 = (ushort *)(uint)puVar10[8];
switchD_08009298_caseD_6:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar6);
switchD_08009298_caseD_7:
    puVar10[8] = (ushort)param_3;
switchD_08009298_caseD_8:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar8);
switchD_08009298_caseD_9:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar6);
switchD_08009298_caseD_a:
    *(short *)(&DAT_40040010 + uVar8) = (short)param_3;
switchD_08009298_caseD_b:
    param_3 = (ushort *)(uint)*puVar10;
switchD_08009298_caseD_c:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar6);
switchD_08009298_caseD_d:
    *puVar10 = (ushort)param_3;
switchD_08009298_caseD_e:
    param_3 = (ushort *)(uint)*(ushort *)(uVar8 + 0x40040020);
switchD_08009298_caseD_f:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar6);
switchD_08009298_caseD_10:
    *(short *)(uVar8 + 0x40040020) = (short)param_3;
switchD_08009298_caseD_11:
    param_3 = (ushort *)(uint)*(ushort *)(uVar8 + 0x40040030);
switchD_08009298_caseD_12:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar6);
switchD_08009298_caseD_13:
switchD_08009298_caseD_45:
    *(short *)(uVar8 + 0x40040030) = (short)param_3;
switchD_08009298_caseD_46:
    return CONCAT44(uVar7,puVar4) & 0xffffffffffff;
  case 2:
    goto switchD_08009298_caseD_2;
  case 3:
    goto switchD_08009298_caseD_3;
  case 4:
    goto switchD_08009298_caseD_4;
  case 5:
    goto switchD_08009298_caseD_5;
  case 6:
    goto switchD_08009298_caseD_6;
  case 7:
    goto switchD_08009298_caseD_7;
  case 8:
    goto switchD_08009298_caseD_8;
  case 9:
    goto switchD_08009298_caseD_9;
  case 10:
    goto switchD_08009298_caseD_a;
  case 0xb:
    goto switchD_08009298_caseD_b;
  case 0xc:
    goto switchD_08009298_caseD_c;
  case 0xd:
    goto switchD_08009298_caseD_d;
  case 0xe:
    goto switchD_08009298_caseD_e;
  case 0xf:
    goto switchD_08009298_caseD_f;
  case 0x10:
    goto switchD_08009298_caseD_10;
  case 0x11:
    goto switchD_08009298_caseD_11;
  case 0x12:
    goto switchD_08009298_caseD_12;
  case 0x13:
    goto switchD_08009298_caseD_13;
  case 0x14:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar8);
  case 0x15:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar6);
switchD_08009298_caseD_16:
    *(short *)(&DAT_40040050 + uVar8) = (short)param_3;
switchD_08009298_caseD_17:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar8);
switchD_08009298_caseD_18:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar6);
switchD_08009298_caseD_19:
    *(short *)(&DAT_40040010 + uVar8) = (short)param_3;
switchD_08009298_caseD_1a:
    param_3 = (ushort *)(uint)*puVar10;
switchD_08009298_caseD_1b:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar6);
switchD_08009298_caseD_1c:
    *puVar10 = (ushort)param_3;
switchD_08009298_caseD_1d:
    param_3 = (ushort *)(uint)*(ushort *)(uVar8 + 0x40040020);
switchD_08009298_caseD_1e:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar6);
switchD_08009298_caseD_1f:
    goto switchD_08009298_caseD_10;
  case 0x16:
    goto switchD_08009298_caseD_16;
  case 0x17:
    goto switchD_08009298_caseD_17;
  case 0x18:
    goto switchD_08009298_caseD_18;
  case 0x19:
    goto switchD_08009298_caseD_19;
  case 0x1a:
    goto switchD_08009298_caseD_1a;
  case 0x1b:
    goto switchD_08009298_caseD_1b;
  case 0x1c:
    goto switchD_08009298_caseD_1c;
  case 0x1d:
    goto switchD_08009298_caseD_1d;
  case 0x1e:
    goto switchD_08009298_caseD_1e;
  case 0x1f:
    goto switchD_08009298_caseD_1f;
  case 0x20:
    puVar4 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar8);
  case 0x21:
    puVar4 = (ushort *)((uint)puVar4 | (uint)puVar6);
switchD_08009298_caseD_22:
    *(short *)(&DAT_40040050 + uVar8) = (short)puVar4;
switchD_08009298_caseD_23:
    return CONCAT44(uVar7,puVar4) & 0xffffffffffff;
  case 0x22:
    goto switchD_08009298_caseD_22;
  case 0x23:
    goto switchD_08009298_caseD_23;
  case 0x24:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar8);
  case 0x25:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar6);
switchD_08009298_caseD_26:
    *(short *)(&DAT_40040050 + uVar8) = (short)param_3;
switchD_08009298_caseD_27:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar8);
switchD_08009298_caseD_28:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar6);
switchD_08009298_caseD_29:
    *(short *)(&DAT_40040010 + uVar8) = (short)param_3;
switchD_08009298_caseD_2a:
    puVar4 = (ushort *)(uint)*puVar10;
switchD_08009298_caseD_2b:
    puVar4 = (ushort *)((uint)puVar4 & ~(uint)puVar6);
switchD_08009298_caseD_2c:
switchD_08009298_caseD_35:
    *puVar10 = (ushort)puVar4;
switchD_08009298_caseD_36:
    return CONCAT44(uVar7,puVar4) & 0xffffffffffff;
  case 0x26:
    goto switchD_08009298_caseD_26;
  case 0x27:
    goto switchD_08009298_caseD_27;
  case 0x28:
    goto switchD_08009298_caseD_28;
  case 0x29:
    goto switchD_08009298_caseD_29;
  case 0x2a:
    goto switchD_08009298_caseD_2a;
  case 0x2b:
    goto switchD_08009298_caseD_2b;
  case 0x2c:
    goto switchD_08009298_caseD_2c;
  case 0x2d:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar8);
  case 0x2e:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar6);
switchD_08009298_caseD_2f:
    *(short *)(&DAT_40040050 + uVar8) = (short)param_3;
switchD_08009298_caseD_30:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar8);
switchD_08009298_caseD_31:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar6);
switchD_08009298_caseD_32:
    *(short *)(&DAT_40040010 + uVar8) = (short)param_3;
switchD_08009298_caseD_33:
    puVar4 = (ushort *)(uint)*puVar10;
switchD_08009298_caseD_34:
    puVar4 = (ushort *)((uint)puVar4 | (uint)puVar6);
    goto switchD_08009298_caseD_35;
  case 0x2f:
    goto switchD_08009298_caseD_2f;
  case 0x30:
    goto switchD_08009298_caseD_30;
  case 0x31:
    goto switchD_08009298_caseD_31;
  case 0x32:
    goto switchD_08009298_caseD_32;
  case 0x33:
    goto switchD_08009298_caseD_33;
  case 0x34:
    goto switchD_08009298_caseD_34;
  case 0x35:
    goto switchD_08009298_caseD_35;
  case 0x36:
    goto switchD_08009298_caseD_36;
  case 0x37:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar8);
  case 0x38:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar6);
switchD_08009298_caseD_39:
    *(short *)(&DAT_40040050 + uVar8) = (short)param_3;
switchD_08009298_caseD_3a:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar8);
switchD_08009298_caseD_3b:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar6);
switchD_08009298_caseD_3c:
    *(short *)(&DAT_40040010 + uVar8) = (short)param_3;
switchD_08009298_caseD_3d:
    param_3 = (ushort *)(uint)*puVar10;
switchD_08009298_caseD_3e:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar6);
switchD_08009298_caseD_3f:
    *puVar10 = (ushort)param_3;
switchD_08009298_caseD_40:
    param_3 = (ushort *)(uint)*(ushort *)(uVar8 + 0x40040020);
switchD_08009298_caseD_41:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar6);
switchD_08009298_caseD_42:
    *(short *)(uVar8 + 0x40040020) = (short)param_3;
switchD_08009298_caseD_43:
    param_3 = (ushort *)(uint)*(ushort *)(uVar8 + 0x40040030);
switchD_08009298_caseD_44:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar6);
    goto switchD_08009298_caseD_45;
  case 0x39:
    goto switchD_08009298_caseD_39;
  case 0x3a:
    goto switchD_08009298_caseD_3a;
  case 0x3b:
    goto switchD_08009298_caseD_3b;
  case 0x3c:
    goto switchD_08009298_caseD_3c;
  case 0x3d:
    goto switchD_08009298_caseD_3d;
  case 0x3e:
    goto switchD_08009298_caseD_3e;
  case 0x3f:
    goto switchD_08009298_caseD_3f;
  case 0x40:
    goto switchD_08009298_caseD_40;
  case 0x41:
    goto switchD_08009298_caseD_41;
  case 0x42:
    goto switchD_08009298_caseD_42;
  case 0x43:
    goto switchD_08009298_caseD_43;
  case 0x44:
    goto switchD_08009298_caseD_44;
  case 0x45:
    goto switchD_08009298_caseD_45;
  case 0x46:
    goto switchD_08009298_caseD_46;
  case 0x47:
  case 0x48:
    puVar4 = (ushort *)((int)puVar4 * 2);
switchD_08009298_caseD_49:
switchD_08009298_caseD_4a:
    param_3 = (ushort *)0x1;
switchD_08009298_caseD_4b:
    param_3 = (ushort *)((int)param_3 << (uVar7 & 0xff));
switchD_08009298_caseD_4c:
    puVar6 = (ushort *)0x40040040;
switchD_08009298_caseD_4d:
    puVar4 = (ushort *)((int)puVar4 << 1);
switchD_08009298_caseD_4e:
    puVar4 = (ushort *)((int)puVar4 + (int)puVar6);
switchD_08009298_caseD_4f:
    puVar4[0x10] = (ushort)param_3;
switchD_08009298_caseD_50:
    return CONCAT44(puVar6,puVar4);
  case 0x49:
    goto switchD_08009298_caseD_49;
  case 0x4a:
    goto switchD_08009298_caseD_4a;
  case 0x4b:
    goto switchD_08009298_caseD_4b;
  case 0x4c:
    goto switchD_08009298_caseD_4c;
  case 0x4d:
    goto switchD_08009298_caseD_4d;
  case 0x4e:
    goto switchD_08009298_caseD_4e;
  case 0x4f:
    goto switchD_08009298_caseD_4f;
  case 0x50:
    goto switchD_08009298_caseD_50;
  case 0x51:
  case 0x52:
    puVar4 = (ushort *)((int)puVar4 * 2);
switchD_08009298_caseD_53:
switchD_08009298_caseD_54:
    ppuVar14 = &puStack_24;
    puStack_24 = puVar4;
    puStack_20 = puVar6;
    puStack_1c = param_3;
switchD_08009298_caseD_55:
    puVar6 = (ushort *)&NMI;
switchD_08009298_caseD_56:
    param_3 = (ushort *)ppuVar14;
    ppuVar14 = (ushort **)param_3;
switchD_08009298_caseD_57:
    puVar4 = (ushort *)0x0;
switchD_08009298_caseD_58:
    FUN_08004a94(puVar4,puVar6,param_3);
switchD_08009298_caseD_5a:
    puVar4 = (ushort *)FUN_08004698();
switchD_08009298_caseD_5c:
    puVar10 = puVar4;
    break;
  case 0x53:
    goto switchD_08009298_caseD_53;
  case 0x54:
    goto switchD_08009298_caseD_54;
  case 0x55:
    goto switchD_08009298_caseD_55;
  case 0x56:
    goto switchD_08009298_caseD_56;
  case 0x57:
    goto switchD_08009298_caseD_57;
  case 0x58:
    goto switchD_08009298_caseD_58;
  case 0x59:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5a:
    goto switchD_08009298_caseD_5a;
  case 0x5b:
    break;
  case 0x5c:
    goto switchD_08009298_caseD_5c;
  case 0x5e:
    goto switchD_08009298_caseD_5e;
  case 0x5f:
    goto switchD_08009298_caseD_5f;
  case 0x60:
    puVar10 = (ushort *)(int)in_stack_000008fd;
    goto switchD_08009298_caseD_62;
  case 0x61:
    goto switchD_08009298_caseD_61;
  case 0x62:
    goto switchD_08009298_caseD_62;
  case 99:
    *(char *)(uVar8 + 0x40040621) = (char)puVar10;
    goto switchD_08009298_caseD_65;
  case 100:
    goto switchD_08009298_caseD_64;
  case 0x65:
    goto switchD_08009298_caseD_65;
  case 0x66:
    *(undefined4 *)puVar9 = in_s8;
    *(undefined4 *)(puVar9 + 2) = in_s10;
    goto switchD_08009298_caseD_68;
  case 0x67:
    goto switchD_08009298_caseD_67;
  case 0x68:
    goto switchD_08009298_caseD_68;
  case 0x69:
    *(undefined4 *)puVar4 = in_s8;
    *(undefined4 *)(&DAT_40040004 + uVar8) = in_s10;
    puVar4 = (ushort *)((int)puVar4 + unaff_r6);
    goto switchD_08009298_caseD_6b;
  case 0x6a:
    goto switchD_08009298_caseD_6a;
  case 0x6b:
    goto switchD_08009298_caseD_6b;
  case 0x6c:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x6d:
    goto switchD_08009298_caseD_6d;
  case 0x6e:
    puVar1 = (undefined1 *)0x3a0;
    puVar2 = (undefined1 *)0x3b0;
    lVar15 = 8;
    while( true ) {
      *unaff_r11 = *puVar1;
      unaff_r11[1] = *puVar2;
      unaff_r11 = unaff_r11 + 2;
      lVar15 = lVar15 + -1;
      if (lVar15 == 0) break;
      puVar1 = puVar1 + 1;
      puVar2 = puVar2 + 1;
    }
    goto switchD_08009298_caseD_70;
  case 0x6f:
    goto switchD_08009298_caseD_6f;
  case 0x70:
    goto switchD_08009298_caseD_70;
  case 0x71:
    goto switchD_08009298_caseD_71;
  case 0x72:
    bVar13 = false;
  case 0x73:
    puVar4 = (ushort *)0x0;
switchD_08009298_caseD_74:
    puVar11 = (ushort *)((uint)puVar4 & 0xff000000);
  case 0x76:
switchD_08009298_caseD_76:
    bVar12 = puVar4 == (ushort *)0x0;
switchD_08009298_caseD_77:
    switch(bVar3) {
    case 0:
switchD_08009298_caseD_79:
    case 1:
switchD_08009298_caseD_7a:
      *(ushort **)(unaff_r6 + 0x58) = puVar10;
    case 2:
switchD_08009298_caseD_7b:
      puVar4 = (ushort *)0x0;
    case 3:
switchD_08009298_caseD_7c:
    case 4:
switchD_08009298_caseD_7d:
      puVar6 = (ushort *)0x7a;
    case 5:
switchD_08009298_caseD_7e:
      puVar9 = (ushort *)0x0;
    case 6:
switchD_08009298_caseD_7f:
      puVar4 = (ushort *)((int)puVar6 * (int)puVar4);
    case 7:
switchD_08009298_caseD_80:
      puVar10 = (ushort *)&DAT_20006618;
    case 8:
switchD_08009298_caseD_81:
      puVar11 = (ushort *)&DAT_200001ec;
    case 9:
switchD_08009298_caseD_82:
      *(byte *)((int)puVar10 + (int)puVar4) = (byte)puVar9;
    case 10:
switchD_08009298_caseD_83:
      puVar4 = (ushort *)((int)puVar4 + (int)puVar10);
    case 0xb:
switchD_08009298_caseD_84:
      *(byte *)((int)puVar4 + 1) = (byte)puVar9;
    case 0xc:
switchD_08009298_caseD_85:
      puVar6 = puVar9;
      puVar9 = puVar6;
    case 0xd:
switchD_08009298_caseD_86:
      do {
        param_3 = (ushort *)0x7a;
switchD_08009298_caseD_87:
        param_3 = (ushort *)((int)puVar6 * (int)param_3);
switchD_08009298_caseD_88:
        param_3 = (ushort *)((int)param_3 + (int)puVar10);
switchD_08009298_caseD_89:
        unaff_r7 = (int)puVar6 << 2;
switchD_08009298_caseD_8a:
        unaff_r6 = (uint)*(byte *)((int)param_3 + 1);
switchD_08009298_caseD_8b:
        unaff_r7 = (uint)*(byte *)((int)puVar11 + unaff_r7);
switchD_08009298_caseD_8c:
        unaff_r6 = unaff_r6 + unaff_r7;
switchD_08009298_caseD_8d:
        puVar6 = (ushort *)((int)puVar6 + 1);
switchD_08009298_caseD_8e:
        puVar6 = (ushort *)((int)puVar6 << 0x18);
switchD_08009298_caseD_8f:
        *(byte *)((int)param_3 + 1) = (byte)unaff_r6;
switchD_08009298_caseD_90:
        puVar6 = (ushort *)((uint)puVar6 >> 0x18);
        bVar12 = puVar6 == (ushort *)0x0;
switchD_08009298_caseD_91:
      } while (bVar12);
    case 0x19:
switchD_08009298_caseD_92:
      puVar6 = (ushort *)0x0;
    case 0x1a:
switchD_08009298_caseD_93:
    case 0x20:
switchD_08009298_caseD_99:
      while( true ) {
        param_3 = (ushort *)(uint)*(byte *)((int)puVar4 + 1);
switchD_08009298_caseD_9a:
        bVar13 = puVar6 <= param_3;
        bVar12 = param_3 == puVar6;
switchD_08009298_caseD_9b:
        if (!bVar13 || bVar12) break;
switchD_08009298_caseD_94:
        param_3 = (ushort *)((int)puVar6 << 1);
switchD_08009298_caseD_95:
        param_3 = (ushort *)((int)puVar4 + (int)param_3);
switchD_08009298_caseD_96:
        puVar6 = (ushort *)((int)puVar6 + 1);
switchD_08009298_caseD_97:
        param_3[1] = (ushort)puVar9;
switchD_08009298_caseD_98:
        puVar6 = (ushort *)((uint)puVar6 & 0xff);
      }
    case 0x23:
switchD_08009298_caseD_9c:
      param_3 = puVar4;
    case 0x24:
switchD_08009298_caseD_9d:
      puVar6 = (ushort *)&NMI;
    case 0x25:
switchD_08009298_caseD_9e:
      param_3 = param_3 + 0x20;
    case 0x26:
switchD_08009298_caseD_9f:
      *(byte *)(param_3 + 1) = (byte)puVar6;
    case 0x27:
switchD_08009298_caseD_a0:
      puVar10 = (ushort *)0xaaa;
    case 0x28:
switchD_08009298_caseD_a1:
      puVar6 = (ushort *)0x0;
    case 0x29:
switchD_08009298_caseD_a2:
      do {
        bVar13 = (ushort *)0x3 < puVar6;
switchD_08009298_caseD_a3:
        if (bVar13) {
switchD_08009298_caseD_a9:
          puVar11 = (ushort *)((int)puVar6 << 1);
switchD_08009298_caseD_aa:
          puVar11 = (ushort *)((int)puVar4 + (int)puVar11);
switchD_08009298_caseD_ab:
          puVar11 = puVar11 + 0x20;
switchD_08009298_caseD_ac:
          puVar11[2] = (ushort)puVar9;
        }
        else {
switchD_08009298_caseD_a4:
          puVar11 = (ushort *)((int)puVar6 << 1);
switchD_08009298_caseD_a5:
          puVar11 = (ushort *)((int)puVar4 + (int)puVar11);
switchD_08009298_caseD_a6:
          puVar11 = puVar11 + 0x20;
switchD_08009298_caseD_a7:
          puVar11[2] = (ushort)puVar10;
switchD_08009298_caseD_a8:
        }
switchD_08009298_caseD_ad:
        puVar6 = (ushort *)((int)puVar6 + 1);
switchD_08009298_caseD_ae:
        puVar11 = (ushort *)(uint)(byte)param_3[1];
switchD_08009298_caseD_af:
        puVar6 = (ushort *)((uint)puVar6 & 0xff);
switchD_08009298_caseD_b0:
        bVar13 = puVar6 <= puVar11;
        bVar12 = puVar11 == puVar6;
switchD_08009298_caseD_b1:
      } while (bVar13 && !bVar12);
    case 0x39:
switchD_08009298_caseD_b2:
      param_3[0xc] = (ushort)puVar9;
    case 0x3a:
switchD_08009298_caseD_b3:
      param_3[0xd] = (ushort)puVar9;
    case 0x3b:
switchD_08009298_caseD_b4:
      param_3[0xe] = (ushort)puVar9;
    case 0x3c:
switchD_08009298_caseD_b5:
      puVar6 = (ushort *)0x3;
    case 0x3d:
switchD_08009298_caseD_b6:
      *(byte *)(param_3 + 0xf) = (byte)puVar6;
    case 0x3e:
switchD_08009298_caseD_b7:
      param_3[0x10] = (ushort)puVar9;
    case 0x3f:
switchD_08009298_caseD_b8:
      param_3[0x11] = (ushort)puVar9;
    case 0x40:
switchD_08009298_caseD_b9:
      puVar6 = puVar4;
    case 0x41:
switchD_08009298_caseD_ba:
      param_3[0x12] = (ushort)puVar9;
    case 0x42:
switchD_08009298_caseD_bb:
      puVar6 = puVar6 + 0x30;
    case 0x43:
switchD_08009298_caseD_bc:
      *(byte *)(puVar6 + 3) = (byte)puVar9;
    case 0x44:
switchD_08009298_caseD_bd:
      *(byte *)((int)puVar6 + 7) = (byte)puVar9;
    case 0x45:
switchD_08009298_caseD_be:
      *(byte *)(puVar6 + 4) = (byte)puVar9;
    case 0x46:
switchD_08009298_caseD_bf:
      *(byte *)((int)puVar6 + 9) = (byte)puVar9;
    case 0x47:
switchD_08009298_caseD_c0:
      *(byte *)(puVar6 + 5) = (byte)puVar9;
    case 0x48:
switchD_08009298_caseD_c1:
      *(byte *)((int)puVar6 + 0xb) = (byte)puVar9;
    case 0x49:
switchD_08009298_caseD_c2:
      *(byte *)(puVar6 + 6) = (byte)puVar9;
    case 0x4a:
switchD_08009298_caseD_c3:
      puVar6 = (ushort *)0x0;
    case 0x4b:
switchD_08009298_caseD_c4:
      do {
        param_3 = (ushort *)((int)puVar6 << 1);
switchD_08009298_caseD_c5:
        param_3 = (ushort *)((int)puVar4 + (int)param_3);
switchD_08009298_caseD_c6:
        param_3 = param_3 + 0x20;
switchD_08009298_caseD_c7:
        puVar6 = (ushort *)((int)puVar6 + 1);
switchD_08009298_caseD_c8:
        puVar6 = (ushort *)((int)puVar6 << 0x18);
switchD_08009298_caseD_c9:
        param_3[0x17] = (ushort)puVar9;
switchD_08009298_caseD_ca:
        puVar6 = (ushort *)((uint)puVar6 >> 0x18);
        bVar12 = puVar6 == (ushort *)0x0;
switchD_08009298_caseD_cb:
      } while (bVar12);
    case 0x53:
switchD_08009298_caseD_cc:
      puVar4 = (ushort *)&DAT_20006618;
    case 0x54:
switchD_08009298_caseD_cd:
      puVar4 = puVar4 + -0x32;
    case 0x55:
switchD_08009298_caseD_ce:
      *puVar4 = (ushort)puVar9;
switchD_08009298_caseD_cf:
      return CONCAT44(puVar6,puVar4);
    case 0xe:
      goto switchD_08009298_caseD_87;
    case 0xf:
      goto switchD_08009298_caseD_88;
    case 0x10:
      goto switchD_08009298_caseD_89;
    case 0x11:
      goto switchD_08009298_caseD_8a;
    case 0x12:
      goto switchD_08009298_caseD_8b;
    case 0x13:
      goto switchD_08009298_caseD_8c;
    case 0x14:
      goto switchD_08009298_caseD_8d;
    case 0x15:
      goto switchD_08009298_caseD_8e;
    case 0x16:
      goto switchD_08009298_caseD_8f;
    case 0x17:
      goto switchD_08009298_caseD_90;
    case 0x18:
      goto switchD_08009298_caseD_91;
    case 0x1b:
      goto switchD_08009298_caseD_94;
    case 0x1c:
      goto switchD_08009298_caseD_95;
    case 0x1d:
      goto switchD_08009298_caseD_96;
    case 0x1e:
      goto switchD_08009298_caseD_97;
    case 0x1f:
      goto switchD_08009298_caseD_98;
    case 0x21:
      goto switchD_08009298_caseD_9a;
    case 0x22:
      goto switchD_08009298_caseD_9b;
    case 0x2a:
      goto switchD_08009298_caseD_a3;
    case 0x2b:
      goto switchD_08009298_caseD_a4;
    case 0x2c:
      goto switchD_08009298_caseD_a5;
    case 0x2d:
      goto switchD_08009298_caseD_a6;
    case 0x2e:
      goto switchD_08009298_caseD_a7;
    case 0x2f:
      goto switchD_08009298_caseD_a8;
    case 0x30:
      goto switchD_08009298_caseD_a9;
    case 0x31:
      goto switchD_08009298_caseD_aa;
    case 0x32:
      goto switchD_08009298_caseD_ab;
    case 0x33:
      goto switchD_08009298_caseD_ac;
    case 0x34:
      goto switchD_08009298_caseD_ad;
    case 0x35:
      goto switchD_08009298_caseD_ae;
    case 0x36:
      goto switchD_08009298_caseD_af;
    case 0x37:
      goto switchD_08009298_caseD_b0;
    case 0x38:
      goto switchD_08009298_caseD_b1;
    case 0x4c:
      goto switchD_08009298_caseD_c5;
    case 0x4d:
      goto switchD_08009298_caseD_c6;
    case 0x4e:
      goto switchD_08009298_caseD_c7;
    case 0x4f:
      goto switchD_08009298_caseD_c8;
    case 0x50:
      goto switchD_08009298_caseD_c9;
    case 0x51:
      goto switchD_08009298_caseD_ca;
    case 0x52:
      goto switchD_08009298_caseD_cb;
    case 0x56:
      goto switchD_08009298_caseD_cf;
    case 0x57:
switchD_08009298_caseD_d0:
      *(ushort **)(puVar9 + 0x30) = puVar4;
    case 0x58:
switchD_08009298_caseD_d1:
switchD_08009298_caseD_d2:
switchD_08009298_caseD_d3:
switchD_08009298_caseD_d4:
switchD_08009298_caseD_d5:
switchD_08009298_caseD_d6:
switchD_08009298_caseD_d7:
      puVar6 = &DAT_20006692;
switchD_08009298_caseD_d8:
      puVar4 = (ushort *)0x0;
switchD_08009298_caseD_d9:
      param_3 = (ushort *)(uint)puVar6[4];
switchD_08009298_caseD_da:
      param_3 = (ushort *)((int)param_3 + -1);
switchD_08009298_caseD_db:
      bVar13 = (ushort *)0x9 < param_3;
switchD_08009298_caseD_dc:
      if (bVar13) {
switchD_08009298_caseD_dd:
        puVar4 = (ushort *)0x1;
switchD_08009298_caseD_de:
        param_3 = (ushort *)0x6;
switchD_08009298_caseD_df:
        puVar6[4] = (ushort)param_3;
      }
switchD_08009298_caseD_e0:
      param_3 = (ushort *)0xa;
switchD_08009298_caseD_e1:
      param_3 = (ushort *)(int)*(short *)((int)puVar6 + (int)param_3);
switchD_08009298_caseD_e2:
      param_3 = param_3 + 0x19;
switchD_08009298_caseD_e3:
      bVar13 = (ushort *)0x31 < param_3;
switchD_08009298_caseD_e4:
      if (bVar13) {
switchD_08009298_caseD_e5:
        puVar4 = (ushort *)0x1;
switchD_08009298_caseD_e6:
        param_3 = (ushort *)0x22;
switchD_08009298_caseD_e7:
        param_3 = (ushort *)~(uint)param_3;
switchD_08009298_caseD_e8:
        puVar6[5] = (ushort)param_3;
      }
switchD_08009298_caseD_e9:
      puVar9 = (ushort *)(uint)puVar6[6];
switchD_08009298_caseD_ea:
      param_3 = (ushort *)0xcbc;
switchD_08009298_caseD_eb:
      bVar12 = puVar9 == param_3;
switchD_08009298_caseD_ec:
      if (!bVar12) {
switchD_08009298_caseD_ed:
        puVar4 = (ushort *)0x1;
switchD_08009298_caseD_ee:
        puVar6[6] = (ushort)param_3;
      }
switchD_08009298_caseD_ef:
      puVar9 = (ushort *)(uint)puVar6[7];
switchD_08009298_caseD_f0:
      param_3 = (ushort *)0xcd;
switchD_08009298_caseD_f1:
      param_3 = (ushort *)((int)param_3 << 4);
switchD_08009298_caseD_f2:
      bVar12 = puVar9 == param_3;
switchD_08009298_caseD_f3:
      if (!bVar12) {
switchD_08009298_caseD_f4:
        puVar4 = (ushort *)0x1;
switchD_08009298_caseD_f5:
        puVar6[7] = (ushort)param_3;
      }
switchD_08009298_caseD_f6:
      puVar9 = (ushort *)&MemManage;
switchD_08009298_caseD_f7:
      puVar9 = (ushort *)(int)*(short *)((int)puVar6 + (int)puVar9);
switchD_08009298_caseD_f8:
      param_3 = (ushort *)0xac8;
switchD_08009298_caseD_f9:
      bVar12 = puVar9 == param_3;
switchD_08009298_caseD_fa:
      if (!bVar12) {
switchD_08009298_caseD_fb:
        puVar4 = (ushort *)0x1;
switchD_08009298_caseD_fc:
        puVar6[8] = (ushort)param_3;
      }
switchD_08009298_caseD_fd:
      puVar9 = (ushort *)0x12;
switchD_08009298_caseD_fe:
      param_3 = (ushort *)0xac8;
switchD_08009298_caseD_ff:
      puVar9 = (ushort *)(int)*(short *)((int)puVar6 + (int)puVar9);
switchD_0800938a_caseD_87:
      param_3 = param_3 + -0x41;
switchD_0800938a_caseD_88:
      bVar12 = puVar9 == param_3;
switchD_0800938a_caseD_89:
      if (!bVar12) {
switchD_0800938a_caseD_8a:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_8b:
        puVar6[9] = (ushort)param_3;
      }
switchD_0800938a_caseD_8c:
      param_3 = (ushort *)0xcbc;
switchD_0800938a_caseD_8d:
      puVar9 = (ushort *)(uint)puVar6[10];
switchD_0800938a_caseD_8e:
      param_3 = param_3 + 0x55;
switchD_0800938a_caseD_8f:
      bVar12 = puVar9 == param_3;
switchD_0800938a_caseD_90:
      if (!bVar12) {
switchD_0800938a_caseD_91:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_92:
        puVar6[10] = (ushort)param_3;
      }
switchD_0800938a_caseD_93:
      puVar9 = (ushort *)0x16;
switchD_0800938a_caseD_94:
      param_3 = (ushort *)0xcbc;
switchD_0800938a_caseD_95:
      puVar9 = (ushort *)(int)*(short *)((int)puVar6 + (int)puVar9);
switchD_0800938a_caseD_96:
      param_3 = param_3 + 0x3c;
switchD_0800938a_caseD_97:
      bVar12 = puVar9 == param_3;
switchD_0800938a_caseD_98:
      if (!bVar12) {
switchD_0800938a_caseD_99:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_9a:
        puVar6[0xb] = (ushort)param_3;
      }
switchD_0800938a_caseD_9b:
      puVar9 = (ushort *)&UsageFault;
switchD_0800938a_caseD_9c:
      param_3 = (ushort *)0xac8;
switchD_0800938a_caseD_9d:
      puVar9 = (ushort *)(int)*(short *)((int)puVar6 + (int)puVar9);
switchD_0800938a_caseD_9e:
      param_3 = param_3 + -0x73;
switchD_0800938a_caseD_9f:
      bVar12 = puVar9 == param_3;
switchD_0800938a_caseD_a0:
      if (!bVar12) {
switchD_0800938a_caseD_a1:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_a2:
        puVar6[0xc] = (ushort)param_3;
      }
switchD_0800938a_caseD_a3:
      puVar6 = &DAT_20006692;
switchD_0800938a_caseD_a4:
      param_3 = (ushort *)0xcbc;
switchD_0800938a_caseD_a5:
      puVar6 = puVar6 + 0x18;
switchD_0800938a_caseD_a6:
      puVar9 = (ushort *)(uint)puVar6[0xb];
switchD_0800938a_caseD_a7:
      param_3 = param_3 + 0x6e;
switchD_0800938a_caseD_a8:
      bVar12 = puVar9 == param_3;
switchD_0800938a_caseD_a9:
      if (!bVar12) {
switchD_0800938a_caseD_aa:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_ab:
        puVar6[0xb] = (ushort)param_3;
      }
switchD_0800938a_caseD_ac:
      puVar9 = (ushort *)0x1a;
switchD_0800938a_caseD_ad:
      puVar9 = (ushort *)(int)*(short *)((int)puVar6 + (int)puVar9);
switchD_0800938a_caseD_ae:
      param_3 = (ushort *)0x97e;
switchD_0800938a_caseD_af:
      bVar12 = puVar9 == param_3;
switchD_0800938a_caseD_b0:
      if (!bVar12) {
switchD_0800938a_caseD_b1:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_b2:
        puVar6[0xd] = (ushort)param_3;
      }
switchD_0800938a_caseD_b3:
      param_3 = (ushort *)&HardFault;
switchD_0800938a_caseD_b4:
      param_3 = (ushort *)(int)*(short *)((int)puVar6 + (int)param_3);
switchD_0800938a_caseD_b5:
      param_3 = param_3 + 0x37;
switchD_0800938a_caseD_b6:
      bVar13 = (ushort *)0x6d < param_3;
switchD_0800938a_caseD_b7:
      if (bVar13) {
switchD_0800938a_caseD_b8:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_b9:
        param_3 = (ushort *)0x63;
switchD_0800938a_caseD_ba:
        param_3 = (ushort *)~(uint)param_3;
switchD_0800938a_caseD_bb:
        puVar6[6] = (ushort)param_3;
      }
switchD_0800938a_caseD_bc:
      puVar6 = (ushort *)&DAT_20000328;
switchD_0800938a_caseD_bd:
      param_3 = (ushort *)&BusFault;
switchD_0800938a_caseD_be:
      puVar9 = (ushort *)(uint)(byte)*puVar6;
switchD_0800938a_caseD_bf:
      bVar12 = puVar9 == (ushort *)&BusFault;
switchD_0800938a_caseD_c0:
      if (!bVar12) {
switchD_0800938a_caseD_c1:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_c2:
        *(byte *)puVar6 = (byte)param_3;
      }
switchD_0800938a_caseD_c3:
      puVar9 = (ushort *)(uint)*(byte *)((int)puVar6 + 1);
switchD_0800938a_caseD_c4:
      puVar10 = (ushort *)0x50;
switchD_0800938a_caseD_c5:
      bVar12 = puVar9 == (ushort *)0x50;
switchD_0800938a_caseD_c6:
      if (!bVar12) {
switchD_0800938a_caseD_c7:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_c8:
        *(byte *)((int)puVar6 + 1) = (byte)puVar10;
      }
switchD_0800938a_caseD_c9:
      puVar11 = (ushort *)(uint)(byte)puVar6[1];
switchD_0800938a_caseD_ca:
      puVar9 = (ushort *)0x1e;
switchD_0800938a_caseD_cb:
      bVar12 = puVar11 == (ushort *)0x1e;
switchD_0800938a_caseD_cc:
      if (!bVar12) {
switchD_0800938a_caseD_cd:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_ce:
        *(byte *)(puVar6 + 1) = (byte)puVar9;
      }
switchD_0800938a_caseD_cf:
      puVar11 = (ushort *)(uint)*(byte *)((int)puVar6 + 3);
switchD_0800938a_caseD_d0:
      bVar12 = puVar11 == (ushort *)0x50;
switchD_0800938a_caseD_d1:
      if (!bVar12) {
switchD_0800938a_caseD_d2:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_d3:
        *(byte *)((int)puVar6 + 3) = (byte)puVar10;
      }
switchD_0800938a_caseD_d4:
      puVar10 = (ushort *)(uint)(byte)puVar6[2];
switchD_0800938a_caseD_d5:
      bVar12 = puVar10 == (ushort *)0x1e;
switchD_0800938a_caseD_d6:
      if (!bVar12) {
switchD_0800938a_caseD_d7:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_d8:
        *(byte *)(puVar6 + 2) = (byte)puVar9;
      }
switchD_0800938a_caseD_d9:
      puVar9 = (ushort *)(uint)*(byte *)((int)puVar6 + 5);
switchD_0800938a_caseD_da:
      bVar12 = puVar9 == (ushort *)&BusFault;
switchD_0800938a_caseD_db:
      if (!bVar12) {
switchD_0800938a_caseD_dc:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_dd:
        *(byte *)((int)puVar6 + 5) = (byte)param_3;
      }
switchD_0800938a_caseD_de:
      param_3 = (ushort *)(uint)(byte)puVar6[3];
switchD_0800938a_caseD_df:
      bVar12 = param_3 == (ushort *)0x3;
switchD_0800938a_caseD_e0:
      if (!bVar12) {
switchD_0800938a_caseD_e1:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_e2:
        param_3 = (ushort *)0x3;
switchD_0800938a_caseD_e3:
        *(byte *)(puVar6 + 3) = (byte)param_3;
      }
switchD_0800938a_caseD_e4:
      param_3 = (ushort *)(uint)*(byte *)((int)puVar6 + 7);
switchD_0800938a_caseD_e5:
      bVar12 = param_3 == (ushort *)&Reserved3;
switchD_0800938a_caseD_e6:
      if (!bVar12) {
switchD_0800938a_caseD_e7:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_e8:
        param_3 = (ushort *)&Reserved3;
switchD_0800938a_caseD_e9:
        *(byte *)((int)puVar6 + 7) = (byte)param_3;
      }
switchD_0800938a_caseD_ea:
      puVar6 = (ushort *)&DAT_200001d0;
switchD_0800938a_caseD_eb:
      param_3 = (ushort *)(uint)(byte)puVar6[1];
switchD_0800938a_caseD_ec:
      bVar12 = param_3 == (ushort *)0xa;
switchD_0800938a_caseD_ed:
      if (!bVar12) {
switchD_0800938a_caseD_ee:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_ef:
        param_3 = (ushort *)0xa;
switchD_0800938a_caseD_f0:
        *(byte *)(puVar6 + 1) = (byte)param_3;
      }
switchD_0800938a_caseD_f1:
      puVar6 = &DAT_200002ee;
switchD_0800938a_caseD_f2:
      param_3 = (ushort *)(uint)*puVar6;
switchD_0800938a_caseD_f3:
      bVar12 = param_3 == (ushort *)0x64;
switchD_0800938a_caseD_f4:
      if (!bVar12) {
switchD_0800938a_caseD_f5:
        puVar4 = (ushort *)0x1;
switchD_0800938a_caseD_f6:
        param_3 = (ushort *)0x64;
switchD_0800938a_caseD_f7:
        *puVar6 = (ushort)param_3;
      }
      goto switchD_0800938a_caseD_f8;
    case 0x59:
      goto switchD_08009298_caseD_d2;
    case 0x5a:
      goto switchD_08009298_caseD_d3;
    case 0x5b:
      goto switchD_08009298_caseD_d4;
    case 0x5c:
      goto switchD_08009298_caseD_d5;
    case 0x5d:
      goto switchD_08009298_caseD_d6;
    case 0x5e:
      goto switchD_08009298_caseD_d7;
    case 0x5f:
      goto switchD_08009298_caseD_d8;
    case 0x60:
      goto switchD_08009298_caseD_d9;
    case 0x61:
      goto switchD_08009298_caseD_da;
    case 0x62:
      goto switchD_08009298_caseD_db;
    case 99:
      goto switchD_08009298_caseD_dc;
    case 100:
      goto switchD_08009298_caseD_dd;
    case 0x65:
      goto switchD_08009298_caseD_de;
    case 0x66:
      goto switchD_08009298_caseD_df;
    case 0x67:
      goto switchD_08009298_caseD_e0;
    case 0x68:
      goto switchD_08009298_caseD_e1;
    case 0x69:
      goto switchD_08009298_caseD_e2;
    case 0x6a:
      goto switchD_08009298_caseD_e3;
    case 0x6b:
      goto switchD_08009298_caseD_e4;
    case 0x6c:
      goto switchD_08009298_caseD_e5;
    case 0x6d:
      goto switchD_08009298_caseD_e6;
    case 0x6e:
      goto switchD_08009298_caseD_e7;
    case 0x6f:
      goto switchD_08009298_caseD_e8;
    case 0x70:
      goto switchD_08009298_caseD_e9;
    case 0x71:
      goto switchD_08009298_caseD_ea;
    case 0x72:
      goto switchD_08009298_caseD_eb;
    case 0x73:
      goto switchD_08009298_caseD_ec;
    case 0x74:
      goto switchD_08009298_caseD_ed;
    case 0x75:
      goto switchD_08009298_caseD_ee;
    case 0x76:
      goto switchD_08009298_caseD_ef;
    case 0x77:
      goto switchD_08009298_caseD_f0;
    case 0x78:
      goto switchD_08009298_caseD_f1;
    case 0x79:
      goto switchD_08009298_caseD_f2;
    case 0x7a:
      goto switchD_08009298_caseD_f3;
    case 0x7b:
      goto switchD_08009298_caseD_f4;
    case 0x7c:
      goto switchD_08009298_caseD_f5;
    case 0x7d:
      goto switchD_08009298_caseD_f6;
    case 0x7e:
      goto switchD_08009298_caseD_f7;
    case 0x7f:
      goto switchD_08009298_caseD_f8;
    case 0x80:
      goto switchD_08009298_caseD_f9;
    case 0x81:
      goto switchD_08009298_caseD_fa;
    case 0x82:
      goto switchD_08009298_caseD_fb;
    case 0x83:
      goto switchD_08009298_caseD_fc;
    case 0x84:
      goto switchD_08009298_caseD_fd;
    case 0x85:
      goto switchD_08009298_caseD_fe;
    case 0x86:
      goto switchD_08009298_caseD_ff;
    case 0x87:
      goto switchD_0800938a_caseD_87;
    case 0x88:
      goto switchD_0800938a_caseD_88;
    case 0x89:
      goto switchD_0800938a_caseD_89;
    case 0x8a:
      goto switchD_0800938a_caseD_8a;
    case 0x8b:
      goto switchD_0800938a_caseD_8b;
    case 0x8c:
      goto switchD_0800938a_caseD_8c;
    case 0x8d:
      goto switchD_0800938a_caseD_8d;
    case 0x8e:
      goto switchD_0800938a_caseD_8e;
    case 0x8f:
      goto switchD_0800938a_caseD_8f;
    case 0x90:
      goto switchD_0800938a_caseD_90;
    case 0x91:
      goto switchD_0800938a_caseD_91;
    case 0x92:
      goto switchD_0800938a_caseD_92;
    case 0x93:
      goto switchD_0800938a_caseD_93;
    case 0x94:
      goto switchD_0800938a_caseD_94;
    case 0x95:
      goto switchD_0800938a_caseD_95;
    case 0x96:
      goto switchD_0800938a_caseD_96;
    case 0x97:
      goto switchD_0800938a_caseD_97;
    case 0x98:
      goto switchD_0800938a_caseD_98;
    case 0x99:
      goto switchD_0800938a_caseD_99;
    case 0x9a:
      goto switchD_0800938a_caseD_9a;
    case 0x9b:
      goto switchD_0800938a_caseD_9b;
    case 0x9c:
      goto switchD_0800938a_caseD_9c;
    case 0x9d:
      goto switchD_0800938a_caseD_9d;
    case 0x9e:
      goto switchD_0800938a_caseD_9e;
    case 0x9f:
      goto switchD_0800938a_caseD_9f;
    case 0xa0:
      goto switchD_0800938a_caseD_a0;
    case 0xa1:
      goto switchD_0800938a_caseD_a1;
    case 0xa2:
      goto switchD_0800938a_caseD_a2;
    case 0xa3:
      goto switchD_0800938a_caseD_a3;
    case 0xa4:
      goto switchD_0800938a_caseD_a4;
    case 0xa5:
      goto switchD_0800938a_caseD_a5;
    case 0xa6:
      goto switchD_0800938a_caseD_a6;
    case 0xa7:
      goto switchD_0800938a_caseD_a7;
    case 0xa8:
      goto switchD_0800938a_caseD_a8;
    case 0xa9:
      goto switchD_0800938a_caseD_a9;
    case 0xaa:
      goto switchD_0800938a_caseD_aa;
    case 0xab:
      goto switchD_0800938a_caseD_ab;
    case 0xac:
      goto switchD_0800938a_caseD_ac;
    case 0xad:
      goto switchD_0800938a_caseD_ad;
    case 0xae:
      goto switchD_0800938a_caseD_ae;
    case 0xaf:
      goto switchD_0800938a_caseD_af;
    case 0xb0:
      goto switchD_0800938a_caseD_b0;
    case 0xb1:
      goto switchD_0800938a_caseD_b1;
    case 0xb2:
      goto switchD_0800938a_caseD_b2;
    case 0xb3:
      goto switchD_0800938a_caseD_b3;
    case 0xb4:
      goto switchD_0800938a_caseD_b4;
    case 0xb5:
      goto switchD_0800938a_caseD_b5;
    case 0xb6:
      goto switchD_0800938a_caseD_b6;
    case 0xb7:
      goto switchD_0800938a_caseD_b7;
    case 0xb8:
      goto switchD_0800938a_caseD_b8;
    case 0xb9:
      goto switchD_0800938a_caseD_b9;
    case 0xba:
      goto switchD_0800938a_caseD_ba;
    case 0xbb:
      goto switchD_0800938a_caseD_bb;
    case 0xbc:
      goto switchD_0800938a_caseD_bc;
    case 0xbd:
      goto switchD_0800938a_caseD_bd;
    case 0xbe:
      goto switchD_0800938a_caseD_be;
    case 0xbf:
      goto switchD_0800938a_caseD_bf;
    case 0xc0:
      goto switchD_0800938a_caseD_c0;
    case 0xc1:
      goto switchD_0800938a_caseD_c1;
    case 0xc2:
      goto switchD_0800938a_caseD_c2;
    case 0xc3:
      goto switchD_0800938a_caseD_c3;
    case 0xc4:
      goto switchD_0800938a_caseD_c4;
    case 0xc5:
      goto switchD_0800938a_caseD_c5;
    case 0xc6:
      goto switchD_0800938a_caseD_c6;
    case 199:
      goto switchD_0800938a_caseD_c7;
    case 200:
      goto switchD_0800938a_caseD_c8;
    case 0xc9:
      goto switchD_0800938a_caseD_c9;
    case 0xca:
      goto switchD_0800938a_caseD_ca;
    case 0xcb:
      goto switchD_0800938a_caseD_cb;
    case 0xcc:
      goto switchD_0800938a_caseD_cc;
    case 0xcd:
      goto switchD_0800938a_caseD_cd;
    case 0xce:
      goto switchD_0800938a_caseD_ce;
    case 0xcf:
      goto switchD_0800938a_caseD_cf;
    case 0xd0:
      goto switchD_0800938a_caseD_d0;
    case 0xd1:
      goto switchD_0800938a_caseD_d1;
    case 0xd2:
      goto switchD_0800938a_caseD_d2;
    case 0xd3:
      goto switchD_0800938a_caseD_d3;
    case 0xd4:
      goto switchD_0800938a_caseD_d4;
    case 0xd5:
      goto switchD_0800938a_caseD_d5;
    case 0xd6:
      goto switchD_0800938a_caseD_d6;
    case 0xd7:
      goto switchD_0800938a_caseD_d7;
    case 0xd8:
      goto switchD_0800938a_caseD_d8;
    case 0xd9:
      goto switchD_0800938a_caseD_d9;
    case 0xda:
      goto switchD_0800938a_caseD_da;
    case 0xdb:
      goto switchD_0800938a_caseD_db;
    case 0xdc:
      goto switchD_0800938a_caseD_dc;
    case 0xdd:
      goto switchD_0800938a_caseD_dd;
    case 0xde:
      goto switchD_0800938a_caseD_de;
    case 0xdf:
      goto switchD_0800938a_caseD_df;
    case 0xe0:
      goto switchD_0800938a_caseD_e0;
    case 0xe1:
      goto switchD_0800938a_caseD_e1;
    case 0xe2:
      goto switchD_0800938a_caseD_e2;
    case 0xe3:
      goto switchD_0800938a_caseD_e3;
    case 0xe4:
      goto switchD_0800938a_caseD_e4;
    case 0xe5:
      goto switchD_0800938a_caseD_e5;
    case 0xe6:
      goto switchD_0800938a_caseD_e6;
    case 0xe7:
      goto switchD_0800938a_caseD_e7;
    case 0xe8:
      goto switchD_0800938a_caseD_e8;
    case 0xe9:
      goto switchD_0800938a_caseD_e9;
    case 0xea:
      goto switchD_0800938a_caseD_ea;
    case 0xeb:
      goto switchD_0800938a_caseD_eb;
    case 0xec:
      goto switchD_0800938a_caseD_ec;
    case 0xed:
      goto switchD_0800938a_caseD_ed;
    case 0xee:
      goto switchD_0800938a_caseD_ee;
    case 0xef:
      goto switchD_0800938a_caseD_ef;
    case 0xf0:
      goto switchD_0800938a_caseD_f0;
    case 0xf1:
      goto switchD_0800938a_caseD_f1;
    case 0xf2:
      goto switchD_0800938a_caseD_f2;
    case 0xf3:
      goto switchD_0800938a_caseD_f3;
    case 0xf4:
      goto switchD_0800938a_caseD_f4;
    case 0xf5:
      goto switchD_0800938a_caseD_f5;
    case 0xf6:
      goto switchD_0800938a_caseD_f6;
    case 0xf7:
      goto switchD_0800938a_caseD_f7;
    case 0xf8:
      goto switchD_0800938a_caseD_f8;
    case 0xf9:
      goto switchD_0800938a_caseD_f9;
    case 0xfa:
      goto switchD_0800938a_caseD_fa;
    case 0xfb:
      goto switchD_0800938a_caseD_fb;
    case 0xfc:
      goto switchD_0800938a_caseD_fc;
    case 0xfd:
switchD_0800938a_caseD_fd:
      *puVar6 = (ushort)puVar4;
      break;
    case 0xfe:
      break;
    case 0xff:
      *(ushort **)(param_3 + 0x34) = param_3;
      uVar5 = 0;
      if (0x4b0 < DAT_20006692 - 0xce4) {
        uVar5 = 2;
        DAT_20006692 = 0x1090;
      }
      if (0x640 < DAT_20006694 - 2000) {
        uVar5 = 2;
        DAT_20006694 = 3000;
      }
      if (0xa6a < DAT_20006696 - 6000) {
        uVar5 = 2;
        DAT_20006696 = 0x2120;
      }
      if (2000 < DAT_20006698 - 4000) {
        uVar5 = 2;
        DAT_20006698 = 6000;
      }
      if (0x4b0 < DAT_200066c2 - 0xce4) {
        uVar5 = 2;
        DAT_200066c2 = 0x109a;
      }
      if (0x640 < DAT_200066c4 - 2000) {
        uVar5 = 2;
        DAT_200066c4 = 0x9c4;
      }
      if (0xa6a < DAT_200066c6 - 6000) {
        uVar5 = 2;
        DAT_200066c6 = 0x2198;
      }
      if (2000 < DAT_200066c8 - 4000) {
        uVar5 = 2;
        DAT_200066c8 = 0x12c0;
      }
      if (9 < DAT_200066ca - 1) {
        uVar5 = 2;
        DAT_200066ca = 7;
      }
      if (0x3b < (int)DAT_200066cc + 0x3cU) {
        uVar5 = 2;
        DAT_200066cc = -0x28;
      }
      if (0x316 < DAT_200066d0 - 0xab4) {
        uVar5 = 2;
        DAT_200066d0 = 0xcd0;
      }
      if (0x316 < DAT_200066d2 - 0xab4) {
        uVar5 = 2;
        DAT_200066d2 = 0xd02;
      }
      if (600 < (int)DAT_200066d4 - 0xa46U) {
        uVar5 = 2;
        DAT_200066d4 = 0xaa0;
      }
      if (0x44c < (int)DAT_200066d6 - 0x97eU) {
        uVar5 = 2;
        DAT_200066d6 = 0x9e2;
      }
      if (1000 < (int)DAT_200066da - 0xaaaU) {
        uVar5 = 2;
        DAT_200066da = 0xd66;
      }
      if (3000 < DAT_200001b0 - 2000) {
        uVar5 = 2;
        DAT_200001b0 = 0xed8;
      }
      if (0x5a < DAT_200001b2 - 10) {
        uVar5 = 2;
        DAT_200001b2 = 0x32;
      }
      if (0xd05 < DAT_200002f0 - 0x14d5) {
        uVar5 = 2;
        DAT_200002f0 = 0x2120;
      }
      if (3000 < DAT_20000358 - 2000) {
        uVar5 = 2;
        DAT_20000358 = 0x9c4;
      }
      return CONCAT44(&DAT_20000358,uVar5);
    }
    goto switchD_0800938a_caseD_fe;
  case 0x74:
    goto switchD_08009298_caseD_74;
  case 0x75:
    bVar13 = 0x8009389 < unaff_r7;
    goto switchD_08009298_caseD_76;
  case 0x77:
    goto switchD_08009298_caseD_77;
  case 0x78:
  case 0x79:
    goto switchD_08009298_caseD_79;
  case 0x7a:
    goto switchD_08009298_caseD_7a;
  case 0x7b:
    goto switchD_08009298_caseD_7b;
  case 0x7c:
    goto switchD_08009298_caseD_7c;
  case 0x7d:
    goto switchD_08009298_caseD_7d;
  case 0x7e:
    goto switchD_08009298_caseD_7e;
  case 0x7f:
    goto switchD_08009298_caseD_7f;
  case 0x80:
    goto switchD_08009298_caseD_80;
  case 0x81:
    goto switchD_08009298_caseD_81;
  case 0x82:
    goto switchD_08009298_caseD_82;
  case 0x83:
    goto switchD_08009298_caseD_83;
  case 0x84:
    goto switchD_08009298_caseD_84;
  case 0x85:
    goto switchD_08009298_caseD_85;
  case 0x86:
    goto switchD_08009298_caseD_86;
  case 0x87:
    goto switchD_08009298_caseD_87;
  case 0x88:
    goto switchD_08009298_caseD_88;
  case 0x89:
    goto switchD_08009298_caseD_89;
  case 0x8a:
    goto switchD_08009298_caseD_8a;
  case 0x8b:
    goto switchD_08009298_caseD_8b;
  case 0x8c:
    goto switchD_08009298_caseD_8c;
  case 0x8d:
    goto switchD_08009298_caseD_8d;
  case 0x8e:
    goto switchD_08009298_caseD_8e;
  case 0x8f:
    goto switchD_08009298_caseD_8f;
  case 0x90:
    goto switchD_08009298_caseD_90;
  case 0x91:
    goto switchD_08009298_caseD_91;
  case 0x92:
    goto switchD_08009298_caseD_92;
  case 0x93:
    goto switchD_08009298_caseD_93;
  case 0x94:
    goto switchD_08009298_caseD_94;
  case 0x95:
    goto switchD_08009298_caseD_95;
  case 0x96:
    goto switchD_08009298_caseD_96;
  case 0x97:
    goto switchD_08009298_caseD_97;
  case 0x98:
    goto switchD_08009298_caseD_98;
  case 0x99:
    goto switchD_08009298_caseD_99;
  case 0x9a:
    goto switchD_08009298_caseD_9a;
  case 0x9b:
    goto switchD_08009298_caseD_9b;
  case 0x9c:
    goto switchD_08009298_caseD_9c;
  case 0x9d:
    goto switchD_08009298_caseD_9d;
  case 0x9e:
    goto switchD_08009298_caseD_9e;
  case 0x9f:
    goto switchD_08009298_caseD_9f;
  case 0xa0:
    goto switchD_08009298_caseD_a0;
  case 0xa1:
    goto switchD_08009298_caseD_a1;
  case 0xa2:
    goto switchD_08009298_caseD_a2;
  case 0xa3:
    goto switchD_08009298_caseD_a3;
  case 0xa4:
    goto switchD_08009298_caseD_a4;
  case 0xa5:
    goto switchD_08009298_caseD_a5;
  case 0xa6:
    goto switchD_08009298_caseD_a6;
  case 0xa7:
    goto switchD_08009298_caseD_a7;
  case 0xa8:
    goto switchD_08009298_caseD_a8;
  case 0xa9:
    goto switchD_08009298_caseD_a9;
  case 0xaa:
    goto switchD_08009298_caseD_aa;
  case 0xab:
    goto switchD_08009298_caseD_ab;
  case 0xac:
    goto switchD_08009298_caseD_ac;
  case 0xad:
    goto switchD_08009298_caseD_ad;
  case 0xae:
    goto switchD_08009298_caseD_ae;
  case 0xaf:
    goto switchD_08009298_caseD_af;
  case 0xb0:
    goto switchD_08009298_caseD_b0;
  case 0xb1:
    goto switchD_08009298_caseD_b1;
  case 0xb2:
    goto switchD_08009298_caseD_b2;
  case 0xb3:
    goto switchD_08009298_caseD_b3;
  case 0xb4:
    goto switchD_08009298_caseD_b4;
  case 0xb5:
    goto switchD_08009298_caseD_b5;
  case 0xb6:
    goto switchD_08009298_caseD_b6;
  case 0xb7:
    goto switchD_08009298_caseD_b7;
  case 0xb8:
    goto switchD_08009298_caseD_b8;
  case 0xb9:
    goto switchD_08009298_caseD_b9;
  case 0xba:
    goto switchD_08009298_caseD_ba;
  case 0xbb:
    goto switchD_08009298_caseD_bb;
  case 0xbc:
    goto switchD_08009298_caseD_bc;
  case 0xbd:
    goto switchD_08009298_caseD_bd;
  case 0xbe:
    goto switchD_08009298_caseD_be;
  case 0xbf:
    goto switchD_08009298_caseD_bf;
  case 0xc0:
    goto switchD_08009298_caseD_c0;
  case 0xc1:
    goto switchD_08009298_caseD_c1;
  case 0xc2:
    goto switchD_08009298_caseD_c2;
  case 0xc3:
    goto switchD_08009298_caseD_c3;
  case 0xc4:
    goto switchD_08009298_caseD_c4;
  case 0xc5:
    goto switchD_08009298_caseD_c5;
  case 0xc6:
    goto switchD_08009298_caseD_c6;
  case 199:
    goto switchD_08009298_caseD_c7;
  case 200:
    goto switchD_08009298_caseD_c8;
  case 0xc9:
    goto switchD_08009298_caseD_c9;
  case 0xca:
    goto switchD_08009298_caseD_ca;
  case 0xcb:
    goto switchD_08009298_caseD_cb;
  case 0xcc:
    goto switchD_08009298_caseD_cc;
  case 0xcd:
    goto switchD_08009298_caseD_cd;
  case 0xce:
    goto switchD_08009298_caseD_ce;
  case 0xcf:
    goto switchD_08009298_caseD_cf;
  case 0xd0:
    goto switchD_08009298_caseD_d0;
  case 0xd1:
    goto switchD_08009298_caseD_d1;
  case 0xd2:
    goto switchD_08009298_caseD_d2;
  case 0xd3:
    goto switchD_08009298_caseD_d3;
  case 0xd4:
    goto switchD_08009298_caseD_d4;
  case 0xd5:
    goto switchD_08009298_caseD_d5;
  case 0xd6:
    goto switchD_08009298_caseD_d6;
  case 0xd7:
    goto switchD_08009298_caseD_d7;
  case 0xd8:
    goto switchD_08009298_caseD_d8;
  case 0xd9:
    goto switchD_08009298_caseD_d9;
  case 0xda:
    goto switchD_08009298_caseD_da;
  case 0xdb:
    goto switchD_08009298_caseD_db;
  case 0xdc:
    goto switchD_08009298_caseD_dc;
  case 0xdd:
    goto switchD_08009298_caseD_dd;
  case 0xde:
    goto switchD_08009298_caseD_de;
  case 0xdf:
    goto switchD_08009298_caseD_df;
  case 0xe0:
    goto switchD_08009298_caseD_e0;
  case 0xe1:
    goto switchD_08009298_caseD_e1;
  case 0xe2:
    goto switchD_08009298_caseD_e2;
  case 0xe3:
    goto switchD_08009298_caseD_e3;
  case 0xe4:
    goto switchD_08009298_caseD_e4;
  case 0xe5:
    goto switchD_08009298_caseD_e5;
  case 0xe6:
    goto switchD_08009298_caseD_e6;
  case 0xe7:
    goto switchD_08009298_caseD_e7;
  case 0xe8:
    goto switchD_08009298_caseD_e8;
  case 0xe9:
    goto switchD_08009298_caseD_e9;
  case 0xea:
    goto switchD_08009298_caseD_ea;
  case 0xeb:
    goto switchD_08009298_caseD_eb;
  case 0xec:
    goto switchD_08009298_caseD_ec;
  case 0xed:
    goto switchD_08009298_caseD_ed;
  case 0xee:
    goto switchD_08009298_caseD_ee;
  case 0xef:
    goto switchD_08009298_caseD_ef;
  case 0xf0:
    goto switchD_08009298_caseD_f0;
  case 0xf1:
    goto switchD_08009298_caseD_f1;
  case 0xf2:
    goto switchD_08009298_caseD_f2;
  case 0xf3:
    goto switchD_08009298_caseD_f3;
  case 0xf4:
    goto switchD_08009298_caseD_f4;
  case 0xf5:
    goto switchD_08009298_caseD_f5;
  case 0xf6:
    goto switchD_08009298_caseD_f6;
  case 0xf7:
    goto switchD_08009298_caseD_f7;
  case 0xf8:
    goto switchD_08009298_caseD_f8;
  case 0xf9:
    goto switchD_08009298_caseD_f9;
  case 0xfa:
    goto switchD_08009298_caseD_fa;
  case 0xfb:
    goto switchD_08009298_caseD_fb;
  case 0xfc:
    goto switchD_08009298_caseD_fc;
  case 0xfd:
    goto switchD_08009298_caseD_fd;
  case 0xfe:
    goto switchD_08009298_caseD_fe;
  case 0xff:
    goto switchD_08009298_caseD_ff;
  }
  puVar4 = &DAT_20000348;
switchD_08009298_caseD_5e:
  puVar4 = (ushort *)(uint)*puVar4;
switchD_08009298_caseD_5f:
  puVar4 = (ushort *)FUN_08004698(puVar4);
switchD_08009298_caseD_61:
  puVar6 = (ushort *)0x457ff000;
switchD_08009298_caseD_62:
  puVar4 = (ushort *)FUN_08004464(puVar4,puVar6);
switchD_08009298_caseD_64:
  puVar6 = puVar10;
switchD_08009298_caseD_65:
  puVar4 = (ushort *)FUN_08014670(puVar4,puVar6);
switchD_08009298_caseD_67:
  puVar6 = (ushort *)0x449f4000;
switchD_08009298_caseD_68:
  puVar4 = (ushort *)FUN_08014670(puVar4,puVar6);
switchD_08009298_caseD_6a:
  puVar6 = (ushort *)0x43890000;
switchD_08009298_caseD_6b:
  FUN_08004464(puVar4,puVar6);
switchD_08009298_caseD_6d:
  puVar4 = (ushort *)FUN_08004610();
switchD_08009298_caseD_6f:
  puVar6 = &DAT_200065b4;
switchD_08009298_caseD_70:
  *puVar6 = (ushort)puVar4;
switchD_08009298_caseD_71:
  return *(ulonglong *)ppuVar14;
switchD_0800938a_caseD_f8:
  puVar6 = &DAT_2000035a;
switchD_0800938a_caseD_f9:
  param_3 = (ushort *)(uint)*puVar6;
switchD_0800938a_caseD_fa:
  bVar12 = param_3 == (ushort *)0x1;
switchD_0800938a_caseD_fb:
  if (!bVar12) {
switchD_0800938a_caseD_fc:
    puVar4 = (ushort *)0x1;
    goto switchD_0800938a_caseD_fd;
  }
switchD_0800938a_caseD_fe:
  return CONCAT44(puVar6,puVar4);
}



/* ==== 08009330 caseD_4a ==== */

void switchD_08009298::caseD_4a(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040060) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 08009394 caseD_7c ==== */

void switchD_08009298::caseD_7c(int param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = param_1 * 0x7a;
  (&DAT_20006618)[iVar1] = 0;
  (&DAT_20006619)[iVar1] = 0;
  DAT_20006619 = DAT_20006619 + DAT_200001ec;
  for (uVar2 = 0; uVar2 < (byte)(&DAT_20006619)[iVar1]; uVar2 = uVar2 + 1 & 0xff) {
    *(undefined2 *)(&DAT_20006618 + uVar2 * 2 + iVar1 + 2) = 0;
  }
  (&DAT_2000665a)[iVar1] = 8;
  uVar2 = 0;
  do {
    if (uVar2 < 4) {
      *(undefined2 *)(&DAT_20006618 + uVar2 * 2 + iVar1 + 0x44) = 0xaaa;
    }
    else {
      *(undefined2 *)(&DAT_20006618 + uVar2 * 2 + iVar1 + 0x44) = 0;
    }
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < (byte)(&DAT_2000665a)[iVar1]);
  (&DAT_20006670)[param_1 * 0x3d] = 0;
  (&DAT_20006672)[param_1 * 0x3d] = 0;
  (&DAT_20006674)[param_1 * 0x3d] = 0;
  (&DAT_20006676)[iVar1] = 3;
  (&DAT_20006678)[param_1 * 0x3d] = 0;
  (&DAT_2000667a)[param_1 * 0x3d] = 0;
  (&DAT_2000667c)[param_1 * 0x3d] = 0;
  (&DAT_2000667e)[iVar1] = 0;
  (&DAT_2000667f)[iVar1] = 0;
  (&DAT_20006680)[iVar1] = 0;
  (&DAT_20006681)[iVar1] = 0;
  (&DAT_20006682)[iVar1] = 0;
  (&DAT_20006683)[iVar1] = 0;
  (&DAT_20006684)[iVar1] = 0;
  (&DAT_20006686)[param_1 * 0x3d] = 0;
  DAT_200065b4 = 0;
  return;
}



/* ==== 08009448 caseD_d6 ==== */

bool switchD_08009298::caseD_d6(void)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  bool bVar16;
  bool bVar17;
  bool bVar18;
  bool bVar19;
  bool bVar20;
  bool bVar21;
  bool bVar22;
  bool bVar23;
  
  bVar21 = 9 < DAT_2000669a - 1;
  if (bVar21) {
    DAT_2000669a = 6;
  }
  bVar22 = 0x31 < (int)DAT_2000669c + 0x32U;
  if (bVar22) {
    DAT_2000669c = -0x23;
  }
  bVar1 = DAT_2000669e != 0xcbc;
  if (bVar1) {
    DAT_2000669e = 0xcbc;
  }
  bVar2 = DAT_200066a0 != 0xcd0;
  if (bVar2) {
    DAT_200066a0 = 0xcd0;
  }
  bVar3 = DAT_200066a2 != 0xac8;
  if (bVar3) {
    DAT_200066a2 = 0xac8;
  }
  bVar4 = DAT_200066a4 != 0xa46;
  if (bVar4) {
    DAT_200066a4 = 0xa46;
  }
  bVar5 = DAT_200066a6 != 0xd66;
  if (bVar5) {
    DAT_200066a6 = 0xd66;
  }
  bVar6 = DAT_200066a8 != 0xd34;
  if (bVar6) {
    DAT_200066a8 = 0xd34;
  }
  bVar7 = DAT_200066aa != 0x9e2;
  if (bVar7) {
    DAT_200066aa = 0x9e2;
  }
  bVar8 = DAT_200066d8 != 0xd98;
  if (bVar8) {
    DAT_200066d8 = 0xd98;
  }
  bVar9 = DAT_200066dc != 0x97e;
  if (bVar9) {
    DAT_200066dc = 0x97e;
  }
  bVar23 = 0x6d < (int)DAT_200066ce + 0x6eU;
  if (bVar23) {
    DAT_200066ce = -100;
  }
  bVar10 = DAT_20000328 != '\x14';
  if (bVar10) {
    DAT_20000328 = '\x14';
  }
  bVar11 = DAT_20000329 != 'P';
  if (bVar11) {
    DAT_20000329 = 'P';
  }
  bVar12 = DAT_2000032a != '\x1e';
  if (bVar12) {
    DAT_2000032a = '\x1e';
  }
  bVar13 = DAT_2000032b != 'P';
  if (bVar13) {
    DAT_2000032b = 'P';
  }
  bVar14 = DAT_2000032c != '\x1e';
  if (bVar14) {
    DAT_2000032c = '\x1e';
  }
  bVar15 = DAT_2000032d != '\x14';
  if (bVar15) {
    DAT_2000032d = '\x14';
  }
  bVar16 = DAT_2000032e != '\x03';
  if (bVar16) {
    DAT_2000032e = '\x03';
  }
  bVar17 = DAT_2000032f != '$';
  if (bVar17) {
    DAT_2000032f = '$';
  }
  bVar18 = DAT_200001d2 != '\n';
  if (bVar18) {
    DAT_200001d2 = '\n';
  }
  bVar19 = DAT_200002ee != 100;
  if (bVar19) {
    DAT_200002ee = 100;
  }
  bVar20 = DAT_2000035a != 1;
  if (bVar20) {
    DAT_2000035a = 1;
  }
  return bVar20 || (bVar19 ||
                   (bVar18 ||
                   (bVar17 ||
                   (bVar16 ||
                   (bVar15 ||
                   (bVar14 ||
                   (bVar13 ||
                   (bVar12 ||
                   (bVar11 ||
                   (bVar10 ||
                   (bVar23 || (bVar9 || (bVar8 || (bVar7 || (bVar6 || (bVar5 || (bVar4 || (bVar3 || (bVar2 || (bVar1 || (bVar22 || bVar21)))))))))))))
                   ))))))));
}



/* ==== 080095ac FUN_080095ac ==== */

undefined4 FUN_080095ac(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (0x4b0 < DAT_20006692 - 0xce4) {
    uVar1 = 2;
    DAT_20006692 = 0x1090;
  }
  if (0x640 < DAT_20006694 - 2000) {
    uVar1 = 2;
    DAT_20006694 = 3000;
  }
  if (0xa6a < DAT_20006696 - 6000) {
    uVar1 = 2;
    DAT_20006696 = 0x2120;
  }
  if (2000 < DAT_20006698 - 4000) {
    uVar1 = 2;
    DAT_20006698 = 6000;
  }
  if (0x4b0 < DAT_200066c2 - 0xce4) {
    uVar1 = 2;
    DAT_200066c2 = 0x109a;
  }
  if (0x640 < DAT_200066c4 - 2000) {
    uVar1 = 2;
    DAT_200066c4 = 0x9c4;
  }
  if (0xa6a < DAT_200066c6 - 6000) {
    uVar1 = 2;
    DAT_200066c6 = 0x2198;
  }
  if (2000 < DAT_200066c8 - 4000) {
    uVar1 = 2;
    DAT_200066c8 = 0x12c0;
  }
  if (9 < DAT_200066ca - 1) {
    uVar1 = 2;
    DAT_200066ca = 7;
  }
  if (0x3b < (int)DAT_200066cc + 0x3cU) {
    uVar1 = 2;
    DAT_200066cc = -0x28;
  }
  if (0x316 < DAT_200066d0 - 0xab4) {
    uVar1 = 2;
    DAT_200066d0 = 0xcd0;
  }
  if (0x316 < DAT_200066d2 - 0xab4) {
    uVar1 = 2;
    DAT_200066d2 = 0xd02;
  }
  if (600 < (int)DAT_200066d4 - 0xa46U) {
    uVar1 = 2;
    DAT_200066d4 = 0xaa0;
  }
  if (0x44c < (int)DAT_200066d6 - 0x97eU) {
    uVar1 = 2;
    DAT_200066d6 = 0x9e2;
  }
  if (1000 < (int)DAT_200066da - 0xaaaU) {
    uVar1 = 2;
    DAT_200066da = 0xd66;
  }
  if (3000 < DAT_200001b0 - 2000) {
    uVar1 = 2;
    DAT_200001b0 = 0xed8;
  }
  if (0x5a < DAT_200001b2 - 10) {
    uVar1 = 2;
    DAT_200001b2 = 0x32;
  }
  if (0xd05 < DAT_200002f0 - 0x14d5) {
    uVar1 = 2;
    DAT_200002f0 = 0x2120;
  }
  if (3000 < DAT_20000358 - 2000) {
    uVar1 = 2;
    DAT_20000358 = 0x9c4;
  }
  return uVar1;
}



/* ==== 08009778 FUN_08009778 ==== */

void FUN_08009778(void)

{
  DAT_200001d5 = 0;
  DAT_200001d4 = 0;
  DAT_200001e8 = 0;
  DAT_200001d0 = 0;
  return;
}



/* ==== 0800978c FUN_0800978c ==== */

void FUN_0800978c(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = 0xc0;
  }
  else {
    iVar1 = 0x240;
  }
  DAT_20006692 = FUN_0800739c(iVar1 + 2);
  DAT_200066c2 = FUN_0800739c(iVar1 + 4);
  DAT_200066ac = FUN_0800739c(iVar1 + 6);
  DAT_20000328 = FUN_0800739c(iVar1 + 8);
  DAT_20006694 = FUN_0800739c(iVar1 + 10);
  DAT_200066c4 = FUN_0800739c(iVar1 + 0xc);
  DAT_200066ae = FUN_0800739c(iVar1 + 0xe);
  DAT_20000329 = FUN_0800739c(iVar1 + 0x10);
  DAT_20006696 = FUN_0800739c(iVar1 + 0x12);
  DAT_200066c6 = FUN_0800739c(iVar1 + 0x14);
  DAT_200066b0 = FUN_0800739c(iVar1 + 0x16);
  DAT_2000032a = FUN_0800739c(iVar1 + 0x18);
  DAT_20006698 = FUN_0800739c(iVar1 + 0x1a);
  DAT_200066c8 = FUN_0800739c(iVar1 + 0x1c);
  DAT_200066b2 = FUN_0800739c(iVar1 + 0x1e);
  DAT_2000032b = FUN_0800739c(iVar1 + 0x20);
  DAT_2000669a = FUN_0800739c(iVar1 + 0x22);
  DAT_200066ca = FUN_0800739c(iVar1 + 0x24);
  DAT_2000032c = FUN_0800739c(iVar1 + 0x26);
  DAT_2000669c = FUN_0800739c(iVar1 + 0x28);
  DAT_200066cc = FUN_0800739c(iVar1 + 0x2a);
  DAT_2000032d = FUN_0800739c(iVar1 + 0x2c);
  DAT_2000669e = FUN_0800739c(iVar1 + 0x2e);
  DAT_200066d0 = FUN_0800739c(iVar1 + 0x30);
  DAT_200066b4 = FUN_0800739c(iVar1 + 0x32);
  DAT_200066a0 = FUN_0800739c(iVar1 + 0x34);
  DAT_200066d2 = FUN_0800739c(iVar1 + 0x36);
  DAT_200066b6 = FUN_0800739c(iVar1 + 0x38);
  DAT_200066a2 = FUN_0800739c(iVar1 + 0x3a);
  DAT_200066d4 = FUN_0800739c(iVar1 + 0x3c);
  DAT_200066b8 = FUN_0800739c(iVar1 + 0x3e);
  DAT_200066a4 = FUN_0800739c(iVar1 + 0x40);
  DAT_200066d6 = FUN_0800739c(iVar1 + 0x42);
  DAT_200066ba = FUN_0800739c(iVar1 + 0x44);
  DAT_200066a6 = FUN_0800739c(iVar1 + 0x46);
  DAT_200066d8 = FUN_0800739c(iVar1 + 0x48);
  DAT_200066bc = FUN_0800739c(iVar1 + 0x4a);
  DAT_200066a8 = FUN_0800739c(iVar1 + 0x4c);
  DAT_200066aa = FUN_0800739c(iVar1 + 0x4e);
  DAT_200066ce = FUN_0800739c(iVar1 + 0x50);
  if (0 < DAT_200066ce) {
    DAT_200066ce = -DAT_200066ce;
  }
  DAT_2000032e = FUN_0800739c(iVar1 + 0x52);
  DAT_2000032f = FUN_0800739c(iVar1 + 0x54);
  DAT_20000358 = FUN_0800739c(iVar1 + 100);
  DAT_2000035a = FUN_0800739c(iVar1 + 0x66);
  DAT_200001b0 = FUN_0800739c(iVar1 + 0x68);
  DAT_200001b2 = FUN_0800739c(iVar1 + 0x6a);
  DAT_200002f0 = FUN_0800739c(iVar1 + 0x6c);
  DAT_200002ee = FUN_0800739c(iVar1 + 0x6e);
  DAT_200066da = FUN_0800739c(iVar1 + 0x70);
  DAT_200066be = FUN_0800739c(iVar1 + 0x72);
  DAT_200066dc = FUN_0800739c(iVar1 + 0x74);
  DAT_200066c0 = FUN_0800739c(iVar1 + 0x76);
  DAT_200001d2 = FUN_0800739c(iVar1 + 0x92);
  return;
}



/* ==== 08009a00 FUN_08009a00 ==== */

undefined4 FUN_08009a00(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_080079d0();
  if (iVar1 != 0) {
    FUN_08007982(100);
    iVar1 = FUN_08007a52();
    if (iVar1 != 0) {
      FUN_08007982(param_1);
      FUN_08007a52();
      FUN_080079d0();
      FUN_08007982(0x65);
      FUN_08007a52();
      uVar2 = FUN_08007932();
      FUN_080078a8();
      FUN_08007a1e();
      return uVar2;
    }
  }
  FUN_08007a1e();
  return 0;
}



/* ==== 08009a4c thunk_FUN_08009a52 ==== */

void thunk_FUN_08009a52(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  for (; param_1 < param_2; param_1 = param_1 + 1) {
    *param_3 = *param_1;
    param_3 = param_3 + 1;
  }
  return;
}



/* ==== 08009a52 FUN_08009a52 ==== */

void FUN_08009a52(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  for (; param_1 < param_2; param_1 = param_1 + 1) {
    *param_3 = *param_1;
    param_3 = param_3 + 1;
  }
  return;
}



/* ==== 08009a58 FUN_08009a58 ==== */

void FUN_08009a58(void)

{
  disableIRQinterrupts();
  DAT_200001c4 = FUN_08009a00(0x60);
  DAT_200001c5 = FUN_08009a00(0x50);
  DAT_200001c6 = FUN_08009a00(0x40);
  DAT_200001c7 = FUN_08009a00(0x20);
  DAT_200001c8 = FUN_08009a00(0x10);
  DAT_200001c9 = FUN_08009a00(0);
  enableIRQinterrupts();
  return;
}



/* ==== 08009a98 FUN_08009a98 ==== */

void FUN_08009a98(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    DAT_200001d5 = FUN_0800739c(2);
    DAT_200001d4 = FUN_0800739c(4);
    FUN_0800739c(6);
    DAT_200001dc = FUN_08004698();
    FUN_0800739c(8);
    DAT_200001e4 = FUN_08004698();
    DAT_200001d6 = FUN_0800739c(10);
    DAT_200001d8 = FUN_0800739c(0xc);
    FUN_0800af94(0x3ee,DAT_200001e0);
    DAT_200001d0 = FUN_0800739c(0x10);
    DAT_200001fe = FUN_0800739c(0x14);
    DAT_2000024a = FUN_0800739c(0x16);
    DAT_200001d3 = FUN_0800739c(0x18);
    DAT_20000348 = FUN_0800739c(0x1c);
    DAT_200001ee = FUN_0800739c(0x1e);
    DAT_200001f2 = FUN_0800739c(0x20);
    DAT_20000350 = FUN_08007374(0x24);
    DAT_20000354 = FUN_08007374(0x28);
    DAT_20000300 = FUN_08007374(0x2c);
    DAT_200001ec = FUN_0800739c(0x32);
    FUN_08007348(0x3c,&DAT_200003b1,0x14);
    DAT_200066e6 = FUN_0800739c(100);
    DAT_200066e4 = FUN_0800739c(0x66);
    DAT_200066e2 = FUN_0800739c(0x68);
    DAT_200066e0 = FUN_0800739c(0x6a);
    DAT_200066de = FUN_0800739c(0x6c);
    FUN_08007374(0x6e);
    DAT_200065c0 = FUN_08004610();
    uVar1 = FUN_08004698();
    FUN_080073f0(0x6e,uVar1);
    DAT_200065c8 = FUN_0800739c(0x76);
    DAT_200065ca = FUN_08007368(0x78);
    DAT_200065cb = FUN_08007368(0x79);
    DAT_200065cc = FUN_08007368(0x7a);
    DAT_200065cd = 0xbb;
    DAT_200065d2 = FUN_0800739c(0x7c);
    DAT_20006610 = FUN_0800739c(0x80);
    DAT_200065cd = FUN_08007368(0x7b);
  }
  if (DAT_200001e4 < 0x3f800000) {
    DAT_200001e4 = 0x448c6000;
  }
  if (DAT_200001d8 == 0) {
    DAT_200001d8 = 1000;
  }
  FUN_08007658(0x3ee,&DAT_200001e0);
  if ((int)(uint)DAT_200001d8 < (int)DAT_200001e0) {
    DAT_200001e0 = (uint)DAT_200001d8;
    FUN_0800af94(0x3ee);
  }
  if (0x15 < DAT_200001d3 - 0x4b) {
    DAT_200001d3 = 0x60;
  }
  if (400 < DAT_20000348 - 0xb86) {
    DAT_20000348 = 0xce4;
  }
  if (100 < DAT_200001ee - 0xcb2) {
    DAT_200001ee = 0xce4;
  }
  if (100 < DAT_200001f2 - 0xcb2) {
    DAT_200001f2 = 0xce4;
  }
  if (0x1600000 < DAT_20000354 + 0xc1000000U) {
    DAT_20000354 = 0x3f800000;
  }
  if (0xc00000 < DAT_20000350 + 0xc1000000U) {
    DAT_20000350 = 0x3f800000;
  }
  if (0x1b00000 < DAT_20000300 + 0xc1000000U) {
    DAT_20000300 = 0x3f800000;
  }
  DAT_200001ec = 0x14;
  if (DAT_200001d6 < 0x385) {
    if ((DAT_200001d6 < 2) && (1800000 < DAT_200065c0)) {
      DAT_200065c0 = 0;
    }
  }
  else {
    DAT_200001d6 = 10;
  }
  if (0x6b < DAT_200065c4 - 0x203d) {
    DAT_200065c4 = 0x203d;
  }
  if (DAT_200065cd != -0x45) {
    DAT_200065c8 = 0;
    DAT_200065ca = 0;
    DAT_200065cb = 0;
    DAT_200065cc = 0;
    DAT_200065cd = -0x45;
  }
  if (0xf5 < DAT_200065d2 - 10) {
    DAT_200065d2 = 10;
  }
  if (2000 < DAT_20006610) {
    DAT_20006610 = 300;
  }
  return;
}



/* ==== 08009d30 FUN_08009d30 ==== */

undefined4 FUN_08009d30(void)

{
  int iVar1;
  ushort uVar2;
  
  FUN_08009fe4();
  FUN_0800a024();
  FUN_0800af38(8);
  FUN_08009fd8();
  FUN_0800af38(8);
  for (uVar2 = 0; (iVar1 = FUN_0800926c(3,8), iVar1 != 0 && (uVar2 < 100)); uVar2 = uVar2 + 1) {
  }
  if (uVar2 == 100) {
    return 0;
  }
  FUN_08009fe4();
  FUN_0800af38(8);
  return 1;
}



/* ==== 08009d78 FUN_08009d78 ==== */

void FUN_08009d78(void)

{
  undefined2 uVar1;
  short sVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined *puVar5;
  bool bVar6;
  bool bVar7;
  
  if (DAT_200001f4 == '\0') {
    if ((DAT_20000210 != DAT_200003f8) || (DAT_20000211 != DAT_200003f9)) {
      DAT_20000210 = DAT_200003f8;
      DAT_20000211 = DAT_200003f9;
      DAT_20000212 = DAT_200003fa;
      DAT_200001f4 = '\x01';
    }
    if ((DAT_200001f8 == DAT_200002dd) && ((DAT_200002de & 0x7f) == DAT_200001f9)) {
      if ((DAT_200002e1 & 0x7f) == DAT_200001fa) {
        if (((DAT_200002e2 & 0x7f) == DAT_200001fb) && (DAT_200001fc == DAT_200002e3)) goto LAB_08009e0a;
        DAT_200001fb = DAT_200002e2 & 0x7f;
        DAT_200001fc = DAT_200002e3;
      }
      else {
        DAT_200001fa = DAT_200002e1 & 0x7f;
      }
    }
    else {
      DAT_200001f8 = DAT_200002dd;
      DAT_200001f9 = DAT_200002de & 0x7f;
    }
    DAT_200001f4 = '\x01';
  }
LAB_08009e0a:
  FUN_08010784(&DAT_200001fe,0);
  FUN_08010244();
  uVar3 = FUN_08012018();
  bVar6 = false;
  bVar7 = (uVar3 & 0x7fffffff) == 0;
  FUN_0801461c(uVar3 & 0x7fffffff,0x447a0000);
  if ((bVar6 && !bVar7) && (DAT_20006d21 != '\0')) {
    uVar4 = FUN_0800b0e8(0x14,0,100);
    FUN_0800b138(0x13,uVar4);
    DAT_200001fd = DAT_200001fd + 1;
    if (4 < DAT_200001fd) {
      DAT_200001fd = 0;
      if ((int)uVar3 < 0x800000) {
        if (uVar3 < 0x80800000) {
          DAT_200001fd = 0;
          return;
        }
        uVar1 = FUN_080045c4(uVar3);
        puVar5 = &DAT_20000208;
      }
      else {
        uVar1 = FUN_080045c4(uVar3);
        puVar5 = &DAT_2000020c;
      }
      *(undefined2 *)(puVar5 + 2) = uVar1;
      uVar4 = FUN_08004688();
      FUN_08014778(uVar4,uVar3);
      sVar2 = FUN_080045c4();
      if ((int)sVar2 + 2000U < 0xfa1) {
        return;
      }
      FUN_08010f44(10);
      FUN_08010784(&DAT_200001fe,0);
    }
  }
  return;
}



/* ==== 08009ed8 FUN_08009ed8 ==== */

undefined4 FUN_08009ed8(uint param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  char cVar4;
  undefined1 auStack_20 [20];
  
  if ((param_1 < 0xc1) && (param_1 == 0x6e)) {
    uVar1 = FUN_08004698(DAT_200065c0);
    FUN_080073f0(0x6e,uVar1);
    uVar1 = FUN_08004698(DAT_200065c0);
    cVar4 = '\0';
    uVar2 = FUN_08007374();
    FUN_080145c8(uVar2,uVar1);
    if (cVar4 == '\0') {
      return 1;
    }
    return 0;
  }
  if (param_1 == 0x76) {
    FUN_0800741c(0x76,DAT_200065c8);
    iVar3 = FUN_0800739c(0x76);
    if (iVar3 == DAT_200065c8) {
      return 0;
    }
  }
  else {
    if (param_1 != 0x3c) {
      return 0;
    }
    FUN_080073a8(0x3c,&DAT_200003b1,0x14);
    FUN_0800360c(auStack_20,&DAT_200003b1,0x14);
    iVar3 = FUN_08003480(auStack_20,&DAT_200003b1,0x14);
    if (iVar3 == 0) {
      return 0;
    }
  }
  return 1;
}



/* ==== 08009f64 FUN_08009f64 ==== */

void FUN_08009f64(void)

{
  uint uVar1;
  
  FUN_0800a060();
  uVar1 = 0;
  do {
    (&DAT_200001bc)[uVar1] = 0;
    DAT_200001b8 = 0;
    DAT_200001c0 = 0;
    DAT_20000401 = 0;
    DAT_20000407 = 0;
    DAT_2000040d = 0;
    uVar1 = uVar1 + 1 & 0xff;
    DAT_20000413 = 0;
  } while (uVar1 < 2);
  FUN_080114f4(0,&DAT_20000400,0x20);
  return;
}



/* ==== 08009fa4 FUN_08009fa4 ==== */

void FUN_08009fa4(int param_1)

{
  (&DAT_20006c88)[param_1 * 8] = 0;
  (&DAT_20006c89)[param_1 * 8] = 0;
  return;
}



/* ==== 08009fb8 FUN_08009fb8 ==== */

void FUN_08009fb8(undefined4 param_1,undefined4 param_2)

{
  int extraout_r3;
  
  FUN_0800781e(param_2,&DAT_200003af,param_2,param_1);
  *(undefined1 *)(extraout_r3 + 7) = DAT_200003af;
  *(undefined1 *)(extraout_r3 + 8) = DAT_200003b0;
  return;
}



/* ==== 08009fd8 FUN_08009fd8 ==== */

void FUN_08009fd8(void)

{
  switchD_08009298::caseD_4a(3,7);
  return;
}



/* ==== 08009fe4 FUN_08009fe4 ==== */

void FUN_08009fe4(void)

{
  FUN_08009258(3,7);
  return;
}



/* ==== 08009ff0 FUN_08009ff0 ==== */

undefined4 FUN_08009ff0(void)

{
  uint uVar1;
  
  uVar1 = (DAT_2000041a & 0x3f) >> 4;
  if (uVar1 == 1) {
    return 500;
  }
  if (uVar1 == 2) {
    return 900;
  }
  if ((~(DAT_2000041a >> 4) & 3) == 0) {
    return 0x640;
  }
  return 400;
}



/* ==== 0800a024 FUN_0800a024 ==== */

void FUN_0800a024(void)

{
  FUN_08009284(3,8,0);
  return;
}



/* ==== 0800a032 FUN_0800a032 ==== */

void FUN_0800a032(void)

{
  FUN_08009284(3,8,4);
  switchD_08009298::caseD_4a(3,8);
  return;
}



/* ==== 0800a048 FUN_0800a048 ==== */

void FUN_0800a048(void)

{
  FUN_08009284(3,8,4);
  FUN_08009258(3,8);
  return;
}



/* ==== 0800a060 FUN_0800a060 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800a060(void)

{
  _DAT_40040052 = _DAT_40040052 & 0xffbf;
  _DAT_40040012 = _DAT_40040012 & 0xffbf;
  _DAT_40040054 = _DAT_40040054 & 0xfffc;
  _DAT_40040014 = _DAT_40040014 & 0xfffc;
  FUN_08009284(2,2,1);
  return;
}



/* ==== 0800a0a4 FUN_0800a0a4 ==== */

uint FUN_0800a0a4(uint param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  byte bVar3;
  
  uVar2 = 0;
  bVar3 = 0;
  do {
    FUN_08009258(2,0);
    if ((int)(param_1 << 0x18) < 0) {
      switchD_08009298::caseD_4a(2,1);
    }
    else {
      FUN_08009258(2,1);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08010f64(param_2);
    switchD_08009298::caseD_4a(2,0);
    uVar2 = (uVar2 & 0x7f) * 2;
    iVar1 = FUN_0800926c(2);
    if (iVar1 != 0) {
      uVar2 = uVar2 + 1;
    }
    FUN_08010f64(param_2);
    bVar3 = bVar3 + 1;
  } while (bVar3 < 8);
  return uVar2;
}



/* ==== 0800a104 vec-5_0800a104 ==== */

void vec_5_0800a104(void)

{
  return;
}



/* ==== 0800a2bc FUN_0800a2bc ==== */

void FUN_0800a2bc(void)

{
  DAT_20006a74 = 0xaa;
  DAT_20006a75 = 0x55;
  DAT_20006a76 = 0x71;
  DAT_20006a77 = 1;
  DAT_20006a78 = 0;
  DAT_20006a79 = 0;
  DAT_20006a7a = 0;
  DAT_20006a70 = 7;
  DAT_20006846 = 1;
  DAT_20006844 = 1000;
  DAT_20006848 = 0x71;
  FUN_080074e8(0,&DAT_20006a6c);
  return;
}



/* ==== 0800a300 FUN_0800a300 ==== */

void FUN_0800a300(void)

{
  short sVar1;
  int extraout_r1;
  
  DAT_2000683c = CONCAT13(DAT_08500bea,CONCAT12(DAT_08500be9,CONCAT11(DAT_08500be8,DAT_08500be7)));
  if (DAT_2000683c - 0x3001U < 0x15fff) {
    DAT_2000037c = FUN_08010b18(&DWORD_08003000);
    sVar1 = FUN_080036e0(DAT_2000683c,0x1c0);
    DAT_20006842 = sVar1 + (ushort)(extraout_r1 != 0);
    DAT_20006840 = 0;
  }
  else {
    DAT_2000683c = -1;
    DAT_2000037c = 0;
  }
  DAT_20006a74 = 0xaa;
  DAT_20006a75 = 0x55;
  DAT_20006a76 = 0x72;
  DAT_20006a77 = 1;
  DAT_20006a78 = 0;
  DAT_20006a79 = 6;
  DAT_20006a7a = (undefined1)((uint)DAT_2000683c >> 0x18);
  DAT_20006a7b = (undefined1)((uint)DAT_2000683c >> 0x10);
  DAT_20006a7c = (undefined1)((uint)DAT_2000683c >> 8);
  DAT_20006a7d = (undefined1)DAT_2000683c;
  DAT_20006a7e = (undefined1)((ushort)DAT_2000037c >> 8);
  DAT_20006a7f = (undefined1)DAT_2000037c;
  DAT_20006a70 = 0xd;
  DAT_20006846 = 1;
  DAT_20006844 = 3000;
  DAT_20006848 = 0x72;
  FUN_080074e8(0);
  return;
}



/* ==== 0800a3d4 FUN_0800a3d4 ==== */

void FUN_0800a3d4(void)

{
  uint uVar1;
  uint uVar2;
  int extraout_r1;
  undefined4 uVar3;
  int extraout_r1_00;
  uint uVar4;
  int iVar5;
  uint uVar6;
  
  uVar1 = (uint)DAT_20006840;
  uVar6 = (uint)DAT_20006842;
  if (uVar1 < uVar6) {
    iVar5 = 0x1c0;
    uVar4 = 0;
    FUN_080036e0(DAT_2000683c,0x1c0);
    uVar1 = uVar1 + 1;
    uVar2 = uVar1 & 0xffff;
    DAT_20006840 = (ushort)uVar1;
    DAT_20006846 = 1;
    DAT_20006844 = 2000;
    if (uVar2 < uVar6) {
      FUN_08014314(&DWORD_08003000 + (uVar2 - 1) * 0x70,0x1c0,&DAT_20006a7e);
      uVar4 = 0x1c4;
    }
    else if (uVar6 == uVar2) {
      if (extraout_r1 == 0) {
        uVar3 = 0;
      }
      else {
        uVar3 = 0x1c0;
      }
      FUN_08014314(&DWORD_08003000 + (uVar2 - 1) * 0x70,uVar3,&DAT_20006a7e);
      if (extraout_r1 == 0) {
        FUN_080036e0(DAT_2000683c,0x1c0);
        iVar5 = extraout_r1_00;
      }
      uVar4 = iVar5 + 4U & 0xffff;
    }
    iVar5 = (DAT_20006840 - 1) * 0x1c0;
    DAT_20006a74 = 0xaa;
    DAT_20006a75 = 0x55;
    DAT_20006a7a = (undefined1)((uint)iVar5 >> 0x18);
    DAT_20006a7b = (undefined1)((uint)iVar5 >> 0x10);
    DAT_20006a7c = (undefined1)((uint)iVar5 >> 8);
    DAT_20006a7d = (undefined1)iVar5;
    DAT_20006a76 = 0x73;
    DAT_20006a77 = 1;
    DAT_20006a78 = (undefined1)(uVar4 >> 8);
    DAT_20006a79 = (undefined1)uVar4;
    DAT_20006a70 = uVar4 + 7;
  }
  DAT_20006848 = DAT_20006a76;
  FUN_080074e8(0,&DAT_20006a6c);
  return;
}



/* ==== 0800a4c0 FUN_0800a4c0 ==== */

void FUN_0800a4c0(void)

{
  undefined4 uVar1;
  
  DAT_20006846 = 1;
  DAT_20006844 = 2000;
  DAT_20006a74 = 0xaa;
  DAT_20006a75 = 0x55;
  DAT_20006a76 = 0x74;
  DAT_20006a77 = 1;
  DAT_20006a78 = 0;
  DAT_20006a79 = 0;
  DAT_20006a70 = 7;
  DAT_20006848 = 0x74;
  DAT_2000034e = 0;
  uVar1 = FUN_0800b0e8(0x14,0x3c,0);
  FUN_0800b138(0x11,uVar1);
  uVar1 = FUN_0800b0e8(0x14,0x3c,0);
  FUN_0800b138(0xd,uVar1);
  uVar1 = FUN_0800b0e8(0x14,0x3c,0);
  FUN_0800b138(0x1a,uVar1);
  FUN_080074e8(0,&DAT_20006a6c);
  return;
}



/* ==== 0800a53c FUN_0800a53c ==== */

void FUN_0800a53c(void)

{
  uint uVar1;
  
  DAT_20006846 = 1;
  DAT_20006844 = 500;
  DAT_20006848 = 0x7e;
  DAT_20000384 = 0x7e;
  DAT_20000385 = 0x32;
  uVar1 = 0;
  do {
    FUN_0800cc0c((&DAT_20000384)[uVar1]);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x14);
  return;
}



/* ==== 0800a570 FUN_0800a570 ==== */

void FUN_0800a570(void)

{
  undefined4 in_r3;
  int iVar1;
  
  DAT_200065f3 = DAT_200065f3 + 1;
  if ((DAT_20006846 == '\0') && (DAT_2000035f = DAT_2000035f + 1, (DAT_2000035f & 1) == 0)) {
    DAT_2000035f = 0;
    DAT_200065f2 = 1;
    DAT_20000398 = DAT_200002df;
    DAT_20000399 = 0;
    DAT_2000039a = 0;
    DAT_2000039b = 0;
    DAT_2000039c = 0;
    DAT_2000039d = 0;
    DAT_2000039e = DAT_200002e0;
    s_C10000FD99_2000039f[0] = DAT_20000327;
    FUN_08006d90(2,200,&DAT_20000398,8,&DAT_20006868,&DAT_2000686c,in_r3);
    for (iVar1 = 0; iVar1 < DAT_20006868; iVar1 = iVar1 + 1) {
      FUN_0800cc0c((&DAT_2000686c)[iVar1]);
    }
    if (10 < DAT_200065f3) {
      if (((((DAT_200002dd & 0x15) == 0) && ((DAT_200002de & 0xf5) == 0)) && (-1 < (int)((uint)DAT_200002e1 << 0x1b))) &&
         ((int)((uint)DAT_200002e0 << 0x1e) < 0)) {
        DAT_200002e0 = DAT_200002e0 & 0xf5;
        DAT_2000029e = DAT_2000029e | 2;
      }
      DAT_200065f3 = 0;
      DAT_200065f2 = 4;
    }
  }
  return;
}



/* ==== 0800a650 FUN_0800a650 ==== */

void FUN_0800a650(void)

{
  FUN_08009fe4();
  FUN_0800af38(8);
  FUN_0800a048();
  FUN_0800af38(8);
  FUN_08009fd8();
  FUN_0800af38(8);
  FUN_08009fe4();
  FUN_0800af38(8);
  FUN_0800a024();
  FUN_0800af38(8);
  return;
}



/* ==== 0800a688 FUN_0800a688 ==== */

void FUN_0800a688(int param_1,ushort *param_2,undefined4 param_3,undefined1 *param_4)

{
  ushort uVar1;
  char cVar2;
  char cVar3;
  undefined1 uVar4;
  byte bVar5;
  int iVar6;
  int iVar7;
  undefined1 *puVar8;
  undefined1 *extraout_r3;
  int extraout_r3_00;
  uint uVar9;
  uint uVar10;
  
  iVar6 = param_1 * 0x7a;
  (&DAT_20006619)[iVar6] = 0;
  cVar3 = DAT_200001ec;
  cVar2 = (&DAT_20006619)[iVar6] + DAT_200001ec;
  (&DAT_20006619)[iVar6] = cVar2;
  FUN_0800781e(cVar2,&DAT_200003af,&DAT_200001ec,cVar3,param_4);
  uVar4 = DAT_200003af;
  puVar8 = &DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  iVar7 = uVar1 + 1;
  *param_2 = (ushort)iVar7;
  (&DAT_20006770)[uVar1] = bVar5;
  for (uVar9 = 0; uVar9 < (byte)(&DAT_20006619)[iVar6]; uVar9 = uVar9 + 1 & 0xff) {
    param_4 = &DAT_20006618 + uVar9 * 2 + iVar6;
    FUN_0800781e(*(ushort *)(param_4 + 2) >> 8,&DAT_200003af);
    uVar4 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar4;
    bVar5 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = bVar5;
    FUN_0800781e(param_4[2],&DAT_200003af);
    uVar4 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar4;
    bVar5 = DAT_200003b0;
    uVar1 = *param_2;
    iVar7 = uVar1 + 1;
    *param_2 = (ushort)iVar7;
    (&DAT_20006770)[uVar1] = bVar5;
    puVar8 = extraout_r3;
  }
  (&DAT_2000665a)[iVar6] = 8;
  FUN_0800781e(8,&DAT_200003af,iVar7,puVar8,param_4);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  uVar9 = uVar1 + 1;
  *param_2 = (ushort)uVar9;
  (&DAT_20006770)[uVar1] = bVar5;
  iVar7 = extraout_r3_00;
  for (uVar10 = 0; uVar10 < (byte)(&DAT_2000665a)[iVar6]; uVar10 = uVar10 + 1 & 0xff) {
    iVar7 = uVar10 * 2 + iVar6;
    param_4 = &DAT_20006618 + iVar7 + 0x40;
    FUN_0800781e(*(ushort *)(&DAT_20006618 + iVar7 + 0x44) >> 8,&DAT_200003af);
    uVar4 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar4;
    bVar5 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = bVar5;
    FUN_0800781e(param_4[4],&DAT_200003af);
    uVar4 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar4;
    bVar5 = DAT_200003b0;
    uVar9 = (uint)DAT_200003b0;
    uVar1 = *param_2;
    iVar7 = uVar1 + 1;
    *param_2 = (ushort)iVar7;
    (&DAT_20006770)[uVar1] = bVar5;
  }
  FUN_0800781e((ushort)(&DAT_20006670)[param_1 * 0x3d] >> 8,&DAT_200003af,uVar9,iVar7,param_4);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = bVar5;
  FUN_0800781e(*(undefined1 *)(&DAT_20006670 + param_1 * 0x3d),&DAT_200003af);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = bVar5;
  FUN_0800781e((ushort)(&DAT_20006672)[param_1 * 0x3d] >> 8,&DAT_200003af);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = bVar5;
  FUN_0800781e(*(undefined1 *)(&DAT_20006672 + param_1 * 0x3d),&DAT_200003af);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = bVar5;
  FUN_0800781e((ushort)(&DAT_20006674)[param_1 * 0x3d] >> 8,&DAT_200003af);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = bVar5;
  FUN_0800781e(*(undefined1 *)(&DAT_20006674 + param_1 * 0x3d),&DAT_200003af);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = bVar5;
  FUN_0800781e((&DAT_20006676)[iVar6],&DAT_200003af);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = bVar5;
  FUN_0800781e((ushort)(&DAT_20006678)[param_1 * 0x3d] >> 8,&DAT_200003af);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = bVar5;
  FUN_0800781e((char)(&DAT_20006678)[param_1 * 0x3d],&DAT_200003af);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = bVar5;
  FUN_0800781e((ushort)(&DAT_2000667a)[param_1 * 0x3d] >> 8,&DAT_200003af);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = bVar5;
  FUN_0800781e((char)(&DAT_2000667a)[param_1 * 0x3d],&DAT_200003af);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = bVar5;
  FUN_0800781e((ushort)(&DAT_2000667c)[param_1 * 0x3d] >> 8,&DAT_200003af);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = bVar5;
  FUN_0800781e((char)(&DAT_2000667c)[param_1 * 0x3d],&DAT_200003af);
  uVar4 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar4;
  bVar5 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = bVar5;
  return;
}



/* ==== 0800a940 FUN_0800a940 ==== */

void FUN_0800a940(void)

{
  FUN_08009fe4();
  FUN_0800af38(8);
  FUN_0800a032();
  FUN_0800af38(8);
  FUN_08009fd8();
  FUN_0800af38(8);
  FUN_08009fe4();
  FUN_0800af38(8);
  FUN_0800a048();
  FUN_0800af38(8);
  return;
}



/* ==== 0800a978 FUN_0800a978 ==== */

void FUN_0800a978(int param_1,ushort *param_2)

{
  ushort uVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  uint uVar7;
  undefined1 uVar8;
  char cVar9;
  
  iVar3 = param_1 * 0x7a;
  (&DAT_20006619)[iVar3] = 0;
  cVar9 = (&DAT_20006619)[iVar3] + DAT_200001ec;
  (&DAT_20006619)[iVar3] = cVar9;
  FUN_0800781e(cVar9,&DAT_200003af);
  uVar8 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  uVar8 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  for (uVar4 = 0; uVar4 < (byte)(&DAT_20006619)[iVar3]; uVar4 = uVar4 + 1 & 0xff) {
    uVar1 = *(ushort *)(&DAT_20006618 + uVar4 * 2 + iVar3 + 2);
    if ((DAT_20006692 < uVar1) && ((DAT_200002a4 & 1) == 0)) {
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006770)[uVar1] = 0x30;
      uVar8 = 0x32;
LAB_0800a9f8:
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006770)[uVar1] = uVar8;
    }
    else {
      if ((uVar1 < DAT_20006694) && (-1 < (int)((uint)DAT_200002a4 << 0x1e))) {
        uVar1 = *param_2;
        *param_2 = uVar1 + 1;
        (&DAT_20006770)[uVar1] = 0x30;
        uVar8 = 0x31;
        goto LAB_0800a9f8;
      }
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006770)[uVar1] = 0x30;
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006770)[uVar1] = 0x30;
    }
  }
  FUN_0800781e((&DAT_2000665a)[iVar3],&DAT_200003af);
  uVar8 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  uVar8 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  for (uVar4 = 0; (int)uVar4 < (int)((byte)(&DAT_2000665a)[iVar3] - 2); uVar4 = uVar4 + 1 & 0xff) {
    if (DAT_200001cc == '\x01') {
      if ((1 << uVar4 & (uint)DAT_200002a5) != 0) goto LAB_0800aa70;
      uVar7 = (uint)*(ushort *)(&DAT_20006618 + uVar4 * 2 + iVar3 + 0x44);
      if ((uVar7 <= DAT_2000669e) || ((int)((uint)DAT_200002a4 << 0x19) < 0)) {
        sVar2 = DAT_200066a2;
        goto LAB_0800ab28;
      }
LAB_0800aaa8:
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006770)[uVar1] = 0x30;
      uVar8 = 0x32;
LAB_0800aad4:
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006770)[uVar1] = uVar8;
    }
    else {
      if ((1 << uVar4 & (uint)DAT_200002a5) == 0) {
        uVar7 = (uint)*(ushort *)(&DAT_20006618 + uVar4 * 2 + iVar3 + 0x44);
        if ((DAT_200066a0 < uVar7) && (-1 < (int)((uint)DAT_200002a4 << 0x19))) goto LAB_0800aaa8;
        sVar2 = DAT_200066a4;
LAB_0800ab28:
        if (((int)uVar7 < (int)sVar2) && (-1 < (int)((uint)DAT_200002a4 << 0x18))) {
          uVar1 = *param_2;
          *param_2 = uVar1 + 1;
          (&DAT_20006770)[uVar1] = 0x30;
          uVar8 = 0x31;
        }
        else {
          uVar1 = *param_2;
          uVar8 = 0x30;
          *param_2 = uVar1 + 1;
          (&DAT_20006770)[uVar1] = 0x30;
        }
        goto LAB_0800aad4;
      }
LAB_0800aa70:
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006770)[uVar1] = 0x30;
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006770)[uVar1] = 0x46;
    }
  }
  if (DAT_200066a6 < *(ushort *)(&DAT_20006618 + (uint)(byte)(&DAT_2000665a)[iVar3] * 2 + iVar3 + 0x40)) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x30;
    uVar8 = 0x32;
  }
  else {
    uVar1 = *param_2;
    uVar8 = 0x30;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x30;
  }
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  uVar4 = (uint)*(ushort *)(&DAT_20006618 + (uint)(byte)(&DAT_2000665a)[iVar3] * 2 + iVar3 + 0x42);
  if ((int)DAT_200066a8 < (int)uVar4) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x30;
    uVar8 = 0x32;
LAB_0800ab7e:
    uVar4 = (uint)*param_2;
    *param_2 = *param_2 + 1;
    (&DAT_20006770)[uVar4] = uVar8;
  }
  else {
    if ((int)uVar4 < (int)DAT_200066aa) {
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006770)[uVar1] = 0x30;
      uVar8 = 0x31;
      goto LAB_0800ab7e;
    }
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x30;
    uVar4 = (uint)*param_2;
    *param_2 = *param_2 + 1;
    (&DAT_20006770)[uVar4] = 0x30;
  }
  cVar9 = 0xfffffffe < uVar4;
  uVar5 = FUN_08004698((uint)DAT_2000669a * 100);
  uVar6 = FUN_08004688((int)(short)(&DAT_20006670)[param_1 * 0x3d]);
  FUN_08014720(uVar6,uVar5);
  if ((cVar9 == '\0') && (-1 < (int)((uint)DAT_200002a4 << 0x1b))) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x30;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x32;
  }
  else {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x30;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x30;
  }
  if ((DAT_20006696 < (ushort)(&DAT_20006672)[param_1 * 0x3d]) && (-1 < (int)((uint)DAT_200002a4 << 0x1d))) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x30;
    uVar8 = 0x32;
  }
  else {
    if ((DAT_20006698 <= (ushort)(&DAT_20006672)[param_1 * 0x3d]) || ((int)((uint)DAT_200002a4 << 0x1c) < 0)) {
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006770)[uVar1] = 0x30;
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006770)[uVar1] = 0x30;
      goto LAB_0800ac3e;
    }
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x30;
    uVar8 = 0x31;
  }
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
LAB_0800ac3e:
  if (((int)(short)(&DAT_20006670)[param_1 * 0x3d] < DAT_2000669c * 100) && (-1 < (int)((uint)DAT_200002a4 << 0x1a))) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x30;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x32;
  }
  else {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x30;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = 0x30;
  }
  iVar3 = param_1 * 0x7a;
  if (DAT_200065b8 == '\x01') {
    FUN_0800781e(DAT_200065d4,&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    FUN_0800781e(DAT_200065d5,&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    FUN_0800781e(DAT_200065d6,&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    FUN_0800781e(DAT_200065da,&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    FUN_0800781e(DAT_200065d7,&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
  }
  else {
    FUN_0800781e((&DAT_2000667e)[iVar3],&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    FUN_0800781e((&DAT_2000667f)[iVar3],&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    FUN_0800781e((&DAT_20006680)[iVar3],&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    FUN_0800781e((&DAT_20006681)[iVar3],&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    FUN_0800781e((&DAT_20006682)[iVar3],&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
  }
  (&DAT_20006770)[uVar1] = uVar8;
  FUN_0800781e((char)(&DAT_20006686)[param_1 * 0x3d],&DAT_200003af);
  uVar8 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  uVar8 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  FUN_0800781e((ushort)(&DAT_20006686)[param_1 * 0x3d] >> 8,&DAT_200003af);
  uVar8 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  uVar8 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  if (DAT_200065b8 == '\x01') {
    FUN_0800781e(DAT_200065d8,&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200065d9;
  }
  else {
    FUN_0800781e((&DAT_20006683)[iVar3],&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = (&DAT_20006684)[iVar3];
  }
  FUN_0800781e(uVar8,&DAT_200003af);
  uVar8 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  uVar8 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  FUN_0800781e(1,&DAT_200003af);
  uVar8 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  uVar8 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  FUN_0800781e((&DAT_2000668a)[iVar3],&DAT_200003af);
  uVar8 = DAT_200003af;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  uVar8 = DAT_200003b0;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006770)[uVar1] = uVar8;
  if (0x10 < (byte)(&DAT_2000668a)[iVar3]) {
    FUN_0800781e((&DAT_2000668a)[iVar3] - 0x10,&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    FUN_0800781e((char)(&DAT_20006688)[param_1 * 0x3d],&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    FUN_0800781e((ushort)(&DAT_20006688)[param_1 * 0x3d] >> 8,&DAT_200003af);
    uVar8 = DAT_200003af;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
    uVar8 = DAT_200003b0;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006770)[uVar1] = uVar8;
  }
  return;
}



/* ==== 0800af38 FUN_0800af38 ==== */

void FUN_0800af38(int param_1)

{
  int extraout_r2;
  
  param_1 = param_1 + -2;
  while (0 < param_1) {
    thunk_FUN_08006efe(1);
    param_1 = extraout_r2 + -1;
  }
  return;
}



/* ==== 0800af4c FUN_0800af4c ==== */

void FUN_0800af4c(int param_1)

{
  uint uVar1;
  
  if (param_1 == 0) {
    FUN_08009284(1,5,0);
    FUN_08007e58(0x80,1);
    uVar1 = DAT_e000e424;
    DAT_e000e424 = uVar1 & 0xffffff00 | 0x40;
    FUN_080080d0(0x80);
    return;
  }
  if (param_1 == 1) {
    FUN_08008156(0x80);
    FUN_08009284(1,5);
  }
  return;
}



/* ==== 0800af94 FUN_0800af94 ==== */

undefined4 FUN_0800af94(int param_1,int param_2)

{
  int iVar1;
  
  if (param_1 - 1000U < 9) {
    iVar1 = param_1 * 0x14;
    if ((param_2 <= *(int *)(&LAB_0800fa68 + iVar1) + *(int *)(iVar1 + 0x800fa70)) &&
       (*(int *)(&LAB_0800fa6c + iVar1) - *(int *)(iVar1 + 0x800fa70) <= param_2)) {
      *(int *)(&DAT_200060b4 + param_1 * 4) = param_2;
      return 1;
    }
  }
  return 0;
}



/* ==== 0800afe4 FUN_0800afe4 ==== */

void FUN_0800afe4(int param_1)

{
  if (param_1 == 0) {
    FUN_08009284(2,5,0);
    FUN_08007e58(1,2);
    FUN_080080d0(1);
    return;
  }
  if (param_1 == 1) {
    FUN_08008156();
    FUN_08009284(2,5,0);
  }
  return;
}



/* ==== 0800b018 FUN_0800b018 ==== */

void FUN_0800b018(int param_1)

{
  if (param_1 == 0) {
    FUN_08009284(2,10,1);
    FUN_08007e58(2,1);
    FUN_080080d0(2);
    FUN_08009284(7,2,6);
    FUN_08007e58(0x40,2);
    FUN_080080d0(0x40);
    return;
  }
  if (param_1 == 1) {
    FUN_08008156(2);
    FUN_08009284(2,10,4);
    switchD_08009298::caseD_4a(2,10);
    FUN_08008156(0x40);
    FUN_08009284(7,2,4);
    FUN_08009258(7,2);
  }
  return;
}



/* ==== 0800b088 FUN_0800b088 ==== */

void FUN_0800b088(int param_1)

{
  undefined4 *puVar1;
  
  if (param_1 < 0x800000) {
    puVar1 = &DAT_20000350;
  }
  else {
    puVar1 = &DAT_20000354;
  }
  DAT_20000304 = FUN_08014670(param_1,*puVar1);
  if (((int)DAT_20000304 < 0x42480000) && (DAT_20000304 < 0xc2480000)) {
    DAT_20000304 = 0;
  }
  return;
}



/* ==== 0800b0c8 FUN_0800b0c8 ==== */

undefined4 FUN_0800b0c8(undefined4 param_1)

{
  if ((DAT_20000204 == DAT_20000200) || (DAT_20000200 != 0)) {
    return 0;
  }
  DAT_20000200 = param_1;
  DAT_20000204 = param_1;
  return 1;
}



/* ==== 0800b0e8 FUN_0800b0e8 ==== */

undefined4 FUN_0800b0e8(undefined4 param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  
  if (param_2 == 0) {
    if (param_3 == 0) {
      return 0;
    }
  }
  else {
    param_3 = param_2 * 1000;
  }
  uVar1 = FUN_080036e0(param_3,param_1);
  return uVar1;
}



/* ==== 0800b10c FUN_0800b10c ==== */

void FUN_0800b10c(void)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    (&DAT_200001bc)[uVar1] = 0xffff;
    DAT_200001b8 = 0xffffff;
    uVar1 = uVar1 + 1 & 0xff;
    DAT_200001c0 = 0xffffff;
  } while (uVar1 < 2);
  return;
}



/* ==== 0800b138 FUN_0800b138 ==== */

void FUN_0800b138(int param_1,undefined4 param_2)

{
  param_1 = param_1 * 8;
  (&DAT_20006c89)[param_1] = 0;
  *(undefined4 *)(&DAT_20006c8c + param_1) = param_2;
  (&DAT_20006c88)[param_1] = 1;
  return;
}



/* ==== 0800b150 FUN_0800b150 ==== */

void FUN_0800b150(int param_1)

{
  if (param_1 == 0) {
    FUN_08009284(1,4);
    FUN_080075fc(0);
    return;
  }
  if (param_1 == 1) {
    FUN_08009284(1,4,6);
    DAT_20000068 = 0;
  }
  return;
}



/* ==== 0800b180 FUN_0800b180 ==== */

longlong FUN_0800b180(int param_1,uint param_2,undefined4 param_3)

{
  undefined1 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int extraout_r1;
  uint uVar8;
  undefined4 local_20;
  undefined4 local_1c;
  int local_18;
  
  local_18 = 0;
  local_20 = param_2;
  local_1c = param_3;
  uVar2 = FUN_08012018();
  if (param_1 != 0) {
    if (param_1 != 1) {
      if (param_1 == 3) {
        DAT_2000033a = 0;
        uVar3 = FUN_0800b0e8(0x14,0,1);
        FUN_0800b138(0x14,uVar3);
        uVar3 = FUN_0800b0e8(0x14,0x3c,0);
        FUN_0800b138(0xd,uVar3);
        uVar3 = FUN_0800b0e8(0x14,0x3c,0);
        FUN_0800b138(0x1a,uVar3);
        uVar3 = FUN_0800b0e8(0x14,0x3c,0);
        FUN_0800b138(0x11,uVar3);
        DAT_2000034e = DAT_2000034e & 0xfb | 2;
        goto LAB_0800b450;
      }
      if (param_1 != 4) goto LAB_0800b450;
      DAT_2000033a = 0;
      DAT_20000334 = '\x01';
      DAT_2000034e = DAT_2000034e | 0x20;
      uVar3 = FUN_0800b0e8(0x14,0,1);
      FUN_0800b138(0xd,uVar3);
      uVar3 = FUN_0800b0e8(0x14,0,1);
      FUN_0800b138(0x1a,uVar3);
      uVar3 = FUN_0800b0e8(0x14,0,5);
      uVar4 = 0x11;
LAB_0800b3ee:
      FUN_0800b138(uVar4,uVar3);
      goto LAB_0800b450;
    }
    uVar3 = 0;
    if (DAT_20000334 == '\0') goto LAB_0800b3cc;
    if ((((int)uVar2 < 0x42c80000) && (uVar2 < 0xc2c80000)) && ((DAT_20006d11 != '\0' || ((DAT_20006cf1 != '\0' && (DAT_20006d59 != '\0')))))) {
      FUN_08009fa4(0x11);
      return CONCAT44(local_20,4);
    }
    if ((DAT_20006d10 == '\0') || (((int)uVar2 < 0x43480001 && (uVar2 < 0xc3fa0001)))) goto LAB_0800b450;
    uVar3 = 0x11;
LAB_0800b44c:
    FUN_08009fa4(uVar3);
LAB_0800b450:
    return (ulonglong)local_20 << 0x20;
  }
  DAT_2000033a = 0;
  uVar5 = FUN_0800b180(1);
  uVar8 = (uint)DAT_2000034e;
  DAT_2000034e = (byte)(uVar5 | uVar8);
  if ((((DAT_20006cf1 == '\0') || (DAT_20006d59 == '\0')) || (0x4347ffff < (int)uVar2)) && (-1 < (int)((uVar5 | uVar8) << 0x1d))) {
    if ((0xc3fa0000 < uVar2) || (0x43fa0000 < (int)uVar2)) {
      DAT_2000033c = DAT_2000033c + 1;
      FUN_080036e0(DAT_2000033c,0x32);
      if (extraout_r1 == 0) {
        FUN_08009a00(0x60);
        uVar1 = FUN_08006e7c();
        DAT_200065f4 = CONCAT31(DAT_200065f4._1_3_,uVar1);
        FUN_08009a00(0x50);
        uVar1 = FUN_08006e7c();
        DAT_200065f4._0_2_ = CONCAT11(uVar1,(undefined1)DAT_200065f4);
        FUN_08009a00(0x40);
        uVar1 = FUN_08006e7c();
        DAT_200065f4._0_3_ = CONCAT12(uVar1,(undefined2)DAT_200065f4);
        FUN_08009a00(0x20);
        uVar1 = FUN_08006e7c();
        DAT_200065f4 = CONCAT13(uVar1,(undefined3)DAT_200065f4);
        FUN_08009a00(0x10);
        uVar1 = FUN_08006e7c();
        DAT_200065f8 = CONCAT31(DAT_200065f8._1_3_,uVar1);
        FUN_08009a00(0);
        uVar1 = FUN_08006e7c();
        DAT_200065f8._0_2_ = CONCAT11(uVar1,(undefined1)DAT_200065f8);
        FUN_0800360c(0x200065fa,&DAT_200065f4,6);
        FUN_0800360c(&local_20,0x200065fa,6);
        iVar6 = FUN_0801287c(local_20,local_1c);
        DAT_20006600 = iVar6 + 0x1518;
      }
    }
LAB_0800b384:
    if (((0x42c7ffff < (int)uVar2) || (DAT_2000033e = DAT_2000033e + 1, DAT_2000033e < 0x33)) || (DAT_20000358 < DAT_200002e6)) {
      if (DAT_200002e6 <= DAT_20000358) goto LAB_0800b450;
      DAT_2000033e = 0;
      DAT_20000338 = 0;
      uVar3 = 0x15;
      goto LAB_0800b44c;
    }
    DAT_2000033e = 0;
    if ((DAT_20006d31 != '\0') && (DAT_20000338 == 1)) goto LAB_0800b2ee;
    FUN_08007658(0x3eb,&local_18);
    if ((0xc2c80000 < uVar2) && (local_18 == 0)) {
      if (DAT_20000338 != 0) goto LAB_0800b450;
      DAT_20000338 = 1;
      uVar3 = FUN_0800b0e8(0x14,DAT_2000035a * 0x3c,0);
      uVar4 = 0x15;
      goto LAB_0800b3ee;
    }
  }
  else {
    FUN_08009a00(0x60);
    uVar1 = FUN_08006e7c();
    local_20 = CONCAT31(local_20._1_3_,uVar1);
    FUN_08009a00(0x50);
    uVar1 = FUN_08006e7c();
    local_20._0_2_ = CONCAT11(uVar1,(undefined1)local_20);
    FUN_08009a00(0x40);
    uVar1 = FUN_08006e7c();
    local_20._0_3_ = CONCAT12(uVar1,(undefined2)local_20);
    FUN_08009a00(0x20);
    uVar1 = FUN_08006e7c();
    local_20 = CONCAT13(uVar1,(undefined3)local_20);
    FUN_08009a00(0x10);
    uVar1 = FUN_08006e7c();
    local_1c = CONCAT31(local_1c._1_3_,uVar1);
    FUN_08009a00(0);
    uVar1 = FUN_08006e7c();
    local_1c._0_2_ = CONCAT11(uVar1,(undefined1)local_1c);
    iVar6 = FUN_0801287c(local_20,local_1c);
    iVar7 = FUN_0801287c(DAT_200065f4,DAT_200065f8);
    DAT_2000660c = iVar6 - iVar7;
    if (DAT_2000660c < 1) {
      DAT_2000660c = 0;
    }
    if (DAT_2000660c < 0x69781) goto LAB_0800b384;
LAB_0800b2ee:
    FUN_08009fa4(0x15);
  }
  uVar3 = 2;
LAB_0800b3cc:
  return CONCAT44(local_20,uVar3);
}



/* ==== 0800b490 FUN_0800b490 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800b490(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  bool bVar4;
  undefined4 uStack_18;
  
  uStack_18 = param_4;
  FUN_08004b74();
  FUN_08004b64();
  if (DAT_20000340 < DAT_200065c0) {
    DAT_20000340 = DAT_200065c0;
    uVar2 = FUN_08004698(DAT_200065c0);
    FUN_080073f0(0x6e,uVar2);
  }
  FUN_08010100();
  FUN_08009f64();
  bVar4 = param_1 == 0;
LAB_0800b4ca:
  if (!bVar4) goto code_r0x0800b4cc;
  FUN_08009fa4(0x11);
  disableIRQinterrupts();
  DAT_200002df = DAT_200002df & 0xfc;
  FUN_08011578(1,0);
  iVar3 = 0;
  do {
    FUN_080118b8(&uStack_18);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 5);
  DAT_200003fb = 1;
  DAT_20000400 = DAT_20000400 & 0xaf;
  FUN_08011738(0x12,0);
  FUN_080117d0(0x16,1);
  FUN_08011b94();
  FUN_0800b150(1);
  FUN_0800ce3c();
  FUN_080075fc(0);
  FUN_0800b018(0);
  FUN_0800afe4(0);
  FUN_0800af4c(0);
  goto LAB_0800b576;
code_r0x0800b4cc:
  bVar4 = param_1 == 1;
  if (!bVar4) goto code_r0x0800b4d0;
  goto LAB_0800b4ca;
code_r0x0800b4d0:
  if (param_1 == 2) {
    disableIRQinterrupts();
    DAT_200002df = DAT_200002df & 0xf9;
    FUN_080112cc(2);
    FUN_08011578(1,0);
    DAT_200003fb = 2;
    FUN_080117d0(0x15,1);
    DAT_20007043 = 1;
    FUN_08010e44();
    FUN_0800b150(1);
    FUN_080075fc(0);
    FUN_0800b018(0);
    FUN_0800afe4(0);
    FUN_0800af4c(0);
    FUN_0800ce3c();
  }
  else {
    if (param_1 != 3) goto LAB_0800b580;
    disableIRQinterrupts();
    DAT_200002df = DAT_200002df & 0xf9;
    FUN_080112cc(2);
    FUN_08011578(1,0);
    DAT_200003fb = 2;
    FUN_080117d0(0x15,1);
    DAT_20007043 = 1;
    FUN_08010e44();
    FUN_0800b150(1);
    FUN_0800ce3c();
    FUN_0800b018(1);
    FUN_0800af4c(1);
    FUN_080075fc(1);
    FUN_0800afe4(0);
  }
LAB_0800b576:
  FUN_08009284(1,0,6);
LAB_0800b580:
  DAT_20000060 = 0;
  DAT_20000064 = 0xfffffffc;
  DAT_20000078 = 0xfffffffc;
  DAT_2000007c = 0;
  DAT_20000068 = 0;
  enableIRQinterrupts();
  FUN_08008348();
  uVar1 = DAT_e000e010;
  DAT_e000e010 = uVar1 & 0xfffffffe;
  FUN_0800c5a8(1);
  FUN_0800c5a8(2);
  FUN_08009284(2,3);
  FUN_08009284(2,4,3);
  FUN_08009284(3,0xb,4);
  switchD_08009298::caseD_4a(3,10);
  switchD_08009298::caseD_4a(3,0xb);
  FUN_08009284(3,9,4);
  FUN_08009258(3,9);
  FUN_08009284(3,7,4);
  FUN_08009258(3,7);
  FUN_08009284(3,8,4);
  FUN_08009258(3,8);
  FUN_08009284(2,2,4);
  switchD_08009298::caseD_4a(2);
  FUN_08009284(2,1,3);
  FUN_08009284(1,6,3);
  _DAT_40040004 = _DAT_40040004 & 0xfcff;
  DAT_20000254 = 6;
  DAT_20000255 = 0xb;
  FUN_08009284(3,7,6);
  FUN_08009284(0,0xf,6);
  FUN_08009284(0,10);
  FUN_08009284(2,0xb,6);
  FUN_08009258(2,6);
  FUN_08004b64();
  FUN_08009284(0,0,6);
  FUN_08009284(0,1,6);
  FUN_08009284(0,2,6);
  return;
}



/* ==== 0800bf90 FUN_0800bf90 ==== */

void FUN_0800bf90(void)

{
  FUN_0800a048();
  FUN_0800af38(8);
  FUN_08009fd8();
  FUN_0800af38(8);
  FUN_0800a032();
  FUN_0800af38(8);
  return;
}



/* ==== 0800bfb4 FUN_0800bfb4 ==== */

char FUN_0800bfb4(void)

{
  int iVar1;
  
  iVar1 = FUN_0800926c(0,3);
  if (iVar1 == 0) {
    DAT_20006c84 = 1;
  }
  DAT_200003ac = FUN_08008738();
  if (DAT_200003ac == '\x02') {
    DAT_200003ad = 0;
    DAT_2000034e = 0;
    DAT_200003ab = '\x01';
  }
  else if (DAT_200003ac == '\0') {
    DAT_200003ad = 0;
    DAT_2000034e = 0;
  }
  else if (DAT_200003ac == '\x01') {
    DAT_200003ad = 0;
    if (DAT_200003ab == '\x01') {
      FUN_0800b138(0x10,1);
    }
    else {
      DAT_2000034e = 0;
      FUN_08009fa4(0x10);
      DAT_200003ab = '\0';
    }
  }
  return DAT_200003ac;
}



/* ==== 0800c020 FUN_0800c020 ==== */

undefined4 FUN_0800c020(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined2 local_148;
  undefined2 local_146;
  undefined2 local_144;
  undefined2 local_142;
  undefined2 local_140;
  undefined2 local_13e;
  undefined2 local_13c;
  undefined2 local_13a;
  undefined2 local_138;
  undefined2 local_136;
  undefined2 local_134;
  undefined2 local_132;
  undefined2 local_130;
  undefined2 local_12e;
  undefined2 local_12c;
  undefined2 local_12a;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined2 local_118;
  undefined2 local_116;
  undefined2 local_114;
  undefined2 local_112;
  undefined2 local_110;
  undefined2 uStack_e4;
  undefined2 uStack_e2;
  undefined2 uStack_e0;
  undefined2 uStack_de;
  undefined2 uStack_dc;
  undefined2 uStack_da;
  uint local_d8;
  undefined2 uStack_d4;
  undefined2 uStack_d2;
  undefined1 uStack_cd;
  undefined2 uStack_cc;
  undefined4 local_c8 [32];
  undefined1 auStack_48 [52];
  
  while( true ) {
    DAT_200001d1 = DAT_200001d1 + 1;
    if (3 < DAT_200001d1) break;
    iVar1 = FUN_0800739c(0);
    if (iVar1 == 0x9878) break;
    FUN_08010f64(500);
    FUN_080032d4(local_c8,&DAT_0800c1fc,"goto0x9875");
    FUN_0800cd8c(local_c8,0x32);
  }
  thunk_FUN_08009a52(0x8500200,0x85002c0,&local_148);
  iVar1 = FUN_0800739c(0);
  if (iVar1 != 0x9878) {
    DAT_200001d1 = 1;
    FUN_08010244();
    local_148 = 0x9878;
    local_146 = 0;
    local_144 = 1;
    local_142 = 700;
    local_140 = 1000;
    local_13e = DAT_200001d6;
    local_13c = 1000;
    local_13a = 0;
    local_138 = 0;
    local_136 = 0;
    local_134 = 0;
    local_132 = 0x60;
    local_130 = 0xce4;
    local_12e = 0xce4;
    local_12c = 0xce4;
    local_12a = 0;
    local_124 = 0x3f800000;
    local_120 = 0x3f800000;
    local_11c = 0;
    local_118 = 0x14;
    local_116 = 0;
    local_114 = 0;
    local_112 = 0x10;
    local_110 = 0;
    FUN_08010244();
    uVar3 = 0x3c;
    do {
      uVar2 = uVar3 + 1 & 0xffff;
      *(undefined1 *)(uVar3 + 0x20000375) = *(undefined1 *)((int)local_c8 + (uVar3 - 0x80));
      uVar3 = uVar2;
    } while (uVar2 < 0x50);
    uStack_e4 = 0;
    uStack_e2 = 0;
    uStack_e0 = 0;
    uStack_de = 0;
    uStack_dc = 0;
    uStack_da = 0;
    local_d8 = DAT_200065c0;
    DAT_200065c4 = 0x203d;
    FUN_08010244();
    local_d8 = local_d8 & 0xffff;
    uStack_d4 = 0;
    if (DAT_200065cd != -0x45) {
      DAT_200065c8 = 0;
      DAT_200065ca = 0;
      DAT_200065cb = 0;
      DAT_200065cc = 0;
      DAT_200065cd = -0x45;
      uVar3 = 0x76;
      uStack_d2 = 0;
      do {
        *(undefined1 *)((int)local_c8 + (uVar3 - 0x80)) = 0;
        uVar3 = uVar3 + 1 & 0xffff;
      } while (uVar3 < 0x7b);
      uStack_cd = 0xbb;
    }
    uStack_cc = 10;
    DAT_20006610 = 300;
    local_c8[0] = CONCAT22(local_c8[0]._2_2_,300);
    FUN_08010244();
    FUN_08014338(0x8500200,0xc0,&local_148);
    thunk_FUN_08009a52(0x8500200,0x85002c0,local_c8);
    iVar1 = FUN_08003480(&local_148,local_c8,0xc0);
    if (iVar1 == 0) {
      uVar4 = FUN_0800739c(0);
      FUN_080032d4(auStack_48,"flash_write ok %x %d ",0x8500200,uVar4);
    }
    else {
      FUN_08007478(0x8500200,0x8500400);
      FUN_08014338(0x8500200,0xc0,&local_148);
      FUN_080032d4(auStack_48,&DAT_0800c224,"Rease+write  ");
    }
    FUN_0800cd8c(auStack_48,0x32);
    if (3 < DAT_200001d1) {
      DataSynchronizationBarrier(0xf);
      DAT_e000ed0c = 0x5fa0004;
      DataSynchronizationBarrier(0xf);
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
  }
  local_c8[0] = 0;
  FUN_08014338(0x8500bf1,1,local_c8);
  return 0;
}



/* ==== 0800c250 vec-1_0800c250 ==== */

void vec_1_0800c250(void)

{
  int iVar1;
  
  DAT_20000260 = DAT_20000260 + 1;
  FUN_08007768();
  DAT_2000003c = DAT_2000003c + 1;
  if (5 < DAT_2000003c) {
    DAT_2000003c = 0;
    FUN_0800ced4();
    FUN_0800cf18();
  }
  FUN_08004be4();
  FUN_080064dc();
  FUN_080086fc();
  iVar1 = FUN_08013ecc();
  if (iVar1 != 1) {
    FUN_080139c8();
  }
  return;
}



/* ==== 0800c298 FUN_0800c298 ==== */

void FUN_0800c298(void)

{
  DAT_20000458 = FUN_08005adc();
  return;
}



/* ==== 0800c2a8 FUN_0800c2a8 ==== */

void FUN_0800c2a8(void)

{
  DAT_20000458 = FUN_08005adc();
  DAT_40020425 = 0x80;
  DAT_e000e280 = 0xffffffff;
  DAT_e000e100 = 0xffffffff;
  DAT_e000e400 = 0xc0c0c0c0;
  DAT_e000e404 = 0xc0c0c0c0;
  DAT_e000e408 = 0xc0c0c0c0;
  DAT_e000e40c = 0xc0c0c0c0;
  DAT_e000e410 = 0xc0c0c0c0;
  DAT_e000e414 = 0xc0c0c0c0;
  DAT_e000e418 = 0xc0c0c0c0;
  DAT_e000e41c = 0xc0c0c0c0;
  DAT_40021001 = 0xac;
  return;
}



/* ==== 0800c2fc FUN_0800c2fc ==== */

void FUN_0800c2fc(void)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 auStack_60 [5];
  byte local_5b;
  byte local_5a;
  undefined1 auStack_4b [5];
  byte local_46;
  byte local_45;
  undefined1 *local_34 [6];
  undefined1 *local_1c;
  
  local_34[0] = auStack_60;
  uVar5 = 0;
  local_1c = auStack_4b;
  DAT_200002dd = '\0';
  DAT_200002de = '\0';
  DAT_200002df = 0;
  DAT_200002e0 = 0;
  DAT_200002e1 = 0;
  DAT_200002a4 = 0;
  DAT_20000331 = 0;
  DAT_200002e2 = 0;
  DAT_200002e3 = 0;
  FUN_0800c020();
  FUN_08009a98(0);
  FUN_08010244();
  FUN_08009f64();
  FUN_08005178();
  FUN_08007348(0x3c,local_34[0],0x14);
  iVar3 = FUN_0800356c(local_34[0],"KSC02",5);
  if (((iVar3 != 0) || (0x19 < local_5b - 0x41)) || (0x19 < local_5a - 0x41)) {
    FUN_0800321c(local_34,"KSC02AV0222408***",0x18);
    iVar3 = FUN_0800356c(local_1c,"KSC02",5);
    if (((iVar3 != 0) || (0x19 < local_46 - 0x41)) || (0x19 < local_45 - 0x41)) {
      do {
        (&DAT_200003c6)[uVar5] = *(undefined1 *)((int)local_34 + uVar5);
        uVar5 = uVar5 + 1 & 0xff;
      } while (uVar5 < 0x14);
    }
    uVar5 = 0;
    do {
      (&DAT_200003b1)[uVar5] = *(undefined1 *)((int)local_34 + uVar5);
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 0x14);
    FUN_08010244();
    FUN_080073a8(0x3c,&DAT_200003b1,0x14);
    FUN_0800840c();
    FUN_08010244();
    FUN_0800741c(0xc0,0);
    FUN_0800741c(0x30,0);
    FUN_0800741c(0x3a,0);
    FUN_08010244();
    DAT_200002a4 = 0;
    DAT_20000331 = 0;
    FUN_08005178();
    FUN_08010244();
    FUN_08010464(0);
  }
  FUN_08010244();
  FUN_08005178();
  iVar3 = switchD_08009298::caseD_d6();
  iVar4 = FUN_080095ac();
  if ((iVar4 + iVar3 + uVar5 & 0xff) != 0) {
    FUN_0800741c(0xc0,0);
    FUN_0800741c(0x30,0);
    FUN_0800741c(0x3a,0);
    DAT_200002a4 = 0;
    DAT_20000331 = 0;
    FUN_08010464(0);
  }
  FUN_08010464(0);
  FUN_08010244();
  FUN_0800978c(0);
  FUN_080083a4();
  FUN_0800840c();
  FUN_08007680(&DAT_200065c6);
  switchD_08009298::caseD_7c(0);
  FUN_08010244();
  FUN_08009778();
  bVar1 = DAT_200002df & 0xfe;
  if (((DAT_200002dd == '\0') && (DAT_200002de == '\0')) && (((DAT_200002e0 & 7) >> 1 == 0 && ((DAT_200002e1 & 0x7f) == 0)))) {
    DAT_200002df = DAT_200002df & 0xf6 | 6;
    FUN_080112d8(1);
    FUN_080112d8(2);
    bVar1 = DAT_200002df;
  }
  DAT_200002df = bVar1;
  FUN_08008b08();
  FUN_08009a00(0x60);
  uVar2 = FUN_08006e7c();
  DAT_200065f4 = CONCAT31(DAT_200065f4._1_3_,uVar2);
  FUN_08009a00(0x50);
  uVar2 = FUN_08006e7c();
  DAT_200065f4._0_2_ = CONCAT11(uVar2,(undefined1)DAT_200065f4);
  FUN_08009a00(0x40);
  uVar2 = FUN_08006e7c();
  DAT_200065f4._0_3_ = CONCAT12(uVar2,(undefined2)DAT_200065f4);
  FUN_08009a00(0x20);
  uVar2 = FUN_08006e7c();
  DAT_200065f4 = CONCAT13(uVar2,(undefined3)DAT_200065f4);
  FUN_08009a00(0x10);
  uVar2 = FUN_08006e7c();
  DAT_200065f8 = CONCAT31(DAT_200065f8._1_3_,uVar2);
  FUN_08009a00(0);
  uVar2 = FUN_08006e7c();
  DAT_200065f8._0_2_ = CONCAT11(uVar2,(undefined1)DAT_200065f8);
  FUN_0800360c(0x200065fa,&DAT_200065f4,6);
  DAT_20006600 = FUN_0801287c(DAT_200065f4,DAT_200065f8);
  DAT_20006606 = 0;
  DAT_2000660c = 0;
  return;
}



/* ==== 0800c570 FUN_0800c570 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800c570(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 1) {
    uVar1 = 0x12;
  }
  else if (param_1 == 2) {
    uVar1 = 0x13;
  }
  else if (param_1 == 4) {
    uVar1 = 0x14;
  }
  else {
    if (param_1 != 8) goto LAB_0800c590;
    uVar1 = 0x15;
  }
  FUN_08007da8(uVar1);
LAB_0800c590:
  _DAT_40041db2 = _DAT_40041db2 | (ushort)param_1;
  return;
}



/* ==== 0800c5a8 FUN_0800c5a8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800c5a8(ushort param_1)

{
  _DAT_40041db4 = _DAT_40041db4 | param_1;
  return;
}



/* ==== 0800c5b8 FUN_0800c5b8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800c5b8(int param_1,undefined4 param_2)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  short extraout_r3;
  
  bVar2 = DAT_40020420;
  DAT_40020420 = bVar2 | 1;
  _DAT_40041db6 = 0xa0;
  FUN_0800c5a8(param_1,bVar2 | 1,1,param_2);
  sVar1 = extraout_r3 + -1;
  if (param_1 == 1) {
    FUN_08007c1c(0x12);
    FUN_08010bf4(0x12);
    _DAT_40041d90 = 0x8000;
    _DAT_40041dba = _DAT_40041dba & 0xfffe;
    _DAT_40041f18 = sVar1;
  }
  else {
    if (param_1 == 2) {
      FUN_08007c1c(0x13);
      FUN_08010bf4(0x13);
      _DAT_40041d92 = 0x8000;
      uVar3 = 2;
      _DAT_40041f1a = sVar1;
    }
    else if (param_1 == 4) {
      FUN_08007c1c(0x14);
      FUN_08010bf4(0x14);
      _DAT_40041d94 = 0x8000;
      uVar3 = 4;
      _DAT_40041f64 = sVar1;
    }
    else {
      if (param_1 != 8) goto LAB_0800c628;
      FUN_08007c1c(0x15);
      FUN_08010bf4(0x15);
      _DAT_40041d96 = 0x8000;
      uVar3 = 8;
      _DAT_40041f66 = sVar1;
    }
    _DAT_40041dba = _DAT_40041dba & ~uVar3;
  }
LAB_0800c628:
  FUN_0800c570(param_1);
  return;
}



/* ==== 0800c854 FUN_0800c854 ==== */

void FUN_0800c854(void)

{
  char cVar1;
  
  DAT_200003ae = 0;
  for (cVar1 = '\0'; cVar1 < '\x1e'; cVar1 = cVar1 + '\x01') {
    if ((&DAT_20006c88)[cVar1 * 8] != '\0') {
      if (*(int *)(&DAT_20006c8c + cVar1 * 8) == 0) {
        (&DAT_20006c88)[cVar1 * 8] = 0;
        (&DAT_20006c89)[cVar1 * 8] = 1;
      }
      else {
        *(int *)(&DAT_20006c8c + cVar1 * 8) = *(int *)(&DAT_20006c8c + cVar1 * 8) + -1;
      }
    }
  }
  return;
}



/* ==== 0800c8c4 FUN_0800c8c4 ==== */

void FUN_0800c8c4(void)

{
  undefined4 uVar1;
  
  FUN_0800b138(0,1);
  FUN_0800b138(1);
  FUN_0800b138(2,1);
  uVar1 = FUN_0800b0e8(1,0,500);
  FUN_0800b138(3,uVar1);
  FUN_0800b138(0x17,1);
  uVar1 = FUN_0800b0e8(0x14,10,0);
  FUN_0800b138(0xe,uVar1);
  FUN_0800b138(0xb,1);
  uVar1 = FUN_0800b0e8(0x14,0x78,0);
  FUN_0800b138(0xd,uVar1);
  uVar1 = FUN_0800b0e8(0x14,0x78,0);
  FUN_0800b138(0x1a,uVar1);
  uVar1 = FUN_0800b0e8(0x14,0x78,0);
  FUN_0800b138(0x1b,uVar1);
  FUN_08009fa4(0x14);
  FUN_08009fa4(0x15);
  FUN_08009fa4(10);
  FUN_08009fa4(0x18);
  FUN_08009fa4(4);
  FUN_08009fa4(5);
  FUN_08009fa4(7);
  FUN_08009fa4(6);
  FUN_08009fa4(8);
  FUN_08009fa4(0xf);
  FUN_08009fa4(0xc);
  FUN_08009fa4(0x10);
  FUN_08009fa4(0x16);
  return;
}



/* ==== 0800ca58 FUN_0800ca58 ==== */

uint FUN_0800ca58(int param_1,int param_2)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  uint uVar4;
  
  if (param_1 - 0x30U < 10) {
    uVar4 = param_1 - 0x30U & 0xff;
  }
  else {
    if (param_1 - 0x41U < 6) {
      bVar3 = (char)param_1 - 0x37;
    }
    else {
      if (5 < param_1 - 0x61U) {
        uVar4 = 0;
        goto LAB_0800ca80;
      }
      bVar3 = (char)param_1 + 0xa9;
    }
    uVar4 = (uint)bVar3;
  }
LAB_0800ca80:
  uVar4 = (uVar4 & 0xf) * 0x10;
  cVar1 = (char)uVar4;
  cVar2 = (char)param_2;
  if (param_2 - 0x30U < 10) {
    bVar3 = (cVar1 + cVar2) - 0x30;
  }
  else if (param_2 - 0x41U < 6) {
    bVar3 = (cVar1 + cVar2) - 0x37;
  }
  else {
    if (5 < param_2 - 0x61U) {
      return uVar4;
    }
    bVar3 = cVar1 + cVar2 + 0xa9;
  }
  return (uint)bVar3;
}



/* ==== 0800cab0 FUN_0800cab0 ==== */

undefined4 FUN_0800cab0(uint param_1,uint param_2,uint param_3,uint param_4)

{
  undefined4 uVar1;
  byte local_13;
  byte local_12;
  byte local_11;
  byte local_f;
  byte local_b;
  byte local_a;
  byte local_9;
  byte local_7;
  
  if ((param_3 & 0xff) < (param_1 & 0xff)) {
LAB_0800cb02:
    uVar1 = 1;
  }
  else {
    if ((param_3 & 0xff) <= (param_1 & 0xff)) {
      local_13 = (byte)(param_1 >> 8);
      local_b = (byte)(param_3 >> 8);
      if (local_b < local_13) goto LAB_0800cb02;
      if (local_b <= local_13) {
        local_12 = (byte)(param_1 >> 0x10);
        local_a = (byte)(param_3 >> 0x10);
        if (local_a < local_12) goto LAB_0800cb02;
        if (local_a <= local_12) {
          local_11 = (byte)(param_1 >> 0x18);
          local_9 = (byte)(param_3 >> 0x18);
          if (local_9 < local_11) goto LAB_0800cb02;
          if (local_9 <= local_11) {
            if (((param_4 & 0xff) < (param_2 & 0xff)) ||
               (((param_4 & 0xff) <= (param_2 & 0xff) && (local_f = (byte)(param_2 >> 8), local_7 = (byte)(param_4 >> 8), local_7 < local_f))))
            goto LAB_0800cb02;
          }
        }
      }
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800cb0c FUN_0800cb0c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cb0c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_10;
  
  local_10 = param_4;
  iVar1 = FUN_0800ce70(param_1,param_2,&local_10);
  if (iVar1 == 0) {
    _DAT_40041014 = 3;
    _DAT_40041016 = _DAT_40041016 & 0xfff0 | (ushort)(byte)local_10;
    _DAT_40041110 = (ushort)local_10._1_1_ << 9;
    _DAT_40041012 = _DAT_40041012 | 3;
    _DAT_40041112 = _DAT_40041110;
  }
  return;
}



/* ==== 0800cb4c FUN_0800cb4c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cb4c(undefined4 param_1)

{
  byte bVar1;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 4;
  _DAT_40041016 = 3;
  _DAT_40041008 = 0x22;
  _DAT_4004100c = 0x8097;
  _DAT_40041110 = 0xce00;
  DAT_40040470 = DAT_40040470 | 1;
  _DAT_40041006 = 7;
  _DAT_4004100a = 0x122;
  _DAT_4004100e = 0x4097;
  _DAT_40041112 = 0xce00;
  _DAT_40041018 = _DAT_40041018 | 1;
  _DAT_40041020 = _DAT_40041020 & 0xfffe;
  _DAT_4004101a = _DAT_4004101a | 1;
  DAT_40040900 = 5;
  _DAT_40040062 = 1;
  _DAT_40040012 = _DAT_40040012 & 0xfffe;
  _DAT_40040042 = _DAT_40040042 & 0xfffe;
  _DAT_40040052 = _DAT_40040052 & 0xfffe;
  DAT_40040984 = 4;
  _DAT_4004001e = _DAT_4004001e | 4;
  _DAT_4004004e = _DAT_4004004e & 0xfffb;
  _DAT_4004002e = _DAT_4004002e | 4;
  FUN_0800cb0c(param_1);
  return;
}



/* ==== 0800cc0c FUN_0800cc0c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cc0c(undefined1 param_1)

{
  DAT_40041110 = param_1;
  do {
  } while ((_DAT_40041000 & 0x7f) >> 5 != 0);
  return;
}



/* ==== 0800cc24 FUN_0800cc24 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cc24(int param_1)

{
  undefined4 uVar1;
  
  _DAT_40041018 = _DAT_40041018 | 1;
  _DAT_4004101a = _DAT_4004101a | 1;
  _DAT_40041012 = _DAT_40041012 | 3;
  if (param_1 == 7) {
    FUN_08007bc4(7);
    FUN_08010bdc(7);
    uVar1 = 7;
  }
  else {
    FUN_08007bc4(8);
    FUN_08010bdc(8);
    FUN_08010c0c(8,5);
    uVar1 = 8;
  }
  FUN_08007d7c(uVar1);
  return;
}



/* ==== 0800cc74 FUN_0800cc74 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cc74(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_10;
  
  local_10 = param_4;
  iVar1 = FUN_0800ce70(param_1,param_2,&local_10);
  if (iVar1 == 0) {
    _DAT_40041214 = 3;
    _DAT_40041216 = (ushort)(byte)local_10;
    _DAT_40041310 = (ushort)local_10._1_1_ << 9;
    _DAT_40041212 = _DAT_40041212 | 3;
    _DAT_40041312 = _DAT_40041310;
  }
  return;
}



/* ==== 0800cca8 FUN_0800cca8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cca8(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 8;
  _DAT_40041214 = _DAT_40041214 | 3;
  FUN_08007cf8(10);
  FUN_08007cf8(0xb);
  FUN_08007cf8(0xc);
  FUN_08007bc4(10);
  FUN_08007bc4(0xb);
  FUN_08007bc4(0xc);
  _DAT_40041208 = 0x22;
  _DAT_4004120c = 0x8097;
  _DAT_40041310 = 0xce00;
  DAT_40040470 = DAT_40040470 | 4;
  _DAT_40041206 = 7;
  _DAT_4004120a = 0x122;
  _DAT_4004120e = 0x4097;
  _DAT_40041312 = 0xce00;
  _DAT_40041218 = _DAT_40041218 | 1;
  _DAT_40041220 = _DAT_40041220 & 0xfffe;
  _DAT_4004121a = _DAT_4004121a | 1;
  DAT_40040920 = 5;
  _DAT_40040064 = 8;
  _DAT_40040044 = _DAT_40040044 & 0xfff7;
  DAT_400409a4 = 2;
  _DAT_40040014 = _DAT_40040014 & 0xfff7 | 0x10;
  _DAT_40040054 = _DAT_40040054 & 0xffe7;
  FUN_0800cc74(param_1,param_2);
  return;
}



/* ==== 0800cd8c FUN_0800cd8c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800cd8c(char *param_1,int param_2)

{
  if (param_2 == 0) {
    return 0x81;
  }
  DAT_2000009e = (short)param_2;
  for (DAT_200000d0 = param_1; *DAT_200000d0 != '\0'; DAT_200000d0 = DAT_200000d0 + 1) {
    DAT_40041310 = *DAT_200000d0;
    do {
    } while ((_DAT_40041200 & 0x7f) >> 5 != 0);
    DAT_2000009e = DAT_2000009e + -1;
  }
  return 0;
}



/* ==== 0800cdd4 FUN_0800cdd4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cdd4(undefined1 param_1)

{
  DAT_40041310 = param_1;
  do {
  } while ((_DAT_40041200 & 0x7f) >> 5 != 0);
  return;
}



/* ==== 0800cdec FUN_0800cdec ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cdec(int param_1)

{
  undefined4 uVar1;
  
  _DAT_40041218 = _DAT_40041218 | 1;
  _DAT_4004121a = _DAT_4004121a | 1;
  _DAT_40041212 = _DAT_40041212 | 3;
  if (param_1 == 10) {
    FUN_08007bc4(10);
    FUN_08010bdc(10);
    uVar1 = 10;
  }
  else {
    FUN_08007bc4(0xb);
    FUN_08010bdc(0xb);
    FUN_08010c0c(0xb,0);
    uVar1 = 0xb;
  }
  FUN_08007d7c(uVar1);
  return;
}



/* ==== 0800ce3c FUN_0800ce3c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800ce3c(void)

{
  FUN_08007cf8(10);
  FUN_08007cf8(0xb);
  _DAT_40041214 = _DAT_40041214 | 3;
  _DAT_4004121a = _DAT_4004121a & 0xfffe;
  FUN_08007bc4(10);
  FUN_08007bc4(0xb);
  return;
}



/* ==== 0800ce70 FUN_0800ce70 ==== */

undefined4 FUN_0800ce70(undefined4 param_1,undefined4 param_2,undefined1 *param_3)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = 0;
  do {
    uVar1 = FUN_080036e0(param_1,(&DAT_08014860)[uVar4]);
    uVar3 = 2;
    do {
      iVar2 = FUN_080036e0(uVar1,uVar3 * 2 + 2);
      iVar2 = FUN_080036e0(iVar2 * 10000,param_2);
      iVar2 = iVar2 + -10000;
      if (iVar2 < 0) {
        iVar2 = -iVar2;
      }
      if (iVar2 < 0x14) {
        *param_3 = (char)uVar4;
        param_3[1] = (char)uVar3;
        return 0;
      }
      uVar3 = uVar3 + 1 & 0xff;
    } while (uVar3 < 0x80);
    uVar4 = uVar4 + 1 & 0xff;
    if (0xf < uVar4) {
      return 0x80;
    }
  } while( true );
}



/* ==== 0800ced4 FUN_0800ced4 ==== */

void FUN_0800ced4(void)

{
  uint uVar1;
  
  uVar1 = (uint)DAT_20000108;
  if (uVar1 != 0) {
    if (DAT_2000036c < uVar1) {
      DAT_2000036c = DAT_20000108;
    }
    if ((uint)DAT_2000036c <= uVar1 + 4) {
      DAT_2000036c = DAT_2000036c + 1;
      return;
    }
    DAT_2000036e = DAT_2000036e + 1;
    FUN_0800d04c(&DAT_20006770);
    DAT_2000036c = 0;
    DAT_20000108 = 0;
  }
  return;
}



/* ==== 0800cf18 FUN_0800cf18 ==== */

void FUN_0800cf18(void)

{
  uint uVar1;
  
  uVar1 = (uint)DAT_20000106;
  if (uVar1 != 0) {
    if (DAT_20000368 < uVar1) {
      DAT_20000368 = DAT_20000106;
    }
    if ((uint)DAT_20000368 <= uVar1 + 4) {
      DAT_20000368 = DAT_20000368 + 1;
      return;
    }
    DAT_2000036a = DAT_2000036a + 1;
    FUN_0800d110(&DAT_200005bc);
    DAT_20000368 = 0;
    DAT_20000106 = 0;
  }
  return;
}



/* ==== 0800cf5c FUN_0800cf5c ==== */

void FUN_0800cf5c(undefined4 param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 uStack_18;
  
  uStack_18 = param_4;
  iVar1 = FUN_08010ed8(&uStack_18);
  if (iVar1 == 0) {
    return;
  }
  FUN_0800ca58(*(undefined1 *)(param_2 + 1),*(undefined1 *)(param_2 + 2));
  uVar2 = FUN_0800ca58(*(undefined1 *)(param_2 + 3),*(undefined1 *)(param_2 + 4));
  FUN_0800ca58(*(undefined1 *)(param_2 + 5),*(undefined1 *)(param_2 + 6));
  iVar1 = FUN_0800ca58(*(undefined1 *)(param_2 + 7),*(undefined1 *)(param_2 + 8));
  DAT_200001cb = (undefined1)uVar2;
  if (uVar2 < 2) {
    FUN_0800d1d0(iVar1);
    for (DAT_20000362 = 0; (uint)DAT_20000362 < (uint)DAT_20000360; DAT_20000362 = DAT_20000362 + 1) {
      FUN_0800cdd4((&DAT_20006770)[DAT_20000362]);
    }
  }
  else {
    if (DAT_20006846 != '\0') {
      DAT_200065f2 = 0;
      DAT_200065f3 = 0;
    }
    if (iVar1 == 200) {
      DAT_200065f3 = 0;
      DAT_200065f2 = 2;
      DAT_2000029e = FUN_0800ca58(*(undefined1 *)(param_2 + 0xd),*(undefined1 *)(param_2 + 0xe));
      DAT_200002a2 = FUN_0800ca58(*(undefined1 *)(param_2 + 0x19),*(undefined1 *)(param_2 + 0x1a));
      DAT_200002a3 = FUN_0800ca58(*(undefined1 *)(param_2 + 0x1b),*(undefined1 *)(param_2 + 0x1c));
      return;
    }
    iVar3 = 0;
    if (iVar1 == 0) {
      for (; iVar3 < param_3; iVar3 = iVar3 + 1) {
        FUN_0800cdd4(*(undefined1 *)(param_2 + iVar3));
      }
      return;
    }
    FUN_0800360c(&DAT_20006770,param_2,param_3);
    FUN_0800d1d0(iVar1);
    FUN_08005abc(&DAT_20006770,DAT_20000360 & 0x3fff);
  }
  DAT_20000362 = 0;
  DAT_20000360 = 0;
  return;
}



/* ==== 0800d04c FUN_0800d04c ==== */

undefined4 FUN_0800d04c(char *param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (1 < param_2) {
    if (*param_1 == '~') {
      uVar1 = FUN_0800b0e8(0x14,0x3c,0,param_4,param_4);
      FUN_0800b138(0x1b,uVar1);
      uVar1 = FUN_0800b0e8(0x14,0x3c,0);
      FUN_0800b138(0x1a,uVar1);
      uVar1 = FUN_0800b0e8(0x14,0x3c,0);
      FUN_0800b138(0xd,uVar1);
      uVar1 = FUN_0800b0e8(0x14,0x3c,0);
      FUN_0800b138(0x11,uVar1);
      iVar2 = FUN_0800ca58(param_1[1],param_1[2]);
      iVar3 = FUN_0800ca58(param_1[3],param_1[4]);
      iVar4 = FUN_0800ca58(param_1[5],param_1[6]);
      FUN_0800ca58(param_1[7],param_1[8]);
      if (((iVar2 == 0x25) && (iVar3 == 2)) && (iVar4 == 0x46)) {
        FUN_08005a9c(param_1,param_2);
      }
      else {
        FUN_0800cf5c(0,param_1,param_2);
      }
    }
    else if (((*param_1 == -0x56) && (param_1[1] == 'U')) && ((param_1[2] == -0x50 && (param_1[3] == '\x02')))) {
      FUN_0800ff5c(param_1[6],param_1);
    }
  }
  return 0;
}



/* ==== 0800d110 FUN_0800d110 ==== */

undefined4 FUN_0800d110(char *param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  if ((1 < param_2) && (((*param_1 == '~' || (*param_1 == -0x56)) || (param_1[1] == 'U')))) {
    iVar1 = FUN_0800ca58(param_1[1],param_1[2],param_3,param_4,param_4);
    iVar2 = FUN_0800ca58(param_1[3],param_1[4]);
    iVar3 = FUN_0800ca58(param_1[5],param_1[6]);
    if (((iVar1 == 0x25) && (iVar2 == 2)) && (iVar3 == 0x46)) {
      if (*param_1 == '~') {
        FUN_0800cf5c(1,param_1,param_2);
      }
      uVar4 = FUN_0800b0e8(0x14,0x3c,0);
      FUN_0800b138(0x1b,uVar4);
      uVar4 = FUN_0800b0e8(0x14,0x3c,0);
      FUN_0800b138(0x1a,uVar4);
      uVar4 = FUN_0800b0e8(0x14,0x3c,0);
      FUN_0800b138(0xd,uVar4);
      uVar4 = FUN_0800b0e8(0x14,0x3c,0);
      FUN_0800b138(0x11,uVar4);
    }
    else if ((*param_1 == -0x56) && (param_1[1] == 'U')) {
      FUN_08005a70(param_1,param_2);
      FUN_0800ffcc(param_1[2],param_1);
    }
  }
  return 0;
}



/* ==== 0800d1d0 FUN_0800d1d0 ==== */

/* WARNING: Removing unreachable block (ram,0x0800fc0a) */
/* WARNING: Removing unreachable block (ram,0x0800fc06) */

void FUN_0800d1d0(int param_1)

{
  byte bVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined2 *puVar9;
  undefined1 *puVar10;
  byte *pbVar11;
  uint uVar12;
  short extraout_r1;
  byte bVar13;
  undefined1 *puVar14;
  undefined4 uVar15;
  undefined4 *puVar16;
  char cVar17;
  undefined1 uVar18;
  bool bVar19;
  char cVar20;
  undefined8 uVar21;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined1 local_a8 [8];
  undefined4 local_a0;
  undefined4 local_9c;
  undefined1 local_98 [8];
  undefined4 local_90;
  uint local_8c;
  int local_88;
  uint local_84;
  undefined4 local_80;
  uint local_7c;
  undefined1 local_78 [48];
  undefined1 local_48 [48];
  int local_18;
  
  local_90 = 0x37394446;
  uVar15 = 0;
  local_88 = 0;
  local_7c = 0;
  local_84 = 0;
  local_18 = param_1;
  FUN_080036dc(local_78,0x30);
  FUN_080036dc(local_48,0x30);
  local_a0 = FUN_08012018();
  FUN_08010244();
  puVar14 = &DAT_20006770;
  DAT_20000360 = 0;
  local_8c = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
  (&DAT_20006770)[DAT_20000360] = 0x7e;
  uVar5 = DAT_20000360 + 1 & 0xffff;
  (&DAT_20006770)[uVar5] = 0x32;
  uVar5 = uVar5 + 1;
  (&DAT_20006770)[uVar5 & 0xffff] = 0x35;
  DAT_20000360 = (short)uVar5 + 1;
  FUN_0800781e(DAT_200001cb,&DAT_200003af);
  (&DAT_20006770)[DAT_20000360] = DAT_200003af;
  uVar5 = DAT_20000360 + 1 & 0xffff;
  (&DAT_20006770)[uVar5] = DAT_200003b0;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006770)[uVar5] = 0x34;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006770)[uVar5] = 0x36;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006770)[uVar5] = 0x30;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006770)[uVar5] = 0x30;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006770)[uVar5] = 0x30;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006770)[uVar5] = 0x30;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006770)[uVar5] = 0x30;
  uVar5 = uVar5 + 1;
  (&DAT_20006770)[uVar5 & 0xffff] = 0x30;
  DAT_20000360 = (short)uVar5 + 1;
  FUN_08010244();
  uVar21 = CONCAT44(&DAT_200065f4,local_18);
  local_b0 = &DAT_200065f4;
  cVar20 = SBORROW4(local_18,0xb8);
  cVar17 = local_18 + -0xb8 < 0;
  uVar18 = local_18 == 0xb8;
  if ((bool)uVar18) {
    uVar21 = FUN_0800e79a();
  }
  iVar7 = (int)uVar21;
  if ((bool)uVar18 || cVar17 != cVar20) {
    cVar20 = SBORROW4(iVar7,0xa4);
    cVar17 = iVar7 + -0xa4 < 0;
    uVar18 = iVar7 == 0xa4;
    if ((bool)uVar18) {
      uVar21 = FUN_0800fb86();
    }
    iVar7 = (int)uVar21;
    if ((bool)uVar18 || cVar17 != cVar20) {
      if (iVar7 == 0x9a) {
        if (local_8c == 0) {
          if (-1 < (int)((uint)DAT_200002df << 0x1e)) {
            DAT_200002e0 = DAT_200002e0 & 0xfd;
            DAT_200002dd = DAT_200002dd & 0xea;
            DAT_200002de = DAT_200002de & 10;
            DAT_200002df = DAT_200002df | 2;
            DAT_200002e3 = 0;
            DAT_200002e2 = 0;
            FUN_080112d8(1);
            goto LAB_0800dd4c;
          }
        }
        else if (local_8c == 1) {
          if ((int)((uint)DAT_200002df << 0x1e) < 0) {
            DAT_200002e0 = DAT_200002e0 | 2;
            goto LAB_0800dcb4;
          }
        }
        else if (local_8c == 2) {
          uVar8 = FUN_0800b0e8(0x14,0x3c,0);
          FUN_0800b138(0xd,uVar8);
          uVar8 = FUN_0800b0e8(0x14,0x3c,0);
          FUN_0800b138(0x1a,uVar8);
          uVar8 = FUN_0800b0e8(0x14,0x3c,0);
          FUN_0800b138(0x11,uVar8);
          DAT_200002e0 = DAT_200002e0 | 8;
LAB_0800dcb4:
          DAT_200002df = DAT_200002df & 0xfc;
          FUN_080112cc(1);
          FUN_080112cc(1);
          goto LAB_0800dd4c;
        }
LAB_0800dcca:
        uVar15 = 9;
LAB_0800dd4c:
        bVar1 = DAT_200002df;
        goto LAB_0800fc58;
      }
      if (0x9a < iVar7) {
        switch(iVar7) {
        case 0x9b:
          if (local_8c == 0) {
            if ((int)((uint)DAT_200002df << 0x1d) < 0) goto LAB_0800dcca;
            DAT_200002dd = DAT_200002dd & 0x7f;
            FUN_08011164();
            FUN_080112d8(2);
            DAT_200002e0 = DAT_200002e0 & 0xfb;
            DAT_200002dd = DAT_200002dd & 0x15;
            DAT_200002de = DAT_200002de & 5;
            DAT_200002e3 = 0;
            DAT_200002e2 = 0;
            DAT_200002df = DAT_200002df | 4;
            DAT_20000330 = 1;
          }
          else {
            if ((local_8c != 1) || (-1 < (int)((uint)DAT_200002df << 0x1d))) goto LAB_0800dcca;
            DAT_200002e0 = DAT_200002e0 | 4;
            DAT_200002df = DAT_200002df & 0xfb;
            DAT_20000288 = &LAB_08006c04_1;
            FUN_08005b84(&LAB_08006c04_1,0);
            DAT_20000288 = (undefined1 *)0x0;
            DAT_20000330 = 2;
          }
          goto LAB_0800dd4c;
        case 0x9c:
          uVar8 = 3;
          break;
        case 0x9d:
          uVar8 = 4;
          break;
        case 0x9e:
          FUN_0800781e(*(ushort *)((int)((ulonglong)uVar21 >> 0x20) + 0x1c) >> 8,&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1;
          (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
          DAT_20000360 = (short)uVar5 + 1;
          FUN_0800df40(*(undefined1 *)(local_b0 + 7));
          return;
        case 0x9f:
          FUN_0800ca58(DAT_2000677d,DAT_2000677e);
          FUN_0800ca58(DAT_2000677f,DAT_20006780);
          do {
            FUN_0800fbc4();
          } while( true );
        case 0xa0:
          FUN_0800781e(DAT_20000358 >> 8,&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1;
          (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
          DAT_20000360 = (short)uVar5 + 1;
          FUN_0800781e((undefined1)DAT_20000358,&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1;
          (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
          DAT_20000360 = (short)uVar5 + 1;
          FUN_0800781e(DAT_2000035a >> 8,&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1;
          (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
          DAT_20000360 = (short)uVar5 + 1;
          puVar9 = &DAT_2000035a;
          goto LAB_0800e0ae;
        case 0xa1:
          iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
          iVar6 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
          uVar5 = iVar6 + iVar7 * 0x100;
          local_84 = uVar5 & 0xffff;
          uVar5 = uVar5 & 0xfff;
          local_a0 = (uint)DAT_200001fe;
          if (uVar5 < local_a0) {
            FUN_080036f4((local_a0 - uVar5) + -1,600);
            local_b0 = (undefined4 *)(int)extraout_r1;
          }
          else {
            local_b0 = (undefined4 *)(600 - uVar5);
          }
          if ((599 < uVar5) || (local_a0 <= uVar5)) goto code_r0x0800fc6e;
          local_a0 = (int)local_b0 * 0x30;
          uVar5 = 0;
          local_b0 = (undefined4 *)((int)((int)local_b0 + -2) * 0x30);
          do {
            uVar18 = (*DAT_20000250)(local_a0 + uVar5 & 0xffff);
            local_78[uVar5] = uVar18;
            uVar18 = (*DAT_20000250)((uint)((int)local_b0 + uVar5) & 0xffff);
            local_48[uVar5] = uVar18;
            FUN_08010f64(200);
            uVar5 = uVar5 + 1 & 0xffff;
          } while (uVar5 < 0x30);
          if (local_84 >> 0xc == 0) {
            uVar5 = 0;
            do {
              FUN_0800781e(local_78[uVar5],&DAT_200003af);
              (&DAT_20006770)[DAT_20000360] = DAT_200003af;
              uVar12 = DAT_20000360 + 1;
              (&DAT_20006770)[uVar12 & 0xffff] = DAT_200003b0;
              DAT_20000360 = (short)uVar12 + 1;
              uVar5 = uVar5 + 1 & 0xffff;
            } while (uVar5 < 0x30);
            goto code_r0x0800fc6e;
          }
          uVar5 = 0;
          do {
            FUN_0800781e(local_78[uVar5],&DAT_200003af);
            FUN_0800781e(local_48[uVar5],&DAT_200003af);
            uVar18 = FUN_08006e8c(local_78[uVar5]);
            local_a8[uVar5] = uVar18;
            uVar18 = FUN_08006e8c(local_48[uVar5]);
            local_98[uVar5] = uVar18;
            uVar5 = uVar5 + 1 & 0xffff;
          } while (uVar5 < 6);
          local_b0 = (undefined4 *)CONCAT13(local_a8[3],CONCAT12(local_a8[2],CONCAT11(local_a8[1],local_a8[0])));
          local_ac._0_2_ = CONCAT11(local_a8[5],local_a8[4]);
          local_a0 = CONCAT13(local_98[3],CONCAT12(local_98[2],CONCAT11(local_98[1],local_98[0])));
          local_9c._0_2_ = CONCAT11(local_98[5],local_98[4]);
          FUN_0800360c(&local_84,&DAT_20000243,6);
          iVar7 = FUN_0800cab0(local_84,local_80,local_b0,local_ac);
          if (iVar7 != 0) {
            FUN_0800360c(&local_84,&DAT_2000023d,6);
            iVar7 = FUN_0800cab0(local_b0,local_ac,local_84,local_80);
            if (iVar7 != 0) {
              uVar5 = 0;
              do {
                FUN_0800781e(local_78[uVar5],&DAT_200003af);
                (&DAT_20006770)[DAT_20000360] = DAT_200003af;
                uVar12 = DAT_20000360 + 1;
                (&DAT_20006770)[uVar12 & 0xffff] = DAT_200003b0;
                DAT_20000360 = (short)uVar12 + 1;
                uVar5 = uVar5 + 1 & 0xffff;
              } while (uVar5 < 0x30);
              goto code_r0x0800fc6e;
            }
          }
          FUN_0800360c(&local_b0,&DAT_20000243,6);
          iVar7 = FUN_0800cab0(local_a0,local_9c,local_b0,local_ac);
          if (iVar7 == 0) {
            FUN_0800360c(&local_b0,&DAT_2000023d,6);
            iVar7 = FUN_0800cab0(local_a0,local_9c,local_b0,local_ac);
            if (iVar7 == 0) {
              FUN_0800781e(local_78[uVar5],&DAT_200003af);
              uVar5 = (uint)DAT_20000360;
              (&DAT_20006770)[uVar5] = 0;
              cVar17 = '\0';
              goto LAB_0800fb7e;
            }
          }
          local_b0 = (undefined4 *)0x0;
          do {
            FUN_0800781e(local_78[(int)local_b0],&DAT_200003af);
            (&DAT_20006770)[DAT_20000360] = 0x46;
            uVar5 = DAT_20000360 + 1;
            (&DAT_20006770)[uVar5 & 0xffff] = 0x46;
            DAT_20000360 = (short)uVar5 + 1;
            local_b0 = (undefined4 *)((uint)((int)local_b0 + 1) & 0xffff);
          } while (local_b0 < &Reserved5);
          goto code_r0x0800fc6e;
        case 0xa2:
          sVar2 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
          sVar3 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
          uVar4 = sVar3 + sVar2 * 0x100;
          uVar5 = (uint)uVar4;
          bVar19 = true;
          if (0x62 < uVar5 - 0xb87) goto LAB_0800e25c;
          uVar8 = 0x1c;
          DAT_20000348 = uVar4;
          goto LAB_0800f898;
        default:
          goto switchD_0800d2e8_default;
        }
        FUN_0800b180(uVar8);
        goto code_r0x0800fc6e;
      }
      if (iVar7 == 0x34) {
        sVar2 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
        DAT_200065c4 = sVar2 << 8;
        sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
        DAT_200065c4 = sVar2 + DAT_200065c4;
        if (0x6b < DAT_200065c4 - 0x203d) {
          DAT_200065c4 = 0x203d;
        }
        goto code_r0x0800fc6e;
      }
      if (iVar7 < 0x35) {
        if (iVar7 == 2) {
          uVar15 = 2;
          goto code_r0x0800fc6e;
        }
        if (iVar7 == 3) {
          uVar15 = 3;
          goto code_r0x0800fc6e;
        }
        if (iVar7 == 0x31) {
          uVar21 = FUN_08004162(DAT_200065b4);
          FUN_08004168((int)uVar21,(int)((ulonglong)uVar21 >> 0x20),0x47ae147b,0x3f847ae1);
          uVar18 = FUN_080040c8();
          FUN_0800781e(uVar18,&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1;
          (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
          DAT_20000360 = (short)uVar5 + 1;
          FUN_0800781e(DAT_200065c0 >> 0x18,&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1;
          (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
          DAT_20000360 = (short)uVar5 + 1;
          FUN_0800781e((DAT_200065c0 & 0xffffff) >> 0x10,&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1;
          (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
          DAT_20000360 = (short)uVar5 + 1;
          FUN_0800781e((ushort)DAT_200065c0 >> 8,&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1;
          (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
          sVar2 = (short)uVar5;
          bVar1 = (byte)DAT_200065c0;
          goto LAB_0800f758;
        }
        if (iVar7 != 0x33) goto switchD_0800d2e8_default;
        goto LAB_0800d2c0;
      }
      if (iVar7 == 0x42) {
        (&DAT_20006770)[DAT_20000360] = 0x30;
        uVar5 = DAT_20000360 + 1;
        (&DAT_20006770)[uVar5 & 0xffff] = 0x30;
        DAT_20000360 = (short)uVar5 + 1;
        FUN_0800781e(local_8c,&DAT_200003af);
        (&DAT_20006770)[DAT_20000360] = DAT_200003af;
        uVar5 = DAT_20000360 + 1;
        (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
        DAT_20000360 = (short)uVar5 + 1;
        if (DAT_200001cb < 3) {
          uVar5 = 0;
        }
        else {
          if ((local_8c == 0) || (1 < local_8c)) goto code_r0x0800fc6e;
          uVar5 = local_8c - 1 & 0xff;
        }
        FUN_0800a688(uVar5,&DAT_20000360);
        goto code_r0x0800fc6e;
      }
      if (iVar7 == 0x44) {
        local_84 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
        FUN_0800af94(0x3eb,local_84);
        if (local_84 == 0) {
          DAT_20000334 = 0;
        }
        (&DAT_20006770)[DAT_20000360] = 0x30;
        uVar5 = DAT_20000360 + 1;
        (&DAT_20006770)[uVar5 & 0xffff] = 0x30;
        DAT_20000360 = (short)uVar5 + 1;
        if (local_8c == 0xff) {
          FUN_0800781e(DAT_200001ca,&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1;
          (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
          DAT_20000360 = (short)uVar5 + 1;
LAB_0800da78:
          uVar5 = 0;
        }
        else {
          FUN_0800781e(local_8c,&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1;
          (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
          DAT_20000360 = (short)uVar5 + 1;
          if (DAT_200001cb < 3) goto LAB_0800da78;
          if ((local_8c == 0) || (1 < local_8c)) goto code_r0x0800fc6e;
          uVar5 = local_8c - 1 & 0xff;
        }
        FUN_0800a978(uVar5,&DAT_20000360);
        goto code_r0x0800fc6e;
      }
      if (iVar7 == 0x90) {
        iVar7 = FUN_0800fc3c();
      }
      if (iVar7 != 0x99) goto switchD_0800d2e8_default;
      if (local_8c == 3) {
        uVar5 = 1;
LAB_0800dc4a:
        FUN_0800af94(0x3eb,uVar5);
      }
      else {
        if (local_8c == 4) {
          uVar5 = local_84;
          goto LAB_0800dc4a;
        }
        uVar15 = 9;
      }
      if (-1 < (int)((uint)DAT_200002e0 << 0x18)) {
        FUN_0800741c(0x38,DAT_200002e0 & 0x7f);
      }
      FUN_0800781e(local_8c,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      FUN_0800781e(DAT_200002e0,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1 & 0xffff;
      (&DAT_20006770)[uVar5] = DAT_200003b0;
      goto LAB_0800fb80;
    }
    switch(iVar7) {
    case 0xa5:
      uVar5 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
      if (0x15 < uVar5 - 0x4b) goto LAB_0800e796;
      DAT_200001d3 = (undefined1)uVar5;
      uVar8 = 0x18;
      break;
    case 0xa6:
      uVar5 = FUN_08004610(DAT_200001dc);
      FUN_0800781e((uVar5 & 0xffff) >> 8,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      uVar18 = FUN_08004610(DAT_200001dc);
      FUN_0800781e(uVar18,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      uVar5 = FUN_08004610(DAT_200001e4);
      FUN_0800781e((uVar5 & 0xffff) >> 8,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      uVar18 = FUN_08004610(DAT_200001e4);
      FUN_0800781e(uVar18,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      FUN_0800781e(DAT_200001d8 >> 8,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      puVar9 = &DAT_200001d8;
      goto LAB_0800e0ae;
    case 0xa7:
      sVar2 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
      sVar3 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
      sVar3 = sVar3 + sVar2 * 0x100;
      FUN_0800741c(6,sVar3);
      DAT_200001dc = FUN_08004698(sVar3);
      uVar18 = FUN_08004610(DAT_200001dc);
      uVar8 = FUN_08004698(uVar18);
      uVar8 = FUN_08004464(uVar8,DAT_200001e4);
      FUN_08014670(uVar8,0x42c80000);
      DAT_200001d3 = FUN_08004610();
      sVar2 = FUN_0800ca58(DAT_20006781,DAT_20006782);
      sVar3 = FUN_0800ca58(DAT_20006783,DAT_20006784);
      sVar3 = sVar3 + sVar2 * 0x100;
      FUN_0800741c(8,sVar3);
      DAT_200001e4 = FUN_08004698(sVar3);
      sVar2 = FUN_0800ca58(DAT_20006785,DAT_20006786);
      DAT_200001d8 = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_20006787,DAT_20006788);
      DAT_200001d8 = sVar2 + DAT_200001d8;
      uVar5 = (uint)DAT_200001d8;
      uVar8 = 0xc;
      break;
    case 0xa8:
      sVar2 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
      DAT_20000358 = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
      DAT_20000358 = sVar2 + DAT_20000358;
      FUN_0800741c(0x124);
      sVar2 = FUN_0800ca58(DAT_20006781,DAT_20006782);
      DAT_2000035a = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_20006783,DAT_20006784);
      DAT_2000035a = sVar2 + DAT_2000035a;
      uVar5 = (uint)DAT_2000035a;
      uVar8 = 0x126;
      break;
    case 0xa9:
      iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
      iVar6 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
      uVar5 = iVar6 + iVar7 * 0x100 & 0xffff;
      bVar19 = 0x62 < uVar5 - 0xcb3;
LAB_0800e25c:
      if (bVar19) goto LAB_0800e796;
      DAT_2000034a = (undefined2)uVar5;
      uVar8 = 0x1e;
      break;
    case 0xaa:
      goto code_r0x0800fc6c;
    case 0xab:
      iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
      iVar6 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
      uVar5 = iVar6 + iVar7 * 0x100 & 0xffff;
      if (uVar5 == 0) {
        DAT_20000350 = 0x3f800000;
      }
      else {
        uVar5 = uVar5 - 0x33;
        bVar19 = true;
        if (0x1f0c < uVar5) goto LAB_0800e25c;
        if (local_a0 < 0x80800000) goto LAB_0800e796;
        uVar5 = local_a0 ^ 0x80000000;
        uVar8 = FUN_08004698();
        uVar8 = FUN_08014670(uVar8,0x41200000);
        uVar8 = FUN_08004464(uVar8,uVar5);
        puVar16 = &DAT_20000350;
        DAT_20000350 = FUN_08014670(uVar8,DAT_20000350);
        if (0x1affffe < DAT_20000350 + 0xc0ffffffU) {
          uVar15 = 0x24;
          goto LAB_0800e38c;
        }
      }
      uVar8 = 0x24;
      iVar7 = DAT_20000350;
      goto LAB_0800e3f0;
    case 0xac:
      iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
      iVar6 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
      puVar16 = &DAT_20000354;
      uVar5 = iVar6 + iVar7 * 0x100 & 0xffff;
      if (uVar5 == 0) {
        DAT_20000354 = 0x3f800000;
      }
      else {
        if ((0x1f0c < uVar5 - 0x33) || ((int)local_a0 < 0x800000)) goto LAB_0800e796;
        uVar8 = FUN_08004698();
        uVar8 = FUN_08014670(uVar8,0x41200000);
        uVar8 = FUN_08004464(uVar8,local_a0);
        DAT_20000354 = FUN_08014670(uVar8,DAT_20000354);
        if (0x15ffffe < DAT_20000354 + 0xc0ffffffU) {
          uVar15 = 0x28;
          goto LAB_0800e38c;
        }
      }
      uVar8 = 0x28;
      iVar7 = DAT_20000354;
LAB_0800e3f0:
      FUN_080073f0(uVar8,iVar7);
      goto code_r0x0800fc6e;
    case 0xad:
      sVar2 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
      sVar3 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
      if (DAT_200002fc != 0) {
        local_b0 = (undefined4 *)FUN_08004698();
        uVar8 = FUN_08004698(sVar3 + sVar2 * 0x100);
        uVar8 = FUN_08004464(uVar8,local_b0);
        puVar16 = &DAT_20000300;
        DAT_20000300 = FUN_08014670(uVar8,DAT_20000300);
        if (DAT_20000300 + 0xc0ffffffU < 0xbfffff) {
          uVar8 = 0x2c;
          iVar7 = DAT_20000300;
          goto LAB_0800e3f0;
        }
        uVar15 = 0x2c;
LAB_0800e38c:
        uVar15 = FUN_08007374(uVar15);
        *puVar16 = uVar15;
      }
      goto LAB_0800e796;
    case 0xae:
      sVar2 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
      DAT_200002f0 = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
      DAT_200002f0 = sVar2 + DAT_200002f0;
      FUN_0800741c(300);
      sVar2 = FUN_0800ca58(DAT_20006781,DAT_20006782);
      DAT_200002ee = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_20006783,DAT_20006784);
      DAT_200002ee = sVar2 + DAT_200002ee;
      FUN_0800741c(0x12e);
      uVar5 = FUN_0800ca58(DAT_20006785,DAT_20006786);
      if (uRam20000364 < 10) goto code_r0x0800fc6e;
      DAT_200001d2 = (byte)uVar5;
      uVar8 = 0x152;
      break;
    case 0xaf:
      FUN_0800781e(DAT_200002f0 >> 8,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      FUN_0800781e((undefined1)DAT_200002f0,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      FUN_0800781e(DAT_200002ee >> 8,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      FUN_0800781e((undefined1)DAT_200002ee,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      uVar5 = (uint)DAT_200001d2;
      goto LAB_0800df44;
    case 0xb0:
      uVar18 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
      *(undefined1 *)local_b0 = uVar18;
      uVar18 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
      *(undefined1 *)((int)local_b0 + 1) = uVar18;
      uVar18 = FUN_0800ca58(DAT_20006781,DAT_20006782);
      *(undefined1 *)((int)local_b0 + 2) = uVar18;
      uVar18 = FUN_0800ca58(DAT_20006783,DAT_20006784);
      *(undefined1 *)((int)local_b0 + 3) = uVar18;
      uVar18 = FUN_0800ca58(DAT_20006785,DAT_20006786);
      *(undefined1 *)(local_b0 + 1) = uVar18;
      uVar18 = FUN_0800ca58(DAT_20006787,DAT_20006788);
      *(undefined1 *)((int)local_b0 + 5) = uVar18;
      goto code_r0x0800fc6e;
    case 0xb1:
      FUN_08009a58();
      uVar8 = FUN_08006e7c(DAT_200001c4);
      FUN_0800781e(uVar8,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      uVar8 = FUN_08006e7c(DAT_200001c5);
      FUN_0800781e(uVar8,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      uVar8 = FUN_08006e7c(DAT_200001c6);
      FUN_0800781e(uVar8,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      uVar8 = FUN_08006e7c(DAT_200001c7);
      FUN_0800781e(uVar8,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      uVar8 = FUN_08006e7c(DAT_200001c8);
      FUN_0800781e(uVar8,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      puVar10 = &DAT_200001c4;
      goto LAB_0800e634;
    case 0xb2:
      FUN_0800ca58(DAT_2000677d,DAT_2000677e);
      DAT_200001c4 = FUN_08006e8c();
      FUN_0800ca58(DAT_2000677f,DAT_20006780);
      DAT_200001c5 = FUN_08006e8c();
      FUN_0800ca58(DAT_20006781,DAT_20006782);
      DAT_200001c6 = FUN_08006e8c();
      FUN_0800ca58(DAT_20006783,DAT_20006784);
      DAT_200001c7 = FUN_08006e8c();
      FUN_0800ca58(DAT_20006785,DAT_20006786);
      DAT_200001c8 = FUN_08006e8c();
      FUN_0800ca58(DAT_20006787,DAT_20006788);
      DAT_200001c9 = FUN_08006e8c();
      iVar7 = FUN_08010730();
      if (iVar7 != 0) goto code_r0x0800fc6e;
      goto LAB_0800e796;
    case 0xb3:
      DAT_200001fe = 0;
      DAT_2000024a = 0;
      FUN_0800741c(0x14);
      FUN_0800741c(0x16,DAT_2000024a);
      FUN_080064a0();
      goto code_r0x0800fc6e;
    case 0xb4:
      local_8c = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
      FUN_0800741c(0x32,local_8c);
      DAT_200001ec = FUN_0800739c(0x32);
      goto code_r0x0800fc6e;
    case 0xb5:
      sVar2 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
      DAT_200001b0 = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
      DAT_200001b0 = sVar2 + DAT_200001b0;
      FUN_0800741c(0x128);
      sVar2 = FUN_0800ca58(DAT_20006781,DAT_20006782);
      DAT_200001b2 = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_20006783,DAT_20006784);
      DAT_200001b2 = sVar2 + DAT_200001b2;
      uVar5 = (uint)DAT_200001b2;
      uVar8 = 0x12a;
      break;
    case 0xb6:
      FUN_0800781e(DAT_200001b0 >> 8,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      FUN_0800781e((undefined1)DAT_200001b0,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      FUN_0800781e(DAT_200001b2 >> 8,&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      puVar9 = &DAT_200001b2;
LAB_0800e0ae:
      FUN_0800df40(*(undefined1 *)puVar9);
      return;
    case 0xb7:
      iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
      if (iVar7 - 1U < 0x77) {
        DAT_2000023c = (undefined1)iVar7;
        goto code_r0x0800fc6e;
      }
LAB_0800e796:
      uVar15 = 9;
      goto code_r0x0800fc6e;
    default:
      goto switchD_0800d2e8_default;
    }
    goto LAB_0800f898;
  }
  switch(iVar7) {
  case 0xb9:
    FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    uVar18 = FUN_08006e8c();
    puVar10 = &DAT_2000023d;
    goto LAB_0800e64c;
  case 0xba:
    uVar8 = FUN_08006e7c(DAT_2000023d);
    FUN_0800781e(uVar8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar8 = FUN_08006e7c(DAT_2000023e);
    FUN_0800781e(uVar8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar8 = FUN_08006e7c(DAT_2000023f);
    FUN_0800781e(uVar8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar8 = FUN_08006e7c(DAT_20000240);
    FUN_0800781e(uVar8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar8 = FUN_08006e7c(DAT_20000241);
    FUN_0800781e(uVar8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    puVar10 = &DAT_2000023d;
    goto LAB_0800e634;
  case 0xbb:
    FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    uVar18 = FUN_08006e8c();
    puVar10 = &DAT_20000243;
LAB_0800e64c:
    *puVar10 = uVar18;
    FUN_0800ca58(DAT_2000677f,DAT_20006780);
    uVar18 = FUN_08006e8c();
    puVar10[1] = uVar18;
    FUN_0800ca58(DAT_20006781,DAT_20006782);
    uVar18 = FUN_08006e8c();
    puVar10[2] = uVar18;
    FUN_0800ca58(DAT_20006783,DAT_20006784);
    uVar18 = FUN_08006e8c();
    puVar10[3] = uVar18;
    FUN_0800ca58(DAT_20006785,DAT_20006786);
    uVar18 = FUN_08006e8c();
    puVar10[4] = uVar18;
    FUN_0800ca58(DAT_20006787,DAT_20006788);
    uVar18 = FUN_08006e8c();
    puVar10[5] = uVar18;
    goto code_r0x0800fc6e;
  case 0xbc:
    uVar8 = FUN_08006e7c(DAT_20000243);
    FUN_0800781e(uVar8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar8 = FUN_08006e7c(DAT_20000244);
    FUN_0800781e(uVar8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar8 = FUN_08006e7c(DAT_20000245);
    FUN_0800781e(uVar8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar8 = FUN_08006e7c(DAT_20000246);
    FUN_0800781e(uVar8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar8 = FUN_08006e7c(DAT_20000247);
    FUN_0800781e(uVar8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    puVar10 = &DAT_20000243;
LAB_0800e634:
    uVar5 = FUN_08006e7c(puVar10[5]);
LAB_0800df44:
    FUN_0800781e(uVar5,&DAT_200003af);
    uVar5 = (uint)DAT_20000360;
    (&DAT_20006770)[uVar5] = DAT_200003af;
    cVar17 = DAT_200003b0;
    goto LAB_0800fb7e;
  case 0xbd:
    sVar2 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    DAT_200001d6 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
    DAT_200001d6 = sVar2 + DAT_200001d6;
    DAT_200001e8 = 0;
    DAT_200001d0 = 0;
    FUN_0800741c(10);
    FUN_0800741c(0xe,0);
    uVar5 = 0;
    uVar8 = 0x10;
    break;
  case 0xbe:
    iVar7 = 1;
    local_ac = 3;
    do {
      if (iVar7 == 1) {
        FUN_0800781e(local_ac,&DAT_200003af);
        (&DAT_20006770)[DAT_20000360] = DAT_200003af;
        uVar5 = DAT_20000360 + 1;
        (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
        DAT_20000360 = (short)uVar5 + 1;
        FUN_0800781e(DAT_200065c8 >> 8,&DAT_200003af);
        (&DAT_20006770)[DAT_20000360] = DAT_200003af;
        uVar5 = DAT_20000360 + 1;
        (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
        DAT_20000360 = (short)uVar5 + 1;
        FUN_0800781e((undefined1)DAT_200065c8,&DAT_200003af);
        (&DAT_20006770)[DAT_20000360] = DAT_200003af;
        uVar5 = DAT_20000360 + 1;
        (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
        DAT_20000360 = (short)uVar5 + 1;
        FUN_0800781e(DAT_200065ca,&DAT_200003af);
        (&DAT_20006770)[DAT_20000360] = DAT_200003af;
        uVar5 = DAT_20000360 + 1;
        (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
        DAT_20000360 = (short)uVar5 + 1;
        FUN_0800781e(DAT_200065cb,&DAT_200003af);
        (&DAT_20006770)[DAT_20000360] = DAT_200003af;
        uVar5 = DAT_20000360 + 1;
        (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
        sVar2 = (short)uVar5;
        uVar18 = DAT_200065cc;
LAB_0800d576:
        DAT_20000360 = sVar2 + 1;
        FUN_0800781e(uVar18,&DAT_200003af);
        (&DAT_20006770)[DAT_20000360] = DAT_200003af;
        uVar5 = DAT_20000360 + 1 & 0xffff;
        (&DAT_20006770)[uVar5] = DAT_200003b0;
LAB_0800d590:
        DAT_20000360 = (short)uVar5 + 1;
      }
      else {
        if (iVar7 == 2) {
          FUN_0800781e(DAT_200065ce >> 8,&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1;
          (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
          DAT_20000360 = (short)uVar5 + 1;
          FUN_0800781e((undefined1)DAT_200065ce,&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1;
          (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
          DAT_20000360 = (short)uVar5 + 1;
          FUN_0800781e(DAT_200065d0 >> 8,&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1;
          (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
          sVar2 = (short)uVar5;
          uVar18 = (undefined1)DAT_200065d0;
          goto LAB_0800d576;
        }
        if (iVar7 == 3) {
          FUN_0800781e(*(undefined1 *)(local_b0 + 5),&DAT_200003af);
          (&DAT_20006770)[DAT_20000360] = DAT_200003af;
          uVar5 = DAT_20000360 + 1 & 0xffff;
          (&DAT_20006770)[uVar5] = DAT_200003b0;
          goto LAB_0800d590;
        }
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 <= local_ac);
    goto code_r0x0800fc6e;
  case 0xbf:
    iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    if ((iVar7 == 1) || (iVar7 == 2)) {
      sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
      DAT_200065c8 = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_20006781,DAT_20006782);
      DAT_200065c8 = sVar2 + DAT_200065c8;
      DAT_200065ca = FUN_0800ca58(DAT_20006783,DAT_20006784);
      DAT_200065cb = FUN_0800ca58(DAT_20006785,DAT_20006786);
      DAT_200065cc = FUN_0800ca58(DAT_20006787,DAT_20006788);
      DAT_200065cd = 0xbb;
      FUN_08010100();
    }
    goto code_r0x0800fc6e;
  case 0xc0:
  case 0xc6:
  case 199:
  case 200:
  case 0xc9:
  case 0xca:
  case 0xcb:
  case 0xcc:
  case 0xcd:
  case 0xce:
  case 0xcf:
  case 0xe8:
  case 0xe9:
  case 0xea:
  case 0xeb:
  case 0xec:
  case 0xed:
  case 0xee:
  case 0xef:
  case 0xf0:
  case 0xf1:
  case 0xf2:
  case 0xf3:
  case 0xf4:
  case 0xf5:
  case 0xf6:
  case 0xf7:
  case 0xf8:
  case 0xf9:
  case 0xfa:
  case 0xfb:
  case 0xfc:
  case 0xfd:
  case 0xfe:
code_r0x0800fc6c:
    uVar15 = 4;
    goto code_r0x0800fc6e;
  case 0xc1:
    goto switchD_0800d352_caseD_c1;
  case 0xc2:
    FUN_08007348(0x3c,&DAT_200003b1,0x14);
    local_b0 = (undefined4 *)0x0;
    while( true ) {
      FUN_0800781e(*(undefined1 *)((int)local_b0 + 0x200003b1),&DAT_200003af);
      (&DAT_20006770)[DAT_20000360] = DAT_200003af;
      uVar5 = DAT_20000360 + 1;
      (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
      DAT_20000360 = (short)uVar5 + 1;
      local_b0 = (undefined4 *)((uint)((int)local_b0 + 1) & 0xffff);
      if ((undefined4 *)0x13 < local_b0) break;
      if (&MemManage < local_b0) {
        *(undefined1 *)((int)local_b0 + 0x200003b1) = 0x20;
      }
    }
    goto code_r0x0800fc6e;
  case 0xc3:
    local_b0 = (undefined4 *)0x0;
    do {
      uVar18 = FUN_0800ca58((&DAT_2000677d)[(int)local_b0 * 2],(&DAT_2000677e)[(int)local_b0 * 2]);
      *(undefined1 *)((int)local_b0 + 0x200003b1) = uVar18;
      *(undefined1 *)((int)local_b0 + 0x200003c6) = uVar18;
      local_b0 = (undefined4 *)((uint)((int)local_b0 + 1) & 0xffff);
    } while (local_b0 < &BusFault);
    FUN_08009ed8(0x3c);
    FUN_0800840c();
    goto code_r0x0800fc6e;
  case 0xc4:
    sVar2 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    sVar3 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
    DAT_200065c6 = -(sVar3 + sVar2 * 0x100);
    uVar5 = (uint)DAT_200065c6;
    if ((int)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    FUN_0801166c(DAT_2000032f,uVar5 & 0xffff);
    goto code_r0x0800fc6e;
  case 0xc5:
    FUN_08007680(&DAT_200065c6);
    uVar5 = (uint)DAT_200065c6;
    if ((int)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    FUN_0800781e((uVar5 & 0xffff) >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar12 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar12 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar12 + 1;
    uVar5 = uVar5 & 0xff;
    goto LAB_0800e934;
  case 0xd0:
    iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    if (iVar7 == 0) {
      DAT_200002a4 = DAT_200002a4 | 1;
    }
    else {
      DAT_200002a4 = DAT_200002a4 & 0xfe;
      sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
      DAT_20006692 = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_20006781,DAT_20006782);
      DAT_20006692 = sVar2 + DAT_20006692;
      FUN_0800741c(0xc2);
      sVar2 = FUN_0800ca58(DAT_20006783,DAT_20006784);
      DAT_200066c2 = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_20006785,DAT_20006786);
      DAT_200066c2 = sVar2 + DAT_200066c2;
      FUN_0800741c(0xc4);
      sVar2 = FUN_0800ca58(DAT_20006787,DAT_20006788);
      DAT_200066ac = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_20006789,DAT_2000678a);
      DAT_200066ac = sVar2 + DAT_200066ac;
      FUN_0800741c(0xc6);
      uVar8 = FUN_0800ca58(DAT_2000678b,DAT_2000678c);
      DAT_20000328 = (byte)uVar8;
      FUN_0800741c(200,uVar8);
    }
    uVar5 = (uint)DAT_200002a4;
    uVar8 = 0x30;
    break;
  case 0xd1:
    if ((DAT_200002a4 & 1) == 0) {
      (&DAT_20006770)[DAT_20000360] = 0x30;
      uVar18 = 0x31;
    }
    else {
      uVar18 = 0x30;
      (&DAT_20006770)[DAT_20000360] = 0x30;
    }
    (&DAT_20006770)[(ushort)(DAT_20000360 + 1)] = uVar18;
    DAT_20000360 = DAT_20000360 + 2;
    FUN_0800781e(DAT_20006692 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_20006692,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066c2 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066c2,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066ac >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066ac,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_20000328;
    goto LAB_0800e934;
  case 0xd2:
    iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    pbVar11 = &DAT_200002a4;
    if (iVar7 != 0) {
      DAT_200002a4 = DAT_200002a4 & 0xfd;
      sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
      DAT_20006694 = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_20006781,DAT_20006782);
      DAT_20006694 = sVar2 + DAT_20006694;
      FUN_0800741c(0xca);
      sVar2 = FUN_0800ca58(DAT_20006783,DAT_20006784);
      DAT_200066c4 = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_20006785,DAT_20006786);
      DAT_200066c4 = sVar2 + DAT_200066c4;
      FUN_0800741c(0xcc);
      sVar2 = FUN_0800ca58(DAT_20006787,DAT_20006788);
      DAT_200066ae = sVar2 << 8;
      sVar2 = FUN_0800ca58(DAT_20006789,DAT_2000678a);
      DAT_200066ae = sVar2 + DAT_200066ae;
      FUN_0800741c(0xce);
      uVar5 = FUN_0800ca58(DAT_2000678b,DAT_2000678c);
      DAT_20000329 = (byte)uVar5;
      uVar8 = 0xd0;
      break;
    }
LAB_0800f8a0:
    bVar1 = *pbVar11;
    bVar13 = 2;
    goto LAB_0800f8a4;
  case 0xd3:
    if ((int)((uint)DAT_200002a4 << 0x1e) < 0) {
      uVar18 = 0x30;
      (&DAT_20006770)[DAT_20000360] = 0x30;
    }
    else {
      (&DAT_20006770)[DAT_20000360] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006770)[(ushort)(DAT_20000360 + 1)] = uVar18;
    DAT_20000360 = DAT_20000360 + 2;
    FUN_0800781e(DAT_20006694 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_20006694,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066c4 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066c4,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066ae >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066ae,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_20000329;
    goto LAB_0800e934;
  case 0xd4:
    DAT_200002a4 = DAT_200002a4 & 0xfb;
    sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
    DAT_20006696 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006781,DAT_20006782);
    DAT_20006696 = sVar2 + DAT_20006696;
    FUN_0800741c(0xd2);
    sVar2 = FUN_0800ca58(DAT_20006783,DAT_20006784);
    DAT_200066c6 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006785,DAT_20006786);
    DAT_200066c6 = sVar2 + DAT_200066c6;
    FUN_0800741c(0xd4);
    sVar2 = FUN_0800ca58(DAT_20006787,DAT_20006788);
    DAT_200066b0 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006789,DAT_2000678a);
    DAT_200066b0 = sVar2 + DAT_200066b0;
    FUN_0800741c(0xd6);
    uVar5 = FUN_0800ca58(DAT_2000678b,DAT_2000678c);
    DAT_2000032a = (byte)uVar5;
    uVar8 = 0xd8;
    break;
  case 0xd5:
    if ((int)((uint)DAT_200002a4 << 0x1d) < 0) {
      uVar18 = 0x30;
      (&DAT_20006770)[DAT_20000360] = 0x30;
    }
    else {
      (&DAT_20006770)[DAT_20000360] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006770)[(ushort)(DAT_20000360 + 1)] = uVar18;
    DAT_20000360 = DAT_20000360 + 2;
    FUN_0800781e(DAT_20006696 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_20006696,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066c6 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066c6,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066b0 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066b0,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_2000032a;
    goto LAB_0800e934;
  case 0xd6:
    DAT_200002a4 = DAT_200002a4 & 0xf7;
    sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
    DAT_20006698 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006781,DAT_20006782);
    DAT_20006698 = sVar2 + DAT_20006698;
    FUN_0800741c(0xda);
    sVar2 = FUN_0800ca58(DAT_20006783,DAT_20006784);
    DAT_200066c8 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006785,DAT_20006786);
    DAT_200066c8 = sVar2 + DAT_200066c8;
    FUN_0800741c(0xdc);
    sVar2 = FUN_0800ca58(DAT_20006787,DAT_20006788);
    DAT_200066b2 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006789,DAT_2000678a);
    DAT_200066b2 = sVar2 + DAT_200066b2;
    FUN_0800741c(0xde);
    uVar5 = FUN_0800ca58(DAT_2000678b,DAT_2000678c);
    DAT_2000032b = (byte)uVar5;
    uVar8 = 0xe0;
    break;
  case 0xd7:
    if ((int)((uint)DAT_200002a4 << 0x1c) < 0) {
      uVar18 = 0x30;
      (&DAT_20006770)[DAT_20000360] = 0x30;
    }
    else {
      (&DAT_20006770)[DAT_20000360] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006770)[(ushort)(DAT_20000360 + 1)] = uVar18;
    DAT_20000360 = DAT_20000360 + 2;
    FUN_0800781e(DAT_20006698 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_20006698,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066c8 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066c8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066b2 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066b2,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_2000032b;
    goto LAB_0800e934;
  case 0xd8:
    iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    if (iVar7 == 0) goto code_r0x0800fc6e;
    DAT_200002a4 = DAT_200002a4 & 0xef;
    sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
    sVar3 = FUN_0800ca58(DAT_20006781,DAT_20006782);
    DAT_2000669a = sVar3 + sVar2 * 0x100;
    if (0x55 < DAT_2000669a) {
      DAT_2000669a = 0x55;
    }
    FUN_0800741c(0xe2);
    sVar2 = FUN_0800ca58(DAT_20006783,DAT_20006784);
    sVar3 = FUN_0800ca58(DAT_20006785,DAT_20006786);
    DAT_200066ca = sVar3 + sVar2 * 0x100;
    if (0x55 < DAT_200066ca) {
      DAT_200066ca = 0x55;
    }
    FUN_0800741c(0xe4);
    uVar5 = FUN_0800ca58(DAT_20006787,DAT_20006788);
    DAT_2000032c = (byte)uVar5;
    uVar8 = 0xe6;
    break;
  case 0xd9:
    if ((int)((uint)DAT_200002a4 << 0x1b) < 0) {
      uVar18 = 0x30;
      (&DAT_20006770)[DAT_20000360] = 0x30;
    }
    else {
      (&DAT_20006770)[DAT_20000360] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006770)[(ushort)(DAT_20000360 + 1)] = uVar18;
    DAT_20000360 = DAT_20000360 + 2;
    FUN_0800781e(DAT_2000669a >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_2000669a,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066ca >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066ca,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_2000032c;
    goto LAB_0800e934;
  case 0xda:
    iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    if (iVar7 == 0) goto code_r0x0800fc6e;
    DAT_200002a4 = DAT_200002a4 & 0xdf;
    sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
    sVar3 = FUN_0800ca58(DAT_20006781,DAT_20006782);
    uVar4 = sVar3 + sVar2 * 0x100;
    if (0x55 < uVar4) {
      uVar4 = 0x55;
    }
    DAT_2000669c = -uVar4;
    FUN_0800741c(0xe8,DAT_2000669c);
    sVar2 = FUN_0800ca58(DAT_20006783,DAT_20006784);
    sVar3 = FUN_0800ca58(DAT_20006785,DAT_20006786);
    DAT_200066cc = -(sVar3 + sVar2 * 0x100);
    FUN_0800741c(0xea,DAT_200066cc);
    uVar5 = FUN_0800ca58(DAT_20006787,DAT_20006788);
    DAT_2000032d = (byte)uVar5;
    uVar8 = 0xec;
    break;
  case 0xdb:
    if ((int)((uint)DAT_200002a4 << 0x1a) < 0) {
      uVar18 = 0x30;
      (&DAT_20006770)[DAT_20000360] = 0x30;
    }
    else {
      (&DAT_20006770)[DAT_20000360] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006770)[(ushort)(DAT_20000360 + 1)] = uVar18;
    DAT_20000360 = DAT_20000360 + 2;
    uVar5 = (uint)DAT_2000669c;
    if ((int)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    FUN_0800781e((uVar5 & 0xffff) >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar12 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar12 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar12 + 1;
    FUN_0800781e(uVar5 & 0xff,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_200066cc;
    if ((int)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    FUN_0800781e((uVar5 & 0xffff) >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar12 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar12 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar12 + 1;
    FUN_0800781e(uVar5 & 0xff,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_2000032d;
    goto LAB_0800e934;
  case 0xdc:
    iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    if (iVar7 == 0) {
      pbVar11 = &DAT_200002a4;
      bVar13 = 0x40;
      bVar1 = DAT_200002a4;
      goto LAB_0800f8a4;
    }
    DAT_200002a4 = DAT_200002a4 & 0xbf;
    sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
    DAT_2000669e = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006781,DAT_20006782);
    DAT_2000669e = sVar2 + DAT_2000669e;
    FUN_0800741c(0xee);
    sVar2 = FUN_0800ca58(DAT_20006783,DAT_20006784);
    DAT_200066d0 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006785,DAT_20006786);
    DAT_200066d0 = sVar2 + DAT_200066d0;
    sVar2 = FUN_0800ca58(DAT_20006787,DAT_20006788);
    DAT_200066b4 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006789,DAT_2000678a);
    DAT_200066b4 = sVar2 + DAT_200066b4;
    FUN_0800741c(0xf2);
    sVar2 = FUN_0800ca58(DAT_2000678b,DAT_2000678c);
    DAT_200066a0 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_2000678d,DAT_2000678e);
    DAT_200066a0 = sVar2 + DAT_200066a0;
    FUN_0800741c(0xf4);
    sVar2 = FUN_0800ca58(uRam2000678f,uRam20006790);
    DAT_200066d2 = sVar2 << 8;
    sVar2 = FUN_0800ca58(uRam20006791,uRam20006792);
    DAT_200066d2 = sVar2 + DAT_200066d2;
    iVar7 = FUN_08012008(&DAT_200003b1,0xe);
    if (iVar7 == 0) {
      FUN_0800741c(0xf0,DAT_200066d0);
      FUN_0800741c(0xf6,DAT_200066d2);
    }
    else {
      DAT_200066d0 = 0xcd0;
      DAT_200066d2 = 0xd34;
    }
    sVar2 = FUN_0800ca58(uRam20006793,uRam20006794);
    DAT_200066b6 = sVar2 << 8;
    sVar2 = FUN_0800ca58(uRam20006795,uRam20006796);
    DAT_200066b6 = sVar2 + DAT_200066b6;
    uVar5 = (uint)DAT_200066b6;
    uVar8 = 0xf8;
    break;
  case 0xdd:
    if ((int)((uint)DAT_200002a4 << 0x19) < 0) {
      uVar18 = 0x30;
      (&DAT_20006770)[DAT_20000360] = 0x30;
    }
    else {
      (&DAT_20006770)[DAT_20000360] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006770)[(ushort)(DAT_20000360 + 1)] = uVar18;
    DAT_20000360 = DAT_20000360 + 2;
    FUN_0800781e(DAT_2000669e >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_2000669e,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    iVar7 = FUN_08012008(&DAT_200003b1,0xe);
    if (iVar7 == 0) {
      DAT_200066d0 = FUN_0800739c(0xf0);
      DAT_200066d2 = FUN_0800739c(0xf6);
    }
    FUN_0800781e(DAT_200066d0 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066d0,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066b4 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066b4,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066a0 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066a0,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066d2 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066d2,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066b6 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    sVar2 = (short)uVar5;
    bVar1 = (byte)DAT_200066b6;
    goto LAB_0800f758;
  case 0xde:
    iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    pbVar11 = &DAT_200002a4;
    if (iVar7 == 0) {
      bVar13 = 0x80;
      bVar1 = DAT_200002a4;
      goto LAB_0800f8a4;
    }
    DAT_200002a4 = DAT_200002a4 & 0x7f;
    sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
    DAT_200066a2 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006781,DAT_20006782);
    DAT_200066a2 = sVar2 + DAT_200066a2;
    FUN_0800741c(0xfa,DAT_200066a2);
    sVar2 = FUN_0800ca58(DAT_20006783,DAT_20006784);
    DAT_200066d4 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006785,DAT_20006786);
    DAT_200066d4 = sVar2 + DAT_200066d4;
    FUN_0800741c(0xfc,DAT_200066d4);
    sVar2 = FUN_0800ca58(DAT_20006787,DAT_20006788);
    DAT_200066b8 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006789,DAT_2000678a);
    DAT_200066b8 = sVar2 + DAT_200066b8;
    FUN_0800741c(0xfe,DAT_200066b8);
    sVar2 = FUN_0800ca58(DAT_2000678b,DAT_2000678c);
    DAT_200066a4 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_2000678d,DAT_2000678e);
    DAT_200066a4 = sVar2 + DAT_200066a4;
    FUN_0800741c(0x100,DAT_200066a4);
    sVar2 = FUN_0800ca58(uRam2000678f,uRam20006790);
    DAT_200066d6 = sVar2 << 8;
    sVar2 = FUN_0800ca58(uRam20006791,uRam20006792);
    DAT_200066d6 = sVar2 + DAT_200066d6;
    FUN_0800741c(0x102,DAT_200066d6);
    sVar2 = FUN_0800ca58(uRam20006793,uRam20006794);
    DAT_200066ba = sVar2 << 8;
    sVar2 = FUN_0800ca58(uRam20006795,uRam20006796);
    DAT_200066ba = sVar2 + DAT_200066ba;
    uVar5 = (uint)DAT_200066ba;
    uVar8 = 0x104;
    break;
  case 0xdf:
    if ((int)((uint)DAT_200002a4 << 0x18) < 0) {
      uVar18 = 0x30;
      (&DAT_20006770)[DAT_20000360] = 0x30;
    }
    else {
      (&DAT_20006770)[DAT_20000360] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006770)[(ushort)(DAT_20000360 + 1)] = uVar18;
    DAT_20000360 = DAT_20000360 + 2;
    FUN_0800781e(DAT_200066a2 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066a2,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066d4 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066d4,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066b8 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066b8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066a4 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066a4,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066d6 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066d6,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066ba >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    sVar2 = (short)uVar5;
    uVar18 = (undefined1)DAT_200066ba;
    goto LAB_0800f600;
  case 0xe0:
    goto switchD_0800d352_caseD_e0;
  case 0xe1:
    if ((DAT_20000331 & 1) == 0) {
      (&DAT_20006770)[DAT_20000360] = 0x30;
      uVar18 = 0x31;
    }
    else {
      uVar18 = 0x30;
      (&DAT_20006770)[DAT_20000360] = 0x30;
    }
    (&DAT_20006770)[(ushort)(DAT_20000360 + 1)] = uVar18;
    DAT_20000360 = DAT_20000360 + 2;
    FUN_0800781e(DAT_200066a6 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066a6,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066d8 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066d8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066bc >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    sVar2 = (short)uVar5;
    bVar1 = (byte)DAT_200066bc;
LAB_0800f758:
    DAT_20000360 = sVar2 + 1;
    uVar5 = (uint)bVar1;
    goto LAB_0800e934;
  case 0xe2:
    sVar2 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    sVar3 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
    DAT_200066ce = -(sVar3 + sVar2 * 0x100);
    FUN_0800741c(0x110,DAT_200066ce);
    uVar5 = FUN_0800ca58(DAT_20006781,DAT_20006782);
    DAT_2000032e = (byte)uVar5;
    uVar8 = 0x112;
    break;
  case 0xe3:
    uVar5 = (uint)DAT_200066ce;
    if ((int)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    FUN_0800781e((uVar5 & 0xffff) >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar12 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar12 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar12 + 1;
    FUN_0800781e(uVar5 & 0xff,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_2000032e;
LAB_0800e934:
    FUN_0800781e(uVar5,&DAT_200003af);
    uVar5 = (uint)DAT_20000360;
    (&DAT_20006770)[uVar5] = DAT_200003af;
    cVar17 = DAT_200003b0;
LAB_0800fb7e:
    uVar5 = uVar5 + 1 & 0xffff;
    (&DAT_20006770)[uVar5] = cVar17;
LAB_0800fb80:
    DAT_20000360 = (short)uVar5 + 1;
    goto code_r0x0800fc6e;
  case 0xe4:
    uVar8 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    DAT_2000032f = (byte)uVar8;
    uVar5 = (uint)DAT_200065c6;
    if ((int)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    FUN_0801166c(uVar8,uVar5 & 0xffff);
    uVar5 = (uint)DAT_2000032f;
    uVar8 = 0x114;
    break;
  case 0xe5:
    bVar1 = 0;
    local_b0 = (undefined4 *)&DAT_20000418;
    do {
      iVar7 = FUN_08011384(7,local_b0,8);
      if (iVar7 == 0) {
        uVar8 = FUN_08009ff0();
        DAT_2000032f = FUN_080036e0(uVar8,0x19);
        break;
      }
      uVar8 = FUN_08009ff0();
      DAT_2000032f = FUN_080036e0(uVar8,0x19);
      bVar1 = bVar1 + 1;
    } while (bVar1 < 3);
    bVar1 = DAT_2000032f;
LAB_0800fc58:
    FUN_0800781e(bVar1,&DAT_200003af);
    uVar5 = (uint)DAT_20000360;
    (&DAT_20006770)[uVar5] = DAT_200003af;
    cVar17 = DAT_200003b0;
    goto LAB_0800fb7e;
  case 0xe6:
    iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    if (iVar7 == 0) {
      pbVar11 = &DAT_20000331;
      goto LAB_0800f8a0;
    }
    DAT_20000331 = DAT_20000331 & 0xfd;
    sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
    DAT_200066aa = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006781,DAT_20006782);
    DAT_200066aa = sVar2 + DAT_200066aa;
    FUN_0800741c(0x10e,DAT_200066aa);
    sVar2 = FUN_0800ca58(DAT_20006783,DAT_20006784);
    DAT_200066dc = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006785,DAT_20006786);
    DAT_200066dc = sVar2 + DAT_200066dc;
    FUN_0800741c(0x134,DAT_200066dc);
    sVar2 = FUN_0800ca58(DAT_20006787,DAT_20006788);
    DAT_200066c0 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006789,DAT_2000678a);
    DAT_200066c0 = sVar2 + DAT_200066c0;
    FUN_0800741c(0x136,DAT_200066c0);
    sVar2 = FUN_0800ca58(DAT_2000678b,DAT_2000678c);
    DAT_200066a8 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_2000678d,DAT_2000678e);
    DAT_200066a8 = sVar2 + DAT_200066a8;
    FUN_0800741c(0x10c,DAT_200066a8);
    sVar2 = FUN_0800ca58(uRam2000678f,uRam20006790);
    DAT_200066da = sVar2 << 8;
    sVar2 = FUN_0800ca58(uRam20006791,uRam20006792);
    DAT_200066da = sVar2 + DAT_200066da;
    FUN_0800741c(0x130,DAT_200066da);
    sVar2 = FUN_0800ca58(uRam20006793,uRam20006794);
    DAT_200066be = sVar2 << 8;
    sVar2 = FUN_0800ca58(uRam20006795,uRam20006796);
    DAT_200066be = sVar2 + DAT_200066be;
    uVar5 = (uint)DAT_200066be;
    uVar8 = 0x132;
    break;
  case 0xe7:
    if ((int)((uint)DAT_20000331 << 0x1e) < 0) {
      uVar18 = 0x30;
      (&DAT_20006770)[DAT_20000360] = 0x30;
    }
    else {
      (&DAT_20006770)[DAT_20000360] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006770)[(ushort)(DAT_20000360 + 1)] = uVar18;
    DAT_20000360 = DAT_20000360 + 2;
    FUN_0800781e(DAT_200066aa >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066aa,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066dc >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066dc,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066c0 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066c0,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066a8 >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066a8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066da >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e((undefined1)DAT_200066da,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar5 + 1;
    FUN_0800781e(DAT_200066be >> 8,&DAT_200003af);
    (&DAT_20006770)[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1;
    (&DAT_20006770)[uVar5 & 0xffff] = DAT_200003b0;
    sVar2 = (short)uVar5;
    uVar18 = (undefined1)DAT_200066be;
LAB_0800f600:
    DAT_20000360 = sVar2 + 1;
    FUN_0800df40(uVar18);
switchD_0800d352_caseD_e0:
    iVar7 = FUN_0800ca58(DAT_2000677d,DAT_2000677e);
    pbVar11 = &DAT_20000331;
    if (iVar7 == 0) {
      bVar13 = 1;
      bVar1 = DAT_20000331;
LAB_0800f8a4:
      *pbVar11 = bVar1 | bVar13;
      goto code_r0x0800fc6e;
    }
    DAT_20000331 = DAT_20000331 & 0xfe;
    sVar2 = FUN_0800ca58(DAT_2000677f,DAT_20006780);
    DAT_200066a6 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006781,DAT_20006782);
    DAT_200066a6 = sVar2 + DAT_200066a6;
    FUN_0800741c(0x106);
    sVar2 = FUN_0800ca58(DAT_20006783,DAT_20006784);
    DAT_200066d8 = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006785,DAT_20006786);
    DAT_200066d8 = sVar2 + DAT_200066d8;
    FUN_0800741c(0x108);
    sVar2 = FUN_0800ca58(DAT_20006787,DAT_20006788);
    DAT_200066bc = sVar2 << 8;
    sVar2 = FUN_0800ca58(DAT_20006789,DAT_2000678a);
    DAT_200066bc = sVar2 + DAT_200066bc;
    uVar5 = (uint)DAT_200066bc;
    uVar8 = 0x10a;
    break;
  case 0xff:
    if (local_8c == 1) {
      DAT_200002e0 = DAT_200002e0 | 0x90;
      DAT_200066ac = DAT_200066c2 - 0x32;
      DAT_200066ae = DAT_200066c4 + 0x32;
      DAT_200001ac = 1;
      FUN_0800b10c();
      goto code_r0x0800fc6e;
    }
    if (local_8c == 2) {
      FUN_08010244();
      FUN_0800741c(0x240,0);
      FUN_08010464(1);
      goto code_r0x0800fc6e;
    }
    uVar15 = 0x8500bf1;
    if (local_8c == 0x50) {
      disableIRQinterrupts();
      DAT_200002df = DAT_200002df & 0xfd;
      FUN_080112cc(1);
      uVar8 = FUN_08004698(DAT_200065c0);
      FUN_080073f0(0x6e,uVar8);
      puVar14 = (undefined1 *)0x0;
      do {
        FUN_080112cc(1);
        FUN_080118b8(&local_ac);
        puVar14 = puVar14 + 1;
      } while ((int)puVar14 < 10);
      FUN_08009f64();
      DAT_200003fb = 1;
      DAT_20000400 = DAT_20000400 & 0xaf;
      FUN_08011738(0x12,0);
      FUN_080117d0(0x16,1);
      FUN_08011b94();
      FUN_0800b150(1);
      enableIRQinterrupts();
      local_b0 = (undefined4 *)0xaaaaaaaa;
    }
    else {
      if (local_8c != 0xe0) goto LAB_0800e796;
      puVar14 = (undefined1 *)0x0;
      local_b0 = (undefined4 *)0x0;
      uVar8 = FUN_08004698(DAT_200065c0);
      FUN_080073f0(0x6e,uVar8);
      local_b0 = (undefined4 *)0x0;
    }
    FUN_08014338(0x8500bf1,4,&local_b0);
    FUN_08010c6c();
    goto switchD_0800d352_caseD_c1;
  default:
switchD_0800d2e8_default:
    switchD_0800d308::caseD_aa();
LAB_0800d2c0:
    FUN_0800ca58(DAT_2000677f,DAT_20006780);
    FUN_0800ca58(DAT_20006781,DAT_20006782);
    FUN_0800ca58(DAT_20006783,DAT_20006784);
    iVar7 = FUN_0800ca58(DAT_20006785,DAT_20006786);
    DAT_200065c0 = iVar7 << 0x18;
    iVar7 = FUN_0800ca58(DAT_20006787,DAT_20006788);
    DAT_200065c0 = DAT_200065c0 + iVar7 * 0x10000;
    iVar7 = FUN_0800ca58(DAT_20006789,DAT_2000678a);
    DAT_200065c0 = DAT_200065c0 + iVar7 * 0x100;
    iVar7 = FUN_0800ca58(DAT_2000678b,DAT_2000678c);
    DAT_200065c0 = DAT_200065c0 + iVar7;
    FUN_08009ed8(0x6e);
    goto code_r0x0800fc6e;
  }
LAB_0800f898:
  FUN_0800741c(uVar8,uVar5);
code_r0x0800fc6e:
  FUN_08010244();
  FUN_08009fb8(&DAT_20006770,uVar15);
  if ((((local_18 == 0x42) || (local_18 == 0x44)) && (local_8c == 0xff)) && (1 < DAT_200001ca)) {
    switchD_080088c2::caseD_c3(&DAT_20006770,(ushort)DAT_200001ca * (DAT_20000360 - 0x11) + 4);
    sRam20000366 = 0;
    uRam2000035c = (undefined1)local_18;
    for (uVar5 = 1; uVar5 < DAT_20000360; uVar5 = uVar5 + 1 & 0xffff) {
      sRam20000366 = (ushort)(byte)puVar14[uVar5] + sRam20000366;
    }
  }
  else {
    if (0xc < DAT_20000360) {
      switchD_080088c2::caseD_c3(&DAT_20006770,DAT_20000360 - 0xd);
    }
    for (uVar5 = 1; uVar5 < DAT_20000360; uVar5 = uVar5 + 1 & 0xffff) {
      local_7c = (byte)puVar14[uVar5] + local_7c & 0xffff;
    }
    uVar5 = ~local_7c;
    FUN_0800781e((uVar5 + 1 & 0xffff) >> 8,&DAT_200003af);
    cVar17 = DAT_200003af;
    puVar14[DAT_20000360] = DAT_200003af;
    cVar20 = DAT_200003b0;
    uVar12 = DAT_20000360 + 1;
    if ((char)local_90 == cVar17) {
      local_88 = 1;
    }
    puVar14[uVar12 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar12 + 1;
    if ((local_90._1_1_ == cVar20) && (local_88 != 0)) {
      local_88 = 2;
    }
    FUN_0800781e(uVar5 + 1 & 0xff,&DAT_200003af);
    puVar14[DAT_20000360] = DAT_200003af;
    uVar5 = DAT_20000360 + 1 & 0xffff;
    puVar14[uVar5] = DAT_200003b0;
    uVar5 = uVar5 + 1;
    puVar14[uVar5 & 0xffff] = 0xd;
    DAT_20000360 = (short)uVar5 + 1;
  }
  DAT_20000362 = 0;
  return;
switchD_0800d352_caseD_c1:
  uVar5 = 0;
  do {
    FUN_0800781e((&DAT_08014996)[uVar5],&DAT_200003af);
    if (uVar5 == 0x13) {
      uVar18 = DAT_200065f2;
LAB_0800d938:
      FUN_0800781e(uVar18,&DAT_200003af);
    }
    else if (uVar5 == 0x12) {
      uVar18 = *(undefined1 *)(local_b0 + 5);
      goto LAB_0800d938;
    }
    puVar14[DAT_20000360] = DAT_200003af;
    uVar12 = DAT_20000360 + 1;
    puVar14[uVar12 & 0xffff] = DAT_200003b0;
    DAT_20000360 = (short)uVar12 + 1;
    uVar5 = uVar5 + 1 & 0xffff;
  } while (uVar5 < 0x14);
  FUN_0800a570();
  goto code_r0x0800fc6e;
}



/* ==== 0800df40 FUN_0800df40 ==== */

void FUN_0800df40(undefined1 param_1)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  int unaff_r4;
  undefined1 *unaff_r5;
  undefined1 *unaff_r7;
  int in_stack_00000024;
  uint in_stack_00000034;
  int in_stack_00000098;
  
  FUN_0800781e(param_1,&DAT_200003af);
  uVar1 = *(ushort *)(unaff_r5 + 4);
  *(undefined1 *)(unaff_r4 + (uint)uVar1) = *unaff_r7;
  uVar3 = uVar1 + 1;
  *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = unaff_r7[1];
  *(short *)(unaff_r5 + 4) = (short)uVar3 + 1;
  FUN_08010244();
  FUN_08009fb8(&DAT_20006770);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (in_stack_00000024 == 0xff)) && (1 < DAT_200001ca)) {
    switchD_080088c2::caseD_c3(&DAT_20006770,(ushort)DAT_200001ca * (*(short *)(unaff_r5 + 4) + -0x11) + 4);
    *(undefined2 *)(unaff_r5 + 10) = 0;
    *unaff_r5 = (char)in_stack_00000098;
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      *(ushort *)(unaff_r5 + 10) = (ushort)*(byte *)(unaff_r4 + uVar3) + *(short *)(unaff_r5 + 10);
    }
  }
  else {
    if (0xc < *(ushort *)(unaff_r5 + 4)) {
      switchD_080088c2::caseD_c3(&DAT_20006770,*(ushort *)(unaff_r5 + 4) - 0xd);
    }
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar3) + in_stack_00000034 & 0xffff;
    }
    FUN_0800781e((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_200003af);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
    uVar3 = uVar1 + 1;
    sVar2 = (short)uVar3;
    *(short *)(unaff_r5 + 4) = sVar2;
    *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = DAT_200003b0;
    *(short *)(unaff_r5 + 4) = sVar2 + 1;
    FUN_0800781e(~in_stack_00000034 + 1 & 0xff,&DAT_200003af);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
    uVar3 = uVar1 + 1;
    uVar4 = uVar3 & 0xffff;
    *(short *)(unaff_r5 + 4) = (short)uVar3;
    *(undefined1 *)(unaff_r4 + uVar4) = DAT_200003b0;
    uVar4 = uVar4 + 1;
    *(undefined1 *)(unaff_r4 + (uVar4 & 0xffff)) = 0xd;
    *(short *)(unaff_r5 + 4) = (short)uVar4 + 1;
  }
  *(undefined2 *)(unaff_r5 + 6) = 0;
  return;
}



/* ==== 0800e79a FUN_0800e79a ==== */

void FUN_0800e79a(void)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  int unaff_r4;
  undefined1 *unaff_r5;
  int in_stack_00000024;
  uint in_stack_00000034;
  int in_stack_00000098;
  
  FUN_0800781e(DAT_2000023c,&DAT_200003af);
  uVar1 = *(ushort *)(unaff_r5 + 4);
  *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
  uVar3 = uVar1 + 1;
  *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = DAT_200003b0;
  *(short *)(unaff_r5 + 4) = (short)uVar3 + 1;
  FUN_08010244();
  FUN_08009fb8(&DAT_20006770);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (in_stack_00000024 == 0xff)) && (1 < DAT_200001ca)) {
    switchD_080088c2::caseD_c3(&DAT_20006770,(ushort)DAT_200001ca * (*(short *)(unaff_r5 + 4) + -0x11) + 4);
    *(undefined2 *)(unaff_r5 + 10) = 0;
    *unaff_r5 = (char)in_stack_00000098;
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      *(ushort *)(unaff_r5 + 10) = (ushort)*(byte *)(unaff_r4 + uVar3) + *(short *)(unaff_r5 + 10);
    }
  }
  else {
    if (0xc < *(ushort *)(unaff_r5 + 4)) {
      switchD_080088c2::caseD_c3(&DAT_20006770,*(ushort *)(unaff_r5 + 4) - 0xd);
    }
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar3) + in_stack_00000034 & 0xffff;
    }
    FUN_0800781e((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_200003af);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
    uVar3 = uVar1 + 1;
    sVar2 = (short)uVar3;
    *(short *)(unaff_r5 + 4) = sVar2;
    *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = DAT_200003b0;
    *(short *)(unaff_r5 + 4) = sVar2 + 1;
    FUN_0800781e(~in_stack_00000034 + 1 & 0xff,&DAT_200003af);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
    uVar3 = uVar1 + 1;
    uVar4 = uVar3 & 0xffff;
    *(short *)(unaff_r5 + 4) = (short)uVar3;
    *(undefined1 *)(unaff_r4 + uVar4) = DAT_200003b0;
    uVar4 = uVar4 + 1;
    *(undefined1 *)(unaff_r4 + (uVar4 & 0xffff)) = 0xd;
    *(short *)(unaff_r5 + 4) = (short)uVar4 + 1;
  }
  *(undefined2 *)(unaff_r5 + 6) = 0;
  return;
}



/* ==== 0800fb86 FUN_0800fb86 ==== */

void FUN_0800fb86(void)

{
  ushort uVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int unaff_r4;
  undefined1 *unaff_r5;
  int in_stack_00000000;
  int in_stack_00000024;
  uint in_stack_00000034;
  int in_stack_00000098;
  
  FUN_0800741c(0xc0,0);
  FUN_0800741c(0x30,0);
  FUN_0800741c(0x3a,0);
  DAT_200002a4 = 0;
  DAT_20000331 = 0;
  FUN_08005178();
  FUN_08010464(0);
  iVar3 = FUN_0800739c(0x80);
  *(short *)(in_stack_00000000 + 0x1c) = (short)iVar3;
  if (iVar3 != 300) {
    FUN_0800741c(0x80,300);
    *(undefined2 *)(in_stack_00000000 + 0x1c) = 300;
  }
  FUN_08010244();
  FUN_08009fb8(&DAT_20006770);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (in_stack_00000024 == 0xff)) && (1 < DAT_200001ca)) {
    switchD_080088c2::caseD_c3(&DAT_20006770,(ushort)DAT_200001ca * (*(short *)(unaff_r5 + 4) + -0x11) + 4);
    *(undefined2 *)(unaff_r5 + 10) = 0;
    *unaff_r5 = (char)in_stack_00000098;
    for (uVar4 = 1; uVar4 < *(ushort *)(unaff_r5 + 4); uVar4 = uVar4 + 1 & 0xffff) {
      *(ushort *)(unaff_r5 + 10) = (ushort)*(byte *)(unaff_r4 + uVar4) + *(short *)(unaff_r5 + 10);
    }
  }
  else {
    if (0xc < *(ushort *)(unaff_r5 + 4)) {
      switchD_080088c2::caseD_c3(&DAT_20006770,*(ushort *)(unaff_r5 + 4) - 0xd);
    }
    for (uVar4 = 1; uVar4 < *(ushort *)(unaff_r5 + 4); uVar4 = uVar4 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar4) + in_stack_00000034 & 0xffff;
    }
    FUN_0800781e((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_200003af);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
    uVar4 = uVar1 + 1;
    sVar2 = (short)uVar4;
    *(short *)(unaff_r5 + 4) = sVar2;
    *(undefined1 *)(unaff_r4 + (uVar4 & 0xffff)) = DAT_200003b0;
    *(short *)(unaff_r5 + 4) = sVar2 + 1;
    FUN_0800781e(~in_stack_00000034 + 1 & 0xff,&DAT_200003af);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
    uVar4 = uVar1 + 1;
    uVar5 = uVar4 & 0xffff;
    *(short *)(unaff_r5 + 4) = (short)uVar4;
    *(undefined1 *)(unaff_r4 + uVar5) = DAT_200003b0;
    uVar5 = uVar5 + 1;
    *(undefined1 *)(unaff_r4 + (uVar5 & 0xffff)) = 0xd;
    *(short *)(unaff_r5 + 4) = (short)uVar5 + 1;
  }
  *(undefined2 *)(unaff_r5 + 6) = 0;
  return;
}



/* ==== 0800fbc4 FUN_0800fbc4 ==== */

void FUN_0800fbc4(void)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  int unaff_r4;
  undefined1 *unaff_r5;
  undefined2 unaff_r7;
  int in_stack_00000000;
  int in_stack_00000024;
  uint in_stack_00000034;
  int in_stack_00000098;
  
  FUN_0800741c(0x80);
  *(undefined2 *)(in_stack_00000000 + 0x1c) = unaff_r7;
  FUN_08010244();
  FUN_08009fb8(&DAT_20006770);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (in_stack_00000024 == 0xff)) && (1 < DAT_200001ca)) {
    switchD_080088c2::caseD_c3(&DAT_20006770,(ushort)DAT_200001ca * (*(short *)(unaff_r5 + 4) + -0x11) + 4);
    *(undefined2 *)(unaff_r5 + 10) = 0;
    *unaff_r5 = (char)in_stack_00000098;
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      *(ushort *)(unaff_r5 + 10) = (ushort)*(byte *)(unaff_r4 + uVar3) + *(short *)(unaff_r5 + 10);
    }
  }
  else {
    if (0xc < *(ushort *)(unaff_r5 + 4)) {
      switchD_080088c2::caseD_c3(&DAT_20006770,*(ushort *)(unaff_r5 + 4) - 0xd);
    }
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar3) + in_stack_00000034 & 0xffff;
    }
    FUN_0800781e((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_200003af);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
    uVar3 = uVar1 + 1;
    sVar2 = (short)uVar3;
    *(short *)(unaff_r5 + 4) = sVar2;
    *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = DAT_200003b0;
    *(short *)(unaff_r5 + 4) = sVar2 + 1;
    FUN_0800781e(~in_stack_00000034 + 1 & 0xff,&DAT_200003af);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
    uVar3 = uVar1 + 1;
    uVar4 = uVar3 & 0xffff;
    *(short *)(unaff_r5 + 4) = (short)uVar3;
    *(undefined1 *)(unaff_r4 + uVar4) = DAT_200003b0;
    uVar4 = uVar4 + 1;
    *(undefined1 *)(unaff_r4 + (uVar4 & 0xffff)) = 0xd;
    *(short *)(unaff_r5 + 4) = (short)uVar4 + 1;
  }
  *(undefined2 *)(unaff_r5 + 6) = 0;
  return;
}



/* ==== 0800fc3c FUN_0800fc3c ==== */

void FUN_0800fc3c(void)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  undefined1 uVar4;
  uint uVar5;
  int unaff_r4;
  undefined1 *unaff_r5;
  int in_stack_00000024;
  uint in_stack_00000034;
  int in_stack_00000098;
  
  if (DAT_200001cb == '\x01') {
    FUN_0800781e(DAT_200001ca,&DAT_200003af);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
    uVar4 = DAT_200003b0;
  }
  else {
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = 0x30;
    uVar4 = 0x31;
  }
  *(undefined1 *)(unaff_r4 + (uint)(ushort)(uVar1 + 1)) = uVar4;
  *(ushort *)(unaff_r5 + 4) = uVar1 + 2;
  FUN_08010244();
  FUN_08009fb8(&DAT_20006770);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (in_stack_00000024 == 0xff)) && (1 < DAT_200001ca)) {
    switchD_080088c2::caseD_c3(&DAT_20006770,(ushort)DAT_200001ca * (*(short *)(unaff_r5 + 4) + -0x11) + 4);
    *(undefined2 *)(unaff_r5 + 10) = 0;
    *unaff_r5 = (char)in_stack_00000098;
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      *(ushort *)(unaff_r5 + 10) = (ushort)*(byte *)(unaff_r4 + uVar3) + *(short *)(unaff_r5 + 10);
    }
  }
  else {
    if (0xc < *(ushort *)(unaff_r5 + 4)) {
      switchD_080088c2::caseD_c3(&DAT_20006770,*(ushort *)(unaff_r5 + 4) - 0xd);
    }
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar3) + in_stack_00000034 & 0xffff;
    }
    FUN_0800781e((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_200003af);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
    uVar3 = uVar1 + 1;
    sVar2 = (short)uVar3;
    *(short *)(unaff_r5 + 4) = sVar2;
    *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = DAT_200003b0;
    *(short *)(unaff_r5 + 4) = sVar2 + 1;
    FUN_0800781e(~in_stack_00000034 + 1 & 0xff,&DAT_200003af);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
    uVar3 = uVar1 + 1;
    uVar5 = uVar3 & 0xffff;
    *(short *)(unaff_r5 + 4) = (short)uVar3;
    *(undefined1 *)(unaff_r4 + uVar5) = DAT_200003b0;
    uVar5 = uVar5 + 1;
    *(undefined1 *)(unaff_r4 + (uVar5 & 0xffff)) = 0xd;
    *(short *)(unaff_r5 + 4) = (short)uVar5 + 1;
  }
  *(undefined2 *)(unaff_r5 + 6) = 0;
  return;
}



/* ==== 0800fc6c caseD_aa ==== */

void switchD_0800d308::caseD_aa(void)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  int unaff_r4;
  undefined1 *unaff_r5;
  int in_stack_00000024;
  uint in_stack_00000034;
  int in_stack_00000098;
  
  FUN_08010244();
  FUN_08009fb8(&DAT_20006770,4);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (in_stack_00000024 == 0xff)) && (1 < DAT_200001ca)) {
    switchD_080088c2::caseD_c3(&DAT_20006770,(ushort)DAT_200001ca * (*(short *)(unaff_r5 + 4) + -0x11) + 4);
    *(undefined2 *)(unaff_r5 + 10) = 0;
    *unaff_r5 = (char)in_stack_00000098;
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      *(ushort *)(unaff_r5 + 10) = (ushort)*(byte *)(unaff_r4 + uVar3) + *(short *)(unaff_r5 + 10);
    }
  }
  else {
    if (0xc < *(ushort *)(unaff_r5 + 4)) {
      switchD_080088c2::caseD_c3(&DAT_20006770,*(ushort *)(unaff_r5 + 4) - 0xd);
    }
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar3) + in_stack_00000034 & 0xffff;
    }
    FUN_0800781e((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_200003af);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
    uVar3 = uVar1 + 1;
    sVar2 = (short)uVar3;
    *(short *)(unaff_r5 + 4) = sVar2;
    *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = DAT_200003b0;
    *(short *)(unaff_r5 + 4) = sVar2 + 1;
    FUN_0800781e(~in_stack_00000034 + 1 & 0xff,&DAT_200003af);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003af;
    uVar3 = uVar1 + 1;
    uVar4 = uVar3 & 0xffff;
    *(short *)(unaff_r5 + 4) = (short)uVar3;
    *(undefined1 *)(unaff_r4 + uVar4) = DAT_200003b0;
    uVar4 = uVar4 + 1;
    *(undefined1 *)(unaff_r4 + (uVar4 & 0xffff)) = 0xd;
    *(short *)(unaff_r5 + 4) = (short)uVar4 + 1;
  }
  *(undefined2 *)(unaff_r5 + 6) = 0;
  return;
}



/* ==== 0800fd80 FUN_0800fd80 ==== */

undefined1 * FUN_0800fd80(void)

{
  undefined1 *puVar1;
  uint uVar2;
  
  puVar1 = &DAT_200002a4;
  if (((int)((uint)DAT_200002a4 * 0x40000000) < 0) || (0x42480000 < DAT_20000304)) {
    uVar2 = (uint)DAT_200002e2;
    DAT_200002b0 = 0;
    DAT_200002b1 = 0;
    DAT_200002b2 = 0;
    DAT_200002e2 = (char)(undefined1 *)(uVar2 & 0xfd);
    return (undefined1 *)(uVar2 & 0xfd);
  }
  if (DAT_200002e6 < DAT_20006694) {
    DAT_200002b2 = 0;
    if (((int)((uint)DAT_200002e2 << 0x1e) < 0) || (DAT_200002b0 = DAT_200002b0 + 1, DAT_200002b0 < 0x14)) goto LAB_0800fdf2;
    DAT_200002e2 = DAT_200002e2 | 2;
  }
  else {
    DAT_200002b0 = 0;
    if ((-1 < (int)((uint)DAT_200002e2 << 0x1e)) || (DAT_200002b2 = DAT_200002b2 + 1, DAT_200002b2 < 0x15)) goto LAB_0800fdf2;
    DAT_200002e2 = DAT_200002e2 & 0xfd;
  }
  DAT_200002b2 = 0;
  DAT_200002b0 = 0;
LAB_0800fdf2:
  if (((int)((uint)DAT_200002dd << 0x1e) < 0) || (DAT_200066c4 <= DAT_200002e6)) {
    DAT_200002b1 = 0;
    return &DAT_200002a4;
  }
  DAT_200002b1 = DAT_200002b1 + 1;
  if (DAT_20000329 <= DAT_200002b1) {
    DAT_200002b1 = 0;
    DAT_200002dd = DAT_200002dd | 2;
    FUN_0800b138(7,1);
    puVar1 = (undefined1 *)((uint)DAT_200002dd << 0x1c);
    if (-1 < (int)puVar1) {
      return (undefined1 *)(uint)DAT_200002e0;
    }
  }
  return puVar1;
}



/* ==== 0800ff5c FUN_0800ff5c ==== */

void FUN_0800ff5c(int param_1)

{
  undefined *puVar1;
  undefined *extraout_r3;
  
  if (param_1 == 0) {
    if (DAT_20006846 == '\0') {
      DAT_20006847 = 5;
      FUN_0800a53c();
      FUN_0800a53c();
      return;
    }
  }
  else {
    puVar1 = &DAT_20006864;
    if (param_1 != 1) {
      if (param_1 != 2) {
        return;
      }
      FUN_08008480();
      extraout_r3[8] = 0xaa;
      DAT_2000686d = 0x55;
      DAT_2000686e = 0xb0;
      DAT_2000686f = 2;
      DAT_20006870 = 0;
      DAT_20006871 = 8;
      DAT_20006872 = 0;
      DAT_20006873 = 0;
      DAT_20006874 = 0;
      DAT_20006875 = 0;
      DAT_20006876 = 0;
      DAT_20006877 = 0;
      DAT_20006878 = 0;
      DAT_20006879 = 0;
      puVar1 = extraout_r3;
    }
    *(undefined4 *)(puVar1 + 4) = 0xf;
    FUN_080074e8(1,&DAT_20006864);
  }
  return;
}



/* ==== 0800ffcc FUN_0800ffcc ==== */

void FUN_0800ffcc(undefined4 param_1,int param_2)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  
  bVar1 = *(byte *)(param_2 + 2);
  if (3 < bVar1 - 0x71) {
    return;
  }
  DAT_2000035e = *(char *)(param_2 + 6);
  DAT_2000035d = *(byte *)(param_2 + 2);
  DAT_20006868 = 0xe;
  DAT_20006872 = bVar1;
  if (DAT_2000035e == '\0') {
    cVar2 = *(char *)(param_2 + 2);
    if (cVar2 == 'q') {
      DAT_20006847 = 3;
      FUN_0800a300();
    }
    else {
      if (cVar2 != 'r') {
        if (cVar2 != 's') {
          if (cVar2 == 't') {
            FUN_08008480();
          }
          goto LAB_08010034;
        }
        DAT_20006847 = 3;
        if (DAT_20006842 <= DAT_20006840) {
          DAT_20006840 = DAT_20006840 + 1;
          FUN_0800a4c0();
          goto LAB_08010034;
        }
      }
      DAT_20006847 = 3;
      FUN_0800a3d4();
    }
  }
LAB_08010034:
  if (*(byte *)(param_2 + 2) < 0x75) {
    DAT_2000686c = 0xaa;
    DAT_2000686d = 0x55;
    DAT_2000686e = 0xb0;
    DAT_2000686f = 2;
    DAT_20006870 = 0;
    DAT_20006871 = 8;
    DAT_20006872 = DAT_2000035d;
    DAT_20006873 = DAT_2000035e;
    uVar3 = 0;
    if (DAT_20006842 != 0) {
      uVar4 = FUN_08004162();
      uVar5 = FUN_08004162(DAT_20006840);
      uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x40590000);
      FUN_08003c14((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)uVar4,(int)((ulonglong)uVar4 >> 0x20));
      uVar3 = FUN_080040c8();
    }
    DAT_20006874 = uVar3;
    DAT_20006875 = 0;
    DAT_20006876 = 0;
    DAT_20006877 = 0;
    DAT_20006878 = 0;
    DAT_20006879 = 0;
    DAT_20006868 = 0xf;
    FUN_080074e8(1);
    if (*(byte *)(param_2 + 2) < 0x73) {
      return;
    }
  }
  if (DAT_20006842 < DAT_20006840) {
    FUN_08008480();
    DAT_2000686c = 0xaa;
    DAT_2000686d = 0x55;
    DAT_2000686e = 0xb0;
    DAT_2000686f = 2;
    DAT_20006870 = 0;
    DAT_20006871 = 8;
    DAT_20006872 = 0x74;
    DAT_20006873 = '\0';
    DAT_20006874 = 0;
    DAT_20006875 = 0;
    DAT_20006876 = 0;
    DAT_20006877 = 0;
    DAT_20006878 = 0;
    DAT_20006879 = 0;
    DAT_20006868 = 0xf;
    FUN_080074e8(1);
  }
  return;
}



/* ==== 08010100 FUN_08010100 ==== */

void FUN_08010100(void)

{
  FUN_0800741c(0x76,DAT_200065c8);
  FUN_080073c4(0x78,DAT_200065ca);
  FUN_080073c4(0x79,DAT_200065cb);
  FUN_080073c4(0x7a,DAT_200065cc);
  FUN_080073c4(0x7b,DAT_200065cd);
  return;
}



/* ==== 08010134 FUN_08010134 ==== */

undefined4 FUN_08010134(uint param_1)

{
  byte bVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  bool bVar5;
  bool bVar6;
  undefined8 uVar7;
  
  bVar1 = DAT_200003b7;
  DAT_20000470 = param_1;
  uVar2 = FUN_08004698();
  bVar6 = 0x55 < bVar1;
  bVar5 = bVar1 == 0x56;
  if (bVar5) {
    FUN_0801461c(uVar2,0x46027800);
    if (!bVar6 || bVar5) {
      uVar3 = FUN_08014790(uVar2,0x46027800);
      uVar3 = FUN_08004464(uVar3,0x44b5b0db);
      uVar2 = FUN_08014778(uVar2,0x46027800);
      uVar4 = 0x44b5b0db;
LAB_0801017a:
      uVar2 = FUN_08004464(uVar2,uVar4);
      FUN_08014670(uVar2,uVar3);
      FUN_08004410();
      uVar7 = FUN_08011cc4();
      uVar2 = 0x408f9000;
LAB_08010194:
      FUN_08004168(0,uVar2,(int)uVar7,(int)((ulonglong)uVar7 >> 0x20));
      uVar2 = FUN_08003840();
      goto LAB_08010204;
    }
  }
  else {
    bVar6 = 0x51 < bVar1;
    bVar5 = bVar1 == 0x52;
    if (bVar5) {
      FUN_0801461c(uVar2,0x46027800);
      if (!bVar6 || bVar5) {
        uVar3 = FUN_08014790(uVar2,0x46027800);
        uVar3 = FUN_08004464(uVar3,0x44b9cf91);
        uVar2 = FUN_08014778(uVar2,0x46027800);
        uVar2 = FUN_08004464(uVar2,0x44b9cf91);
        FUN_08014670(uVar2,uVar3);
        FUN_08004410();
        uVar7 = FUN_08011cc4();
        uVar2 = 0x40892800;
        goto LAB_08010194;
      }
    }
    else {
      FUN_0801461c(uVar2,0x46027800);
      if (!bVar6 || bVar5) {
        uVar3 = FUN_08014790(uVar2,0x46027800);
        uVar3 = FUN_08004464(uVar3,0x44b9cf91);
        uVar2 = FUN_08014778(uVar2,0x46027800);
        uVar4 = 0x44b9cf91;
        goto LAB_0801017a;
      }
    }
  }
  uVar2 = DAT_200001e4;
LAB_08010204:
  if ((param_1 < 0x1518) && (DAT_20000480 = DAT_20000480 + 1, 0x32 < DAT_20000480)) {
    DAT_20000480 = 0x32;
    uVar2 = 0;
  }
  return uVar2;
}



/* ==== 08010244 FUN_08010244 ==== */

void FUN_08010244(void)

{
  DAT_40021001 = 0xac;
  DAT_40020405 = 1;
  return;
}



/* ==== 0801025c FUN_0801025c ==== */

void FUN_0801025c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined2 uVar2;
  int iVar3;
  undefined4 uVar4;
  int local_20;
  undefined4 local_1c;
  undefined4 uStack_18;
  
  local_20 = 0;
  local_1c = param_3;
  uStack_18 = param_4;
  switchD_08009298::caseD_4a(2,3);
  DAT_2000034e = 0;
  DAT_20000334 = 0;
  s_C10000FD99_2000039f[0xb] = '\0';
  FUN_0800c2a8();
  FUN_0800c298();
  local_1c = DAT_20000458;
  iVar3 = FUN_080036e0(DAT_20000458,1000);
  if (iVar3 - 1U < 0x1000000) {
    DAT_e000e014 = iVar3 - 1U;
    uVar1 = DAT_e000ed20;
    DAT_e000ed20 = uVar1 & 0xffffff | 0xc0000000;
    DAT_e000e018 = 0;
    DAT_e000e010 = 7;
  }
  FUN_080036e0(local_1c,1000000);
  FUN_08010f54();
  FUN_08006f08();
  FUN_0800836c();
  FUN_0800b018(1);
  FUN_0800afe4(1);
  FUN_0800af4c(0);
  FUN_080075fc(1);
  FUN_0800cb4c(DAT_20000458,0x2580);
  FUN_0800cc24(8);
  DAT_20000254 = 0;
  FUN_08010244();
  FUN_08008b08();
  FUN_08007658(0x3ef,&local_20);
  if (local_20 < 0xc) {
    local_20 = local_20 + 1;
  }
  else {
    local_20 = 1;
  }
  FUN_0800af94(0x3ef);
  FUN_0800a060();
  DAT_20007043 = 3;
  FUN_08010e44();
  DAT_20000254 = 0;
  FUN_0800b150(0);
  FUN_0800a060();
  FUN_0801102c();
  FUN_08011194();
  DAT_200065f2 = 0;
  DAT_2000029e = 0;
  DAT_200002a2 = 0;
  DAT_200002a3 = 0;
  DAT_20000322 = 0;
  DAT_20000326 = 0;
  DAT_20000327 = 0;
  DAT_200002df = DAT_200002df | 8;
  FUN_08009fa4(10);
  FUN_0800b138(0xb,1);
  uVar4 = FUN_0800b0e8(0x14,0x3c,0);
  FUN_0800b138(0xd,uVar4);
  DAT_20000254 = 0;
  FUN_08008480();
  FUN_08011194();
  FUN_08014670(DAT_20006fe0,0x42c80000);
  uVar2 = FUN_08004610();
  uVar4 = FUN_08004698(uVar2);
  FUN_08014670(uVar4,DAT_20000300);
  DAT_200002fc = FUN_08004610();
  FUN_08005e6c();
  FUN_08008b08();
  return;
}



/* ==== 08010464 FUN_08010464 ==== */

void FUN_08010464(int param_1)

{
  int iVar1;
  int iVar2;
  
  if (param_1 == 0) {
    iVar2 = 0xc0;
  }
  else {
    iVar2 = 0x240;
  }
  iVar1 = FUN_0800739c(iVar2);
  if (iVar1 != 0x3460) {
    FUN_0800741c(iVar2 + 2,DAT_20006692);
    FUN_0800741c(iVar2 + 4,DAT_200066c2);
    FUN_0800741c(iVar2 + 6,DAT_200066ac);
    FUN_0800741c(iVar2 + 8,DAT_20000328);
    FUN_0800741c(iVar2 + 10,DAT_20006694);
    FUN_0800741c(iVar2 + 0xc,DAT_200066c4);
    FUN_0800741c(iVar2 + 0xe,DAT_200066ae);
    FUN_0800741c(iVar2 + 0x10,DAT_20000329);
    FUN_0800741c(iVar2 + 0x12,DAT_20006696);
    FUN_0800741c(iVar2 + 0x14,DAT_200066c6);
    FUN_0800741c(iVar2 + 0x16,DAT_200066b0);
    FUN_0800741c(iVar2 + 0x18,DAT_2000032a);
    FUN_0800741c(iVar2 + 0x1a,DAT_20006698);
    FUN_0800741c(iVar2 + 0x1c,DAT_200066c8);
    FUN_0800741c(iVar2 + 0x1e,DAT_200066b2);
    FUN_0800741c(iVar2 + 0x20,DAT_2000032b);
    FUN_0800741c(iVar2 + 0x22,DAT_2000669a);
    FUN_0800741c(iVar2 + 0x24,DAT_200066ca);
    FUN_0800741c(iVar2 + 0x26,DAT_2000032c);
    FUN_0800741c(iVar2 + 0x28,DAT_2000669c);
    FUN_0800741c(iVar2 + 0x2a,DAT_200066cc);
    FUN_0800741c(iVar2 + 0x2c,DAT_2000032d);
    FUN_0800741c(iVar2 + 0x2e,DAT_2000669e);
    FUN_0800741c(iVar2 + 0x30,DAT_200066d0);
    FUN_0800741c(iVar2 + 0x32,DAT_200066b4);
    FUN_0800741c(iVar2 + 0x34,DAT_200066a0);
    FUN_0800741c(iVar2 + 0x36,DAT_200066d2);
    FUN_0800741c(iVar2 + 0x38,DAT_200066b6);
    FUN_0800741c(iVar2 + 0x3a,DAT_200066a2);
    FUN_0800741c(iVar2 + 0x3c,DAT_200066d4);
    FUN_0800741c(iVar2 + 0x3e,DAT_200066b8);
    FUN_0800741c(iVar2 + 0x40,DAT_200066a4);
    FUN_0800741c(iVar2 + 0x42,DAT_200066d6);
    FUN_0800741c(iVar2 + 0x44,DAT_200066ba);
    FUN_08010244();
    FUN_0800741c(iVar2 + 0x46,DAT_200066a6);
    FUN_0800741c(iVar2 + 0x48,DAT_200066d8);
    FUN_0800741c(iVar2 + 0x4a,DAT_200066bc);
    FUN_0800741c(iVar2 + 0x4c,DAT_200066a8);
    FUN_0800741c(iVar2 + 0x4e,DAT_200066aa);
    FUN_0800741c(iVar2 + 0x50,DAT_200066ce);
    FUN_0800741c(iVar2 + 0x52,DAT_2000032e);
    FUN_0800741c(iVar2 + 0x54,DAT_2000032f);
    FUN_0800741c(iVar2 + 100,DAT_20000358);
    FUN_0800741c(iVar2 + 0x66,DAT_2000035a);
    FUN_0800741c(iVar2 + 0x68,DAT_200001b0);
    FUN_0800741c(iVar2 + 0x6a,DAT_200001b2);
    FUN_0800741c(iVar2 + 0x6c,DAT_200002f0);
    FUN_0800741c(iVar2 + 0x6e,DAT_200002ee);
    FUN_0800741c(iVar2 + 0x70,DAT_200066da);
    FUN_0800741c(iVar2 + 0x72,DAT_200066be);
    FUN_0800741c(iVar2 + 0x74,DAT_200066dc);
    FUN_0800741c(iVar2 + 0x76,DAT_200066c0);
    FUN_0800741c(iVar2 + 0x92,DAT_200001d2);
    FUN_0800741c(iVar2,0x3460);
  }
  return;
}



/* ==== 080106f0 FUN_080106f0 ==== */

undefined4 FUN_080106f0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_080079d0();
  if (iVar1 != 0) {
    FUN_08007982(100);
    iVar1 = FUN_08007a52();
    if (iVar1 != 0) {
      FUN_08007982(param_1);
      FUN_08007a52();
      FUN_08007982(param_2);
      FUN_08007a52();
      FUN_08007a1e();
      return 1;
    }
  }
  FUN_08007a1e();
  return 0;
}



/* ==== 08010730 FUN_08010730 ==== */

undefined4 FUN_08010730(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_080106f0(0x60,DAT_200001c4);
  uVar2 = 0;
  if ((((iVar1 != 0) && (iVar1 = FUN_080106f0(0x50,DAT_200001c5), uVar2 = 0, iVar1 != 0)) &&
      (iVar1 = FUN_080106f0(0x40,DAT_200001c6), uVar2 = 0, iVar1 != 0)) &&
     (((iVar1 = FUN_080106f0(0x20,DAT_200001c7), uVar2 = 0, iVar1 != 0 && (iVar1 = FUN_080106f0(0x10,DAT_200001c8), uVar2 = 0, iVar1 != 0)) &&
      (iVar1 = FUN_080106f0(0,DAT_200001c9), uVar2 = 0, iVar1 != 0)))) {
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 08010784 FUN_08010784 ==== */

void FUN_08010784(ushort *param_1,int param_2,int param_3)

{
  undefined1 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  uint uVar4;
  int iVar5;
  int extraout_r1;
  uint uVar6;
  uint uVar7;
  undefined8 uVar8;
  int local_30;
  undefined4 *local_2c;
  uint local_28;
  ushort *puStack_20;
  int local_1c;
  int local_18;
  
  local_30 = 0;
  if (DAT_200001f4 == '\0') {
    return;
  }
  puStack_20 = param_1;
  local_1c = param_2;
  local_18 = param_3;
  if (param_2 == 0) {
    FUN_080036e0(*param_1 & 0x7fff);
    uVar7 = extraout_r1 * 0x30;
  }
  else {
    uVar7 = (uint)(ushort)(((*param_1 & 0x7fff) + 600) * 0x30);
  }
  if ((DAT_200001f5 == '\0') || (local_18 == 0)) {
    DAT_200001f5 = '\x01';
    DAT_200001f6 = 0;
    FUN_08008b08();
    FUN_08007658(0x3f0,&local_30);
    if ((local_30 < 0) || (0x13 < local_30)) {
      local_30 = 1;
    }
    else {
      local_30 = local_30 + 1;
    }
    FUN_0800af94(0x3f0,local_30);
    FUN_08009a58();
    uVar1 = FUN_08006e7c(DAT_200001c4);
    (&DAT_200066e8)[DAT_200001f6] = uVar1;
    DAT_200001f6 = DAT_200001f6 + 1;
    uVar1 = FUN_08006e7c(DAT_200001c5);
    (&DAT_200066e8)[DAT_200001f6] = uVar1;
    DAT_200001f6 = DAT_200001f6 + 1;
    uVar1 = FUN_08006e7c(DAT_200001c6);
    (&DAT_200066e8)[DAT_200001f6] = uVar1;
    DAT_200001f6 = DAT_200001f6 + 1;
    uVar1 = FUN_08006e7c(DAT_200001c7);
    (&DAT_200066e8)[DAT_200001f6] = uVar1;
    DAT_200001f6 = DAT_200001f6 + 1;
    uVar1 = FUN_08006e7c(DAT_200001c8);
    (&DAT_200066e8)[DAT_200001f6] = uVar1;
    DAT_200001f6 = DAT_200001f6 + 1;
    uVar1 = FUN_08006e7c(DAT_200001c9);
    (&DAT_200066e8)[DAT_200001f6] = uVar1;
    uVar4 = DAT_200001f6 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (undefined1)DAT_200065d2;
    uVar2 = DAT_200002f6;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)((ushort)DAT_200002f6 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)uVar2;
    uVar2 = DAT_200002e6;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)((ushort)DAT_200002e6 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)uVar2;
    local_2c = &DAT_200065f4;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = DAT_20006608;
    uVar2 = DAT_200002f2;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)((ushort)DAT_200002f2 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)uVar2;
    uVar2 = DAT_200002f4;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)((ushort)DAT_200002f4 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)uVar2;
    uVar2 = DAT_20006668;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)((ushort)DAT_20006668 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)uVar2;
    uVar2 = DAT_2000666a;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)((ushort)DAT_2000666a >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)uVar2;
    uVar2 = DAT_20006670;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)((ushort)DAT_20006670 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)uVar2;
    uVar2 = DAT_20006672;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)((ushort)DAT_20006672 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)uVar2;
    uVar6 = (uint)DAT_20006674;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)(uVar6 * 10 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)(uVar6 * 10);
    uVar2 = DAT_20006678;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)((ushort)DAT_20006678 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)uVar2;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = DAT_2000667e;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = DAT_2000667f;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = DAT_20006682;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = DAT_20006683;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = DAT_20006684;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = DAT_20006680;
    uVar2 = DAT_2000667a;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)((ushort)DAT_2000667a >> 8);
    uVar4 = uVar4 + 1;
    (&DAT_200066e8)[uVar4 & 0xff] = (char)uVar2;
    DAT_200001f6 = (char)uVar4 + 1;
    uVar2 = FUN_08012024(&DAT_08014996,0xd,4);
    uVar4 = (uint)DAT_200001f6;
    (&DAT_200066e8)[uVar4] = (char)((ushort)uVar2 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (char)uVar2;
    local_28 = uVar4 + 1 & 0xff;
    uVar8 = FUN_08004162(DAT_200065b4);
    FUN_08004168((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0x47ae147b,0x3f847ae1);
    uVar1 = FUN_080040c8();
    (&DAT_200066e8)[local_28] = uVar1;
    local_28 = local_28 + 1 & 0xff;
    uVar8 = FUN_08004162(DAT_200065ce);
    FUN_08004168((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0x9999999a,0x3fb99999);
    uVar1 = FUN_080040c8();
    (&DAT_200066e8)[local_28] = uVar1;
    uVar4 = local_28 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = DAT_200003f8;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = DAT_200003f9;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = DAT_200003fa;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = *(undefined1 *)((int)local_2c + 0x1e);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = (undefined1)DAT_200066de;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = *(undefined1 *)((int)local_2c + 0x1f);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066e8)[uVar4] = DAT_20006614;
    uVar4 = uVar4 + 1;
    (&DAT_200066e8)[uVar4 & 0xff] = DAT_20006615;
    DAT_200001f6 = (char)uVar4 + 1;
    if (local_18 == 0) {
      for (uVar4 = 0; uVar4 < DAT_200001f6; uVar4 = uVar4 + 1 & 0xff) {
        disableIRQinterrupts();
        iVar5 = (*DAT_2000024c)(uVar7 + uVar4,(&DAT_200066e8)[uVar4]);
        if (iVar5 == 0) {
          DAT_200001f4 = 0;
          DAT_200001f5 = 0;
          DAT_200001f7 = 0;
          return;
        }
        enableIRQinterrupts();
        FUN_08010f64(3000);
        DAT_200001f7 = DAT_200001f7 + 1;
      }
      goto LAB_08010a4a;
    }
  }
  iVar5 = (*DAT_2000024c)(uVar7 + DAT_200001f7,(&DAT_200066e8)[DAT_200001f7]);
  if (iVar5 == 0) {
    DAT_200001f4 = 0;
    DAT_200001f5 = 0;
    DAT_200001f7 = 0;
    return;
  }
  DAT_200001f7 = DAT_200001f7 + 1;
LAB_08010a4a:
  if (DAT_200001f6 <= DAT_200001f7) {
    DAT_200001f4 = '\0';
    DAT_200001f7 = 0;
    DAT_200001f5 = '\0';
    uVar3 = *param_1 + 1;
    *param_1 = uVar3;
    if (local_1c == 0) {
      if (0x7ffe < (uVar3 & 0x7fff)) {
        *param_1 = 0;
      }
      FUN_0800741c(0x14,*param_1);
    }
    else if ((uVar3 & 0x7fff) != 0) {
      *param_1 = 0x8000;
    }
  }
  return;
}



/* ==== 08010b18 FUN_08010b18 ==== */

short FUN_08010b18(byte *param_1,int param_2)

{
  short sVar1;
  bool bVar2;
  
  sVar1 = 0;
  while (bVar2 = param_2 != 0, param_2 = param_2 + -1, bVar2) {
    DAT_40021001 = 0xac;
    sVar1 = (ushort)*param_1 + sVar1;
    param_1 = param_1 + 1;
  }
  return sVar1;
}



/* ==== 08010b38 FUN_08010b38 ==== */

void FUN_08010b38(void)

{
  FUN_0800a032();
  FUN_0800af38(8);
  FUN_08009fd8();
  FUN_0800af38(8);
  FUN_0800a048();
  FUN_0800af38(8);
  FUN_08009fe4();
  FUN_0800af38(8);
  return;
}



/* ==== 08010b64 __ARM_common_switch8 ==== */

/* WARNING: This is an inlined function */

void __ARM_common_switch8(void)

{
  uint in_r3;
  uint uVar1;
  int unaff_lr;
  
  uVar1 = (uint)*(byte *)(unaff_lr + -1);
  if (in_r3 < *(byte *)(unaff_lr + -1)) {
    uVar1 = in_r3;
  }
                    /* WARNING: Could not recover jumptable at 0x08010b7c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(unaff_lr + (uint)*(byte *)(unaff_lr + uVar1) * 2))();
  return;
}



/* ==== 08010b80 FUN_08010b80 ==== */

uint FUN_08010b80(int param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  if ((param_2 & 0xfffff) != 0 || param_1 != 0) {
    uVar1 = 4;
  }
  if ((param_2 & 0x7fffffff) >> 0x14 != 0) {
    uVar1 = uVar1 | 1;
  }
  if ((param_2 & 0x7fffffff) >> 0x14 == 0x7ff) {
    uVar1 = uVar1 | 2;
  }
  if (uVar1 == 1) {
    uVar1 = 5;
  }
  return uVar1;
}



/* ==== 08010bac FUN_08010bac ==== */

void FUN_08010bac(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08010bc4 FUN_08010bc4 ==== */

void FUN_08010bc4(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08010bdc FUN_08010bdc ==== */

void FUN_08010bdc(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08010bf4 FUN_08010bf4 ==== */

void FUN_08010bf4(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08010c0c FUN_08010c0c ==== */

void FUN_08010c0c(uint param_1,uint param_2)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  
  iVar4 = (param_1 & 3) << 3;
  uVar3 = 0xff << iVar4;
  uVar2 = ((param_2 & 3) << 6) << iVar4;
  if ((int)param_1 < 0) {
    uVar5 = (param_1 & 0xf) - 8 & 0xfffffffc;
    *(uint *)(&DAT_e000ed1c + uVar5) = *(uint *)(&DAT_e000ed1c + uVar5) & ~uVar3 | uVar2;
    return;
  }
  puVar1 = (uint *)((int)&DAT_e000e400 + (param_1 & 0xfffffffc));
  *puVar1 = *puVar1 & ~uVar3 | uVar2;
  return;
}



/* ==== 08010c50 FUN_08010c50 ==== */

void FUN_08010c50(void)

{
  DataSynchronizationBarrier(0xf);
  DAT_e000ed0c = 0x5fa0004;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08010c6c FUN_08010c6c ==== */

void FUN_08010c6c(void)

{
  DataSynchronizationBarrier(0xf);
  DAT_e000ed0c = 0x5fa0004;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08010c88 FUN_08010c88 ==== */

void FUN_08010c88(undefined4 *param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined8 uVar2;
  undefined4 uVar3;
  
  uVar2 = *(undefined8 *)(param_1 + param_2 * 2 + -2);
  uVar3 = param_4;
  while( true ) {
    uVar1 = (undefined4)((ulonglong)uVar2 >> 0x20);
    param_2 = param_2 - 1;
    if ((param_2 & 0xfffffff9) == 0) break;
    uVar2 = FUN_08004168((int)uVar2,uVar1,param_3,param_4,uVar3);
    uVar2 = FUN_08003bb4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),param_1[param_2 * 2 + -2],(param_1 + param_2 * 2 + -2)[1]);
  }
  if (param_2 != 2) {
    if (param_2 != 4) {
      if (param_2 != 6) {
        return;
      }
      uVar2 = FUN_08004168((int)uVar2,uVar1,param_3,param_4,uVar3);
      uVar2 = FUN_08003bb4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),param_1[10],param_1[0xb]);
      uVar2 = FUN_08004168((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),param_3,param_4);
      uVar2 = FUN_08003bb4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),param_1[8],param_1[9]);
    }
    uVar2 = FUN_08004168((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),param_3,param_4,uVar3);
    uVar2 = FUN_08003bb4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),param_1[6],param_1[7]);
    uVar2 = FUN_08004168((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),param_3,param_4);
    uVar2 = FUN_08003bb4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),param_1[4],param_1[5]);
  }
  uVar2 = FUN_08004168((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),param_3,param_4,uVar3);
  uVar2 = FUN_08003bb4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),param_1[2],param_1[3]);
  uVar2 = FUN_08004168((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),param_3,param_4);
  FUN_08003bb4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),*param_1,param_1[1]);
  return;
}



/* ==== 08010d34 FUN_08010d34 ==== */

void FUN_08010d34(void)

{
  FUN_08003c14(0,0x3ff00000,0,0);
  return;
}



/* ==== 08010d48 FUN_08010d48 ==== */

void FUN_08010d48(undefined4 param_1,undefined4 param_2)

{
  FUN_080043b0(param_1,param_2,1);
  return;
}



/* ==== 08010d52 FUN_08010d52 ==== */

void FUN_08010d52(void)

{
  FUN_08003c14(0,0,0,0);
  return;
}



/* ==== 08010d64 FUN_08010d64 ==== */

void FUN_08010d64(void)

{
  FUN_080043b0(0,0x70000000,0x301);
  return;
}



/* ==== 08010d78 FUN_08010d78 ==== */

void FUN_08010d78(void)

{
  FUN_080043b0(0,0x10000000);
  return;
}



/* ==== 08010d8c FUN_08010d8c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08010d8c(short param_1)

{
  short sVar1;
  
  sVar1 = FUN_080036f4((short)(_DAT_08500c6c - param_1) * 0x3c,(int)_DAT_08500c6c - (int)_DAT_08500c68);
  return (int)(short)(sVar1 + 0x19);
}



/* ==== 08010db4 vec22_08010db4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec22_08010db4(void)

{
  DAT_40006058 = 0;
  *DAT_20000050 = DAT_4004500f;
  DAT_20000050 = DAT_20000050 + 1;
  *DAT_20000054 = _DAT_4004500e;
  DAT_20000054 = DAT_20000054 + 1;
  DAT_20000058 = DAT_20000058 + 1;
  DAT_2000004c = FUN_08010d8c((int)_DAT_4004500e);
  return;
}



/* ==== 08010df4 FUN_08010df4 ==== */

void FUN_08010df4(void)

{
  int iVar1;
  undefined1 auStack_28 [36];
  
  FUN_080036dc(auStack_28,0x20);
  iVar1 = FUN_08011384(3,auStack_28,0x20);
  DAT_2000704a = (undefined1)iVar1;
  if (iVar1 == 0) {
    FUN_080115ec(auStack_28,0x20,3);
    iVar1 = FUN_08011384(4,auStack_28,0x20);
    if (iVar1 == 0) {
      FUN_080115ec(auStack_28,0x20,4);
      FUN_080110ec();
      FUN_0801113c();
    }
  }
  return;
}



/* ==== 08010e44 FUN_08010e44 ==== */

void FUN_08010e44(void)

{
  if (DAT_20007043 == '\x01') {
    FUN_08011a00();
    DAT_20007043 = 2;
  }
  else {
    if (DAT_20007043 != '\x03') {
      return;
    }
    FUN_08011888();
    FUN_08011b4c(1);
    DAT_20007043 = 0;
  }
  return;
}



/* ==== 08010e70 FUN_08010e70 ==== */

void FUN_08010e70(void)

{
  int iVar1;
  undefined1 auStack_28 [32];
  
  FUN_080036dc(auStack_28,0x20);
  iVar1 = FUN_08011384(5,auStack_28,0x20);
  if (iVar1 != 0) {
    return;
  }
  FUN_08011910(auStack_28,0x20);
  if ((DAT_20007004 < 0x42a00001) && (DAT_20007008 < 0xc1a00001)) {
    DAT_2000701b = 0;
    DAT_2000701e = 0;
  }
  else {
    if (DAT_2000701e < 3) {
      DAT_2000701e = DAT_2000701e + 1;
      return;
    }
    if (DAT_2000701e != 3) {
      return;
    }
    DAT_2000701b = 1;
  }
  return;
}



/* ==== 08010ed8 FUN_08010ed8 ==== */

undefined4 FUN_08010ed8(undefined2 *param_1,char *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (*param_2 == '~') {
    uVar1 = FUN_08011f5e(param_2 + 9);
    if (((~((uVar1 >> 8) + (uVar1 >> 4) + uVar1) + 1 & 0xf) == uVar1 >> 0xc) && (uVar1 = uVar1 & 0xfff, uVar1 + 0x12 < 0xfb)) {
      for (uVar2 = 0; uVar2 < uVar1 + 0xc; uVar2 = uVar2 + 1 & 0xff) {
        uVar3 = (byte)param_2[uVar2 + 1] + uVar3 & 0xffff;
      }
      uVar2 = FUN_08011f5e(param_2 + uVar1 + 0xd);
      if (uVar2 == (~uVar3 + 1 & 0xffff)) {
        *param_1 = (short)uVar1;
        return 1;
      }
    }
  }
  return 0;
}



/* ==== 08010f44 FUN_08010f44 ==== */

void FUN_08010f44(int param_1)

{
  DAT_20000034 = param_1;
  do {
  } while (0 < param_1);
  return;
}



/* ==== 08010f54 FUN_08010f54 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08010f54(undefined4 param_1)

{
  DAT_20000038 = param_1;
  _DAT_20000000 = 1;
  return;
}



/* ==== 08010f64 FUN_08010f64 ==== */

void FUN_08010f64(int param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = 0;
  iVar1 = DAT_e000e014;
  uVar3 = DAT_e000e018;
  do {
    do {
      uVar2 = DAT_e000e018;
    } while (uVar2 == uVar3);
    if (uVar2 < uVar3) {
      iVar5 = -uVar2;
    }
    else {
      iVar5 = iVar1 - uVar2;
    }
    uVar4 = uVar3 + iVar5 + uVar4;
    uVar3 = uVar2;
  } while (uVar4 < (uint)(DAT_20000038 * param_1));
  return;
}



/* ==== 08010f98 FUN_08010f98 ==== */

void FUN_08010f98(byte *param_1,uint param_2)

{
  uint uVar1;
  
  DAT_20007019 = *param_1 & 3;
  DAT_20007016 = 0;
  DAT_20007018 = 0;
  for (uVar1 = 0; uVar1 < param_2 >> 5; uVar1 = uVar1 + 1 & 0xff) {
    DAT_20007016 = DAT_20007016 | (byte)(((param_1[uVar1 * 8] & 0x1f) >> 4) << uVar1) |
                   (byte)(((param_1[uVar1 * 8] & 0x3f) >> 5) << (uVar1 + 4 & 0xff));
    DAT_20007018 = DAT_20007018 | (byte)(((param_1[uVar1 * 8 + 1] & 3) >> 1) << (uVar1 + 4 & 0xff));
  }
  DAT_20007018 = DAT_20007018 | param_1[1] & 1;
  DAT_20007017 = *param_1 >> 1 & 6;
  uVar1 = (param_1[1] & 0x7f) >> 6 | (uint)(*param_1 >> 7) << 1;
  DAT_2000701a = (char)uVar1;
  if (((*param_1 >> 1 & 6) != 0 || DAT_20007016 != 0) || (DAT_20007018 != 0 || uVar1 != 0)) {
    DAT_20007014 = 1;
  }
  return;
}



/* ==== 0801102c FUN_0801102c ==== */

void FUN_0801102c(void)

{
  char cVar1;
  uint uVar2;
  char cVar3;
  
  uVar2 = 0;
  cVar3 = '\0';
  do {
    cVar1 = cVar3;
    if ((1 << uVar2 & 0x820820U) == 0) {
      cVar1 = cVar3 + '\x01';
    }
    if (cVar3 != cVar1) {
      (&DAT_20007027)[uVar2] = cVar1;
    }
    uVar2 = uVar2 + 1 & 0xff;
    cVar3 = cVar1;
  } while (uVar2 < 0x18);
  return;
}



/* ==== 0801107c FUN_0801107c ==== */

void FUN_0801107c(int param_1,uint param_2)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  
  uVar6 = 0;
  for (uVar3 = 0; uVar4 = (undefined4)((ulonglong)uVar6 >> 0x20), uVar3 < param_2 >> 3; uVar3 = uVar3 + 1 & 0xff) {
    uVar1 = uVar3 * 8 + 2 & 0xff;
    uVar5 = FUN_08004a78(*(undefined1 *)(param_1 + uVar1),*(undefined1 *)(param_1 + uVar1 + 1));
    uVar5 = FUN_08003c14((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x408f4000);
    uVar2 = FUN_08003840();
    (&DAT_20006fd0)[uVar3] = uVar2;
    uVar6 = FUN_08003bb4((int)uVar6,uVar4,(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
  }
  DAT_20006fe0 = FUN_08003840((int)uVar6,uVar4);
  return;
}



/* ==== 080110ec FUN_080110ec ==== */

void FUN_080110ec(void)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  
  uVar1 = 1;
  DAT_20006fc8 = DAT_20006f78;
  do {
    bVar2 = false;
    bVar3 = uVar1 == 0;
    FUN_08014720((&DAT_20006f78)[uVar1],DAT_20006fc8);
    if (!bVar2 || bVar3) {
      DAT_20006fc8 = (&DAT_20006f78)[uVar1];
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x14);
  return;
}



/* ==== 0801113c FUN_0801113c ==== */

void FUN_0801113c(void)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  
  uVar1 = 1;
  DAT_20006fcc = DAT_20006f78;
  do {
    bVar2 = false;
    bVar3 = uVar1 == 0;
    FUN_08014720(DAT_20006fcc,(&DAT_20006f78)[uVar1]);
    if (!bVar2 || bVar3) {
      DAT_20006fcc = (&DAT_20006f78)[uVar1];
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x14);
  return;
}



/* ==== 08011164 FUN_08011164 ==== */

undefined4 FUN_08011164(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 auStack_28 [36];
  
  FUN_080036dc(auStack_28,0x20);
  FUN_080119c8();
  iVar1 = FUN_08011384(2,auStack_28,0x20);
  if ((iVar1 != 0) || (iVar1 = FUN_080119da(auStack_28,0x20), uVar2 = 0, iVar1 != 0)) {
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 08011194 FUN_08011194 ==== */

void FUN_08011194(void)

{
  undefined4 in_r3;
  undefined4 uStack_8;
  
  uStack_8 = in_r3;
  FUN_080118b8(&uStack_8);
  return;
}



/* ==== 080111a0 FUN_080111a0 ==== */

void FUN_080111a0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  uint uVar2;
  undefined *puVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  undefined4 uVar8;
  char cVar9;
  undefined8 uVar10;
  
  uVar2 = (uint)CONCAT11(*(undefined1 *)(param_1 + 4),*(undefined1 *)(param_1 + 5));
  if (uVar2 < 0xfff6) {
    cVar9 = 0x13 < uVar2;
    if ((bool)cVar9) goto LAB_08011232;
    uVar5 = (uint)DAT_200003de;
    uVar6 = uVar5 + 1;
    uVar7 = uVar6 & 0xff;
    DAT_200003de = (byte)uVar6;
    if ((int)uVar2 <= *(int *)(&DAT_20000430 + uVar5 * 4) + 6) {
      uVar2 = FUN_080036e0(uVar2,3,*(int *)(&DAT_20000430 + uVar5 * 4) + 6,&DAT_200003dc,param_4);
    }
    *(uint *)(&DAT_2000042c + uVar7 * 4) = uVar2;
    cVar9 = '\0';
    if (uVar7 < 5) goto LAB_08011232;
    DAT_200003de = 0;
    puVar3 = &DAT_20000430;
  }
  else {
    uVar5 = (uint)DAT_200003df;
    uVar6 = uVar5 + 1;
    uVar7 = uVar6 & 0xff;
    DAT_200003df = (byte)uVar6;
    if (*(int *)(&DAT_20000444 + uVar5 * 4) + -5 <= (int)uVar2) {
      cVar9 = (uVar2 + 0xffff & 1) != 0;
      uVar2 = uVar2 + 0xffff >> 1;
      DAT_200003df = 1;
      DAT_20000448 = uVar2;
      goto LAB_08011232;
    }
    *(uint *)(&DAT_20000440 + uVar7 * 4) = uVar2;
    cVar9 = '\0';
    if (uVar7 < 5) goto LAB_08011232;
    DAT_200003df = 0;
    puVar3 = &DAT_20000444;
  }
  cVar9 = '\0';
  uVar1 = FUN_08011f40(puVar3,5);
  uVar2 = (uint)uVar1;
LAB_08011232:
  uVar10 = FUN_08004152((int)(short)uVar2);
  uVar10 = FUN_08004168((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0x5c28f5c3,0x4022028f);
  uVar10 = FUN_08003c14((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0,0x408f4000);
  uVar8 = (undefined4)((ulonglong)uVar10 >> 0x20);
  uVar4 = (undefined4)uVar10;
  FUN_080144d4(uVar4,uVar8,0x33333333,0x3fd33333);
  if (cVar9 == '\0') {
    DAT_20007042 = 2;
  }
  else {
    FUN_08014470(uVar4,uVar8,0x33333333,0xbfd33333);
    if (cVar9 == '\0') {
      DAT_20007042 = 1;
    }
    else {
      DAT_20007042 = 0;
    }
  }
  DAT_2000700c = FUN_08003840(uVar4,uVar8);
  FUN_08014670(DAT_2000700c,0xc47a0000);
  FUN_0800b088();
  return;
}



/* ==== 080112b4 FUN_080112b4 ==== */

void FUN_080112b4(void)

{
  FUN_0801102c();
  FUN_08008d70(&DAT_20007040,0,0x14);
  return;
}



/* ==== 080112cc FUN_080112cc ==== */

void FUN_080112cc(undefined4 param_1)

{
  FUN_08011578(param_1,0);
  return;
}



/* ==== 080112d8 FUN_080112d8 ==== */

void FUN_080112d8(undefined4 param_1)

{
  FUN_08011578(param_1,0,1);
  return;
}



/* ==== 080112e4 FUN_080112e4 ==== */

undefined4 FUN_080112e4(int param_1,undefined1 *param_2,uint param_3)

{
  undefined1 uVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  undefined1 local_48 [32];
  undefined *local_28;
  undefined1 auStack_24 [4];
  int local_20;
  undefined1 *puStack_1c;
  uint uStack_18;
  
  if (param_3 == 8) {
    iVar4 = 1;
  }
  else {
    iVar4 = 0x32;
  }
  local_20 = param_1;
  puStack_1c = param_2;
  uStack_18 = param_3;
  FUN_08009258(1,6);
  FUN_08010f64(iVar4);
  uVar3 = 0;
  local_28 = &DAT_08014a0c + local_20 * 4;
  do {
    FUN_0800a0a4(local_28[uVar3],iVar4);
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 4);
  for (uVar3 = 0; uVar3 < param_3; uVar3 = uVar3 + 1 & 0xff) {
    uVar1 = FUN_0800a0a4(0xff,iVar4);
    local_48[uVar3] = uVar1;
  }
  FUN_08010f64(iVar4);
  switchD_08009298::caseD_4a(1,6);
  FUN_08010f64(iVar4 << 1);
  iVar4 = FUN_08011bf8(local_48,param_3,auStack_24);
  if (iVar4 == 0) {
    for (uVar3 = 0; uVar3 < param_3; uVar3 = uVar3 + 1 & 0xff) {
      *param_2 = local_48[uVar3];
      param_2 = param_2 + 1;
    }
    uVar2 = 0;
  }
  else {
    uVar2 = 0xff;
  }
  return uVar2;
}



/* ==== 08011384 FUN_08011384 ==== */

undefined4 FUN_08011384(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  byte bVar2;
  
  bVar2 = 0;
  do {
    iVar1 = FUN_080112e4(param_1,param_2,param_3);
    if (iVar1 == 0) {
      return 0;
    }
    bVar2 = bVar2 + 1;
  } while (bVar2 < 3);
  return 5;
}



/* ==== 080113a8 FUN_080113a8 ==== */

undefined4 FUN_080113a8(int param_1,undefined1 *param_2,uint param_3)

{
  undefined1 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined1 auStack_4d [5];
  undefined1 local_48 [32];
  int local_28;
  uint local_24;
  int local_20;
  undefined1 *puStack_1c;
  uint uStack_18;
  
  local_20 = param_1;
  puStack_1c = param_2;
  uStack_18 = param_3;
  FUN_080036dc(local_48,0x20);
  if (param_3 == 8) {
    local_28 = 1;
  }
  else {
    local_28 = 0x32;
    if (param_3 == 1) {
      local_48[0] = *param_2;
      goto LAB_0801140a;
    }
  }
  local_24 = param_3 >> 3;
  for (uVar5 = 0; uVar5 < local_24; uVar5 = uVar5 + 1 & 0xff) {
    uVar2 = 0;
    iVar3 = local_24 - uVar5;
    do {
      uVar1 = *param_2;
      uVar4 = iVar3 * 8 + -8 + uVar2 & 0xff;
      uVar2 = uVar2 + 1 & 0xff;
      param_2 = param_2 + 1;
      local_48[uVar4] = uVar1;
    } while (uVar2 < 6);
    FUN_08011bb8(auStack_4d + uVar4,6);
  }
LAB_0801140a:
  FUN_08009258(1,6);
  local_24 = local_28 << 1;
  FUN_08010f64();
  uVar5 = 0;
  iVar3 = local_20 * 4;
  do {
    FUN_0800a0a4((&DAT_08014a0c)[uVar5 + iVar3],local_28);
    FUN_08010f64(local_28);
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 4);
  for (uVar5 = 0; uVar5 < param_3; uVar5 = uVar5 + 1 & 0xff) {
    FUN_0800a0a4(local_48[uVar5],local_28);
    FUN_08010f64(local_28);
  }
  FUN_08010f64(local_28);
  switchD_08009298::caseD_4a(1,6);
  FUN_08010f64(local_24);
  return 0;
}



/* ==== 08011474 FUN_08011474 ==== */

undefined4 FUN_08011474(int param_1,int param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  byte bVar4;
  char local_48 [32];
  undefined4 local_28;
  int local_20;
  int local_1c;
  undefined4 local_18;
  
  local_20 = param_1;
  local_1c = param_2;
  local_18 = param_3;
  FUN_080036dc(local_48,0x20);
  bVar4 = 0;
  do {
    iVar1 = FUN_080113a8(local_20,local_1c,local_18,local_48 + 0x34);
    if (iVar1 == 0) {
      if (local_20 == 0) {
        local_28 = 6;
      }
      else if (local_20 == 1) {
        local_28 = 7;
      }
      iVar1 = FUN_08011384(local_28,local_48,local_18);
      if (iVar1 == 0) {
        uVar3 = 0;
        do {
          if (local_18 >> 3 <= uVar3) {
            return 0;
          }
          uVar2 = 0;
          do {
            if (*(char *)(uVar3 * 6 + local_1c + uVar2) != local_48[uVar3 * 8 + uVar2]) goto LAB_080114e8;
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 6);
          uVar3 = uVar3 + 1 & 0xff;
        } while( true );
      }
    }
LAB_080114e8:
    bVar4 = bVar4 + 1;
    if (2 < bVar4) {
      return 5;
    }
  } while( true );
}



/* ==== 080114f4 FUN_080114f4 ==== */

undefined4 FUN_080114f4(int param_1,int param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  byte bVar4;
  char local_48 [32];
  undefined4 local_28;
  int local_20;
  int local_1c;
  undefined4 local_18;
  
  local_20 = param_1;
  local_1c = param_2;
  local_18 = param_3;
  FUN_080036dc(local_48,0x20);
  bVar4 = 0;
  do {
    disableIRQinterrupts();
    iVar1 = FUN_080113a8(local_20,local_1c,local_18,local_48 + 0x34);
    enableIRQinterrupts();
    if (iVar1 == 0) {
      if (local_20 == 0) {
        local_28 = 6;
      }
      else if (local_20 == 1) {
        local_28 = 7;
      }
      iVar1 = FUN_08011384(local_28,local_48,local_18);
      if (iVar1 == 0) {
        uVar3 = 0;
        do {
          if (local_18 >> 3 <= uVar3) {
            return 0;
          }
          uVar2 = 0;
          do {
            if (*(char *)(uVar3 * 6 + local_1c + uVar2) != local_48[uVar3 * 8 + uVar2]) goto LAB_0801156c;
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 6);
          uVar3 = uVar3 + 1 & 0xff;
        } while( true );
      }
    }
LAB_0801156c:
    bVar4 = bVar4 + 1;
    if (2 < bVar4) {
      return 5;
    }
  } while( true );
}



/* ==== 08011578 FUN_08011578 ==== */
/* failed */

/* ==== 080115ec FUN_080115ec ==== */

void FUN_080115ec(int param_1,uint param_2,int param_3)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  undefined8 uVar8;
  int iVar9;
  
  uVar2 = param_2 >> 3;
  iVar9 = param_1;
  for (uVar7 = 0; uVar7 < uVar2; uVar7 = uVar7 + 1 & 0xff) {
    uVar6 = 0;
    do {
      if (param_3 == 3) {
        cVar1 = (&DAT_20007027)[uVar7 * 6 + uVar6];
      }
      else {
        cVar1 = (&DAT_2000702a)[uVar7 * 6 + uVar6];
      }
      if (cVar1 != '\0') {
        uVar3 = (uint)(byte)(cVar1 - 1);
        uVar4 = uVar7 * 8 + uVar6 * 2 & 0xff;
        uVar8 = FUN_08004a5c(*(undefined1 *)(param_1 + uVar4),*(undefined1 *)(param_1 + uVar4 + 1));
        FUN_08003c14((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0,0x412e8480,uVar2,uVar3,iVar9,param_2);
        uVar5 = FUN_08003840();
        (&DAT_20006f78)[uVar3] = uVar5;
      }
      uVar6 = uVar6 + 1 & 0xff;
    } while (uVar6 < 3);
  }
  return;
}



/* ==== 0801166c FUN_0801166c ==== */

void FUN_0801166c(int param_1,undefined4 param_2)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  short asStack_48 [2];
  undefined1 auStack_44 [52];
  
  uVar2 = param_1 * 0x19;
  DAT_2000041a = DAT_2000041a & 0xf;
  if (uVar2 < 0x640) {
    if (uVar2 < 900) {
      if (uVar2 < 500) goto LAB_080116a8;
      bVar1 = 0x10;
    }
    else {
      bVar1 = 0x20;
    }
  }
  else {
    bVar1 = 0x30;
  }
  DAT_2000041a = DAT_2000041a | bVar1;
LAB_080116a8:
  FUN_08007680(asStack_48);
  if ((int)((uint)DAT_20000418 << 0x18) < 0) {
    uVar3 = FUN_08004688((int)asStack_48[0]);
    uVar4 = DAT_200003f4;
  }
  else {
    uVar3 = FUN_08004688((int)asStack_48[0]);
    uVar4 = DAT_200003f0;
  }
  FUN_08004464(uVar3,uVar4);
  bVar1 = FUN_08004610();
  if (bVar1 < 0xf) {
    if (bVar1 != 0) {
      DAT_2000041a = DAT_2000041a & 0xf0 | bVar1;
    }
  }
  else {
    DAT_2000041a = DAT_2000041a & 0xf0 | 0xf;
  }
  FUN_080032d4(auStack_44,"scurr %x %d %x  %d ",DAT_2000041a,param_2);
  FUN_0800cd8c(auStack_44,0x32);
  FUN_08011b28();
  return;
}



/* ==== 08011738 FUN_08011738 ==== */

void FUN_08011738(int param_1,int param_2)

{
  uint uVar1;
  byte bVar2;
  byte bVar3;
  
  uVar1 = 0;
  do {
    if (param_1 == 0x12) {
      if (param_2 != 0) {
        bVar2 = (&DAT_20000400)[uVar1 * 6];
        bVar3 = 0x80;
        goto LAB_08011776;
      }
      bVar2 = (&DAT_20000400)[uVar1 * 6] & 0x7f;
LAB_0801179c:
      (&DAT_20000400)[uVar1 * 6] = bVar2;
    }
    else {
      if (param_1 == 0x17) {
        if (param_2 == 0) {
          bVar2 = (&DAT_20000400)[uVar1 * 6];
          bVar3 = 0xfb;
LAB_0801179a:
          bVar2 = bVar2 & bVar3;
          goto LAB_0801179c;
        }
        bVar2 = (&DAT_20000400)[uVar1 * 6];
        bVar3 = 4;
LAB_08011776:
        bVar2 = bVar2 | bVar3;
        goto LAB_0801179c;
      }
      if (param_1 == 0x18) {
        if (param_2 == 0) {
          bVar2 = (&DAT_20000400)[uVar1 * 6];
          bVar3 = 0xef;
          goto LAB_0801179a;
        }
        bVar2 = (&DAT_20000400)[uVar1 * 6];
        bVar3 = 0x10;
        goto LAB_08011776;
      }
      if (param_1 == 0x19) {
        if (param_2 == 0) {
          bVar2 = (&DAT_20000400)[uVar1 * 6];
          bVar3 = 0xf7;
          goto LAB_0801179a;
        }
        bVar2 = (&DAT_20000400)[uVar1 * 6];
        bVar3 = 8;
        goto LAB_08011776;
      }
    }
    uVar1 = uVar1 + 1 & 0xff;
    if (3 < uVar1) {
      FUN_08011474(0,&DAT_20000400,0x20);
      return;
    }
  } while( true );
}



/* ==== 080117d0 FUN_080117d0 ==== */

void FUN_080117d0(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined1 *puVar2;
  byte bVar3;
  byte bVar4;
  
  uVar1 = 0;
  do {
    if (param_1 == 0x10) {
      (&DAT_20000402)[uVar1 * 6] = (&DAT_20000402)[uVar1 * 6] & 199 | (byte)(param_2 << 3);
    }
    else {
      if (param_1 == 0x15) {
        if (param_2 == 0) {
          puVar2 = &DAT_20000400 + uVar1 * 6;
          bVar3 = (&DAT_20000403)[uVar1 * 6] & 0xcf;
        }
        else {
          if (param_2 == 1) {
            puVar2 = &DAT_20000400 + uVar1 * 6;
            bVar3 = (&DAT_20000403)[uVar1 * 6] & 0xcf;
            bVar4 = 0x10;
          }
          else if (param_2 == 2) {
            puVar2 = &DAT_20000400 + uVar1 * 6;
            bVar3 = (&DAT_20000403)[uVar1 * 6] & 0xcf;
            bVar4 = 0x20;
          }
          else {
            puVar2 = &DAT_20000400 + uVar1 * 6;
            bVar3 = (&DAT_20000403)[uVar1 * 6];
            bVar4 = 0x30;
          }
LAB_08011816:
          bVar3 = bVar3 | bVar4;
        }
      }
      else {
        if (param_1 != 0x16) goto LAB_08011862;
        if (param_2 != 0) {
          if (param_2 == 1) {
            puVar2 = &DAT_20000400 + uVar1 * 6;
            bVar3 = (&DAT_20000403)[uVar1 * 6] & 0xf3;
            bVar4 = 8;
          }
          else {
            puVar2 = &DAT_20000400 + uVar1 * 6;
            bVar3 = (&DAT_20000403)[uVar1 * 6];
            bVar4 = 0xc;
          }
          goto LAB_08011816;
        }
        puVar2 = &DAT_20000400 + uVar1 * 6;
        bVar3 = (&DAT_20000403)[uVar1 * 6] & 0xf3;
      }
      puVar2[3] = bVar3;
    }
LAB_08011862:
    uVar1 = uVar1 + 1 & 0xff;
    if (3 < uVar1) {
      FUN_08011474(0,&DAT_20000400,0x20,&DAT_20000400,param_4);
      return;
    }
  } while( true );
}



/* ==== 08011888 FUN_08011888 ==== */

void FUN_08011888(void)

{
  switchD_08009298::caseD_4a(1,4);
  FUN_08010f64(1);
  FUN_08009258(1,4);
  FUN_08010f64(1);
  switchD_08009298::caseD_4a(1,4);
  FUN_08010f64(1000);
  return;
}



/* ==== 080118b8 FUN_080118b8 ==== */

void FUN_080118b8(undefined1 *param_1)

{
  int iVar1;
  undefined1 local_30;
  byte local_2f;
  
  FUN_080036dc(&local_30,0x20);
  iVar1 = FUN_08011384(2,&local_30,0x20);
  DAT_200003f8 = local_30;
  DAT_200003f9 = local_2f & 0x43;
  DAT_200003fa = 0;
  if (iVar1 == 0) {
    FUN_0801107c(&local_30,0x20);
    FUN_080111a0(&local_30,8);
    FUN_08010f98(&local_30,0x20);
  }
  *param_1 = (char)iVar1;
  return;
}



/* ==== 08011910 FUN_08011910 ==== */

void FUN_08011910(int param_1,uint param_2)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  char cVar4;
  undefined8 uVar5;
  
  param_2 = param_2 >> 3;
  for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1 & 0xff) {
    uVar1 = uVar3 * 8 & 0xff;
    FUN_08004a5c(*(undefined1 *)(param_1 + uVar1),*(undefined1 *)(param_1 + uVar1 + 1));
    uVar2 = FUN_08003840();
    (&DAT_20006fe4)[uVar3] = uVar2;
    uVar1 = uVar3 * 8 + 2 & 0xff;
    uVar5 = FUN_08004a5c(*(undefined1 *)(param_1 + uVar1),*(undefined1 *)(param_1 + uVar1 + 1));
    uVar5 = FUN_08003c14((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x412e8480);
    uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x6f69446,0xc06f245f);
    FUN_08003bb4((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x147ae148,0x4081dc2e);
    uVar2 = FUN_08003840();
    (&DAT_20006ff4)[uVar3] = uVar2;
  }
  DAT_20007004 = DAT_20006fe4;
  DAT_20007008 = DAT_20006fe4;
  if (1 < param_2) {
    for (uVar3 = 1; uVar3 < param_2; uVar3 = uVar3 + 1 & 0xff) {
      cVar4 = 0xdfff9087 < uVar3 * 4;
      FUN_0801461c(DAT_20007004,(&DAT_20006fe4)[uVar3]);
      if (cVar4 == '\0') {
        DAT_20007004 = (&DAT_20006fe4)[uVar3];
      }
      FUN_08014720(DAT_20007008,(&DAT_20006fe4)[uVar3]);
      if (cVar4 == '\0') {
        DAT_20007008 = (&DAT_20006fe4)[uVar3];
      }
    }
  }
  return;
}



/* ==== 080119c8 FUN_080119c8 ==== */

void FUN_080119c8(void)

{
  undefined4 in_r3;
  undefined1 local_8;
  undefined3 uStack_7;
  
  _local_8 = CONCAT31((int3)((uint)in_r3 >> 8),0xff);
  FUN_080113a8(8,&local_8,1);
  return;
}



/* ==== 080119da FUN_080119da ==== */

undefined4 FUN_080119da(int param_1)

{
  uint uVar1;
  byte bVar2;
  
  uVar1 = 0;
  do {
    bVar2 = 0xfc;
    while( true ) {
      if ((*(byte *)(param_1 + uVar1 * 8) & bVar2) != 0) {
        return 0;
      }
      uVar1 = uVar1 + 1 & 0xff;
      if (3 < uVar1) {
        return 1;
      }
      if (uVar1 == 0) break;
      bVar2 = 0x30;
    }
  } while( true );
}



/* ==== 08011a00 FUN_08011a00 ==== */

longlong FUN_08011a00(void)

{
  int iVar1;
  undefined4 in_r3;
  byte bVar2;
  uint local_18 [2];
  undefined1 local_10;
  undefined3 uStack_f;
  
  local_18[0] = 0;
  local_18[1] = 0;
  _local_10 = CONCAT31((int3)((uint)in_r3 >> 8),0xff);
  bVar2 = 0;
  do {
    FUN_080113a8(9,&local_10,1);
    iVar1 = FUN_08011384(6,local_18,8);
    if (iVar1 != 0) {
      return (ulonglong)local_18[0] << 0x20;
    }
    bVar2 = bVar2 + 1;
  } while (bVar2 < 3);
  return CONCAT44(local_18[0],5);
}



/* ==== 08011a38 FUN_08011a38 ==== */
/* failed */

/* ==== 08011b28 FUN_08011b28 ==== */

void FUN_08011b28(void)

{
  int iVar1;
  byte bVar2;
  
  bVar2 = 0;
  do {
    iVar1 = FUN_08011474(1,&DAT_20000418,8);
    if (iVar1 == 0) {
      return;
    }
    bVar2 = bVar2 + 1;
  } while (bVar2 < 3);
  return;
}



/* ==== 08011b4c FUN_08011b4c ==== */

void FUN_08011b4c(int param_1)

{
  int iVar1;
  byte bVar2;
  
  FUN_080084a4();
  if (param_1 == 0) {
    DAT_2000041a = 0x2e;
    *(undefined1 *)(DAT_200003fc + 2) = 0x2e;
  }
  bVar2 = 0;
  while ((iVar1 = FUN_080114f4(0,&DAT_20000400,0x20), iVar1 != 0 || (iVar1 = FUN_08011474(1,&DAT_20000418,0x20), iVar1 != 0))) {
    bVar2 = bVar2 + 1;
    if (2 < bVar2) {
      return;
    }
  }
  return;
}



/* ==== 08011b94 FUN_08011b94 ==== */

undefined4 FUN_08011b94(void)

{
  int iVar1;
  
  DAT_20007043 = 4;
  iVar1 = FUN_080117d0(0x15,3);
  if (iVar1 == 0) {
    DAT_20007049 = 8;
    return 0;
  }
  return 0xff;
}



/* ==== 08011bb8 FUN_08011bb8 ==== */

void FUN_08011bb8(int param_1,uint param_2)

{
  ushort uVar1;
  uint uVar2;
  byte bVar3;
  uint uVar4;
  
  uVar2 = 0x20;
  for (uVar4 = 0; uVar4 < param_2; uVar4 = uVar4 + 1 & 0xff) {
    uVar2 = uVar2 ^ (uint)*(byte *)(param_1 + uVar4) << 8;
    bVar3 = 0;
    do {
      if ((int)(uVar2 << 0x10) < 0) {
        uVar1 = (ushort)(uVar2 << 1) ^ 0x8b32;
      }
      else {
        uVar1 = (ushort)(uVar2 << 1);
      }
      bVar3 = bVar3 + 1;
      uVar2 = (uint)uVar1;
    } while (bVar3 < 8);
  }
  *(char *)(param_1 + param_2) = (char)(uVar2 >> 8);
  *(char *)(param_1 + param_2 + 1) = (char)uVar2;
  return;
}



/* ==== 08011bf8 FUN_08011bf8 ==== */

undefined4 FUN_08011bf8(char *param_1,uint param_2,undefined1 *param_3)

{
  uint uVar1;
  undefined4 uVar2;
  char *pcVar3;
  uint uVar4;
  uint uVar5;
  char local_28 [6];
  char local_22;
  char local_21;
  char *pcStack_20;
  uint uStack_1c;
  undefined1 *local_18;
  
  uVar5 = 0;
  pcStack_20 = param_1;
  uStack_1c = param_2;
  local_18 = param_3;
  for (uVar4 = 0; uVar4 < param_2 >> 3; uVar4 = uVar4 + 1 & 0xff) {
    uVar1 = 0;
    do {
      pcVar3 = param_1;
      local_28[uVar1] = *pcVar3;
      uVar1 = uVar1 + 1 & 0xff;
      param_1 = pcVar3 + 1;
    } while (uVar1 < 6);
    FUN_08011bb8(local_28,6);
    if ((local_22 != pcVar3[1]) || (local_21 != pcVar3[2])) {
      uVar5 = 1 << uVar4 & 0xffU | uVar5;
    }
    param_1 = pcVar3 + 3;
  }
  if (uVar5 == 0) {
    uVar2 = 0;
    DAT_20000048 = 0;
    DAT_200003dd = 0;
  }
  else {
    *local_18 = (char)uVar5;
    uVar2 = 3;
  }
  return uVar2;
}



/* ==== 08011c68 FUN_08011c68 ==== */

undefined4 FUN_08011c68(int param_1)

{
  undefined4 *puVar1;
  
  if (param_1 == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_1 == DAT_20000128) {
    return 0;
  }
  FUN_0801335c();
  puVar1 = *(undefined4 **)(param_1 + 0x14);
  FUN_08013374();
  if ((puVar1 != DAT_20000168) && (puVar1 != DAT_2000016c)) {
    if (puVar1 != (undefined4 *)&DAT_20000978) {
      if ((puVar1 == &DAT_20000964) || (puVar1 == (undefined4 *)0x0)) {
        return 4;
      }
      return 1;
    }
    if (*(int *)(param_1 + 0x28) == 0) {
      return 3;
    }
  }
  return 2;
}



/* ==== 08011cc4 FUN_08011cc4 ==== */

int FUN_08011cc4(int param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  uint uVar7;
  char cVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  uVar10 = CONCAT44(param_2,param_1);
  uVar9 = CONCAT44(local_24,local_28);
  uVar12 = CONCAT44(local_2c,local_30);
  uVar7 = param_2 & 0x7fffffff;
  if (0x40862e41 < uVar7) {
    cVar8 = 0x7fefffff < uVar7;
    if ((bool)cVar8) {
      if ((param_2 & 0xfffff) != 0 || param_1 != 0) {
        iVar1 = FUN_08010d48(param_1);
        return iVar1;
      }
      if ((int)param_2 < 0) {
        return 0;
      }
      return param_1;
    }
    FUN_080144d4(param_1,param_2,0xfefa39ef);
    if (cVar8 == '\0') {
      FUN_080046a8(2);
      iVar1 = FUN_08010d64();
      return iVar1;
    }
    FUN_08014470(param_1,param_2,0xd52d3051,0xc0874910);
    if (cVar8 == '\0') {
      FUN_080046a8(2);
      iVar1 = FUN_08010d78();
      return iVar1;
    }
  }
  if (uVar7 < 0x3fd62e43) {
    cVar8 = 0x3e2fffff < uVar7;
    if (!(bool)cVar8) {
      uVar11 = FUN_08003bb4(param_1,param_2,0x8800759c,0x7e37e43c);
      FUN_080144d4((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),0,0x3ff00000);
      if (cVar8 == '\0') {
        iVar1 = FUN_08003bb4(param_1,param_2,0,0x3ff00000);
        return iVar1;
      }
    }
    iVar1 = 0;
  }
  else {
    iVar1 = ((int)param_2 >> 0x1f) * -8;
    if (uVar7 < 0x3ff0a2b2) {
      uVar9 = FUN_08003bce(param_1,param_2,*(undefined4 *)(&DAT_08014b80 + iVar1),*(undefined4 *)(&DAT_08014b84 + iVar1));
      uVar12 = *(undefined8 *)(&DAT_08014b90 + iVar1);
      iVar1 = ((int)param_2 >> 0x1f) * 2 + 1;
    }
    else {
      uVar9 = FUN_08004168(param_1,param_2,0x652b82fe,0x3ff71547);
      FUN_08003bb4((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),*(undefined4 *)(&DAT_08014b70 + iVar1),*(undefined4 *)(&DAT_08014b74 + iVar1));
      iVar1 = FUN_0800405c();
      uVar12 = FUN_08004152();
      uVar3 = (undefined4)((ulonglong)uVar12 >> 0x20);
      uVar9 = FUN_08004168((int)uVar12,uVar3,0xfee00000,0x3fe62e42);
      uVar9 = FUN_08003be4((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),param_1,param_2);
      uVar12 = FUN_08004168((int)uVar12,uVar3,0x35793c76,0x3dea39ef);
    }
    local_2c = (undefined4)((ulonglong)uVar12 >> 0x20);
    local_30 = (undefined4)uVar12;
    local_24 = (undefined4)((ulonglong)uVar9 >> 0x20);
    local_28 = (undefined4)uVar9;
    uVar10 = FUN_08003bce(local_28,local_24,local_30,local_2c);
  }
  uVar5 = (undefined4)((ulonglong)uVar10 >> 0x20);
  uVar6 = (undefined4)uVar10;
  local_24 = (undefined4)((ulonglong)uVar9 >> 0x20);
  local_28 = (undefined4)uVar9;
  local_2c = (undefined4)((ulonglong)uVar12 >> 0x20);
  local_30 = (undefined4)uVar12;
  uVar9 = FUN_08004168(uVar6,uVar5);
  uVar3 = (undefined4)((ulonglong)uVar9 >> 0x20);
  uVar12 = FUN_08010c88(&LAB_08014ba0,5,(int)uVar9,uVar3);
  uVar9 = FUN_08004168((int)uVar12,(int)((ulonglong)uVar12 >> 0x20),(int)uVar9,uVar3);
  uVar9 = FUN_08003be4((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),uVar6,uVar5);
  uVar4 = (undefined4)((ulonglong)uVar9 >> 0x20);
  uVar3 = (undefined4)uVar9;
  if (iVar1 == 0) {
    uVar9 = FUN_08003bce(uVar3,uVar4,0,0x40000000);
    uVar12 = FUN_08004168(uVar6,uVar5,uVar3,uVar4);
    uVar9 = FUN_08003c14((int)uVar12,(int)((ulonglong)uVar12 >> 0x20),(int)uVar9,(int)((ulonglong)uVar9 >> 0x20));
    uVar9 = FUN_08003bce((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),uVar6,uVar5);
    iVar1 = FUN_08003be4((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),0,0x3ff00000);
    return iVar1;
  }
  uVar9 = FUN_08003bce(0,0x40000000,uVar3,uVar4);
  uVar12 = FUN_08004168(uVar6,uVar5,uVar3,uVar4);
  uVar9 = FUN_08003c14((int)uVar12,(int)((ulonglong)uVar12 >> 0x20),(int)uVar9,(int)((ulonglong)uVar9 >> 0x20));
  uVar9 = FUN_08003be4((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),local_30,local_2c);
  uVar9 = FUN_08003bce((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),local_28,local_24);
  uVar9 = FUN_08003be4((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),0,0x3ff00000);
  if (-0x3fe < iVar1) {
    return (int)uVar9;
  }
  iVar1 = FUN_080043b0((int)uVar9,(int)((ulonglong)uVar9 >> 0x20) + iVar1 * 0x100000 + 0x3e800000,0xfffffc18);
  iVar2 = FUN_08010b80();
  if (iVar2 == 4) {
    FUN_08010d78();
  }
  return iVar1;
}



/* ==== 08011f40 FUN_08011f40 ==== */

void FUN_08011f40(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  for (iVar2 = 0; iVar2 < param_2; iVar2 = iVar2 + 1) {
    iVar1 = *(int *)(param_1 + iVar2 * 4) + iVar1;
  }
  FUN_080036f4(iVar1,5);
  return;
}



/* ==== 08011f5e FUN_08011f5e ==== */

ushort FUN_08011f5e(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  byte bVar2;
  int extraout_r3;
  
  uVar1 = FUN_0800ca58(*param_1,param_1[1],param_3,param_1,param_4);
  bVar2 = FUN_0800ca58(*(undefined1 *)(extraout_r3 + 2),*(undefined1 *)(extraout_r3 + 3));
  return CONCAT11(bVar2,uVar1) << 8 | (ushort)bVar2;
}



/* ==== 08011f80 FUN_08011f80 ==== */

void FUN_08011f80(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint in_r3;
  uint uVar4;
  undefined8 uVar5;
  uint local_18;
  
  uVar1 = DAT_200001b8;
  DAT_20000401 = 0;
  DAT_20000407 = 0;
  DAT_2000040d = 0;
  DAT_20000413 = 0;
  if (0x13 < DAT_200001ad) {
    DAT_200001ad = 0;
  }
  uVar4 = 0;
  local_18 = in_r3;
  do {
    if ((uVar1 & 1 << uVar4) != 0) {
      for (uVar2 = uVar4; uVar2 < 0x18; uVar2 = uVar2 + 1 & 0xff) {
        if ((byte)(&DAT_20007027)[uVar2] - 1 == uVar4) {
          local_18 = uVar2;
          break;
        }
      }
      uVar5 = FUN_080036e0(local_18,6);
      iVar3 = (int)uVar5 * 6;
      (&DAT_20000401)[iVar3] = (&DAT_20000401)[iVar3] | (byte)(1 << ((uint)((ulonglong)uVar5 >> 0x20) & 0xff));
    }
    uVar4 = uVar4 + 1 & 0xff;
    if (0x13 < uVar4) {
      if (uVar1 != DAT_200001c0) {
        DAT_200001c0 = uVar1;
        FUN_080114f4(0,&DAT_20000400,0x20);
      }
      return;
    }
  } while( true );
}



/* ==== 08012008 FUN_08012008 ==== */

undefined4 FUN_08012008(int param_1,int param_2)

{
  if (*(char *)(param_1 + param_2) == '*') {
    return 1;
  }
  return 0;
}



/* ==== 08012018 FUN_08012018 ==== */

undefined4 FUN_08012018(void)

{
  return DAT_20000304;
}



/* ==== 08012024 FUN_08012024 ==== */

undefined8 FUN_08012024(undefined4 param_1,int param_2,char param_3)

{
  int iVar1;
  bool bVar2;
  undefined4 local_18;
  
  iVar1 = 0;
  local_18 = param_2;
  while (bVar2 = param_3 != '\0', param_3 = param_3 + -1, bVar2) {
    *(char *)((int)&local_18 + iVar1) = (&DAT_08014996)[param_2 + iVar1] + -0x30;
    iVar1 = (int)(char)((char)iVar1 + '\x01');
  }
  return CONCAT44(local_18,(uint)(ushort)((char)local_18 * 100 + local_18._2_1_ * 10 + (short)local_18._3_1_));
}



/* ==== 080121d8 vec1_080121d8 ==== */

void vec1_080121d8(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007e00(1);
  cVar2 = FUN_08007e00(0x21);
  if (cVar1 != '\0') {
    FUN_08007b40(1);
    DAT_20000334 = 0;
    DAT_20000060 = DAT_20000060 + 1;
  }
  if (cVar2 != '\0') {
    FUN_08007b40(0x21);
    DAT_20000070 = DAT_20000070 + 1;
  }
  return;
}



/* ==== 08012228 vec2_08012228 ==== */

void vec2_08012228(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007e00(2);
  cVar2 = FUN_08007e00(0x22);
  if (cVar1 != '\0') {
    FUN_08007b40(2);
    DAT_20000334 = 0;
    DAT_20000064 = DAT_20000064 + 1;
  }
  if (cVar2 != '\0') {
    FUN_08007b40(0x22);
    DAT_20000074 = DAT_20000074 + 1;
  }
  return;
}



/* ==== 08012278 vec3_08012278 ==== */

void vec3_08012278(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007e00(3);
  cVar2 = FUN_08007e00(0x23);
  if (cVar1 != '\0') {
    FUN_08007b40(3);
    DAT_20000334 = 0;
    DAT_20000068 = DAT_20000068 + 1;
  }
  if (cVar2 != '\0') {
    FUN_08007b40(0x23);
    DAT_20000334 = 0;
    DAT_20000078 = DAT_20000078 + 1;
  }
  return;
}



/* ==== 080122c8 vec4_080122c8 ==== */

void vec4_080122c8(void)

{
  char cVar1;
  char cVar2;
  int iVar3;
  
  cVar1 = FUN_08007e00(4);
  cVar2 = FUN_08007e00(0x24);
  if (cVar1 != '\0') {
    FUN_08007b40(4);
    DAT_2000006c = DAT_2000006c + 1;
  }
  if (cVar2 != '\0') {
    DAT_20000334 = 0;
    DAT_2000007c = DAT_2000007c + 1;
    iVar3 = FUN_0800926c(1,5);
    if (iVar3 == 0) {
      DAT_2000005c = 0;
      DAT_20000254 = 5;
      if (DAT_20007043 == '\x04') {
        DAT_20007043 = '\x06';
      }
    }
    FUN_08007b40(0x24);
  }
  return;
}



/* ==== 08012340 FUN_08012340 ==== */

undefined4 FUN_08012340(uint param_1)

{
  int extraout_r1;
  int extraout_r1_00;
  
  if (((param_1 & 3) == 0) && ((FUN_080036f4(param_1,100), extraout_r1 != 0 || (FUN_080036f4(param_1,400), extraout_r1_00 == 0)))) {
    return 1;
  }
  return 0;
}



/* ==== 08012368 FUN_08012368 ==== */

uint FUN_08012368(uint param_1)

{
  return (~(param_1 + ((param_1 & 0xff) >> 4) + ((param_1 & 0xfff) >> 8)) + 1) * 0x1000 + (param_1 & 0xfff) & 0xffff;
}



/* ==== 08012384 FUN_08012384 ==== */

undefined4 FUN_08012384(int param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  char cVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  
  uVar16 = CONCAT44(param_2,param_1);
  iVar13 = 0;
  if (((0x7fefffff < (int)param_2) || (0x7ff00000 < (param_2 & 0x7fffffff))) || (((param_2 & 0x7fffffff) == 0x7ff00000 && (param_1 != 0)))) {
    uVar1 = FUN_08010d48();
    return uVar1;
  }
  if ((int)param_2 < 0x100000) {
    if ((param_2 & 0x7fffffff) == 0 && param_1 == 0) {
      FUN_080046a8(2);
      uVar1 = FUN_08010d34();
      return uVar1;
    }
    if ((int)param_2 < 0) {
      FUN_080046a8(1);
      uVar1 = FUN_08010d52();
      return uVar1;
    }
    iVar13 = -0x36;
    uVar16 = FUN_080043b0(param_1,param_2,0x36);
  }
  uVar2 = (uint)((ulonglong)uVar16 >> 0x20);
  uVar12 = uVar2 & 0xfffff;
  uVar14 = uVar12 + 0x95f64 & 0x100000;
  iVar13 = ((int)uVar14 >> 0x14) + ((int)uVar2 >> 0x14) + iVar13 + -0x3ff;
  uVar16 = FUN_08003bce((int)uVar16,uVar14 ^ 0x3ff00000 | uVar12,0);
  uVar6 = (undefined4)((ulonglong)uVar16 >> 0x20);
  uVar1 = (undefined4)uVar16;
  uVar2 = uVar12 + 2 & 0xfffff;
  cVar15 = uVar2 == 3;
  if (uVar2 < 3) {
    FUN_0801440c(uVar1,uVar6,0,0);
    if (cVar15 != '\0') {
      if (iVar13 == 0) {
        return 0;
      }
      uVar16 = FUN_08004152();
      uVar1 = (undefined4)((ulonglong)uVar16 >> 0x20);
      uVar17 = FUN_08004168((int)uVar16,uVar1,0x35793c76,0x3dea39ef);
      uVar16 = FUN_08004168((int)uVar16,uVar1,0xfee00000,0x3fe62e42);
      uVar1 = FUN_08003bb4((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),(int)uVar17,(int)((ulonglong)uVar17 >> 0x20));
      return uVar1;
    }
    uVar17 = FUN_08004168(uVar1,uVar6,0x55555555,0x3fd55555);
    uVar17 = FUN_08003be4((int)uVar17,(int)((ulonglong)uVar17 >> 0x20),0,0x3fe00000);
    uVar18 = FUN_08004168(uVar1,uVar6);
    uVar17 = FUN_08004168((int)uVar18,(int)((ulonglong)uVar18 >> 0x20),(int)uVar17,(int)((ulonglong)uVar17 >> 0x20));
    if (iVar13 != 0) {
      uVar16 = FUN_08004152();
      uVar3 = (undefined4)((ulonglong)uVar16 >> 0x20);
      uVar18 = FUN_08004168((int)uVar16,uVar3,0x35793c76,0x3dea39ef);
      uVar17 = FUN_08003be4((int)uVar18,(int)((ulonglong)uVar18 >> 0x20),(int)uVar17,(int)((ulonglong)uVar17 >> 0x20));
      uVar17 = FUN_08003bce((int)uVar17,(int)((ulonglong)uVar17 >> 0x20),uVar1,uVar6);
      uVar16 = FUN_08004168((int)uVar16,uVar3,0xfee00000,0x3fe62e42);
      uVar1 = FUN_08003bce((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),(int)uVar17,(int)((ulonglong)uVar17 >> 0x20));
      return uVar1;
    }
  }
  else {
    uVar16 = FUN_08003bb4(uVar1,uVar6,0,0x40000000);
    uVar16 = FUN_08003c14(uVar1,uVar6,(int)uVar16,(int)((ulonglong)uVar16 >> 0x20));
    uVar7 = (undefined4)((ulonglong)uVar16 >> 0x20);
    uVar3 = (undefined4)uVar16;
    uVar16 = FUN_08004152(iVar13);
    uVar8 = (undefined4)((ulonglong)uVar16 >> 0x20);
    uVar4 = (undefined4)uVar16;
    uVar16 = FUN_08004168(uVar3,uVar7);
    uVar9 = (undefined4)((ulonglong)uVar16 >> 0x20);
    uVar17 = FUN_08004168((int)uVar16,uVar9);
    uVar10 = (undefined4)((ulonglong)uVar17 >> 0x20);
    uVar5 = (undefined4)uVar17;
    uVar17 = FUN_08010c88(&DAT_08014bc8,3,uVar5,uVar10);
    uVar17 = FUN_08004168((int)uVar17,(int)((ulonglong)uVar17 >> 0x20),uVar5,uVar10);
    uVar18 = FUN_08010c88(&DAT_08014be0,4,uVar5,uVar10);
    uVar16 = FUN_08004168((int)uVar18,(int)((ulonglong)uVar18 >> 0x20),(int)uVar16,uVar9);
    uVar16 = FUN_08003bb4((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),(int)uVar17,(int)((ulonglong)uVar17 >> 0x20));
    uVar9 = (undefined4)((ulonglong)uVar16 >> 0x20);
    uVar5 = (undefined4)uVar16;
    if (0 < (int)(uVar12 - 0x6147a | 0x6b851 - uVar12)) {
      uVar16 = FUN_080043b0(uVar1,uVar6,0xffffffff);
      uVar16 = FUN_08004168((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uVar1,uVar6);
      uVar11 = (undefined4)((ulonglong)uVar16 >> 0x20);
      uVar10 = (undefined4)uVar16;
      if (iVar13 == 0) {
        uVar16 = FUN_08003bb4(uVar10,uVar11,uVar5,uVar9);
        uVar16 = FUN_08004168((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uVar3,uVar7);
        uVar16 = FUN_08003be4((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uVar10,uVar11);
        uVar1 = FUN_08003be4((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uVar1,uVar6);
        return uVar1;
      }
      uVar16 = FUN_08004168(uVar4,uVar8,0x35793c76,0x3dea39ef);
      uVar17 = FUN_08003bb4(uVar10,uVar11,uVar5,uVar9);
      uVar17 = FUN_08004168((int)uVar17,(int)((ulonglong)uVar17 >> 0x20),uVar3,uVar7);
      uVar16 = FUN_08003bb4((int)uVar17,(int)((ulonglong)uVar17 >> 0x20),(int)uVar16,(int)((ulonglong)uVar16 >> 0x20));
      uVar16 = FUN_08003be4((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uVar10,uVar11);
      uVar16 = FUN_08003bce((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uVar1,uVar6);
      uVar17 = FUN_08004168(uVar4,uVar8,0xfee00000,0x3fe62e42);
      uVar1 = FUN_08003bce((int)uVar17,(int)((ulonglong)uVar17 >> 0x20),(int)uVar16,(int)((ulonglong)uVar16 >> 0x20));
      return uVar1;
    }
    if (iVar13 == 0) {
      uVar16 = FUN_08003bce(uVar1,uVar6,uVar5,uVar9);
      uVar16 = FUN_08004168((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uVar3,uVar7);
      uVar1 = FUN_08003be4((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uVar1,uVar6);
      return uVar1;
    }
    uVar16 = FUN_08004168(uVar4,uVar8,0x35793c76,0x3dea39ef);
    uVar17 = FUN_08003bce(uVar1,uVar6,uVar5,uVar9);
    uVar17 = FUN_08004168((int)uVar17,(int)((ulonglong)uVar17 >> 0x20),uVar3,uVar7);
    uVar16 = FUN_08003bce((int)uVar17,(int)((ulonglong)uVar17 >> 0x20),(int)uVar16,(int)((ulonglong)uVar16 >> 0x20));
    uVar17 = FUN_08003bce((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),uVar1,uVar6);
    uVar16 = FUN_08004168(uVar4,uVar8,0xfee00000,0x3fe62e42);
  }
  uVar1 = FUN_08003bce((int)uVar16,(int)((ulonglong)uVar16 >> 0x20),(int)uVar17,(int)((ulonglong)uVar17 >> 0x20));
  return uVar1;
}



/* ==== 080126d8 FUN_080126d8 ==== */

void FUN_080126d8(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  
  uVar5 = CONCAT44(param_2,param_1);
  iVar4 = 0;
  if (((0x7fefffff < (int)param_2) || (0x7ff00000 < (param_2 & 0x7fffffff))) || (((param_2 & 0x7fffffff) == 0x7ff00000 && (param_1 != 0)))) {
    FUN_08010d48(param_1);
    return;
  }
  if ((int)param_2 < 0x100000) {
    if ((param_2 & 0x7fffffff) == 0 && param_1 == 0) {
      FUN_080046a8(2);
      FUN_08010d34();
      return;
    }
    if ((int)param_2 < 0) {
      FUN_080046a8(1);
      FUN_08010d52();
      return;
    }
    iVar4 = -0x36;
    uVar5 = FUN_080043b0(param_1,param_2,0x36,0x100000,param_4);
  }
  uVar2 = (uint)((ulonglong)uVar5 >> 0x20);
  iVar1 = ((int)uVar2 >> 0x14) + iVar4 + -0x3ff;
  iVar4 = iVar1 >> 0x1f;
  uVar6 = FUN_08004152(iVar1 - iVar4);
  uVar3 = (undefined4)((ulonglong)uVar6 >> 0x20);
  uVar5 = FUN_08012384((int)uVar5,uVar2 & 0xfffff | (iVar4 + 0x3ff) * 0x100000);
  uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x1526e50e,0x3fdbcb7b);
  uVar7 = FUN_08004168((int)uVar6,uVar3,0x11f12b36,0x3d59fef3);
  uVar5 = FUN_08003bb4((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
  uVar6 = FUN_08004168((int)uVar6,uVar3,0x509f6000,0x3fd34413);
  FUN_08003bb4((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
  return;
}



/* ==== 080127c4 FUN_080127c4 ==== */

undefined8 FUN_080127c4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *extraout_r2;
  undefined4 *puVar2;
  uint extraout_r3;
  uint uVar3;
  undefined4 uVar4;
  
  DAT_200065b6 = 0;
  FUN_0800c2a8();
  FUN_0800c298();
  uVar4 = DAT_20000458;
  iVar1 = FUN_080036e0(DAT_20000458,1000);
  puVar2 = extraout_r2;
  uVar3 = extraout_r3;
  if (iVar1 - 1U < 0x1000000) {
    DAT_e000e014 = iVar1 - 1U;
    puVar2 = &DAT_e000ed04;
    uVar3 = DAT_e000ed20;
    uVar3 = uVar3 & 0xffffff | 0xc0000000;
    DAT_e000ed20 = uVar3;
    DAT_e000e018 = 0;
    DAT_e000e010 = 7;
  }
  FUN_080036e0(uVar4,1000000,puVar2,uVar3,param_2,param_3,param_4);
  FUN_08010f54();
  FUN_0800c8c4();
  FUN_08006f08();
  FUN_08004df0();
  FUN_08006e40();
  FUN_0800c2fc();
  FUN_08008480();
  uVar4 = 1;
  iVar1 = FUN_08013dd8(&LAB_08004e2c_1,"AppTaskCreate",0x80,0,1,&DAT_20000004);
  if (iVar1 != 1) {
    return CONCAT44(uVar4,0xffffffff);
  }
  FUN_080137b8();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0801287c FUN_0801287c ==== */

undefined8 FUN_0801287c(uint param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uStack_20;
  
  iVar4 = (param_1 & 0xff) + 2000;
  iVar1 = FUN_08012340(iVar4);
  iVar3 = ((param_1 >> 0x18) - 8) * 0xe10 + (param_2 & 0xff) * 0x3c +
          (param_2 >> 8 & 0xff) +
          ((uint)*(ushort *)(&UNK_080149da + iVar1 * 0x18 + (param_1 >> 8 & 0xff) * 2) + (param_1 >> 0x10 & 0xff)) * 0x15180 +
          ((param_1 & 0xff) + 0x1e) * 0x1e13380 + -0x15180;
  for (iVar1 = 0x7b2; iVar1 < iVar4; iVar1 = iVar1 + 1) {
    iVar2 = FUN_08012340(iVar1);
    if (iVar2 != 0) {
      iVar3 = iVar3 + 0x15180;
    }
  }
  return CONCAT44(uStack_20,iVar3);
}



/* ==== 08012904 FUN_08012904 ==== */

void FUN_08012904(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = DAT_20000134;
  FUN_0801320c(DAT_20000128 + 4);
  if ((param_1 == -1) && (param_2 != 0)) {
    FUN_08013344(&DAT_20000978,DAT_20000128 + 4);
    return;
  }
  uVar2 = uVar1 + param_1;
  *(uint *)(DAT_20000128 + 4) = uVar2;
  if (uVar2 < uVar1) {
    FUN_08013314(DAT_2000016c,DAT_20000128 + 4);
  }
  else {
    FUN_08013314(DAT_20000168,DAT_20000128 + 4);
    if (uVar2 < DAT_20000150) {
      DAT_20000150 = uVar2;
      return;
    }
  }
  return;
}



/* ==== 0801295c FUN_0801295c ==== */

void FUN_0801295c(int param_1)

{
  uint uVar1;
  
  FUN_0801335c();
  DAT_20000130 = DAT_20000130 + 1;
  if (DAT_20000128 == 0) {
    DAT_20000128 = param_1;
    if (DAT_20000130 == 1) {
      uVar1 = 0;
      do {
        FUN_080132f8(&DAT_200007fc + uVar1 * 5);
        uVar1 = uVar1 + 1;
      } while (uVar1 < 0xf);
      FUN_080132f8(&DAT_20000928);
      FUN_080132f8(&DAT_2000093c);
      FUN_080132f8(&DAT_20000950);
      FUN_080132f8(&DAT_20000964);
      FUN_080132f8(&DAT_20000978);
      DAT_20000168 = &DAT_20000928;
      DAT_2000016c = &DAT_2000093c;
    }
  }
  else if ((DAT_2000013c == 0) && (*(uint *)(DAT_20000128 + 0x2c) <= *(uint *)(param_1 + 0x2c))) {
    DAT_20000128 = param_1;
  }
  DAT_2000014c = DAT_2000014c + 1;
  *(int *)(param_1 + 0x44) = DAT_2000014c;
  uVar1 = *(uint *)(param_1 + 0x2c);
  if (DAT_20000138 < uVar1) {
    DAT_20000138 = uVar1;
  }
  FUN_08013344(&DAT_200007fc + uVar1 * 5,param_1 + 4);
  FUN_08013374();
  if ((DAT_2000013c != 0) && (*(uint *)(DAT_20000128 + 0x2c) < *(uint *)(param_1 + 0x2c))) {
    FUN_080133d4();
  }
  return;
}



/* ==== 08012a18 FUN_08012a18 ==== */

void FUN_08012a18(void)

{
  FUN_0801335c();
  if (DAT_20000170 == 0) {
    FUN_080132f8(&DAT_2000098c);
    FUN_080132f8(&DAT_200009a0);
    DAT_2000017c = &DAT_2000098c;
    DAT_20000180 = &DAT_200009a0;
    DAT_20000170 = FUN_080139ec(10,0xc,0);
    if (DAT_20000170 != 0) {
      FUN_080133ec(DAT_20000170,&LAB_08012a60);
    }
  }
  FUN_08013374();
  return;
}



/* ==== 08012a68 FUN_08012a68 ==== */

void FUN_08012a68(void)

{
  int iVar1;
  bool bVar2;
  
  while (DAT_2000012c != 0) {
    FUN_0801380c();
    bVar2 = DAT_20000964 != 0;
    FUN_080140f8();
    if (bVar2) {
      FUN_0801335c();
      iVar1 = *(int *)(DAT_20000970 + 0xc);
      FUN_0801320c(iVar1 + 4);
      DAT_20000130 = DAT_20000130 + -1;
      DAT_2000012c = DAT_2000012c + -1;
      FUN_08013374();
      FUN_08012b56(iVar1);
    }
  }
  return;
}



/* ==== 08012ac0 FUN_08012ac0 ==== */

void FUN_08012ac0(uint *param_1,undefined4 param_2)

{
  uint uVar1;
  
  if (param_1[0x10] != 0) {
    uVar1 = param_1[3] + param_1[0x10];
    param_1[3] = uVar1;
    if (param_1[1] <= uVar1) {
      uVar1 = *param_1;
      param_1[3] = uVar1;
    }
    FUN_0800360c(param_2,uVar1);
  }
  return;
}



/* ==== 08012ae6 FUN_08012ae6 ==== */

undefined4 FUN_08012ae6(uint *param_1,undefined4 param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  uVar2 = param_1[0xe];
  uVar3 = 0;
  if (param_1[0x10] == 0) {
    if (*param_1 == 0) {
      uVar3 = FUN_08014030(param_1[1]);
      param_1[1] = 0;
    }
  }
  else if (param_3 == 0) {
    FUN_0800360c(param_1[2]);
    uVar1 = param_1[2];
    param_1[2] = uVar1 + param_1[0x10];
    if (param_1[1] <= uVar1 + param_1[0x10]) {
      param_1[2] = *param_1;
    }
  }
  else {
    FUN_0800360c(param_1[3]);
    uVar1 = param_1[3] - param_1[0x10];
    param_1[3] = uVar1;
    if (uVar1 < *param_1) {
      param_1[3] = param_1[1] - param_1[0x10];
    }
    if ((param_3 == 2) && (uVar2 != 0)) {
      uVar2 = uVar2 - 1;
    }
  }
  param_1[0xe] = uVar2 + 1;
  return uVar3;
}



/* ==== 08012b56 FUN_08012b56 ==== */

void FUN_08012b56(int param_1)

{
  FUN_08013390(*(undefined4 *)(param_1 + 0x30));
  FUN_08013390(param_1);
  return;
}



/* ==== 08012b68 FUN_08012b68 ==== */

void FUN_08012b68(void)

{
  DAT_200001a0 = &DAT_200009b8;
  DAT_200001a4 = 0;
  DAT_20000190 = &DAT_200065a8;
  DAT_200065ac = 0;
  DAT_200065a8 = 0;
  DAT_200009b8 = &DAT_200065a8;
  DAT_200009bc = 0x5bf0;
  DAT_20000198 = 0x5bf0;
  DAT_20000194 = 0x5bf0;
  DAT_2000019c = 0x80000000;
  return;
}



/* ==== 08012bc4 FUN_08012bc4 ==== */

/* WARNING: Removing unreachable block (ram,0x08012be8) */
/* WARNING: Removing unreachable block (ram,0x08012bea) */

void FUN_08012bc4(undefined4 param_1,int param_2,int param_3,undefined4 param_4,uint param_5,undefined4 *param_6,undefined4 *param_7)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  FUN_0800368e(param_7[0xc],param_3 * 4,0xa5);
  iVar1 = param_7[0xc];
  uVar2 = 0;
  do {
    *(undefined1 *)((int)param_7 + uVar2 + 0x34) = *(undefined1 *)(param_2 + uVar2);
    if (*(char *)(param_2 + uVar2) == '\0') break;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x10);
  *(undefined1 *)((int)param_7 + 0x43) = 0;
  if (0xe < param_5) {
    param_5 = 0xe;
  }
  param_7[0xb] = param_5;
  param_7[0x14] = 0;
  param_7[0x13] = param_5;
  FUN_0801330e(param_7 + 1);
  FUN_0801330e(param_7 + 6);
  param_7[4] = param_7;
  param_7[9] = param_7;
  param_7[6] = 0xf - param_5;
  param_7[0x15] = 0;
  param_7[0x16] = 0;
  *(undefined1 *)(param_7 + 0x17) = 0;
  uVar3 = FUN_080130d0(iVar1 + param_3 * 4 + -4 & 0xfffffff8,param_1,param_4);
  *param_7 = uVar3;
  if (param_6 != (undefined4 *)0x0) {
    *param_6 = param_7;
  }
  return;
}



/* ==== 08012c50 FUN_08012c50 ==== */

void FUN_08012c50(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  
  puVar1 = &DAT_200001a0;
  while (puVar2 = (undefined4 *)*puVar1, puVar2 < param_1) {
    puVar1 = puVar2;
  }
  if ((undefined4 *)(puVar1[1] + (int)puVar1) == param_1) {
    puVar1[1] = puVar1[1] + param_1[1];
    param_1 = puVar1;
  }
  if ((undefined4 *)(param_1[1] + (int)param_1) == puVar2) {
    if (puVar2 == DAT_20000190) {
      *param_1 = DAT_20000190;
      goto LAB_08012c8c;
    }
    param_1[1] = param_1[1] + puVar2[1];
    puVar2 = *(undefined4 **)*puVar1;
  }
  *param_1 = puVar2;
LAB_08012c8c:
  if (puVar1 != param_1) {
    *puVar1 = param_1;
  }
  return;
}



/* ==== 08012c9c FUN_08012c9c ==== */

undefined4 FUN_08012c9c(int param_1,uint param_2,uint param_3,uint param_4)

{
  undefined4 uVar1;
  
  *(uint *)(param_1 + 4) = param_2;
  *(int *)(param_1 + 0x10) = param_1;
  if (param_3 < param_2) {
    if ((param_3 < param_4) && (param_4 <= param_2)) {
      return 1;
    }
    uVar1 = DAT_2000017c;
  }
  else {
    if (*(uint *)(param_1 + 0x18) <= param_3 - param_4) {
      return 1;
    }
    uVar1 = DAT_20000180;
  }
  FUN_08013314(uVar1,param_1 + 4);
  return 0;
}



/* ==== 08012cd4 FUN_08012cd4 ==== */

bool FUN_08012cd4(int param_1)

{
  int iVar1;
  
  FUN_0801335c();
  iVar1 = *(int *)(param_1 + 0x38);
  FUN_08013374();
  return iVar1 == 0;
}



/* ==== 08012cf0 FUN_08012cf0 ==== */

int FUN_08012cf0(int param_1,int *param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = 0;
  if (*param_2 != 0) {
    piVar1 = *(int **)(param_2[1] + 4);
    param_2[1] = (int)piVar1;
    if (piVar1 == param_2 + 2) {
      param_2[1] = piVar1[1];
    }
    iVar3 = *(int *)(param_2[1] + 0xc);
    do {
      piVar1 = *(int **)(param_2[1] + 4);
      param_2[1] = (int)piVar1;
      if (piVar1 == param_2 + 2) {
        param_2[1] = piVar1[1];
      }
      iVar4 = *(int *)(param_2[1] + 0xc);
      FUN_080134fc(iVar4,iVar2 * 0x24 + param_1,1,param_3);
      iVar2 = iVar2 + 1;
    } while (iVar4 != iVar3);
  }
  return iVar2;
}



/* ==== 08012d48 FUN_08012d48 ==== */
/* failed */

/* ==== 08012df0 FUN_08012df0 ==== */

void FUN_08012df0(uint param_1,int param_2,int param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int local_1c;
  undefined4 uStack_18;
  
  iVar2 = param_2;
  local_1c = param_3;
  uStack_18 = param_4;
  FUN_0801380c();
  uVar1 = FUN_08012eac(&local_1c);
  if (local_1c == 0) {
    if (param_2 == 0) {
      uVar4 = 0;
      if (param_1 <= uVar1) {
        FUN_080140f8();
        iVar3 = *(int *)(*(int *)(DAT_2000017c + 0xc) + 0xc);
        FUN_0801320c(iVar3 + 4);
        if ((*(int *)(iVar3 + 0x1c) == 1) && (iVar2 = FUN_08012c9c(iVar3,*(int *)(iVar3 + 0x18) + param_1,uVar1,param_1,iVar2), iVar2 != 0)) {
          iVar2 = FUN_08014228(iVar3,0,param_1,0,0);
          if (iVar2 == 0) {
            disableIRQinterrupts();
            do {
                    /* WARNING: Do nothing block with infinite loop */
            } while( true );
          }
        }
        (**(code **)(iVar3 + 0x24))(iVar3);
        return;
      }
    }
    else if (*DAT_20000180 == 0) {
      uVar4 = 1;
    }
    else {
      uVar4 = 0;
    }
    FUN_08013410(DAT_20000170,param_1 - uVar1,uVar4);
    iVar2 = FUN_080140f8();
    if (iVar2 == 0) {
      FUN_080133d4();
      return;
    }
  }
  else {
    FUN_080140f8();
  }
  return;
}



/* ==== 08012e8c FUN_08012e8c ==== */

void FUN_08012e8c(void)

{
  if (*DAT_20000168 == 0) {
    DAT_20000150 = 0xffffffff;
  }
  else {
    DAT_20000150 = *(undefined4 *)(*(int *)(DAT_20000168[3] + 0xc) + 4);
  }
  return;
}



/* ==== 08012eac FUN_08012eac ==== */

uint FUN_08012eac(uint *param_1)

{
  uint uVar1;
  bool bVar2;
  
  uVar1 = FUN_08013eec();
  bVar2 = uVar1 < DAT_20000178;
  if (bVar2) {
    FUN_08012ed4();
  }
  *param_1 = (uint)bVar2;
  DAT_20000178 = uVar1;
  return uVar1;
}



/* ==== 08012ed4 FUN_08012ed4 ==== */

void FUN_08012ed4(void)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  do {
    while( true ) {
      do {
        piVar1 = DAT_2000017c;
        if (*DAT_2000017c == 0) {
          DAT_2000017c = DAT_20000180;
          DAT_20000180 = piVar1;
          return;
        }
        uVar4 = ((uint *)DAT_2000017c[3])[3];
        uVar5 = *(uint *)DAT_2000017c[3];
        FUN_0801320c(uVar4 + 4);
        (**(code **)(uVar4 + 0x24))(uVar4);
      } while (*(int *)(uVar4 + 0x1c) != 1);
      uVar2 = *(int *)(uVar4 + 0x18) + uVar5;
      if (uVar2 <= uVar5) break;
      *(uint *)(uVar4 + 0x10) = uVar4;
      *(uint *)(uVar4 + 4) = uVar2;
      FUN_08013314(DAT_2000017c,uVar4 + 4);
    }
    iVar3 = FUN_08014228(uVar4,0,uVar5,0,0);
  } while (iVar3 != 0);
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08012f74 FUN_08012f74 ==== */

void FUN_08012f74(int param_1)

{
  char cVar1;
  int iVar2;
  
  FUN_0801335c();
  cVar1 = *(char *)(param_1 + 0x45);
  while (('\0' < cVar1 && (*(int *)(param_1 + 0x24) != 0))) {
    iVar2 = FUN_08014094(param_1 + 0x24);
    if (iVar2 != 0) {
      FUN_080136dc();
    }
    cVar1 = cVar1 + -1;
  }
  *(undefined1 *)(param_1 + 0x45) = 0xff;
  FUN_08013374();
  FUN_0801335c();
  cVar1 = *(char *)(param_1 + 0x44);
  while (('\0' < cVar1 && (*(int *)(param_1 + 0x10) != 0))) {
    iVar2 = FUN_08014094(param_1 + 0x10);
    if (iVar2 != 0) {
      FUN_080136dc();
    }
    cVar1 = cVar1 + -1;
  }
  *(undefined1 *)(param_1 + 0x44) = 0xff;
  FUN_08013374();
  return;
}



/* ==== 08012fe4 FUN_08012fe4 ==== */

int FUN_08012fe4(int param_1)

{
  uint uVar1;
  
  FUN_080034dc();
  for (uVar1 = FUN_08003528(param_1); uVar1 < 0xf; uVar1 = uVar1 + 1) {
    *(undefined1 *)(param_1 + uVar1) = 0x20;
  }
  *(undefined1 *)(param_1 + uVar1) = 0;
  return param_1 + uVar1;
}



/* ==== 08013008 FUN_08013008 ==== */

uint FUN_08013008(uint param_1)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = 0;
  FUN_0801380c();
  if (DAT_20000190 == (int *)0x0) {
    FUN_08012b68();
  }
  if (((param_1 & DAT_2000019c) == 0) && (param_1 != 0)) {
    uVar3 = param_1 + 8;
    if ((param_1 & 7) != 0) {
      uVar3 = (8 - (param_1 & 7)) + uVar3;
      if ((uVar3 & 7) != 0) {
        disableIRQinterrupts();
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
    }
    if ((uVar3 != 0) && (uVar3 <= DAT_20000194)) {
      piVar1 = (int *)&DAT_200001a0;
      piVar2 = DAT_200001a0;
      while (((uint)piVar2[1] < uVar3 && ((int *)*piVar2 != (int *)0x0))) {
        piVar1 = piVar2;
        piVar2 = (int *)*piVar2;
      }
      if (piVar2 != DAT_20000190) {
        iVar5 = *piVar1;
        *piVar1 = *piVar2;
        uVar4 = iVar5 + 8;
        if (0x10 < piVar2[1] - uVar3) {
          if (((int)piVar2 + uVar3 & 7) != 0) {
            disableIRQinterrupts();
            do {
                    /* WARNING: Do nothing block with infinite loop */
            } while( true );
          }
          *(uint *)((int)piVar2 + uVar3 + 4) = piVar2[1] - uVar3;
          piVar2[1] = uVar3;
          FUN_08012c50();
        }
        DAT_20000194 = DAT_20000194 - piVar2[1];
        if (DAT_20000194 < DAT_20000198) {
          DAT_20000198 = DAT_20000194;
        }
        uVar3 = piVar2[1] | DAT_2000019c;
        *piVar2 = 0;
        piVar2[1] = uVar3;
      }
    }
  }
  FUN_080140f8();
  if ((uVar4 & 7) == 0) {
    return uVar4;
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080130b8 FUN_080130b8 ==== */

int FUN_080130b8(void)

{
  if (DAT_20000128 != 0) {
    *(int *)(DAT_20000128 + 0x50) = *(int *)(DAT_20000128 + 0x50) + 1;
  }
  return DAT_20000128;
}



/* ==== 080130d0 FUN_080130d0 ==== */

int FUN_080130d0(int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + -4) = 0x1000000;
  *(undefined4 *)(param_1 + -8) = param_2;
  *(undefined **)(param_1 + -0xc) = &DAT_08012f35;
  *(undefined4 *)(param_1 + -0x20) = param_3;
  return param_1 + -0x40;
}



/* ==== 080130f0 vec23_080130f0 ==== */

void vec23_080130f0(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007e2c(0x17);
  cVar2 = FUN_08007e2c(0x37);
  if (cVar1 != '\0') {
    if ((int)((uint)DAT_40044f5e << 0x1b) < 0) {
      DAT_40044f5e = DAT_40044f5e & 0xef;
      FUN_08007b98(0x17);
    }
    if ((int)((uint)DAT_40044f5e << 0x1c) < 0) {
      DAT_40044f5e = DAT_40044f5e & 0xf7;
      FUN_08007b98(0x17);
      DAT_20000080 = DAT_20000080 + 1;
    }
  }
  if (cVar2 != '\0') {
    FUN_08007b98(0x37);
    DAT_20000084 = DAT_20000084 + 1;
  }
  return;
}



/* ==== 0801315c vec8_0801315c ==== */

void vec8_0801315c(void)

{
  FUN_08007bf0(8);
  (&DAT_200005bc)[DAT_20000106 & 0x1ff] = DAT_40041112;
  DAT_20000106 = DAT_20000106 + 1;
  return;
}



/* ==== 0801318c vec7_0801318c ==== */

void vec7_0801318c(void)

{
  FUN_08007bf0(7);
  if (DAT_20000104 != 0) {
    DAT_40041110 = *DAT_20000100;
    DAT_20000100 = DAT_20000100 + 1;
    DAT_20000104 = DAT_20000104 + -1;
  }
  return;
}



/* ==== 080131c0 vec11_080131c0 ==== */

void vec11_080131c0(void)

{
  FUN_08007bf0(0xb);
  (&DAT_20006770)[DAT_20000108 & 0x1ff] = DAT_40041312;
  DAT_20000108 = DAT_20000108 + 1;
  return;
}



/* ==== 080131f0 vec10_080131f0 ==== */

void vec10_080131f0(void)

{
  FUN_08007bf0(10);
  DAT_40041310 = *DAT_200000d0;
  return;
}



/* ==== 0801320c FUN_0801320c ==== */

void FUN_0801320c(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 0x10);
  *(undefined4 *)(*(int *)(param_1 + 4) + 8) = *(undefined4 *)(param_1 + 8);
  *(undefined4 *)(*(int *)(param_1 + 8) + 4) = *(undefined4 *)(param_1 + 4);
  if (piVar1[1] == param_1) {
    piVar1[1] = *(int *)(param_1 + 8);
  }
  *(undefined4 *)(param_1 + 0x10) = 0;
  *piVar1 = *piVar1 + -1;
  return;
}



/* ==== 08013230 FUN_08013230 ==== */

int FUN_08013230(int param_1,undefined4 param_2,undefined4 *param_3,undefined4 param_4)

{
  int iVar1;
  uint extraout_r2;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 0xf;
  FUN_0801380c(param_1,param_2,param_2,param_4,param_4);
  if (DAT_20000130 <= extraout_r2) {
    do {
      iVar3 = iVar3 + -1;
      iVar1 = FUN_08012cf0(iVar2 * 0x24 + param_1,&DAT_200007fc + iVar3 * 5,1);
      iVar2 = iVar1 + iVar2;
    } while (iVar3 != 0);
    iVar3 = FUN_08012cf0(iVar2 * 0x24 + param_1,DAT_20000168,2);
    iVar1 = FUN_08012cf0((iVar3 + iVar2) * 0x24 + param_1,DAT_2000016c,2);
    iVar1 = iVar1 + iVar3 + iVar2;
    iVar3 = FUN_08012cf0(iVar1 * 0x24 + param_1,&DAT_20000964,4);
    iVar3 = iVar3 + iVar1;
    iVar2 = FUN_08012cf0(iVar3 * 0x24 + param_1,&DAT_20000978,3);
    iVar2 = iVar2 + iVar3;
    if (param_3 != (undefined4 *)0x0) {
      *param_3 = DAT_20000164;
    }
  }
  FUN_080140f8();
  return iVar2;
}



/* ==== 080132c4 FUN_080132c4 ==== */

void FUN_080132c4(undefined4 param_1,undefined4 param_2)

{
  undefined1 auStack_38 [52];
  
  FUN_080032d4(auStack_38,&DAT_080132e0,param_2);
  FUN_0800cd8c(auStack_38,0x32);
  return;
}



/* ==== 080132f8 FUN_080132f8 ==== */

void FUN_080132f8(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  puVar1 = param_1 + 2;
  param_1[1] = puVar1;
  param_1[3] = puVar1;
  param_1[2] = 0xffffffff;
  param_1[4] = puVar1;
  *param_1 = 0;
  return;
}



/* ==== 0801330e FUN_0801330e ==== */

void FUN_0801330e(int param_1)

{
  *(undefined4 *)(param_1 + 0x10) = 0;
  return;
}



/* ==== 08013314 FUN_08013314 ==== */

void FUN_08013314(int *param_1,uint *param_2)

{
  uint *puVar1;
  uint uVar2;
  
  if (*param_2 == 0xffffffff) {
    puVar1 = (uint *)param_1[4];
  }
  else {
    puVar1 = (uint *)(param_1 + 2);
    while (*(uint *)puVar1[1] <= *param_2) {
      puVar1 = (uint *)puVar1[1];
    }
  }
  uVar2 = puVar1[1];
  param_2[1] = uVar2;
  *(uint **)(uVar2 + 8) = param_2;
  param_2[2] = (uint)puVar1;
  puVar1[1] = (uint)param_2;
  param_2[4] = (uint)param_1;
  *param_1 = *param_1 + 1;
  return;
}



/* ==== 08013344 FUN_08013344 ==== */

void FUN_08013344(int *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_1[1];
  *(int *)(param_2 + 4) = iVar1;
  *(undefined4 *)(param_2 + 8) = *(undefined4 *)(iVar1 + 8);
  *(int *)(*(int *)(iVar1 + 8) + 4) = param_2;
  *(int *)(iVar1 + 8) = param_2;
  *(int **)(param_2 + 0x10) = param_1;
  *param_1 = *param_1 + 1;
  return;
}



/* ==== 0801335c FUN_0801335c ==== */

void FUN_0801335c(void)

{
  disableIRQinterrupts();
  DAT_200001a8 = DAT_200001a8 + 1;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}



/* ==== 08013374 FUN_08013374 ==== */

void FUN_08013374(void)

{
  if (DAT_200001a8 == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  DAT_200001a8 = DAT_200001a8 + -1;
  if (DAT_200001a8 == 0) {
    enableIRQinterrupts();
  }
  return;
}



/* ==== 08013390 FUN_08013390 ==== */

void FUN_08013390(int param_1)

{
  if (param_1 != 0) {
    if ((*(uint *)(param_1 + -4) & DAT_2000019c) == 0) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    if (*(int *)(param_1 + -8) != 0) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    *(uint *)(param_1 + -4) = *(uint *)(param_1 + -4) & ~DAT_2000019c;
    FUN_0801380c();
    DAT_20000194 = *(int *)(param_1 + -4) + DAT_20000194;
    FUN_08012c50((int *)(param_1 + -8));
    FUN_080140f8();
  }
  return;
}



/* ==== 080133d4 FUN_080133d4 ==== */

void FUN_080133d4(void)

{
  DAT_e000ed04 = 0x10000000;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}



/* ==== 080133ec FUN_080133ec ==== */

void FUN_080133ec(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if ((&DAT_200007bc)[uVar1 * 2] == 0) {
      (&DAT_200007bc)[uVar1 * 2] = param_2;
      *(undefined4 *)(uVar1 * 8 + 0x200007c0) = param_1;
      return;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  return;
}



/* ==== 08013410 FUN_08013410 ==== */

void FUN_08013410(int param_1,undefined4 param_2,undefined4 param_3)

{
  FUN_0801335c();
  if (*(char *)(param_1 + 0x44) == -1) {
    *(undefined1 *)(param_1 + 0x44) = 0;
  }
  if (*(char *)(param_1 + 0x45) == -1) {
    *(undefined1 *)(param_1 + 0x45) = 0;
  }
  FUN_08013374();
  if (*(int *)(param_1 + 0x38) == 0) {
    FUN_0801370c(param_1 + 0x24,param_2,param_3);
  }
  FUN_08012f74(param_1);
  return;
}



/* ==== 08013454 FUN_08013454 ==== */

void FUN_08013454(int param_1)

{
  int iVar1;
  undefined4 extraout_r2;
  
  if (param_1 != 0) {
    if (DAT_20000158 != 0) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    FUN_0801380c();
    FUN_08012904(extraout_r2,0);
    iVar1 = FUN_080140f8();
    if (iVar1 != 0) {
      return;
    }
  }
  FUN_080133d4();
  return;
}



/* ==== 08013484 FUN_08013484 ==== */

void FUN_08013484(int param_1)

{
  FUN_0801335c();
  if (param_1 == 0) {
    param_1 = DAT_20000128;
  }
  FUN_0801320c(param_1 + 4);
  if (*(int *)(param_1 + 0x28) != 0) {
    FUN_0801320c(param_1 + 0x18);
  }
  DAT_2000014c = DAT_2000014c + 1;
  if (param_1 == DAT_20000128) {
    FUN_08013344(&DAT_20000964,param_1 + 4);
    DAT_2000012c = DAT_2000012c + 1;
  }
  else {
    DAT_20000130 = DAT_20000130 + -1;
    FUN_08012b56(param_1);
    FUN_08012e8c();
  }
  FUN_08013374();
  if ((DAT_2000013c != 0) && (param_1 == DAT_20000128)) {
    if (DAT_20000158 != 0) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    FUN_080133d4();
  }
  return;
}



/* ==== 080134fc FUN_080134fc ==== */

void FUN_080134fc(int param_1,int *param_2,int param_3,int param_4)

{
  undefined1 uVar1;
  undefined2 uVar2;
  char *pcVar3;
  uint uVar4;
  int iVar5;
  
  if (param_1 == 0) {
    iVar5 = DAT_20000128;
  }
  else {
    iVar5 = param_1;
  }
  *param_2 = iVar5;
  param_2[1] = iVar5 + 0x34;
  param_2[4] = *(int *)(iVar5 + 0x2c);
  param_2[7] = *(int *)(iVar5 + 0x30);
  param_2[2] = *(int *)(iVar5 + 0x44);
  if ((char)param_2[3] == '\x03') {
    FUN_0801380c();
    if (*(int *)(iVar5 + 0x28) != 0) {
      *(undefined1 *)(param_2 + 3) = 2;
    }
    FUN_080140f8();
  }
  param_2[5] = *(int *)(iVar5 + 0x4c);
  param_2[6] = *(int *)(iVar5 + 0x54);
  if (param_4 == 5) {
    uVar1 = FUN_08011c68(param_1);
    *(undefined1 *)(param_2 + 3) = uVar1;
  }
  else {
    *(char *)(param_2 + 3) = (char)param_4;
  }
  uVar2 = 0;
  if (param_3 != 0) {
    uVar4 = 0;
    for (pcVar3 = *(char **)(iVar5 + 0x30); *pcVar3 == -0x5b; pcVar3 = pcVar3 + 1) {
      uVar4 = uVar4 + 1;
    }
    uVar2 = (undefined2)(uVar4 >> 2);
  }
  *(undefined2 *)(param_2 + 8) = uVar2;
  return;
}



/* ==== 08013578 FUN_08013578 ==== */

void FUN_08013578(undefined1 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint local_20;
  int local_18;
  
  *param_1 = 0;
  iVar3 = DAT_20000130;
  local_18 = param_4;
  iVar1 = FUN_08013008(DAT_20000130 * 0x24);
  if (iVar1 != 0) {
    uVar2 = FUN_08013230(iVar1,iVar3,&local_18);
    local_18 = FUN_080036e0(local_18,100);
    if (local_18 != 0) {
      for (local_20 = 0; local_20 < uVar2; local_20 = local_20 + 1) {
        iVar4 = local_20 * 0x24 + iVar1;
        iVar3 = FUN_080036e0(*(undefined4 *)(iVar4 + 0x18),local_18);
        iVar4 = FUN_08012fe4(param_1,*(undefined4 *)(iVar4 + 4));
        if (iVar3 == 0) {
          FUN_080032d4(iVar4,"\t%u\t\t<1%%\r\n",*(undefined4 *)(local_20 * 0x24 + iVar1 + 0x18));
        }
        else {
          FUN_080032d4(iVar4,"\t%u\t\t%u%%\r\n",*(undefined4 *)(local_20 * 0x24 + iVar1 + 0x18),iVar3);
        }
        iVar3 = FUN_08003528(iVar4);
        param_1 = (undefined1 *)(iVar3 + iVar4);
      }
    }
    FUN_08013390(iVar1);
  }
  return;
}



/* ==== 08013630 FUN_08013630 ==== */

undefined8 FUN_08013630(undefined1 *param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined1 *local_20;
  undefined4 local_1c;
  uint local_14;
  
  *param_1 = 0;
  iVar4 = DAT_20000130;
  iVar2 = FUN_08013008(DAT_20000130 * 0x24);
  local_20 = param_1;
  local_1c = param_2;
  if (iVar2 != 0) {
    uVar3 = FUN_08013230(iVar2,iVar4,0);
    for (local_14 = 0; local_14 < uVar3; local_14 = local_14 + 1) {
      iVar4 = local_14 * 0x24 + iVar2;
      cVar1 = *(char *)(iVar4 + 0xc);
      if (cVar1 == '\x01') {
        uVar6 = 0x52;
      }
      else if (cVar1 == '\x02') {
        uVar6 = 0x42;
      }
      else if (cVar1 == '\x03') {
        uVar6 = 0x53;
      }
      else if (cVar1 == '\x04') {
        uVar6 = 0x44;
      }
      else {
        uVar6 = 0;
      }
      iVar4 = FUN_08012fe4(param_1,*(undefined4 *)(iVar4 + 4));
      iVar5 = local_14 * 0x24 + iVar2;
      local_20 = (undefined1 *)(uint)*(ushort *)(iVar5 + 0x20);
      local_1c = *(undefined4 *)(iVar5 + 8);
      FUN_080032d4(iVar4,"\t%c\t%u\t%u\t%u\r\n",uVar6,*(undefined4 *)(iVar5 + 0x10));
      iVar5 = FUN_08003528(iVar4);
      param_1 = (undefined1 *)(iVar5 + iVar4);
    }
    FUN_08013390(iVar2);
  }
  return CONCAT44(local_1c,local_20);
}



/* ==== 080136dc FUN_080136dc ==== */

void FUN_080136dc(void)

{
  DAT_20000144 = 1;
  return;
}



/* ==== 080136e8 FUN_080136e8 ==== */

void FUN_080136e8(int param_1,undefined4 param_2)

{
  if (param_1 != 0) {
    FUN_08013314(param_1,DAT_20000128 + 0x18);
    FUN_08012904(param_2,1);
    return;
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0801370c FUN_0801370c ==== */

void FUN_0801370c(int param_1,undefined4 param_2,int param_3)

{
  if (param_1 == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  FUN_08013344(param_1,DAT_20000128 + 0x18);
  if (param_3 != 0) {
    param_2 = 0xffffffff;
  }
  FUN_08012904(param_2,param_3);
  return;
}



/* ==== 0801373c FUN_0801373c ==== */

void FUN_0801373c(int param_1)

{
  uint uVar1;
  
  if ((param_1 != 0) && (*(uint *)(param_1 + 0x2c) < *(uint *)(DAT_20000128 + 0x2c))) {
    if (-1 < *(int *)(param_1 + 0x18)) {
      *(int *)(param_1 + 0x18) = 0xf - *(int *)(DAT_20000128 + 0x2c);
    }
    if (*(undefined4 **)(param_1 + 0x14) != &DAT_200007fc + *(int *)(param_1 + 0x2c) * 5) {
      *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(DAT_20000128 + 0x2c);
      return;
    }
    FUN_0801320c(param_1 + 4);
    uVar1 = *(uint *)(DAT_20000128 + 0x2c);
    *(uint *)(param_1 + 0x2c) = uVar1;
    if (DAT_20000138 < uVar1) {
      DAT_20000138 = uVar1;
    }
    FUN_08013344(&DAT_200007fc + uVar1 * 5,param_1 + 4);
  }
  return;
}



/* ==== 080137a0 FUN_080137a0 ==== */

void FUN_080137a0(undefined4 *param_1)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = DAT_20000148;
    param_1[1] = DAT_20000134;
    return;
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080137b8 FUN_080137b8 ==== */

void FUN_080137b8(void)

{
  int iVar1;
  
  iVar1 = FUN_08013dd8(&LAB_08012bac_1,"IDLE",0x80,0,0,&DAT_20000154);
  if ((iVar1 == 1) && (iVar1 = FUN_080141e8(), iVar1 == 1)) {
    disableIRQinterrupts();
    DAT_20000150 = 0xffffffff;
    DAT_2000013c = 1;
    DAT_20000134 = 0;
    FUN_0801397c(DAT_20000164);
  }
  else if (iVar1 == -1) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  return;
}



/* ==== 0801380c FUN_0801380c ==== */

void FUN_0801380c(void)

{
  DAT_20000158 = DAT_20000158 + 1;
  return;
}



/* ==== 0801381c FUN_0801381c ==== */

void FUN_0801381c(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = DAT_20000164;
  if (DAT_20000158 != 0) {
    DAT_20000144 = 1;
    return;
  }
  DAT_20000144 = 0;
  DAT_20000160 = DAT_20000164;
  if (DAT_2000015c < DAT_20000164) {
    DAT_20000128[0x15] = DAT_20000128[0x15] + (DAT_20000164 - DAT_2000015c);
  }
  DAT_2000015c = uVar1;
  if (*DAT_20000128 <= DAT_20000128[0xc]) {
    FUN_080132c4(DAT_20000128,DAT_20000128 + 0xd);
  }
  while( true ) {
    if ((&DAT_200007fc)[DAT_20000138 * 5] != 0) {
      iVar2 = DAT_20000138 * 0x14;
      iVar3 = *(int *)(*(int *)(&DAT_20000800 + iVar2) + 4);
      *(int *)(&DAT_20000800 + iVar2) = iVar3;
      if (iVar3 == iVar2 + 0x20000804) {
        iVar3 = *(int *)(iVar3 + 4);
        *(int *)(&DAT_20000800 + iVar2) = iVar3;
      }
      DAT_20000128 = (uint *)*(undefined4 *)(iVar3 + 0xc);
      return;
    }
    if (DAT_20000138 == 0) break;
    DAT_20000138 = DAT_20000138 + -1;
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0801396c vec-14_0801396c ==== */

void vec_14_0801396c(void)

{
  DAT_20000124 = DAT_20000124 + 1;
  return;
}



/* ==== 0801397c FUN_0801397c ==== */

undefined4 FUN_0801397c(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = DAT_e000ed20;
  DAT_e000ed20 = uVar1 | 0xff0000;
  uVar1 = DAT_e000ed20;
  DAT_e000ed20 = uVar1 | 0xff000000;
  iVar2 = FUN_080036e0(DAT_20000458,1000);
  DAT_e000e014 = iVar2 + -1;
  DAT_e000e010 = 7;
  DAT_200001a8 = 0;
  FUN_080031a4();
  return 0;
}



/* ==== 080139c8 FUN_080139c8 ==== */

void FUN_080139c8(void)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = FUN_080031cc();
  iVar2 = FUN_08013ef8();
  if (iVar2 != 0) {
    DAT_e000ed04 = 0x10000000;
  }
  FUN_080031d4(uVar1);
  return;
}



/* ==== 080139ec FUN_080139ec ==== */

int * FUN_080139ec(int param_1,int param_2,undefined1 param_3)

{
  int iVar1;
  int *piVar2;
  
  if (param_1 == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_2 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = param_2 * param_1;
  }
  piVar2 = (int *)FUN_08013008(iVar1 + 0x50);
  if (piVar2 != (int *)0x0) {
    if (param_2 == 0) {
      *piVar2 = (int)piVar2;
    }
    else {
      *piVar2 = (int)(piVar2 + 0x14);
    }
    piVar2[0x10] = param_2;
    piVar2[0xf] = param_1;
    FUN_08013b6a(piVar2,1);
    *(undefined1 *)(piVar2 + 0x13) = param_3;
  }
  return piVar2;
}



/* ==== 08013a30 FUN_08013a30 ==== */

undefined4 FUN_08013a30(int *param_1,int param_2,int param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  undefined1 auStack_30 [12];
  int *piStack_24;
  int local_20;
  int local_1c;
  int local_18;
  
  bVar1 = false;
  if (param_1 == (int *)0x0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((param_2 == 0) && (param_1[0x10] != 0)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  piStack_24 = param_1;
  local_20 = param_2;
  local_1c = param_3;
  local_18 = param_4;
  iVar2 = FUN_08013ecc();
  if ((iVar2 == 0) && (local_1c != 0)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  while( true ) {
    FUN_0801335c();
    iVar2 = param_1[0xe];
    if (iVar2 != 0) break;
    if (local_1c == 0) {
      FUN_08013374();
      return 0;
    }
    if (!bVar1) {
      FUN_080137a0(auStack_30);
      bVar1 = true;
    }
    FUN_08013374();
    FUN_0801380c();
    FUN_0801335c();
    if ((char)param_1[0x11] == -1) {
      *(undefined1 *)(param_1 + 0x11) = 0;
    }
    if (*(char *)((int)param_1 + 0x45) == -1) {
      *(undefined1 *)((int)param_1 + 0x45) = 0;
    }
    FUN_08013374();
    iVar2 = FUN_08013d84(auStack_30,&local_1c);
    if (iVar2 == 0) {
      iVar2 = FUN_08012cd4(param_1);
      if (iVar2 == 0) {
        FUN_08012f74(param_1);
        FUN_080140f8();
      }
      else {
        if (*param_1 == 0) {
          FUN_0801335c();
          FUN_0801373c(param_1[1]);
          FUN_08013374();
        }
        FUN_080136e8(param_1 + 9,local_1c);
        FUN_08012f74(param_1);
        iVar2 = FUN_080140f8();
        if (iVar2 == 0) {
          FUN_080133d4();
        }
      }
    }
    else {
      FUN_08012f74();
      FUN_080140f8();
      iVar2 = FUN_08012cd4(param_1);
      if (iVar2 != 0) {
        return 0;
      }
    }
  }
  iVar3 = param_1[3];
  FUN_08012ac0(param_1,local_20);
  if (local_18 == 0) {
    param_1[0xe] = iVar2 + -1;
    if (*param_1 == 0) {
      iVar2 = FUN_080130b8();
      param_1[1] = iVar2;
    }
    if (param_1[4] == 0) goto LAB_08013a98;
    param_1 = param_1 + 4;
  }
  else {
    param_1[3] = iVar3;
    if (param_1[9] == 0) goto LAB_08013a98;
    param_1 = param_1 + 9;
  }
  iVar2 = FUN_08014094(param_1);
  if (iVar2 != 0) {
    FUN_080133d4();
  }
LAB_08013a98:
  FUN_08013374();
  return 1;
}



/* ==== 08013b6a FUN_08013b6a ==== */

undefined4 FUN_08013b6a(int *param_1,int param_2)

{
  int iVar1;
  
  if (param_1 == (int *)0x0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  FUN_0801335c();
  param_1[1] = param_1[0x10] * param_1[0xf] + *param_1;
  param_1[0xe] = 0;
  param_1[2] = *param_1;
  param_1[3] = param_1[0x10] * (param_1[0xf] + -1) + *param_1;
  *(undefined1 *)(param_1 + 0x11) = 0xff;
  *(undefined1 *)((int)param_1 + 0x45) = 0xff;
  if (param_2 == 0) {
    if ((param_1[4] != 0) && (iVar1 = FUN_08014094(param_1 + 4), iVar1 != 0)) {
      FUN_080133d4();
    }
  }
  else {
    FUN_080132f8();
    FUN_080132f8(param_1 + 9);
  }
  FUN_08013374();
  return 1;
}



/* ==== 08013bd8 FUN_08013bd8 ==== */

undefined4 FUN_08013bd8(int param_1,int param_2,int param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  undefined1 auStack_30 [12];
  int iStack_24;
  int local_20;
  int local_1c;
  int iStack_18;
  
  bVar1 = false;
  if (param_1 == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((param_2 == 0) && (*(int *)(param_1 + 0x40) != 0)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((param_4 == 2) && (*(int *)(param_1 + 0x3c) != 1)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  iStack_24 = param_1;
  local_20 = param_2;
  local_1c = param_3;
  iStack_18 = param_4;
  iVar2 = FUN_08013ecc();
  if ((iVar2 == 0) && (local_1c != 0)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  while( true ) {
    FUN_0801335c();
    if ((*(uint *)(param_1 + 0x38) < *(uint *)(param_1 + 0x3c)) || (param_4 == 2)) {
      iVar2 = FUN_08012ae6(param_1,local_20,param_4);
      if (*(int *)(param_1 + 0x24) != 0) {
        iVar2 = FUN_08014094(param_1 + 0x24);
      }
      if (iVar2 != 0) {
        FUN_080133d4();
      }
      FUN_08013374();
      return 1;
    }
    if (local_1c == 0) {
      FUN_08013374();
      return 0;
    }
    if (!bVar1) {
      FUN_080137a0(auStack_30);
      bVar1 = true;
    }
    FUN_08013374();
    FUN_0801380c();
    FUN_0801335c();
    if (*(char *)(param_1 + 0x44) == -1) {
      *(undefined1 *)(param_1 + 0x44) = 0;
    }
    if (*(char *)(param_1 + 0x45) == -1) {
      *(undefined1 *)(param_1 + 0x45) = 0;
    }
    FUN_08013374();
    iVar2 = FUN_08013d84(auStack_30,&local_1c);
    if (iVar2 != 0) break;
    FUN_0801335c();
    iVar2 = *(int *)(param_1 + 0x38);
    iVar3 = *(int *)(param_1 + 0x3c);
    FUN_08013374();
    if (iVar2 == iVar3) {
      FUN_080136e8(param_1 + 0x10,local_1c);
      FUN_08012f74(param_1);
      iVar2 = FUN_080140f8();
      if (iVar2 == 0) {
        FUN_080133d4();
      }
    }
    else {
      FUN_08012f74(param_1);
      FUN_080140f8();
    }
  }
  FUN_08012f74(param_1);
  FUN_080140f8();
  return 0;
}



/* ==== 08013cf6 FUN_08013cf6 ==== */

undefined4 FUN_08013cf6(int param_1,int param_2,undefined4 *param_3,int param_4)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  
  if (param_1 == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((param_2 == 0) && (*(int *)(param_1 + 0x40) != 0)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((param_4 == 2) && (*(int *)(param_1 + 0x3c) != 1)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  uVar2 = FUN_080031cc();
  if ((*(uint *)(param_1 + 0x38) < *(uint *)(param_1 + 0x3c)) || (param_4 == 2)) {
    cVar1 = *(char *)(param_1 + 0x45);
    FUN_08012ae6(param_1,param_2,param_4);
    if (cVar1 == -1) {
      if (((*(int *)(param_1 + 0x24) != 0) && (iVar3 = FUN_08014094(param_1 + 0x24), iVar3 != 0)) && (param_3 != (undefined4 *)0x0)) {
        *param_3 = 1;
      }
    }
    else {
      *(char *)(param_1 + 0x45) = cVar1 + '\x01';
    }
    uVar4 = 1;
  }
  else {
    uVar4 = 0;
  }
  FUN_080031d4(uVar2);
  return uVar4;
}



/* ==== 08013d84 FUN_08013d84 ==== */

undefined4 FUN_08013d84(int *param_1,uint *param_2)

{
  uint uVar1;
  undefined4 uVar2;
  
  if (param_1 == (int *)0x0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_2 == (uint *)0x0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  FUN_0801335c();
  uVar1 = *param_2;
  if (uVar1 == 0xffffffff) {
LAB_08013dbe:
    uVar2 = 0;
  }
  else {
    if ((*param_1 == DAT_20000148) || (DAT_20000134 < (uint)param_1[1])) {
      if (DAT_20000134 - param_1[1] < uVar1) {
        *param_2 = uVar1 - (DAT_20000134 - param_1[1]);
        FUN_080137a0(param_1);
        goto LAB_08013dbe;
      }
    }
    uVar2 = 1;
  }
  FUN_08013374();
  return uVar2;
}



/* ==== 08013dd8 FUN_08013dd8 ==== */

undefined4 FUN_08013dd8(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_08013008(param_3 << 2);
  if (iVar1 != 0) {
    iVar2 = FUN_08013008(0x60);
    if (iVar2 != 0) {
      *(int *)(iVar2 + 0x30) = iVar1;
      FUN_08012bc4(param_1,param_2,param_3,param_4,param_5,param_6,iVar2,0);
      FUN_0801295c(iVar2);
      return 1;
    }
    FUN_08013390(iVar1);
  }
  return 0xffffffff;
}



/* ==== 08013e28 FUN_08013e28 ==== */
/* failed */

/* ==== 08013ecc FUN_08013ecc ==== */

undefined4 FUN_08013ecc(void)

{
  if (DAT_2000013c == 0) {
    return 1;
  }
  if (DAT_20000158 == 0) {
    return 2;
  }
  return 0;
}



/* ==== 08013eec FUN_08013eec ==== */

undefined4 FUN_08013eec(void)

{
  return DAT_20000134;
}



/* ==== 08013ef8 FUN_08013ef8 ==== */

undefined4 FUN_08013ef8(void)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  
  piVar1 = DAT_20000168;
  uVar5 = 0;
  if (DAT_20000158 == 0) {
    uVar4 = DAT_20000134 + 1;
    DAT_20000134 = uVar4;
    if (uVar4 == 0) {
      if (*DAT_20000168 != 0) {
        disableIRQinterrupts();
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
      DAT_20000168 = DAT_2000016c;
      DAT_2000016c = piVar1;
      DAT_20000148 = DAT_20000148 + 1;
      FUN_08012e8c();
    }
    if (DAT_20000150 <= uVar4) {
      while (*DAT_20000168 != 0) {
        iVar3 = *(int *)(DAT_20000168[3] + 0xc);
        uVar2 = *(uint *)(iVar3 + 4);
        if (uVar4 < uVar2) goto LAB_08013f56;
        FUN_0801320c(iVar3 + 4);
        if (*(int *)(iVar3 + 0x28) != 0) {
          FUN_0801320c(iVar3 + 0x18);
        }
        uVar2 = *(uint *)(iVar3 + 0x2c);
        if (DAT_20000138 < uVar2) {
          DAT_20000138 = uVar2;
        }
        FUN_08013344(&DAT_200007fc + uVar2 * 5,iVar3 + 4);
        if (*(uint *)(DAT_20000128 + 0x2c) <= *(uint *)(iVar3 + 0x2c)) {
          uVar5 = 1;
        }
      }
      uVar2 = 0xffffffff;
LAB_08013f56:
      DAT_20000150 = uVar2;
    }
    if (1 < (uint)(&DAT_200007fc)[*(int *)(DAT_20000128 + 0x2c) * 5]) {
      uVar5 = 1;
    }
  }
  else {
    DAT_20000140 = DAT_20000140 + 1;
  }
  if (DAT_20000144 != 0) {
    uVar5 = 1;
  }
  return uVar5;
}



/* ==== 08013fb4 FUN_08013fb4 ==== */

bool FUN_08013fb4(uint param_1,uint param_2,undefined4 *param_3,int param_4)

{
  bool bVar1;
  
  FUN_0801335c();
  if (*(char *)(DAT_20000128 + 0x5c) != '\x02') {
    *(uint *)(DAT_20000128 + 0x58) = *(uint *)(DAT_20000128 + 0x58) & ~param_1;
    *(undefined1 *)(DAT_20000128 + 0x5c) = 1;
    if (param_4 != 0) {
      FUN_08012904(param_4);
      FUN_080133d4();
    }
  }
  FUN_08013374();
  FUN_0801335c();
  if (param_3 != (undefined4 *)0x0) {
    *param_3 = *(undefined4 *)(DAT_20000128 + 0x58);
  }
  bVar1 = *(char *)(DAT_20000128 + 0x5c) != '\x01';
  if (bVar1) {
    *(uint *)(DAT_20000128 + 0x58) = *(uint *)(DAT_20000128 + 0x58) & ~param_2;
  }
  *(undefined1 *)(DAT_20000128 + 0x5c) = 0;
  FUN_08013374();
  return bVar1;
}



/* ==== 08014030 FUN_08014030 ==== */

undefined4 FUN_08014030(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = 0;
  if (param_1 != 0) {
    if (param_1 != DAT_20000128) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    if (*(int *)(param_1 + 0x50) == 0) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    iVar3 = *(int *)(param_1 + 0x50) + -1;
    *(int *)(param_1 + 0x50) = iVar3;
    if ((*(int *)(param_1 + 0x2c) != *(int *)(param_1 + 0x4c)) && (iVar3 == 0)) {
      FUN_0801320c(param_1 + 4);
      *(int *)(param_1 + 0x2c) = *(int *)(param_1 + 0x4c);
      *(int *)(param_1 + 0x18) = 0xf - *(int *)(param_1 + 0x4c);
      uVar2 = *(uint *)(param_1 + 0x2c);
      if (DAT_20000138 < uVar2) {
        DAT_20000138 = uVar2;
      }
      FUN_08013344(&DAT_200007fc + uVar2 * 5,param_1 + 4);
      uVar1 = 1;
    }
  }
  return uVar1;
}



/* ==== 08014094 FUN_08014094 ==== */

undefined4 FUN_08014094(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = *(int *)(*(int *)(param_1 + 0xc) + 0xc);
  if (iVar4 == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  iVar1 = iVar4 + 0x18;
  FUN_0801320c();
  if (DAT_20000158 == 0) {
    FUN_0801320c(iVar4 + 4);
    uVar3 = *(uint *)(iVar4 + 0x2c);
    if (DAT_20000138 < uVar3) {
      DAT_20000138 = uVar3;
    }
    puVar2 = &DAT_200007fc + uVar3 * 5;
    iVar1 = iVar4 + 4;
  }
  else {
    puVar2 = &DAT_20000950;
  }
  FUN_08013344(puVar2,iVar1);
  if (*(uint *)(DAT_20000128 + 0x2c) < *(uint *)(iVar4 + 0x2c)) {
    DAT_20000144 = 1;
    return 1;
  }
  return 0;
}



/* ==== 080140f8 FUN_080140f8 ==== */

undefined4 FUN_080140f8(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = 0;
  uVar4 = 0;
  if (DAT_20000158 == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  FUN_0801335c();
  DAT_20000158 = DAT_20000158 + -1;
  if ((DAT_20000158 == 0) && (DAT_20000130 != 0)) {
    while (DAT_20000950 != 0) {
      iVar3 = *(int *)(DAT_2000095c + 0xc);
      FUN_0801320c(iVar3 + 0x18);
      FUN_0801320c(iVar3 + 4);
      uVar1 = *(uint *)(iVar3 + 0x2c);
      if (DAT_20000138 < uVar1) {
        DAT_20000138 = uVar1;
      }
      FUN_08013344(&DAT_200007fc + uVar1 * 5,iVar3 + 4);
      if (*(uint *)(DAT_20000128 + 0x2c) <= *(uint *)(iVar3 + 0x2c)) {
        DAT_20000144 = 1;
      }
    }
    if (iVar3 != 0) {
      FUN_08012e8c();
    }
    iVar3 = DAT_20000140;
    if (DAT_20000140 != 0) {
      do {
        iVar2 = FUN_08013ef8();
        if (iVar2 != 0) {
          DAT_20000144 = 1;
        }
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
      DAT_20000140 = 0;
    }
    if (DAT_20000144 != 0) {
      uVar4 = 1;
      FUN_080133d4();
    }
  }
  FUN_08013374();
  return uVar4;
}



/* ==== 080141a4 FUN_080141a4 ==== */

undefined4 * FUN_080141a4(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_08013008(0x2c);
  if (puVar1 != (undefined4 *)0x0) {
    if (param_2 == 0) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    FUN_08012a18();
    *puVar1 = param_1;
    puVar1[6] = param_2;
    puVar1[7] = param_3;
    puVar1[8] = param_4;
    puVar1[9] = param_5;
    FUN_0801330e(puVar1 + 1);
  }
  return puVar1;
}



/* ==== 080141e8 FUN_080141e8 ==== */

void FUN_080141e8(void)

{
  int iVar1;
  
  FUN_08012a18();
  if (DAT_20000170 != 0) {
    iVar1 = FUN_08013dd8(&LAB_08012f48_1,"Tmr Svc",0x100,0,7,&DAT_20000174);
    if (iVar1 != 0) {
      return;
    }
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08014228 FUN_08014228 ==== */

undefined8 FUN_08014228(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  undefined4 uVar1;
  int iVar2;
  int local_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  uVar1 = 0;
  if (param_1 == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  local_20 = param_2;
  if (DAT_20000170 != 0) {
    uStack_1c = param_3;
    uStack_18 = param_1;
    if (5 < param_2) {
      uVar1 = FUN_08013cf6(DAT_20000170,&local_20,param_4,0);
      return CONCAT44(local_20,uVar1);
    }
    iVar2 = FUN_08013ecc((int)register0x00000054 + -0x14);
    if (iVar2 != 2) {
      param_5 = 0;
    }
    uVar1 = FUN_08013bd8(DAT_20000170,&local_20,param_5,0);
  }
  return CONCAT44(local_20,uVar1);
}



/* ==== 080142a4 FUN_080142a4 ==== */

undefined4 FUN_080142a4(undefined4 *param_1)

{
  uint uVar1;
  int iVar2;
  
  DAT_4002000c = 0x10;
  DAT_40020020 = 0xf1;
  DAT_40020004 = 0x55;
  DAT_40020008 = 0xaa;
  *param_1 = 0xffffffff;
  do {
    uVar1 = DAT_40020000;
  } while ((uVar1 & 1) == 0);
  uVar1 = DAT_40020000;
  DAT_40020000 = uVar1 | 1;
  DAT_4002000c = 0;
  DAT_40020020 = 0;
  iVar2 = DAT_40020000;
  if (iVar2 << 0x1d < 0) {
    return 1;
  }
  return 0;
}



/* ==== 080142de FUN_080142de ==== */

void FUN_080142de(undefined1 *param_1,uint param_2,undefined1 *param_3)

{
  uint uVar1;
  uint uVar2;
  
  DAT_40020020 = 0xf1;
  for (uVar2 = 0; uVar2 < param_2; uVar2 = uVar2 + 1) {
    DAT_40020004 = 0xaa;
    DAT_40020008 = 0x55;
    *param_1 = *param_3;
    param_1 = param_1 + 1;
    param_3 = param_3 + 1;
    do {
      uVar1 = DAT_40020000;
    } while ((uVar1 & 1) == 0);
    uVar1 = DAT_40020000;
    DAT_40020000 = uVar1 | 1;
  }
  DAT_40020020 = 0;
  return;
}



/* ==== 08014314 FUN_08014314 ==== */

void FUN_08014314(undefined1 *param_1,uint param_2,int param_3)

{
  uint uVar1;
  
  disableIRQinterrupts();
  for (uVar1 = 0; uVar1 < param_2; uVar1 = uVar1 + 1) {
    *(undefined1 *)(param_3 + uVar1) = *param_1;
    param_1 = param_1 + 1;
  }
  enableIRQinterrupts();
  return;
}



/* ==== 08014330 vec31_08014330 ==== */

void vec31_08014330(void)

{
  DAT_4000607c = 0;
  return;
}



/* ==== 08014338 FUN_08014338 ==== */

undefined4 FUN_08014338(char *param_1,uint param_2,undefined1 *param_3)

{
  char cVar1;
  bool bVar2;
  char *pcVar3;
  undefined1 *puVar4;
  uint uVar5;
  char *pcVar6;
  undefined4 local_21c;
  undefined1 local_218 [516];
  
  bVar2 = true;
  local_21c = 0;
  if (param_2 < 0x201) {
    pcVar6 = param_1;
    for (uVar5 = 0; uVar5 < param_2; uVar5 = uVar5 + 1 & 0xffff) {
      cVar1 = *pcVar6;
      pcVar6 = pcVar6 + 1;
      if (cVar1 != -1) {
        bVar2 = false;
      }
    }
    pcVar6 = param_1;
    if (!bVar2) {
      pcVar6 = (char *)((uint)param_1 & 0xfffffe00);
      pcVar3 = pcVar6 + 0x200;
      puVar4 = (undefined1 *)((uint)param_1 & 0xfffffe00);
      if (param_1 + param_2 <= pcVar3) {
        uVar5 = 0;
        do {
          local_218[uVar5] = *puVar4;
          uVar5 = uVar5 + 1 & 0xffff;
          puVar4 = puVar4 + 1;
        } while (uVar5 < 0x200);
      }
      else {
        uVar5 = 0;
        do {
          local_218[uVar5] = *puVar4;
          uVar5 = uVar5 + 1 & 0xffff;
          puVar4 = puVar4 + 1;
        } while (uVar5 < 0x400);
      }
      for (uVar5 = 0; uVar5 < param_2; uVar5 = uVar5 + 1 & 0xffff) {
        local_218[((uint)param_1 & 0x1ff) + uVar5] = *param_3;
        param_3 = param_3 + 1;
      }
      if (param_1 + param_2 <= pcVar3) {
        FUN_080142a4(pcVar6);
        param_3 = local_218;
        param_2 = 0x200;
      }
      else {
        FUN_080142a4(pcVar6);
        FUN_080142a4(pcVar3);
        param_3 = local_218;
        param_2 = 0x400;
      }
    }
    FUN_080142de(pcVar6,param_2,param_3);
  }
  else {
    local_21c = 0x80;
  }
  return local_21c;
}



/* ==== 0801440c FUN_0801440c ==== */

void FUN_0801440c(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  
  uVar1 = param_2 | param_4;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x100000)) {
      if ((param_2 << 1 < 0xffe00000) && (param_4 << 1 < 0xffe00000)) {
        return;
      }
      goto LAB_0801445e;
    }
    if ((int)(uVar1 - 0x100000) < 0) {
      if (param_4 == param_2) {
        return;
      }
      return;
    }
  }
  else {
    if ((int)(uVar1 + 0x100000) < 0) {
      if ((-1 < (int)(param_2 + 0x100000)) && (-1 < (int)(param_4 + 0x100000))) {
        return;
      }
LAB_0801445e:
      FUN_080047f4();
      return;
    }
    if (-1 < (int)(uVar1 - 0x100000)) {
      if (param_2 == param_4) {
        return;
      }
      return;
    }
  }
  return;
}



/* ==== 08014470 FUN_08014470 ==== */

void FUN_08014470(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  
  uVar1 = param_2 | param_4;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x100000)) {
      if ((param_2 << 1 < 0xffe00000) && (param_4 << 1 < 0xffe00000)) {
        return;
      }
      goto LAB_080144c2;
    }
    if ((int)(uVar1 - 0x100000) < 0) {
      if (param_4 == param_2) {
        return;
      }
      return;
    }
  }
  else {
    if ((int)(uVar1 + 0x100000) < 0) {
      if ((-1 < (int)(param_2 + 0x100000)) && (-1 < (int)(param_4 + 0x100000))) {
        return;
      }
LAB_080144c2:
      FUN_080047f4();
      return;
    }
    if (-1 < (int)(uVar1 - 0x100000)) {
      if (param_2 == param_4) {
        return;
      }
      return;
    }
  }
  return;
}



/* ==== 080144d4 FUN_080144d4 ==== */

void FUN_080144d4(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar2 = 0x100000;
  uVar1 = param_4 | param_2;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x100000)) {
      uVar2 = 0x200000;
      if ((param_4 << 1 < 0xffe00000) && (param_2 << 1 < 0xffe00000)) {
        return;
      }
      goto LAB_08014526;
    }
    if ((int)(uVar1 - 0x100000) < 0) {
      if (param_2 == param_4) {
        return;
      }
      return;
    }
  }
  else {
    if ((int)(uVar1 + 0x100000) < 0) {
      if ((-1 < (int)(param_4 + 0x100000)) && (-1 < (int)(param_2 + 0x100000))) {
        return;
      }
LAB_08014526:
      FUN_080047f4(param_3,param_4,param_1,param_2,0x4160019,uVar2);
      return;
    }
    if (-1 < (int)(uVar1 - 0x100000)) {
      if (param_4 == param_2) {
        return;
      }
      return;
    }
  }
  return;
}



/* ==== 0801453c FUN_0801453c ==== */

uint FUN_0801453c(uint param_1,uint param_2)

{
  uint uVar1;
  uint extraout_r1;
  uint uVar2;
  uint extraout_r2;
  uint uVar3;
  uint extraout_r3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint unaff_r6;
  
  uVar6 = 0x80000000;
  uVar4 = param_1 ^ param_2;
  if ((int)uVar4 < 0) {
    FUN_0801479c(param_1,param_2 ^ 0x80000000);
    param_2 = extraout_r1;
    uVar2 = extraout_r2;
    uVar3 = extraout_r3;
  }
  else {
    iVar5 = param_1 - param_2;
    if (param_1 < param_2) {
      param_1 = param_1 - iVar5;
      param_2 = param_2 + iVar5;
    }
    unaff_r6 = param_1 >> 0x17;
    uVar2 = unaff_r6 & 0xff;
    if (uVar2 == 0xff) {
      if ((param_1 & 0x7fffff) != 0) {
        param_1 = 0x7fc00000;
      }
      return param_1;
    }
    uVar3 = (param_2 & 0x7fffffff) >> 0x17;
    if (uVar3 == 0) {
      if (uVar2 == 0) {
        return param_1 & 0x80000000;
      }
      return param_1;
    }
    uVar3 = uVar2 - uVar3;
    uVar4 = (param_2 << 8 | 0x80000000) >> (uVar3 & 0xff);
    uVar1 = param_1 << 8 | 0x80000000;
    uVar6 = uVar1 + uVar4;
    if (!CARRY4(uVar1,uVar4)) goto LAB_0801456e;
  }
  uVar6 = uVar6 >> 1 | (uVar6 | 1) << 0x1f;
  uVar2 = uVar2 + 1;
  unaff_r6 = unaff_r6 + 1;
LAB_0801456e:
  uVar1 = uVar6 >> 8;
  if ((((uVar6 >> 7 & 1) != 0) && (uVar1 = uVar1 + 1, (uVar6 & 0x7f) == 0)) && (((param_2 << 7 ^ (uVar4 >> 1) << (uVar3 & 0xff)) & 0x3fffffff) == 0))
  {
    uVar1 = uVar1 & 0xfffffffe;
  }
  uVar1 = uVar1 + (unaff_r6 - 1) * 0x800000;
  if ((int)uVar2 < 0xff) {
    return uVar1;
  }
  return uVar1 & 0xff800000;
}



/* ==== 08014548 FUN_08014548 ==== */

uint FUN_08014548(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint unaff_r5;
  uint uVar6;
  uint uVar7;
  
  iVar4 = param_1 - param_2;
  if (param_1 < param_2) {
    param_1 = param_1 - iVar4;
    param_2 = param_2 + iVar4;
  }
  uVar7 = param_1 >> 0x17;
  uVar2 = uVar7 & 0xff;
  if (uVar2 == 0xff) {
    if ((param_1 & 0x7fffff) != 0) {
      param_1 = 0x7fc00000;
    }
  }
  else {
    uVar3 = (param_2 & 0x7fffffff) >> 0x17;
    if (uVar3 != 0) {
      uVar3 = uVar2 - uVar3;
      uVar5 = (param_2 << 8 | unaff_r5) >> (uVar3 & 0xff);
      uVar1 = param_1 << 8 | unaff_r5;
      uVar6 = uVar1 + uVar5;
      if (CARRY4(uVar1,uVar5)) {
        uVar6 = uVar6 >> 1 | (uVar6 | 1) << 0x1f;
        uVar2 = uVar2 + 1;
        uVar7 = uVar7 + 1;
      }
      uVar1 = uVar6 >> 8;
      if ((((uVar6 >> 7 & 1) != 0) && (uVar1 = uVar1 + 1, (uVar6 & 0x7f) == 0)) &&
         (((param_2 << 7 ^ (uVar5 >> 1) << (uVar3 & 0xff)) & 0x3fffffff) == 0)) {
        uVar1 = uVar1 & 0xfffffffe;
      }
      uVar1 = uVar1 + (uVar7 - 1) * 0x800000;
      if (uVar2 < 0xff) {
        return uVar1;
      }
      return uVar1 & 0xff800000;
    }
    if (uVar2 == 0) {
      return param_1 & 0x80000000;
    }
  }
  return param_1;
}



/* ==== 080145c8 FUN_080145c8 ==== */

void FUN_080145c8(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_1 | param_2;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x800000)) {
      if ((param_1 << 1 < 0xff000000) && (param_2 << 1 < 0xff000000)) {
        return;
      }
      goto LAB_0801460c;
    }
    if ((int)(uVar1 - 0x800000) < 0) {
      return;
    }
  }
  else {
    if ((int)(uVar1 + 0x800000) < 0) {
      if ((-1 < (int)(param_1 + 0x800000)) && (-1 < (int)(param_2 + 0x800000))) {
        return;
      }
LAB_0801460c:
      FUN_08004884(param_1,param_2,0x4120009);
      return;
    }
    if (-1 < (int)(uVar1 - 0x800000)) {
      return;
    }
  }
  return;
}



/* ==== 0801461c FUN_0801461c ==== */

void FUN_0801461c(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_1 | param_2;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x800000)) {
      if ((param_1 << 1 < 0xff000000) && (param_2 << 1 < 0xff000000)) {
        return;
      }
      goto LAB_08014660;
    }
    if ((int)(uVar1 - 0x800000) < 0) {
      return;
    }
  }
  else {
    if ((int)(uVar1 + 0x800000) < 0) {
      if ((-1 < (int)(param_1 + 0x800000)) && (-1 < (int)(param_2 + 0x800000))) {
        return;
      }
LAB_08014660:
      FUN_08004884(param_1,param_2,0x4160009);
      return;
    }
    if (-1 < (int)(uVar1 - 0x800000)) {
      return;
    }
  }
  return;
}



/* ==== 08014670 FUN_08014670 ==== */

int FUN_08014670(uint param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int unaff_r4;
  int iVar6;
  
  iVar6 = unaff_r4 * 2 + (uint)((param_1 & 0x80000000) != 0) + param_2 * 2 + (uint)((param_2 & 0x80000000) != 0);
  uVar2 = (param_1 & 0x7fffffff) >> 0x17;
  if (uVar2 == 0) {
    uVar4 = (param_2 & 0x7fffffff) >> 0x17;
LAB_080146f4:
    if ((uVar2 != 0xff) && (uVar4 != 0xff)) {
      return iVar6 * -0x80000000;
    }
  }
  else {
    uVar4 = (param_2 & 0x7fffffff) >> 0x17;
    if (uVar4 == 0) goto LAB_080146f4;
    if ((uVar2 != 0xff) && (uVar4 != 0xff)) {
      param_1 = param_1 & 0x7fffff;
      param_2 = param_2 & 0x7fffff;
      iVar1 = (param_2 >> 8) * (param_1 >> 8);
      uVar3 = (uVar2 + uVar4) - 0x7f;
      uVar5 = iVar1 + (param_1 + param_2) * 0x80 + (param_2 * param_1 + iVar1 * -0x10000 >> 0x10);
      if (uVar5 >> 0x1e != 0) {
        uVar5 = (uVar5 >> 1) + 0xe0000000;
        uVar3 = (uVar2 + uVar4) - 0x7e;
      }
      uVar2 = uVar5 >> 7;
      if ((((uVar5 >> 6 & 1) != 0) && (uVar2 = uVar2 + 1, (param_2 * param_1 & 0x1ffff) == 0)) && ((uVar5 & 0x3f) == 0)) {
        uVar2 = uVar2 & 0xfffffffe;
      }
      if ((uVar3 < 0xff) && (uVar3 * 0x800000 != 0)) {
        return (uVar2 | iVar6 * -0x80000000) + uVar3 * 0x800000;
      }
      if ((int)uVar3 < 1) {
        return iVar6 * -0x80000000;
      }
      goto LAB_080146e8;
    }
  }
  if (((0xff000000 < param_1 * 2) || (0xff000000 < param_2 * 2)) || (uVar2 + uVar4 == 0xff)) {
    return 0x7fc00000;
  }
LAB_080146e8:
  return (iVar6 * 0x100 | 0xffU) << 0x17;
}



/* ==== 08014720 FUN_08014720 ==== */

void FUN_08014720(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_2 | param_1;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x800000)) {
      if ((param_2 << 1 < 0xff000000) && (param_1 << 1 < 0xff000000)) {
        return;
      }
      goto LAB_08014764;
    }
    if ((int)(uVar1 - 0x800000) < 0) {
      return;
    }
  }
  else {
    if ((int)(uVar1 + 0x800000) < 0) {
      if ((-1 < (int)(param_2 + 0x800000)) && (-1 < (int)(param_1 + 0x800000))) {
        return;
      }
LAB_08014764:
      FUN_08004884(param_2,param_1,0x4160009);
      return;
    }
    if (-1 < (int)(uVar1 - 0x800000)) {
      return;
    }
  }
  return;
}



/* ==== 08014778 FUN_08014778 ==== */

uint FUN_08014778(uint param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint extraout_r3;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  ulonglong uVar8;
  undefined8 uVar9;
  
  if ((int)(param_1 ^ 0x80000000 ^ param_2) < 0) {
    FUN_0801479c(param_1 ^ 0x80000000,param_2 ^ 0x80000000);
  }
  uVar8 = FUN_08014548();
  uVar6 = (uint)(uVar8 >> 0x20);
  uVar4 = (uint)uVar8;
  uVar5 = uVar4 ^ uVar6;
  if ((int)uVar5 < 0) {
    uVar9 = FUN_08014548(uVar4,uVar6 ^ 0x80000000);
    uVar4 = extraout_r3;
  }
  else {
    if (uVar4 < uVar6) {
      uVar5 = uVar4 - uVar6 ^ 0x80000000;
      uVar8 = CONCAT44(uVar6 + uVar5,uVar4 - uVar5);
    }
    uVar2 = (uint)(uVar8 >> 0x20);
    uVar6 = (uint)uVar8;
    uVar7 = uVar6 >> 0x17;
    uVar3 = uVar7 & 0xff;
    if (uVar3 == 0xff) {
      if (((uVar8 & 0x7fffff) != 0) || ((uVar2 & 0x7fffffff) >> 0x17 == 0xff)) {
        uVar6 = 0x7fc00000;
      }
      return uVar6;
    }
    uVar4 = (uVar2 & 0x7fffffff) >> 0x17;
    if (uVar4 == 0) {
      if (uVar3 == 0) {
        return 0;
      }
      return uVar6;
    }
    uVar4 = uVar3 - uVar4;
    uVar5 = (uVar2 << 8 | 0x80000000) >> (uVar4 & 0xff);
    uVar6 = (uVar6 & 0x7fffff) * 0x100 - uVar5;
    if ((int)uVar6 < 0) {
      if ((uVar6 * 2 & 0x80000000) == 0) {
        uVar4 = (uVar6 & 0x3fffffff) << 1;
        if ((uVar6 & 0x3fffffff) == 0) {
          return 0;
        }
        iVar1 = 1;
        if ((uVar6 & 0x3fffffff) >> 0xf == 0) {
          uVar4 = uVar6 * 0x20000;
          iVar1 = 0x11;
        }
        if (uVar4 >> 0x18 == 0) {
          uVar4 = uVar4 << 8;
          iVar1 = iVar1 + 8;
        }
        if (uVar4 >> 0x1c == 0) {
          uVar4 = uVar4 << 4;
          iVar1 = iVar1 + 4;
        }
        if (uVar4 >> 0x1e == 0) {
          uVar4 = uVar4 << 2;
          iVar1 = iVar1 + 2;
        }
        if (-1 < (int)uVar4) {
          uVar4 = uVar4 << 1;
          iVar1 = iVar1 + 1;
        }
        uVar7 = uVar7 - iVar1;
        if (0 < (int)(uVar3 - iVar1)) {
          return ((uVar4 & 0x7fffffff) >> 8) + uVar7 * 0x800000;
        }
LAB_08014840:
        return (uVar7 + 0xc0 >> 8) << 0x1f;
      }
      uVar6 = (uVar6 & 0x3fffffff) << 1;
      uVar7 = uVar7 - 1;
      if (uVar3 == 1) goto LAB_08014840;
    }
    if ((uVar6 >> 7 & 1) == 0) {
      return (uVar6 >> 8) + uVar7 * 0x800000;
    }
    uVar3 = (uVar6 >> 8) + uVar7 * 0x800000 + 1;
    uVar9 = CONCAT44(uVar2,uVar3);
    if ((uVar6 & 0x7f) != 0) {
      return uVar3;
    }
  }
  if ((((int)((ulonglong)uVar9 >> 0x20) << 8 ^ uVar5 << (uVar4 & 0xff)) & 0x7fffffff) == 0) {
    return (uint)uVar9 & 0xfffffffe;
  }
  return (uint)uVar9 - 1;
}



/* ==== 08014790 FUN_08014790 ==== */

uint FUN_08014790(uint param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint extraout_r3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined8 uVar7;
  
  uVar4 = param_1 ^ param_2;
  if ((int)uVar4 < 0) {
    uVar7 = FUN_08014548(param_1,param_2 ^ 0x80000000);
    uVar3 = extraout_r3;
  }
  else {
    if (param_1 < param_2) {
      uVar4 = param_1 - param_2 ^ 0x80000000;
      param_1 = param_1 - uVar4;
      param_2 = param_2 + uVar4;
    }
    uVar6 = param_1 >> 0x17;
    uVar2 = uVar6 & 0xff;
    if (uVar2 == 0xff) {
      if (((param_1 & 0x7fffff) != 0) || ((param_2 & 0x7fffffff) >> 0x17 == 0xff)) {
        param_1 = 0x7fc00000;
      }
      return param_1;
    }
    uVar3 = (param_2 & 0x7fffffff) >> 0x17;
    if (uVar3 == 0) {
      if (uVar2 == 0) {
        return 0;
      }
      return param_1;
    }
    uVar3 = uVar2 - uVar3;
    uVar4 = (param_2 << 8 | 0x80000000) >> (uVar3 & 0xff);
    uVar5 = (param_1 & 0x7fffff) * 0x100 - uVar4;
    if ((int)uVar5 < 0) {
      if ((uVar5 * 2 & 0x80000000) == 0) {
        uVar4 = (uVar5 & 0x3fffffff) << 1;
        if ((uVar5 & 0x3fffffff) == 0) {
          return 0;
        }
        iVar1 = 1;
        if ((uVar5 & 0x3fffffff) >> 0xf == 0) {
          uVar4 = uVar5 * 0x20000;
          iVar1 = 0x11;
        }
        if (uVar4 >> 0x18 == 0) {
          uVar4 = uVar4 << 8;
          iVar1 = iVar1 + 8;
        }
        if (uVar4 >> 0x1c == 0) {
          uVar4 = uVar4 << 4;
          iVar1 = iVar1 + 4;
        }
        if (uVar4 >> 0x1e == 0) {
          uVar4 = uVar4 << 2;
          iVar1 = iVar1 + 2;
        }
        if (-1 < (int)uVar4) {
          uVar4 = uVar4 << 1;
          iVar1 = iVar1 + 1;
        }
        uVar6 = uVar6 - iVar1;
        if (0 < (int)(uVar2 - iVar1)) {
          return ((uVar4 & 0x7fffffff) >> 8) + uVar6 * 0x800000;
        }
LAB_08014840:
        return (uVar6 + 0xc0 >> 8) << 0x1f;
      }
      uVar5 = (uVar5 & 0x3fffffff) << 1;
      uVar6 = uVar6 - 1;
      if (uVar2 == 1) goto LAB_08014840;
    }
    if ((uVar5 >> 7 & 1) == 0) {
      return (uVar5 >> 8) + uVar6 * 0x800000;
    }
    uVar2 = (uVar5 >> 8) + uVar6 * 0x800000 + 1;
    uVar7 = CONCAT44(param_2,uVar2);
    if ((uVar5 & 0x7f) != 0) {
      return uVar2;
    }
  }
  if ((((int)((ulonglong)uVar7 >> 0x20) << 8 ^ uVar4 << (uVar3 & 0xff)) & 0x7fffffff) == 0) {
    return (uint)uVar7 & 0xfffffffe;
  }
  return (uint)uVar7 - 1;
}



/* ==== 0801479c FUN_0801479c ==== */

uint FUN_0801479c(uint param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint unaff_r5;
  uint uVar5;
  uint uVar6;
  
  if (param_1 < param_2) {
    uVar3 = param_1 - param_2 ^ unaff_r5;
    param_1 = param_1 - uVar3;
    param_2 = param_2 + uVar3;
  }
  uVar6 = param_1 >> 0x17;
  uVar3 = uVar6 & 0xff;
  if (uVar3 == 0xff) {
    if (((param_1 & 0x7fffff) != 0) || ((param_2 & 0x7fffffff) >> 0x17 == 0xff)) {
      param_1 = 0x7fc00000;
    }
    return param_1;
  }
  uVar2 = (param_2 & 0x7fffffff) >> 0x17;
  if (uVar2 == 0) {
    if (uVar3 == 0) {
      return 0;
    }
    return param_1;
  }
  uVar2 = uVar3 - uVar2;
  uVar4 = (param_2 << 8 | unaff_r5) >> (uVar2 & 0xff);
  uVar5 = (param_1 << 8 & ~unaff_r5) - uVar4;
  if (-1 < (int)uVar5) {
LAB_080147d0:
    if ((uVar5 >> 7 & 1) == 0) {
      return (uVar5 >> 8) + uVar6 * 0x800000;
    }
    uVar3 = (uVar5 >> 8) + uVar6 * 0x800000;
    uVar6 = uVar3 + 1;
    if ((uVar5 & 0x7f) != 0) {
      return uVar6;
    }
    if (((param_2 << 8 ^ uVar4 << (uVar2 & 0xff)) & 0x7fffffff) == 0) {
      return uVar6 & 0xfffffffe;
    }
    return uVar3;
  }
  if ((uVar5 * 2 & 0x80000000) == 0) {
    uVar2 = (uVar5 & 0x3fffffff) << 1;
    if ((uVar5 & 0x3fffffff) == 0) {
      return 0;
    }
    iVar1 = 1;
    if ((uVar5 & 0x3fffffff) >> 0xf == 0) {
      uVar2 = uVar5 * 0x20000;
      iVar1 = 0x11;
    }
    if (uVar2 >> 0x18 == 0) {
      uVar2 = uVar2 << 8;
      iVar1 = iVar1 + 8;
    }
    if (uVar2 >> 0x1c == 0) {
      uVar2 = uVar2 << 4;
      iVar1 = iVar1 + 4;
    }
    if (uVar2 >> 0x1e == 0) {
      uVar2 = uVar2 << 2;
      iVar1 = iVar1 + 2;
    }
    if (-1 < (int)uVar2) {
      uVar2 = uVar2 << 1;
      iVar1 = iVar1 + 1;
    }
    uVar6 = uVar6 - iVar1;
    if (0 < (int)(uVar3 - iVar1)) {
      return ((uVar2 & 0x7fffffff) >> 8) + uVar6 * 0x800000;
    }
  }
  else {
    uVar5 = (uVar5 & 0x3fffffff) << 1;
    uVar6 = uVar6 - 1;
    if (uVar3 != 1) goto LAB_080147d0;
  }
  return (uVar6 + 0xc0 >> 8) << 0x1f;
}


