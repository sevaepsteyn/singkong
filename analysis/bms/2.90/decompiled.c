/* Automatic Ghidra output, not original source. Types, names and control flow may be wrong. */

/* ==== 080030d0 FUN_080030d0 ==== */

/* WARNING: Removing unreachable block (ram,0x080030e8) */
/* WARNING: Removing unreachable block (ram,0x080030fa) */

void FUN_080030d0(void)

{
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x8004a06)(&DAT_08014b18,0x20000000,0x5b4);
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
  FUN_080126b4();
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
  FUN_080032d4(auStack_54,&LAB_08012008,&LAB_08011ff8);
  FUN_0800ccdc(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_0801200c,uStack_20);
  FUN_0800ccdc(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_08012018,uStack_58);
  FUN_0800ccdc(auStack_54,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012024,uVar12);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012030,uVar5);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012044,iVar14);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012058,uVar15);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_0801206c,uStack_18);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_08010b48();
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
  FUN_080032d4(auStack_54,&LAB_08012008,&LAB_08011ff8);
  FUN_0800ccdc(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_0801200c,uStack_20);
  FUN_0800ccdc(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_08012018,uStack_58);
  FUN_0800ccdc(auStack_54,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012024,uVar11);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012030,uVar13);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012044,iVar14);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012058,uVar15);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_0801206c,uStack_18);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_08010b48();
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
  FUN_080032d4(auStack_54,&LAB_08012008,&LAB_08011ff8);
  FUN_0800ccdc(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_0801200c,uStack_20);
  FUN_0800ccdc(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_08012018,uStack_58);
  FUN_0800ccdc(auStack_54,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012024,uVar11);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012030,uVar13);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012044,iVar14);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08012058,uVar15);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_0801206c,unaff_lr);
  FUN_0800ccdc(&uStack_58,0x32);
  FUN_08010b48();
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
  FUN_0801370c(iVar2);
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
  FUN_0800c1f8();
  FUN_080030d0();
  FUN_08003168();
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x8004a06)(&DAT_08014b18,0x20000000,0x5b4);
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
  return 0x20007920200070d0;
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
    puVar3 = &DAT_08014978;
  }
  else {
    puVar3 = (undefined *)0x801498c;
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
  uVar10 = (uint)(byte)(&DAT_08014920)[uVar7 >> 0x18];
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
    iVar6 = (uint)(byte)(&UNK_08014a9f)[-(uVar8 >> 0x11)] * 2;
    uVar3 = (iVar4 >> 0x10) + iVar4;
    if (uVar1 < uVar8) {
      uVar1 = uVar1 << 1;
    }
    else {
      uVar3 = uVar3 + 1;
    }
    uVar5 = -uVar8;
    iVar4 = (iVar6 * ((int)(iVar6 * uVar5) >> 4) >> 0x15) + (uint)(byte)(&UNK_08014a9f)[-(uVar8 >> 0x11)] * 0x100;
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
  return &DAT_2000706c;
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
  return &DAT_2000706c;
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
  FUN_08007c08(0x16);
  DAT_40045002 = 8;
  DAT_40045006 = 0;
  DAT_40045000 = DAT_40045000 & 0xfe | 1;
  DAT_40045008 = (undefined1)param_1;
  for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1) {
    DAT_40045000 = DAT_40045000 | 0x80;
    do {
      iVar2 = FUN_08007d68(0x16);
    } while (iVar2 == 0);
    FUN_08007a7c(0x16);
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
  
  FUN_08007c08(0x16);
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 | 1;
  DAT_40045000 = 0;
  FUN_08007a7c(0x16);
  FUN_08010aa4(0x16);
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
  FUN_08007c08(0x16);
  FUN_08007a7c(0x16);
  FUN_08010aa4(0x16);
  return;
}



/* ==== 08004be4 FUN_08004be4 ==== */

void FUN_08004be4(void)

{
  DAT_20007038 = DAT_20007038 + 1;
  if ((DAT_20007038 & 0x3f) == 0) {
    DAT_2000703b = 1;
  }
  if ((DAT_20007038 & 0xff) == 0) {
    DAT_2000703b = 2;
  }
  if (999 < DAT_20007038) {
    DAT_2000703b = 3;
    DAT_20007038 = 0;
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
  FUN_08009f50();
  FUN_08009f90();
  FUN_0800aea4(8);
  bVar2 = 0;
  do {
    FUN_08009f44();
    FUN_08006ebe();
    iVar1 = FUN_080091fc(3,8);
    bVar3 = bVar3 << 1 | iVar1 != 0;
    FUN_08009f50();
    FUN_08006ebe();
    bVar2 = bVar2 + 1;
  } while (bVar2 < 8);
  FUN_08009f90();
  FUN_0800aea4(8);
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
  FUN_08006e88(0x50);
  uVar7 = 0;
  do {
    uVar6 = FUN_08004d3c();
    if (uVar6 >> 7 == 0) break;
    FUN_0800aea4(0x5e4);
    bVar8 = uVar7 < 100;
    uVar7 = uVar7 + 1;
  } while (bVar8);
  FUN_08010a30();
  FUN_08004da8(0x71);
  FUN_08009cc0();
  FUN_08004c18();
  FUN_0800a5bc();
  uVar1 = FUN_08004c18();
  FUN_0800a5bc();
  uVar2 = FUN_08004c18();
  FUN_0800a5bc();
  uVar3 = FUN_08004c18();
  FUN_0800a5bc();
  uVar4 = FUN_08004c18();
  FUN_0800a5bc();
  uVar5 = FUN_08004c18();
  FUN_0800a8ac();
  FUN_0800bee0();
  *param_1 = (uint)(uint3)(CONCAT21(CONCAT11(uVar1,uVar2),uVar3) >> 4);
  param_1[1] = CONCAT21(CONCAT11(uVar3,uVar4),uVar5) & 0xfffff;
  return;
}



/* ==== 08004d3c FUN_08004d3c ==== */

undefined4 FUN_08004d3c(void)

{
  undefined4 uVar1;
  
  FUN_08010a30();
  FUN_08004da8(0x71);
  FUN_08009cc0();
  uVar1 = FUN_08004c18();
  FUN_0800a8ac();
  FUN_0800bee0();
  return uVar1;
}



/* ==== 08004d5e FUN_08004d5e ==== */

void FUN_08004d5e(void)

{
  FUN_08010a30();
  FUN_08004da8(0x70);
  FUN_08009cc0();
  FUN_08004da8(0xac);
  FUN_08009cc0();
  FUN_08004da8(0x33);
  FUN_08009cc0();
  FUN_08004da8(0);
  FUN_08009cc0();
  FUN_0800bee0();
  return;
}



/* ==== 08004d92 FUN_08004d92 ==== */

void FUN_08004d92(void)

{
  FUN_080085ea(0x1b);
  FUN_080085ea(0x1c);
  FUN_080085ea(0x1e);
  return;
}



/* ==== 08004da8 FUN_08004da8 ==== */

void FUN_08004da8(uint param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    FUN_08009f50();
    FUN_08006ea2();
    if ((param_1 & 0x80) == 0) {
      FUN_08009fb4();
    }
    else {
      FUN_08009f9e();
    }
    FUN_08009f44();
    FUN_08006ea2();
    bVar1 = bVar1 + 1;
    param_1 = (param_1 & 0x7f) << 1;
  } while (bVar1 < 8);
  FUN_08009f50();
  FUN_0800aea4(8);
  FUN_08009f90();
  FUN_0800aea4(8);
  return;
}



/* ==== 08004df0 FUN_08004df0 ==== */

void FUN_08004df0(void)

{
  FUN_08008d00(&DAT_20006f6c,0,0x9c);
  FUN_08008d00(&DAT_20007008,0,9);
  FUN_08008d00(&DAT_20007011,0,10);
  FUN_08008d00(&DAT_2000701b,0,0x18);
  FUN_080111ac();
  return;
}



/* ==== 0800501c FUN_0800501c ==== */

void FUN_0800501c(void)

{
  FUN_08010640(0xf0,0x20);
  return;
}



/* ==== 08005028 FUN_08005028 ==== */

void FUN_08005028(void)

{
  uint uVar1;
  int extraout_r1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = FUN_08011f08();
  if (uVar1 < 0xc2c80001) {
    if (DAT_200001ac == '\0') {
      DAT_200001b4 = DAT_200001b4 + 1;
      FUN_080036e0(DAT_200001b4,5);
      if (extraout_r1 != 0) {
        return;
      }
      if ((DAT_200002d9 & 0x3f) >> 4 == 0) {
        DAT_200001b6 = DAT_200001b6 + 1;
        if (DAT_200001b6 < 0xb) {
          uVar1 = 0;
          do {
            if (DAT_200001ec <= uVar1) {
              DAT_200001b4 = 0;
              FUN_08011e70();
              return;
            }
            uVar3 = (uint)DAT_200002de;
            uVar2 = (uint)DAT_200001b0;
            if ((((((int)(uVar2 - 500) < (int)uVar3) && (uVar2 < (ushort)(&DAT_2000672c)[uVar1])) &&
                 (uVar3 + DAT_200001b2 < (uint)(ushort)(&DAT_2000672c)[uVar1])) ||
                ((0x1067 < (ushort)(&DAT_2000672c)[uVar1] && (uVar2 + DAT_200001b2 < (uint)(ushort)(&DAT_2000672c)[uVar1])))) &&
               ((ushort)(&DAT_2000672c)[uVar1] < 0x10cc)) {
              uVar2 = DAT_200001b8 | 1 << uVar1;
LAB_08005132:
              DAT_200001b8._0_2_ = (undefined2)uVar2;
              DAT_200001bc = (undefined2)DAT_200001b8;
              DAT_200001b8._2_2_ = (undefined2)(uVar2 >> 0x10);
              DAT_200001be = DAT_200001b8._2_2_;
              DAT_200001b8 = uVar2;
            }
            else if (((ushort)(&DAT_2000672c)[uVar1] + 5 < uVar2) || ((ushort)(&DAT_2000672c)[uVar1] + 5 < uVar3 + DAT_200001b2)) {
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
        if (DAT_200001ae == DAT_200002d9) {
          return;
        }
        DAT_200001ae = DAT_200002d9;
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
  FUN_08009ed0();
  return;
}



/* ==== 08005178 FUN_08005178 ==== */

void FUN_08005178(void)

{
  undefined4 uVar1;
  
  DAT_200001b0 = 0xed8;
  DAT_200001b2 = 0x32;
  DAT_20000350 = 0x9c4;
  DAT_20000352 = 1;
  DAT_20000320 = 0x14;
  DAT_20000321 = 0x50;
  DAT_20000322 = 0x1e;
  DAT_20000323 = 0x50;
  DAT_20000324 = 0x1e;
  DAT_20000325 = 0x14;
  DAT_20000326 = 3;
  uVar1 = FUN_08009f5c();
  DAT_20000327 = FUN_080036e0(uVar1,0x19);
  FUN_0800360c(&DAT_20006686,&DAT_08014824,0x1a);
  FUN_0800360c(&DAT_200066b6,&DAT_0801483e,0x1c);
  FUN_0800360c(&DAT_200066a0,&DAT_0801485a,0x16);
  DAT_200001d2 = 10;
  DAT_200002e8 = 0x2120;
  DAT_200002e6 = 100;
  return;
}



/* ==== 08005224 FUN_08005224 ==== */

void FUN_08005224(void)

{
  undefined4 uVar1;
  undefined8 uVar2;
  
  DAT_20000464 = DAT_20000464 + 1;
  if (0xfa < DAT_20000464) {
    DAT_20000464 = 0xfa;
    uVar1 = FUN_08014560(DAT_200001dc,0x42c80000);
    FUN_08004464(uVar1,DAT_200001e4);
    uVar2 = FUN_08004410();
    FUN_08003bb4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),0,0x3fe00000);
    DAT_200001f0 = FUN_080040c8();
    if ((((int)((uint)DAT_200002d7 << 0x1a) < 0) || (DAT_200001d2 <= DAT_200001f0)) || ((int)((uint)DAT_200002db << 0x18) < 0)) {
      if (-1 < (int)((uint)DAT_200002d7 << 0x1a)) {
        if (DAT_200001f0 < DAT_200001d2) {
          return;
        }
        if (-1 < (int)((uint)DAT_200002db << 0x18)) {
          return;
        }
      }
      DAT_200002db = DAT_200002db & 0x7f;
    }
    else {
      DAT_200002db = DAT_200002db | 0x80;
    }
  }
  return;
}



/* ==== 080052c0 FUN_080052c0 ==== */

void FUN_080052c0(void)

{
  uint uVar1;
  
  if (DAT_200065b2 == 0x20) {
    DAT_200002e2 = DAT_200065b4;
  }
  else {
    DAT_200002e2 = 500;
  }
  uVar1 = (uint)DAT_200002de;
  if (uVar1 + DAT_200002e2 < (uint)DAT_200002ee) {
    DAT_200002ca = DAT_200002ca + 1;
    if (DAT_200002ca < 0x65) {
      if (99 < DAT_200002ca) {
        DAT_200002da = DAT_200002da | 0x40;
      }
      goto LAB_0800530a;
    }
    DAT_200002ca = 0;
  }
  else {
    DAT_200002c9 = 0;
  }
  DAT_200002da = DAT_200002da & 0xbf;
LAB_0800530a:
  if ((-1 < (int)((uint)DAT_200002d8 << 0x18)) && (-1 < (int)((uint)DAT_200002d9 << 0x1b))) {
    if (((uint)DAT_200002ee <= uVar1 + 0x5dc) && (0x833 < uVar1)) {
      DAT_200002c9 = 0;
      DAT_2000029e = DAT_2000029e & 0xfe;
      return;
    }
    DAT_2000029e = DAT_2000029e | 1;
    DAT_200002c9 = DAT_200002c9 + 1;
    if (0x3b < DAT_200002c9) {
      DAT_200002c9 = 0;
      DAT_200002d9 = DAT_200002d9 | 0x10;
      FUN_0800b0a4(7,1);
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
  
  uVar3 = FUN_08011f08();
  if (0x43fa0000 < (int)uVar3) {
    DAT_200065fe = 0;
  }
  uVar4 = FUN_0800b0ec(0);
  uVar4 = uVar4 | DAT_20000346;
  DAT_20000346 = (byte)uVar4;
  if (((DAT_20006d1d == '\0') && (DAT_20006cfd == '\0')) && (-1 < (int)(uVar4 << 0x1e))) {
    uVar4 = FUN_0800b0ec(1);
    uVar8 = (uint)DAT_20000346;
    DAT_20000346 = (byte)(uVar4 | uVar8);
    if (((DAT_20006ce5 == '\0') || (DAT_20006d4d == '\0')) && (-1 < (int)((uVar4 | uVar8) << 0x1d))) {
      return;
    }
    if ((DAT_20006ce5 != '\0') && (DAT_20006d4d != '\0')) {
      local_1c[0] = 1;
      FUN_0800af00(0x3eb);
    }
    FUN_08007644(0x3eb,local_1c);
    if (((int)((uint)DAT_20000346 << 0x1d) < 0) || (((local_1c[0] != 0 && ((int)uVar3 < 0x42c80001)) && (uVar3 < 0xc2c80001)))) {
      if (DAT_200002de - 1 < 0x8fb) {
        if ((byte)(DAT_2000032e + 1) < 4) {
          DAT_2000032e = DAT_2000032e + 1;
          return;
        }
        DAT_2000032e = '\0';
        FUN_0800b3fc(3);
        FUN_08009f10(0x14);
        FUN_08009f10(0x10);
        FUN_080082dc();
        do {
          FUN_08010194();
          uVar3 = DAT_e000ed10;
          DAT_e000ed10 = uVar3 | 4;
          WaitForInterrupt();
        } while (DAT_20000060 < 1);
        FUN_08010194();
        DAT_20000346 = 0;
        FUN_08009f10(0x14);
        FUN_08009f10(0x10);
        uVar5 = FUN_0800b054(0x14,0x3c,0);
        FUN_0800b0a4(0xd,uVar5);
        uVar5 = FUN_0800b054(0x14,0x3c,0);
        uVar6 = 0x1a;
        goto LAB_080055dc;
      }
      DAT_2000032e = '\0';
      DAT_200065fc = DAT_200002f4;
      FUN_0800b3fc(0);
      DAT_2000033c = 0;
      while ((((FUN_080082b0(), DAT_20000060 < 1 && (DAT_20000064 < 1)) && (DAT_20000068 == 0)) && ((DAT_20000078 < 1 && (DAT_2000007c == 0))))) {
        uVar4 = DAT_e000ed10;
        DAT_e000ed10 = uVar4 | 4;
        WaitForInterrupt();
        if ((0 < DAT_20000060) || ((0 < DAT_20000064 || (0 < DAT_20000078)))) break;
        FUN_08010194();
        DAT_2000033c = DAT_2000033c + 1;
        if (0xe0f < DAT_2000033c) break;
      }
      FUN_080082dc();
      FUN_080101ac();
      FUN_080032d4(&local_50,&DAT_080057b0,&DAT_080057a8);
      FUN_0800ccdc(&local_50,0x32);
      FUN_08009990(0x60);
      uVar1 = FUN_08006e68();
      local_50 = CONCAT31(local_50._1_3_,uVar1);
      FUN_08009990(0x50);
      uVar1 = FUN_08006e68();
      local_50._0_2_ = CONCAT11(uVar1,(undefined1)local_50);
      FUN_08009990(0x40);
      uVar1 = FUN_08006e68();
      local_50._0_3_ = CONCAT12(uVar1,(undefined2)local_50);
      FUN_08009990(0x20);
      uVar1 = FUN_08006e68();
      local_50 = CONCAT13(uVar1,(undefined3)local_50);
      FUN_08009990(0x10);
      uVar1 = FUN_08006e68();
      local_4c = CONCAT31(local_4c._1_3_,uVar1);
      FUN_08009990(0);
      uVar1 = FUN_08006e68();
      local_4c._0_2_ = CONCAT11(uVar1,(undefined1)local_4c);
      FUN_0801108c();
      FUN_08014560(DAT_20006fd4,0x42c80000);
      uVar2 = FUN_08004610();
      uVar5 = FUN_08004698(uVar2);
      FUN_08014560(uVar5,DAT_200002f8);
      DAT_200002f4 = FUN_08004610();
      DAT_200065fe = DAT_200065fe + (DAT_200065fc - DAT_200002f4);
      iVar7 = FUN_0801276c(local_50,local_4c);
      iVar7 = iVar7 - DAT_200065f8;
      if (iVar7 < 1) {
        iVar7 = 0;
        DAT_200065fe = 0;
      }
      uVar4 = (uint)DAT_20006608;
      if (iVar7 < 0x15181) {
        DAT_20006600 = 7;
        if ((int)uVar4 < DAT_200065fe * 10) {
          DAT_20006600 = 6;
        }
      }
      else {
        FUN_08009990(0x60);
        DAT_200065f0._2_1_ = FUN_08006e68();
        FUN_08009990(0x50);
        DAT_200065f0._3_1_ = FUN_08006e68();
        FUN_08009990(0x40);
        DAT_200065f4 = FUN_08006e68();
        FUN_08009990(0x20);
        DAT_200065f5 = FUN_08006e68();
        FUN_08009990(0x10);
        DAT_200065f6 = FUN_08006e68();
        FUN_08009990(0);
        DAT_200065f7 = FUN_08006e68();
        if (DAT_200065fe * 10 < (int)uVar4) {
          DAT_20006600 = 5;
        }
        DAT_200065fe = 0;
      }
      FUN_08008a98();
      uVar5 = FUN_0800b054(0x14,0x3c,0);
      FUN_0800b0a4(0xd,uVar5);
      uVar5 = FUN_0800b054(0x14,0x3c,0);
      FUN_0800b0a4(0x1a,uVar5);
      DAT_20000346 = 0;
      DAT_20000328 = 0;
      DAT_200001f4 = 1;
      FUN_0800b034(0x80106d5);
      if (0x42c7ffff < (int)uVar3) {
        return;
      }
      if (0xc2c7ffff < uVar3) {
        return;
      }
      if (DAT_200002d5 != '\0') {
        return;
      }
      if (DAT_200002d6 != '\0') {
        return;
      }
      if (DAT_200002d9 != '\0') {
        return;
      }
      DAT_2000032c = 1;
      uVar5 = FUN_0800b054(0x14,0x14,0);
      uVar6 = 0x11;
    }
    else {
      if (DAT_20006ce5 == '\0') {
        return;
      }
      if (DAT_20006d4d == '\0') {
        return;
      }
      uVar5 = FUN_0800b054(0x14,0x3c,0);
      FUN_0800b0a4(0xd,uVar5);
      uVar5 = FUN_0800b054(0x14,0x3c,0);
      uVar6 = 0x1a;
    }
    FUN_0800b0a4(uVar6,uVar5);
  }
  else {
    local_50 = 0;
    if ((DAT_200002de - 1 < 0x8fb) && ((int)(uVar4 << 0x1e) < 0)) {
      if ((byte)(DAT_2000032d + 1) < 4) {
        DAT_2000032d = DAT_2000032d + 1;
        return;
      }
      DAT_2000032d = '\0';
      FUN_0800b3fc(3);
      FUN_08009f10(0x14);
      FUN_08009f10(0x10);
      FUN_080082dc();
      do {
        FUN_08010194();
        uVar3 = DAT_e000ed10;
        DAT_e000ed10 = uVar3 | 4;
        WaitForInterrupt();
      } while (DAT_20000060 < 1);
      FUN_08010194();
      DAT_20000346 = 0;
      FUN_08009f10(0x14);
      FUN_08009f10(0x10);
      uVar5 = FUN_0800b054(0x14,0x3c,0);
      FUN_0800b0a4(0xd,uVar5);
      uVar5 = FUN_0800b054(0x14,0x3c,0);
      FUN_0800b0a4(0x1a,uVar5);
      uVar5 = FUN_0800b054(0x14,0x3c,0);
      FUN_0800b0a4(0x1c,uVar5);
      uVar5 = FUN_0800b054(0x14,0x3c,0);
      uVar6 = 0x1d;
    }
    else {
      DAT_2000032d = '\0';
      FUN_0800b3fc(2);
      FUN_08009f10(0x14);
      FUN_08009f10(0x10);
      FUN_080082dc();
      while( true ) {
        FUN_08010194();
        uVar3 = DAT_e000ed10;
        DAT_e000ed10 = uVar3 | 4;
        WaitForInterrupt();
        if ((0 < DAT_20000060) || (0 < DAT_20000064)) break;
        if ((DAT_20000068 != 0) || ((0 < DAT_20000078 || (DAT_2000007c != 0)))) break;
      }
      FUN_08010194();
      DAT_20000346 = 0;
      FUN_08009f10(0x14);
      FUN_08009f10(0x10);
      uVar5 = FUN_0800b054(0x14,0x3c,0);
      uVar6 = 0xd;
    }
LAB_080055dc:
    FUN_0800b0a4(uVar6,uVar5);
    FUN_080101ac();
    DAT_20000328 = 0;
    DAT_200001f4 = 1;
    FUN_0800b034(0x80106d5);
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
  
  uVar1 = FUN_08011f08();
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
    puVar3 = (undefined *)FUN_08011f08();
    cVar4 = &UNK_4247ffff < puVar3;
    if (0x4247ffff < (int)puVar3) {
      uVar5 = FUN_08004410(uVar1);
      uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x9999999a,0x3fb99999);
      uVar5 = FUN_08003c14((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x40420000);
      uVar6 = FUN_08004410(DAT_20000498);
      FUN_08003bb4((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
      DAT_20000498 = FUN_08003840();
      uVar1 = FUN_080045c4();
      FUN_0800af00(0x3ee,uVar1);
      uVar5 = FUN_08004410(DAT_200001e4);
      uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x40220000);
      uVar6 = FUN_08004410(DAT_20000498);
      uVar6 = FUN_08004168((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),0x47ae147b,0x3f847ae1);
      FUN_080143c4((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
      if (cVar4 != '\0') {
        uVar5 = FUN_08004162(DAT_200001d8);
        uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x33333333,0x40203333);
        uVar6 = FUN_08004410(DAT_20000498);
        uVar6 = FUN_08004168((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),0x47ae147b,0x3f847ae1);
        FUN_080143c4((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
        if (cVar4 != '\0') {
          return;
        }
      }
      DAT_20000498 = 0;
      FUN_0800af00(0x3ee);
      DAT_200001d6 = DAT_200001d6 + 1;
      DAT_20000224 = 0x8007409;
      DAT_20000220 = 10;
      DAT_20000222 = DAT_200001d6;
    }
  }
  return;
}



/* ==== 08005a70 FUN_08005a70 ==== */

undefined4 FUN_08005a70(undefined4 param_1,uint param_2)

{
  int iVar1;
  
  if (1 < param_2) {
    FUN_0800360c(&DAT_20006764,param_1,param_2);
    for (iVar1 = 0; iVar1 < (int)param_2; iVar1 = iVar1 + 1) {
      FUN_0800cd24((&DAT_20006764)[iVar1]);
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
      FUN_0800cb5c(*(undefined1 *)(param_1 + uVar1));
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
      FUN_0800cb5c(*(undefined1 *)(param_1 + uVar1));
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
    if (((uint)DAT_200002dc & 1 << uVar1) != 0) {
      return DAT_200002dc;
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
  
  DAT_200002ee = 0;
  for (uVar3 = 0; uVar3 < DAT_200001ec; uVar3 = uVar3 + 1 & 0xff) {
    FUN_08014560((&DAT_20006f6c)[uVar3],0x447a0000);
    uVar1 = FUN_08004610();
    uVar1 = FUN_080036f4((uint)DAT_20000342 * (uint)uVar1,0xce4);
    (&DAT_2000672c)[uVar3] = uVar1;
    if (((DAT_200002ee < uVar1) && (DAT_200001bc == 0)) && (DAT_200001be == 0)) {
      DAT_200002f0 = uVar1;
    }
    DAT_200002ee = DAT_200002f0;
    uVar2 = FUN_08004698();
    cVar4 = '\x01';
    FUN_0801450c(uVar2,DAT_2000030c);
    if (((cVar4 == '\0') && (DAT_200001bc == 0)) && (DAT_200001be == 0)) {
      if ((&DAT_2000672c)[uVar3] != 0) {
        DAT_2000030c = FUN_08004698();
        DAT_200002f2 = FUN_08004610();
      }
    }
    else if (DAT_200002f2 != 0) {
      DAT_2000030c = FUN_08004698();
    }
  }
  DAT_20000304 = DAT_20000304 + 1;
  if (DAT_20000304 < 0x12d) {
    DAT_20000308 = FUN_0801442c(DAT_20000308,DAT_2000030c);
  }
  else {
    DAT_20000304 = 0;
    FUN_08004464(DAT_20000308,0x43960000);
    DAT_200002de = FUN_08004610();
    DAT_20000308 = 0;
    DAT_2000030c = 0x461c3c00;
  }
  if ((DAT_200001bc == 0) && (DAT_200001be == 0)) {
    DAT_200002a3 = 1;
  }
  else {
    DAT_200002a3 = 0;
  }
  DAT_200002a4 = DAT_200002a3;
  return;
}



/* ==== 08006090 FUN_08006090 ==== */

undefined4 FUN_08006090(void)

{
  int iVar1;
  undefined1 auStack_38 [44];
  
  iVar1 = FUN_0800356c(&DAT_200003a9,"KSC02",5);
  if (((iVar1 != 0) || (0x19 < DAT_200003ae - 0x41)) || (0x19 < DAT_200003af - 0x41)) {
    FUN_08010194();
    FUN_08007334(0x3c,auStack_38,0x14);
    FUN_0800356c(auStack_38,"KSC02",5);
    if ((DAT_200001d6 < 2) && (1800000 < DAT_200065b8)) {
      DAT_200065b8 = 0;
      FUN_08009e44(0x6e);
    }
    if ((0xefff < DAT_200065c0) || (DAT_200065c5 != -0x45)) {
      DAT_200065c5 = -0x45;
      DAT_200065c0 = 0;
      FUN_08009e44(0x76);
      FUN_08009e44(0x7b);
    }
    if (2000 < DAT_20006608) {
      DAT_20006608 = 300;
      FUN_08009e44(0x80);
    }
  }
  return 0;
}



/* ==== 0800648c FUN_0800648c ==== */

void FUN_0800648c(void)

{
  DAT_200066da = 0;
  DAT_200066d8 = 0;
  DAT_200066d6 = 0;
  DAT_200066d4 = 0;
  DAT_200066d2 = 0;
  FUN_08007408(100);
  FUN_08007408(0x66,0);
  FUN_08007408(0x68,0);
  FUN_08007408(0x6a,0);
  FUN_08007408(0x6c,0);
  return;
}



/* ==== 080064c8 FUN_080064c8 ==== */

void FUN_080064c8(void)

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
  
  uVar2 = FUN_08011f08();
  local_18 = 0;
  DAT_2000045c = DAT_2000045c + 1;
  if (DAT_2000045c < 100) goto LAB_08006b3c;
  DAT_2000045c = 0;
  if (DAT_20000460 + 10 < (uint)DAT_200002f4) {
    DAT_20000460 = DAT_20000460 + 3;
  }
  else if (DAT_200002f4 + 10 < (uint)DAT_20000460) {
    DAT_20000460 = DAT_20000460 - 3;
  }
  else {
    DAT_20000460 = DAT_200002f4;
  }
  uVar3 = 0x47435000;
  if ((int)uVar2 < 0x47435001) {
    uVar3 = 0xc7c35000;
    if (0xc7c35000 < uVar2) goto LAB_08006516;
  }
  else {
LAB_08006516:
    uVar2 = uVar3;
  }
  FUN_08007644(0x3ef,&local_18);
  uVar4 = FUN_08014560(uVar2,DAT_20000470);
  uVar4 = FUN_08004464(uVar4,0x48afc800);
  DAT_20000490 = FUN_0801442c(uVar4,DAT_20000490);
  DAT_2000046c = FUN_08010084(DAT_20000460);
  if ((int)uVar2 < 0x3f800001) {
    if (0xc0000000 < uVar2) {
      if (0x7fffff < (int)DAT_2000046c) {
        DAT_20000474 = FUN_08004464(DAT_20000490);
      }
      if (0x3f8ccccc < DAT_20000474) {
        uVar13 = FUN_08004410();
        uVar13 = FUN_08003c14(0,0x3ff00000,(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
        FUN_08003be4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0,0x40000000);
        DAT_20000470 = FUN_08003840();
        iVar6 = 0x3f800000;
        if (0x3f800000 < DAT_20000470) goto LAB_080065c6;
        goto LAB_080065bc;
      }
    }
    DAT_20000470 = 0x3f800000;
  }
  else {
    if (0x7fffff < (int)DAT_2000046c) {
      DAT_20000474 = FUN_08004464(DAT_20000490);
    }
    iVar6 = 0x3f800000;
    if (DAT_20000474 < 0x3f800000) {
      DAT_20000470 = FUN_0801442c();
      iVar6 = 0x3fe66666;
      if (DAT_20000470 < 0x3fe66667) goto LAB_080065c6;
    }
LAB_080065bc:
    DAT_20000470 = iVar6;
  }
LAB_080065c6:
  DAT_2000047c = DAT_2000047c + 1;
  uVar10 = 199 < DAT_2000047c;
  uVar8 = DAT_2000047c == 200;
  if ((bool)uVar10) {
    DAT_2000047c = 200;
  }
  else {
    uVar3 = FUN_08010084(DAT_200002f4);
    DAT_2000046c = uVar3;
    DAT_20000490 = uVar3;
    uVar4 = FUN_08004698(DAT_200001d8);
    FUN_0801450c(uVar4,uVar3);
    if ((bool)uVar10 && !(bool)uVar8) {
      if ((int)DAT_2000046c < 0x800000) {
        DAT_20000490 = 0;
      }
    }
    else {
      DAT_20000490 = DAT_200001e4;
    }
  }
  if (((DAT_20000460 - 6000 < 0x8fd) && (DAT_200002ee < 0x1037)) && (2999 < DAT_200002de)) {
    if (((DAT_20000460 - 0x1900 < 0x6a5) && (uVar2 < 0xc3fa0000)) && ((int)uVar2 < 0x43fa0000)) {
      uVar13 = FUN_08004410(DAT_200001e4);
      uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x33333333,0x3fc33333);
      uVar3 = FUN_08014680(DAT_20000490,DAT_2000046c);
      cVar11 = '\0';
      uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
      FUN_080143c4((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      if (cVar11 == '\0') {
        if ((int)DAT_20000484 < 0x3ecccccd) {
          if ((int)DAT_20000484 < 0x3f000000) goto LAB_08006896;
        }
        else {
          DAT_20000484 = 0x3ba3d70a;
LAB_08006896:
          uVar13 = FUN_08004410(DAT_20000484);
          FUN_08003bb4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x47ae147b,0x3f747ae1);
          DAT_20000484 = FUN_08003840();
        }
        uVar3 = DAT_20000484;
        FUN_08014560(DAT_2000046c);
        uVar13 = FUN_08004410();
        uVar14 = FUN_08004410(uVar3);
        uVar4 = 0;
        uVar7 = 0x3ff00000;
        goto LAB_08006732;
      }
    }
LAB_08006970:
    DAT_20000484 = 0x3ba3d70a;
  }
  else if ((int)uVar2 < 0x42c80001) {
    if (uVar2 < 0xc2c80001) {
      DAT_20000470 = 0x3f800000;
      uVar13 = FUN_08004410(DAT_200001e4);
      uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x9999999a,0x3fa99999);
      uVar3 = FUN_08014680(DAT_20000490,DAT_2000046c);
      cVar11 = '\0';
      uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
      FUN_080143c4((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      if (cVar11 == '\0') {
        cVar11 = 0x3effffff < DAT_20000484;
        if (0x3f000000 < (int)DAT_20000484) {
          DAT_20000484 = 0x3a83126f;
        }
        uVar13 = FUN_08004410(DAT_20000484);
        uVar14 = FUN_08003be4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x9999999a,0x3fe99999);
        goto LAB_080067be;
      }
      uVar13 = FUN_08004410(DAT_200001e4);
      uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0xeb851eb8,0x3f9eb851);
      uVar3 = FUN_08014680(DAT_20000490,DAT_2000046c);
      cVar11 = '\0';
      uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
      FUN_080143c4((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      if (cVar11 != '\0') {
        if ((((uint)DAT_20000460 < DAT_200065bc + 0x28) || (0xc2c7ffff < uVar2)) || (0x43f9ffff < (int)uVar2)) goto LAB_08006970;
        local_18 = 1;
        FUN_0800af00(0x3ef);
        DAT_20000490 = DAT_200001e4;
        goto LAB_08006972;
      }
LAB_08006808:
      cVar11 = 0x3f333332 < DAT_20000484;
      if (0x3f333333 < (int)DAT_20000484) {
        DAT_20000484 = 0x3ba3d70a;
      }
      uVar13 = FUN_08004410(DAT_20000484);
      uVar4 = (undefined4)((ulonglong)uVar13 >> 0x20);
      uVar14 = FUN_08003be4((int)uVar13,uVar4,0x9999999a,0x3fe99999);
      FUN_08014360((int)uVar13,uVar4,(int)uVar14,(int)((ulonglong)uVar14 >> 0x20));
      if (cVar11 == '\0') {
        uVar13 = FUN_08004410(DAT_20000484);
        FUN_08003bb4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0xd2f1a9fc,0x3f50624d);
        DAT_20000484 = FUN_08003840();
      }
      uVar3 = DAT_20000484;
      FUN_08014560(DAT_2000046c);
      uVar13 = FUN_08004410();
LAB_08006724:
      uVar14 = FUN_08004410(uVar3);
      uVar4 = 0x9999999a;
      uVar7 = 0x3fe99999;
LAB_08006732:
      local_1c = (undefined4)((ulonglong)uVar13 >> 0x20);
      local_20 = (undefined4)uVar13;
      uVar13 = FUN_08003be4((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),uVar4,uVar7);
      uVar14 = FUN_08004410(DAT_20000490);
      uVar13 = FUN_08004168((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      FUN_08003bb4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),local_20,local_1c);
      DAT_20000490 = FUN_08003840();
    }
    else {
      if (uVar2 < 0xc4fa0000) {
        uVar13 = FUN_08004410(DAT_200001e4);
        uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x9999999a,0x3fa99999);
        uVar3 = FUN_08014680(DAT_20000490,DAT_2000046c);
        cVar11 = '\0';
        uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
        FUN_080143c4((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
        if (cVar11 == '\0') goto LAB_08006808;
        goto LAB_08006664;
      }
      DAT_20000484 = 0x3ba3d70a;
      DAT_20000470 = 0x3f800000;
    }
  }
  else {
    if (0x44bb7fff < (int)uVar2) goto LAB_08006970;
    uVar13 = FUN_08004410(DAT_200001e4);
    uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x47ae147b,0x3fa47ae1);
    uVar3 = FUN_08014680(DAT_20000490,DAT_2000046c);
    cVar11 = '\0';
    uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
    FUN_080143c4((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
LAB_08006664:
    if (cVar11 == '\0') {
      cVar11 = 0x3f333332 < DAT_20000484;
      if (0x3f333333 < (int)DAT_20000484) {
        DAT_20000484 = 0x3ba3d70a;
      }
      uVar13 = FUN_08004410(DAT_20000484);
      uVar14 = FUN_08003be4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x9999999a,0x3fe99999);
LAB_080067be:
      FUN_08014360((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),(int)uVar14,(int)((ulonglong)uVar14 >> 0x20));
      if (cVar11 == '\0') {
        uVar13 = FUN_08004410(DAT_20000484);
        FUN_08003bb4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0xd2f1a9fc,0x3f50624d);
        DAT_20000484 = FUN_08003840();
      }
      uVar3 = DAT_20000484;
      FUN_08014560(DAT_2000046c);
      uVar13 = FUN_08004410();
      goto LAB_08006724;
    }
  }
LAB_08006972:
  bVar12 = 0x7fffff < DAT_20000490;
  bVar9 = DAT_20000490 == 0x800000;
  if ((int)DAT_20000490 < 0x800000) {
    DAT_20000490 = 0;
  }
  else {
    FUN_08014610(DAT_20000490,DAT_200001e4);
    if (bVar12 && !bVar9) {
      if (((DAT_200065bc <= DAT_20000460) && (0x1054 < DAT_200002ee)) && ((int)uVar2 < 0x43fa0000)) {
        DAT_20000490 = DAT_200001e4;
      }
    }
    else {
      DAT_20000490 = DAT_200001e4;
      if (((DAT_200065bc + 0x32 <= (uint)DAT_20000460) && (uVar2 + 0xbd37ffff < 0x14dffff)) &&
         (uVar3 = DAT_200065bc + 0x14, DAT_200065bc = (ushort)uVar3, 0x20a7 < (uVar3 & 0xffff))) {
        DAT_200065bc = 0x2076;
      }
    }
  }
  uVar1 = FUN_080036e0((uint)DAT_200002f4 * 10,0x14);
  uVar3 = 0;
  do {
    if ((uint)(ushort)(&DAT_08014924)[uVar3 * 2] <= (uint)uVar1) break;
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x15);
  if (uVar3 == 0x15) {
    uVar3 = 0;
  }
  else if (uVar3 == 0) {
    uVar3 = 1000;
  }
  else {
    iVar6 = FUN_080036f4(((uint)uVar1 - (uint)(ushort)(&DAT_08014924)[uVar3 * 2]) * 0x32,
                         (uint)*(ushort *)(&DAT_08014920 + uVar3 * 4) - (uint)(ushort)(&DAT_08014924)[uVar3 * 2]);
    uVar3 = iVar6 + (uint)*(ushort *)(&UNK_08014926 + uVar3 * 4) & 0xffff;
  }
  uVar4 = FUN_08004698(uVar3);
  uVar4 = FUN_08014560(uVar4,DAT_200001e4);
  DAT_2000048c = FUN_08004464(uVar4,0x447a0000);
  DAT_20000488 = DAT_20000488 + 1;
  if (DAT_20000488 < 0x1e) {
    DAT_200001dc = DAT_2000048c;
    DAT_20000490 = DAT_2000048c;
    DAT_20000494 = DAT_2000048c;
  }
  if ((int)uVar2 < 0x42c80001) {
    cVar11 = 0xc2c7ffff < uVar2;
    if (uVar2 < 0xc2c80001) {
      FUN_0801450c(DAT_200001dc,DAT_2000048c);
      if (cVar11 == '\0') {
        DAT_20000454 = '\x01';
      }
      if (DAT_20000462 < uVar3) {
        DAT_20000494 = DAT_2000048c;
        DAT_20000454 = '\x01';
        DAT_20000462 = (ushort)uVar3;
      }
      if ((uVar3 + 3 < (uint)DAT_20000462) || (uVar3 == 0)) goto LAB_08006ac4;
    }
    else {
      DAT_20000454 = '\0';
      if (DAT_20000462 < uVar3) {
        DAT_20000462 = (ushort)uVar3;
      }
      if (uVar3 + 3 < (uint)DAT_20000462) {
LAB_08006ac4:
        DAT_20000462 = (ushort)uVar3;
        DAT_20000494 = DAT_2000048c;
      }
    }
  }
  else {
    DAT_20000454 = '\0';
    uVar5 = (uint)DAT_20000462;
    if (uVar3 < uVar5) {
      uVar3 = uVar5;
    }
    if (uVar5 + 3 < uVar3) goto LAB_08006ac4;
  }
  uVar3 = DAT_20000488;
  FUN_080036e0(DAT_20000488,0x50);
  cVar11 = DAT_20000454;
  if ((extraout_r1 == 0 && DAT_20000454 == '\0') || ((FUN_080036e0(uVar3,0xb4), extraout_r1_00 == 0 && (cVar11 == '\x01')))) {
    DAT_20000488 = 0x1e;
    FUN_08014680(DAT_200001dc,DAT_20000494);
    uVar1 = FUN_080045c4();
    cVar11 = 0xfffa < uVar1;
    if (((short)uVar1 < -5) && (FUN_0801450c(DAT_200001dc,DAT_200001e4), cVar11 == '\0')) {
      DAT_200001dc = FUN_0801442c(DAT_200001dc,0x40a00000);
    }
    else if (((short)uVar1 < 6) || ((int)DAT_200001dc < 0x40a00000)) {
      DAT_200001dc = DAT_20000494;
      DAT_20000454 = '\0';
    }
    else {
      DAT_200001dc = FUN_08014680(DAT_200001dc);
    }
  }
  FUN_08005224();
  FUN_080058bc();
LAB_08006b3c:
  DAT_2000045e = DAT_2000045e + 1;
  if ((DAT_2000045e < 1000) || (uVar2 < 0x80800000)) {
    DAT_20000480 = 0;
  }
  else {
    DAT_2000045e = 0;
    uVar13 = FUN_08004410(uVar2);
    uVar14 = FUN_08004162(DAT_200002f4);
    uVar14 = FUN_08004168((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),0x47ae147b,0xbf847ae1);
    uVar13 = FUN_08004168((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
    FUN_08003c14((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0,0x40ac2000);
    uVar4 = FUN_08003840();
    DAT_20000480 = uVar4;
    uVar7 = FUN_08004698(DAT_200065b8);
    FUN_0801442c(uVar7,uVar4);
    DAT_200065b8 = FUN_08004610();
  }
  return;
}



/* ==== 08006d7c FUN_08006d7c ==== */

void FUN_08006d7c(undefined4 param_1,undefined4 param_2,int param_3,uint param_4,int *param_5,int param_6)

{
  undefined4 uVar1;
  ushort uVar2;
  undefined4 extraout_r3;
  uint uVar3;
  int extraout_r3_00;
  int iVar4;
  
  iVar4 = (param_4 & 0xff) * 2;
  uVar1 = FUN_08012258(iVar4,param_2,param_3,param_1);
  DAT_20006d6c = 0x7e;
  DAT_20006d6d = 0x32;
  DAT_20006d6e = 0x35;
  FUN_0800780a(extraout_r3,&DAT_20006d6f);
  DAT_20006d71 = 0x34;
  DAT_20006d72 = 0x36;
  FUN_0800780a(param_2,&DAT_20006d73);
  FUN_080077e4(uVar1,&DAT_20006d75);
  uVar3 = 0;
  while (uVar3 < param_4) {
    FUN_0800780a(*(undefined1 *)(param_3 + uVar3),&DAT_20006d79 + uVar3 * 2);
    uVar3 = extraout_r3_00 + 1U & 0xffff;
  }
  uVar2 = 0;
  for (uVar3 = 0; uVar3 < iVar4 + 0xcU; uVar3 = uVar3 + 1 & 0xffff) {
    uVar2 = (byte)(&DAT_20006d6d)[uVar3] + uVar2;
  }
  FUN_080077e4(~uVar2 + 1,&DAT_20006d79 + iVar4);
  (&DAT_20006d7d)[iVar4] = 0xd;
  *param_5 = iVar4 + 0x12;
  for (uVar3 = 0; (int)uVar3 < *param_5; uVar3 = uVar3 + 1 & 0xffff) {
    *(undefined1 *)(param_6 + uVar3) = (&DAT_20006d6c)[uVar3];
  }
  return;
}



/* ==== 08006e2c FUN_08006e2c ==== */

void FUN_08006e2c(void)

{
  undefined4 uVar1;
  
  FUN_08010194();
  FUN_08009fcc();
  FUN_08010194();
  uVar1 = FUN_0800b054(0x14,0x14,0);
  FUN_0800b0a4(0x1d,uVar1);
  FUN_08011a3c(0);
  FUN_08009ed0();
  DAT_20007040 = 0;
  DAT_20007044 = 0;
  FUN_0801108c();
  return;
}



/* ==== 08006e68 FUN_08006e68 ==== */

uint FUN_08006e68(uint param_1)

{
  return (param_1 & 0xf) + (param_1 >> 4) * 10 & 0xff;
}



/* ==== 08006e78 FUN_08006e78 ==== */

uint FUN_08006e78(undefined4 param_1)

{
  undefined8 uVar1;
  
  uVar1 = FUN_080036e0(param_1,10);
  return (int)((ulonglong)uVar1 >> 0x20) + (int)uVar1 * 0x10 & 0xff;
}



/* ==== 08006e88 FUN_08006e88 ==== */

void FUN_08006e88(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 extraout_r1;
  undefined4 extraout_r2;
  int extraout_r3;
  
  while (0 < param_1) {
    FUN_0800aea4(1000,param_2,param_3,param_1 + -1);
    param_1 = extraout_r3;
    param_2 = extraout_r1;
    param_3 = extraout_r2;
  }
  return;
}



/* ==== 08006ea2 FUN_08006ea2 ==== */

void FUN_08006ea2(void)

{
  thunk_FUN_08006eea(1);
  thunk_FUN_08006eea(1);
  thunk_FUN_08006eea(1);
  thunk_FUN_08006eea(1);
  return;
}



/* ==== 08006ebe FUN_08006ebe ==== */

void FUN_08006ebe(void)

{
  thunk_FUN_08006eea(1);
  thunk_FUN_08006eea(1);
  thunk_FUN_08006eea(1);
  thunk_FUN_08006eea(1);
  thunk_FUN_08006eea(1);
  return;
}



/* ==== 08006ee0 thunk_FUN_08006eea ==== */

void thunk_FUN_08006eea(int param_1)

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



/* ==== 08006eea FUN_08006eea ==== */

void FUN_08006eea(int param_1)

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



/* ==== 08006ef4 FUN_08006ef4 ==== */

void FUN_08006ef4(void)

{
  FUN_080085a0();
  FUN_0800501c();
  FUN_08009214(0,10,1);
  FUN_08008360();
  FUN_08004afc();
  FUN_0800aeb8(0);
  FUN_0800b0bc(0);
  FUN_0800af84(1);
  FUN_0800af50(1);
  FUN_080075e8(1);
  FUN_08008728();
  FUN_0800872c();
  FUN_08008238(1,0x7fff);
  FUN_0800c508(1,0x20);
  FUN_080085b8();
  FUN_080085c6();
  FUN_080085dc();
  FUN_0800cbf8(DAT_20000450,0x1c200);
  FUN_0800cd3c(0xb);
  FUN_0800ca9c(DAT_20000450,0x2580);
  FUN_0800cb74(8);
  FUN_0800761e(1);
  FUN_0800cd24(0x76);
  FUN_08009fcc();
  DAT_20007037 = 3;
  FUN_08010d3c();
  DAT_2000024c = 0;
  FUN_0800b0bc();
  return;
}



/* ==== 08006fac FUN_08006fac ==== */

void FUN_08006fac(void)

{
  if ((((int)((uint)DAT_2000029c * 0x2000000) < 0) || (DAT_200001cc == '\x01')) || (DAT_200002fc < 0xc2480000)) {
    DAT_200002bc = 0;
    DAT_200002bd = 0;
    DAT_200002be = 0;
    DAT_200002db = DAT_200002db & 0xfd;
    return;
  }
  if (DAT_200002ea < DAT_20006694) {
    DAT_200002bc = 0;
    if ((-1 < (int)((uint)DAT_200002db << 0x1e)) || (DAT_200002be = DAT_200002be + 1, DAT_200002be < 5)) goto LAB_08007026;
    DAT_200002db = DAT_200002db & 0xfd;
  }
  else {
    DAT_200002be = 0;
    if (((int)((uint)DAT_200002db << 0x1e) < 0) || (DAT_200002bc = DAT_200002bc + 1, DAT_200002bc < 4)) goto LAB_08007026;
    DAT_200002db = DAT_200002db | 2;
  }
  DAT_200002be = 0;
  DAT_200002bc = 0;
LAB_08007026:
  if ((((int)((uint)DAT_200002d6 << 0x1e) < 0) || (0x7fffff < (int)DAT_200002fc)) || (DAT_200002ea < DAT_200066c6)) {
    DAT_200002bd = 0;
    return;
  }
  if ((byte)(DAT_200002bd + 1) < 4) {
    DAT_200002bd = DAT_200002bd + 1;
    return;
  }
  DAT_200002bd = 0;
  DAT_200002d6 = DAT_200002d6 | 2;
  return;
}



/* ==== 0800706c FUN_0800706c ==== */

void FUN_0800706c(void)

{
  if (((int)((uint)DAT_2000029c * 0x1000000) < 0) || (0x42c80000 < DAT_200002fc)) {
    DAT_200002c2 = 0;
    DAT_200002c3 = 0;
    DAT_200002c4 = 0;
    DAT_200002db = DAT_200002db & 0xf7;
    return;
  }
  if ((int)DAT_20006698 < (int)(uint)DAT_200002ec) {
    DAT_200002c2 = 0;
    if ((-1 < (int)((uint)DAT_200002db << 0x1c)) || (DAT_200002c4 = DAT_200002c4 + 1, DAT_200002c4 < 5)) goto LAB_080070e0;
    DAT_200002db = DAT_200002db & 0xf7;
  }
  else {
    DAT_200002c4 = 0;
    if (((int)((uint)DAT_200002db << 0x1c) < 0) || (DAT_200002c2 = DAT_200002c2 + 1, DAT_200002c2 < 4)) goto LAB_080070e0;
    DAT_200002db = DAT_200002db | 8;
  }
  DAT_200002c4 = 0;
  DAT_200002c2 = 0;
LAB_080070e0:
  if ((((int)((uint)DAT_200002d6 << 0x1c) < 0) || (0x7fffff < DAT_200002fc)) || ((int)DAT_200066ca < (int)(uint)DAT_200002ec)) {
    DAT_200002c3 = 0;
    return;
  }
  if ((byte)(DAT_200002c3 + 1) < 4) {
    DAT_200002c3 = DAT_200002c3 + 1;
    return;
  }
  DAT_200002c3 = 0;
  DAT_200002d6 = DAT_200002d6 | 8;
  return;
}



/* ==== 0800712c FUN_0800712c ==== */

void FUN_0800712c(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  uVar2 = DAT_200002fc;
  uVar4 = 1;
  if (-1 < (int)((uint)DAT_200002d5 * 0x4000000)) {
    uVar3 = 0;
    uVar1 = FUN_08004688((int)DAT_200066c2);
    uVar1 = FUN_08014560(uVar1,0x447a0000);
    FUN_08014610(uVar1,uVar2);
    if (!(bool)uVar4 || (bool)uVar3) {
      DAT_200002b7 = DAT_200002b7 + 1;
      if ((uint)DAT_20000326 * 0x19 < (uint)DAT_200002b7 * 2) {
        DAT_200002b7 = 0;
        DAT_200002d7 = DAT_200002d7 & 0xfb;
        DAT_200002d5 = DAT_200002d5 & 0xfa | 0x20;
        DAT_200002d6 = DAT_200002d6 & 0x7f;
        FUN_080111c4(2);
        if (DAT_20006ca5 == '\0') {
          DAT_200002a1 = DAT_200002a1 + '\x01';
        }
        else {
          DAT_200002a1 = '\0';
        }
        uVar2 = FUN_0800b054(0x14,0x32,0);
        FUN_0800b0a4(5,uVar2);
      }
      return;
    }
  }
  DAT_200002b7 = 0;
  return;
}



/* ==== 080071d4 FUN_080071d4 ==== */

void FUN_080071d4(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  
  uVar1 = DAT_200002fc;
  uVar4 = 1;
  if ((int)((uint)DAT_2000029c * 0x4000000) < 0) {
    DAT_200002b4 = 0;
    DAT_200002b6 = 0;
    DAT_200002da = DAT_200002da & 0xdf;
  }
  else {
    FUN_08004688((int)DAT_20006690);
    FUN_08004410();
    uVar3 = 1;
    uVar5 = FUN_08004168();
    uVar6 = FUN_08004410(uVar1);
    uVar2 = (undefined4)((ulonglong)uVar6 >> 0x20);
    FUN_08014360((int)uVar6,uVar2,(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
    if ((bool)uVar4 && !(bool)uVar3) {
      DAT_200002b4 = 0;
      if (((int)((uint)DAT_200002da << 0x1a) < 0) && (DAT_200002b6 = DAT_200002b6 + 1, 10 < DAT_200002b6)) {
        DAT_200002b6 = 0;
        DAT_200002da = DAT_200002da & 0xdf;
      }
    }
    else {
      DAT_200002b6 = 0;
      if ((-1 < (int)((uint)DAT_200002da << 0x1a)) && (DAT_200002b4 = DAT_200002b4 + 1, 9 < DAT_200002b4)) {
        DAT_200002b4 = 0;
        DAT_200002da = DAT_200002da | 0x20;
        DAT_200065da = FUN_080045c4(uVar1);
      }
    }
    uVar4 = (DAT_200002d5 & 0x40) != 0;
    if (-1 < (int)((uint)DAT_200002d5 << 0x1a)) {
      FUN_08004688((int)DAT_200066c0);
      FUN_08004410();
      uVar3 = 1;
      uVar5 = FUN_08004168();
      FUN_08014360((int)uVar6,uVar2,(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
      if (!(bool)uVar4 || (bool)uVar3) {
        if ((byte)(DAT_200002b5 + 1) <= DAT_20000325) {
          DAT_200002b5 = DAT_200002b5 + 1;
          return;
        }
        DAT_200002b5 = 0;
        DAT_200002d7 = DAT_200002d7 & 0xfb;
        DAT_200002d5 = DAT_200002d5 & 0xfa | 0x20;
        DAT_200002d6 = DAT_200002d6 & 0x7f;
        DAT_20000280 = &LAB_08006bf0_1;
        FUN_08005b84(&LAB_08006bf0_1,4);
        DAT_20000280 = (undefined1 *)0x0;
        DAT_200065da = FUN_080045c4(uVar1);
        if (DAT_20006ca5 == '\0') {
          DAT_200002a1 = DAT_200002a1 + '\x01';
        }
        else {
          DAT_200002a1 = '\0';
        }
        uVar1 = FUN_0800b054(0x14,0x14,0);
        FUN_0800b0a4(5,uVar1);
        return;
      }
    }
  }
  DAT_200002b5 = 0;
  return;
}



/* ==== 08007334 FUN_08007334 ==== */

void FUN_08007334(int param_1,undefined1 *param_2,uint param_3)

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



/* ==== 08007354 FUN_08007354 ==== */

undefined1 FUN_08007354(int param_1)

{
  return *(undefined1 *)(param_1 + 0x8500200);
}



/* ==== 08007360 FUN_08007360 ==== */

undefined4 FUN_08007360(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined1 *puVar2;
  undefined4 local_10;
  
  puVar2 = (undefined1 *)(param_1 + 0x8500200);
  local_10 = param_4;
  FUN_08010e5c(100);
  uVar1 = 0;
  do {
    *(undefined1 *)((int)&local_10 + uVar1) = *puVar2;
    uVar1 = uVar1 + 1 & 0xff;
    puVar2 = puVar2 + 1;
  } while (uVar1 < 4);
  return local_10;
}



/* ==== 08007388 FUN_08007388 ==== */

undefined2 FUN_08007388(int param_1)

{
  return *(undefined2 *)(param_1 + 0x8500200);
}



/* ==== 08007394 FUN_08007394 ==== */

bool FUN_08007394(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = FUN_08014228(param_1 + 0x8500200,param_3,param_2);
  return iVar1 != 0;
}



/* ==== 080073b0 FUN_080073b0 ==== */

undefined4 FUN_080073b0(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_14;
  
  local_14 = param_2;
  FUN_08014228(param_1 + 0x8500200,1,&local_14,param_4,param_1);
  if (*(char *)((param_1 & 0xff) + 0x8500200) == (char)local_14) {
    return 0;
  }
  return 1;
}



/* ==== 080073dc FUN_080073dc ==== */

undefined4 FUN_080073dc(int param_1,undefined4 param_2)

{
  uint uVar1;
  undefined4 local_18;
  
  uVar1 = 0;
  local_18 = param_2;
  do {
    FUN_08010e5c(100);
    FUN_08014228(param_1 + 0x8500200 + uVar1,1,(int)&local_18 + uVar1);
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 4);
  return 1;
}



/* ==== 08007408 FUN_08007408 ==== */

undefined4 FUN_08007408(int param_1,undefined4 param_2)

{
  undefined4 local_c;
  
  local_c = param_2;
  FUN_08010194();
  disableIRQinterrupts();
  FUN_08014228((short *)(param_1 + 0x8500200),2,&local_c);
  enableIRQinterrupts();
  if (*(short *)(param_1 + 0x8500200) == (short)local_c) {
    return 0;
  }
  return 1;
}



/* ==== 08007464 FUN_08007464 ==== */

undefined4 FUN_08007464(uint param_1,uint param_2)

{
  int iVar1;
  int extraout_r3;
  
  while( true ) {
    if (param_2 <= param_1) {
      return 1;
    }
    DAT_40021001 = 0xac;
    iVar1 = FUN_08007494(param_1);
    if (iVar1 != 0) break;
    param_1 = extraout_r3 + 0x200;
  }
  return 0;
}



/* ==== 08007494 FUN_08007494 ==== */

undefined4 FUN_08007494(undefined4 *param_1)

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



/* ==== 080074d4 FUN_080074d4 ==== */

void FUN_080074d4(int param_1,int param_2)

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
        FUN_0800cb5c(*(undefined1 *)(param_2 + iVar1 + 8));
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
      FUN_0800cd24(*(undefined1 *)(param_2 + iVar1 + 8));
    }
    return;
  }
  return;
}



/* ==== 080075e8 FUN_080075e8 ==== */

void FUN_080075e8(int param_1)

{
  if (param_1 == 0) {
    FUN_08009214(0,3,1);
    FUN_08007dec(4,1);
    FUN_08008064(4);
    return;
  }
  if (param_1 == 1) {
    FUN_08009214(0,3,1);
    FUN_080080ea(4);
  }
  return;
}



/* ==== 0800761e FUN_0800761e ==== */

void FUN_0800761e(int param_1)

{
  FUN_08009214(2,6,4);
  if (param_1 == 0) {
    FUN_080091e8(2,6);
    return;
  }
  switchD_08009228::caseD_4a(2,6);
  return;
}



/* ==== 08007644 FUN_08007644 ==== */

void FUN_08007644(int param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  
  if (param_1 - 1000U < 9) {
    uVar1 = *(undefined4 *)(&DAT_200060a8 + param_1 * 4);
  }
  else {
    uVar1 = 0;
  }
  *param_2 = uVar1;
  return;
}



/* ==== 0800766c FUN_0800766c ==== */

void FUN_0800766c(undefined2 *param_1)

{
  undefined2 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined8 uVar5;
  
  uVar2 = (uint)DAT_20000410;
  uVar3 = FUN_08004698(DAT_20000412 & 0xf);
  if ((int)(uVar2 * 0x1000000) < 0) {
    uVar4 = FUN_08014560(uVar3,DAT_200003e0);
    uVar3 = DAT_200003e4;
  }
  else {
    uVar4 = FUN_08014560(uVar3,DAT_200003d8);
    uVar3 = DAT_200003dc;
  }
  FUN_0801442c(uVar4,uVar3);
  uVar5 = FUN_08004410();
  FUN_08003bb4((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x3fe00000);
  uVar1 = FUN_0800405c();
  *param_1 = uVar1;
  return;
}



/* ==== 080076c0 FUN_080076c0 ==== */

void FUN_080076c0(void)

{
  if (DAT_20000200 != (code *)0x0) {
    (*DAT_20000200)();
    DAT_20000200 = (code *)0x0;
  }
  return;
}



/* ==== 080076d8 FUN_080076d8 ==== */

void FUN_080076d8(void)

{
  int iVar1;
  
  iVar1 = FUN_080091fc(0,3);
  if (iVar1 == 0) {
    if (DAT_20006c75 == '\0') {
      DAT_20006c75 = '\x01';
      DAT_20006c6c = 0;
    }
    else if ((DAT_20006c75 == '\x01') && (1000 < DAT_20006c6c)) {
      DAT_20006c73 = 1;
      DAT_20006c75 = '\0';
    }
  }
  iVar1 = FUN_080091fc(0,3);
  if (iVar1 != 0) {
    if (DAT_20006c75 == '\x01') {
      DAT_20006c75 = '\0';
      if (DAT_20006c77 == '\0') {
        DAT_20006c77 = 1;
        DAT_20006c70 = 0;
        return;
      }
      if (DAT_20006c70 < 0x1c2) {
        DAT_20006c77 = 0;
        DAT_20006c74 = 1;
        return;
      }
    }
    else if ((DAT_20006c77 == '\x01') && (200 < DAT_20006c70)) {
      DAT_20006c77 = '\0';
      DAT_20006c72 = 1;
    }
  }
  return;
}



/* ==== 08007754 FUN_08007754 ==== */

void FUN_08007754(void)

{
  int iVar1;
  
  if ((int)((uint)DAT_200002d5 * 0x1000000) < 0) {
    DAT_200002e4 = 0;
  }
  else {
    iVar1 = FUN_080091fc(1,5);
    if ((iVar1 == 0) && (iVar1 = FUN_080091fc(2,7), -1 < iVar1 << 0x18)) {
      DAT_200002e4 = 0;
      DAT_2000024c = 5;
      DAT_200002d7 = DAT_200002d7 & 0xf9;
      DAT_200002d5 = DAT_200002d5 & 0xfa | 0x80;
      FUN_080111c4(2);
      FUN_080111c4(1);
      FUN_0800b034(0x80106d5);
      DAT_2000021c = 0x8007409;
      DAT_200066d2 = DAT_200066d2 + 1;
      DAT_2000021a = DAT_200066d2;
      DAT_20000218 = 0x6c;
      return;
    }
  }
  return;
}



/* ==== 080077e4 FUN_080077e4 ==== */

void FUN_080077e4(uint param_1,int param_2)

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



/* ==== 0800780a FUN_0800780a ==== */

void FUN_0800780a(uint param_1,char *param_2)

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



/* ==== 0800782a FUN_0800782a ==== */

void FUN_0800782a(void)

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



/* ==== 0800783e FUN_0800783e ==== */

void FUN_0800783e(void)

{
  FUN_080091e8(3,0xb);
  FUN_0800782a();
  switchD_08009228::caseD_4a(3,10);
  FUN_0800782a();
  switchD_08009228::caseD_4a(3,0xb);
  FUN_0800782a();
  FUN_080091e8(3,0xb);
  FUN_0800782a();
  return;
}



/* ==== 08007872 FUN_08007872 ==== */

undefined4 FUN_08007872(uint param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08007966();
  if (iVar1 != 0) {
    FUN_08007918(0xa0);
    iVar1 = FUN_080079e8();
    if (iVar1 != 0) {
      FUN_08007918(param_1 >> 8);
      FUN_080079e8();
      FUN_08007918(param_1 & 0xff);
      FUN_080079e8();
      FUN_08007966();
      FUN_08007918(0xa1);
      FUN_080079e8();
      uVar2 = FUN_080078c8();
      FUN_0800783e();
      FUN_080079b4();
      return uVar2;
    }
  }
  FUN_080079b4();
  return 0;
}



/* ==== 080078c8 FUN_080078c8 ==== */

uint FUN_080078c8(void)

{
  int iVar1;
  uint unaff_r4;
  char cVar2;
  char cVar3;
  
  switchD_08009228::caseD_4a(3,10);
  cVar2 = '\b';
  while (cVar3 = cVar2 + -1, cVar2 != '\0') {
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    FUN_080091e8(3,0xb);
    FUN_0800782a();
    switchD_08009228::caseD_4a(3,0xb);
    FUN_0800782a();
    iVar1 = FUN_080091fc(3,10);
    cVar2 = cVar3;
    if (iVar1 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_080091e8(3,0xb);
  return unaff_r4;
}



/* ==== 08007918 FUN_08007918 ==== */

void FUN_08007918(uint param_1)

{
  char cVar1;
  
  cVar1 = '\b';
  while (cVar1 != '\0') {
    FUN_080091e8(3,0xb);
    if ((int)(param_1 << 0x18) < 0) {
      switchD_08009228::caseD_4a(3,10);
    }
    else {
      FUN_080091e8(3,10);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_0800782a();
    switchD_08009228::caseD_4a(3,0xb);
    FUN_0800782a();
    cVar1 = cVar1 + -1;
  }
  FUN_080091e8(3,0xb);
  return;
}



/* ==== 08007966 FUN_08007966 ==== */

undefined4 FUN_08007966(void)

{
  int iVar1;
  
  switchD_08009228::caseD_4a(3,10);
  switchD_08009228::caseD_4a(3,0xb);
  FUN_0800782a();
  iVar1 = FUN_080091fc(3,10);
  if (iVar1 != 0) {
    FUN_080091e8(3,10);
    FUN_0800782a();
    iVar1 = FUN_080091fc(3,10);
    if (iVar1 == 0) {
      FUN_080091e8(3,10);
      FUN_0800782a();
      return 1;
    }
  }
  return 0;
}



/* ==== 080079b4 FUN_080079b4 ==== */

void FUN_080079b4(void)

{
  FUN_080091e8(3,0xb);
  FUN_0800782a();
  FUN_080091e8(3,10);
  FUN_0800782a();
  switchD_08009228::caseD_4a(3,0xb);
  FUN_0800782a();
  switchD_08009228::caseD_4a(3,10);
  FUN_0800782a();
  return;
}



/* ==== 080079e8 FUN_080079e8 ==== */

undefined4 FUN_080079e8(void)

{
  int iVar1;
  
  FUN_080091e8(3,0xb);
  FUN_0800782a();
  switchD_08009228::caseD_4a(3,10);
  FUN_0800782a();
  switchD_08009228::caseD_4a(3,0xb);
  FUN_0800782a();
  iVar1 = FUN_080091fc(3,10);
  if (iVar1 == 0) {
    FUN_080091e8(3,0xb);
    return 1;
  }
  FUN_080091e8(3,0xb);
  return 0;
}



/* ==== 08007a32 FUN_08007a32 ==== */

undefined4 FUN_08007a32(uint param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_08007966();
  if (iVar1 != 0) {
    FUN_08007918(0xa0);
    iVar1 = FUN_080079e8();
    if (iVar1 != 0) {
      FUN_08007918(param_1 >> 8);
      FUN_080079e8();
      FUN_08007918(param_1 & 0xff);
      FUN_080079e8();
      FUN_08007918(param_2);
      FUN_080079e8();
      FUN_080079b4();
      return 1;
    }
  }
  FUN_080079b4();
  return 0;
}



/* ==== 08007a7c FUN_08007a7c ==== */

void FUN_08007a7c(int param_1)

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



/* ==== 08007aa8 FUN_08007aa8 ==== */

void FUN_08007aa8(int param_1)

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



/* ==== 08007ad4 FUN_08007ad4 ==== */

void FUN_08007ad4(int param_1)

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



/* ==== 08007b00 FUN_08007b00 ==== */

void FUN_08007b00(int param_1)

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



/* ==== 08007b2c FUN_08007b2c ==== */

void FUN_08007b2c(int param_1)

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



/* ==== 08007b58 FUN_08007b58 ==== */

void FUN_08007b58(int param_1)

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



/* ==== 08007b84 FUN_08007b84 ==== */

void FUN_08007b84(int param_1)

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



/* ==== 08007bb0 FUN_08007bb0 ==== */

void FUN_08007bb0(int param_1)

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



/* ==== 08007bdc FUN_08007bdc ==== */

void FUN_08007bdc(int param_1)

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



/* ==== 08007c08 FUN_08007c08 ==== */

void FUN_08007c08(int param_1)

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



/* ==== 08007c34 FUN_08007c34 ==== */

void FUN_08007c34(int param_1)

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



/* ==== 08007c60 FUN_08007c60 ==== */

void FUN_08007c60(int param_1)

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



/* ==== 08007c8c FUN_08007c8c ==== */

void FUN_08007c8c(int param_1)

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



/* ==== 08007cb8 FUN_08007cb8 ==== */

void FUN_08007cb8(int param_1)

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



/* ==== 08007ce4 FUN_08007ce4 ==== */

void FUN_08007ce4(int param_1)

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



/* ==== 08007d10 FUN_08007d10 ==== */

void FUN_08007d10(int param_1)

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



/* ==== 08007d3c FUN_08007d3c ==== */

void FUN_08007d3c(int param_1)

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



/* ==== 08007d68 FUN_08007d68 ==== */

undefined1 FUN_08007d68(int param_1)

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



/* ==== 08007d94 FUN_08007d94 ==== */

undefined1 FUN_08007d94(int param_1)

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



/* ==== 08007dc0 FUN_08007dc0 ==== */

undefined1 FUN_08007dc0(int param_1)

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



/* ==== 08007dec FUN_08007dec ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007dec(uint param_1,uint param_2)

{
  byte bVar1;
  uint uVar2;
  
  uVar2 = param_2 & 1;
  if ((param_1 & 1) != 0) {
    DAT_400409e0 = 5;
    _DAT_40040014 = _DAT_40040014 | 0x20;
    _DAT_40040054 = _DAT_40040054 & 0xffdf;
    FUN_08007c34(1);
    FUN_08007aa8(1);
    DAT_40045b39 = DAT_40045b39 & 0xfe | (byte)uVar2;
    DAT_40045b38 = DAT_40045b38 & 0xfe | (byte)((param_2 & 3) >> 1);
  }
  param_2 = param_2 & 2;
  if ((int)(param_1 * 0x40000000) < 0) {
    DAT_400409e1 = 6;
    _DAT_40040014 = _DAT_40040014 | 0x400;
    _DAT_40040054 = _DAT_40040054 & 0xfbff;
    FUN_08007c34(2);
    FUN_08007aa8(2);
    DAT_40045b39 = DAT_40045b39 & 0xfd | (byte)(uVar2 << 1);
    DAT_40045b38 = DAT_40045b38 & 0xfd | (byte)param_2;
  }
  if ((int)(param_1 << 0x1d) < 0) {
    DAT_400409e2 = 3;
    _DAT_40040010 = _DAT_40040010 | 8;
    _DAT_40040050 = _DAT_40040050 & 0xfff7;
    FUN_08007c34(3);
    FUN_08007aa8(3);
    DAT_40045b39 = DAT_40045b39 & 0xfb | (byte)(uVar2 << 2);
    DAT_40045b38 = DAT_40045b38 & 0xfb | (byte)(param_2 << 1);
  }
  if ((int)(param_1 << 0x1c) < 0) {
    DAT_400409e3 = 0;
    _DAT_40040010 = _DAT_40040010 | 0x10;
    _DAT_40040050 = _DAT_40040050 & 0xffef;
    FUN_08007c34(4);
    FUN_08007aa8(4);
    DAT_40045b39 = DAT_40045b39 & 0xf7 | (byte)(uVar2 << 3);
    DAT_40045b38 = DAT_40045b38 & 0xf7 | (byte)(param_2 << 2);
  }
  if ((int)(param_1 << 0x1b) < 0) {
    DAT_400409e4 = 1;
    _DAT_40040016 = _DAT_40040016 | 2;
    _DAT_40040056 = _DAT_40040056 & 0xfffd;
    FUN_08007c34(0x21);
    FUN_08007aa8(0x21);
    DAT_40045b39 = DAT_40045b39 & 0xef | (byte)(uVar2 << 4);
    DAT_40045b38 = DAT_40045b38 & 0xef | (byte)(param_2 << 3);
  }
  if ((int)(param_1 << 0x1a) < 0) {
    DAT_400409e5 = 4;
    _DAT_40040016 = _DAT_40040016 | 0x100;
    _DAT_40040056 = _DAT_40040056 & 0xfeff;
    FUN_08007c34(0x22);
    FUN_08007aa8(0x22);
    DAT_40045b39 = DAT_40045b39 & 0xdf | (byte)(uVar2 << 5);
    DAT_40045b38 = DAT_40045b38 & 0xdf | (byte)(param_2 << 4);
  }
  if ((int)(param_1 << 0x19) < 0) {
    DAT_400409e6 = 3;
    _DAT_4004001e = _DAT_4004001e | 4;
    _DAT_4004004e = _DAT_4004004e & 0xfffb;
    FUN_08007c34(0x23);
    FUN_08007aa8(0x23);
    DAT_40045b39 = DAT_40045b39 & 0xbf | (byte)(uVar2 << 6);
    DAT_40045b38 = DAT_40045b38 & 0xbf | (byte)(param_2 << 5);
  }
  if ((int)(param_1 << 0x18) < 0) {
    DAT_400409e7 = 2;
    _DAT_40040012 = _DAT_40040012 | 0x20;
    _DAT_40040052 = _DAT_40040052 & 0xffdf;
    FUN_08007c34(0x24);
    FUN_08007aa8(0x24);
    DAT_40045b39 = DAT_40045b39 & 0x7f | (byte)(uVar2 << 7);
    DAT_40045b38 = DAT_40045b38 & 0x7f | (byte)(param_2 << 6);
  }
  for (bVar1 = 0; bVar1 < 2; bVar1 = bVar1 + 1) {
  }
  return;
}



/* ==== 08008064 FUN_08008064 ==== */

void FUN_08008064(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_08007aa8(1);
    FUN_08007cb8(1);
  }
  if ((int)(param_1 << 0x1e) < 0) {
    FUN_08007aa8(2);
    FUN_08007cb8(2);
  }
  if ((int)(param_1 << 0x1d) < 0) {
    FUN_08007aa8(3);
    FUN_08007cb8(3);
  }
  if ((int)(param_1 << 0x1c) < 0) {
    FUN_08007aa8(4);
    FUN_08007cb8(4);
  }
  if ((int)(param_1 << 0x1b) < 0) {
    FUN_08007aa8(0x21);
    FUN_08007cb8(0x21);
  }
  if ((int)(param_1 << 0x1a) < 0) {
    FUN_08007aa8(0x22);
    FUN_08007cb8(0x22);
  }
  if ((int)(param_1 << 0x19) < 0) {
    FUN_08007aa8(0x23);
    FUN_08007cb8(0x23);
  }
  if ((int)(param_1 << 0x18) < 0) {
    FUN_08007aa8(0x24);
    FUN_08007cb8(0x24);
  }
  return;
}



/* ==== 080080ea FUN_080080ea ==== */

void FUN_080080ea(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_08007c34(1);
    FUN_08007aa8(1);
  }
  if ((int)(param_1 << 0x1e) < 0) {
    FUN_08007c34(2);
    FUN_08007aa8(2);
  }
  if ((int)(param_1 << 0x1d) < 0) {
    FUN_08007c34(3);
    FUN_08007aa8(3);
  }
  if ((int)(param_1 << 0x1c) < 0) {
    FUN_08007c34(4);
    FUN_08007aa8(4);
  }
  if ((int)(param_1 << 0x1b) < 0) {
    FUN_08007c34(0x21);
    FUN_08007aa8(0x21);
  }
  if ((int)(param_1 << 0x1a) < 0) {
    FUN_08007c34(1);
    FUN_08007aa8(0x22);
  }
  if ((int)(param_1 << 0x19) < 0) {
    FUN_08007c34(0x23);
    FUN_08007aa8(0x23);
  }
  if ((int)(param_1 << 0x18) < 0) {
    FUN_08007c34(0x24);
    FUN_08007aa8(0x24);
  }
  return;
}



/* ==== 08008170 vec18_08008170 ==== */

void vec18_08008170(void)

{
  FUN_08007bdc(0x12);
  if (0 < DAT_20000034) {
    DAT_20000034 = DAT_20000034 + -1;
  }
  DAT_20000120 = DAT_20000120 + 1;
  if (0x13 < DAT_20000120) {
    DAT_20000120 = 0;
    FUN_0800c7a4();
  }
  return;
}



/* ==== 080081a4 vec19_080081a4 ==== */

void vec19_080081a4(void)

{
  FUN_08007bdc(0x13);
  DAT_20000114 = DAT_20000114 + 1;
  DAT_20000164 = DAT_20000164 + 1;
  return;
}



/* ==== 080081c8 vec20_080081c8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec20_080081c8(void)

{
  FUN_08007bdc(0x14);
  DAT_20000118 = DAT_20000118 + 1;
  if ((_DAT_40041da4 & 1) == 0) {
    DAT_2000010c = _DAT_40041f64 + 1;
  }
  else {
    DAT_2000010c = _DAT_40041f64 + 0x10001;
  }
  return;
}



/* ==== 08008200 vec21_08008200 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec21_08008200(void)

{
  FUN_08007bdc(0x15);
  DAT_2000011c = DAT_2000011c + 1;
  if ((_DAT_40041da6 & 1) == 0) {
    DAT_20000110 = _DAT_40041f66 + 1;
  }
  else {
    DAT_20000110 = _DAT_40041f66 + 0x10001;
  }
  return;
}



/* ==== 08008238 FUN_08008238 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008238(int param_1,undefined2 param_2)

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
  FUN_08007c60(0x37);
  FUN_08007b00(0x37);
  _DAT_40044f50 = param_2;
  return;
}



/* ==== 080082b0 FUN_080082b0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080082b0(void)

{
  FUN_08007b00(0x37);
  FUN_08010abc(0x37);
  FUN_08007ce4(0x37);
  _DAT_40044f50 = _DAT_40044f50 | 0x8000;
  do {
  } while (-1 < (int)((uint)_DAT_40044f50 << 0x10));
  return;
}



/* ==== 080082dc FUN_080082dc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080082dc(void)

{
  FUN_08007c60(0x37);
  FUN_08007b00(0x37);
  FUN_08010abc(0x37);
  _DAT_40044f50 = _DAT_40044f50 & 0x7fff;
  return;
}



/* ==== 08008300 FUN_08008300 ==== */

void FUN_08008300(void)

{
  uint uVar1;
  
  FUN_08009214(3,9,4);
  switchD_08009228::caseD_4a(3,9);
  FUN_08008578();
  FUN_08006e88(500);
  uVar1 = FUN_08004d3c();
  if ((uVar1 & 0x1f) >> 3 != 3) {
    FUN_08004d92();
    FUN_08006e88(10);
  }
  return;
}



/* ==== 08008338 FUN_08008338 ==== */

undefined4 FUN_08008338(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  do {
    iVar2 = iVar1 + 1;
    (&DAT_20007048)[iVar1] = (&DAT_08014774)[iVar1 * 5];
    iVar1 = iVar2;
  } while (iVar2 < 9);
  return 1;
}



/* ==== 08008360 FUN_08008360 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008360(void)

{
  FUN_08009214(0,0,4);
  FUN_08009214(0,1,4);
  FUN_08009214(0,2,4);
  _DAT_40040000 = _DAT_40040000 | 7;
  return;
}



/* ==== 080083a0 FUN_080083a0 ==== */

void FUN_080083a0(void)

{
  undefined2 uVar1;
  uint uVar2;
  
  if (DAT_200003af - 0x41 < 0x16) {
    uVar2 = 0;
    do {
      if ((uint)(byte)(&DAT_0801489e)[uVar2 * 4] == (uint)DAT_200003af) {
        DAT_200001d8 = ((byte)s_222408____200003b1[0] - 0x30) * *(short *)(&DAT_0801489c + uVar2 * 4);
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
  FUN_08007408(8,uVar1);
  FUN_08007408(0xc,DAT_200001d8);
  return;
}



/* ==== 08008414 FUN_08008414 ==== */

void FUN_08008414(void)

{
  DAT_2000682c = 0;
  DAT_20006830 = 0;
  DAT_20006834 = 0;
  DAT_20006836 = 0;
  DAT_20006840 = &DAT_20000368;
  DAT_20006844 = 0;
  DAT_2000683a = 0;
  DAT_20006838 = 0;
  DAT_2000683c = 0;
  DAT_2000683b = 0;
  return;
}



/* ==== 08008438 FUN_08008438 ==== */

void FUN_08008438(void)

{
  if (DAT_200003d4 == '\0') {
    DAT_200003d4 = '\x01';
    DAT_200003f8 = 0xff;
  }
  else {
    if (((((DAT_200002d5 & 0xea) != 0) || ((DAT_200002d6 & 0x7a) != 0)) || ((DAT_200002d9 & 0x50) != 0)) && ((int)((uint)DAT_200003f0 << 0x1e) < 0)) {
      DAT_200002d7 = DAT_200002d7 & 0xfb;
      FUN_080111c4(2);
      DAT_200003f8 = DAT_200003f8 & 0xfd | 0xfc;
    }
    if (((((DAT_200002d5 & 0x15) != 0) || ((DAT_200002d6 & 0xf5) != 0)) || ((int)((uint)DAT_200002d9 << 0x1b) < 0)) && ((DAT_200003f0 & 1) != 0)) {
      DAT_200002d7 = DAT_200002d7 & 0xfd;
      FUN_080111c4(1);
      DAT_200003f8 = DAT_200003f8 & 0xfe | 0xfc;
    }
    DAT_200003f8 = DAT_200003f8 | 0xfc;
  }
  DAT_200003f9 = 0;
  DAT_200003fa = 0;
  DAT_200003fb = 0xcc;
  DAT_200003fc = 0xfd;
  DAT_200003fd = 0xfc;
  DAT_200003fe = 0xfc;
  DAT_200003ff = 0;
  DAT_20000400 = 0x10;
  DAT_20000401 = 0xcc;
  DAT_20000402 = 0x8c;
  DAT_20000403 = 0xf;
  DAT_20000404 = 0x84;
  DAT_20000405 = 0;
  DAT_20000406 = 0x10;
  DAT_20000407 = 0;
  DAT_20000408 = 0x8c;
  DAT_20000409 = 0xf;
  DAT_2000040a = 0x84;
  DAT_2000040b = 0;
  DAT_2000040c = 0x10;
  DAT_2000040d = 0;
  DAT_2000040e = 0x8c;
  DAT_2000040f = 0xf;
  DAT_20000410 = 0xff;
  DAT_20000411 = 0x2f;
  DAT_20000413 = 0xf;
  DAT_20000414 = 0xff;
  DAT_20000415 = 0;
  DAT_20000416 = 0;
  DAT_20000417 = 0;
  DAT_20000418 = 0;
  DAT_20000419 = 0xf;
  DAT_2000041a = 0xff;
  DAT_2000041b = 0;
  DAT_2000041c = 0;
  DAT_2000041d = 0;
  DAT_2000041e = 0;
  DAT_2000041f = 0xf;
  DAT_20000420 = 0xff;
  DAT_20000421 = 0;
  DAT_20000422 = 0;
  DAT_20000423 = 0;
  DAT_20000424 = 0;
  DAT_20000425 = 0xf;
  DAT_20000426 = 0xff;
  DAT_20000427 = 0;
  return;
}



/* ==== 08008578 FUN_08008578 ==== */

void FUN_08008578(void)

{
  FUN_08009214(3,7,4);
  switchD_08009228::caseD_4a(3,7);
  FUN_08009214(3,8,4);
  switchD_08009228::caseD_4a(3,8);
  return;
}



/* ==== 080085a0 FUN_080085a0 ==== */

void FUN_080085a0(void)

{
  FUN_08009214(3,0xb,5);
  FUN_08009214(3,10,5);
  return;
}



/* ==== 080085b8 FUN_080085b8 ==== */

void FUN_080085b8(void)

{
  FUN_08009214(2,9,4);
  return;
}



/* ==== 080085c6 FUN_080085c6 ==== */

void FUN_080085c6(void)

{
  FUN_08009214(2,8,4);
  FUN_080091e8(2,8);
  return;
}



/* ==== 080085dc FUN_080085dc ==== */

void FUN_080085dc(void)

{
  FUN_08009214(2,7,0);
  return;
}



/* ==== 080085ea FUN_080085ea ==== */

void FUN_080085ea(uint param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  FUN_08010a30();
  FUN_08004da8(0x70);
  FUN_08009cc0();
  FUN_08004da8(param_1);
  FUN_08009cc0();
  FUN_08004da8(0);
  FUN_08009cc0();
  FUN_08004da8(0);
  FUN_08009cc0();
  FUN_0800bee0();
  FUN_08006e88(5);
  FUN_08010a30();
  FUN_08004da8(0x71);
  FUN_08009cc0();
  FUN_08004c18();
  FUN_0800a5bc();
  uVar1 = FUN_08004c18();
  FUN_0800a5bc();
  uVar2 = FUN_08004c18();
  FUN_0800a8ac();
  FUN_0800bee0();
  FUN_08006e88(10);
  FUN_08010a30();
  FUN_08004da8(0x70);
  FUN_08009cc0();
  FUN_08004da8(param_1 | 0xb0);
  FUN_08009cc0();
  FUN_08004da8(uVar1);
  FUN_08009cc0();
  FUN_08004da8(uVar2);
  FUN_08009cc0();
  FUN_0800bee0();
  return;
}



/* ==== 0800868c FUN_0800868c ==== */

void FUN_0800868c(void)

{
  if (DAT_20006c78 == '\x01') {
    if (0xfffa < DAT_20006c6c) {
      DAT_20006c68 = 0;
      DAT_20006c6c = 0;
      DAT_20006c6e = 0;
      DAT_20006c70 = 0;
    }
    DAT_20006c68 = DAT_20006c68 + 1;
    DAT_20006c6c = DAT_20006c6c + 1;
    DAT_20006c6e = DAT_20006c6e + 1;
    DAT_20006c70 = DAT_20006c70 + 1;
  }
  return;
}



/* ==== 080086c8 FUN_080086c8 ==== */

undefined1 FUN_080086c8(void)

{
  undefined1 uVar1;
  
  if ((DAT_20006c78 == '\x01') && (10 < DAT_20006c68)) {
    DAT_20006c68 = 0;
    FUN_080076d8();
    uVar1 = FUN_080086f0();
    return uVar1;
  }
  return 0xff;
}



/* ==== 080086f0 FUN_080086f0 ==== */

undefined4 FUN_080086f0(void)

{
  if (DAT_20006c72 == '\x01') {
    DAT_20006c72 = 0;
    DAT_20006c78 = 0;
    return 0;
  }
  if (DAT_20006c73 == '\x01') {
    DAT_20006c73 = 0;
    DAT_20006c78 = 0;
    return 1;
  }
  if (DAT_20006c74 == '\x01') {
    DAT_20006c74 = 0;
    DAT_20006c78 = 0;
    return 2;
  }
  return 0xffffffff;
}



/* ==== 08008728 FUN_08008728 ==== */

void FUN_08008728(void)

{
  return;
}



/* ==== 0800872c FUN_0800872c ==== */

void FUN_0800872c(void)

{
  DAT_20006c68 = 0;
  DAT_20006c6c = 0;
  DAT_20006c6e = 0;
  DAT_20006c70 = 0;
  DAT_20006c72 = 0;
  DAT_20006c73 = 0;
  DAT_20006c74 = 0;
  DAT_20006c75 = 0;
  DAT_20006c76 = 0;
  DAT_20006c77 = 0;
  DAT_20006c78 = 0;
  return;
}



/* ==== 08008844 FUN_08008844 ==== */

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x08008852) */
/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x08008852) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008844(byte *param_1)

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
  undefined8 in_d0;
  undefined8 in_d4;
  undefined8 in_d7;
  undefined8 unaff_d11;
  undefined8 in_d23;
  undefined8 in_d24;
  
  pbVar8 = &DAT_00000100;
  bVar11 = false;
  pbVar5 = (byte *)0x0;
  pbVar4 = &DAT_40040000;
  puVar7 = &DAT_2000024c;
  bVar9 = (int)param_1 < 0;
  bVar10 = param_1 == (byte *)0x0;
  if (param_1 < (byte *)0x7) {
    bVar2 = param_1[0x8008857];
  }
  else {
    bVar2 = 0x12;
  }
  pbVar6 = (byte *)((uint)bVar2 * 2);
  switch(bVar2) {
  case 0:
  case 1:
switchD_08008852_caseD_2:
switchD_08008852_caseD_3:
    pbVar5 = (byte *)0x12;
switchD_08008852_caseD_4:
switchD_08008852_caseD_5:
    pbVar6 = (byte *)(uint)DAT_2000024f;
switchD_08008852_caseD_6:
    bVar11 = (byte *)0xc7 < pbVar6;
    bVar10 = pbVar6 == (byte *)0xc8;
switchD_08008852_caseD_7:
    if (bVar11 && !bVar10) {
switchD_08008852_caseD_8:
      DAT_2000024f = (byte)pbVar5;
    }
switchD_08008852_caseD_9:
    pbVar6 = (byte *)(uint)DAT_2000024f;
switchD_08008852_caseD_a:
    pbVar6 = pbVar6 + 1;
switchD_08008852_caseD_b:
    pbVar6 = (byte *)((uint)pbVar6 & 0xff);
switchD_08008852_caseD_c:
    DAT_2000024f = (byte)pbVar6;
switchD_08008852_caseD_d:
    bVar11 = (byte *)0x13 < pbVar6;
    bVar10 = pbVar6 == &BusFault;
switchD_08008852_caseD_e:
    if (bVar11 && !bVar10) {
switchD_08008852_caseD_22:
      pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_08008852_caseD_23:
      pbVar6 = (byte *)((uint)pbVar6 & 0xfffffeff);
switchD_08008852_caseD_24:
    }
    else {
switchD_08008852_caseD_f:
      pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_08008852_caseD_10:
      pbVar6 = (byte *)((uint)pbVar6 | 0x100);
    }
switchD_08008852_caseD_11:
    _DAT_40040004 = (ushort)pbVar6;
switchD_08008852_caseD_12:
    pbVar6 = (byte *)(uint)DAT_20000250;
switchD_08008852_caseD_13:
    bVar10 = pbVar6 == param_1;
switchD_08008852_caseD_14:
    if (!bVar10) {
switchD_08008852_caseD_15:
      DAT_20000250 = (byte)param_1;
switchD_08008852_caseD_16:
      DAT_20000258 = pbVar5;
    }
switchD_08008852_caseD_17:
    pbVar6 = (byte *)(uint)DAT_2000024c;
switchD_08008852_caseD_18:
    param_1 = (byte *)0x1;
switchD_08008852_caseD_19:
    param_1 = (byte *)((int)param_1 << 9);
switchD_08008852_caseD_1a:
    DAT_2000024d = SUB41(pbVar6,0);
switchD_08008852_caseD_1b:
    bVar11 = pbVar6 != (byte *)0x0;
    bVar10 = pbVar6 == (byte *)0x1;
switchD_08008852_caseD_1c:
    if (!bVar11 || bVar10) {
switchD_08008852_caseD_1f:
      pbVar5 = (byte *)(uint)_DAT_40040004;
switchD_08008852_caseD_20:
      pbVar5 = (byte *)((uint)pbVar5 & ~(uint)param_1);
switchD_08008852_caseD_21:
    }
    else {
switchD_08008852_caseD_1d:
      bVar11 = &Reset < pbVar6;
      bVar10 = pbVar6 == (byte *)0x5;
switchD_08008852_caseD_1e:
      if (bVar11 && !bVar10) goto switchD_08008852_caseD_1f;
switchD_08008852_caseD_25:
      pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_08008852_caseD_26:
      pbVar6 = (byte *)((uint)pbVar6 & 0xfffffeff);
switchD_08008852_caseD_27:
      _DAT_40040004 = (ushort)pbVar6;
switchD_08008852_caseD_28:
      pbVar8 = &DAT_2000024c;
switchD_08008852_caseD_29:
      pbVar6 = (byte *)(uint)DAT_20000251;
switchD_08008852_caseD_2a:
      unaff_r7 = (uint)*pbVar8;
switchD_08008852_caseD_2b:
      unaff_r7 = unaff_r7 - 2;
switchD_08008852_caseD_2c:
      bVar10 = pbVar6 == (byte *)0x0;
switchD_08008852_caseD_2d:
      if (!bVar10) {
switchD_08008852_caseD_2e:
        pbVar8 = (byte *)0x4b;
switchD_08008852_caseD_2f:
        pbVar8 = (byte *)((int)pbVar8 << 3);
switchD_08008852_caseD_30:
        unaff_r6 = (undefined1 *)0x64;
switchD_08008852_caseD_31:
        bVar10 = pbVar6 == (byte *)0x1;
switchD_08008852_caseD_32:
        if (bVar10) {
switchD_08008852_caseD_59:
          bVar11 = 2 < unaff_r7;
          bVar10 = unaff_r7 == 3;
switchD_08008852_caseD_5a:
          if (!bVar11 || bVar10) {
switchD_08008852_caseD_5b:
            pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_08008852_caseD_5c:
            pbVar6 = (byte *)((uint)pbVar6 | (uint)param_1);
switchD_08008852_caseD_5d:
            _DAT_40040004 = (ushort)pbVar6;
          }
switchD_08008852_caseD_5e:
          pbVar6 = (byte *)(uint)DAT_20000250;
switchD_08008852_caseD_5f:
          bVar10 = pbVar6 == (byte *)0x2;
switchD_08008852_caseD_60:
          if (bVar10) {
switchD_08008852_caseD_6b:
            DAT_20000254 = (ushort)pbVar8;
switchD_08008852_caseD_6c:
          }
          else {
switchD_08008852_caseD_61:
            bVar10 = pbVar6 == (byte *)0x3;
switchD_08008852_caseD_62:
            if (bVar10) goto switchD_08008852_caseD_6b;
switchD_08008852_caseD_63:
            DAT_20000254 = (ushort)unaff_r6;
          }
switchD_08008852_caseD_64:
          pbVar8 = (byte *)(uint)DAT_20000254;
switchD_08008852_caseD_65:
          pbVar6 = DAT_20000258;
switchD_08008852_caseD_66:
          bVar11 = pbVar8 <= pbVar6;
switchD_08008852_caseD_67:
          if (!bVar11) {
            return;
          }
switchD_08008852_caseD_68:
          pbVar6 = (byte *)0x2;
switchD_08008852_caseD_69:
          DAT_20000251 = (byte)pbVar6;
switchD_08008852_caseD_6a:
        }
        else {
switchD_08008852_caseD_33:
          bVar10 = pbVar6 == (byte *)0x2;
switchD_08008852_caseD_34:
          if (bVar10) {
switchD_08008852_caseD_6f:
            pbVar8 = (byte *)0xff;
switchD_08008852_caseD_70:
            pbVar6 = DAT_20000258;
switchD_08008852_caseD_71:
            pbVar8 = pbVar8 + 0x2d;
switchD_08008852_caseD_72:
            bVar11 = pbVar8 <= pbVar6;
switchD_08008852_caseD_73:
            if (!bVar11) {
              return;
            }
switchD_08008852_caseD_74:
            pbVar6 = (byte *)0x3;
            goto switchD_08008852_caseD_75;
          }
switchD_08008852_caseD_35:
          bVar10 = pbVar6 == (byte *)0x3;
switchD_08008852_caseD_36:
          if (!bVar10) {
            return;
          }
switchD_08008852_caseD_37:
          bVar11 = 2 < unaff_r7;
          bVar10 = unaff_r7 == 3;
switchD_08008852_caseD_38:
          if (!bVar11 || bVar10) {
switchD_08008852_caseD_39:
            pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_08008852_caseD_3a:
            pbVar6 = (byte *)((uint)pbVar6 | (uint)param_1);
switchD_08008852_caseD_3b:
            _DAT_40040004 = (ushort)pbVar6;
          }
switchD_08008852_caseD_3c:
          pbVar6 = (byte *)(uint)DAT_20000250;
switchD_08008852_caseD_3d:
          bVar10 = pbVar6 == (byte *)0x2;
switchD_08008852_caseD_3e:
          if (bVar10) {
switchD_08008852_caseD_7c:
            DAT_20000254 = (ushort)pbVar8;
switchD_08008852_caseD_7d:
          }
          else {
switchD_08008852_caseD_3f:
            bVar10 = pbVar6 == (byte *)0x3;
switchD_08008852_caseD_40:
            if (!bVar10) {
switchD_08008852_caseD_41:
              bVar10 = pbVar6 == &Reset;
switchD_08008852_caseD_42:
              if (bVar10) goto switchD_08008852_caseD_7c;
            }
switchD_08008852_caseD_43:
            DAT_20000254 = (ushort)unaff_r6;
          }
switchD_08008852_caseD_44:
          pbVar8 = (byte *)(uint)DAT_20000254;
switchD_08008852_caseD_45:
          pbVar6 = DAT_20000258;
switchD_08008852_caseD_46:
          bVar11 = pbVar8 <= pbVar6;
switchD_08008852_caseD_47:
          if (!bVar11) {
            return;
          }
switchD_08008852_caseD_48:
          DAT_20000251 = (byte)pbVar5;
        }
switchD_08008852_caseD_49:
        DAT_20000258 = pbVar5;
switchD_08008852_caseD_4a:
        bVar11 = 2 < unaff_r7;
        bVar10 = unaff_r7 == 3;
switchD_08008852_caseD_4b:
        if (bVar11 && !bVar10) {
switchD_08008852_caseD_4c:
          return;
        }
        goto switchD_08008852_caseD_1f;
      }
switchD_08008852_caseD_4d:
      bVar11 = 2 < unaff_r7;
      bVar10 = unaff_r7 == 3;
switchD_08008852_caseD_4e:
      if (!bVar11 || bVar10) {
switchD_08008852_caseD_4f:
        pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_08008852_caseD_50:
        pbVar6 = (byte *)((uint)pbVar6 & ~(uint)param_1);
switchD_08008852_caseD_51:
        _DAT_40040004 = (ushort)pbVar6;
      }
switchD_08008852_caseD_52:
      pbVar8 = (byte *)0x7d;
switchD_08008852_caseD_53:
      pbVar6 = DAT_20000258;
switchD_08008852_caseD_54:
      pbVar8 = (byte *)((int)pbVar8 << 3);
switchD_08008852_caseD_55:
      bVar11 = pbVar8 <= pbVar6;
switchD_08008852_caseD_56:
      if (!bVar11) {
        return;
      }
switchD_08008852_caseD_57:
      pbVar6 = (byte *)0x1;
switchD_08008852_caseD_58:
switchD_08008852_caseD_75:
      DAT_20000251 = (byte)pbVar6;
switchD_08008852_caseD_76:
      DAT_20000258 = pbVar5;
switchD_08008852_caseD_77:
      bVar11 = 2 < unaff_r7;
      bVar10 = unaff_r7 == 3;
switchD_08008852_caseD_78:
      if (bVar11 && !bVar10) {
        return;
      }
switchD_08008852_caseD_79:
      pbVar5 = (byte *)(uint)_DAT_40040004;
switchD_08008852_caseD_7a:
      pbVar5 = (byte *)((uint)pbVar5 | (uint)param_1);
switchD_08008852_caseD_7b:
    }
switchD_08008852_caseD_6d:
    _DAT_40040004 = (ushort)pbVar5;
switchD_08008852_caseD_6e:
    return;
  case 2:
    goto switchD_08008852_caseD_2;
  case 3:
    goto switchD_08008852_caseD_3;
  case 4:
    goto switchD_08008852_caseD_4;
  case 5:
    goto switchD_08008852_caseD_5;
  case 6:
    goto switchD_08008852_caseD_6;
  case 7:
    goto switchD_08008852_caseD_7;
  case 8:
    goto switchD_08008852_caseD_8;
  case 9:
    goto switchD_08008852_caseD_9;
  case 10:
    goto switchD_08008852_caseD_a;
  case 0xb:
    goto switchD_08008852_caseD_b;
  case 0xc:
    goto switchD_08008852_caseD_c;
  case 0xd:
    goto switchD_08008852_caseD_d;
  case 0xe:
    goto switchD_08008852_caseD_e;
  case 0xf:
    goto switchD_08008852_caseD_f;
  case 0x10:
    goto switchD_08008852_caseD_10;
  case 0x11:
    goto switchD_08008852_caseD_11;
  case 0x12:
    goto switchD_08008852_caseD_12;
  case 0x13:
    goto switchD_08008852_caseD_13;
  case 0x14:
    goto switchD_08008852_caseD_14;
  case 0x15:
    goto switchD_08008852_caseD_15;
  case 0x16:
    goto switchD_08008852_caseD_16;
  case 0x17:
    goto switchD_08008852_caseD_17;
  case 0x18:
    goto switchD_08008852_caseD_18;
  case 0x19:
    goto switchD_08008852_caseD_19;
  case 0x1a:
    goto switchD_08008852_caseD_1a;
  case 0x1b:
    goto switchD_08008852_caseD_1b;
  case 0x1c:
    goto switchD_08008852_caseD_1c;
  case 0x1d:
    goto switchD_08008852_caseD_1d;
  case 0x1e:
    goto switchD_08008852_caseD_1e;
  case 0x1f:
    goto switchD_08008852_caseD_1f;
  case 0x20:
    goto switchD_08008852_caseD_20;
  case 0x21:
    goto switchD_08008852_caseD_21;
  case 0x22:
    goto switchD_08008852_caseD_22;
  case 0x23:
    goto switchD_08008852_caseD_23;
  case 0x24:
    goto switchD_08008852_caseD_24;
  case 0x25:
    goto switchD_08008852_caseD_25;
  case 0x26:
    goto switchD_08008852_caseD_26;
  case 0x27:
    goto switchD_08008852_caseD_27;
  case 0x28:
    goto switchD_08008852_caseD_28;
  case 0x29:
    goto switchD_08008852_caseD_29;
  case 0x2a:
    goto switchD_08008852_caseD_2a;
  case 0x2b:
    goto switchD_08008852_caseD_2b;
  case 0x2c:
    goto switchD_08008852_caseD_2c;
  case 0x2d:
    goto switchD_08008852_caseD_2d;
  case 0x2e:
    goto switchD_08008852_caseD_2e;
  case 0x2f:
    goto switchD_08008852_caseD_2f;
  case 0x30:
    goto switchD_08008852_caseD_30;
  case 0x31:
    goto switchD_08008852_caseD_31;
  case 0x32:
    goto switchD_08008852_caseD_32;
  case 0x33:
    goto switchD_08008852_caseD_33;
  case 0x34:
    goto switchD_08008852_caseD_34;
  case 0x35:
    goto switchD_08008852_caseD_35;
  case 0x36:
    goto switchD_08008852_caseD_36;
  case 0x37:
    goto switchD_08008852_caseD_37;
  case 0x38:
    goto switchD_08008852_caseD_38;
  case 0x39:
    goto switchD_08008852_caseD_39;
  case 0x3a:
    goto switchD_08008852_caseD_3a;
  case 0x3b:
    goto switchD_08008852_caseD_3b;
  case 0x3c:
    goto switchD_08008852_caseD_3c;
  case 0x3d:
    goto switchD_08008852_caseD_3d;
  case 0x3e:
    goto switchD_08008852_caseD_3e;
  case 0x3f:
    goto switchD_08008852_caseD_3f;
  case 0x40:
    goto switchD_08008852_caseD_40;
  case 0x41:
    goto switchD_08008852_caseD_41;
  case 0x42:
    goto switchD_08008852_caseD_42;
  case 0x43:
    goto switchD_08008852_caseD_43;
  case 0x44:
    goto switchD_08008852_caseD_44;
  case 0x45:
    goto switchD_08008852_caseD_45;
  case 0x46:
    goto switchD_08008852_caseD_46;
  case 0x47:
    goto switchD_08008852_caseD_47;
  case 0x48:
    goto switchD_08008852_caseD_48;
  case 0x49:
    goto switchD_08008852_caseD_49;
  case 0x4a:
    goto switchD_08008852_caseD_4a;
  case 0x4b:
    goto switchD_08008852_caseD_4b;
  case 0x4c:
    goto switchD_08008852_caseD_4c;
  case 0x4d:
    goto switchD_08008852_caseD_4d;
  case 0x4e:
    goto switchD_08008852_caseD_4e;
  case 0x4f:
    goto switchD_08008852_caseD_4f;
  case 0x50:
    goto switchD_08008852_caseD_50;
  case 0x51:
    goto switchD_08008852_caseD_51;
  case 0x52:
    goto switchD_08008852_caseD_52;
  case 0x53:
    goto switchD_08008852_caseD_53;
  case 0x54:
    goto switchD_08008852_caseD_54;
  case 0x55:
    goto switchD_08008852_caseD_55;
  case 0x56:
    goto switchD_08008852_caseD_56;
  case 0x57:
    goto switchD_08008852_caseD_57;
  case 0x58:
    goto switchD_08008852_caseD_58;
  case 0x59:
    goto switchD_08008852_caseD_59;
  case 0x5a:
    goto switchD_08008852_caseD_5a;
  case 0x5b:
    goto switchD_08008852_caseD_5b;
  case 0x5c:
    goto switchD_08008852_caseD_5c;
  case 0x5d:
    goto switchD_08008852_caseD_5d;
  case 0x5e:
    goto switchD_08008852_caseD_5e;
  case 0x5f:
    goto switchD_08008852_caseD_5f;
  case 0x60:
    goto switchD_08008852_caseD_60;
  case 0x61:
    goto switchD_08008852_caseD_61;
  case 0x62:
    goto switchD_08008852_caseD_62;
  case 99:
    goto switchD_08008852_caseD_63;
  case 100:
    goto switchD_08008852_caseD_64;
  case 0x65:
    goto switchD_08008852_caseD_65;
  case 0x66:
    goto switchD_08008852_caseD_66;
  case 0x67:
    goto switchD_08008852_caseD_67;
  case 0x68:
    goto switchD_08008852_caseD_68;
  case 0x69:
    goto switchD_08008852_caseD_69;
  case 0x6a:
    goto switchD_08008852_caseD_6a;
  case 0x6b:
    goto switchD_08008852_caseD_6b;
  case 0x6c:
    goto switchD_08008852_caseD_6c;
  case 0x6d:
    goto switchD_08008852_caseD_6d;
  case 0x6e:
    goto switchD_08008852_caseD_6e;
  case 0x6f:
    goto switchD_08008852_caseD_6f;
  case 0x70:
    goto switchD_08008852_caseD_70;
  case 0x71:
    goto switchD_08008852_caseD_71;
  case 0x72:
    goto switchD_08008852_caseD_72;
  case 0x73:
    goto switchD_08008852_caseD_73;
  case 0x74:
    goto switchD_08008852_caseD_74;
  case 0x75:
    goto switchD_08008852_caseD_75;
  case 0x76:
    goto switchD_08008852_caseD_76;
  case 0x77:
    goto switchD_08008852_caseD_77;
  case 0x78:
    goto switchD_08008852_caseD_78;
  case 0x79:
    goto switchD_08008852_caseD_79;
  case 0x7a:
    goto switchD_08008852_caseD_7a;
  case 0x7b:
    goto switchD_08008852_caseD_7b;
  case 0x7c:
    goto switchD_08008852_caseD_7c;
  case 0x7d:
    goto switchD_08008852_caseD_7d;
  case 0x7e:
  case 0x7f:
switchD_08008852_caseD_80:
switchD_08008852_caseD_81:
switchD_08008852_caseD_82:
switchD_08008852_caseD_83:
switchD_08008852_caseD_84:
    pbVar4 = &DAT_200002d5;
switchD_08008852_caseD_85:
    pbVar6 = (byte *)(uint)*pbVar4;
switchD_08008852_caseD_86:
    pbVar5 = &DAT_200002d6;
switchD_08008852_caseD_87:
    param_1 = &DAT_2000024c;
switchD_08008852_caseD_88:
    bVar10 = pbVar6 == (byte *)0x0;
switchD_08008852_caseD_89:
    if (bVar10) {
switchD_08008852_caseD_8a:
      pbVar6 = (byte *)(uint)*pbVar5;
switchD_08008852_caseD_8b:
      bVar10 = pbVar6 == (byte *)0x0;
switchD_08008852_caseD_8c:
      if (!bVar10) goto switchD_08008852_caseD_8d;
switchD_08008852_caseD_9a:
      pbVar4 = &DAT_200002d9;
switchD_08008852_caseD_9b:
      pbVar4 = (byte *)(uint)*pbVar4;
switchD_08008852_caseD_9c:
      bVar10 = pbVar4 == (byte *)0x0;
switchD_08008852_caseD_9d:
      if (bVar10) {
switchD_08008852_caseD_a0:
        pbVar4 = &DAT_200002d7;
switchD_08008852_caseD_a1:
        pbVar4 = (byte *)(uint)*pbVar4;
switchD_08008852_caseD_a2:
        bVar9 = (int)pbVar4 << 0x1a < 0;
switchD_08008852_caseD_a3:
        if (bVar9) {
switchD_08008852_caseD_a4:
          pbVar4 = (byte *)0x1;
switchD_08008852_caseD_a5:
        }
        else {
switchD_08008852_caseD_a6:
          pbVar4 = &DAT_200002da;
switchD_08008852_caseD_a7:
          pbVar4 = (byte *)(uint)*pbVar4;
switchD_08008852_caseD_a8:
          bVar10 = pbVar4 == (byte *)0x0;
switchD_08008852_caseD_a9:
          if (bVar10) {
switchD_08008852_caseD_aa:
            pbVar4 = &DAT_200002db;
switchD_08008852_caseD_ab:
            pbVar4 = (byte *)(uint)*pbVar4;
switchD_08008852_caseD_ac:
            bVar10 = pbVar4 == (byte *)0x0;
switchD_08008852_caseD_ad:
            if (bVar10) goto switchD_08008852_caseD_af;
          }
switchD_08008852_caseD_ae:
          pbVar4 = (byte *)0x2;
        }
      }
      else {
switchD_08008852_caseD_9e:
        pbVar4 = &Reset;
switchD_08008852_caseD_9f:
      }
switchD_08008852_caseD_af:
      *param_1 = (byte)pbVar4;
    }
    else {
switchD_08008852_caseD_8d:
      pbVar6 = (byte *)(uint)*pbVar4;
switchD_08008852_caseD_8e:
      bVar10 = (uint)pbVar6 >> 6 == 0;
switchD_08008852_caseD_8f:
      if (!bVar10) {
switchD_08008852_caseD_90:
        pbVar4 = (byte *)0x5;
switchD_08008852_caseD_91:
        goto switchD_08008852_caseD_af;
      }
switchD_08008852_caseD_92:
      pbVar4 = (byte *)(uint)*pbVar4;
switchD_08008852_caseD_93:
      bVar10 = ((uint)pbVar4 & 0x3f) == 0;
switchD_08008852_caseD_94:
      if (!bVar10) {
switchD_08008852_caseD_98:
        pbVar4 = (byte *)0x3;
switchD_08008852_caseD_99:
        goto switchD_08008852_caseD_af;
      }
switchD_08008852_caseD_95:
      pbVar4 = (byte *)(uint)*pbVar5;
switchD_08008852_caseD_96:
      bVar10 = ((uint)pbVar4 & 0x7f) == 0;
switchD_08008852_caseD_97:
      if (!bVar10) goto switchD_08008852_caseD_98;
    }
switchD_08008852_caseD_b0:
    param_1 = (byte *)(uint)*param_1;
switchD_08008852_caseD_b1:
    FUN_08008844(param_1);
switchD_08008852_caseD_b3:
    return;
  case 0x80:
    goto switchD_08008852_caseD_80;
  case 0x81:
    goto switchD_08008852_caseD_81;
  case 0x82:
    goto switchD_08008852_caseD_82;
  case 0x83:
    goto switchD_08008852_caseD_83;
  case 0x84:
    goto switchD_08008852_caseD_84;
  case 0x85:
    goto switchD_08008852_caseD_85;
  case 0x86:
    goto switchD_08008852_caseD_86;
  case 0x87:
    goto switchD_08008852_caseD_87;
  case 0x88:
    goto switchD_08008852_caseD_88;
  case 0x89:
    goto switchD_08008852_caseD_89;
  case 0x8a:
    goto switchD_08008852_caseD_8a;
  case 0x8b:
    goto switchD_08008852_caseD_8b;
  case 0x8c:
    goto switchD_08008852_caseD_8c;
  case 0x8d:
    goto switchD_08008852_caseD_8d;
  case 0x8e:
    goto switchD_08008852_caseD_8e;
  case 0x8f:
    goto switchD_08008852_caseD_8f;
  case 0x90:
    goto switchD_08008852_caseD_90;
  case 0x91:
    goto switchD_08008852_caseD_91;
  case 0x92:
    goto switchD_08008852_caseD_92;
  case 0x93:
    goto switchD_08008852_caseD_93;
  case 0x94:
    goto switchD_08008852_caseD_94;
  case 0x95:
    goto switchD_08008852_caseD_95;
  case 0x96:
    goto switchD_08008852_caseD_96;
  case 0x97:
    goto switchD_08008852_caseD_97;
  case 0x98:
    goto switchD_08008852_caseD_98;
  case 0x99:
    goto switchD_08008852_caseD_99;
  case 0x9a:
    goto switchD_08008852_caseD_9a;
  case 0x9b:
    goto switchD_08008852_caseD_9b;
  case 0x9c:
    goto switchD_08008852_caseD_9c;
  case 0x9d:
    goto switchD_08008852_caseD_9d;
  case 0x9e:
    goto switchD_08008852_caseD_9e;
  case 0x9f:
    goto switchD_08008852_caseD_9f;
  case 0xa0:
    goto switchD_08008852_caseD_a0;
  case 0xa1:
    goto switchD_08008852_caseD_a1;
  case 0xa2:
    goto switchD_08008852_caseD_a2;
  case 0xa3:
    goto switchD_08008852_caseD_a3;
  case 0xa4:
    goto switchD_08008852_caseD_a4;
  case 0xa5:
    goto switchD_08008852_caseD_a5;
  case 0xa6:
    goto switchD_08008852_caseD_a6;
  case 0xa7:
    goto switchD_08008852_caseD_a7;
  case 0xa8:
    goto switchD_08008852_caseD_a8;
  case 0xa9:
    goto switchD_08008852_caseD_a9;
  case 0xaa:
    goto switchD_08008852_caseD_aa;
  case 0xab:
    goto switchD_08008852_caseD_ab;
  case 0xac:
    goto switchD_08008852_caseD_ac;
  case 0xad:
    goto switchD_08008852_caseD_ad;
  case 0xae:
    goto switchD_08008852_caseD_ae;
  case 0xaf:
    goto switchD_08008852_caseD_af;
  case 0xb0:
    goto switchD_08008852_caseD_b0;
  case 0xb1:
    goto switchD_08008852_caseD_b1;
  case 0xb2:
    FloatVectorPairwiseAdd(in_d4,in_d0,2);
  case 0xb4:
switchD_08008852_caseD_b5:
switchD_08008852_caseD_b6:
switchD_08008852_caseD_b7:
switchD_08008852_caseD_b8:
switchD_08008852_caseD_b9:
switchD_08008852_caseD_ba:
switchD_08008852_caseD_bb:
switchD_08008852_caseD_bc:
switchD_08008852_caseD_bd:
switchD_08008852_caseD_be:
switchD_08008852_caseD_bf:
switchD_08008852_caseD_c0:
switchD_08008852_caseD_c1:
switchD_08008852_caseD_c2:
switchD_08008852_caseD_c3:
switchD_08008852_caseD_c4:
    param_1 = (byte *)0x0;
switchD_08008852_caseD_c5:
    param_1 = (byte *)((uint)param_1 >> 0x1c);
switchD_08008852_caseD_c6:
switchD_08008852_caseD_c7:
switchD_08008852_caseD_c8:
switchD_08008852_caseD_c9:
switchD_08008852_caseD_ca:
    param_1 = (byte *)~(uint)param_1;
switchD_08008852_caseD_cb:
    param_1 = param_1 + 1;
switchD_08008852_caseD_cc:
    pbVar4 = (byte *)0x0;
switchD_08008852_caseD_cd:
switchD_08008852_caseD_ce:
    param_1 = (byte *)((int)param_1 << 0xc);
switchD_08008852_caseD_cf:
    pbVar4 = (byte *)((uint)pbVar4 >> 0x14);
switchD_08008852_caseD_d0:
    param_1 = param_1 + (int)pbVar4;
switchD_08008852_caseD_d1:
    puVar7 = (undefined1 *)((uint)param_1 & 0xffff);
switchD_08008852_caseD_d2:
    param_1 = (byte *)((uint)puVar7 >> 8);
switchD_08008852_caseD_d3:
    pbVar4 = &DAT_200003a7;
switchD_08008852_caseD_d4:
    FUN_0800780a(param_1,pbVar4);
    pbVar6 = extraout_r3;
switchD_08008852_caseD_d6:
    pbVar8 = &DAT_200003a7;
    break;
  case 0xb3:
    goto switchD_08008852_caseD_b3;
  case 0xb5:
    goto switchD_08008852_caseD_b5;
  case 0xb6:
    goto switchD_08008852_caseD_b6;
  case 0xb7:
    goto switchD_08008852_caseD_b7;
  case 0xb8:
    goto switchD_08008852_caseD_b8;
  case 0xb9:
    goto switchD_08008852_caseD_b9;
  case 0xba:
    goto switchD_08008852_caseD_ba;
  case 0xbb:
    goto switchD_08008852_caseD_bb;
  case 0xbc:
    goto switchD_08008852_caseD_bc;
  case 0xbd:
    goto switchD_08008852_caseD_bd;
  case 0xbe:
    goto switchD_08008852_caseD_be;
  case 0xbf:
    goto switchD_08008852_caseD_bf;
  case 0xc0:
    goto switchD_08008852_caseD_c0;
  case 0xc1:
    goto switchD_08008852_caseD_c1;
  case 0xc2:
    goto switchD_08008852_caseD_c2;
  case 0xc3:
    goto switchD_08008852_caseD_c3;
  case 0xc4:
    goto switchD_08008852_caseD_c4;
  case 0xc5:
    goto switchD_08008852_caseD_c5;
  case 0xc6:
    goto switchD_08008852_caseD_c6;
  case 199:
    goto switchD_08008852_caseD_c7;
  case 200:
    goto switchD_08008852_caseD_c8;
  case 0xc9:
    goto switchD_08008852_caseD_c9;
  case 0xca:
    goto switchD_08008852_caseD_ca;
  case 0xcb:
    goto switchD_08008852_caseD_cb;
  case 0xcc:
    goto switchD_08008852_caseD_cc;
  case 0xcd:
    goto switchD_08008852_caseD_cd;
  case 0xce:
    goto switchD_08008852_caseD_ce;
  case 0xcf:
    goto switchD_08008852_caseD_cf;
  case 0xd0:
    goto switchD_08008852_caseD_d0;
  case 0xd1:
    goto switchD_08008852_caseD_d1;
  case 0xd2:
    goto switchD_08008852_caseD_d2;
  case 0xd3:
    goto switchD_08008852_caseD_d3;
  case 0xd4:
    goto switchD_08008852_caseD_d4;
  case 0xd5:
    FloatVectorPairwiseAdd(in_d4,in_d7,2);
    break;
  case 0xd6:
    goto switchD_08008852_caseD_d6;
  case 0xd8:
    goto switchD_08008852_caseD_d8;
  case 0xd9:
    goto switchD_08008852_caseD_d9;
  case 0xda:
    goto switchD_08008852_caseD_da;
  case 0xdb:
    goto switchD_08008852_caseD_db;
  case 0xdc:
    goto switchD_08008852_caseD_dc;
  case 0xdd:
    goto switchD_08008852_caseD_dd;
  case 0xde:
    VectorComplexMultiplyAccumulateByElement(in_d23,unaff_d11,in_d24,0x10e,4);
    goto switchD_08008852_caseD_e0;
  case 0xdf:
    goto switchD_08008852_caseD_df;
  case 0xe0:
    goto switchD_08008852_caseD_e0;
  case 0xe1:
    goto switchD_08008852_caseD_e1;
  case 0xe2:
    goto switchD_08008852_caseD_e2;
  case 0xe3:
    goto switchD_08008852_caseD_e3;
  case 0xe4:
  case 0xe5:
code_r0x08008a22:
switchD_08008852_caseD_e7:
switchD_08008852_caseD_e8:
    param_1 = &DAT_200003f0;
switchD_08008852_caseD_e9:
    unaff_r6 = &DAT_2000029c;
switchD_08008852_caseD_ea:
    param_1 = (byte *)(uint)*param_1;
switchD_08008852_caseD_eb:
    puVar7 = unaff_r6;
    unaff_r6 = puVar7;
switchD_08008852_caseD_ec:
    param_1 = (byte *)((int)param_1 << 0x1e);
switchD_08008852_caseD_ed:
switchD_08008852_caseD_ee:
    puVar7 = puVar7 + 0x20;
switchD_08008852_caseD_ef:
    bVar9 = (int)param_1 < 0;
switchD_08008852_caseD_f0:
    if (bVar9) {
switchD_08008852_caseD_f1:
      puVar7[0x12] = 0;
switchD_08008852_caseD_f2:
      unaff_r6[6] = 0;
switchD_08008852_caseD_f3:
LAB_08008a86:
      puVar7[0x1b] = puVar7[0x1b] & 0x7f;
      return;
    }
switchD_08008852_caseD_f4:
    pbVar4 = (byte *)0x7;
switchD_08008852_caseD_f5:
    param_1 = (byte *)0x2;
switchD_08008852_caseD_f6:
    param_1 = (byte *)FUN_080091fc(param_1,pbVar4);
switchD_08008852_caseD_f8:
    param_1 = (byte *)((int)param_1 << 0x18);
switchD_08008852_caseD_f9:
    pbVar4 = (byte *)0x1;
switchD_08008852_caseD_fa:
    bVar9 = (int)param_1 < 0;
switchD_08008852_caseD_fb:
    if (bVar9) {
      cVar1 = puVar7[0x11];
      puVar7[0x11] = cVar1 + 1U;
      if (4 < (byte)(cVar1 + 1U)) {
        puVar7[0x12] = 0;
        puVar7[0x11] = 0;
        unaff_r6[6] = (char)pbVar4;
        goto LAB_08008a86;
      }
    }
    else {
switchD_08008852_caseD_fc:
      puVar7[0x11] = 0;
switchD_08008852_caseD_fd:
      param_1 = (byte *)(uint)(byte)puVar7[0x12];
switchD_08008852_caseD_fe:
      bVar10 = param_1 == (byte *)0x0;
switchD_08008852_caseD_ff:
      if (bVar10) {
        puVar7[0x12] = (char)pbVar4;
        puVar7[0x1b] = puVar7[0x1b] | 0x80;
        uVar3 = FUN_0800b054(0x14,8,0);
        FUN_0800b0a4(0x18,uVar3);
      }
    }
    return;
  case 0xe6:
    goto code_r0x08008a22;
  case 0xe7:
    goto switchD_08008852_caseD_e7;
  case 0xe8:
    goto switchD_08008852_caseD_e8;
  case 0xe9:
    goto switchD_08008852_caseD_e9;
  case 0xea:
    goto switchD_08008852_caseD_ea;
  case 0xeb:
    goto switchD_08008852_caseD_eb;
  case 0xec:
    goto switchD_08008852_caseD_ec;
  case 0xed:
    goto switchD_08008852_caseD_ed;
  case 0xee:
    goto switchD_08008852_caseD_ee;
  case 0xef:
    goto switchD_08008852_caseD_ef;
  case 0xf0:
    goto switchD_08008852_caseD_f0;
  case 0xf1:
    goto switchD_08008852_caseD_f1;
  case 0xf2:
    goto switchD_08008852_caseD_f2;
  case 0xf3:
    goto switchD_08008852_caseD_f3;
  case 0xf4:
    goto switchD_08008852_caseD_f4;
  case 0xf5:
    goto switchD_08008852_caseD_f5;
  case 0xf6:
    goto switchD_08008852_caseD_f6;
  case 0xf7:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xf8:
    goto switchD_08008852_caseD_f8;
  case 0xf9:
    goto switchD_08008852_caseD_f9;
  case 0xfa:
    goto switchD_08008852_caseD_fa;
  case 0xfb:
    goto switchD_08008852_caseD_fb;
  case 0xfc:
    goto switchD_08008852_caseD_fc;
  case 0xfd:
    goto switchD_08008852_caseD_fd;
  case 0xfe:
    goto switchD_08008852_caseD_fe;
  case 0xff:
    goto switchD_08008852_caseD_ff;
  }
  param_1 = (byte *)(uint)*pbVar8;
switchD_08008852_caseD_d8:
  pbVar6[9] = (byte)param_1;
switchD_08008852_caseD_d9:
  param_1 = (byte *)(uint)pbVar8[1];
switchD_08008852_caseD_da:
  pbVar6[10] = (byte)param_1;
switchD_08008852_caseD_db:
  param_1 = (byte *)((uint)puVar7 & 0xff);
switchD_08008852_caseD_dc:
  pbVar4 = pbVar8;
  pbVar8 = pbVar4;
switchD_08008852_caseD_dd:
  FUN_0800780a(param_1,pbVar4);
  pbVar6 = extraout_r3_00;
switchD_08008852_caseD_df:
  param_1 = (byte *)(uint)*pbVar8;
switchD_08008852_caseD_e0:
  pbVar6[0xb] = (byte)param_1;
switchD_08008852_caseD_e1:
  param_1 = (byte *)(uint)pbVar8[1];
switchD_08008852_caseD_e2:
  pbVar6[0xc] = (byte)param_1;
switchD_08008852_caseD_e3:
  return;
}



/* ==== 0800895c caseD_83 ==== */

void switchD_08008852::caseD_83(void)

{
  if ((DAT_200002d5 == 0) && (DAT_200002d6 == 0)) {
    if (DAT_200002d9 == '\0') {
      if ((int)((uint)DAT_200002d7 << 0x1a) < 0) {
        DAT_2000024c = 1;
      }
      else if ((DAT_200002da != '\0') || (DAT_2000024c = 0, DAT_200002db != '\0')) {
        DAT_2000024c = 2;
      }
    }
    else {
      DAT_2000024c = 4;
    }
  }
  else if (DAT_200002d5 >> 6 == 0) {
    if (((DAT_200002d5 & 0x3f) != 0) || ((DAT_200002d6 & 0x7f) != 0)) {
      DAT_2000024c = 3;
    }
  }
  else {
    DAT_2000024c = 5;
  }
  FUN_08008844(DAT_2000024c);
  return;
}



/* ==== 080089dc caseD_c3 ==== */

void switchD_08008852::caseD_c3(undefined4 param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int extraout_r3;
  int extraout_r3_00;
  
  uVar2 = (param_2 & 0xfff) >> 8;
  uVar1 = (~(param_2 + ((param_2 & 0xff) >> 4) + uVar2) + 1) * 0x1000 + (param_2 & 0xfff);
  FUN_0800780a((uVar1 & 0xffff) >> 8,&DAT_200003a7,uVar2,param_1);
  *(undefined1 *)(extraout_r3 + 9) = DAT_200003a7;
  *(undefined1 *)(extraout_r3 + 10) = DAT_200003a8;
  FUN_0800780a(uVar1 & 0xff,&DAT_200003a7);
  *(undefined1 *)(extraout_r3_00 + 0xb) = DAT_200003a7;
  *(undefined1 *)(extraout_r3_00 + 0xc) = DAT_200003a8;
  return;
}



/* ==== 08008a98 FUN_08008a98 ==== */

void FUN_08008a98(void)

{
  int iVar1;
  uint uVar2;
  ushort uVar3;
  undefined4 in_r3;
  uint uVar4;
  
  iVar1 = FUN_08011f08();
  if ((DAT_200002da != '\0') || (DAT_2000660c = 0, DAT_200002db != '\0')) {
    DAT_2000660c = 1;
  }
  uVar4 = (uint)DAT_200001ec;
  for (uVar2 = 0; uVar2 < uVar4; uVar2 = uVar2 + 1 & 0xff) {
    *(undefined2 *)(&DAT_2000660e + uVar2 * 2) = (&DAT_2000672c)[uVar2];
  }
  uVar2 = 0;
  do {
    uVar3 = (&DAT_20006754)[uVar2];
    if (uVar3 < 0x91b) goto LAB_08008b10;
    uVar4 = uVar2;
    while( true ) {
      uVar2 = uVar4 + 1 & 0xff;
      (&DAT_20006650)[uVar4] = uVar3;
      if (7 < uVar2) {
        DAT_2000665c = DAT_20000314;
        DAT_2000665e = DAT_20000316;
        if (iVar1 - 0x800000U < 0x451c4000) {
          iVar1 = FUN_0801442c(iVar1,&DAT_42480000);
        }
        else if (iVar1 + 0x7f800000U < 0x451c4000) {
          iVar1 = FUN_08014680(iVar1,&DAT_42480000,&DAT_42480000,iVar1 + 0x7f800000U,in_r3);
        }
        FUN_08004464(iVar1,0x41200000);
        DAT_20006664 = FUN_080045c4();
        DAT_20006666 = DAT_200002f4;
        DAT_20006668 = FUN_08004610(DAT_200001dc);
        DAT_2000666a = DAT_2000029d;
        DAT_2000666c = FUN_08004610(DAT_200001e4);
        DAT_20006678 = DAT_200002db;
        DAT_20006677 = DAT_200002da;
        DAT_20006676 = DAT_200002d9;
        DAT_20006675 = DAT_200002d8;
        DAT_20006674 = DAT_200002d7;
        DAT_20006673 = DAT_200002d6;
        DAT_20006672 = DAT_200002d5;
        DAT_20006670 = DAT_200001d8;
        DAT_2000666e = DAT_200001d6;
        DAT_2000667a = DAT_200001bc;
        DAT_2000667e = DAT_200001ec;
        DAT_2000667c = DAT_200001be;
        return;
      }
      if (uVar2 < 4) break;
LAB_08008b10:
      uVar3 = 0;
      uVar4 = uVar2;
    }
  } while( true );
}



/* ==== 08008c38 FUN_08008c38 ==== */

void FUN_08008c38(void)

{
  undefined4 uVar1;
  
  if (DAT_20000314 < DAT_2000669a) {
    DAT_200002c5 = 0;
    if ((-1 < (int)((uint)DAT_200002db << 0x19)) || (DAT_200002c7 = DAT_200002c7 + 1, DAT_200002c7 < 5)) goto LAB_08008c88;
    DAT_200002db = DAT_200002db & 0xbf;
  }
  else {
    DAT_200002c7 = 0;
    if (((int)((uint)DAT_200002db << 0x19) < 0) || (DAT_200002c5 = DAT_200002c5 + 1, DAT_200002c5 < 4)) goto LAB_08008c88;
    DAT_200002db = DAT_200002db | 0x40;
  }
  DAT_200002c7 = 0;
  DAT_200002c5 = 0;
LAB_08008c88:
  if (((int)((uint)DAT_200002d6 << 0x1b) < 0) || (DAT_20000314 < DAT_200066cc)) {
    DAT_200002c6 = 0;
    return;
  }
  DAT_200002c6 = DAT_200002c6 + 1;
  if (3 < DAT_200002c6) {
    DAT_200002c6 = 0;
    if ((int)DAT_200002fc < 0x42c80001) {
      if (DAT_200002fc < 0xc2c80001) {
        DAT_200002c6 = 0;
        return;
      }
      DAT_200002d7 = DAT_200002d7 & 0xfb;
      uVar1 = 2;
    }
    else {
      DAT_2000031f = 2;
      DAT_200002d7 = DAT_200002d7 & 0xfc;
      uVar1 = 1;
    }
    DAT_200002d6 = DAT_200002d6 | 0x10;
    FUN_080111c4(uVar1);
  }
  return;
}



/* ==== 08008d00 FUN_08008d00 ==== */

void FUN_08008d00(undefined1 *param_1,undefined1 param_2,uint param_3)

{
  uint uVar1;
  
  for (uVar1 = 0; uVar1 < param_3; uVar1 = uVar1 + 1 & 0xff) {
    *param_1 = param_2;
    param_1 = param_1 + 1;
  }
  return;
}



/* ==== 08008d14 FUN_08008d14 ==== */

void FUN_08008d14(void)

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
  uVar3 = FUN_08004698(DAT_20000340);
  uVar3 = FUN_08004464(uVar3,0x457ff000);
  iVar4 = FUN_08014560(uVar3,uVar2);
  if (iVar4 + 0xbe7fffffU < 0x3c53fff) {
    DAT_2000029f = DAT_2000029f & 0xfd;
  }
  else {
    DAT_2000029f = DAT_2000029f | 2;
  }
  uVar2 = FUN_08014680(0x454e4000,iVar4);
  uVar3 = FUN_08014560(iVar4,0x461c4000);
  uVar2 = FUN_08004464(uVar3,uVar2);
  FUN_08004464(uVar2,0x461c4000);
  FUN_08004410();
  uVar7 = FUN_080125c8();
  uVar7 = FUN_08003c14((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40aad600);
  uVar7 = FUN_08003bb4((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0xdcb5db83,0x3f6b79e1);
  uVar7 = FUN_08003c14(0,0x3ff00000,(int)uVar7,(int)((ulonglong)uVar7 >> 0x20));
  FUN_08004168((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40240000);
  DAT_20000316 = FUN_080040c8();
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
    uVar2 = FUN_08014680(iVar4,0x44c80000);
    uVar2 = FUN_08014560(uVar2,uVar2);
    uVar2 = FUN_08004464(uVar2,0x4805b100);
    iVar5 = FUN_0801442c(uVar2,iVar5);
  }
  uVar2 = FUN_08014560(iVar5,0x41200000);
  FUN_0801442c(uVar2,0x452ab000);
  DAT_20000316 = FUN_08004610();
  uVar6 = 0;
  do {
    iVar4 = uVar6 * 2;
    uVar6 = uVar6 + 1 & 0xff;
    *(undefined2 *)((int)&local_28 + iVar4) = 0;
  } while (uVar6 < 8);
  FUN_08004a94(1,local_18,&local_28);
  uVar2 = FUN_08004698();
  uVar3 = FUN_08004698(DAT_20000340);
  uVar3 = FUN_08004464(uVar3,0x457ff000);
  iVar4 = FUN_08014560(uVar3,uVar2);
  if (iVar4 + 0xbe7fffffU < 0x3c53fff) {
    DAT_2000029f = DAT_2000029f & 0xfe;
  }
  else {
    DAT_2000029f = DAT_2000029f | 1;
  }
  local_18 = FUN_08014680(0x454e4000,iVar4);
  uVar2 = FUN_08014560(iVar4,0x461c4000);
  uVar2 = FUN_08004464(uVar2,local_18);
  FUN_08004464(uVar2,0x461c4000);
  FUN_08004410();
  uVar7 = FUN_080125c8();
  uVar7 = FUN_08003c14((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40aad600);
  uVar7 = FUN_08003bb4((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0xdcb5db83,0x3f6b79e1);
  uVar7 = FUN_08003c14(0,0x3ff00000,(int)uVar7,(int)((ulonglong)uVar7 >> 0x20));
  FUN_08004168((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40240000);
  DAT_20000314 = FUN_080040c8();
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
    uVar2 = FUN_08014680(iVar4,0x44c80000);
    uVar2 = FUN_08014560(uVar2,uVar2);
    uVar2 = FUN_08004464(uVar2,0x4805b100);
    iVar5 = FUN_0801442c(uVar2,iVar5);
  }
  uVar2 = FUN_08014560(iVar5,0x41200000);
  FUN_0801442c(uVar2,0x452ab000);
  DAT_20000314 = FUN_08004610();
  return;
}



/* ==== 08008fb4 FUN_08008fb4 ==== */

void FUN_08008fb4(void)

{
  int iVar1;
  
  if ((-1 < (int)((uint)DAT_200002d9 << 0x1d)) &&
     (((iVar1 = FUN_08005b90(), iVar1 == 0 && (DAT_2000029f == '\0')) || (DAT_200002cc = DAT_200002cc + 1, 9 < DAT_200002cc)))) {
    DAT_200002cc = 0;
  }
  return;
}



/* ==== 080091e8 FUN_080091e8 ==== */

void FUN_080091e8(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040070) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 080091fc FUN_080091fc ==== */

uint FUN_080091fc(int param_1,uint param_2)

{
  return (uint)*(ushort *)(param_1 * 2 + 0x40040080) & 1 << (param_2 & 0xff) & 0xffffU;
}



/* ==== 08009214 FUN_08009214 ==== */

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x08009228) */
/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x08009228) */

ulonglong FUN_08009214(int param_1,uint param_2,ushort *param_3)

{
  byte bVar1;
  ushort *puVar2;
  undefined4 uVar3;
  ushort *puVar4;
  uint uVar5;
  uint uVar6;
  ushort *puVar7;
  ushort *puVar8;
  ushort *puVar9;
  uint unaff_r6;
  uint unaff_r7;
  bool bVar10;
  bool bVar11;
  ushort **ppuVar12;
  undefined4 in_s8;
  undefined4 in_s10;
  ushort *puStack_24;
  ushort *puStack_20;
  ushort *puStack_1c;
  
  ppuVar12 = (ushort **)((int)register0x00000054 + -0xc);
  uVar5 = 1 << (param_2 & 0xff);
  puVar4 = (ushort *)(uVar5 & 0xffff);
  puVar9 = (ushort *)&DAT_40040000;
  uVar6 = param_1 * 2;
  puVar2 = (ushort *)(&DAT_40040000 + uVar6);
  bVar11 = 0xbffbffbf < uVar6;
  puVar8 = (ushort *)(uVar6 + 0x40040040);
  bVar10 = param_3 == (ushort *)0x0;
  if (param_3 < (ushort *)0x7) {
    bVar1 = *(byte *)((int)param_3 + 0x800922d);
  }
  else {
    bVar1 = 0x23;
  }
  puVar7 = (ushort *)((uint)bVar1 * 2);
  switch(bVar1) {
  case 0:
  case 1:
switchD_08009228_caseD_2:
    puVar8 = (ushort *)&Reserved2;
switchD_08009228_caseD_3:
switchD_08009228_caseD_4:
switchD_08009228_caseD_5:
    param_3 = (ushort *)(uint)puVar8[8];
switchD_08009228_caseD_6:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_08009228_caseD_7:
    puVar8[8] = (ushort)param_3;
switchD_08009228_caseD_8:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar6);
switchD_08009228_caseD_9:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar4);
switchD_08009228_caseD_a:
    *(short *)(&DAT_40040010 + uVar6) = (short)param_3;
switchD_08009228_caseD_b:
    param_3 = (ushort *)(uint)*puVar8;
switchD_08009228_caseD_c:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_08009228_caseD_d:
    *puVar8 = (ushort)param_3;
switchD_08009228_caseD_e:
    param_3 = (ushort *)(uint)*(ushort *)(uVar6 + 0x40040020);
switchD_08009228_caseD_f:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar4);
switchD_08009228_caseD_10:
    *(short *)(uVar6 + 0x40040020) = (short)param_3;
switchD_08009228_caseD_11:
    param_3 = (ushort *)(uint)*(ushort *)(uVar6 + 0x40040030);
switchD_08009228_caseD_12:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_08009228_caseD_13:
switchD_08009228_caseD_45:
    *(short *)(uVar6 + 0x40040030) = (short)param_3;
switchD_08009228_caseD_46:
    return CONCAT44(uVar5,puVar2) & 0xffffffffffff;
  case 2:
    goto switchD_08009228_caseD_2;
  case 3:
    goto switchD_08009228_caseD_3;
  case 4:
    goto switchD_08009228_caseD_4;
  case 5:
    goto switchD_08009228_caseD_5;
  case 6:
    goto switchD_08009228_caseD_6;
  case 7:
    goto switchD_08009228_caseD_7;
  case 8:
    goto switchD_08009228_caseD_8;
  case 9:
    goto switchD_08009228_caseD_9;
  case 10:
    goto switchD_08009228_caseD_a;
  case 0xb:
    goto switchD_08009228_caseD_b;
  case 0xc:
    goto switchD_08009228_caseD_c;
  case 0xd:
    goto switchD_08009228_caseD_d;
  case 0xe:
    goto switchD_08009228_caseD_e;
  case 0xf:
    goto switchD_08009228_caseD_f;
  case 0x10:
    goto switchD_08009228_caseD_10;
  case 0x11:
    goto switchD_08009228_caseD_11;
  case 0x12:
    goto switchD_08009228_caseD_12;
  case 0x13:
    goto switchD_08009228_caseD_13;
  case 0x14:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar6);
  case 0x15:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_08009228_caseD_16:
    *(short *)(&DAT_40040050 + uVar6) = (short)param_3;
switchD_08009228_caseD_17:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar6);
switchD_08009228_caseD_18:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar4);
switchD_08009228_caseD_19:
    *(short *)(&DAT_40040010 + uVar6) = (short)param_3;
switchD_08009228_caseD_1a:
    param_3 = (ushort *)(uint)*puVar8;
switchD_08009228_caseD_1b:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_08009228_caseD_1c:
    *puVar8 = (ushort)param_3;
switchD_08009228_caseD_1d:
    param_3 = (ushort *)(uint)*(ushort *)(uVar6 + 0x40040020);
switchD_08009228_caseD_1e:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_08009228_caseD_1f:
    goto switchD_08009228_caseD_10;
  case 0x16:
    goto switchD_08009228_caseD_16;
  case 0x17:
    goto switchD_08009228_caseD_17;
  case 0x18:
    goto switchD_08009228_caseD_18;
  case 0x19:
    goto switchD_08009228_caseD_19;
  case 0x1a:
    goto switchD_08009228_caseD_1a;
  case 0x1b:
    goto switchD_08009228_caseD_1b;
  case 0x1c:
    goto switchD_08009228_caseD_1c;
  case 0x1d:
    goto switchD_08009228_caseD_1d;
  case 0x1e:
    goto switchD_08009228_caseD_1e;
  case 0x1f:
    goto switchD_08009228_caseD_1f;
  case 0x20:
    puVar2 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar6);
  case 0x21:
    puVar2 = (ushort *)((uint)puVar2 | (uint)puVar4);
switchD_08009228_caseD_22:
    *(short *)(&DAT_40040050 + uVar6) = (short)puVar2;
switchD_08009228_caseD_23:
    return CONCAT44(uVar5,puVar2) & 0xffffffffffff;
  case 0x22:
    goto switchD_08009228_caseD_22;
  case 0x23:
    goto switchD_08009228_caseD_23;
  case 0x24:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar6);
  case 0x25:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_08009228_caseD_26:
    *(short *)(&DAT_40040050 + uVar6) = (short)param_3;
switchD_08009228_caseD_27:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar6);
switchD_08009228_caseD_28:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_08009228_caseD_29:
    *(short *)(&DAT_40040010 + uVar6) = (short)param_3;
switchD_08009228_caseD_2a:
    puVar2 = (ushort *)(uint)*puVar8;
switchD_08009228_caseD_2b:
    puVar2 = (ushort *)((uint)puVar2 & ~(uint)puVar4);
switchD_08009228_caseD_2c:
switchD_08009228_caseD_35:
    *puVar8 = (ushort)puVar2;
switchD_08009228_caseD_36:
    return CONCAT44(uVar5,puVar2) & 0xffffffffffff;
  case 0x26:
    goto switchD_08009228_caseD_26;
  case 0x27:
    goto switchD_08009228_caseD_27;
  case 0x28:
    goto switchD_08009228_caseD_28;
  case 0x29:
    goto switchD_08009228_caseD_29;
  case 0x2a:
    goto switchD_08009228_caseD_2a;
  case 0x2b:
    goto switchD_08009228_caseD_2b;
  case 0x2c:
    goto switchD_08009228_caseD_2c;
  case 0x2d:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar6);
  case 0x2e:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_08009228_caseD_2f:
    *(short *)(&DAT_40040050 + uVar6) = (short)param_3;
switchD_08009228_caseD_30:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar6);
switchD_08009228_caseD_31:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_08009228_caseD_32:
    *(short *)(&DAT_40040010 + uVar6) = (short)param_3;
switchD_08009228_caseD_33:
    puVar2 = (ushort *)(uint)*puVar8;
switchD_08009228_caseD_34:
    puVar2 = (ushort *)((uint)puVar2 | (uint)puVar4);
    goto switchD_08009228_caseD_35;
  case 0x2f:
    goto switchD_08009228_caseD_2f;
  case 0x30:
    goto switchD_08009228_caseD_30;
  case 0x31:
    goto switchD_08009228_caseD_31;
  case 0x32:
    goto switchD_08009228_caseD_32;
  case 0x33:
    goto switchD_08009228_caseD_33;
  case 0x34:
    goto switchD_08009228_caseD_34;
  case 0x35:
    goto switchD_08009228_caseD_35;
  case 0x36:
    goto switchD_08009228_caseD_36;
  case 0x37:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar6);
  case 0x38:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_08009228_caseD_39:
    *(short *)(&DAT_40040050 + uVar6) = (short)param_3;
switchD_08009228_caseD_3a:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar6);
switchD_08009228_caseD_3b:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar4);
switchD_08009228_caseD_3c:
    *(short *)(&DAT_40040010 + uVar6) = (short)param_3;
switchD_08009228_caseD_3d:
    param_3 = (ushort *)(uint)*puVar8;
switchD_08009228_caseD_3e:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_08009228_caseD_3f:
    *puVar8 = (ushort)param_3;
switchD_08009228_caseD_40:
    param_3 = (ushort *)(uint)*(ushort *)(uVar6 + 0x40040020);
switchD_08009228_caseD_41:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_08009228_caseD_42:
    *(short *)(uVar6 + 0x40040020) = (short)param_3;
switchD_08009228_caseD_43:
    param_3 = (ushort *)(uint)*(ushort *)(uVar6 + 0x40040030);
switchD_08009228_caseD_44:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar4);
    goto switchD_08009228_caseD_45;
  case 0x39:
    goto switchD_08009228_caseD_39;
  case 0x3a:
    goto switchD_08009228_caseD_3a;
  case 0x3b:
    goto switchD_08009228_caseD_3b;
  case 0x3c:
    goto switchD_08009228_caseD_3c;
  case 0x3d:
    goto switchD_08009228_caseD_3d;
  case 0x3e:
    goto switchD_08009228_caseD_3e;
  case 0x3f:
    goto switchD_08009228_caseD_3f;
  case 0x40:
    goto switchD_08009228_caseD_40;
  case 0x41:
    goto switchD_08009228_caseD_41;
  case 0x42:
    goto switchD_08009228_caseD_42;
  case 0x43:
    goto switchD_08009228_caseD_43;
  case 0x44:
    goto switchD_08009228_caseD_44;
  case 0x45:
    goto switchD_08009228_caseD_45;
  case 0x46:
    goto switchD_08009228_caseD_46;
  case 0x47:
  case 0x48:
    puVar2 = (ushort *)((int)puVar2 * 2);
switchD_08009228_caseD_49:
switchD_08009228_caseD_4a:
    param_3 = (ushort *)0x1;
switchD_08009228_caseD_4b:
    param_3 = (ushort *)((int)param_3 << (uVar5 & 0xff));
switchD_08009228_caseD_4c:
    puVar4 = (ushort *)0x40040040;
switchD_08009228_caseD_4d:
    puVar2 = (ushort *)((int)puVar2 << 1);
switchD_08009228_caseD_4e:
    puVar2 = (ushort *)((int)puVar2 + (int)puVar4);
switchD_08009228_caseD_4f:
    puVar2[0x10] = (ushort)param_3;
switchD_08009228_caseD_50:
    return CONCAT44(puVar4,puVar2);
  case 0x49:
    goto switchD_08009228_caseD_49;
  case 0x4a:
    goto switchD_08009228_caseD_4a;
  case 0x4b:
    goto switchD_08009228_caseD_4b;
  case 0x4c:
    goto switchD_08009228_caseD_4c;
  case 0x4d:
    goto switchD_08009228_caseD_4d;
  case 0x4e:
    goto switchD_08009228_caseD_4e;
  case 0x4f:
    goto switchD_08009228_caseD_4f;
  case 0x50:
    goto switchD_08009228_caseD_50;
  case 0x51:
  case 0x52:
    puVar2 = (ushort *)((int)puVar2 * 2);
switchD_08009228_caseD_53:
switchD_08009228_caseD_54:
    ppuVar12 = &puStack_24;
    puStack_24 = puVar2;
    puStack_20 = puVar4;
    puStack_1c = param_3;
switchD_08009228_caseD_55:
    puVar4 = (ushort *)&NMI;
switchD_08009228_caseD_56:
    param_3 = (ushort *)ppuVar12;
    ppuVar12 = (ushort **)param_3;
switchD_08009228_caseD_57:
    puVar2 = (ushort *)0x0;
switchD_08009228_caseD_58:
    FUN_08004a94(puVar2,puVar4,param_3);
switchD_08009228_caseD_5a:
    puVar2 = (ushort *)FUN_08004698();
switchD_08009228_caseD_5c:
    puVar8 = puVar2;
switchD_08009228_caseD_5d:
    puVar2 = &DAT_20000340;
switchD_08009228_caseD_5e:
    puVar2 = (ushort *)(uint)*puVar2;
switchD_08009228_caseD_5f:
    puVar2 = (ushort *)FUN_08004698(puVar2);
switchD_08009228_caseD_61:
    puVar4 = (ushort *)0x457ff000;
switchD_08009228_caseD_62:
    puVar2 = (ushort *)FUN_08004464(puVar2,puVar4);
switchD_08009228_caseD_64:
    puVar4 = puVar8;
    break;
  case 0x53:
    goto switchD_08009228_caseD_53;
  case 0x54:
    goto switchD_08009228_caseD_54;
  case 0x55:
    goto switchD_08009228_caseD_55;
  case 0x56:
    goto switchD_08009228_caseD_56;
  case 0x57:
    goto switchD_08009228_caseD_57;
  case 0x58:
    goto switchD_08009228_caseD_58;
  case 0x59:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5a:
    goto switchD_08009228_caseD_5a;
  case 0x5b:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x5c:
    goto switchD_08009228_caseD_5c;
  case 0x5d:
    goto switchD_08009228_caseD_5d;
  case 0x5e:
    goto switchD_08009228_caseD_5e;
  case 0x5f:
    goto switchD_08009228_caseD_5f;
  case 0x60:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0x61:
    goto switchD_08009228_caseD_61;
  case 0x62:
    goto switchD_08009228_caseD_62;
  case 99:
    break;
  case 100:
    goto switchD_08009228_caseD_64;
  case 0x66:
    goto switchD_08009228_caseD_68;
  case 0x67:
    goto switchD_08009228_caseD_67;
  case 0x68:
    goto switchD_08009228_caseD_68;
  case 0x69:
    puVar2 = (ushort *)(uVar6 + 0x4003fffa);
    goto switchD_08009228_caseD_6b;
  case 0x6a:
    goto switchD_08009228_caseD_6a;
  case 0x6b:
    goto switchD_08009228_caseD_6b;
  case 0x6c:
    *(short *)((int)puVar7 + 0x8009a27) = (short)puVar7 + -0x6dd4;
  case 0x6e:
    *(undefined4 *)puVar7 = in_s8;
    *(undefined4 *)(puVar7 + 2) = in_s10;
    goto switchD_08009228_caseD_70;
  case 0x6d:
    goto switchD_08009228_caseD_6d;
  case 0x6f:
    goto switchD_08009228_caseD_6f;
  case 0x70:
    goto switchD_08009228_caseD_70;
  case 0x71:
    goto switchD_08009228_caseD_71;
  case 0x72:
    bVar11 = ((int)puVar2 * 0x1000 & 0x80000000U) != 0;
  case 0x73:
    puVar2 = (ushort *)0x0;
switchD_08009228_caseD_74:
    puVar9 = (ushort *)((uint)puVar2 & 0xff000000);
  case 0x76:
switchD_08009228_caseD_76:
    bVar10 = puVar2 == (ushort *)0x0;
switchD_08009228_caseD_77:
    switch(bVar1) {
    case 0:
switchD_08009228_caseD_79:
    case 1:
switchD_08009228_caseD_7a:
      *(ushort **)(puVar9 + 0x2c) = puVar8;
    case 2:
switchD_08009228_caseD_7b:
      puVar2 = (ushort *)0x0;
    case 3:
switchD_08009228_caseD_7c:
    case 4:
switchD_08009228_caseD_7d:
      puVar4 = (ushort *)0x7a;
    case 5:
switchD_08009228_caseD_7e:
      puVar7 = (ushort *)0x0;
    case 6:
switchD_08009228_caseD_7f:
      puVar2 = (ushort *)((int)puVar4 * (int)puVar2);
    case 7:
switchD_08009228_caseD_80:
      puVar8 = (ushort *)&DAT_2000660c;
    case 8:
switchD_08009228_caseD_81:
      puVar9 = (ushort *)&DAT_200001ec;
    case 9:
switchD_08009228_caseD_82:
      *(byte *)((int)puVar8 + (int)puVar2) = (byte)puVar7;
    case 10:
switchD_08009228_caseD_83:
      puVar2 = (ushort *)((int)puVar2 + (int)puVar8);
    case 0xb:
switchD_08009228_caseD_84:
      *(byte *)((int)puVar2 + 1) = (byte)puVar7;
    case 0xc:
switchD_08009228_caseD_85:
      puVar4 = puVar7;
      puVar7 = puVar4;
    case 0xd:
switchD_08009228_caseD_86:
      do {
        param_3 = (ushort *)0x7a;
switchD_08009228_caseD_87:
        param_3 = (ushort *)((int)puVar4 * (int)param_3);
switchD_08009228_caseD_88:
        param_3 = (ushort *)((int)param_3 + (int)puVar8);
switchD_08009228_caseD_89:
        unaff_r7 = (int)puVar4 << 2;
switchD_08009228_caseD_8a:
        unaff_r6 = (uint)*(byte *)((int)param_3 + 1);
switchD_08009228_caseD_8b:
        unaff_r7 = (uint)*(byte *)((int)puVar9 + unaff_r7);
switchD_08009228_caseD_8c:
        unaff_r6 = unaff_r6 + unaff_r7;
switchD_08009228_caseD_8d:
        puVar4 = (ushort *)((int)puVar4 + 1);
switchD_08009228_caseD_8e:
        puVar4 = (ushort *)((int)puVar4 << 0x18);
switchD_08009228_caseD_8f:
        *(byte *)((int)param_3 + 1) = (byte)unaff_r6;
switchD_08009228_caseD_90:
        puVar4 = (ushort *)((uint)puVar4 >> 0x18);
        bVar10 = puVar4 == (ushort *)0x0;
switchD_08009228_caseD_91:
      } while (bVar10);
    case 0x19:
switchD_08009228_caseD_92:
      puVar4 = (ushort *)0x0;
    case 0x1a:
switchD_08009228_caseD_93:
    case 0x20:
switchD_08009228_caseD_99:
      while( true ) {
        param_3 = (ushort *)(uint)*(byte *)((int)puVar2 + 1);
switchD_08009228_caseD_9a:
        bVar11 = puVar4 <= param_3;
        bVar10 = param_3 == puVar4;
switchD_08009228_caseD_9b:
        if (!bVar11 || bVar10) break;
switchD_08009228_caseD_94:
        param_3 = (ushort *)((int)puVar4 << 1);
switchD_08009228_caseD_95:
        param_3 = (ushort *)((int)puVar2 + (int)param_3);
switchD_08009228_caseD_96:
        puVar4 = (ushort *)((int)puVar4 + 1);
switchD_08009228_caseD_97:
        param_3[1] = (ushort)puVar7;
switchD_08009228_caseD_98:
        puVar4 = (ushort *)((uint)puVar4 & 0xff);
      }
    case 0x23:
switchD_08009228_caseD_9c:
      param_3 = puVar2;
    case 0x24:
switchD_08009228_caseD_9d:
      puVar4 = (ushort *)&NMI;
    case 0x25:
switchD_08009228_caseD_9e:
      param_3 = param_3 + 0x20;
    case 0x26:
switchD_08009228_caseD_9f:
      *(byte *)(param_3 + 1) = (byte)puVar4;
    case 0x27:
switchD_08009228_caseD_a0:
      puVar8 = (ushort *)0xaaa;
    case 0x28:
switchD_08009228_caseD_a1:
      puVar4 = (ushort *)0x0;
    case 0x29:
switchD_08009228_caseD_a2:
      do {
        bVar11 = (ushort *)0x3 < puVar4;
switchD_08009228_caseD_a3:
        if (bVar11) {
switchD_08009228_caseD_a9:
          puVar9 = (ushort *)((int)puVar4 << 1);
switchD_08009228_caseD_aa:
          puVar9 = (ushort *)((int)puVar2 + (int)puVar9);
switchD_08009228_caseD_ab:
          puVar9 = puVar9 + 0x20;
switchD_08009228_caseD_ac:
          puVar9[2] = (ushort)puVar7;
        }
        else {
switchD_08009228_caseD_a4:
          puVar9 = (ushort *)((int)puVar4 << 1);
switchD_08009228_caseD_a5:
          puVar9 = (ushort *)((int)puVar2 + (int)puVar9);
switchD_08009228_caseD_a6:
          puVar9 = puVar9 + 0x20;
switchD_08009228_caseD_a7:
          puVar9[2] = (ushort)puVar8;
switchD_08009228_caseD_a8:
        }
switchD_08009228_caseD_ad:
        puVar4 = (ushort *)((int)puVar4 + 1);
switchD_08009228_caseD_ae:
        puVar9 = (ushort *)(uint)(byte)param_3[1];
switchD_08009228_caseD_af:
        puVar4 = (ushort *)((uint)puVar4 & 0xff);
switchD_08009228_caseD_b0:
        bVar11 = puVar4 <= puVar9;
        bVar10 = puVar9 == puVar4;
switchD_08009228_caseD_b1:
      } while (bVar11 && !bVar10);
    case 0x39:
switchD_08009228_caseD_b2:
      param_3[0xc] = (ushort)puVar7;
    case 0x3a:
switchD_08009228_caseD_b3:
      param_3[0xd] = (ushort)puVar7;
    case 0x3b:
switchD_08009228_caseD_b4:
      param_3[0xe] = (ushort)puVar7;
    case 0x3c:
switchD_08009228_caseD_b5:
      puVar4 = (ushort *)0x3;
    case 0x3d:
switchD_08009228_caseD_b6:
      *(byte *)(param_3 + 0xf) = (byte)puVar4;
    case 0x3e:
switchD_08009228_caseD_b7:
      param_3[0x10] = (ushort)puVar7;
    case 0x3f:
switchD_08009228_caseD_b8:
      param_3[0x11] = (ushort)puVar7;
    case 0x40:
switchD_08009228_caseD_b9:
      puVar4 = puVar2;
    case 0x41:
switchD_08009228_caseD_ba:
      param_3[0x12] = (ushort)puVar7;
    case 0x42:
switchD_08009228_caseD_bb:
      puVar4 = puVar4 + 0x30;
    case 0x43:
switchD_08009228_caseD_bc:
      *(byte *)(puVar4 + 3) = (byte)puVar7;
    case 0x44:
switchD_08009228_caseD_bd:
      *(byte *)((int)puVar4 + 7) = (byte)puVar7;
    case 0x45:
switchD_08009228_caseD_be:
      *(byte *)(puVar4 + 4) = (byte)puVar7;
    case 0x46:
switchD_08009228_caseD_bf:
      *(byte *)((int)puVar4 + 9) = (byte)puVar7;
    case 0x47:
switchD_08009228_caseD_c0:
      *(byte *)(puVar4 + 5) = (byte)puVar7;
    case 0x48:
switchD_08009228_caseD_c1:
      *(byte *)((int)puVar4 + 0xb) = (byte)puVar7;
    case 0x49:
switchD_08009228_caseD_c2:
      *(byte *)(puVar4 + 6) = (byte)puVar7;
    case 0x4a:
switchD_08009228_caseD_c3:
      puVar4 = (ushort *)0x0;
    case 0x4b:
switchD_08009228_caseD_c4:
      do {
        param_3 = (ushort *)((int)puVar4 << 1);
switchD_08009228_caseD_c5:
        param_3 = (ushort *)((int)puVar2 + (int)param_3);
switchD_08009228_caseD_c6:
        param_3 = param_3 + 0x20;
switchD_08009228_caseD_c7:
        puVar4 = (ushort *)((int)puVar4 + 1);
switchD_08009228_caseD_c8:
        puVar4 = (ushort *)((int)puVar4 << 0x18);
switchD_08009228_caseD_c9:
        param_3[0x17] = (ushort)puVar7;
switchD_08009228_caseD_ca:
        puVar4 = (ushort *)((uint)puVar4 >> 0x18);
        bVar10 = puVar4 == (ushort *)0x0;
switchD_08009228_caseD_cb:
      } while (bVar10);
    case 0x53:
switchD_08009228_caseD_cc:
      puVar2 = (ushort *)&DAT_2000660c;
    case 0x54:
switchD_08009228_caseD_cd:
      puVar2 = puVar2 + -0x30;
    case 0x55:
switchD_08009228_caseD_ce:
      *puVar2 = (ushort)puVar7;
switchD_08009228_caseD_cf:
      return CONCAT44(puVar4,puVar2);
    case 0xe:
      goto switchD_08009228_caseD_87;
    case 0xf:
      goto switchD_08009228_caseD_88;
    case 0x10:
      goto switchD_08009228_caseD_89;
    case 0x11:
      goto switchD_08009228_caseD_8a;
    case 0x12:
      goto switchD_08009228_caseD_8b;
    case 0x13:
      goto switchD_08009228_caseD_8c;
    case 0x14:
      goto switchD_08009228_caseD_8d;
    case 0x15:
      goto switchD_08009228_caseD_8e;
    case 0x16:
      goto switchD_08009228_caseD_8f;
    case 0x17:
      goto switchD_08009228_caseD_90;
    case 0x18:
      goto switchD_08009228_caseD_91;
    case 0x1b:
      goto switchD_08009228_caseD_94;
    case 0x1c:
      goto switchD_08009228_caseD_95;
    case 0x1d:
      goto switchD_08009228_caseD_96;
    case 0x1e:
      goto switchD_08009228_caseD_97;
    case 0x1f:
      goto switchD_08009228_caseD_98;
    case 0x21:
      goto switchD_08009228_caseD_9a;
    case 0x22:
      goto switchD_08009228_caseD_9b;
    case 0x2a:
      goto switchD_08009228_caseD_a3;
    case 0x2b:
      goto switchD_08009228_caseD_a4;
    case 0x2c:
      goto switchD_08009228_caseD_a5;
    case 0x2d:
      goto switchD_08009228_caseD_a6;
    case 0x2e:
      goto switchD_08009228_caseD_a7;
    case 0x2f:
      goto switchD_08009228_caseD_a8;
    case 0x30:
      goto switchD_08009228_caseD_a9;
    case 0x31:
      goto switchD_08009228_caseD_aa;
    case 0x32:
      goto switchD_08009228_caseD_ab;
    case 0x33:
      goto switchD_08009228_caseD_ac;
    case 0x34:
      goto switchD_08009228_caseD_ad;
    case 0x35:
      goto switchD_08009228_caseD_ae;
    case 0x36:
      goto switchD_08009228_caseD_af;
    case 0x37:
      goto switchD_08009228_caseD_b0;
    case 0x38:
      goto switchD_08009228_caseD_b1;
    case 0x4c:
      goto switchD_08009228_caseD_c5;
    case 0x4d:
      goto switchD_08009228_caseD_c6;
    case 0x4e:
      goto switchD_08009228_caseD_c7;
    case 0x4f:
      goto switchD_08009228_caseD_c8;
    case 0x50:
      goto switchD_08009228_caseD_c9;
    case 0x51:
      goto switchD_08009228_caseD_ca;
    case 0x52:
      goto switchD_08009228_caseD_cb;
    case 0x56:
      goto switchD_08009228_caseD_cf;
    case 0x57:
switchD_08009228_caseD_d0:
      *(ushort **)(puVar4 + 0x30) = puVar8;
    case 0x58:
switchD_08009228_caseD_d1:
switchD_08009228_caseD_d2:
switchD_08009228_caseD_d3:
switchD_08009228_caseD_d4:
switchD_08009228_caseD_d5:
switchD_08009228_caseD_d6:
switchD_08009228_caseD_d7:
      puVar4 = &DAT_20006686;
switchD_08009228_caseD_d8:
      puVar2 = (ushort *)0x0;
switchD_08009228_caseD_d9:
      param_3 = (ushort *)(uint)puVar4[4];
switchD_08009228_caseD_da:
      param_3 = (ushort *)((int)param_3 + -1);
switchD_08009228_caseD_db:
      bVar11 = (ushort *)0x9 < param_3;
switchD_08009228_caseD_dc:
      if (bVar11) {
switchD_08009228_caseD_dd:
        puVar2 = (ushort *)0x1;
switchD_08009228_caseD_de:
        param_3 = (ushort *)0x6;
switchD_08009228_caseD_df:
        puVar4[4] = (ushort)param_3;
      }
switchD_08009228_caseD_e0:
      param_3 = (ushort *)0xa;
switchD_08009228_caseD_e1:
      param_3 = (ushort *)(int)*(short *)((int)puVar4 + (int)param_3);
switchD_08009228_caseD_e2:
      param_3 = param_3 + 0x19;
switchD_08009228_caseD_e3:
      bVar11 = (ushort *)0x31 < param_3;
switchD_08009228_caseD_e4:
      if (bVar11) {
switchD_08009228_caseD_e5:
        puVar2 = (ushort *)0x1;
switchD_08009228_caseD_e6:
        param_3 = (ushort *)0x22;
switchD_08009228_caseD_e7:
        param_3 = (ushort *)~(uint)param_3;
switchD_08009228_caseD_e8:
        puVar4[5] = (ushort)param_3;
      }
switchD_08009228_caseD_e9:
      puVar7 = (ushort *)(uint)puVar4[6];
switchD_08009228_caseD_ea:
      param_3 = (ushort *)0xcbc;
switchD_08009228_caseD_eb:
      bVar10 = puVar7 == param_3;
switchD_08009228_caseD_ec:
      if (!bVar10) {
switchD_08009228_caseD_ed:
        puVar2 = (ushort *)0x1;
switchD_08009228_caseD_ee:
        puVar4[6] = (ushort)param_3;
      }
switchD_08009228_caseD_ef:
      puVar7 = (ushort *)(uint)puVar4[7];
switchD_08009228_caseD_f0:
      param_3 = (ushort *)0xcd;
switchD_08009228_caseD_f1:
      param_3 = (ushort *)((int)param_3 << 4);
switchD_08009228_caseD_f2:
      bVar10 = puVar7 == param_3;
switchD_08009228_caseD_f3:
      if (!bVar10) {
switchD_08009228_caseD_f4:
        puVar2 = (ushort *)0x1;
switchD_08009228_caseD_f5:
        puVar4[7] = (ushort)param_3;
      }
switchD_08009228_caseD_f6:
      puVar7 = (ushort *)&MemManage;
switchD_08009228_caseD_f7:
      puVar7 = (ushort *)(int)*(short *)((int)puVar4 + (int)puVar7);
switchD_08009228_caseD_f8:
      param_3 = (ushort *)0xac8;
switchD_08009228_caseD_f9:
      bVar10 = puVar7 == param_3;
switchD_08009228_caseD_fa:
      if (!bVar10) {
switchD_08009228_caseD_fb:
        puVar2 = (ushort *)0x1;
switchD_08009228_caseD_fc:
        puVar4[8] = (ushort)param_3;
      }
switchD_08009228_caseD_fd:
      puVar7 = (ushort *)0x12;
switchD_08009228_caseD_fe:
      param_3 = (ushort *)0xac8;
switchD_08009228_caseD_ff:
      puVar7 = (ushort *)(int)*(short *)((int)puVar4 + (int)puVar7);
switchD_0800931a_caseD_87:
      param_3 = param_3 + -0x41;
switchD_0800931a_caseD_88:
      bVar10 = puVar7 == param_3;
switchD_0800931a_caseD_89:
      if (!bVar10) {
switchD_0800931a_caseD_8a:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_8b:
        puVar4[9] = (ushort)param_3;
      }
switchD_0800931a_caseD_8c:
      param_3 = (ushort *)0xcbc;
switchD_0800931a_caseD_8d:
      puVar7 = (ushort *)(uint)puVar4[10];
switchD_0800931a_caseD_8e:
      param_3 = param_3 + 0x55;
switchD_0800931a_caseD_8f:
      bVar10 = puVar7 == param_3;
switchD_0800931a_caseD_90:
      if (!bVar10) {
switchD_0800931a_caseD_91:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_92:
        puVar4[10] = (ushort)param_3;
      }
switchD_0800931a_caseD_93:
      puVar7 = (ushort *)0x16;
switchD_0800931a_caseD_94:
      param_3 = (ushort *)0xcbc;
switchD_0800931a_caseD_95:
      puVar7 = (ushort *)(int)*(short *)((int)puVar4 + (int)puVar7);
switchD_0800931a_caseD_96:
      param_3 = param_3 + 0x3c;
switchD_0800931a_caseD_97:
      bVar10 = puVar7 == param_3;
switchD_0800931a_caseD_98:
      if (!bVar10) {
switchD_0800931a_caseD_99:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_9a:
        puVar4[0xb] = (ushort)param_3;
      }
switchD_0800931a_caseD_9b:
      puVar7 = (ushort *)&UsageFault;
switchD_0800931a_caseD_9c:
      param_3 = (ushort *)0xac8;
switchD_0800931a_caseD_9d:
      puVar7 = (ushort *)(int)*(short *)((int)puVar4 + (int)puVar7);
switchD_0800931a_caseD_9e:
      param_3 = param_3 + -0x73;
switchD_0800931a_caseD_9f:
      bVar10 = puVar7 == param_3;
switchD_0800931a_caseD_a0:
      if (!bVar10) {
switchD_0800931a_caseD_a1:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_a2:
        puVar4[0xc] = (ushort)param_3;
      }
switchD_0800931a_caseD_a3:
      puVar4 = &DAT_20006686;
switchD_0800931a_caseD_a4:
      param_3 = (ushort *)0xcbc;
switchD_0800931a_caseD_a5:
      puVar4 = puVar4 + 0x18;
switchD_0800931a_caseD_a6:
      puVar7 = (ushort *)(uint)puVar4[0xb];
switchD_0800931a_caseD_a7:
      param_3 = param_3 + 0x6e;
switchD_0800931a_caseD_a8:
      bVar10 = puVar7 == param_3;
switchD_0800931a_caseD_a9:
      if (!bVar10) {
switchD_0800931a_caseD_aa:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_ab:
        puVar4[0xb] = (ushort)param_3;
      }
switchD_0800931a_caseD_ac:
      puVar7 = (ushort *)0x1a;
switchD_0800931a_caseD_ad:
      puVar7 = (ushort *)(int)*(short *)((int)puVar4 + (int)puVar7);
switchD_0800931a_caseD_ae:
      param_3 = (ushort *)0x97e;
switchD_0800931a_caseD_af:
      bVar10 = puVar7 == param_3;
switchD_0800931a_caseD_b0:
      if (!bVar10) {
switchD_0800931a_caseD_b1:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_b2:
        puVar4[0xd] = (ushort)param_3;
      }
switchD_0800931a_caseD_b3:
      param_3 = (ushort *)&HardFault;
switchD_0800931a_caseD_b4:
      param_3 = (ushort *)(int)*(short *)((int)puVar4 + (int)param_3);
switchD_0800931a_caseD_b5:
      param_3 = param_3 + 0x37;
switchD_0800931a_caseD_b6:
      bVar11 = (ushort *)0x6d < param_3;
switchD_0800931a_caseD_b7:
      if (bVar11) {
switchD_0800931a_caseD_b8:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_b9:
        param_3 = (ushort *)0x63;
switchD_0800931a_caseD_ba:
        param_3 = (ushort *)~(uint)param_3;
switchD_0800931a_caseD_bb:
        puVar4[6] = (ushort)param_3;
      }
switchD_0800931a_caseD_bc:
      puVar4 = (ushort *)&DAT_20000320;
switchD_0800931a_caseD_bd:
      param_3 = (ushort *)&BusFault;
switchD_0800931a_caseD_be:
      puVar7 = (ushort *)(uint)(byte)*puVar4;
switchD_0800931a_caseD_bf:
      bVar10 = puVar7 == (ushort *)&BusFault;
switchD_0800931a_caseD_c0:
      if (!bVar10) {
switchD_0800931a_caseD_c1:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_c2:
        *(byte *)puVar4 = (byte)param_3;
      }
switchD_0800931a_caseD_c3:
      puVar7 = (ushort *)(uint)*(byte *)((int)puVar4 + 1);
switchD_0800931a_caseD_c4:
      puVar8 = (ushort *)0x50;
switchD_0800931a_caseD_c5:
      bVar10 = puVar7 == (ushort *)0x50;
switchD_0800931a_caseD_c6:
      if (!bVar10) {
switchD_0800931a_caseD_c7:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_c8:
        *(byte *)((int)puVar4 + 1) = (byte)puVar8;
      }
switchD_0800931a_caseD_c9:
      puVar9 = (ushort *)(uint)(byte)puVar4[1];
switchD_0800931a_caseD_ca:
      puVar7 = (ushort *)0x1e;
switchD_0800931a_caseD_cb:
      bVar10 = puVar9 == (ushort *)0x1e;
switchD_0800931a_caseD_cc:
      if (!bVar10) {
switchD_0800931a_caseD_cd:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_ce:
        *(byte *)(puVar4 + 1) = (byte)puVar7;
      }
switchD_0800931a_caseD_cf:
      puVar9 = (ushort *)(uint)*(byte *)((int)puVar4 + 3);
switchD_0800931a_caseD_d0:
      bVar10 = puVar9 == (ushort *)0x50;
switchD_0800931a_caseD_d1:
      if (!bVar10) {
switchD_0800931a_caseD_d2:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_d3:
        *(byte *)((int)puVar4 + 3) = (byte)puVar8;
      }
switchD_0800931a_caseD_d4:
      puVar8 = (ushort *)(uint)(byte)puVar4[2];
switchD_0800931a_caseD_d5:
      bVar10 = puVar8 == (ushort *)0x1e;
switchD_0800931a_caseD_d6:
      if (!bVar10) {
switchD_0800931a_caseD_d7:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_d8:
        *(byte *)(puVar4 + 2) = (byte)puVar7;
      }
switchD_0800931a_caseD_d9:
      puVar7 = (ushort *)(uint)*(byte *)((int)puVar4 + 5);
switchD_0800931a_caseD_da:
      bVar10 = puVar7 == (ushort *)&BusFault;
switchD_0800931a_caseD_db:
      if (!bVar10) {
switchD_0800931a_caseD_dc:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_dd:
        *(byte *)((int)puVar4 + 5) = (byte)param_3;
      }
switchD_0800931a_caseD_de:
      param_3 = (ushort *)(uint)(byte)puVar4[3];
switchD_0800931a_caseD_df:
      bVar10 = param_3 == (ushort *)0x3;
switchD_0800931a_caseD_e0:
      if (!bVar10) {
switchD_0800931a_caseD_e1:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_e2:
        param_3 = (ushort *)0x3;
switchD_0800931a_caseD_e3:
        *(byte *)(puVar4 + 3) = (byte)param_3;
      }
switchD_0800931a_caseD_e4:
      param_3 = (ushort *)(uint)*(byte *)((int)puVar4 + 7);
switchD_0800931a_caseD_e5:
      bVar10 = param_3 == (ushort *)&Reserved3;
switchD_0800931a_caseD_e6:
      if (!bVar10) {
switchD_0800931a_caseD_e7:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_e8:
        param_3 = (ushort *)&Reserved3;
switchD_0800931a_caseD_e9:
        *(byte *)((int)puVar4 + 7) = (byte)param_3;
      }
switchD_0800931a_caseD_ea:
      puVar4 = (ushort *)&DAT_200001d0;
switchD_0800931a_caseD_eb:
      param_3 = (ushort *)(uint)(byte)puVar4[1];
switchD_0800931a_caseD_ec:
      bVar10 = param_3 == (ushort *)0xa;
switchD_0800931a_caseD_ed:
      if (!bVar10) {
switchD_0800931a_caseD_ee:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_ef:
        param_3 = (ushort *)0xa;
switchD_0800931a_caseD_f0:
        *(byte *)(puVar4 + 1) = (byte)param_3;
      }
switchD_0800931a_caseD_f1:
      puVar4 = &DAT_200002e6;
switchD_0800931a_caseD_f2:
      param_3 = (ushort *)(uint)*puVar4;
switchD_0800931a_caseD_f3:
      bVar10 = param_3 == (ushort *)0x64;
switchD_0800931a_caseD_f4:
      if (!bVar10) {
switchD_0800931a_caseD_f5:
        puVar2 = (ushort *)0x1;
switchD_0800931a_caseD_f6:
        param_3 = (ushort *)0x64;
switchD_0800931a_caseD_f7:
        *puVar4 = (ushort)param_3;
      }
      goto switchD_0800931a_caseD_f8;
    case 0x59:
      goto switchD_08009228_caseD_d2;
    case 0x5a:
      goto switchD_08009228_caseD_d3;
    case 0x5b:
      goto switchD_08009228_caseD_d4;
    case 0x5c:
      goto switchD_08009228_caseD_d5;
    case 0x5d:
      goto switchD_08009228_caseD_d6;
    case 0x5e:
      goto switchD_08009228_caseD_d7;
    case 0x5f:
      goto switchD_08009228_caseD_d8;
    case 0x60:
      goto switchD_08009228_caseD_d9;
    case 0x61:
      goto switchD_08009228_caseD_da;
    case 0x62:
      goto switchD_08009228_caseD_db;
    case 99:
      goto switchD_08009228_caseD_dc;
    case 100:
      goto switchD_08009228_caseD_dd;
    case 0x65:
      goto switchD_08009228_caseD_de;
    case 0x66:
      goto switchD_08009228_caseD_df;
    case 0x67:
      goto switchD_08009228_caseD_e0;
    case 0x68:
      goto switchD_08009228_caseD_e1;
    case 0x69:
      goto switchD_08009228_caseD_e2;
    case 0x6a:
      goto switchD_08009228_caseD_e3;
    case 0x6b:
      goto switchD_08009228_caseD_e4;
    case 0x6c:
      goto switchD_08009228_caseD_e5;
    case 0x6d:
      goto switchD_08009228_caseD_e6;
    case 0x6e:
      goto switchD_08009228_caseD_e7;
    case 0x6f:
      goto switchD_08009228_caseD_e8;
    case 0x70:
      goto switchD_08009228_caseD_e9;
    case 0x71:
      goto switchD_08009228_caseD_ea;
    case 0x72:
      goto switchD_08009228_caseD_eb;
    case 0x73:
      goto switchD_08009228_caseD_ec;
    case 0x74:
      goto switchD_08009228_caseD_ed;
    case 0x75:
      goto switchD_08009228_caseD_ee;
    case 0x76:
      goto switchD_08009228_caseD_ef;
    case 0x77:
      goto switchD_08009228_caseD_f0;
    case 0x78:
      goto switchD_08009228_caseD_f1;
    case 0x79:
      goto switchD_08009228_caseD_f2;
    case 0x7a:
      goto switchD_08009228_caseD_f3;
    case 0x7b:
      goto switchD_08009228_caseD_f4;
    case 0x7c:
      goto switchD_08009228_caseD_f5;
    case 0x7d:
      goto switchD_08009228_caseD_f6;
    case 0x7e:
      goto switchD_08009228_caseD_f7;
    case 0x7f:
      goto switchD_08009228_caseD_f8;
    case 0x80:
      goto switchD_08009228_caseD_f9;
    case 0x81:
      goto switchD_08009228_caseD_fa;
    case 0x82:
      goto switchD_08009228_caseD_fb;
    case 0x83:
      goto switchD_08009228_caseD_fc;
    case 0x84:
      goto switchD_08009228_caseD_fd;
    case 0x85:
      goto switchD_08009228_caseD_fe;
    case 0x86:
      goto switchD_08009228_caseD_ff;
    case 0x87:
      goto switchD_0800931a_caseD_87;
    case 0x88:
      goto switchD_0800931a_caseD_88;
    case 0x89:
      goto switchD_0800931a_caseD_89;
    case 0x8a:
      goto switchD_0800931a_caseD_8a;
    case 0x8b:
      goto switchD_0800931a_caseD_8b;
    case 0x8c:
      goto switchD_0800931a_caseD_8c;
    case 0x8d:
      goto switchD_0800931a_caseD_8d;
    case 0x8e:
      goto switchD_0800931a_caseD_8e;
    case 0x8f:
      goto switchD_0800931a_caseD_8f;
    case 0x90:
      goto switchD_0800931a_caseD_90;
    case 0x91:
      goto switchD_0800931a_caseD_91;
    case 0x92:
      goto switchD_0800931a_caseD_92;
    case 0x93:
      goto switchD_0800931a_caseD_93;
    case 0x94:
      goto switchD_0800931a_caseD_94;
    case 0x95:
      goto switchD_0800931a_caseD_95;
    case 0x96:
      goto switchD_0800931a_caseD_96;
    case 0x97:
      goto switchD_0800931a_caseD_97;
    case 0x98:
      goto switchD_0800931a_caseD_98;
    case 0x99:
      goto switchD_0800931a_caseD_99;
    case 0x9a:
      goto switchD_0800931a_caseD_9a;
    case 0x9b:
      goto switchD_0800931a_caseD_9b;
    case 0x9c:
      goto switchD_0800931a_caseD_9c;
    case 0x9d:
      goto switchD_0800931a_caseD_9d;
    case 0x9e:
      goto switchD_0800931a_caseD_9e;
    case 0x9f:
      goto switchD_0800931a_caseD_9f;
    case 0xa0:
      goto switchD_0800931a_caseD_a0;
    case 0xa1:
      goto switchD_0800931a_caseD_a1;
    case 0xa2:
      goto switchD_0800931a_caseD_a2;
    case 0xa3:
      goto switchD_0800931a_caseD_a3;
    case 0xa4:
      goto switchD_0800931a_caseD_a4;
    case 0xa5:
      goto switchD_0800931a_caseD_a5;
    case 0xa6:
      goto switchD_0800931a_caseD_a6;
    case 0xa7:
      goto switchD_0800931a_caseD_a7;
    case 0xa8:
      goto switchD_0800931a_caseD_a8;
    case 0xa9:
      goto switchD_0800931a_caseD_a9;
    case 0xaa:
      goto switchD_0800931a_caseD_aa;
    case 0xab:
      goto switchD_0800931a_caseD_ab;
    case 0xac:
      goto switchD_0800931a_caseD_ac;
    case 0xad:
      goto switchD_0800931a_caseD_ad;
    case 0xae:
      goto switchD_0800931a_caseD_ae;
    case 0xaf:
      goto switchD_0800931a_caseD_af;
    case 0xb0:
      goto switchD_0800931a_caseD_b0;
    case 0xb1:
      goto switchD_0800931a_caseD_b1;
    case 0xb2:
      goto switchD_0800931a_caseD_b2;
    case 0xb3:
      goto switchD_0800931a_caseD_b3;
    case 0xb4:
      goto switchD_0800931a_caseD_b4;
    case 0xb5:
      goto switchD_0800931a_caseD_b5;
    case 0xb6:
      goto switchD_0800931a_caseD_b6;
    case 0xb7:
      goto switchD_0800931a_caseD_b7;
    case 0xb8:
      goto switchD_0800931a_caseD_b8;
    case 0xb9:
      goto switchD_0800931a_caseD_b9;
    case 0xba:
      goto switchD_0800931a_caseD_ba;
    case 0xbb:
      goto switchD_0800931a_caseD_bb;
    case 0xbc:
      goto switchD_0800931a_caseD_bc;
    case 0xbd:
      goto switchD_0800931a_caseD_bd;
    case 0xbe:
      goto switchD_0800931a_caseD_be;
    case 0xbf:
      goto switchD_0800931a_caseD_bf;
    case 0xc0:
      goto switchD_0800931a_caseD_c0;
    case 0xc1:
      goto switchD_0800931a_caseD_c1;
    case 0xc2:
      goto switchD_0800931a_caseD_c2;
    case 0xc3:
      goto switchD_0800931a_caseD_c3;
    case 0xc4:
      goto switchD_0800931a_caseD_c4;
    case 0xc5:
      goto switchD_0800931a_caseD_c5;
    case 0xc6:
      goto switchD_0800931a_caseD_c6;
    case 199:
      goto switchD_0800931a_caseD_c7;
    case 200:
      goto switchD_0800931a_caseD_c8;
    case 0xc9:
      goto switchD_0800931a_caseD_c9;
    case 0xca:
      goto switchD_0800931a_caseD_ca;
    case 0xcb:
      goto switchD_0800931a_caseD_cb;
    case 0xcc:
      goto switchD_0800931a_caseD_cc;
    case 0xcd:
      goto switchD_0800931a_caseD_cd;
    case 0xce:
      goto switchD_0800931a_caseD_ce;
    case 0xcf:
      goto switchD_0800931a_caseD_cf;
    case 0xd0:
      goto switchD_0800931a_caseD_d0;
    case 0xd1:
      goto switchD_0800931a_caseD_d1;
    case 0xd2:
      goto switchD_0800931a_caseD_d2;
    case 0xd3:
      goto switchD_0800931a_caseD_d3;
    case 0xd4:
      goto switchD_0800931a_caseD_d4;
    case 0xd5:
      goto switchD_0800931a_caseD_d5;
    case 0xd6:
      goto switchD_0800931a_caseD_d6;
    case 0xd7:
      goto switchD_0800931a_caseD_d7;
    case 0xd8:
      goto switchD_0800931a_caseD_d8;
    case 0xd9:
      goto switchD_0800931a_caseD_d9;
    case 0xda:
      goto switchD_0800931a_caseD_da;
    case 0xdb:
      goto switchD_0800931a_caseD_db;
    case 0xdc:
      goto switchD_0800931a_caseD_dc;
    case 0xdd:
      goto switchD_0800931a_caseD_dd;
    case 0xde:
      goto switchD_0800931a_caseD_de;
    case 0xdf:
      goto switchD_0800931a_caseD_df;
    case 0xe0:
      goto switchD_0800931a_caseD_e0;
    case 0xe1:
      goto switchD_0800931a_caseD_e1;
    case 0xe2:
      goto switchD_0800931a_caseD_e2;
    case 0xe3:
      goto switchD_0800931a_caseD_e3;
    case 0xe4:
      goto switchD_0800931a_caseD_e4;
    case 0xe5:
      goto switchD_0800931a_caseD_e5;
    case 0xe6:
      goto switchD_0800931a_caseD_e6;
    case 0xe7:
      goto switchD_0800931a_caseD_e7;
    case 0xe8:
      goto switchD_0800931a_caseD_e8;
    case 0xe9:
      goto switchD_0800931a_caseD_e9;
    case 0xea:
      goto switchD_0800931a_caseD_ea;
    case 0xeb:
      goto switchD_0800931a_caseD_eb;
    case 0xec:
      goto switchD_0800931a_caseD_ec;
    case 0xed:
      goto switchD_0800931a_caseD_ed;
    case 0xee:
      goto switchD_0800931a_caseD_ee;
    case 0xef:
      goto switchD_0800931a_caseD_ef;
    case 0xf0:
      goto switchD_0800931a_caseD_f0;
    case 0xf1:
      goto switchD_0800931a_caseD_f1;
    case 0xf2:
      goto switchD_0800931a_caseD_f2;
    case 0xf3:
      goto switchD_0800931a_caseD_f3;
    case 0xf4:
      goto switchD_0800931a_caseD_f4;
    case 0xf5:
      goto switchD_0800931a_caseD_f5;
    case 0xf6:
      goto switchD_0800931a_caseD_f6;
    case 0xf7:
      goto switchD_0800931a_caseD_f7;
    case 0xf8:
      goto switchD_0800931a_caseD_f8;
    case 0xf9:
      goto switchD_0800931a_caseD_f9;
    case 0xfa:
      goto switchD_0800931a_caseD_fa;
    case 0xfb:
      goto switchD_0800931a_caseD_fb;
    case 0xfc:
      goto switchD_0800931a_caseD_fc;
    case 0xfd:
switchD_0800931a_caseD_fd:
      *puVar4 = (ushort)puVar2;
      break;
    case 0xfe:
      break;
    case 0xff:
      *(uint *)(puVar2 + 0x34) = unaff_r6;
      uVar3 = 0;
      if (0x4b0 < DAT_20006686 - 0xce4) {
        uVar3 = 2;
        DAT_20006686 = 0x1090;
      }
      if (0x640 < DAT_20006688 - 2000) {
        uVar3 = 2;
        DAT_20006688 = 3000;
      }
      if (0xa6a < DAT_2000668a - 6000) {
        uVar3 = 2;
        DAT_2000668a = 0x2120;
      }
      if (2000 < DAT_2000668c - 4000) {
        uVar3 = 2;
        DAT_2000668c = 6000;
      }
      if (0x4b0 < DAT_200066b6 - 0xce4) {
        uVar3 = 2;
        DAT_200066b6 = 0x109a;
      }
      if (0x640 < DAT_200066b8 - 2000) {
        uVar3 = 2;
        DAT_200066b8 = 0x9c4;
      }
      if (0xa6a < DAT_200066ba - 6000) {
        uVar3 = 2;
        DAT_200066ba = 0x2198;
      }
      if (2000 < DAT_200066bc - 4000) {
        uVar3 = 2;
        DAT_200066bc = 0x12c0;
      }
      if (9 < DAT_200066be - 1) {
        uVar3 = 2;
        DAT_200066be = 7;
      }
      if (0x3b < (int)DAT_200066c0 + 0x3cU) {
        uVar3 = 2;
        DAT_200066c0 = -0x28;
      }
      if (0x316 < DAT_200066c4 - 0xab4) {
        uVar3 = 2;
        DAT_200066c4 = 0xcd0;
      }
      if (0x316 < DAT_200066c6 - 0xab4) {
        uVar3 = 2;
        DAT_200066c6 = 0xd02;
      }
      if (600 < (int)DAT_200066c8 - 0xa46U) {
        uVar3 = 2;
        DAT_200066c8 = 0xaa0;
      }
      if (0x44c < (int)DAT_200066ca - 0x97eU) {
        uVar3 = 2;
        DAT_200066ca = 0x9e2;
      }
      if (1000 < (int)DAT_200066ce - 0xaaaU) {
        uVar3 = 2;
        DAT_200066ce = 0xd66;
      }
      if (3000 < DAT_200001b0 - 2000) {
        uVar3 = 2;
        DAT_200001b0 = 0xed8;
      }
      if (0x5a < DAT_200001b2 - 10) {
        uVar3 = 2;
        DAT_200001b2 = 0x32;
      }
      if (0xd05 < DAT_200002e8 - 0x14d5) {
        uVar3 = 2;
        DAT_200002e8 = 0x2120;
      }
      if (3000 < DAT_20000350 - 2000) {
        uVar3 = 2;
        DAT_20000350 = 0x9c4;
      }
      return CONCAT44(&DAT_20000350,uVar3);
    }
    goto switchD_0800931a_caseD_fe;
  case 0x74:
    goto switchD_08009228_caseD_74;
  case 0x75:
    bVar11 = 0x8009319 < unaff_r7;
    goto switchD_08009228_caseD_76;
  case 0x77:
    goto switchD_08009228_caseD_77;
  case 0x78:
  case 0x79:
    goto switchD_08009228_caseD_79;
  case 0x7a:
    goto switchD_08009228_caseD_7a;
  case 0x7b:
    goto switchD_08009228_caseD_7b;
  case 0x7c:
    goto switchD_08009228_caseD_7c;
  case 0x7d:
    goto switchD_08009228_caseD_7d;
  case 0x7e:
    goto switchD_08009228_caseD_7e;
  case 0x7f:
    goto switchD_08009228_caseD_7f;
  case 0x80:
    goto switchD_08009228_caseD_80;
  case 0x81:
    goto switchD_08009228_caseD_81;
  case 0x82:
    goto switchD_08009228_caseD_82;
  case 0x83:
    goto switchD_08009228_caseD_83;
  case 0x84:
    goto switchD_08009228_caseD_84;
  case 0x85:
    goto switchD_08009228_caseD_85;
  case 0x86:
    goto switchD_08009228_caseD_86;
  case 0x87:
    goto switchD_08009228_caseD_87;
  case 0x88:
    goto switchD_08009228_caseD_88;
  case 0x89:
    goto switchD_08009228_caseD_89;
  case 0x8a:
    goto switchD_08009228_caseD_8a;
  case 0x8b:
    goto switchD_08009228_caseD_8b;
  case 0x8c:
    goto switchD_08009228_caseD_8c;
  case 0x8d:
    goto switchD_08009228_caseD_8d;
  case 0x8e:
    goto switchD_08009228_caseD_8e;
  case 0x8f:
    goto switchD_08009228_caseD_8f;
  case 0x90:
    goto switchD_08009228_caseD_90;
  case 0x91:
    goto switchD_08009228_caseD_91;
  case 0x92:
    goto switchD_08009228_caseD_92;
  case 0x93:
    goto switchD_08009228_caseD_93;
  case 0x94:
    goto switchD_08009228_caseD_94;
  case 0x95:
    goto switchD_08009228_caseD_95;
  case 0x96:
    goto switchD_08009228_caseD_96;
  case 0x97:
    goto switchD_08009228_caseD_97;
  case 0x98:
    goto switchD_08009228_caseD_98;
  case 0x99:
    goto switchD_08009228_caseD_99;
  case 0x9a:
    goto switchD_08009228_caseD_9a;
  case 0x9b:
    goto switchD_08009228_caseD_9b;
  case 0x9c:
    goto switchD_08009228_caseD_9c;
  case 0x9d:
    goto switchD_08009228_caseD_9d;
  case 0x9e:
    goto switchD_08009228_caseD_9e;
  case 0x9f:
    goto switchD_08009228_caseD_9f;
  case 0xa0:
    goto switchD_08009228_caseD_a0;
  case 0xa1:
    goto switchD_08009228_caseD_a1;
  case 0xa2:
    goto switchD_08009228_caseD_a2;
  case 0xa3:
    goto switchD_08009228_caseD_a3;
  case 0xa4:
    goto switchD_08009228_caseD_a4;
  case 0xa5:
    goto switchD_08009228_caseD_a5;
  case 0xa6:
    goto switchD_08009228_caseD_a6;
  case 0xa7:
    goto switchD_08009228_caseD_a7;
  case 0xa8:
    goto switchD_08009228_caseD_a8;
  case 0xa9:
    goto switchD_08009228_caseD_a9;
  case 0xaa:
    goto switchD_08009228_caseD_aa;
  case 0xab:
    goto switchD_08009228_caseD_ab;
  case 0xac:
    goto switchD_08009228_caseD_ac;
  case 0xad:
    goto switchD_08009228_caseD_ad;
  case 0xae:
    goto switchD_08009228_caseD_ae;
  case 0xaf:
    goto switchD_08009228_caseD_af;
  case 0xb0:
    goto switchD_08009228_caseD_b0;
  case 0xb1:
    goto switchD_08009228_caseD_b1;
  case 0xb2:
    goto switchD_08009228_caseD_b2;
  case 0xb3:
    goto switchD_08009228_caseD_b3;
  case 0xb4:
    goto switchD_08009228_caseD_b4;
  case 0xb5:
    goto switchD_08009228_caseD_b5;
  case 0xb6:
    goto switchD_08009228_caseD_b6;
  case 0xb7:
    goto switchD_08009228_caseD_b7;
  case 0xb8:
    goto switchD_08009228_caseD_b8;
  case 0xb9:
    goto switchD_08009228_caseD_b9;
  case 0xba:
    goto switchD_08009228_caseD_ba;
  case 0xbb:
    goto switchD_08009228_caseD_bb;
  case 0xbc:
    goto switchD_08009228_caseD_bc;
  case 0xbd:
    goto switchD_08009228_caseD_bd;
  case 0xbe:
    goto switchD_08009228_caseD_be;
  case 0xbf:
    goto switchD_08009228_caseD_bf;
  case 0xc0:
    goto switchD_08009228_caseD_c0;
  case 0xc1:
    goto switchD_08009228_caseD_c1;
  case 0xc2:
    goto switchD_08009228_caseD_c2;
  case 0xc3:
    goto switchD_08009228_caseD_c3;
  case 0xc4:
    goto switchD_08009228_caseD_c4;
  case 0xc5:
    goto switchD_08009228_caseD_c5;
  case 0xc6:
    goto switchD_08009228_caseD_c6;
  case 199:
    goto switchD_08009228_caseD_c7;
  case 200:
    goto switchD_08009228_caseD_c8;
  case 0xc9:
    goto switchD_08009228_caseD_c9;
  case 0xca:
    goto switchD_08009228_caseD_ca;
  case 0xcb:
    goto switchD_08009228_caseD_cb;
  case 0xcc:
    goto switchD_08009228_caseD_cc;
  case 0xcd:
    goto switchD_08009228_caseD_cd;
  case 0xce:
    goto switchD_08009228_caseD_ce;
  case 0xcf:
    goto switchD_08009228_caseD_cf;
  case 0xd0:
    goto switchD_08009228_caseD_d0;
  case 0xd1:
    goto switchD_08009228_caseD_d1;
  case 0xd2:
    goto switchD_08009228_caseD_d2;
  case 0xd3:
    goto switchD_08009228_caseD_d3;
  case 0xd4:
    goto switchD_08009228_caseD_d4;
  case 0xd5:
    goto switchD_08009228_caseD_d5;
  case 0xd6:
    goto switchD_08009228_caseD_d6;
  case 0xd7:
    goto switchD_08009228_caseD_d7;
  case 0xd8:
    goto switchD_08009228_caseD_d8;
  case 0xd9:
    goto switchD_08009228_caseD_d9;
  case 0xda:
    goto switchD_08009228_caseD_da;
  case 0xdb:
    goto switchD_08009228_caseD_db;
  case 0xdc:
    goto switchD_08009228_caseD_dc;
  case 0xdd:
    goto switchD_08009228_caseD_dd;
  case 0xde:
    goto switchD_08009228_caseD_de;
  case 0xdf:
    goto switchD_08009228_caseD_df;
  case 0xe0:
    goto switchD_08009228_caseD_e0;
  case 0xe1:
    goto switchD_08009228_caseD_e1;
  case 0xe2:
    goto switchD_08009228_caseD_e2;
  case 0xe3:
    goto switchD_08009228_caseD_e3;
  case 0xe4:
    goto switchD_08009228_caseD_e4;
  case 0xe5:
    goto switchD_08009228_caseD_e5;
  case 0xe6:
    goto switchD_08009228_caseD_e6;
  case 0xe7:
    goto switchD_08009228_caseD_e7;
  case 0xe8:
    goto switchD_08009228_caseD_e8;
  case 0xe9:
    goto switchD_08009228_caseD_e9;
  case 0xea:
    goto switchD_08009228_caseD_ea;
  case 0xeb:
    goto switchD_08009228_caseD_eb;
  case 0xec:
    goto switchD_08009228_caseD_ec;
  case 0xed:
    goto switchD_08009228_caseD_ed;
  case 0xee:
    goto switchD_08009228_caseD_ee;
  case 0xef:
    goto switchD_08009228_caseD_ef;
  case 0xf0:
    goto switchD_08009228_caseD_f0;
  case 0xf1:
    goto switchD_08009228_caseD_f1;
  case 0xf2:
    goto switchD_08009228_caseD_f2;
  case 0xf3:
    goto switchD_08009228_caseD_f3;
  case 0xf4:
    goto switchD_08009228_caseD_f4;
  case 0xf5:
    goto switchD_08009228_caseD_f5;
  case 0xf6:
    goto switchD_08009228_caseD_f6;
  case 0xf7:
    goto switchD_08009228_caseD_f7;
  case 0xf8:
    goto switchD_08009228_caseD_f8;
  case 0xf9:
    goto switchD_08009228_caseD_f9;
  case 0xfa:
    goto switchD_08009228_caseD_fa;
  case 0xfb:
    goto switchD_08009228_caseD_fb;
  case 0xfc:
    goto switchD_08009228_caseD_fc;
  case 0xfd:
    goto switchD_08009228_caseD_fd;
  case 0xfe:
    goto switchD_08009228_caseD_fe;
  case 0xff:
    goto switchD_08009228_caseD_ff;
  }
  puVar2 = (ushort *)FUN_08014560(puVar2,puVar4);
switchD_08009228_caseD_67:
  puVar4 = (ushort *)0x449f4000;
switchD_08009228_caseD_68:
  puVar2 = (ushort *)FUN_08014560(puVar2,puVar4);
switchD_08009228_caseD_6a:
  puVar4 = (ushort *)0x43890000;
switchD_08009228_caseD_6b:
  FUN_08004464(puVar2,puVar4);
switchD_08009228_caseD_6d:
  puVar2 = (ushort *)FUN_08004610();
switchD_08009228_caseD_6f:
  puVar4 = &DAT_200065ac;
switchD_08009228_caseD_70:
  *puVar4 = (ushort)puVar2;
switchD_08009228_caseD_71:
  return *(ulonglong *)ppuVar12;
switchD_0800931a_caseD_f8:
  puVar4 = &DAT_20000352;
switchD_0800931a_caseD_f9:
  param_3 = (ushort *)(uint)*puVar4;
switchD_0800931a_caseD_fa:
  bVar10 = param_3 == (ushort *)0x1;
switchD_0800931a_caseD_fb:
  if (!bVar10) {
switchD_0800931a_caseD_fc:
    puVar2 = (ushort *)0x1;
    goto switchD_0800931a_caseD_fd;
  }
switchD_0800931a_caseD_fe:
  return CONCAT44(puVar4,puVar2);
}



/* ==== 080092c0 caseD_4a ==== */

void switchD_08009228::caseD_4a(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040060) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 08009324 caseD_7c ==== */

void switchD_08009228::caseD_7c(int param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = param_1 * 0x7a;
  (&DAT_2000660c)[iVar1] = 0;
  (&DAT_2000660d)[iVar1] = 0;
  DAT_2000660d = DAT_2000660d + DAT_200001ec;
  for (uVar2 = 0; uVar2 < (byte)(&DAT_2000660d)[iVar1]; uVar2 = uVar2 + 1 & 0xff) {
    *(undefined2 *)(&DAT_2000660c + uVar2 * 2 + iVar1 + 2) = 0;
  }
  (&DAT_2000664e)[iVar1] = 8;
  uVar2 = 0;
  do {
    if (uVar2 < 4) {
      *(undefined2 *)(&DAT_2000660c + uVar2 * 2 + iVar1 + 0x44) = 0xaaa;
    }
    else {
      *(undefined2 *)(&DAT_2000660c + uVar2 * 2 + iVar1 + 0x44) = 0;
    }
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < (byte)(&DAT_2000664e)[iVar1]);
  (&DAT_20006664)[param_1 * 0x3d] = 0;
  (&DAT_20006666)[param_1 * 0x3d] = 0;
  (&DAT_20006668)[param_1 * 0x3d] = 0;
  (&DAT_2000666a)[iVar1] = 3;
  (&DAT_2000666c)[param_1 * 0x3d] = 0;
  (&DAT_2000666e)[param_1 * 0x3d] = 0;
  (&DAT_20006670)[param_1 * 0x3d] = 0;
  (&DAT_20006672)[iVar1] = 0;
  (&DAT_20006673)[iVar1] = 0;
  (&DAT_20006674)[iVar1] = 0;
  (&DAT_20006675)[iVar1] = 0;
  (&DAT_20006676)[iVar1] = 0;
  (&DAT_20006677)[iVar1] = 0;
  (&DAT_20006678)[iVar1] = 0;
  (&DAT_2000667a)[param_1 * 0x3d] = 0;
  DAT_200065ac = 0;
  return;
}



/* ==== 080093d8 caseD_d6 ==== */

bool switchD_08009228::caseD_d6(void)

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
  
  bVar21 = 9 < DAT_2000668e - 1;
  if (bVar21) {
    DAT_2000668e = 6;
  }
  bVar22 = 0x31 < (int)DAT_20006690 + 0x32U;
  if (bVar22) {
    DAT_20006690 = -0x23;
  }
  bVar1 = DAT_20006692 != 0xcbc;
  if (bVar1) {
    DAT_20006692 = 0xcbc;
  }
  bVar2 = DAT_20006694 != 0xcd0;
  if (bVar2) {
    DAT_20006694 = 0xcd0;
  }
  bVar3 = DAT_20006696 != 0xac8;
  if (bVar3) {
    DAT_20006696 = 0xac8;
  }
  bVar4 = DAT_20006698 != 0xa46;
  if (bVar4) {
    DAT_20006698 = 0xa46;
  }
  bVar5 = DAT_2000669a != 0xd66;
  if (bVar5) {
    DAT_2000669a = 0xd66;
  }
  bVar6 = DAT_2000669c != 0xd34;
  if (bVar6) {
    DAT_2000669c = 0xd34;
  }
  bVar7 = DAT_2000669e != 0x9e2;
  if (bVar7) {
    DAT_2000669e = 0x9e2;
  }
  bVar8 = DAT_200066cc != 0xd98;
  if (bVar8) {
    DAT_200066cc = 0xd98;
  }
  bVar9 = DAT_200066d0 != 0x97e;
  if (bVar9) {
    DAT_200066d0 = 0x97e;
  }
  bVar23 = 0x6d < (int)DAT_200066c2 + 0x6eU;
  if (bVar23) {
    DAT_200066c2 = -100;
  }
  bVar10 = DAT_20000320 != '\x14';
  if (bVar10) {
    DAT_20000320 = '\x14';
  }
  bVar11 = DAT_20000321 != 'P';
  if (bVar11) {
    DAT_20000321 = 'P';
  }
  bVar12 = DAT_20000322 != '\x1e';
  if (bVar12) {
    DAT_20000322 = '\x1e';
  }
  bVar13 = DAT_20000323 != 'P';
  if (bVar13) {
    DAT_20000323 = 'P';
  }
  bVar14 = DAT_20000324 != '\x1e';
  if (bVar14) {
    DAT_20000324 = '\x1e';
  }
  bVar15 = DAT_20000325 != '\x14';
  if (bVar15) {
    DAT_20000325 = '\x14';
  }
  bVar16 = DAT_20000326 != '\x03';
  if (bVar16) {
    DAT_20000326 = '\x03';
  }
  bVar17 = DAT_20000327 != '$';
  if (bVar17) {
    DAT_20000327 = '$';
  }
  bVar18 = DAT_200001d2 != '\n';
  if (bVar18) {
    DAT_200001d2 = '\n';
  }
  bVar19 = DAT_200002e6 != 100;
  if (bVar19) {
    DAT_200002e6 = 100;
  }
  bVar20 = DAT_20000352 != 1;
  if (bVar20) {
    DAT_20000352 = 1;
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



/* ==== 0800953c FUN_0800953c ==== */

undefined4 FUN_0800953c(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (0x4b0 < DAT_20006686 - 0xce4) {
    uVar1 = 2;
    DAT_20006686 = 0x1090;
  }
  if (0x640 < DAT_20006688 - 2000) {
    uVar1 = 2;
    DAT_20006688 = 3000;
  }
  if (0xa6a < DAT_2000668a - 6000) {
    uVar1 = 2;
    DAT_2000668a = 0x2120;
  }
  if (2000 < DAT_2000668c - 4000) {
    uVar1 = 2;
    DAT_2000668c = 6000;
  }
  if (0x4b0 < DAT_200066b6 - 0xce4) {
    uVar1 = 2;
    DAT_200066b6 = 0x109a;
  }
  if (0x640 < DAT_200066b8 - 2000) {
    uVar1 = 2;
    DAT_200066b8 = 0x9c4;
  }
  if (0xa6a < DAT_200066ba - 6000) {
    uVar1 = 2;
    DAT_200066ba = 0x2198;
  }
  if (2000 < DAT_200066bc - 4000) {
    uVar1 = 2;
    DAT_200066bc = 0x12c0;
  }
  if (9 < DAT_200066be - 1) {
    uVar1 = 2;
    DAT_200066be = 7;
  }
  if (0x3b < (int)DAT_200066c0 + 0x3cU) {
    uVar1 = 2;
    DAT_200066c0 = -0x28;
  }
  if (0x316 < DAT_200066c4 - 0xab4) {
    uVar1 = 2;
    DAT_200066c4 = 0xcd0;
  }
  if (0x316 < DAT_200066c6 - 0xab4) {
    uVar1 = 2;
    DAT_200066c6 = 0xd02;
  }
  if (600 < (int)DAT_200066c8 - 0xa46U) {
    uVar1 = 2;
    DAT_200066c8 = 0xaa0;
  }
  if (0x44c < (int)DAT_200066ca - 0x97eU) {
    uVar1 = 2;
    DAT_200066ca = 0x9e2;
  }
  if (1000 < (int)DAT_200066ce - 0xaaaU) {
    uVar1 = 2;
    DAT_200066ce = 0xd66;
  }
  if (3000 < DAT_200001b0 - 2000) {
    uVar1 = 2;
    DAT_200001b0 = 0xed8;
  }
  if (0x5a < DAT_200001b2 - 10) {
    uVar1 = 2;
    DAT_200001b2 = 0x32;
  }
  if (0xd05 < DAT_200002e8 - 0x14d5) {
    uVar1 = 2;
    DAT_200002e8 = 0x2120;
  }
  if (3000 < DAT_20000350 - 2000) {
    uVar1 = 2;
    DAT_20000350 = 0x9c4;
  }
  return uVar1;
}



/* ==== 08009708 FUN_08009708 ==== */

void FUN_08009708(void)

{
  DAT_200001d5 = 0;
  DAT_200001d4 = 0;
  DAT_200001e8 = 0;
  DAT_200001d0 = 0;
  return;
}



/* ==== 0800971c FUN_0800971c ==== */

void FUN_0800971c(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = 0xc0;
  }
  else {
    iVar1 = 0x240;
  }
  DAT_20006686 = FUN_08007388(iVar1 + 2);
  DAT_200066b6 = FUN_08007388(iVar1 + 4);
  DAT_200066a0 = FUN_08007388(iVar1 + 6);
  DAT_20000320 = FUN_08007388(iVar1 + 8);
  DAT_20006688 = FUN_08007388(iVar1 + 10);
  DAT_200066b8 = FUN_08007388(iVar1 + 0xc);
  DAT_200066a2 = FUN_08007388(iVar1 + 0xe);
  DAT_20000321 = FUN_08007388(iVar1 + 0x10);
  DAT_2000668a = FUN_08007388(iVar1 + 0x12);
  DAT_200066ba = FUN_08007388(iVar1 + 0x14);
  DAT_200066a4 = FUN_08007388(iVar1 + 0x16);
  DAT_20000322 = FUN_08007388(iVar1 + 0x18);
  DAT_2000668c = FUN_08007388(iVar1 + 0x1a);
  DAT_200066bc = FUN_08007388(iVar1 + 0x1c);
  DAT_200066a6 = FUN_08007388(iVar1 + 0x1e);
  DAT_20000323 = FUN_08007388(iVar1 + 0x20);
  DAT_2000668e = FUN_08007388(iVar1 + 0x22);
  DAT_200066be = FUN_08007388(iVar1 + 0x24);
  DAT_20000324 = FUN_08007388(iVar1 + 0x26);
  DAT_20006690 = FUN_08007388(iVar1 + 0x28);
  DAT_200066c0 = FUN_08007388(iVar1 + 0x2a);
  DAT_20000325 = FUN_08007388(iVar1 + 0x2c);
  DAT_20006692 = FUN_08007388(iVar1 + 0x2e);
  DAT_200066c4 = FUN_08007388(iVar1 + 0x30);
  DAT_200066a8 = FUN_08007388(iVar1 + 0x32);
  DAT_20006694 = FUN_08007388(iVar1 + 0x34);
  DAT_200066c6 = FUN_08007388(iVar1 + 0x36);
  DAT_200066aa = FUN_08007388(iVar1 + 0x38);
  DAT_20006696 = FUN_08007388(iVar1 + 0x3a);
  DAT_200066c8 = FUN_08007388(iVar1 + 0x3c);
  DAT_200066ac = FUN_08007388(iVar1 + 0x3e);
  DAT_20006698 = FUN_08007388(iVar1 + 0x40);
  DAT_200066ca = FUN_08007388(iVar1 + 0x42);
  DAT_200066ae = FUN_08007388(iVar1 + 0x44);
  DAT_2000669a = FUN_08007388(iVar1 + 0x46);
  DAT_200066cc = FUN_08007388(iVar1 + 0x48);
  DAT_200066b0 = FUN_08007388(iVar1 + 0x4a);
  DAT_2000669c = FUN_08007388(iVar1 + 0x4c);
  DAT_2000669e = FUN_08007388(iVar1 + 0x4e);
  DAT_200066c2 = FUN_08007388(iVar1 + 0x50);
  if (0 < DAT_200066c2) {
    DAT_200066c2 = -DAT_200066c2;
  }
  DAT_20000326 = FUN_08007388(iVar1 + 0x52);
  DAT_20000327 = FUN_08007388(iVar1 + 0x54);
  DAT_20000350 = FUN_08007388(iVar1 + 100);
  DAT_20000352 = FUN_08007388(iVar1 + 0x66);
  DAT_200001b0 = FUN_08007388(iVar1 + 0x68);
  DAT_200001b2 = FUN_08007388(iVar1 + 0x6a);
  DAT_200002e8 = FUN_08007388(iVar1 + 0x6c);
  DAT_200002e6 = FUN_08007388(iVar1 + 0x6e);
  DAT_200066ce = FUN_08007388(iVar1 + 0x70);
  DAT_200066b2 = FUN_08007388(iVar1 + 0x72);
  DAT_200066d0 = FUN_08007388(iVar1 + 0x74);
  DAT_200066b4 = FUN_08007388(iVar1 + 0x76);
  DAT_200001d2 = FUN_08007388(iVar1 + 0x92);
  return;
}



/* ==== 08009990 FUN_08009990 ==== */

undefined4 FUN_08009990(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08007966();
  if (iVar1 != 0) {
    FUN_08007918(100);
    iVar1 = FUN_080079e8();
    if (iVar1 != 0) {
      FUN_08007918(param_1);
      FUN_080079e8();
      FUN_08007966();
      FUN_08007918(0x65);
      FUN_080079e8();
      uVar2 = FUN_080078c8();
      FUN_0800783e();
      FUN_080079b4();
      return uVar2;
    }
  }
  FUN_080079b4();
  return 0;
}



/* ==== 080099dc thunk_FUN_080099e2 ==== */

void thunk_FUN_080099e2(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  for (; param_1 < param_2; param_1 = param_1 + 1) {
    *param_3 = *param_1;
    param_3 = param_3 + 1;
  }
  return;
}



/* ==== 080099e2 FUN_080099e2 ==== */

void FUN_080099e2(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  for (; param_1 < param_2; param_1 = param_1 + 1) {
    *param_3 = *param_1;
    param_3 = param_3 + 1;
  }
  return;
}



/* ==== 080099e8 FUN_080099e8 ==== */

void FUN_080099e8(void)

{
  disableIRQinterrupts();
  DAT_200001c4 = FUN_08009990(0x60);
  DAT_200001c5 = FUN_08009990(0x50);
  DAT_200001c6 = FUN_08009990(0x40);
  DAT_200001c7 = FUN_08009990(0x20);
  DAT_200001c8 = FUN_08009990(0x10);
  DAT_200001c9 = FUN_08009990(0);
  enableIRQinterrupts();
  return;
}



/* ==== 08009a28 FUN_08009a28 ==== */

void FUN_08009a28(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    DAT_200001d5 = FUN_08007388(2);
    DAT_200001d4 = FUN_08007388(4);
    FUN_08007388(6);
    DAT_200001dc = FUN_08004698();
    FUN_08007388(8);
    DAT_200001e4 = FUN_08004698();
    DAT_200001d6 = FUN_08007388(10);
    DAT_200001d8 = FUN_08007388(0xc);
    FUN_0800af00(0x3ee,DAT_200001e0);
    DAT_200001d0 = FUN_08007388(0x10);
    DAT_200001fe = FUN_08007388(0x14);
    DAT_20000242 = FUN_08007388(0x16);
    DAT_200001d3 = FUN_08007388(0x18);
    DAT_20000340 = FUN_08007388(0x1c);
    DAT_200001ee = FUN_08007388(0x1e);
    DAT_200001f2 = FUN_08007388(0x20);
    DAT_20000348 = FUN_08007360(0x24);
    DAT_2000034c = FUN_08007360(0x28);
    DAT_200002f8 = FUN_08007360(0x2c);
    DAT_200001ec = FUN_08007388(0x32);
    FUN_08007334(0x3c,&DAT_200003a9,0x14);
    DAT_200066da = FUN_08007388(100);
    DAT_200066d8 = FUN_08007388(0x66);
    DAT_200066d6 = FUN_08007388(0x68);
    DAT_200066d4 = FUN_08007388(0x6a);
    DAT_200066d2 = FUN_08007388(0x6c);
    FUN_08007360(0x6e);
    DAT_200065b8 = FUN_08004610();
    uVar1 = FUN_08004698();
    FUN_080073dc(0x6e,uVar1);
    DAT_200065c0 = FUN_08007388(0x76);
    DAT_200065c2 = FUN_08007354(0x78);
    DAT_200065c3 = FUN_08007354(0x79);
    DAT_200065c4 = FUN_08007354(0x7a);
    DAT_200065c5 = 0xbb;
    DAT_200065ca = FUN_08007388(0x7c);
    DAT_20006608 = FUN_08007388(0x80);
    DAT_200065c5 = FUN_08007354(0x7b);
  }
  if (DAT_200001e4 < 0x3f800000) {
    DAT_200001e4 = 0x448c6000;
  }
  if (DAT_200001d8 == 0) {
    DAT_200001d8 = 1000;
  }
  FUN_08007644(0x3ee,&DAT_200001e0);
  if ((int)(uint)DAT_200001d8 < (int)DAT_200001e0) {
    DAT_200001e0 = (uint)DAT_200001d8;
    FUN_0800af00(0x3ee);
  }
  if (0x15 < DAT_200001d3 - 0x4b) {
    DAT_200001d3 = 0x60;
  }
  if (400 < DAT_20000340 - 0xb86) {
    DAT_20000340 = 0xce4;
  }
  if (100 < DAT_200001ee - 0xcb2) {
    DAT_200001ee = 0xce4;
  }
  if (100 < DAT_200001f2 - 0xcb2) {
    DAT_200001f2 = 0xce4;
  }
  if (0x1600000 < DAT_2000034c + 0xc1000000U) {
    DAT_2000034c = 0x3f800000;
  }
  if (0xc00000 < DAT_20000348 + 0xc1000000U) {
    DAT_20000348 = 0x3f800000;
  }
  if (0x1b00000 < DAT_200002f8 + 0xc1000000U) {
    DAT_200002f8 = 0x3f800000;
  }
  DAT_200001ec = 0x14;
  if (DAT_200001d6 < 0x385) {
    if ((DAT_200001d6 < 2) && (1800000 < DAT_200065b8)) {
      DAT_200065b8 = 0;
    }
  }
  else {
    DAT_200001d6 = 10;
  }
  if (0x6b < DAT_200065bc - 0x203d) {
    DAT_200065bc = 0x203d;
  }
  if (DAT_200065c5 != -0x45) {
    DAT_200065c0 = 0;
    DAT_200065c2 = 0;
    DAT_200065c3 = 0;
    DAT_200065c4 = 0;
    DAT_200065c5 = -0x45;
  }
  if (0xf5 < DAT_200065ca - 10) {
    DAT_200065ca = 10;
  }
  if (2000 < DAT_20006608) {
    DAT_20006608 = 300;
  }
  return;
}



/* ==== 08009cc0 FUN_08009cc0 ==== */

undefined4 FUN_08009cc0(void)

{
  int iVar1;
  ushort uVar2;
  
  FUN_08009f50();
  FUN_08009f90();
  FUN_0800aea4(8);
  FUN_08009f44();
  FUN_0800aea4(8);
  for (uVar2 = 0; (iVar1 = FUN_080091fc(3,8), iVar1 != 0 && (uVar2 < 100)); uVar2 = uVar2 + 1) {
  }
  if (uVar2 == 100) {
    return 0;
  }
  FUN_08009f50();
  FUN_0800aea4(8);
  return 1;
}



/* ==== 08009d08 FUN_08009d08 ==== */

void FUN_08009d08(void)

{
  undefined2 uVar1;
  short sVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined *puVar5;
  bool bVar6;
  bool bVar7;
  
  if (DAT_200001f4 == '\0') {
    if ((DAT_200001f8 == DAT_200002d5) && ((DAT_200002d6 & 0x7f) == DAT_200001f9)) {
      if ((DAT_200002d9 & 0x7f) == DAT_200001fa) {
        if (((DAT_200002da & 0x7f) == DAT_200001fb) && (DAT_200001fc == DAT_200002db)) goto LAB_08009d78;
        DAT_200001fb = DAT_200002da & 0x7f;
        DAT_200001fc = DAT_200002db;
      }
      else {
        DAT_200001fa = DAT_200002d9 & 0x7f;
      }
    }
    else {
      DAT_200001f8 = DAT_200002d5;
      DAT_200001f9 = DAT_200002d6 & 0x7f;
    }
    DAT_200001f4 = '\x01';
  }
LAB_08009d78:
  FUN_080106d4(&DAT_200001fe,0);
  FUN_08010194();
  uVar3 = FUN_08011f08();
  bVar6 = false;
  bVar7 = (uVar3 & 0x7fffffff) == 0;
  FUN_0801450c(uVar3 & 0x7fffffff,0x447a0000);
  if ((bVar6 && !bVar7) && (DAT_20006d15 != '\0')) {
    uVar4 = FUN_0800b054(0x14,0,100);
    FUN_0800b0a4(0x13,uVar4);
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
      FUN_08014668(uVar4,uVar3);
      sVar2 = FUN_080045c4();
      if ((int)sVar2 + 2000U < 0xfa1) {
        return;
      }
      FUN_08010e3c(10);
      FUN_080106d4(&DAT_200001fe,0);
    }
  }
  return;
}



/* ==== 08009e44 FUN_08009e44 ==== */

undefined4 FUN_08009e44(uint param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  char cVar4;
  undefined1 auStack_20 [20];
  
  if ((param_1 < 0xc1) && (param_1 == 0x6e)) {
    uVar1 = FUN_08004698(DAT_200065b8);
    FUN_080073dc(0x6e,uVar1);
    uVar1 = FUN_08004698(DAT_200065b8);
    cVar4 = '\0';
    uVar2 = FUN_08007360();
    FUN_080144b8(uVar2,uVar1);
    if (cVar4 == '\0') {
      return 1;
    }
    return 0;
  }
  if (param_1 == 0x76) {
    FUN_08007408(0x76,DAT_200065c0);
    iVar3 = FUN_08007388(0x76);
    if (iVar3 == DAT_200065c0) {
      return 0;
    }
  }
  else {
    if (param_1 != 0x3c) {
      return 0;
    }
    FUN_08007394(0x3c,&DAT_200003a9,0x14);
    FUN_0800360c(auStack_20,&DAT_200003a9,0x14);
    iVar3 = FUN_08003480(auStack_20,&DAT_200003a9,0x14);
    if (iVar3 == 0) {
      return 0;
    }
  }
  return 1;
}



/* ==== 08009ed0 FUN_08009ed0 ==== */

void FUN_08009ed0(void)

{
  uint uVar1;
  
  FUN_08009fcc();
  uVar1 = 0;
  do {
    (&DAT_200001bc)[uVar1] = 0;
    DAT_200001b8 = 0;
    DAT_200001c0 = 0;
    DAT_200003f9 = 0;
    DAT_200003ff = 0;
    DAT_20000405 = 0;
    uVar1 = uVar1 + 1 & 0xff;
    DAT_2000040b = 0;
  } while (uVar1 < 2);
  FUN_080113ec(0,&DAT_200003f8,0x20);
  return;
}



/* ==== 08009f10 FUN_08009f10 ==== */

void FUN_08009f10(int param_1)

{
  (&DAT_20006c7c)[param_1 * 8] = 0;
  (&DAT_20006c7d)[param_1 * 8] = 0;
  return;
}



/* ==== 08009f24 FUN_08009f24 ==== */

void FUN_08009f24(undefined4 param_1,undefined4 param_2)

{
  int extraout_r3;
  
  FUN_0800780a(param_2,&DAT_200003a7,param_2,param_1);
  *(undefined1 *)(extraout_r3 + 7) = DAT_200003a7;
  *(undefined1 *)(extraout_r3 + 8) = DAT_200003a8;
  return;
}



/* ==== 08009f44 FUN_08009f44 ==== */

void FUN_08009f44(void)

{
  switchD_08009228::caseD_4a(3,7);
  return;
}



/* ==== 08009f50 FUN_08009f50 ==== */

void FUN_08009f50(void)

{
  FUN_080091e8(3,7);
  return;
}



/* ==== 08009f5c FUN_08009f5c ==== */

undefined4 FUN_08009f5c(void)

{
  uint uVar1;
  
  uVar1 = (DAT_20000412 & 0x3f) >> 4;
  if (uVar1 == 1) {
    return 500;
  }
  if (uVar1 == 2) {
    return 900;
  }
  if ((~(DAT_20000412 >> 4) & 3) == 0) {
    return 0x640;
  }
  return 400;
}



/* ==== 08009f90 FUN_08009f90 ==== */

void FUN_08009f90(void)

{
  FUN_08009214(3,8,0);
  return;
}



/* ==== 08009f9e FUN_08009f9e ==== */

void FUN_08009f9e(void)

{
  FUN_08009214(3,8,4);
  switchD_08009228::caseD_4a(3,8);
  return;
}



/* ==== 08009fb4 FUN_08009fb4 ==== */

void FUN_08009fb4(void)

{
  FUN_08009214(3,8,4);
  FUN_080091e8(3,8);
  return;
}



/* ==== 08009fcc FUN_08009fcc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08009fcc(void)

{
  _DAT_40040052 = _DAT_40040052 & 0xffbf;
  _DAT_40040012 = _DAT_40040012 & 0xffbf;
  _DAT_40040054 = _DAT_40040054 & 0xfffc;
  _DAT_40040014 = _DAT_40040014 & 0xfffc;
  FUN_08009214(2,2,1);
  return;
}



/* ==== 0800a010 FUN_0800a010 ==== */

uint FUN_0800a010(uint param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  byte bVar3;
  
  uVar2 = 0;
  bVar3 = 0;
  do {
    FUN_080091e8(2,0);
    if ((int)(param_1 << 0x18) < 0) {
      switchD_08009228::caseD_4a(2,1);
    }
    else {
      FUN_080091e8(2,1);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08010e5c(param_2);
    switchD_08009228::caseD_4a(2,0);
    uVar2 = (uVar2 & 0x7f) * 2;
    iVar1 = FUN_080091fc(2);
    if (iVar1 != 0) {
      uVar2 = uVar2 + 1;
    }
    FUN_08010e5c(param_2);
    bVar3 = bVar3 + 1;
  } while (bVar3 < 8);
  return uVar2;
}



/* ==== 0800a070 vec-5_0800a070 ==== */

void vec_5_0800a070(void)

{
  return;
}



/* ==== 0800a228 FUN_0800a228 ==== */

void FUN_0800a228(void)

{
  DAT_20006a68 = 0xaa;
  DAT_20006a69 = 0x55;
  DAT_20006a6a = 0x71;
  DAT_20006a6b = 1;
  DAT_20006a6c = 0;
  DAT_20006a6d = 0;
  DAT_20006a6e = 0;
  DAT_20006a64 = 7;
  DAT_2000683a = 1;
  DAT_20006838 = 1000;
  DAT_2000683c = 0x71;
  FUN_080074d4(0,&DAT_20006a60);
  return;
}



/* ==== 0800a26c FUN_0800a26c ==== */

void FUN_0800a26c(void)

{
  short sVar1;
  int extraout_r1;
  
  DAT_20006830 = CONCAT13(DAT_08500bea,CONCAT12(DAT_08500be9,CONCAT11(DAT_08500be8,DAT_08500be7)));
  if (DAT_20006830 - 0x3001U < 0x15fff) {
    DAT_20000374 = FUN_08010a10(&DWORD_08003000);
    sVar1 = FUN_080036e0(DAT_20006830,0x1c0);
    DAT_20006836 = sVar1 + (ushort)(extraout_r1 != 0);
    DAT_20006834 = 0;
  }
  else {
    DAT_20006830 = -1;
    DAT_20000374 = 0;
  }
  DAT_20006a68 = 0xaa;
  DAT_20006a69 = 0x55;
  DAT_20006a6a = 0x72;
  DAT_20006a6b = 1;
  DAT_20006a6c = 0;
  DAT_20006a6d = 6;
  DAT_20006a6e = (undefined1)((uint)DAT_20006830 >> 0x18);
  DAT_20006a6f = (undefined1)((uint)DAT_20006830 >> 0x10);
  DAT_20006a70 = (undefined1)((uint)DAT_20006830 >> 8);
  DAT_20006a71 = (undefined1)DAT_20006830;
  DAT_20006a72 = (undefined1)((ushort)DAT_20000374 >> 8);
  DAT_20006a73 = (undefined1)DAT_20000374;
  DAT_20006a64 = 0xd;
  DAT_2000683a = 1;
  DAT_20006838 = 3000;
  DAT_2000683c = 0x72;
  FUN_080074d4(0);
  return;
}



/* ==== 0800a340 FUN_0800a340 ==== */

void FUN_0800a340(void)

{
  uint uVar1;
  uint uVar2;
  int extraout_r1;
  undefined4 uVar3;
  int extraout_r1_00;
  uint uVar4;
  int iVar5;
  uint uVar6;
  
  uVar1 = (uint)DAT_20006834;
  uVar6 = (uint)DAT_20006836;
  if (uVar1 < uVar6) {
    iVar5 = 0x1c0;
    uVar4 = 0;
    FUN_080036e0(DAT_20006830,0x1c0);
    uVar1 = uVar1 + 1;
    uVar2 = uVar1 & 0xffff;
    DAT_20006834 = (ushort)uVar1;
    DAT_2000683a = 1;
    DAT_20006838 = 2000;
    if (uVar2 < uVar6) {
      FUN_08014204(&DWORD_08003000 + (uVar2 - 1) * 0x70,0x1c0,&DAT_20006a72);
      uVar4 = 0x1c4;
    }
    else if (uVar6 == uVar2) {
      if (extraout_r1 == 0) {
        uVar3 = 0;
      }
      else {
        uVar3 = 0x1c0;
      }
      FUN_08014204(&DWORD_08003000 + (uVar2 - 1) * 0x70,uVar3,&DAT_20006a72);
      if (extraout_r1 == 0) {
        FUN_080036e0(DAT_20006830,0x1c0);
        iVar5 = extraout_r1_00;
      }
      uVar4 = iVar5 + 4U & 0xffff;
    }
    iVar5 = (DAT_20006834 - 1) * 0x1c0;
    DAT_20006a68 = 0xaa;
    DAT_20006a69 = 0x55;
    DAT_20006a6e = (undefined1)((uint)iVar5 >> 0x18);
    DAT_20006a6f = (undefined1)((uint)iVar5 >> 0x10);
    DAT_20006a70 = (undefined1)((uint)iVar5 >> 8);
    DAT_20006a71 = (undefined1)iVar5;
    DAT_20006a6a = 0x73;
    DAT_20006a6b = 1;
    DAT_20006a6c = (undefined1)(uVar4 >> 8);
    DAT_20006a6d = (undefined1)uVar4;
    DAT_20006a64 = uVar4 + 7;
  }
  DAT_2000683c = DAT_20006a6a;
  FUN_080074d4(0,&DAT_20006a60);
  return;
}



/* ==== 0800a42c FUN_0800a42c ==== */

void FUN_0800a42c(void)

{
  undefined4 uVar1;
  
  DAT_2000683a = 1;
  DAT_20006838 = 2000;
  DAT_20006a68 = 0xaa;
  DAT_20006a69 = 0x55;
  DAT_20006a6a = 0x74;
  DAT_20006a6b = 1;
  DAT_20006a6c = 0;
  DAT_20006a6d = 0;
  DAT_20006a64 = 7;
  DAT_2000683c = 0x74;
  DAT_20000346 = 0;
  uVar1 = FUN_0800b054(0x14,0x3c,0);
  FUN_0800b0a4(0x11,uVar1);
  uVar1 = FUN_0800b054(0x14,0x3c,0);
  FUN_0800b0a4(0xd,uVar1);
  uVar1 = FUN_0800b054(0x14,0x3c,0);
  FUN_0800b0a4(0x1a,uVar1);
  FUN_080074d4(0,&DAT_20006a60);
  return;
}



/* ==== 0800a4a8 FUN_0800a4a8 ==== */

void FUN_0800a4a8(void)

{
  uint uVar1;
  
  DAT_2000683a = 1;
  DAT_20006838 = 500;
  DAT_2000683c = 0x7e;
  DAT_2000037c = 0x7e;
  DAT_2000037d = 0x32;
  uVar1 = 0;
  do {
    FUN_0800cb5c((&DAT_2000037c)[uVar1]);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x14);
  return;
}



/* ==== 0800a4dc FUN_0800a4dc ==== */

void FUN_0800a4dc(void)

{
  undefined4 in_r3;
  int iVar1;
  
  DAT_200065eb = DAT_200065eb + 1;
  if ((DAT_2000683a == '\0') && (DAT_20000357 = DAT_20000357 + 1, (DAT_20000357 & 1) == 0)) {
    DAT_20000357 = 0;
    DAT_200065ea = 1;
    DAT_20000390 = DAT_200002d7;
    DAT_20000391 = 0;
    DAT_20000392 = 0;
    DAT_20000393 = 0;
    DAT_20000394 = 0;
    DAT_20000395 = 0;
    DAT_20000396 = DAT_200002d8;
    s_C10000FD99_20000397[0] = DAT_2000031f;
    FUN_08006d7c(2,200,&DAT_20000390,8,&DAT_2000685c,&DAT_20006860,in_r3);
    for (iVar1 = 0; iVar1 < DAT_2000685c; iVar1 = iVar1 + 1) {
      FUN_0800cb5c((&DAT_20006860)[iVar1]);
    }
    if (10 < DAT_200065eb) {
      if (((((DAT_200002d5 & 0x15) == 0) && ((DAT_200002d6 & 0xf5) == 0)) && (-1 < (int)((uint)DAT_200002d9 << 0x1b))) &&
         ((int)((uint)DAT_200002d8 << 0x1e) < 0)) {
        DAT_200002d8 = DAT_200002d8 & 0xf5;
        DAT_20000296 = DAT_20000296 | 2;
      }
      DAT_200065eb = 0;
      DAT_200065ea = 4;
    }
  }
  return;
}



/* ==== 0800a5bc FUN_0800a5bc ==== */

void FUN_0800a5bc(void)

{
  FUN_08009f50();
  FUN_0800aea4(8);
  FUN_08009fb4();
  FUN_0800aea4(8);
  FUN_08009f44();
  FUN_0800aea4(8);
  FUN_08009f50();
  FUN_0800aea4(8);
  FUN_08009f90();
  FUN_0800aea4(8);
  return;
}



/* ==== 0800a5f4 FUN_0800a5f4 ==== */

void FUN_0800a5f4(int param_1,ushort *param_2,undefined4 param_3,undefined1 *param_4)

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
  (&DAT_2000660d)[iVar6] = 0;
  cVar3 = DAT_200001ec;
  cVar2 = (&DAT_2000660d)[iVar6] + DAT_200001ec;
  (&DAT_2000660d)[iVar6] = cVar2;
  FUN_0800780a(cVar2,&DAT_200003a7,&DAT_200001ec,cVar3,param_4);
  uVar4 = DAT_200003a7;
  puVar8 = &DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  iVar7 = uVar1 + 1;
  *param_2 = (ushort)iVar7;
  (&DAT_20006764)[uVar1] = bVar5;
  for (uVar9 = 0; uVar9 < (byte)(&DAT_2000660d)[iVar6]; uVar9 = uVar9 + 1 & 0xff) {
    param_4 = &DAT_2000660c + uVar9 * 2 + iVar6;
    FUN_0800780a(*(ushort *)(param_4 + 2) >> 8,&DAT_200003a7);
    uVar4 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar4;
    bVar5 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = bVar5;
    FUN_0800780a(param_4[2],&DAT_200003a7);
    uVar4 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar4;
    bVar5 = DAT_200003a8;
    uVar1 = *param_2;
    iVar7 = uVar1 + 1;
    *param_2 = (ushort)iVar7;
    (&DAT_20006764)[uVar1] = bVar5;
    puVar8 = extraout_r3;
  }
  (&DAT_2000664e)[iVar6] = 8;
  FUN_0800780a(8,&DAT_200003a7,iVar7,puVar8,param_4);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  uVar9 = uVar1 + 1;
  *param_2 = (ushort)uVar9;
  (&DAT_20006764)[uVar1] = bVar5;
  iVar7 = extraout_r3_00;
  for (uVar10 = 0; uVar10 < (byte)(&DAT_2000664e)[iVar6]; uVar10 = uVar10 + 1 & 0xff) {
    iVar7 = uVar10 * 2 + iVar6;
    param_4 = &DAT_2000660c + iVar7 + 0x40;
    FUN_0800780a(*(ushort *)(&DAT_2000660c + iVar7 + 0x44) >> 8,&DAT_200003a7);
    uVar4 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar4;
    bVar5 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = bVar5;
    FUN_0800780a(param_4[4],&DAT_200003a7);
    uVar4 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar4;
    bVar5 = DAT_200003a8;
    uVar9 = (uint)DAT_200003a8;
    uVar1 = *param_2;
    iVar7 = uVar1 + 1;
    *param_2 = (ushort)iVar7;
    (&DAT_20006764)[uVar1] = bVar5;
  }
  FUN_0800780a((ushort)(&DAT_20006664)[param_1 * 0x3d] >> 8,&DAT_200003a7,uVar9,iVar7,param_4);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = bVar5;
  FUN_0800780a(*(undefined1 *)(&DAT_20006664 + param_1 * 0x3d),&DAT_200003a7);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = bVar5;
  FUN_0800780a((ushort)(&DAT_20006666)[param_1 * 0x3d] >> 8,&DAT_200003a7);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = bVar5;
  FUN_0800780a(*(undefined1 *)(&DAT_20006666 + param_1 * 0x3d),&DAT_200003a7);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = bVar5;
  FUN_0800780a((ushort)(&DAT_20006668)[param_1 * 0x3d] >> 8,&DAT_200003a7);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = bVar5;
  FUN_0800780a(*(undefined1 *)(&DAT_20006668 + param_1 * 0x3d),&DAT_200003a7);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = bVar5;
  FUN_0800780a((&DAT_2000666a)[iVar6],&DAT_200003a7);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = bVar5;
  FUN_0800780a((ushort)(&DAT_2000666c)[param_1 * 0x3d] >> 8,&DAT_200003a7);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = bVar5;
  FUN_0800780a((char)(&DAT_2000666c)[param_1 * 0x3d],&DAT_200003a7);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = bVar5;
  FUN_0800780a((ushort)(&DAT_2000666e)[param_1 * 0x3d] >> 8,&DAT_200003a7);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = bVar5;
  FUN_0800780a((char)(&DAT_2000666e)[param_1 * 0x3d],&DAT_200003a7);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = bVar5;
  FUN_0800780a((ushort)(&DAT_20006670)[param_1 * 0x3d] >> 8,&DAT_200003a7);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = bVar5;
  FUN_0800780a((char)(&DAT_20006670)[param_1 * 0x3d],&DAT_200003a7);
  uVar4 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar4;
  bVar5 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = bVar5;
  return;
}



/* ==== 0800a8ac FUN_0800a8ac ==== */

void FUN_0800a8ac(void)

{
  FUN_08009f50();
  FUN_0800aea4(8);
  FUN_08009f9e();
  FUN_0800aea4(8);
  FUN_08009f44();
  FUN_0800aea4(8);
  FUN_08009f50();
  FUN_0800aea4(8);
  FUN_08009fb4();
  FUN_0800aea4(8);
  return;
}



/* ==== 0800a8e4 FUN_0800a8e4 ==== */

void FUN_0800a8e4(int param_1,ushort *param_2)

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
  (&DAT_2000660d)[iVar3] = 0;
  cVar9 = (&DAT_2000660d)[iVar3] + DAT_200001ec;
  (&DAT_2000660d)[iVar3] = cVar9;
  FUN_0800780a(cVar9,&DAT_200003a7);
  uVar8 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  uVar8 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  for (uVar4 = 0; uVar4 < (byte)(&DAT_2000660d)[iVar3]; uVar4 = uVar4 + 1 & 0xff) {
    uVar1 = *(ushort *)(&DAT_2000660c + uVar4 * 2 + iVar3 + 2);
    if ((DAT_20006686 < uVar1) && ((DAT_2000029c & 1) == 0)) {
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006764)[uVar1] = 0x30;
      uVar8 = 0x32;
LAB_0800a964:
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006764)[uVar1] = uVar8;
    }
    else {
      if ((uVar1 < DAT_20006688) && (-1 < (int)((uint)DAT_2000029c << 0x1e))) {
        uVar1 = *param_2;
        *param_2 = uVar1 + 1;
        (&DAT_20006764)[uVar1] = 0x30;
        uVar8 = 0x31;
        goto LAB_0800a964;
      }
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006764)[uVar1] = 0x30;
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006764)[uVar1] = 0x30;
    }
  }
  FUN_0800780a((&DAT_2000664e)[iVar3],&DAT_200003a7);
  uVar8 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  uVar8 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  for (uVar4 = 0; (int)uVar4 < (int)((byte)(&DAT_2000664e)[iVar3] - 2); uVar4 = uVar4 + 1 & 0xff) {
    if (DAT_200001cc == '\x01') {
      if ((1 << uVar4 & (uint)DAT_2000029d) != 0) goto LAB_0800a9dc;
      uVar7 = (uint)*(ushort *)(&DAT_2000660c + uVar4 * 2 + iVar3 + 0x44);
      if ((uVar7 <= DAT_20006692) || ((int)((uint)DAT_2000029c << 0x19) < 0)) {
        sVar2 = DAT_20006696;
        goto LAB_0800aa94;
      }
LAB_0800aa14:
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006764)[uVar1] = 0x30;
      uVar8 = 0x32;
LAB_0800aa40:
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006764)[uVar1] = uVar8;
    }
    else {
      if ((1 << uVar4 & (uint)DAT_2000029d) == 0) {
        uVar7 = (uint)*(ushort *)(&DAT_2000660c + uVar4 * 2 + iVar3 + 0x44);
        if ((DAT_20006694 < uVar7) && (-1 < (int)((uint)DAT_2000029c << 0x19))) goto LAB_0800aa14;
        sVar2 = DAT_20006698;
LAB_0800aa94:
        if (((int)uVar7 < (int)sVar2) && (-1 < (int)((uint)DAT_2000029c << 0x18))) {
          uVar1 = *param_2;
          *param_2 = uVar1 + 1;
          (&DAT_20006764)[uVar1] = 0x30;
          uVar8 = 0x31;
        }
        else {
          uVar1 = *param_2;
          uVar8 = 0x30;
          *param_2 = uVar1 + 1;
          (&DAT_20006764)[uVar1] = 0x30;
        }
        goto LAB_0800aa40;
      }
LAB_0800a9dc:
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006764)[uVar1] = 0x30;
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006764)[uVar1] = 0x46;
    }
  }
  if (DAT_2000669a < *(ushort *)(&DAT_2000660c + (uint)(byte)(&DAT_2000664e)[iVar3] * 2 + iVar3 + 0x40)) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x30;
    uVar8 = 0x32;
  }
  else {
    uVar1 = *param_2;
    uVar8 = 0x30;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x30;
  }
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  uVar4 = (uint)*(ushort *)(&DAT_2000660c + (uint)(byte)(&DAT_2000664e)[iVar3] * 2 + iVar3 + 0x42);
  if ((int)DAT_2000669c < (int)uVar4) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x30;
    uVar8 = 0x32;
LAB_0800aaea:
    uVar4 = (uint)*param_2;
    *param_2 = *param_2 + 1;
    (&DAT_20006764)[uVar4] = uVar8;
  }
  else {
    if ((int)uVar4 < (int)DAT_2000669e) {
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006764)[uVar1] = 0x30;
      uVar8 = 0x31;
      goto LAB_0800aaea;
    }
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x30;
    uVar4 = (uint)*param_2;
    *param_2 = *param_2 + 1;
    (&DAT_20006764)[uVar4] = 0x30;
  }
  cVar9 = 0xfffffffe < uVar4;
  uVar5 = FUN_08004698((uint)DAT_2000668e * 100);
  uVar6 = FUN_08004688((int)(short)(&DAT_20006664)[param_1 * 0x3d]);
  FUN_08014610(uVar6,uVar5);
  if ((cVar9 == '\0') && (-1 < (int)((uint)DAT_2000029c << 0x1b))) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x30;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x32;
  }
  else {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x30;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x30;
  }
  if ((DAT_2000668a < (ushort)(&DAT_20006666)[param_1 * 0x3d]) && (-1 < (int)((uint)DAT_2000029c << 0x1d))) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x30;
    uVar8 = 0x32;
  }
  else {
    if ((DAT_2000668c <= (ushort)(&DAT_20006666)[param_1 * 0x3d]) || ((int)((uint)DAT_2000029c << 0x1c) < 0)) {
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006764)[uVar1] = 0x30;
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_20006764)[uVar1] = 0x30;
      goto LAB_0800abaa;
    }
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x30;
    uVar8 = 0x31;
  }
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
LAB_0800abaa:
  if (((int)(short)(&DAT_20006664)[param_1 * 0x3d] < DAT_20006690 * 100) && (-1 < (int)((uint)DAT_2000029c << 0x1a))) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x30;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x32;
  }
  else {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x30;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = 0x30;
  }
  iVar3 = param_1 * 0x7a;
  if (DAT_200065b0 == '\x01') {
    FUN_0800780a(DAT_200065cc,&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    FUN_0800780a(DAT_200065cd,&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    FUN_0800780a(DAT_200065ce,&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    FUN_0800780a(DAT_200065d2,&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    FUN_0800780a(DAT_200065cf,&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
  }
  else {
    FUN_0800780a((&DAT_20006672)[iVar3],&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    FUN_0800780a((&DAT_20006673)[iVar3],&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    FUN_0800780a((&DAT_20006674)[iVar3],&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    FUN_0800780a((&DAT_20006675)[iVar3],&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    FUN_0800780a((&DAT_20006676)[iVar3],&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
  }
  (&DAT_20006764)[uVar1] = uVar8;
  FUN_0800780a((char)(&DAT_2000667a)[param_1 * 0x3d],&DAT_200003a7);
  uVar8 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  uVar8 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  FUN_0800780a((ushort)(&DAT_2000667a)[param_1 * 0x3d] >> 8,&DAT_200003a7);
  uVar8 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  uVar8 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  if (DAT_200065b0 == '\x01') {
    FUN_0800780a(DAT_200065d0,&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200065d1;
  }
  else {
    FUN_0800780a((&DAT_20006677)[iVar3],&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = (&DAT_20006678)[iVar3];
  }
  FUN_0800780a(uVar8,&DAT_200003a7);
  uVar8 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  uVar8 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  FUN_0800780a(1,&DAT_200003a7);
  uVar8 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  uVar8 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  FUN_0800780a((&DAT_2000667e)[iVar3],&DAT_200003a7);
  uVar8 = DAT_200003a7;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  uVar8 = DAT_200003a8;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_20006764)[uVar1] = uVar8;
  if (0x10 < (byte)(&DAT_2000667e)[iVar3]) {
    FUN_0800780a((&DAT_2000667e)[iVar3] - 0x10,&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    FUN_0800780a((char)(&DAT_2000667c)[param_1 * 0x3d],&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    FUN_0800780a((ushort)(&DAT_2000667c)[param_1 * 0x3d] >> 8,&DAT_200003a7);
    uVar8 = DAT_200003a7;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
    uVar8 = DAT_200003a8;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_20006764)[uVar1] = uVar8;
  }
  return;
}



/* ==== 0800aea4 FUN_0800aea4 ==== */

void FUN_0800aea4(int param_1)

{
  int extraout_r2;
  
  param_1 = param_1 + -2;
  while (0 < param_1) {
    thunk_FUN_08006eea(1);
    param_1 = extraout_r2 + -1;
  }
  return;
}



/* ==== 0800aeb8 FUN_0800aeb8 ==== */

void FUN_0800aeb8(int param_1)

{
  uint uVar1;
  
  if (param_1 == 0) {
    FUN_08009214(1,5,0);
    FUN_08007dec(0x80,1);
    uVar1 = DAT_e000e424;
    DAT_e000e424 = uVar1 & 0xffffff00 | 0x40;
    FUN_08008064(0x80);
    return;
  }
  if (param_1 == 1) {
    FUN_080080ea(0x80);
    FUN_08009214(1,5);
  }
  return;
}



/* ==== 0800af00 FUN_0800af00 ==== */

undefined4 FUN_0800af00(int param_1,int param_2)

{
  int iVar1;
  
  if (param_1 - 1000U < 9) {
    iVar1 = param_1 * 0x14;
    if ((param_2 <= *(int *)(&LAB_0800f958 + iVar1) + *(int *)(&LAB_0800f960 + iVar1)) &&
       (*(int *)(&LAB_0800f95c + iVar1) - *(int *)(&LAB_0800f960 + iVar1) <= param_2)) {
      *(int *)(&DAT_200060a8 + param_1 * 4) = param_2;
      return 1;
    }
  }
  return 0;
}



/* ==== 0800af50 FUN_0800af50 ==== */

void FUN_0800af50(int param_1)

{
  if (param_1 == 0) {
    FUN_08009214(2,5,0);
    FUN_08007dec(1,2);
    FUN_08008064(1);
    return;
  }
  if (param_1 == 1) {
    FUN_080080ea();
    FUN_08009214(2,5,0);
  }
  return;
}



/* ==== 0800af84 FUN_0800af84 ==== */

void FUN_0800af84(int param_1)

{
  if (param_1 == 0) {
    FUN_08009214(2,10,1);
    FUN_08007dec(2,1);
    FUN_08008064(2);
    FUN_08009214(7,2,6);
    FUN_08007dec(0x40,2);
    FUN_08008064(0x40);
    return;
  }
  if (param_1 == 1) {
    FUN_080080ea(2);
    FUN_08009214(2,10,4);
    switchD_08009228::caseD_4a(2,10);
    FUN_080080ea(0x40);
    FUN_08009214(7,2,4);
    FUN_080091e8(7,2);
  }
  return;
}



/* ==== 0800aff4 FUN_0800aff4 ==== */

void FUN_0800aff4(int param_1)

{
  undefined4 *puVar1;
  
  if (param_1 < 0x800000) {
    puVar1 = &DAT_20000348;
  }
  else {
    puVar1 = &DAT_2000034c;
  }
  DAT_200002fc = FUN_08014560(param_1,*puVar1);
  if (((int)DAT_200002fc < 0x42480000) && (DAT_200002fc < 0xc2480000)) {
    DAT_200002fc = 0;
  }
  return;
}



/* ==== 0800b034 FUN_0800b034 ==== */

undefined4 FUN_0800b034(undefined4 param_1)

{
  if ((DAT_20000204 == DAT_20000200) || (DAT_20000200 != 0)) {
    return 0;
  }
  DAT_20000200 = param_1;
  DAT_20000204 = param_1;
  return 1;
}



/* ==== 0800b054 FUN_0800b054 ==== */

undefined4 FUN_0800b054(undefined4 param_1,int param_2,int param_3)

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



/* ==== 0800b078 FUN_0800b078 ==== */

void FUN_0800b078(void)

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



/* ==== 0800b0a4 FUN_0800b0a4 ==== */

void FUN_0800b0a4(int param_1,undefined4 param_2)

{
  param_1 = param_1 * 8;
  (&DAT_20006c7d)[param_1] = 0;
  *(undefined4 *)(&DAT_20006c80 + param_1) = param_2;
  (&DAT_20006c7c)[param_1] = 1;
  return;
}



/* ==== 0800b0bc FUN_0800b0bc ==== */

void FUN_0800b0bc(int param_1)

{
  if (param_1 == 0) {
    FUN_08009214(1,4);
    FUN_080075e8(0);
    return;
  }
  if (param_1 == 1) {
    FUN_08009214(1,4,6);
    DAT_20000068 = 0;
  }
  return;
}



/* ==== 0800b0ec FUN_0800b0ec ==== */

longlong FUN_0800b0ec(int param_1,uint param_2,undefined4 param_3)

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
  uVar2 = FUN_08011f08();
  if (param_1 != 0) {
    if (param_1 != 1) {
      if (param_1 == 3) {
        DAT_20000332 = 0;
        uVar3 = FUN_0800b054(0x14,0,1);
        FUN_0800b0a4(0x14,uVar3);
        uVar3 = FUN_0800b054(0x14,0x3c,0);
        FUN_0800b0a4(0xd,uVar3);
        uVar3 = FUN_0800b054(0x14,0x3c,0);
        FUN_0800b0a4(0x1a,uVar3);
        uVar3 = FUN_0800b054(0x14,0x3c,0);
        FUN_0800b0a4(0x11,uVar3);
        DAT_20000346 = DAT_20000346 & 0xfb | 2;
        goto LAB_0800b3bc;
      }
      if (param_1 != 4) goto LAB_0800b3bc;
      DAT_20000332 = 0;
      DAT_2000032c = '\x01';
      DAT_20000346 = DAT_20000346 | 0x20;
      uVar3 = FUN_0800b054(0x14,0,1);
      FUN_0800b0a4(0xd,uVar3);
      uVar3 = FUN_0800b054(0x14,0,1);
      FUN_0800b0a4(0x1a,uVar3);
      uVar3 = FUN_0800b054(0x14,0,5);
      uVar4 = 0x11;
LAB_0800b35a:
      FUN_0800b0a4(uVar4,uVar3);
      goto LAB_0800b3bc;
    }
    uVar3 = 0;
    if (DAT_2000032c == '\0') goto LAB_0800b338;
    if ((((int)uVar2 < 0x42c80000) && (uVar2 < 0xc2c80000)) && ((DAT_20006d05 != '\0' || ((DAT_20006ce5 != '\0' && (DAT_20006d4d != '\0')))))) {
      FUN_08009f10(0x11);
      return CONCAT44(local_20,4);
    }
    if ((DAT_20006d04 == '\0') || (((int)uVar2 < 0x43480001 && (uVar2 < 0xc3fa0001)))) goto LAB_0800b3bc;
    uVar3 = 0x11;
LAB_0800b3b8:
    FUN_08009f10(uVar3);
LAB_0800b3bc:
    return (ulonglong)local_20 << 0x20;
  }
  DAT_20000332 = 0;
  uVar5 = FUN_0800b0ec(1);
  uVar8 = (uint)DAT_20000346;
  DAT_20000346 = (byte)(uVar5 | uVar8);
  if ((((DAT_20006ce5 == '\0') || (DAT_20006d4d == '\0')) || (0x4347ffff < (int)uVar2)) && (-1 < (int)((uVar5 | uVar8) << 0x1d))) {
    if ((0xc3fa0000 < uVar2) || (0x43fa0000 < (int)uVar2)) {
      DAT_20000334 = DAT_20000334 + 1;
      FUN_080036e0(DAT_20000334,0x32);
      if (extraout_r1 == 0) {
        FUN_08009990(0x60);
        uVar1 = FUN_08006e68();
        DAT_200065ec = CONCAT31(DAT_200065ec._1_3_,uVar1);
        FUN_08009990(0x50);
        uVar1 = FUN_08006e68();
        DAT_200065ec._0_2_ = CONCAT11(uVar1,(undefined1)DAT_200065ec);
        FUN_08009990(0x40);
        uVar1 = FUN_08006e68();
        DAT_200065ec._0_3_ = CONCAT12(uVar1,(undefined2)DAT_200065ec);
        FUN_08009990(0x20);
        uVar1 = FUN_08006e68();
        DAT_200065ec = CONCAT13(uVar1,(undefined3)DAT_200065ec);
        FUN_08009990(0x10);
        uVar1 = FUN_08006e68();
        DAT_200065f0 = CONCAT31(DAT_200065f0._1_3_,uVar1);
        FUN_08009990(0);
        uVar1 = FUN_08006e68();
        DAT_200065f0._0_2_ = CONCAT11(uVar1,(undefined1)DAT_200065f0);
        FUN_0800360c(0x200065f2,&DAT_200065ec,6);
        FUN_0800360c(&local_20,0x200065f2,6);
        iVar6 = FUN_0801276c(local_20,local_1c);
        DAT_200065f8 = iVar6 + 0x1518;
      }
    }
LAB_0800b2f0:
    if (((0x42c7ffff < (int)uVar2) || (DAT_20000336 = DAT_20000336 + 1, DAT_20000336 < 0x33)) || (DAT_20000350 < DAT_200002de)) {
      if (DAT_200002de <= DAT_20000350) goto LAB_0800b3bc;
      DAT_20000336 = 0;
      DAT_20000330 = 0;
      uVar3 = 0x15;
      goto LAB_0800b3b8;
    }
    DAT_20000336 = 0;
    if ((DAT_20006d25 != '\0') && (DAT_20000330 == 1)) goto LAB_0800b25a;
    FUN_08007644(0x3eb,&local_18);
    if ((0xc2c80000 < uVar2) && (local_18 == 0)) {
      if (DAT_20000330 != 0) goto LAB_0800b3bc;
      DAT_20000330 = 1;
      uVar3 = FUN_0800b054(0x14,DAT_20000352 * 0x3c,0);
      uVar4 = 0x15;
      goto LAB_0800b35a;
    }
  }
  else {
    FUN_08009990(0x60);
    uVar1 = FUN_08006e68();
    local_20 = CONCAT31(local_20._1_3_,uVar1);
    FUN_08009990(0x50);
    uVar1 = FUN_08006e68();
    local_20._0_2_ = CONCAT11(uVar1,(undefined1)local_20);
    FUN_08009990(0x40);
    uVar1 = FUN_08006e68();
    local_20._0_3_ = CONCAT12(uVar1,(undefined2)local_20);
    FUN_08009990(0x20);
    uVar1 = FUN_08006e68();
    local_20 = CONCAT13(uVar1,(undefined3)local_20);
    FUN_08009990(0x10);
    uVar1 = FUN_08006e68();
    local_1c = CONCAT31(local_1c._1_3_,uVar1);
    FUN_08009990(0);
    uVar1 = FUN_08006e68();
    local_1c._0_2_ = CONCAT11(uVar1,(undefined1)local_1c);
    iVar6 = FUN_0801276c(local_20,local_1c);
    iVar7 = FUN_0801276c(DAT_200065ec,DAT_200065f0);
    DAT_20006604 = iVar6 - iVar7;
    if (DAT_20006604 < 1) {
      DAT_20006604 = 0;
    }
    if (DAT_20006604 < 0x69781) goto LAB_0800b2f0;
LAB_0800b25a:
    FUN_08009f10(0x15);
  }
  uVar3 = 2;
LAB_0800b338:
  return CONCAT44(local_20,uVar3);
}



/* ==== 0800b3fc FUN_0800b3fc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800b3fc(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  bool bVar4;
  undefined4 uStack_18;
  
  uStack_18 = param_4;
  FUN_08004b74();
  FUN_08004b64();
  if (DAT_20000338 < DAT_200065b8) {
    DAT_20000338 = DAT_200065b8;
    uVar2 = FUN_08004698(DAT_200065b8);
    FUN_080073dc(0x6e,uVar2);
  }
  FUN_08010050();
  FUN_08009ed0();
  bVar4 = param_1 == 0;
LAB_0800b436:
  if (!bVar4) goto code_r0x0800b438;
  FUN_08009f10(0x11);
  disableIRQinterrupts();
  DAT_200002d7 = DAT_200002d7 & 0xfc;
  FUN_08011470(1,0);
  iVar3 = 0;
  do {
    FUN_080117ac(&uStack_18);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 5);
  DAT_200003f3 = 1;
  DAT_200003f8 = DAT_200003f8 & 0xaf;
  FUN_0801162c(0x12,0);
  FUN_080116c4(0x16,1);
  FUN_08011a84();
  FUN_0800b0bc(1);
  FUN_0800cd8c();
  FUN_080075e8(0);
  FUN_0800af84(0);
  FUN_0800af50(0);
  FUN_0800aeb8(0);
  goto LAB_0800b4e2;
code_r0x0800b438:
  bVar4 = param_1 == 1;
  if (!bVar4) goto code_r0x0800b43c;
  goto LAB_0800b436;
code_r0x0800b43c:
  if (param_1 == 2) {
    disableIRQinterrupts();
    DAT_200002d7 = DAT_200002d7 & 0xf9;
    FUN_080111c4(2);
    FUN_08011470(1,0);
    DAT_200003f3 = 2;
    FUN_080116c4(0x15,1);
    DAT_20007037 = 1;
    FUN_08010d3c();
    FUN_0800b0bc(1);
    FUN_080075e8(0);
    FUN_0800af84(0);
    FUN_0800af50(0);
    FUN_0800aeb8(0);
    FUN_0800cd8c();
  }
  else {
    if (param_1 != 3) goto LAB_0800b4ec;
    disableIRQinterrupts();
    DAT_200002d7 = DAT_200002d7 & 0xf9;
    FUN_080111c4(2);
    FUN_08011470(1,0);
    DAT_200003f3 = 2;
    FUN_080116c4(0x15,1);
    DAT_20007037 = 1;
    FUN_08010d3c();
    FUN_0800b0bc(1);
    FUN_0800cd8c();
    FUN_0800af84(1);
    FUN_0800aeb8(1);
    FUN_080075e8(1);
    FUN_0800af50(0);
  }
LAB_0800b4e2:
  FUN_08009214(1,0,6);
LAB_0800b4ec:
  DAT_20000060 = 0;
  DAT_20000064 = 0xfffffffc;
  DAT_20000078 = 0xfffffffc;
  DAT_2000007c = 0;
  DAT_20000068 = 0;
  enableIRQinterrupts();
  FUN_080082dc();
  uVar1 = DAT_e000e010;
  DAT_e000e010 = uVar1 & 0xfffffffe;
  FUN_0800c4f8(1);
  FUN_0800c4f8(2);
  FUN_08009214(2,3);
  FUN_08009214(2,4,3);
  FUN_08009214(3,0xb,4);
  switchD_08009228::caseD_4a(3,10);
  switchD_08009228::caseD_4a(3,0xb);
  FUN_08009214(3,9,4);
  FUN_080091e8(3,9);
  FUN_08009214(3,7,4);
  FUN_080091e8(3,7);
  FUN_08009214(3,8,4);
  FUN_080091e8(3,8);
  FUN_08009214(2,2,4);
  switchD_08009228::caseD_4a(2);
  FUN_08009214(2,1,3);
  FUN_08009214(1,6,3);
  _DAT_40040004 = _DAT_40040004 & 0xfcff;
  DAT_2000024c = 6;
  DAT_2000024d = 0xb;
  FUN_08009214(3,7,6);
  FUN_08009214(0,0xf,6);
  FUN_08009214(0,10);
  FUN_08009214(2,0xb,6);
  FUN_080091e8(2,6);
  FUN_08004b64();
  FUN_08009214(0,0,6);
  FUN_08009214(0,1,6);
  FUN_08009214(0,2,6);
  return;
}



/* ==== 0800bee0 FUN_0800bee0 ==== */

void FUN_0800bee0(void)

{
  FUN_08009fb4();
  FUN_0800aea4(8);
  FUN_08009f44();
  FUN_0800aea4(8);
  FUN_08009f9e();
  FUN_0800aea4(8);
  return;
}



/* ==== 0800bf04 FUN_0800bf04 ==== */

char FUN_0800bf04(void)

{
  int iVar1;
  
  iVar1 = FUN_080091fc(0,3);
  if (iVar1 == 0) {
    DAT_20006c78 = 1;
  }
  DAT_200003a4 = FUN_080086c8();
  if (DAT_200003a4 == '\x02') {
    DAT_200003a5 = 0;
    DAT_20000346 = 0;
    DAT_200003a3 = '\x01';
  }
  else if (DAT_200003a4 == '\0') {
    DAT_200003a5 = 0;
    DAT_20000346 = 0;
  }
  else if (DAT_200003a4 == '\x01') {
    DAT_200003a5 = 0;
    if (DAT_200003a3 == '\x01') {
      FUN_0800b0a4(0x10,1);
    }
    else {
      DAT_20000346 = 0;
      FUN_08009f10(0x10);
      DAT_200003a3 = '\0';
    }
  }
  return DAT_200003a4;
}



/* ==== 0800bf70 FUN_0800bf70 ==== */

undefined4 FUN_0800bf70(void)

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
    iVar1 = FUN_08007388(0);
    if (iVar1 == 0x9878) break;
    FUN_08010e5c(500);
    FUN_080032d4(local_c8,&DAT_0800c14c,"goto0x9875");
    FUN_0800ccdc(local_c8,0x32);
  }
  thunk_FUN_080099e2(0x8500200,0x85002c0,&local_148);
  iVar1 = FUN_08007388(0);
  if (iVar1 != 0x9878) {
    DAT_200001d1 = 1;
    FUN_08010194();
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
    FUN_08010194();
    uVar3 = 0x3c;
    do {
      uVar2 = uVar3 + 1 & 0xffff;
      *(undefined1 *)(uVar3 + 0x2000036d) = *(undefined1 *)((int)local_c8 + (uVar3 - 0x80));
      uVar3 = uVar2;
    } while (uVar2 < 0x50);
    uStack_e4 = 0;
    uStack_e2 = 0;
    uStack_e0 = 0;
    uStack_de = 0;
    uStack_dc = 0;
    uStack_da = 0;
    local_d8 = DAT_200065b8;
    DAT_200065bc = 0x203d;
    FUN_08010194();
    local_d8 = local_d8 & 0xffff;
    uStack_d4 = 0;
    if (DAT_200065c5 != -0x45) {
      DAT_200065c0 = 0;
      DAT_200065c2 = 0;
      DAT_200065c3 = 0;
      DAT_200065c4 = 0;
      DAT_200065c5 = -0x45;
      uVar3 = 0x76;
      uStack_d2 = 0;
      do {
        *(undefined1 *)((int)local_c8 + (uVar3 - 0x80)) = 0;
        uVar3 = uVar3 + 1 & 0xffff;
      } while (uVar3 < 0x7b);
      uStack_cd = 0xbb;
    }
    uStack_cc = 10;
    DAT_20006608 = 300;
    local_c8[0] = CONCAT22(local_c8[0]._2_2_,300);
    FUN_08010194();
    FUN_08014228(0x8500200,0xc0,&local_148);
    thunk_FUN_080099e2(0x8500200,0x85002c0,local_c8);
    iVar1 = FUN_08003480(&local_148,local_c8,0xc0);
    if (iVar1 == 0) {
      uVar4 = FUN_08007388(0);
      FUN_080032d4(auStack_48,"flash_write ok %x %d ",0x8500200,uVar4);
    }
    else {
      FUN_08007464(0x8500200,0x8500400);
      FUN_08014228(0x8500200,0xc0,&local_148);
      FUN_080032d4(auStack_48,&DAT_0800c174,"Rease+write  ");
    }
    FUN_0800ccdc(auStack_48,0x32);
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
  FUN_08014228(0x8500bf1,1,local_c8);
  return 0;
}



/* ==== 0800c1a0 vec-1_0800c1a0 ==== */

void vec_1_0800c1a0(void)

{
  int iVar1;
  
  DAT_20000258 = DAT_20000258 + 1;
  FUN_08007754();
  DAT_2000003c = DAT_2000003c + 1;
  if (5 < DAT_2000003c) {
    DAT_2000003c = 0;
    FUN_0800ce24();
    FUN_0800ce68();
  }
  FUN_08004be4();
  FUN_080064c8();
  FUN_0800868c();
  iVar1 = FUN_08013dbc();
  if (iVar1 != 1) {
    FUN_080138b8();
  }
  return;
}



/* ==== 0800c1e8 FUN_0800c1e8 ==== */

void FUN_0800c1e8(void)

{
  DAT_20000450 = FUN_08005adc();
  return;
}



/* ==== 0800c1f8 FUN_0800c1f8 ==== */

void FUN_0800c1f8(void)

{
  DAT_20000450 = FUN_08005adc();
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



/* ==== 0800c24c FUN_0800c24c ==== */

void FUN_0800c24c(void)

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
  DAT_200002d5 = '\0';
  DAT_200002d6 = '\0';
  DAT_200002d7 = 0;
  DAT_200002d8 = 0;
  DAT_200002d9 = 0;
  DAT_2000029c = 0;
  DAT_20000329 = 0;
  DAT_200002da = 0;
  DAT_200002db = 0;
  FUN_0800bf70();
  FUN_08009a28(0);
  FUN_08010194();
  FUN_08009ed0();
  FUN_08005178();
  FUN_08007334(0x3c,local_34[0],0x14);
  iVar3 = FUN_0800356c(local_34[0],"KSC02",5);
  if (((iVar3 != 0) || (0x19 < local_5b - 0x41)) || (0x19 < local_5a - 0x41)) {
    FUN_0800321c(local_34,"KSC02AV0222408***",0x18);
    iVar3 = FUN_0800356c(local_1c,"KSC02",5);
    if (((iVar3 != 0) || (0x19 < local_46 - 0x41)) || (0x19 < local_45 - 0x41)) {
      do {
        (&DAT_200003be)[uVar5] = *(undefined1 *)((int)local_34 + uVar5);
        uVar5 = uVar5 + 1 & 0xff;
      } while (uVar5 < 0x14);
    }
    uVar5 = 0;
    do {
      (&DAT_200003a9)[uVar5] = *(undefined1 *)((int)local_34 + uVar5);
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 0x14);
    FUN_08010194();
    FUN_08007394(0x3c,&DAT_200003a9,0x14);
    FUN_080083a0();
    FUN_08010194();
    FUN_08007408(0xc0,0);
    FUN_08007408(0x30,0);
    FUN_08007408(0x3a,0);
    FUN_08010194();
    DAT_2000029c = 0;
    DAT_20000329 = 0;
    FUN_08005178();
    FUN_08010194();
    FUN_080103b4(0);
  }
  FUN_08010194();
  FUN_08005178();
  iVar3 = switchD_08009228::caseD_d6();
  iVar4 = FUN_0800953c();
  if ((iVar4 + iVar3 + uVar5 & 0xff) != 0) {
    FUN_08007408(0xc0,0);
    FUN_08007408(0x30,0);
    FUN_08007408(0x3a,0);
    DAT_2000029c = 0;
    DAT_20000329 = 0;
    FUN_080103b4(0);
  }
  FUN_080103b4(0);
  FUN_08010194();
  FUN_0800971c(0);
  FUN_08008338();
  FUN_080083a0();
  FUN_0800766c(&DAT_200065be);
  switchD_08009228::caseD_7c(0);
  FUN_08010194();
  FUN_08009708();
  bVar1 = DAT_200002d7 & 0xfe;
  if (((DAT_200002d5 == '\0') && (DAT_200002d6 == '\0')) && (((DAT_200002d8 & 7) >> 1 == 0 && ((DAT_200002d9 & 0x7f) == 0)))) {
    DAT_200002d7 = DAT_200002d7 & 0xf6 | 6;
    FUN_080111d0(1);
    FUN_080111d0(2);
    bVar1 = DAT_200002d7;
  }
  DAT_200002d7 = bVar1;
  FUN_08008a98();
  FUN_08009990(0x60);
  uVar2 = FUN_08006e68();
  DAT_200065ec = CONCAT31(DAT_200065ec._1_3_,uVar2);
  FUN_08009990(0x50);
  uVar2 = FUN_08006e68();
  DAT_200065ec._0_2_ = CONCAT11(uVar2,(undefined1)DAT_200065ec);
  FUN_08009990(0x40);
  uVar2 = FUN_08006e68();
  DAT_200065ec._0_3_ = CONCAT12(uVar2,(undefined2)DAT_200065ec);
  FUN_08009990(0x20);
  uVar2 = FUN_08006e68();
  DAT_200065ec = CONCAT13(uVar2,(undefined3)DAT_200065ec);
  FUN_08009990(0x10);
  uVar2 = FUN_08006e68();
  DAT_200065f0 = CONCAT31(DAT_200065f0._1_3_,uVar2);
  FUN_08009990(0);
  uVar2 = FUN_08006e68();
  DAT_200065f0._0_2_ = CONCAT11(uVar2,(undefined1)DAT_200065f0);
  FUN_0800360c(0x200065f2,&DAT_200065ec,6);
  DAT_200065f8 = FUN_0801276c(DAT_200065ec,DAT_200065f0);
  DAT_200065fe = 0;
  DAT_20006604 = 0;
  return;
}



/* ==== 0800c4c0 FUN_0800c4c0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800c4c0(int param_1)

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
    if (param_1 != 8) goto LAB_0800c4e0;
    uVar1 = 0x15;
  }
  FUN_08007d3c(uVar1);
LAB_0800c4e0:
  _DAT_40041db2 = _DAT_40041db2 | (ushort)param_1;
  return;
}



/* ==== 0800c4f8 FUN_0800c4f8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800c4f8(ushort param_1)

{
  _DAT_40041db4 = _DAT_40041db4 | param_1;
  return;
}



/* ==== 0800c508 FUN_0800c508 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800c508(int param_1,undefined4 param_2)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  short extraout_r3;
  
  bVar2 = DAT_40020420;
  DAT_40020420 = bVar2 | 1;
  _DAT_40041db6 = 0xa0;
  FUN_0800c4f8(param_1,bVar2 | 1,1,param_2);
  sVar1 = extraout_r3 + -1;
  if (param_1 == 1) {
    FUN_08007bb0(0x12);
    FUN_08010aec(0x12);
    _DAT_40041d90 = 0x8000;
    _DAT_40041dba = _DAT_40041dba & 0xfffe;
    _DAT_40041f18 = sVar1;
  }
  else {
    if (param_1 == 2) {
      FUN_08007bb0(0x13);
      FUN_08010aec(0x13);
      _DAT_40041d92 = 0x8000;
      uVar3 = 2;
      _DAT_40041f1a = sVar1;
    }
    else if (param_1 == 4) {
      FUN_08007bb0(0x14);
      FUN_08010aec(0x14);
      _DAT_40041d94 = 0x8000;
      uVar3 = 4;
      _DAT_40041f64 = sVar1;
    }
    else {
      if (param_1 != 8) goto LAB_0800c578;
      FUN_08007bb0(0x15);
      FUN_08010aec(0x15);
      _DAT_40041d96 = 0x8000;
      uVar3 = 8;
      _DAT_40041f66 = sVar1;
    }
    _DAT_40041dba = _DAT_40041dba & ~uVar3;
  }
LAB_0800c578:
  FUN_0800c4c0(param_1);
  return;
}



/* ==== 0800c7a4 FUN_0800c7a4 ==== */

void FUN_0800c7a4(void)

{
  char cVar1;
  
  DAT_200003a6 = 0;
  for (cVar1 = '\0'; cVar1 < '\x1e'; cVar1 = cVar1 + '\x01') {
    if ((&DAT_20006c7c)[cVar1 * 8] != '\0') {
      if (*(int *)(&DAT_20006c80 + cVar1 * 8) == 0) {
        (&DAT_20006c7c)[cVar1 * 8] = 0;
        (&DAT_20006c7d)[cVar1 * 8] = 1;
      }
      else {
        *(int *)(&DAT_20006c80 + cVar1 * 8) = *(int *)(&DAT_20006c80 + cVar1 * 8) + -1;
      }
    }
  }
  return;
}



/* ==== 0800c814 FUN_0800c814 ==== */

void FUN_0800c814(void)

{
  undefined4 uVar1;
  
  FUN_0800b0a4(0,1);
  FUN_0800b0a4(1);
  FUN_0800b0a4(2,1);
  uVar1 = FUN_0800b054(1,0,500);
  FUN_0800b0a4(3,uVar1);
  FUN_0800b0a4(0x17,1);
  uVar1 = FUN_0800b054(0x14,10,0);
  FUN_0800b0a4(0xe,uVar1);
  FUN_0800b0a4(0xb,1);
  uVar1 = FUN_0800b054(0x14,0x78,0);
  FUN_0800b0a4(0xd,uVar1);
  uVar1 = FUN_0800b054(0x14,0x78,0);
  FUN_0800b0a4(0x1a,uVar1);
  uVar1 = FUN_0800b054(0x14,0x78,0);
  FUN_0800b0a4(0x1b,uVar1);
  FUN_08009f10(0x14);
  FUN_08009f10(0x15);
  FUN_08009f10(10);
  FUN_08009f10(0x18);
  FUN_08009f10(4);
  FUN_08009f10(5);
  FUN_08009f10(7);
  FUN_08009f10(6);
  FUN_08009f10(8);
  FUN_08009f10(0xf);
  FUN_08009f10(0xc);
  FUN_08009f10(0x10);
  FUN_08009f10(0x16);
  return;
}



/* ==== 0800c9a8 FUN_0800c9a8 ==== */

uint FUN_0800c9a8(int param_1,int param_2)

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
        goto LAB_0800c9d0;
      }
      bVar3 = (char)param_1 + 0xa9;
    }
    uVar4 = (uint)bVar3;
  }
LAB_0800c9d0:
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



/* ==== 0800ca00 FUN_0800ca00 ==== */

undefined4 FUN_0800ca00(uint param_1,uint param_2,uint param_3,uint param_4)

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
LAB_0800ca52:
    uVar1 = 1;
  }
  else {
    if ((param_3 & 0xff) <= (param_1 & 0xff)) {
      local_13 = (byte)(param_1 >> 8);
      local_b = (byte)(param_3 >> 8);
      if (local_b < local_13) goto LAB_0800ca52;
      if (local_b <= local_13) {
        local_12 = (byte)(param_1 >> 0x10);
        local_a = (byte)(param_3 >> 0x10);
        if (local_a < local_12) goto LAB_0800ca52;
        if (local_a <= local_12) {
          local_11 = (byte)(param_1 >> 0x18);
          local_9 = (byte)(param_3 >> 0x18);
          if (local_9 < local_11) goto LAB_0800ca52;
          if (local_9 <= local_11) {
            if (((param_4 & 0xff) < (param_2 & 0xff)) ||
               (((param_4 & 0xff) <= (param_2 & 0xff) && (local_f = (byte)(param_2 >> 8), local_7 = (byte)(param_4 >> 8), local_7 < local_f))))
            goto LAB_0800ca52;
          }
        }
      }
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800ca5c FUN_0800ca5c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800ca5c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_10;
  
  local_10 = param_4;
  iVar1 = FUN_0800cdc0(param_1,param_2,&local_10);
  if (iVar1 == 0) {
    _DAT_40041014 = 3;
    _DAT_40041016 = _DAT_40041016 & 0xfff0 | (ushort)(byte)local_10;
    _DAT_40041110 = (ushort)local_10._1_1_ << 9;
    _DAT_40041012 = _DAT_40041012 | 3;
    _DAT_40041112 = _DAT_40041110;
  }
  return;
}



/* ==== 0800ca9c FUN_0800ca9c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800ca9c(undefined4 param_1)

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
  FUN_0800ca5c(param_1);
  return;
}



/* ==== 0800cb5c FUN_0800cb5c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cb5c(undefined1 param_1)

{
  DAT_40041110 = param_1;
  do {
  } while ((_DAT_40041000 & 0x7f) >> 5 != 0);
  return;
}



/* ==== 0800cb74 FUN_0800cb74 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cb74(int param_1)

{
  undefined4 uVar1;
  
  _DAT_40041018 = _DAT_40041018 | 1;
  _DAT_4004101a = _DAT_4004101a | 1;
  _DAT_40041012 = _DAT_40041012 | 3;
  if (param_1 == 7) {
    FUN_08007b58(7);
    FUN_08010ad4(7);
    uVar1 = 7;
  }
  else {
    FUN_08007b58(8);
    FUN_08010ad4(8);
    FUN_08010b04(8,5);
    uVar1 = 8;
  }
  FUN_08007d10(uVar1);
  return;
}



/* ==== 0800cbc4 FUN_0800cbc4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cbc4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_10;
  
  local_10 = param_4;
  iVar1 = FUN_0800cdc0(param_1,param_2,&local_10);
  if (iVar1 == 0) {
    _DAT_40041214 = 3;
    _DAT_40041216 = (ushort)(byte)local_10;
    _DAT_40041310 = (ushort)local_10._1_1_ << 9;
    _DAT_40041212 = _DAT_40041212 | 3;
    _DAT_40041312 = _DAT_40041310;
  }
  return;
}



/* ==== 0800cbf8 FUN_0800cbf8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cbf8(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 8;
  _DAT_40041214 = _DAT_40041214 | 3;
  FUN_08007c8c(10);
  FUN_08007c8c(0xb);
  FUN_08007c8c(0xc);
  FUN_08007b58(10);
  FUN_08007b58(0xb);
  FUN_08007b58(0xc);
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
  FUN_0800cbc4(param_1,param_2);
  return;
}



/* ==== 0800ccdc FUN_0800ccdc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800ccdc(char *param_1,int param_2)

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



/* ==== 0800cd24 FUN_0800cd24 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cd24(undefined1 param_1)

{
  DAT_40041310 = param_1;
  do {
  } while ((_DAT_40041200 & 0x7f) >> 5 != 0);
  return;
}



/* ==== 0800cd3c FUN_0800cd3c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cd3c(int param_1)

{
  undefined4 uVar1;
  
  _DAT_40041218 = _DAT_40041218 | 1;
  _DAT_4004121a = _DAT_4004121a | 1;
  _DAT_40041212 = _DAT_40041212 | 3;
  if (param_1 == 10) {
    FUN_08007b58(10);
    FUN_08010ad4(10);
    uVar1 = 10;
  }
  else {
    FUN_08007b58(0xb);
    FUN_08010ad4(0xb);
    FUN_08010b04(0xb,0);
    uVar1 = 0xb;
  }
  FUN_08007d10(uVar1);
  return;
}



/* ==== 0800cd8c FUN_0800cd8c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cd8c(void)

{
  FUN_08007c8c(10);
  FUN_08007c8c(0xb);
  _DAT_40041214 = _DAT_40041214 | 3;
  _DAT_4004121a = _DAT_4004121a & 0xfffe;
  FUN_08007b58(10);
  FUN_08007b58(0xb);
  return;
}



/* ==== 0800cdc0 FUN_0800cdc0 ==== */

undefined4 FUN_0800cdc0(undefined4 param_1,undefined4 param_2,undefined1 *param_3)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = 0;
  do {
    uVar1 = FUN_080036e0(param_1,(&DAT_08014750)[uVar4]);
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



/* ==== 0800ce24 FUN_0800ce24 ==== */

void FUN_0800ce24(void)

{
  uint uVar1;
  
  uVar1 = (uint)DAT_20000108;
  if (uVar1 != 0) {
    if (DAT_20000364 < uVar1) {
      DAT_20000364 = DAT_20000108;
    }
    if ((uint)DAT_20000364 <= uVar1 + 4) {
      DAT_20000364 = DAT_20000364 + 1;
      return;
    }
    DAT_20000366 = DAT_20000366 + 1;
    FUN_0800cf9c(&DAT_20006764);
    DAT_20000364 = 0;
    DAT_20000108 = 0;
  }
  return;
}



/* ==== 0800ce68 FUN_0800ce68 ==== */

void FUN_0800ce68(void)

{
  uint uVar1;
  
  uVar1 = (uint)DAT_20000106;
  if (uVar1 != 0) {
    if (DAT_20000360 < uVar1) {
      DAT_20000360 = DAT_20000106;
    }
    if ((uint)DAT_20000360 <= uVar1 + 4) {
      DAT_20000360 = DAT_20000360 + 1;
      return;
    }
    DAT_20000362 = DAT_20000362 + 1;
    FUN_0800d060(&DAT_200005b4);
    DAT_20000360 = 0;
    DAT_20000106 = 0;
  }
  return;
}



/* ==== 0800ceac FUN_0800ceac ==== */

void FUN_0800ceac(undefined4 param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 uStack_18;
  
  uStack_18 = param_4;
  iVar1 = FUN_08010dd0(&uStack_18);
  if (iVar1 == 0) {
    return;
  }
  FUN_0800c9a8(*(undefined1 *)(param_2 + 1),*(undefined1 *)(param_2 + 2));
  uVar2 = FUN_0800c9a8(*(undefined1 *)(param_2 + 3),*(undefined1 *)(param_2 + 4));
  FUN_0800c9a8(*(undefined1 *)(param_2 + 5),*(undefined1 *)(param_2 + 6));
  iVar1 = FUN_0800c9a8(*(undefined1 *)(param_2 + 7),*(undefined1 *)(param_2 + 8));
  DAT_200001cb = (undefined1)uVar2;
  if (uVar2 < 2) {
    FUN_0800d120(iVar1);
    for (DAT_2000035a = 0; (uint)DAT_2000035a < (uint)DAT_20000358; DAT_2000035a = DAT_2000035a + 1) {
      FUN_0800cd24((&DAT_20006764)[DAT_2000035a]);
    }
  }
  else {
    if (DAT_2000683a != '\0') {
      DAT_200065ea = 0;
      DAT_200065eb = 0;
    }
    if (iVar1 == 200) {
      DAT_200065eb = 0;
      DAT_200065ea = 2;
      DAT_20000296 = FUN_0800c9a8(*(undefined1 *)(param_2 + 0xd),*(undefined1 *)(param_2 + 0xe));
      DAT_2000029a = FUN_0800c9a8(*(undefined1 *)(param_2 + 0x19),*(undefined1 *)(param_2 + 0x1a));
      DAT_2000029b = FUN_0800c9a8(*(undefined1 *)(param_2 + 0x1b),*(undefined1 *)(param_2 + 0x1c));
      return;
    }
    iVar3 = 0;
    if (iVar1 == 0) {
      for (; iVar3 < param_3; iVar3 = iVar3 + 1) {
        FUN_0800cd24(*(undefined1 *)(param_2 + iVar3));
      }
      return;
    }
    FUN_0800360c(&DAT_20006764,param_2,param_3);
    FUN_0800d120(iVar1);
    FUN_08005abc(&DAT_20006764,DAT_20000358 & 0x3fff);
  }
  DAT_2000035a = 0;
  DAT_20000358 = 0;
  return;
}



/* ==== 0800cf9c FUN_0800cf9c ==== */

undefined4 FUN_0800cf9c(char *param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (1 < param_2) {
    if (*param_1 == '~') {
      uVar1 = FUN_0800b054(0x14,0x3c,0,param_4,param_4);
      FUN_0800b0a4(0x1b,uVar1);
      uVar1 = FUN_0800b054(0x14,0x3c,0);
      FUN_0800b0a4(0x1a,uVar1);
      uVar1 = FUN_0800b054(0x14,0x3c,0);
      FUN_0800b0a4(0xd,uVar1);
      uVar1 = FUN_0800b054(0x14,0x3c,0);
      FUN_0800b0a4(0x11,uVar1);
      iVar2 = FUN_0800c9a8(param_1[1],param_1[2]);
      iVar3 = FUN_0800c9a8(param_1[3],param_1[4]);
      iVar4 = FUN_0800c9a8(param_1[5],param_1[6]);
      FUN_0800c9a8(param_1[7],param_1[8]);
      if (((iVar2 == 0x25) && (iVar3 == 2)) && (iVar4 == 0x46)) {
        FUN_08005a9c(param_1,param_2);
      }
      else {
        FUN_0800ceac(0,param_1,param_2);
      }
    }
    else if (((*param_1 == -0x56) && (param_1[1] == 'U')) && ((param_1[2] == -0x50 && (param_1[3] == '\x02')))) {
      FUN_0800feac(param_1[6],param_1);
    }
  }
  return 0;
}



/* ==== 0800d060 FUN_0800d060 ==== */

undefined4 FUN_0800d060(char *param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  if ((1 < param_2) && (((*param_1 == '~' || (*param_1 == -0x56)) || (param_1[1] == 'U')))) {
    iVar1 = FUN_0800c9a8(param_1[1],param_1[2],param_3,param_4,param_4);
    iVar2 = FUN_0800c9a8(param_1[3],param_1[4]);
    iVar3 = FUN_0800c9a8(param_1[5],param_1[6]);
    if (((iVar1 == 0x25) && (iVar2 == 2)) && (iVar3 == 0x46)) {
      if (*param_1 == '~') {
        FUN_0800ceac(1,param_1,param_2);
      }
      uVar4 = FUN_0800b054(0x14,0x3c,0);
      FUN_0800b0a4(0x1b,uVar4);
      uVar4 = FUN_0800b054(0x14,0x3c,0);
      FUN_0800b0a4(0x1a,uVar4);
      uVar4 = FUN_0800b054(0x14,0x3c,0);
      FUN_0800b0a4(0xd,uVar4);
      uVar4 = FUN_0800b054(0x14,0x3c,0);
      FUN_0800b0a4(0x11,uVar4);
    }
    else if ((*param_1 == -0x56) && (param_1[1] == 'U')) {
      FUN_08005a70(param_1,param_2);
      FUN_0800ff1c(param_1[2],param_1);
    }
  }
  return 0;
}



/* ==== 0800d120 FUN_0800d120 ==== */

/* WARNING: Removing unreachable block (ram,0x0800fb5a) */
/* WARNING: Removing unreachable block (ram,0x0800fb56) */

void FUN_0800d120(int param_1)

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
  local_a0 = FUN_08011f08();
  FUN_08010194();
  puVar14 = &DAT_20006764;
  DAT_20000358 = 0;
  local_8c = FUN_0800c9a8(DAT_20006771,DAT_20006772);
  (&DAT_20006764)[DAT_20000358] = 0x7e;
  uVar5 = DAT_20000358 + 1 & 0xffff;
  (&DAT_20006764)[uVar5] = 0x32;
  uVar5 = uVar5 + 1;
  (&DAT_20006764)[uVar5 & 0xffff] = 0x35;
  DAT_20000358 = (short)uVar5 + 1;
  FUN_0800780a(DAT_200001cb,&DAT_200003a7);
  (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
  uVar5 = DAT_20000358 + 1 & 0xffff;
  (&DAT_20006764)[uVar5] = DAT_200003a8;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006764)[uVar5] = 0x34;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006764)[uVar5] = 0x36;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006764)[uVar5] = 0x30;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006764)[uVar5] = 0x30;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006764)[uVar5] = 0x30;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006764)[uVar5] = 0x30;
  uVar5 = uVar5 + 1 & 0xffff;
  (&DAT_20006764)[uVar5] = 0x30;
  uVar5 = uVar5 + 1;
  (&DAT_20006764)[uVar5 & 0xffff] = 0x30;
  DAT_20000358 = (short)uVar5 + 1;
  FUN_08010194();
  uVar21 = CONCAT44(&DAT_200065ec,local_18);
  local_b0 = &DAT_200065ec;
  cVar20 = SBORROW4(local_18,0xb8);
  cVar17 = local_18 + -0xb8 < 0;
  uVar18 = local_18 == 0xb8;
  if ((bool)uVar18) {
    uVar21 = FUN_0800e6ea();
  }
  iVar7 = (int)uVar21;
  if ((bool)uVar18 || cVar17 != cVar20) {
    cVar20 = SBORROW4(iVar7,0xa4);
    cVar17 = iVar7 + -0xa4 < 0;
    uVar18 = iVar7 == 0xa4;
    if ((bool)uVar18) {
      uVar21 = FUN_0800fad6();
    }
    iVar7 = (int)uVar21;
    if ((bool)uVar18 || cVar17 != cVar20) {
      if (iVar7 == 0x9a) {
        if (local_8c == 0) {
          if (-1 < (int)((uint)DAT_200002d7 << 0x1e)) {
            DAT_200002d8 = DAT_200002d8 & 0xfd;
            DAT_200002d5 = DAT_200002d5 & 0xea;
            DAT_200002d6 = DAT_200002d6 & 10;
            DAT_200002d7 = DAT_200002d7 | 2;
            DAT_200002db = 0;
            DAT_200002da = 0;
            FUN_080111d0(1);
            goto LAB_0800dc9c;
          }
        }
        else if (local_8c == 1) {
          if ((int)((uint)DAT_200002d7 << 0x1e) < 0) {
            DAT_200002d8 = DAT_200002d8 | 2;
            goto LAB_0800dc04;
          }
        }
        else if (local_8c == 2) {
          uVar8 = FUN_0800b054(0x14,0x3c,0);
          FUN_0800b0a4(0xd,uVar8);
          uVar8 = FUN_0800b054(0x14,0x3c,0);
          FUN_0800b0a4(0x1a,uVar8);
          uVar8 = FUN_0800b054(0x14,0x3c,0);
          FUN_0800b0a4(0x11,uVar8);
          DAT_200002d8 = DAT_200002d8 | 8;
LAB_0800dc04:
          DAT_200002d7 = DAT_200002d7 & 0xfc;
          FUN_080111c4(1);
          FUN_080111c4(1);
          goto LAB_0800dc9c;
        }
LAB_0800dc1a:
        uVar15 = 9;
LAB_0800dc9c:
        bVar1 = DAT_200002d7;
        goto LAB_0800fba8;
      }
      if (0x9a < iVar7) {
        switch(iVar7) {
        case 0x9b:
          if (local_8c == 0) {
            if ((int)((uint)DAT_200002d7 << 0x1d) < 0) goto LAB_0800dc1a;
            DAT_200002d5 = DAT_200002d5 & 0x7f;
            FUN_0801105c();
            FUN_080111d0(2);
            DAT_200002d8 = DAT_200002d8 & 0xfb;
            DAT_200002d5 = DAT_200002d5 & 0x15;
            DAT_200002d6 = DAT_200002d6 & 5;
            DAT_200002db = 0;
            DAT_200002da = 0;
            DAT_200002d7 = DAT_200002d7 | 4;
            DAT_20000328 = 1;
          }
          else {
            if ((local_8c != 1) || (-1 < (int)((uint)DAT_200002d7 << 0x1d))) goto LAB_0800dc1a;
            DAT_200002d8 = DAT_200002d8 | 4;
            DAT_200002d7 = DAT_200002d7 & 0xfb;
            DAT_20000280 = &LAB_08006bf0_1;
            FUN_08005b84(&LAB_08006bf0_1,0);
            DAT_20000280 = (undefined1 *)0x0;
            DAT_20000328 = 2;
          }
          goto LAB_0800dc9c;
        case 0x9c:
          uVar8 = 3;
          break;
        case 0x9d:
          uVar8 = 4;
          break;
        case 0x9e:
          FUN_0800780a(*(ushort *)((int)((ulonglong)uVar21 >> 0x20) + 0x1c) >> 8,&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1;
          (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
          DAT_20000358 = (short)uVar5 + 1;
          FUN_0800de90(*(undefined1 *)(local_b0 + 7));
          return;
        case 0x9f:
          FUN_0800c9a8(DAT_20006771,DAT_20006772);
          FUN_0800c9a8(DAT_20006773,DAT_20006774);
          do {
            FUN_0800fb14();
          } while( true );
        case 0xa0:
          FUN_0800780a(DAT_20000350 >> 8,&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1;
          (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
          DAT_20000358 = (short)uVar5 + 1;
          FUN_0800780a((undefined1)DAT_20000350,&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1;
          (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
          DAT_20000358 = (short)uVar5 + 1;
          FUN_0800780a(DAT_20000352 >> 8,&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1;
          (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
          DAT_20000358 = (short)uVar5 + 1;
          puVar9 = &DAT_20000352;
          goto LAB_0800dffe;
        case 0xa1:
          iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
          iVar6 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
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
          if ((599 < uVar5) || (local_a0 <= uVar5)) goto code_r0x0800fbbe;
          local_a0 = (int)local_b0 * 0x30;
          uVar5 = 0;
          local_b0 = (undefined4 *)((int)((int)local_b0 + -2) * 0x30);
          do {
            uVar18 = (*DAT_20000248)(local_a0 + uVar5 & 0xffff);
            local_78[uVar5] = uVar18;
            uVar18 = (*DAT_20000248)((uint)((int)local_b0 + uVar5) & 0xffff);
            local_48[uVar5] = uVar18;
            FUN_08010e5c(200);
            uVar5 = uVar5 + 1 & 0xffff;
          } while (uVar5 < 0x30);
          if (local_84 >> 0xc == 0) {
            uVar5 = 0;
            do {
              FUN_0800780a(local_78[uVar5],&DAT_200003a7);
              (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
              uVar12 = DAT_20000358 + 1;
              (&DAT_20006764)[uVar12 & 0xffff] = DAT_200003a8;
              DAT_20000358 = (short)uVar12 + 1;
              uVar5 = uVar5 + 1 & 0xffff;
            } while (uVar5 < 0x30);
            goto code_r0x0800fbbe;
          }
          uVar5 = 0;
          do {
            FUN_0800780a(local_78[uVar5],&DAT_200003a7);
            FUN_0800780a(local_48[uVar5],&DAT_200003a7);
            uVar18 = FUN_08006e78(local_78[uVar5]);
            local_a8[uVar5] = uVar18;
            uVar18 = FUN_08006e78(local_48[uVar5]);
            local_98[uVar5] = uVar18;
            uVar5 = uVar5 + 1 & 0xffff;
          } while (uVar5 < 6);
          local_b0 = (undefined4 *)CONCAT13(local_a8[3],CONCAT12(local_a8[2],CONCAT11(local_a8[1],local_a8[0])));
          local_ac._0_2_ = CONCAT11(local_a8[5],local_a8[4]);
          local_a0 = CONCAT13(local_98[3],CONCAT12(local_98[2],CONCAT11(local_98[1],local_98[0])));
          local_9c._0_2_ = CONCAT11(local_98[5],local_98[4]);
          FUN_0800360c(&local_84,&DAT_2000023b,6);
          iVar7 = FUN_0800ca00(local_84,local_80,local_b0,local_ac);
          if (iVar7 != 0) {
            FUN_0800360c(&local_84,&DAT_20000235,6);
            iVar7 = FUN_0800ca00(local_b0,local_ac,local_84,local_80);
            if (iVar7 != 0) {
              uVar5 = 0;
              do {
                FUN_0800780a(local_78[uVar5],&DAT_200003a7);
                (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
                uVar12 = DAT_20000358 + 1;
                (&DAT_20006764)[uVar12 & 0xffff] = DAT_200003a8;
                DAT_20000358 = (short)uVar12 + 1;
                uVar5 = uVar5 + 1 & 0xffff;
              } while (uVar5 < 0x30);
              goto code_r0x0800fbbe;
            }
          }
          FUN_0800360c(&local_b0,&DAT_2000023b,6);
          iVar7 = FUN_0800ca00(local_a0,local_9c,local_b0,local_ac);
          if (iVar7 == 0) {
            FUN_0800360c(&local_b0,&DAT_20000235,6);
            iVar7 = FUN_0800ca00(local_a0,local_9c,local_b0,local_ac);
            if (iVar7 == 0) {
              FUN_0800780a(local_78[uVar5],&DAT_200003a7);
              uVar5 = (uint)DAT_20000358;
              (&DAT_20006764)[uVar5] = 0;
              cVar17 = '\0';
              goto LAB_0800face;
            }
          }
          local_b0 = (undefined4 *)0x0;
          do {
            FUN_0800780a(local_78[(int)local_b0],&DAT_200003a7);
            (&DAT_20006764)[DAT_20000358] = 0x46;
            uVar5 = DAT_20000358 + 1;
            (&DAT_20006764)[uVar5 & 0xffff] = 0x46;
            DAT_20000358 = (short)uVar5 + 1;
            local_b0 = (undefined4 *)((uint)((int)local_b0 + 1) & 0xffff);
          } while (local_b0 < &Reserved5);
          goto code_r0x0800fbbe;
        case 0xa2:
          sVar2 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
          sVar3 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
          uVar4 = sVar3 + sVar2 * 0x100;
          uVar5 = (uint)uVar4;
          bVar19 = true;
          if (0x62 < uVar5 - 0xb87) goto LAB_0800e1ac;
          uVar8 = 0x1c;
          DAT_20000340 = uVar4;
          goto LAB_0800f7e8;
        default:
          goto switchD_0800d238_default;
        }
        FUN_0800b0ec(uVar8);
        goto code_r0x0800fbbe;
      }
      if (iVar7 == 0x34) {
        sVar2 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
        DAT_200065bc = sVar2 << 8;
        sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
        DAT_200065bc = sVar2 + DAT_200065bc;
        if (0x6b < DAT_200065bc - 0x203d) {
          DAT_200065bc = 0x203d;
        }
        goto code_r0x0800fbbe;
      }
      if (iVar7 < 0x35) {
        if (iVar7 == 2) {
          uVar15 = 2;
          goto code_r0x0800fbbe;
        }
        if (iVar7 == 3) {
          uVar15 = 3;
          goto code_r0x0800fbbe;
        }
        if (iVar7 == 0x31) {
          uVar21 = FUN_08004162(DAT_200065ac);
          FUN_08004168((int)uVar21,(int)((ulonglong)uVar21 >> 0x20),0x47ae147b,0x3f847ae1);
          uVar18 = FUN_080040c8();
          FUN_0800780a(uVar18,&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1;
          (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
          DAT_20000358 = (short)uVar5 + 1;
          FUN_0800780a(DAT_200065b8 >> 0x18,&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1;
          (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
          DAT_20000358 = (short)uVar5 + 1;
          FUN_0800780a((DAT_200065b8 & 0xffffff) >> 0x10,&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1;
          (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
          DAT_20000358 = (short)uVar5 + 1;
          FUN_0800780a((ushort)DAT_200065b8 >> 8,&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1;
          (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
          sVar2 = (short)uVar5;
          bVar1 = (byte)DAT_200065b8;
          goto LAB_0800f6a8;
        }
        if (iVar7 != 0x33) goto switchD_0800d238_default;
        goto LAB_0800d210;
      }
      if (iVar7 == 0x42) {
        (&DAT_20006764)[DAT_20000358] = 0x30;
        uVar5 = DAT_20000358 + 1;
        (&DAT_20006764)[uVar5 & 0xffff] = 0x30;
        DAT_20000358 = (short)uVar5 + 1;
        FUN_0800780a(local_8c,&DAT_200003a7);
        (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
        uVar5 = DAT_20000358 + 1;
        (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
        DAT_20000358 = (short)uVar5 + 1;
        if (DAT_200001cb < 3) {
          uVar5 = 0;
        }
        else {
          if ((local_8c == 0) || (1 < local_8c)) goto code_r0x0800fbbe;
          uVar5 = local_8c - 1 & 0xff;
        }
        FUN_0800a5f4(uVar5,&DAT_20000358);
        goto code_r0x0800fbbe;
      }
      if (iVar7 == 0x44) {
        local_84 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
        FUN_0800af00(0x3eb,local_84);
        if (local_84 == 0) {
          DAT_2000032c = 0;
        }
        (&DAT_20006764)[DAT_20000358] = 0x30;
        uVar5 = DAT_20000358 + 1;
        (&DAT_20006764)[uVar5 & 0xffff] = 0x30;
        DAT_20000358 = (short)uVar5 + 1;
        if (local_8c == 0xff) {
          FUN_0800780a(DAT_200001ca,&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1;
          (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
          DAT_20000358 = (short)uVar5 + 1;
LAB_0800d9c8:
          uVar5 = 0;
        }
        else {
          FUN_0800780a(local_8c,&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1;
          (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
          DAT_20000358 = (short)uVar5 + 1;
          if (DAT_200001cb < 3) goto LAB_0800d9c8;
          if ((local_8c == 0) || (1 < local_8c)) goto code_r0x0800fbbe;
          uVar5 = local_8c - 1 & 0xff;
        }
        FUN_0800a8e4(uVar5,&DAT_20000358);
        goto code_r0x0800fbbe;
      }
      if (iVar7 == 0x90) {
        iVar7 = FUN_0800fb8c();
      }
      if (iVar7 != 0x99) goto switchD_0800d238_default;
      if (local_8c == 3) {
        uVar5 = 1;
LAB_0800db9a:
        FUN_0800af00(0x3eb,uVar5);
      }
      else {
        if (local_8c == 4) {
          uVar5 = local_84;
          goto LAB_0800db9a;
        }
        uVar15 = 9;
      }
      if (-1 < (int)((uint)DAT_200002d8 << 0x18)) {
        FUN_08007408(0x38,DAT_200002d8 & 0x7f);
      }
      FUN_0800780a(local_8c,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      FUN_0800780a(DAT_200002d8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1 & 0xffff;
      (&DAT_20006764)[uVar5] = DAT_200003a8;
      goto LAB_0800fad0;
    }
    switch(iVar7) {
    case 0xa5:
      uVar5 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
      if (0x15 < uVar5 - 0x4b) goto LAB_0800e6e6;
      DAT_200001d3 = (undefined1)uVar5;
      uVar8 = 0x18;
      break;
    case 0xa6:
      uVar5 = FUN_08004610(DAT_200001dc);
      FUN_0800780a((uVar5 & 0xffff) >> 8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      uVar18 = FUN_08004610(DAT_200001dc);
      FUN_0800780a(uVar18,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      uVar5 = FUN_08004610(DAT_200001e4);
      FUN_0800780a((uVar5 & 0xffff) >> 8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      uVar18 = FUN_08004610(DAT_200001e4);
      FUN_0800780a(uVar18,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      FUN_0800780a(DAT_200001d8 >> 8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      puVar9 = &DAT_200001d8;
      goto LAB_0800dffe;
    case 0xa7:
      sVar2 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
      sVar3 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
      sVar3 = sVar3 + sVar2 * 0x100;
      FUN_08007408(6,sVar3);
      DAT_200001dc = FUN_08004698(sVar3);
      uVar18 = FUN_08004610(DAT_200001dc);
      uVar8 = FUN_08004698(uVar18);
      uVar8 = FUN_08004464(uVar8,DAT_200001e4);
      FUN_08014560(uVar8,0x42c80000);
      DAT_200001d3 = FUN_08004610();
      sVar2 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
      sVar3 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
      sVar3 = sVar3 + sVar2 * 0x100;
      FUN_08007408(8,sVar3);
      DAT_200001e4 = FUN_08004698(sVar3);
      sVar2 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
      DAT_200001d8 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
      DAT_200001d8 = sVar2 + DAT_200001d8;
      uVar5 = (uint)DAT_200001d8;
      uVar8 = 0xc;
      break;
    case 0xa8:
      sVar2 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
      DAT_20000350 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
      DAT_20000350 = sVar2 + DAT_20000350;
      FUN_08007408(0x124);
      sVar2 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
      DAT_20000352 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
      DAT_20000352 = sVar2 + DAT_20000352;
      uVar5 = (uint)DAT_20000352;
      uVar8 = 0x126;
      break;
    case 0xa9:
      iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
      iVar6 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
      uVar5 = iVar6 + iVar7 * 0x100 & 0xffff;
      bVar19 = 0x62 < uVar5 - 0xcb3;
LAB_0800e1ac:
      if (bVar19) goto LAB_0800e6e6;
      DAT_20000342 = (undefined2)uVar5;
      uVar8 = 0x1e;
      break;
    case 0xaa:
      goto code_r0x0800fbbc;
    case 0xab:
      iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
      iVar6 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
      uVar5 = iVar6 + iVar7 * 0x100 & 0xffff;
      if (uVar5 == 0) {
        DAT_20000348 = 0x3f800000;
      }
      else {
        uVar5 = uVar5 - 0x33;
        bVar19 = true;
        if (0x1f0c < uVar5) goto LAB_0800e1ac;
        if (local_a0 < 0x80800000) goto LAB_0800e6e6;
        uVar5 = local_a0 ^ 0x80000000;
        uVar8 = FUN_08004698();
        uVar8 = FUN_08014560(uVar8,0x41200000);
        uVar8 = FUN_08004464(uVar8,uVar5);
        puVar16 = &DAT_20000348;
        DAT_20000348 = FUN_08014560(uVar8,DAT_20000348);
        if (0x1affffe < DAT_20000348 + 0xc0ffffffU) {
          uVar15 = 0x24;
          goto LAB_0800e2dc;
        }
      }
      uVar8 = 0x24;
      iVar7 = DAT_20000348;
      goto LAB_0800e340;
    case 0xac:
      iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
      iVar6 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
      puVar16 = &DAT_2000034c;
      uVar5 = iVar6 + iVar7 * 0x100 & 0xffff;
      if (uVar5 == 0) {
        DAT_2000034c = 0x3f800000;
      }
      else {
        if ((0x1f0c < uVar5 - 0x33) || ((int)local_a0 < 0x800000)) goto LAB_0800e6e6;
        uVar8 = FUN_08004698();
        uVar8 = FUN_08014560(uVar8,0x41200000);
        uVar8 = FUN_08004464(uVar8,local_a0);
        DAT_2000034c = FUN_08014560(uVar8,DAT_2000034c);
        if (0x15ffffe < DAT_2000034c + 0xc0ffffffU) {
          uVar15 = 0x28;
          goto LAB_0800e2dc;
        }
      }
      uVar8 = 0x28;
      iVar7 = DAT_2000034c;
LAB_0800e340:
      FUN_080073dc(uVar8,iVar7);
      goto code_r0x0800fbbe;
    case 0xad:
      sVar2 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
      sVar3 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
      if (DAT_200002f4 != 0) {
        local_b0 = (undefined4 *)FUN_08004698();
        uVar8 = FUN_08004698(sVar3 + sVar2 * 0x100);
        uVar8 = FUN_08004464(uVar8,local_b0);
        puVar16 = &DAT_200002f8;
        DAT_200002f8 = FUN_08014560(uVar8,DAT_200002f8);
        if (DAT_200002f8 + 0xc0ffffffU < 0xbfffff) {
          uVar8 = 0x2c;
          iVar7 = DAT_200002f8;
          goto LAB_0800e340;
        }
        uVar15 = 0x2c;
LAB_0800e2dc:
        uVar15 = FUN_08007360(uVar15);
        *puVar16 = uVar15;
      }
      goto LAB_0800e6e6;
    case 0xae:
      sVar2 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
      DAT_200002e8 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
      DAT_200002e8 = sVar2 + DAT_200002e8;
      FUN_08007408(300);
      sVar2 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
      DAT_200002e6 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
      DAT_200002e6 = sVar2 + DAT_200002e6;
      FUN_08007408(0x12e);
      uVar5 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
      if (uRam2000035c < 10) goto code_r0x0800fbbe;
      DAT_200001d2 = (byte)uVar5;
      uVar8 = 0x152;
      break;
    case 0xaf:
      FUN_0800780a(DAT_200002e8 >> 8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      FUN_0800780a((undefined1)DAT_200002e8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      FUN_0800780a(DAT_200002e6 >> 8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      FUN_0800780a((undefined1)DAT_200002e6,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      uVar5 = (uint)DAT_200001d2;
      goto LAB_0800de94;
    case 0xb0:
      uVar18 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
      *(undefined1 *)local_b0 = uVar18;
      uVar18 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
      *(undefined1 *)((int)local_b0 + 1) = uVar18;
      uVar18 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
      *(undefined1 *)((int)local_b0 + 2) = uVar18;
      uVar18 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
      *(undefined1 *)((int)local_b0 + 3) = uVar18;
      uVar18 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
      *(undefined1 *)(local_b0 + 1) = uVar18;
      uVar18 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
      *(undefined1 *)((int)local_b0 + 5) = uVar18;
      goto code_r0x0800fbbe;
    case 0xb1:
      FUN_080099e8();
      uVar8 = FUN_08006e68(DAT_200001c4);
      FUN_0800780a(uVar8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      uVar8 = FUN_08006e68(DAT_200001c5);
      FUN_0800780a(uVar8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      uVar8 = FUN_08006e68(DAT_200001c6);
      FUN_0800780a(uVar8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      uVar8 = FUN_08006e68(DAT_200001c7);
      FUN_0800780a(uVar8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      uVar8 = FUN_08006e68(DAT_200001c8);
      FUN_0800780a(uVar8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      puVar10 = &DAT_200001c4;
      goto LAB_0800e584;
    case 0xb2:
      FUN_0800c9a8(DAT_20006771,DAT_20006772);
      DAT_200001c4 = FUN_08006e78();
      FUN_0800c9a8(DAT_20006773,DAT_20006774);
      DAT_200001c5 = FUN_08006e78();
      FUN_0800c9a8(DAT_20006775,DAT_20006776);
      DAT_200001c6 = FUN_08006e78();
      FUN_0800c9a8(DAT_20006777,DAT_20006778);
      DAT_200001c7 = FUN_08006e78();
      FUN_0800c9a8(DAT_20006779,DAT_2000677a);
      DAT_200001c8 = FUN_08006e78();
      FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
      DAT_200001c9 = FUN_08006e78();
      iVar7 = FUN_08010680();
      if (iVar7 != 0) goto code_r0x0800fbbe;
      goto LAB_0800e6e6;
    case 0xb3:
      DAT_200001fe = 0;
      DAT_20000242 = 0;
      FUN_08007408(0x14);
      FUN_08007408(0x16,DAT_20000242);
      FUN_0800648c();
      goto code_r0x0800fbbe;
    case 0xb4:
      local_8c = FUN_0800c9a8(DAT_20006771,DAT_20006772);
      FUN_08007408(0x32,local_8c);
      DAT_200001ec = FUN_08007388(0x32);
      goto code_r0x0800fbbe;
    case 0xb5:
      sVar2 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
      DAT_200001b0 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
      DAT_200001b0 = sVar2 + DAT_200001b0;
      FUN_08007408(0x128);
      sVar2 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
      DAT_200001b2 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
      DAT_200001b2 = sVar2 + DAT_200001b2;
      uVar5 = (uint)DAT_200001b2;
      uVar8 = 0x12a;
      break;
    case 0xb6:
      FUN_0800780a(DAT_200001b0 >> 8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      FUN_0800780a((undefined1)DAT_200001b0,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      FUN_0800780a(DAT_200001b2 >> 8,&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      puVar9 = &DAT_200001b2;
LAB_0800dffe:
      FUN_0800de90(*(undefined1 *)puVar9);
      return;
    case 0xb7:
      iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
      if (iVar7 - 1U < 0x77) {
        DAT_20000234 = (undefined1)iVar7;
        goto code_r0x0800fbbe;
      }
LAB_0800e6e6:
      uVar15 = 9;
      goto code_r0x0800fbbe;
    default:
      goto switchD_0800d238_default;
    }
    goto LAB_0800f7e8;
  }
  switch(iVar7) {
  case 0xb9:
    FUN_0800c9a8(DAT_20006771,DAT_20006772);
    uVar18 = FUN_08006e78();
    puVar10 = &DAT_20000235;
    goto LAB_0800e59c;
  case 0xba:
    uVar8 = FUN_08006e68(DAT_20000235);
    FUN_0800780a(uVar8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar8 = FUN_08006e68(DAT_20000236);
    FUN_0800780a(uVar8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar8 = FUN_08006e68(DAT_20000237);
    FUN_0800780a(uVar8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar8 = FUN_08006e68(DAT_20000238);
    FUN_0800780a(uVar8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar8 = FUN_08006e68(DAT_20000239);
    FUN_0800780a(uVar8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    puVar10 = &DAT_20000235;
    goto LAB_0800e584;
  case 0xbb:
    FUN_0800c9a8(DAT_20006771,DAT_20006772);
    uVar18 = FUN_08006e78();
    puVar10 = &DAT_2000023b;
LAB_0800e59c:
    *puVar10 = uVar18;
    FUN_0800c9a8(DAT_20006773,DAT_20006774);
    uVar18 = FUN_08006e78();
    puVar10[1] = uVar18;
    FUN_0800c9a8(DAT_20006775,DAT_20006776);
    uVar18 = FUN_08006e78();
    puVar10[2] = uVar18;
    FUN_0800c9a8(DAT_20006777,DAT_20006778);
    uVar18 = FUN_08006e78();
    puVar10[3] = uVar18;
    FUN_0800c9a8(DAT_20006779,DAT_2000677a);
    uVar18 = FUN_08006e78();
    puVar10[4] = uVar18;
    FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
    uVar18 = FUN_08006e78();
    puVar10[5] = uVar18;
    goto code_r0x0800fbbe;
  case 0xbc:
    uVar8 = FUN_08006e68(DAT_2000023b);
    FUN_0800780a(uVar8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar8 = FUN_08006e68(DAT_2000023c);
    FUN_0800780a(uVar8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar8 = FUN_08006e68(DAT_2000023d);
    FUN_0800780a(uVar8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar8 = FUN_08006e68(DAT_2000023e);
    FUN_0800780a(uVar8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar8 = FUN_08006e68(DAT_2000023f);
    FUN_0800780a(uVar8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    puVar10 = &DAT_2000023b;
LAB_0800e584:
    uVar5 = FUN_08006e68(puVar10[5]);
LAB_0800de94:
    FUN_0800780a(uVar5,&DAT_200003a7);
    uVar5 = (uint)DAT_20000358;
    (&DAT_20006764)[uVar5] = DAT_200003a7;
    cVar17 = DAT_200003a8;
    goto LAB_0800face;
  case 0xbd:
    sVar2 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
    DAT_200001d6 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
    DAT_200001d6 = sVar2 + DAT_200001d6;
    DAT_200001e8 = 0;
    DAT_200001d0 = 0;
    FUN_08007408(10);
    FUN_08007408(0xe,0);
    uVar5 = 0;
    uVar8 = 0x10;
    break;
  case 0xbe:
    iVar7 = 1;
    local_ac = 3;
    do {
      if (iVar7 == 1) {
        FUN_0800780a(local_ac,&DAT_200003a7);
        (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
        uVar5 = DAT_20000358 + 1;
        (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
        DAT_20000358 = (short)uVar5 + 1;
        FUN_0800780a(DAT_200065c0 >> 8,&DAT_200003a7);
        (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
        uVar5 = DAT_20000358 + 1;
        (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
        DAT_20000358 = (short)uVar5 + 1;
        FUN_0800780a((undefined1)DAT_200065c0,&DAT_200003a7);
        (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
        uVar5 = DAT_20000358 + 1;
        (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
        DAT_20000358 = (short)uVar5 + 1;
        FUN_0800780a(DAT_200065c2,&DAT_200003a7);
        (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
        uVar5 = DAT_20000358 + 1;
        (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
        DAT_20000358 = (short)uVar5 + 1;
        FUN_0800780a(DAT_200065c3,&DAT_200003a7);
        (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
        uVar5 = DAT_20000358 + 1;
        (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
        sVar2 = (short)uVar5;
        uVar18 = DAT_200065c4;
LAB_0800d4c6:
        DAT_20000358 = sVar2 + 1;
        FUN_0800780a(uVar18,&DAT_200003a7);
        (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
        uVar5 = DAT_20000358 + 1 & 0xffff;
        (&DAT_20006764)[uVar5] = DAT_200003a8;
LAB_0800d4e0:
        DAT_20000358 = (short)uVar5 + 1;
      }
      else {
        if (iVar7 == 2) {
          FUN_0800780a(DAT_200065c6 >> 8,&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1;
          (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
          DAT_20000358 = (short)uVar5 + 1;
          FUN_0800780a((undefined1)DAT_200065c6,&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1;
          (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
          DAT_20000358 = (short)uVar5 + 1;
          FUN_0800780a(DAT_200065c8 >> 8,&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1;
          (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
          sVar2 = (short)uVar5;
          uVar18 = (undefined1)DAT_200065c8;
          goto LAB_0800d4c6;
        }
        if (iVar7 == 3) {
          FUN_0800780a(*(undefined1 *)(local_b0 + 5),&DAT_200003a7);
          (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
          uVar5 = DAT_20000358 + 1 & 0xffff;
          (&DAT_20006764)[uVar5] = DAT_200003a8;
          goto LAB_0800d4e0;
        }
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 <= local_ac);
    goto code_r0x0800fbbe;
  case 0xbf:
    iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
    if ((iVar7 == 1) || (iVar7 == 2)) {
      sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
      DAT_200065c0 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
      DAT_200065c0 = sVar2 + DAT_200065c0;
      DAT_200065c2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
      DAT_200065c3 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
      DAT_200065c4 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
      DAT_200065c5 = 0xbb;
      FUN_08010050();
    }
    goto code_r0x0800fbbe;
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
code_r0x0800fbbc:
    uVar15 = 4;
    goto code_r0x0800fbbe;
  case 0xc1:
    goto switchD_0800d2a2_caseD_c1;
  case 0xc2:
    FUN_08007334(0x3c,&DAT_200003a9,0x14);
    local_b0 = (undefined4 *)0x0;
    while( true ) {
      FUN_0800780a(*(undefined1 *)((int)local_b0 + 0x200003a9),&DAT_200003a7);
      (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
      uVar5 = DAT_20000358 + 1;
      (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
      DAT_20000358 = (short)uVar5 + 1;
      local_b0 = (undefined4 *)((uint)((int)local_b0 + 1) & 0xffff);
      if ((undefined4 *)0x13 < local_b0) break;
      if (&MemManage < local_b0) {
        *(undefined1 *)((int)local_b0 + 0x200003a9) = 0x20;
      }
    }
    goto code_r0x0800fbbe;
  case 0xc3:
    local_b0 = (undefined4 *)0x0;
    do {
      uVar18 = FUN_0800c9a8((&DAT_20006771)[(int)local_b0 * 2],(&DAT_20006772)[(int)local_b0 * 2]);
      *(undefined1 *)((int)local_b0 + 0x200003a9) = uVar18;
      *(undefined1 *)((int)local_b0 + 0x200003be) = uVar18;
      local_b0 = (undefined4 *)((uint)((int)local_b0 + 1) & 0xffff);
    } while (local_b0 < &BusFault);
    FUN_08009e44(0x3c);
    FUN_080083a0();
    goto code_r0x0800fbbe;
  case 0xc4:
    sVar2 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
    sVar3 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
    DAT_200065be = -(sVar3 + sVar2 * 0x100);
    uVar5 = (uint)DAT_200065be;
    if ((int)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    FUN_08011564(DAT_20000327,uVar5 & 0xffff);
    goto code_r0x0800fbbe;
  case 0xc5:
    FUN_0800766c(&DAT_200065be);
    uVar5 = (uint)DAT_200065be;
    if ((int)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    FUN_0800780a((uVar5 & 0xffff) >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar12 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar12 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar12 + 1;
    uVar5 = uVar5 & 0xff;
    goto LAB_0800e884;
  case 0xd0:
    iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
    if (iVar7 == 0) {
      DAT_2000029c = DAT_2000029c | 1;
    }
    else {
      DAT_2000029c = DAT_2000029c & 0xfe;
      sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
      DAT_20006686 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
      DAT_20006686 = sVar2 + DAT_20006686;
      FUN_08007408(0xc2);
      sVar2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
      DAT_200066b6 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
      DAT_200066b6 = sVar2 + DAT_200066b6;
      FUN_08007408(0xc4);
      sVar2 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
      DAT_200066a0 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_2000677d,DAT_2000677e);
      DAT_200066a0 = sVar2 + DAT_200066a0;
      FUN_08007408(0xc6);
      uVar8 = FUN_0800c9a8(DAT_2000677f,DAT_20006780);
      DAT_20000320 = (byte)uVar8;
      FUN_08007408(200,uVar8);
    }
    uVar5 = (uint)DAT_2000029c;
    uVar8 = 0x30;
    break;
  case 0xd1:
    if ((DAT_2000029c & 1) == 0) {
      (&DAT_20006764)[DAT_20000358] = 0x30;
      uVar18 = 0x31;
    }
    else {
      uVar18 = 0x30;
      (&DAT_20006764)[DAT_20000358] = 0x30;
    }
    (&DAT_20006764)[(ushort)(DAT_20000358 + 1)] = uVar18;
    DAT_20000358 = DAT_20000358 + 2;
    FUN_0800780a(DAT_20006686 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_20006686,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066b6 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066b6,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066a0 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066a0,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_20000320;
    goto LAB_0800e884;
  case 0xd2:
    iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
    pbVar11 = &DAT_2000029c;
    if (iVar7 != 0) {
      DAT_2000029c = DAT_2000029c & 0xfd;
      sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
      DAT_20006688 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
      DAT_20006688 = sVar2 + DAT_20006688;
      FUN_08007408(0xca);
      sVar2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
      DAT_200066b8 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
      DAT_200066b8 = sVar2 + DAT_200066b8;
      FUN_08007408(0xcc);
      sVar2 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
      DAT_200066a2 = sVar2 << 8;
      sVar2 = FUN_0800c9a8(DAT_2000677d,DAT_2000677e);
      DAT_200066a2 = sVar2 + DAT_200066a2;
      FUN_08007408(0xce);
      uVar5 = FUN_0800c9a8(DAT_2000677f,DAT_20006780);
      DAT_20000321 = (byte)uVar5;
      uVar8 = 0xd0;
      break;
    }
LAB_0800f7f0:
    bVar1 = *pbVar11;
    bVar13 = 2;
    goto LAB_0800f7f4;
  case 0xd3:
    if ((int)((uint)DAT_2000029c << 0x1e) < 0) {
      uVar18 = 0x30;
      (&DAT_20006764)[DAT_20000358] = 0x30;
    }
    else {
      (&DAT_20006764)[DAT_20000358] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006764)[(ushort)(DAT_20000358 + 1)] = uVar18;
    DAT_20000358 = DAT_20000358 + 2;
    FUN_0800780a(DAT_20006688 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_20006688,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066b8 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066b8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066a2 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066a2,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_20000321;
    goto LAB_0800e884;
  case 0xd4:
    DAT_2000029c = DAT_2000029c & 0xfb;
    sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
    DAT_2000668a = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
    DAT_2000668a = sVar2 + DAT_2000668a;
    FUN_08007408(0xd2);
    sVar2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
    DAT_200066ba = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
    DAT_200066ba = sVar2 + DAT_200066ba;
    FUN_08007408(0xd4);
    sVar2 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
    DAT_200066a4 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_2000677d,DAT_2000677e);
    DAT_200066a4 = sVar2 + DAT_200066a4;
    FUN_08007408(0xd6);
    uVar5 = FUN_0800c9a8(DAT_2000677f,DAT_20006780);
    DAT_20000322 = (byte)uVar5;
    uVar8 = 0xd8;
    break;
  case 0xd5:
    if ((int)((uint)DAT_2000029c << 0x1d) < 0) {
      uVar18 = 0x30;
      (&DAT_20006764)[DAT_20000358] = 0x30;
    }
    else {
      (&DAT_20006764)[DAT_20000358] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006764)[(ushort)(DAT_20000358 + 1)] = uVar18;
    DAT_20000358 = DAT_20000358 + 2;
    FUN_0800780a(DAT_2000668a >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_2000668a,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066ba >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066ba,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066a4 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066a4,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_20000322;
    goto LAB_0800e884;
  case 0xd6:
    DAT_2000029c = DAT_2000029c & 0xf7;
    sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
    DAT_2000668c = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
    DAT_2000668c = sVar2 + DAT_2000668c;
    FUN_08007408(0xda);
    sVar2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
    DAT_200066bc = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
    DAT_200066bc = sVar2 + DAT_200066bc;
    FUN_08007408(0xdc);
    sVar2 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
    DAT_200066a6 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_2000677d,DAT_2000677e);
    DAT_200066a6 = sVar2 + DAT_200066a6;
    FUN_08007408(0xde);
    uVar5 = FUN_0800c9a8(DAT_2000677f,DAT_20006780);
    DAT_20000323 = (byte)uVar5;
    uVar8 = 0xe0;
    break;
  case 0xd7:
    if ((int)((uint)DAT_2000029c << 0x1c) < 0) {
      uVar18 = 0x30;
      (&DAT_20006764)[DAT_20000358] = 0x30;
    }
    else {
      (&DAT_20006764)[DAT_20000358] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006764)[(ushort)(DAT_20000358 + 1)] = uVar18;
    DAT_20000358 = DAT_20000358 + 2;
    FUN_0800780a(DAT_2000668c >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_2000668c,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066bc >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066bc,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066a6 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066a6,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_20000323;
    goto LAB_0800e884;
  case 0xd8:
    iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
    if (iVar7 == 0) goto code_r0x0800fbbe;
    DAT_2000029c = DAT_2000029c & 0xef;
    sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
    sVar3 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
    DAT_2000668e = sVar3 + sVar2 * 0x100;
    if (0x55 < DAT_2000668e) {
      DAT_2000668e = 0x55;
    }
    FUN_08007408(0xe2);
    sVar2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
    sVar3 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
    DAT_200066be = sVar3 + sVar2 * 0x100;
    if (0x55 < DAT_200066be) {
      DAT_200066be = 0x55;
    }
    FUN_08007408(0xe4);
    uVar5 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
    DAT_20000324 = (byte)uVar5;
    uVar8 = 0xe6;
    break;
  case 0xd9:
    if ((int)((uint)DAT_2000029c << 0x1b) < 0) {
      uVar18 = 0x30;
      (&DAT_20006764)[DAT_20000358] = 0x30;
    }
    else {
      (&DAT_20006764)[DAT_20000358] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006764)[(ushort)(DAT_20000358 + 1)] = uVar18;
    DAT_20000358 = DAT_20000358 + 2;
    FUN_0800780a(DAT_2000668e >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_2000668e,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066be >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066be,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_20000324;
    goto LAB_0800e884;
  case 0xda:
    iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
    if (iVar7 == 0) goto code_r0x0800fbbe;
    DAT_2000029c = DAT_2000029c & 0xdf;
    sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
    sVar3 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
    uVar4 = sVar3 + sVar2 * 0x100;
    if (0x55 < uVar4) {
      uVar4 = 0x55;
    }
    DAT_20006690 = -uVar4;
    FUN_08007408(0xe8,DAT_20006690);
    sVar2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
    sVar3 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
    DAT_200066c0 = -(sVar3 + sVar2 * 0x100);
    FUN_08007408(0xea,DAT_200066c0);
    uVar5 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
    DAT_20000325 = (byte)uVar5;
    uVar8 = 0xec;
    break;
  case 0xdb:
    if ((int)((uint)DAT_2000029c << 0x1a) < 0) {
      uVar18 = 0x30;
      (&DAT_20006764)[DAT_20000358] = 0x30;
    }
    else {
      (&DAT_20006764)[DAT_20000358] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006764)[(ushort)(DAT_20000358 + 1)] = uVar18;
    DAT_20000358 = DAT_20000358 + 2;
    uVar5 = (uint)DAT_20006690;
    if ((int)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    FUN_0800780a((uVar5 & 0xffff) >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar12 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar12 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar12 + 1;
    FUN_0800780a(uVar5 & 0xff,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_200066c0;
    if ((int)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    FUN_0800780a((uVar5 & 0xffff) >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar12 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar12 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar12 + 1;
    FUN_0800780a(uVar5 & 0xff,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_20000325;
    goto LAB_0800e884;
  case 0xdc:
    iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
    if (iVar7 == 0) {
      pbVar11 = &DAT_2000029c;
      bVar13 = 0x40;
      bVar1 = DAT_2000029c;
      goto LAB_0800f7f4;
    }
    DAT_2000029c = DAT_2000029c & 0xbf;
    sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
    DAT_20006692 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
    DAT_20006692 = sVar2 + DAT_20006692;
    FUN_08007408(0xee);
    sVar2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
    DAT_200066c4 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
    DAT_200066c4 = sVar2 + DAT_200066c4;
    sVar2 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
    DAT_200066a8 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_2000677d,DAT_2000677e);
    DAT_200066a8 = sVar2 + DAT_200066a8;
    FUN_08007408(0xf2);
    sVar2 = FUN_0800c9a8(DAT_2000677f,DAT_20006780);
    DAT_20006694 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006781,DAT_20006782);
    DAT_20006694 = sVar2 + DAT_20006694;
    FUN_08007408(0xf4);
    sVar2 = FUN_0800c9a8(uRam20006783,uRam20006784);
    DAT_200066c6 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(uRam20006785,uRam20006786);
    DAT_200066c6 = sVar2 + DAT_200066c6;
    iVar7 = FUN_08011ef8(&DAT_200003a9,0xe);
    if (iVar7 == 0) {
      FUN_08007408(0xf0,DAT_200066c4);
      FUN_08007408(0xf6,DAT_200066c6);
    }
    else {
      DAT_200066c4 = 0xcd0;
      DAT_200066c6 = 0xd34;
    }
    sVar2 = FUN_0800c9a8(uRam20006787,uRam20006788);
    DAT_200066aa = sVar2 << 8;
    sVar2 = FUN_0800c9a8(uRam20006789,uRam2000678a);
    DAT_200066aa = sVar2 + DAT_200066aa;
    uVar5 = (uint)DAT_200066aa;
    uVar8 = 0xf8;
    break;
  case 0xdd:
    if ((int)((uint)DAT_2000029c << 0x19) < 0) {
      uVar18 = 0x30;
      (&DAT_20006764)[DAT_20000358] = 0x30;
    }
    else {
      (&DAT_20006764)[DAT_20000358] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006764)[(ushort)(DAT_20000358 + 1)] = uVar18;
    DAT_20000358 = DAT_20000358 + 2;
    FUN_0800780a(DAT_20006692 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_20006692,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    iVar7 = FUN_08011ef8(&DAT_200003a9,0xe);
    if (iVar7 == 0) {
      DAT_200066c4 = FUN_08007388(0xf0);
      DAT_200066c6 = FUN_08007388(0xf6);
    }
    FUN_0800780a(DAT_200066c4 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066c4,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066a8 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066a8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_20006694 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_20006694,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066c6 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066c6,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066aa >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    sVar2 = (short)uVar5;
    bVar1 = (byte)DAT_200066aa;
    goto LAB_0800f6a8;
  case 0xde:
    iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
    pbVar11 = &DAT_2000029c;
    if (iVar7 == 0) {
      bVar13 = 0x80;
      bVar1 = DAT_2000029c;
      goto LAB_0800f7f4;
    }
    DAT_2000029c = DAT_2000029c & 0x7f;
    sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
    DAT_20006696 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
    DAT_20006696 = sVar2 + DAT_20006696;
    FUN_08007408(0xfa,DAT_20006696);
    sVar2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
    DAT_200066c8 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
    DAT_200066c8 = sVar2 + DAT_200066c8;
    FUN_08007408(0xfc,DAT_200066c8);
    sVar2 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
    DAT_200066ac = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_2000677d,DAT_2000677e);
    DAT_200066ac = sVar2 + DAT_200066ac;
    FUN_08007408(0xfe,DAT_200066ac);
    sVar2 = FUN_0800c9a8(DAT_2000677f,DAT_20006780);
    DAT_20006698 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006781,DAT_20006782);
    DAT_20006698 = sVar2 + DAT_20006698;
    FUN_08007408(0x100,DAT_20006698);
    sVar2 = FUN_0800c9a8(uRam20006783,uRam20006784);
    DAT_200066ca = sVar2 << 8;
    sVar2 = FUN_0800c9a8(uRam20006785,uRam20006786);
    DAT_200066ca = sVar2 + DAT_200066ca;
    FUN_08007408(0x102,DAT_200066ca);
    sVar2 = FUN_0800c9a8(uRam20006787,uRam20006788);
    DAT_200066ae = sVar2 << 8;
    sVar2 = FUN_0800c9a8(uRam20006789,uRam2000678a);
    DAT_200066ae = sVar2 + DAT_200066ae;
    uVar5 = (uint)DAT_200066ae;
    uVar8 = 0x104;
    break;
  case 0xdf:
    if ((int)((uint)DAT_2000029c << 0x18) < 0) {
      uVar18 = 0x30;
      (&DAT_20006764)[DAT_20000358] = 0x30;
    }
    else {
      (&DAT_20006764)[DAT_20000358] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006764)[(ushort)(DAT_20000358 + 1)] = uVar18;
    DAT_20000358 = DAT_20000358 + 2;
    FUN_0800780a(DAT_20006696 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_20006696,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066c8 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066c8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066ac >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066ac,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_20006698 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_20006698,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066ca >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066ca,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066ae >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    sVar2 = (short)uVar5;
    uVar18 = (undefined1)DAT_200066ae;
    goto LAB_0800f550;
  case 0xe0:
    goto switchD_0800d2a2_caseD_e0;
  case 0xe1:
    if ((DAT_20000329 & 1) == 0) {
      (&DAT_20006764)[DAT_20000358] = 0x30;
      uVar18 = 0x31;
    }
    else {
      uVar18 = 0x30;
      (&DAT_20006764)[DAT_20000358] = 0x30;
    }
    (&DAT_20006764)[(ushort)(DAT_20000358 + 1)] = uVar18;
    DAT_20000358 = DAT_20000358 + 2;
    FUN_0800780a(DAT_2000669a >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_2000669a,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066cc >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066cc,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066b0 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    sVar2 = (short)uVar5;
    bVar1 = (byte)DAT_200066b0;
LAB_0800f6a8:
    DAT_20000358 = sVar2 + 1;
    uVar5 = (uint)bVar1;
    goto LAB_0800e884;
  case 0xe2:
    sVar2 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
    sVar3 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
    DAT_200066c2 = -(sVar3 + sVar2 * 0x100);
    FUN_08007408(0x110,DAT_200066c2);
    uVar5 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
    DAT_20000326 = (byte)uVar5;
    uVar8 = 0x112;
    break;
  case 0xe3:
    uVar5 = (uint)DAT_200066c2;
    if ((int)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    FUN_0800780a((uVar5 & 0xffff) >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar12 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar12 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar12 + 1;
    FUN_0800780a(uVar5 & 0xff,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    uVar5 = (uint)DAT_20000326;
LAB_0800e884:
    FUN_0800780a(uVar5,&DAT_200003a7);
    uVar5 = (uint)DAT_20000358;
    (&DAT_20006764)[uVar5] = DAT_200003a7;
    cVar17 = DAT_200003a8;
LAB_0800face:
    uVar5 = uVar5 + 1 & 0xffff;
    (&DAT_20006764)[uVar5] = cVar17;
LAB_0800fad0:
    DAT_20000358 = (short)uVar5 + 1;
    goto code_r0x0800fbbe;
  case 0xe4:
    uVar8 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
    DAT_20000327 = (byte)uVar8;
    uVar5 = (uint)DAT_200065be;
    if ((int)uVar5 < 0) {
      uVar5 = -uVar5;
    }
    FUN_08011564(uVar8,uVar5 & 0xffff);
    uVar5 = (uint)DAT_20000327;
    uVar8 = 0x114;
    break;
  case 0xe5:
    bVar1 = 0;
    local_b0 = (undefined4 *)&DAT_20000410;
    do {
      iVar7 = FUN_0801127c(7,local_b0,8);
      if (iVar7 == 0) {
        uVar8 = FUN_08009f5c();
        DAT_20000327 = FUN_080036e0(uVar8,0x19);
        break;
      }
      uVar8 = FUN_08009f5c();
      DAT_20000327 = FUN_080036e0(uVar8,0x19);
      bVar1 = bVar1 + 1;
    } while (bVar1 < 3);
    bVar1 = DAT_20000327;
LAB_0800fba8:
    FUN_0800780a(bVar1,&DAT_200003a7);
    uVar5 = (uint)DAT_20000358;
    (&DAT_20006764)[uVar5] = DAT_200003a7;
    cVar17 = DAT_200003a8;
    goto LAB_0800face;
  case 0xe6:
    iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
    if (iVar7 == 0) {
      pbVar11 = &DAT_20000329;
      goto LAB_0800f7f0;
    }
    DAT_20000329 = DAT_20000329 & 0xfd;
    sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
    DAT_2000669e = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
    DAT_2000669e = sVar2 + DAT_2000669e;
    FUN_08007408(0x10e,DAT_2000669e);
    sVar2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
    DAT_200066d0 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
    DAT_200066d0 = sVar2 + DAT_200066d0;
    FUN_08007408(0x134,DAT_200066d0);
    sVar2 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
    DAT_200066b4 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_2000677d,DAT_2000677e);
    DAT_200066b4 = sVar2 + DAT_200066b4;
    FUN_08007408(0x136,DAT_200066b4);
    sVar2 = FUN_0800c9a8(DAT_2000677f,DAT_20006780);
    DAT_2000669c = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006781,DAT_20006782);
    DAT_2000669c = sVar2 + DAT_2000669c;
    FUN_08007408(0x10c,DAT_2000669c);
    sVar2 = FUN_0800c9a8(uRam20006783,uRam20006784);
    DAT_200066ce = sVar2 << 8;
    sVar2 = FUN_0800c9a8(uRam20006785,uRam20006786);
    DAT_200066ce = sVar2 + DAT_200066ce;
    FUN_08007408(0x130,DAT_200066ce);
    sVar2 = FUN_0800c9a8(uRam20006787,uRam20006788);
    DAT_200066b2 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(uRam20006789,uRam2000678a);
    DAT_200066b2 = sVar2 + DAT_200066b2;
    uVar5 = (uint)DAT_200066b2;
    uVar8 = 0x132;
    break;
  case 0xe7:
    if ((int)((uint)DAT_20000329 << 0x1e) < 0) {
      uVar18 = 0x30;
      (&DAT_20006764)[DAT_20000358] = 0x30;
    }
    else {
      (&DAT_20006764)[DAT_20000358] = 0x30;
      uVar18 = 0x31;
    }
    (&DAT_20006764)[(ushort)(DAT_20000358 + 1)] = uVar18;
    DAT_20000358 = DAT_20000358 + 2;
    FUN_0800780a(DAT_2000669e >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_2000669e,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066d0 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066d0,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066b4 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066b4,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_2000669c >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_2000669c,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066ce >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a((undefined1)DAT_200066ce,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar5 + 1;
    FUN_0800780a(DAT_200066b2 >> 8,&DAT_200003a7);
    (&DAT_20006764)[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1;
    (&DAT_20006764)[uVar5 & 0xffff] = DAT_200003a8;
    sVar2 = (short)uVar5;
    uVar18 = (undefined1)DAT_200066b2;
LAB_0800f550:
    DAT_20000358 = sVar2 + 1;
    FUN_0800de90(uVar18);
switchD_0800d2a2_caseD_e0:
    iVar7 = FUN_0800c9a8(DAT_20006771,DAT_20006772);
    pbVar11 = &DAT_20000329;
    if (iVar7 == 0) {
      bVar13 = 1;
      bVar1 = DAT_20000329;
LAB_0800f7f4:
      *pbVar11 = bVar1 | bVar13;
      goto code_r0x0800fbbe;
    }
    DAT_20000329 = DAT_20000329 & 0xfe;
    sVar2 = FUN_0800c9a8(DAT_20006773,DAT_20006774);
    DAT_2000669a = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006775,DAT_20006776);
    DAT_2000669a = sVar2 + DAT_2000669a;
    FUN_08007408(0x106);
    sVar2 = FUN_0800c9a8(DAT_20006777,DAT_20006778);
    DAT_200066cc = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
    DAT_200066cc = sVar2 + DAT_200066cc;
    FUN_08007408(0x108);
    sVar2 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
    DAT_200066b0 = sVar2 << 8;
    sVar2 = FUN_0800c9a8(DAT_2000677d,DAT_2000677e);
    DAT_200066b0 = sVar2 + DAT_200066b0;
    uVar5 = (uint)DAT_200066b0;
    uVar8 = 0x10a;
    break;
  case 0xff:
    if (local_8c == 1) {
      DAT_200002d8 = DAT_200002d8 | 0x90;
      DAT_200066a0 = DAT_200066b6 - 0x32;
      DAT_200066a2 = DAT_200066b8 + 0x32;
      DAT_200001ac = 1;
      FUN_0800b078();
      goto code_r0x0800fbbe;
    }
    if (local_8c == 2) {
      FUN_08010194();
      FUN_08007408(0x240,0);
      FUN_080103b4(1);
      goto code_r0x0800fbbe;
    }
    uVar15 = 0x8500bf1;
    if (local_8c == 0x50) {
      disableIRQinterrupts();
      DAT_200002d7 = DAT_200002d7 & 0xfd;
      FUN_080111c4(1);
      uVar8 = FUN_08004698(DAT_200065b8);
      FUN_080073dc(0x6e,uVar8);
      puVar14 = (undefined1 *)0x0;
      do {
        FUN_080111c4(1);
        FUN_080117ac(&local_ac);
        puVar14 = puVar14 + 1;
      } while ((int)puVar14 < 10);
      FUN_08009ed0();
      DAT_200003f3 = 1;
      DAT_200003f8 = DAT_200003f8 & 0xaf;
      FUN_0801162c(0x12,0);
      FUN_080116c4(0x16,1);
      FUN_08011a84();
      FUN_0800b0bc(1);
      enableIRQinterrupts();
      local_b0 = (undefined4 *)0xaaaaaaaa;
    }
    else {
      if (local_8c != 0xe0) goto LAB_0800e6e6;
      puVar14 = (undefined1 *)0x0;
      local_b0 = (undefined4 *)0x0;
      uVar8 = FUN_08004698(DAT_200065b8);
      FUN_080073dc(0x6e,uVar8);
      local_b0 = (undefined4 *)0x0;
    }
    FUN_08014228(0x8500bf1,4,&local_b0);
    FUN_08010b64();
    goto switchD_0800d2a2_caseD_c1;
  default:
switchD_0800d238_default:
    switchD_0800d258::caseD_aa();
LAB_0800d210:
    FUN_0800c9a8(DAT_20006773,DAT_20006774);
    FUN_0800c9a8(DAT_20006775,DAT_20006776);
    FUN_0800c9a8(DAT_20006777,DAT_20006778);
    iVar7 = FUN_0800c9a8(DAT_20006779,DAT_2000677a);
    DAT_200065b8 = iVar7 << 0x18;
    iVar7 = FUN_0800c9a8(DAT_2000677b,DAT_2000677c);
    DAT_200065b8 = DAT_200065b8 + iVar7 * 0x10000;
    iVar7 = FUN_0800c9a8(DAT_2000677d,DAT_2000677e);
    DAT_200065b8 = DAT_200065b8 + iVar7 * 0x100;
    iVar7 = FUN_0800c9a8(DAT_2000677f,DAT_20006780);
    DAT_200065b8 = DAT_200065b8 + iVar7;
    FUN_08009e44(0x6e);
    goto code_r0x0800fbbe;
  }
LAB_0800f7e8:
  FUN_08007408(uVar8,uVar5);
code_r0x0800fbbe:
  FUN_08010194();
  FUN_08009f24(&DAT_20006764,uVar15);
  if ((((local_18 == 0x42) || (local_18 == 0x44)) && (local_8c == 0xff)) && (1 < DAT_200001ca)) {
    switchD_08008852::caseD_c3(&DAT_20006764,(ushort)DAT_200001ca * (DAT_20000358 - 0x11) + 4);
    sRam2000035e = 0;
    uRam20000354 = (undefined1)local_18;
    for (uVar5 = 1; uVar5 < DAT_20000358; uVar5 = uVar5 + 1 & 0xffff) {
      sRam2000035e = (ushort)(byte)puVar14[uVar5] + sRam2000035e;
    }
  }
  else {
    if (0xc < DAT_20000358) {
      switchD_08008852::caseD_c3(&DAT_20006764,DAT_20000358 - 0xd);
    }
    for (uVar5 = 1; uVar5 < DAT_20000358; uVar5 = uVar5 + 1 & 0xffff) {
      local_7c = (byte)puVar14[uVar5] + local_7c & 0xffff;
    }
    uVar5 = ~local_7c;
    FUN_0800780a((uVar5 + 1 & 0xffff) >> 8,&DAT_200003a7);
    cVar17 = DAT_200003a7;
    puVar14[DAT_20000358] = DAT_200003a7;
    cVar20 = DAT_200003a8;
    uVar12 = DAT_20000358 + 1;
    if ((char)local_90 == cVar17) {
      local_88 = 1;
    }
    puVar14[uVar12 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar12 + 1;
    if ((local_90._1_1_ == cVar20) && (local_88 != 0)) {
      local_88 = 2;
    }
    FUN_0800780a(uVar5 + 1 & 0xff,&DAT_200003a7);
    puVar14[DAT_20000358] = DAT_200003a7;
    uVar5 = DAT_20000358 + 1 & 0xffff;
    puVar14[uVar5] = DAT_200003a8;
    uVar5 = uVar5 + 1;
    puVar14[uVar5 & 0xffff] = 0xd;
    DAT_20000358 = (short)uVar5 + 1;
  }
  DAT_2000035a = 0;
  return;
switchD_0800d2a2_caseD_c1:
  uVar5 = 0;
  do {
    FUN_0800780a((&DAT_08014886)[uVar5],&DAT_200003a7);
    if (uVar5 == 0x13) {
      uVar18 = DAT_200065ea;
LAB_0800d888:
      FUN_0800780a(uVar18,&DAT_200003a7);
    }
    else if (uVar5 == 0x12) {
      uVar18 = *(undefined1 *)(local_b0 + 5);
      goto LAB_0800d888;
    }
    puVar14[DAT_20000358] = DAT_200003a7;
    uVar12 = DAT_20000358 + 1;
    puVar14[uVar12 & 0xffff] = DAT_200003a8;
    DAT_20000358 = (short)uVar12 + 1;
    uVar5 = uVar5 + 1 & 0xffff;
  } while (uVar5 < 0x14);
  FUN_0800a4dc();
  goto code_r0x0800fbbe;
}



/* ==== 0800de90 FUN_0800de90 ==== */

void FUN_0800de90(undefined1 param_1)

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
  
  FUN_0800780a(param_1,&DAT_200003a7);
  uVar1 = *(ushort *)(unaff_r5 + 4);
  *(undefined1 *)(unaff_r4 + (uint)uVar1) = *unaff_r7;
  uVar3 = uVar1 + 1;
  *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = unaff_r7[1];
  *(short *)(unaff_r5 + 4) = (short)uVar3 + 1;
  FUN_08010194();
  FUN_08009f24(&DAT_20006764);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (in_stack_00000024 == 0xff)) && (1 < DAT_200001ca)) {
    switchD_08008852::caseD_c3(&DAT_20006764,(ushort)DAT_200001ca * (*(short *)(unaff_r5 + 4) + -0x11) + 4);
    *(undefined2 *)(unaff_r5 + 10) = 0;
    *unaff_r5 = (char)in_stack_00000098;
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      *(ushort *)(unaff_r5 + 10) = (ushort)*(byte *)(unaff_r4 + uVar3) + *(short *)(unaff_r5 + 10);
    }
  }
  else {
    if (0xc < *(ushort *)(unaff_r5 + 4)) {
      switchD_08008852::caseD_c3(&DAT_20006764,*(ushort *)(unaff_r5 + 4) - 0xd);
    }
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar3) + in_stack_00000034 & 0xffff;
    }
    FUN_0800780a((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_200003a7);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
    uVar3 = uVar1 + 1;
    sVar2 = (short)uVar3;
    *(short *)(unaff_r5 + 4) = sVar2;
    *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = DAT_200003a8;
    *(short *)(unaff_r5 + 4) = sVar2 + 1;
    FUN_0800780a(~in_stack_00000034 + 1 & 0xff,&DAT_200003a7);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
    uVar3 = uVar1 + 1;
    uVar4 = uVar3 & 0xffff;
    *(short *)(unaff_r5 + 4) = (short)uVar3;
    *(undefined1 *)(unaff_r4 + uVar4) = DAT_200003a8;
    uVar4 = uVar4 + 1;
    *(undefined1 *)(unaff_r4 + (uVar4 & 0xffff)) = 0xd;
    *(short *)(unaff_r5 + 4) = (short)uVar4 + 1;
  }
  *(undefined2 *)(unaff_r5 + 6) = 0;
  return;
}



/* ==== 0800e6ea FUN_0800e6ea ==== */

void FUN_0800e6ea(void)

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
  
  FUN_0800780a(DAT_20000234,&DAT_200003a7);
  uVar1 = *(ushort *)(unaff_r5 + 4);
  *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
  uVar3 = uVar1 + 1;
  *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = DAT_200003a8;
  *(short *)(unaff_r5 + 4) = (short)uVar3 + 1;
  FUN_08010194();
  FUN_08009f24(&DAT_20006764);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (in_stack_00000024 == 0xff)) && (1 < DAT_200001ca)) {
    switchD_08008852::caseD_c3(&DAT_20006764,(ushort)DAT_200001ca * (*(short *)(unaff_r5 + 4) + -0x11) + 4);
    *(undefined2 *)(unaff_r5 + 10) = 0;
    *unaff_r5 = (char)in_stack_00000098;
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      *(ushort *)(unaff_r5 + 10) = (ushort)*(byte *)(unaff_r4 + uVar3) + *(short *)(unaff_r5 + 10);
    }
  }
  else {
    if (0xc < *(ushort *)(unaff_r5 + 4)) {
      switchD_08008852::caseD_c3(&DAT_20006764,*(ushort *)(unaff_r5 + 4) - 0xd);
    }
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar3) + in_stack_00000034 & 0xffff;
    }
    FUN_0800780a((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_200003a7);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
    uVar3 = uVar1 + 1;
    sVar2 = (short)uVar3;
    *(short *)(unaff_r5 + 4) = sVar2;
    *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = DAT_200003a8;
    *(short *)(unaff_r5 + 4) = sVar2 + 1;
    FUN_0800780a(~in_stack_00000034 + 1 & 0xff,&DAT_200003a7);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
    uVar3 = uVar1 + 1;
    uVar4 = uVar3 & 0xffff;
    *(short *)(unaff_r5 + 4) = (short)uVar3;
    *(undefined1 *)(unaff_r4 + uVar4) = DAT_200003a8;
    uVar4 = uVar4 + 1;
    *(undefined1 *)(unaff_r4 + (uVar4 & 0xffff)) = 0xd;
    *(short *)(unaff_r5 + 4) = (short)uVar4 + 1;
  }
  *(undefined2 *)(unaff_r5 + 6) = 0;
  return;
}



/* ==== 0800fad6 FUN_0800fad6 ==== */

void FUN_0800fad6(void)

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
  
  FUN_08007408(0xc0,0);
  FUN_08007408(0x30,0);
  FUN_08007408(0x3a,0);
  DAT_2000029c = 0;
  DAT_20000329 = 0;
  FUN_08005178();
  FUN_080103b4(0);
  iVar3 = FUN_08007388(0x80);
  *(short *)(in_stack_00000000 + 0x1c) = (short)iVar3;
  if (iVar3 != 300) {
    FUN_08007408(0x80,300);
    *(undefined2 *)(in_stack_00000000 + 0x1c) = 300;
  }
  FUN_08010194();
  FUN_08009f24(&DAT_20006764);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (in_stack_00000024 == 0xff)) && (1 < DAT_200001ca)) {
    switchD_08008852::caseD_c3(&DAT_20006764,(ushort)DAT_200001ca * (*(short *)(unaff_r5 + 4) + -0x11) + 4);
    *(undefined2 *)(unaff_r5 + 10) = 0;
    *unaff_r5 = (char)in_stack_00000098;
    for (uVar4 = 1; uVar4 < *(ushort *)(unaff_r5 + 4); uVar4 = uVar4 + 1 & 0xffff) {
      *(ushort *)(unaff_r5 + 10) = (ushort)*(byte *)(unaff_r4 + uVar4) + *(short *)(unaff_r5 + 10);
    }
  }
  else {
    if (0xc < *(ushort *)(unaff_r5 + 4)) {
      switchD_08008852::caseD_c3(&DAT_20006764,*(ushort *)(unaff_r5 + 4) - 0xd);
    }
    for (uVar4 = 1; uVar4 < *(ushort *)(unaff_r5 + 4); uVar4 = uVar4 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar4) + in_stack_00000034 & 0xffff;
    }
    FUN_0800780a((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_200003a7);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
    uVar4 = uVar1 + 1;
    sVar2 = (short)uVar4;
    *(short *)(unaff_r5 + 4) = sVar2;
    *(undefined1 *)(unaff_r4 + (uVar4 & 0xffff)) = DAT_200003a8;
    *(short *)(unaff_r5 + 4) = sVar2 + 1;
    FUN_0800780a(~in_stack_00000034 + 1 & 0xff,&DAT_200003a7);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
    uVar4 = uVar1 + 1;
    uVar5 = uVar4 & 0xffff;
    *(short *)(unaff_r5 + 4) = (short)uVar4;
    *(undefined1 *)(unaff_r4 + uVar5) = DAT_200003a8;
    uVar5 = uVar5 + 1;
    *(undefined1 *)(unaff_r4 + (uVar5 & 0xffff)) = 0xd;
    *(short *)(unaff_r5 + 4) = (short)uVar5 + 1;
  }
  *(undefined2 *)(unaff_r5 + 6) = 0;
  return;
}



/* ==== 0800fb14 FUN_0800fb14 ==== */

void FUN_0800fb14(void)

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
  
  FUN_08007408(0x80);
  *(undefined2 *)(in_stack_00000000 + 0x1c) = unaff_r7;
  FUN_08010194();
  FUN_08009f24(&DAT_20006764);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (in_stack_00000024 == 0xff)) && (1 < DAT_200001ca)) {
    switchD_08008852::caseD_c3(&DAT_20006764,(ushort)DAT_200001ca * (*(short *)(unaff_r5 + 4) + -0x11) + 4);
    *(undefined2 *)(unaff_r5 + 10) = 0;
    *unaff_r5 = (char)in_stack_00000098;
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      *(ushort *)(unaff_r5 + 10) = (ushort)*(byte *)(unaff_r4 + uVar3) + *(short *)(unaff_r5 + 10);
    }
  }
  else {
    if (0xc < *(ushort *)(unaff_r5 + 4)) {
      switchD_08008852::caseD_c3(&DAT_20006764,*(ushort *)(unaff_r5 + 4) - 0xd);
    }
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar3) + in_stack_00000034 & 0xffff;
    }
    FUN_0800780a((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_200003a7);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
    uVar3 = uVar1 + 1;
    sVar2 = (short)uVar3;
    *(short *)(unaff_r5 + 4) = sVar2;
    *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = DAT_200003a8;
    *(short *)(unaff_r5 + 4) = sVar2 + 1;
    FUN_0800780a(~in_stack_00000034 + 1 & 0xff,&DAT_200003a7);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
    uVar3 = uVar1 + 1;
    uVar4 = uVar3 & 0xffff;
    *(short *)(unaff_r5 + 4) = (short)uVar3;
    *(undefined1 *)(unaff_r4 + uVar4) = DAT_200003a8;
    uVar4 = uVar4 + 1;
    *(undefined1 *)(unaff_r4 + (uVar4 & 0xffff)) = 0xd;
    *(short *)(unaff_r5 + 4) = (short)uVar4 + 1;
  }
  *(undefined2 *)(unaff_r5 + 6) = 0;
  return;
}



/* ==== 0800fb8c FUN_0800fb8c ==== */

void FUN_0800fb8c(void)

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
    FUN_0800780a(DAT_200001ca,&DAT_200003a7);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
    uVar4 = DAT_200003a8;
  }
  else {
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = 0x30;
    uVar4 = 0x31;
  }
  *(undefined1 *)(unaff_r4 + (uint)(ushort)(uVar1 + 1)) = uVar4;
  *(ushort *)(unaff_r5 + 4) = uVar1 + 2;
  FUN_08010194();
  FUN_08009f24(&DAT_20006764);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (in_stack_00000024 == 0xff)) && (1 < DAT_200001ca)) {
    switchD_08008852::caseD_c3(&DAT_20006764,(ushort)DAT_200001ca * (*(short *)(unaff_r5 + 4) + -0x11) + 4);
    *(undefined2 *)(unaff_r5 + 10) = 0;
    *unaff_r5 = (char)in_stack_00000098;
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      *(ushort *)(unaff_r5 + 10) = (ushort)*(byte *)(unaff_r4 + uVar3) + *(short *)(unaff_r5 + 10);
    }
  }
  else {
    if (0xc < *(ushort *)(unaff_r5 + 4)) {
      switchD_08008852::caseD_c3(&DAT_20006764,*(ushort *)(unaff_r5 + 4) - 0xd);
    }
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar3) + in_stack_00000034 & 0xffff;
    }
    FUN_0800780a((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_200003a7);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
    uVar3 = uVar1 + 1;
    sVar2 = (short)uVar3;
    *(short *)(unaff_r5 + 4) = sVar2;
    *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = DAT_200003a8;
    *(short *)(unaff_r5 + 4) = sVar2 + 1;
    FUN_0800780a(~in_stack_00000034 + 1 & 0xff,&DAT_200003a7);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
    uVar3 = uVar1 + 1;
    uVar5 = uVar3 & 0xffff;
    *(short *)(unaff_r5 + 4) = (short)uVar3;
    *(undefined1 *)(unaff_r4 + uVar5) = DAT_200003a8;
    uVar5 = uVar5 + 1;
    *(undefined1 *)(unaff_r4 + (uVar5 & 0xffff)) = 0xd;
    *(short *)(unaff_r5 + 4) = (short)uVar5 + 1;
  }
  *(undefined2 *)(unaff_r5 + 6) = 0;
  return;
}



/* ==== 0800fbbc caseD_aa ==== */

void switchD_0800d258::caseD_aa(void)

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
  
  FUN_08010194();
  FUN_08009f24(&DAT_20006764,4);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (in_stack_00000024 == 0xff)) && (1 < DAT_200001ca)) {
    switchD_08008852::caseD_c3(&DAT_20006764,(ushort)DAT_200001ca * (*(short *)(unaff_r5 + 4) + -0x11) + 4);
    *(undefined2 *)(unaff_r5 + 10) = 0;
    *unaff_r5 = (char)in_stack_00000098;
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      *(ushort *)(unaff_r5 + 10) = (ushort)*(byte *)(unaff_r4 + uVar3) + *(short *)(unaff_r5 + 10);
    }
  }
  else {
    if (0xc < *(ushort *)(unaff_r5 + 4)) {
      switchD_08008852::caseD_c3(&DAT_20006764,*(ushort *)(unaff_r5 + 4) - 0xd);
    }
    for (uVar3 = 1; uVar3 < *(ushort *)(unaff_r5 + 4); uVar3 = uVar3 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar3) + in_stack_00000034 & 0xffff;
    }
    FUN_0800780a((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_200003a7);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
    uVar3 = uVar1 + 1;
    sVar2 = (short)uVar3;
    *(short *)(unaff_r5 + 4) = sVar2;
    *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = DAT_200003a8;
    *(short *)(unaff_r5 + 4) = sVar2 + 1;
    FUN_0800780a(~in_stack_00000034 + 1 & 0xff,&DAT_200003a7);
    uVar1 = *(ushort *)(unaff_r5 + 4);
    *(undefined1 *)(unaff_r4 + (uint)uVar1) = DAT_200003a7;
    uVar3 = uVar1 + 1;
    uVar4 = uVar3 & 0xffff;
    *(short *)(unaff_r5 + 4) = (short)uVar3;
    *(undefined1 *)(unaff_r4 + uVar4) = DAT_200003a8;
    uVar4 = uVar4 + 1;
    *(undefined1 *)(unaff_r4 + (uVar4 & 0xffff)) = 0xd;
    *(short *)(unaff_r5 + 4) = (short)uVar4 + 1;
  }
  *(undefined2 *)(unaff_r5 + 6) = 0;
  return;
}



/* ==== 0800fcd0 FUN_0800fcd0 ==== */

undefined1 * FUN_0800fcd0(void)

{
  undefined1 *puVar1;
  uint uVar2;
  
  puVar1 = &DAT_2000029c;
  if (((int)((uint)DAT_2000029c * 0x40000000) < 0) || (0x42480000 < DAT_200002fc)) {
    uVar2 = (uint)DAT_200002da;
    DAT_200002a8 = 0;
    DAT_200002a9 = 0;
    DAT_200002aa = 0;
    DAT_200002da = (char)(undefined1 *)(uVar2 & 0xfd);
    return (undefined1 *)(uVar2 & 0xfd);
  }
  if (DAT_200002de < DAT_20006688) {
    DAT_200002aa = 0;
    if (((int)((uint)DAT_200002da << 0x1e) < 0) || (DAT_200002a8 = DAT_200002a8 + 1, DAT_200002a8 < 0x14)) goto LAB_0800fd42;
    DAT_200002da = DAT_200002da | 2;
  }
  else {
    DAT_200002a8 = 0;
    if ((-1 < (int)((uint)DAT_200002da << 0x1e)) || (DAT_200002aa = DAT_200002aa + 1, DAT_200002aa < 0x15)) goto LAB_0800fd42;
    DAT_200002da = DAT_200002da & 0xfd;
  }
  DAT_200002aa = 0;
  DAT_200002a8 = 0;
LAB_0800fd42:
  if (((int)((uint)DAT_200002d5 << 0x1e) < 0) || (DAT_200066b8 <= DAT_200002de)) {
    DAT_200002a9 = 0;
    return &DAT_2000029c;
  }
  DAT_200002a9 = DAT_200002a9 + 1;
  if (DAT_20000321 <= DAT_200002a9) {
    DAT_200002a9 = 0;
    DAT_200002d5 = DAT_200002d5 | 2;
    FUN_0800b0a4(7,1);
    puVar1 = (undefined1 *)((uint)DAT_200002d5 << 0x1c);
    if (-1 < (int)puVar1) {
      return (undefined1 *)(uint)DAT_200002d8;
    }
  }
  return puVar1;
}



/* ==== 0800feac FUN_0800feac ==== */

void FUN_0800feac(int param_1)

{
  undefined *puVar1;
  undefined *extraout_r3;
  
  if (param_1 == 0) {
    if (DAT_2000683a == '\0') {
      DAT_2000683b = 5;
      FUN_0800a4a8();
      FUN_0800a4a8();
      return;
    }
  }
  else {
    puVar1 = &DAT_20006858;
    if (param_1 != 1) {
      if (param_1 != 2) {
        return;
      }
      FUN_08008414();
      extraout_r3[8] = 0xaa;
      DAT_20006861 = 0x55;
      DAT_20006862 = 0xb0;
      DAT_20006863 = 2;
      DAT_20006864 = 0;
      DAT_20006865 = 8;
      DAT_20006866 = 0;
      DAT_20006867 = 0;
      DAT_20006868 = 0;
      DAT_20006869 = 0;
      DAT_2000686a = 0;
      DAT_2000686b = 0;
      DAT_2000686c = 0;
      DAT_2000686d = 0;
      puVar1 = extraout_r3;
    }
    *(undefined4 *)(puVar1 + 4) = 0xf;
    FUN_080074d4(1,&DAT_20006858);
  }
  return;
}



/* ==== 0800ff1c FUN_0800ff1c ==== */

void FUN_0800ff1c(undefined4 param_1,int param_2)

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
  DAT_20000356 = *(char *)(param_2 + 6);
  DAT_20000355 = *(byte *)(param_2 + 2);
  DAT_2000685c = 0xe;
  DAT_20006866 = bVar1;
  if (DAT_20000356 == '\0') {
    cVar2 = *(char *)(param_2 + 2);
    if (cVar2 == 'q') {
      DAT_2000683b = 3;
      FUN_0800a26c();
    }
    else {
      if (cVar2 != 'r') {
        if (cVar2 != 's') {
          if (cVar2 == 't') {
            FUN_08008414();
          }
          goto LAB_0800ff84;
        }
        DAT_2000683b = 3;
        if (DAT_20006836 <= DAT_20006834) {
          DAT_20006834 = DAT_20006834 + 1;
          FUN_0800a42c();
          goto LAB_0800ff84;
        }
      }
      DAT_2000683b = 3;
      FUN_0800a340();
    }
  }
LAB_0800ff84:
  if (*(byte *)(param_2 + 2) < 0x75) {
    DAT_20006860 = 0xaa;
    DAT_20006861 = 0x55;
    DAT_20006862 = 0xb0;
    DAT_20006863 = 2;
    DAT_20006864 = 0;
    DAT_20006865 = 8;
    DAT_20006866 = DAT_20000355;
    DAT_20006867 = DAT_20000356;
    uVar3 = 0;
    if (DAT_20006836 != 0) {
      uVar4 = FUN_08004162();
      uVar5 = FUN_08004162(DAT_20006834);
      uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x40590000);
      FUN_08003c14((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)uVar4,(int)((ulonglong)uVar4 >> 0x20));
      uVar3 = FUN_080040c8();
    }
    DAT_20006868 = uVar3;
    DAT_20006869 = 0;
    DAT_2000686a = 0;
    DAT_2000686b = 0;
    DAT_2000686c = 0;
    DAT_2000686d = 0;
    DAT_2000685c = 0xf;
    FUN_080074d4(1);
    if (*(byte *)(param_2 + 2) < 0x73) {
      return;
    }
  }
  if (DAT_20006836 < DAT_20006834) {
    FUN_08008414();
    DAT_20006860 = 0xaa;
    DAT_20006861 = 0x55;
    DAT_20006862 = 0xb0;
    DAT_20006863 = 2;
    DAT_20006864 = 0;
    DAT_20006865 = 8;
    DAT_20006866 = 0x74;
    DAT_20006867 = '\0';
    DAT_20006868 = 0;
    DAT_20006869 = 0;
    DAT_2000686a = 0;
    DAT_2000686b = 0;
    DAT_2000686c = 0;
    DAT_2000686d = 0;
    DAT_2000685c = 0xf;
    FUN_080074d4(1);
  }
  return;
}



/* ==== 08010050 FUN_08010050 ==== */

void FUN_08010050(void)

{
  FUN_08007408(0x76,DAT_200065c0);
  FUN_080073b0(0x78,DAT_200065c2);
  FUN_080073b0(0x79,DAT_200065c3);
  FUN_080073b0(0x7a,DAT_200065c4);
  FUN_080073b0(0x7b,DAT_200065c5);
  return;
}



/* ==== 08010084 FUN_08010084 ==== */

undefined4 FUN_08010084(uint param_1)

{
  byte bVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  bool bVar5;
  bool bVar6;
  undefined8 uVar7;
  
  bVar1 = DAT_200003af;
  DAT_20000468 = param_1;
  uVar2 = FUN_08004698();
  bVar6 = 0x55 < bVar1;
  bVar5 = bVar1 == 0x56;
  if (bVar5) {
    FUN_0801450c(uVar2,0x46027800);
    if (!bVar6 || bVar5) {
      uVar3 = FUN_08014680(uVar2,0x46027800);
      uVar3 = FUN_08004464(uVar3,0x44b5b0db);
      uVar2 = FUN_08014668(uVar2,0x46027800);
      uVar4 = 0x44b5b0db;
LAB_080100ca:
      uVar2 = FUN_08004464(uVar2,uVar4);
      FUN_08014560(uVar2,uVar3);
      FUN_08004410();
      uVar7 = FUN_08011bb4();
      uVar2 = 0x408f9000;
LAB_080100e4:
      FUN_08004168(0,uVar2,(int)uVar7,(int)((ulonglong)uVar7 >> 0x20));
      uVar2 = FUN_08003840();
      goto LAB_08010154;
    }
  }
  else {
    bVar6 = 0x51 < bVar1;
    bVar5 = bVar1 == 0x52;
    if (bVar5) {
      FUN_0801450c(uVar2,0x46027800);
      if (!bVar6 || bVar5) {
        uVar3 = FUN_08014680(uVar2,0x46027800);
        uVar3 = FUN_08004464(uVar3,0x44b9cf91);
        uVar2 = FUN_08014668(uVar2,0x46027800);
        uVar2 = FUN_08004464(uVar2,0x44b9cf91);
        FUN_08014560(uVar2,uVar3);
        FUN_08004410();
        uVar7 = FUN_08011bb4();
        uVar2 = 0x40892800;
        goto LAB_080100e4;
      }
    }
    else {
      FUN_0801450c(uVar2,0x46027800);
      if (!bVar6 || bVar5) {
        uVar3 = FUN_08014680(uVar2,0x46027800);
        uVar3 = FUN_08004464(uVar3,0x44b9cf91);
        uVar2 = FUN_08014668(uVar2,0x46027800);
        uVar4 = 0x44b9cf91;
        goto LAB_080100ca;
      }
    }
  }
  uVar2 = DAT_200001e4;
LAB_08010154:
  if ((param_1 < 0x1518) && (DAT_20000478 = DAT_20000478 + 1, 0x32 < DAT_20000478)) {
    DAT_20000478 = 0x32;
    uVar2 = 0;
  }
  return uVar2;
}



/* ==== 08010194 FUN_08010194 ==== */

void FUN_08010194(void)

{
  DAT_40021001 = 0xac;
  DAT_40020405 = 1;
  return;
}



/* ==== 080101ac FUN_080101ac ==== */

void FUN_080101ac(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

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
  switchD_08009228::caseD_4a(2,3);
  DAT_20000346 = 0;
  DAT_2000032c = 0;
  s_C10000FD99_20000397[0xb] = '\0';
  FUN_0800c1f8();
  FUN_0800c1e8();
  local_1c = DAT_20000450;
  iVar3 = FUN_080036e0(DAT_20000450,1000);
  if (iVar3 - 1U < 0x1000000) {
    DAT_e000e014 = iVar3 - 1U;
    uVar1 = DAT_e000ed20;
    DAT_e000ed20 = uVar1 & 0xffffff | 0xc0000000;
    DAT_e000e018 = 0;
    DAT_e000e010 = 7;
  }
  FUN_080036e0(local_1c,1000000);
  FUN_08010e4c();
  FUN_08006ef4();
  FUN_08008300();
  FUN_0800af84(1);
  FUN_0800af50(1);
  FUN_0800aeb8(0);
  FUN_080075e8(1);
  FUN_0800ca9c(DAT_20000450,0x2580);
  FUN_0800cb74(8);
  DAT_2000024c = 0;
  FUN_08010194();
  FUN_08008a98();
  FUN_08007644(0x3ef,&local_20);
  if (local_20 < 0xc) {
    local_20 = local_20 + 1;
  }
  else {
    local_20 = 1;
  }
  FUN_0800af00(0x3ef);
  FUN_08009fcc();
  DAT_20007037 = 3;
  FUN_08010d3c();
  DAT_2000024c = 0;
  FUN_0800b0bc(0);
  FUN_08009fcc();
  FUN_08010f24();
  FUN_0801108c();
  DAT_200065ea = 0;
  DAT_20000296 = 0;
  DAT_2000029a = 0;
  DAT_2000029b = 0;
  DAT_2000031a = 0;
  DAT_2000031e = 0;
  DAT_2000031f = 0;
  DAT_200002d7 = DAT_200002d7 | 8;
  FUN_08009f10(10);
  FUN_0800b0a4(0xb,1);
  uVar4 = FUN_0800b054(0x14,0x3c,0);
  FUN_0800b0a4(0xd,uVar4);
  DAT_2000024c = 0;
  FUN_08008414();
  FUN_0801108c();
  FUN_08014560(DAT_20006fd4,0x42c80000);
  uVar2 = FUN_08004610();
  uVar4 = FUN_08004698(uVar2);
  FUN_08014560(uVar4,DAT_200002f8);
  DAT_200002f4 = FUN_08004610();
  FUN_08005e6c();
  FUN_08008a98();
  return;
}



/* ==== 080103b4 FUN_080103b4 ==== */

void FUN_080103b4(int param_1)

{
  int iVar1;
  int iVar2;
  
  if (param_1 == 0) {
    iVar2 = 0xc0;
  }
  else {
    iVar2 = 0x240;
  }
  iVar1 = FUN_08007388(iVar2);
  if (iVar1 != 0x3460) {
    FUN_08007408(iVar2 + 2,DAT_20006686);
    FUN_08007408(iVar2 + 4,DAT_200066b6);
    FUN_08007408(iVar2 + 6,DAT_200066a0);
    FUN_08007408(iVar2 + 8,DAT_20000320);
    FUN_08007408(iVar2 + 10,DAT_20006688);
    FUN_08007408(iVar2 + 0xc,DAT_200066b8);
    FUN_08007408(iVar2 + 0xe,DAT_200066a2);
    FUN_08007408(iVar2 + 0x10,DAT_20000321);
    FUN_08007408(iVar2 + 0x12,DAT_2000668a);
    FUN_08007408(iVar2 + 0x14,DAT_200066ba);
    FUN_08007408(iVar2 + 0x16,DAT_200066a4);
    FUN_08007408(iVar2 + 0x18,DAT_20000322);
    FUN_08007408(iVar2 + 0x1a,DAT_2000668c);
    FUN_08007408(iVar2 + 0x1c,DAT_200066bc);
    FUN_08007408(iVar2 + 0x1e,DAT_200066a6);
    FUN_08007408(iVar2 + 0x20,DAT_20000323);
    FUN_08007408(iVar2 + 0x22,DAT_2000668e);
    FUN_08007408(iVar2 + 0x24,DAT_200066be);
    FUN_08007408(iVar2 + 0x26,DAT_20000324);
    FUN_08007408(iVar2 + 0x28,DAT_20006690);
    FUN_08007408(iVar2 + 0x2a,DAT_200066c0);
    FUN_08007408(iVar2 + 0x2c,DAT_20000325);
    FUN_08007408(iVar2 + 0x2e,DAT_20006692);
    FUN_08007408(iVar2 + 0x30,DAT_200066c4);
    FUN_08007408(iVar2 + 0x32,DAT_200066a8);
    FUN_08007408(iVar2 + 0x34,DAT_20006694);
    FUN_08007408(iVar2 + 0x36,DAT_200066c6);
    FUN_08007408(iVar2 + 0x38,DAT_200066aa);
    FUN_08007408(iVar2 + 0x3a,DAT_20006696);
    FUN_08007408(iVar2 + 0x3c,DAT_200066c8);
    FUN_08007408(iVar2 + 0x3e,DAT_200066ac);
    FUN_08007408(iVar2 + 0x40,DAT_20006698);
    FUN_08007408(iVar2 + 0x42,DAT_200066ca);
    FUN_08007408(iVar2 + 0x44,DAT_200066ae);
    FUN_08010194();
    FUN_08007408(iVar2 + 0x46,DAT_2000669a);
    FUN_08007408(iVar2 + 0x48,DAT_200066cc);
    FUN_08007408(iVar2 + 0x4a,DAT_200066b0);
    FUN_08007408(iVar2 + 0x4c,DAT_2000669c);
    FUN_08007408(iVar2 + 0x4e,DAT_2000669e);
    FUN_08007408(iVar2 + 0x50,DAT_200066c2);
    FUN_08007408(iVar2 + 0x52,DAT_20000326);
    FUN_08007408(iVar2 + 0x54,DAT_20000327);
    FUN_08007408(iVar2 + 100,DAT_20000350);
    FUN_08007408(iVar2 + 0x66,DAT_20000352);
    FUN_08007408(iVar2 + 0x68,DAT_200001b0);
    FUN_08007408(iVar2 + 0x6a,DAT_200001b2);
    FUN_08007408(iVar2 + 0x6c,DAT_200002e8);
    FUN_08007408(iVar2 + 0x6e,DAT_200002e6);
    FUN_08007408(iVar2 + 0x70,DAT_200066ce);
    FUN_08007408(iVar2 + 0x72,DAT_200066b2);
    FUN_08007408(iVar2 + 0x74,DAT_200066d0);
    FUN_08007408(iVar2 + 0x76,DAT_200066b4);
    FUN_08007408(iVar2 + 0x92,DAT_200001d2);
    FUN_08007408(iVar2,0x3460);
  }
  return;
}



/* ==== 08010640 FUN_08010640 ==== */

undefined4 FUN_08010640(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_08007966();
  if (iVar1 != 0) {
    FUN_08007918(100);
    iVar1 = FUN_080079e8();
    if (iVar1 != 0) {
      FUN_08007918(param_1);
      FUN_080079e8();
      FUN_08007918(param_2);
      FUN_080079e8();
      FUN_080079b4();
      return 1;
    }
  }
  FUN_080079b4();
  return 0;
}



/* ==== 08010680 FUN_08010680 ==== */

undefined4 FUN_08010680(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08010640(0x60,DAT_200001c4);
  uVar2 = 0;
  if ((((iVar1 != 0) && (iVar1 = FUN_08010640(0x50,DAT_200001c5), uVar2 = 0, iVar1 != 0)) &&
      (iVar1 = FUN_08010640(0x40,DAT_200001c6), uVar2 = 0, iVar1 != 0)) &&
     (((iVar1 = FUN_08010640(0x20,DAT_200001c7), uVar2 = 0, iVar1 != 0 && (iVar1 = FUN_08010640(0x10,DAT_200001c8), uVar2 = 0, iVar1 != 0)) &&
      (iVar1 = FUN_08010640(0,DAT_200001c9), uVar2 = 0, iVar1 != 0)))) {
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 080106d4 FUN_080106d4 ==== */

void FUN_080106d4(ushort *param_1,int param_2,int param_3)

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
  int local_28;
  uint local_24;
  ushort *puStack_20;
  int local_1c;
  int local_18;
  
  local_28 = 0;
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
    FUN_08008a98();
    FUN_08007644(0x3f0,&local_28);
    if ((local_28 < 0) || (0x13 < local_28)) {
      local_28 = 1;
    }
    else {
      local_28 = local_28 + 1;
    }
    FUN_0800af00(0x3f0,local_28);
    FUN_080099e8();
    uVar1 = FUN_08006e68(DAT_200001c4);
    (&DAT_200066dc)[DAT_200001f6] = uVar1;
    DAT_200001f6 = DAT_200001f6 + 1;
    uVar1 = FUN_08006e68(DAT_200001c5);
    (&DAT_200066dc)[DAT_200001f6] = uVar1;
    DAT_200001f6 = DAT_200001f6 + 1;
    uVar1 = FUN_08006e68(DAT_200001c6);
    (&DAT_200066dc)[DAT_200001f6] = uVar1;
    DAT_200001f6 = DAT_200001f6 + 1;
    uVar1 = FUN_08006e68(DAT_200001c7);
    (&DAT_200066dc)[DAT_200001f6] = uVar1;
    DAT_200001f6 = DAT_200001f6 + 1;
    uVar1 = FUN_08006e68(DAT_200001c8);
    (&DAT_200066dc)[DAT_200001f6] = uVar1;
    DAT_200001f6 = DAT_200001f6 + 1;
    uVar1 = FUN_08006e68(DAT_200001c9);
    (&DAT_200066dc)[DAT_200001f6] = uVar1;
    uVar4 = DAT_200001f6 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (undefined1)DAT_200065ca;
    uVar2 = DAT_200002ee;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)((ushort)DAT_200002ee >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)uVar2;
    uVar2 = DAT_200002de;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)((ushort)DAT_200002de >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)uVar2;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = DAT_20006600;
    uVar2 = DAT_200002ea;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)((ushort)DAT_200002ea >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)uVar2;
    uVar2 = DAT_200002ec;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)((ushort)DAT_200002ec >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)uVar2;
    uVar2 = DAT_2000665c;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)((ushort)DAT_2000665c >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)uVar2;
    uVar2 = DAT_2000665e;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)((ushort)DAT_2000665e >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)uVar2;
    uVar2 = DAT_20006664;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)((ushort)DAT_20006664 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)uVar2;
    uVar2 = DAT_20006666;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)((ushort)DAT_20006666 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)uVar2;
    uVar6 = (uint)DAT_20006668;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)(uVar6 * 10 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)(uVar6 * 10);
    uVar2 = DAT_2000666c;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)((ushort)DAT_2000666c >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)uVar2;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = DAT_20006672;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = DAT_20006673;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = DAT_20006676;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = DAT_20006677;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = DAT_20006678;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = DAT_20006674;
    uVar2 = DAT_2000666e;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)((ushort)DAT_2000666e >> 8);
    uVar4 = uVar4 + 1;
    (&DAT_200066dc)[uVar4 & 0xff] = (char)uVar2;
    DAT_200001f6 = (char)uVar4 + 1;
    uVar2 = FUN_08011f14(&DAT_08014886,0xd,4);
    uVar4 = (uint)DAT_200001f6;
    (&DAT_200066dc)[uVar4] = (char)((ushort)uVar2 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200066dc)[uVar4] = (char)uVar2;
    local_24 = uVar4 + 1 & 0xff;
    uVar8 = FUN_08004162(DAT_200065ac);
    FUN_08004168((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0x47ae147b,0x3f847ae1);
    uVar1 = FUN_080040c8();
    (&DAT_200066dc)[local_24] = uVar1;
    local_24 = local_24 + 1 & 0xff;
    uVar8 = FUN_08004162(DAT_200065c6);
    FUN_08004168((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0x9999999a,0x3fb99999);
    uVar1 = FUN_080040c8();
    (&DAT_200066dc)[local_24] = uVar1;
    DAT_200001f6 = (char)local_24 + 1;
    if (local_18 == 0) {
      for (uVar4 = 0; uVar4 < DAT_200001f6; uVar4 = uVar4 + 1 & 0xff) {
        disableIRQinterrupts();
        iVar5 = (*DAT_20000244)(uVar7 + uVar4,(&DAT_200066dc)[uVar4]);
        if (iVar5 == 0) {
          DAT_200001f4 = 0;
          DAT_200001f5 = 0;
          DAT_200001f7 = 0;
          return;
        }
        enableIRQinterrupts();
        FUN_08010e5c(3000);
        DAT_200001f7 = DAT_200001f7 + 1;
      }
      goto LAB_0801094c;
    }
  }
  iVar5 = (*DAT_20000244)(uVar7 + DAT_200001f7,(&DAT_200066dc)[DAT_200001f7]);
  if (iVar5 == 0) {
    DAT_200001f4 = 0;
    DAT_200001f5 = 0;
    DAT_200001f7 = 0;
    return;
  }
  DAT_200001f7 = DAT_200001f7 + 1;
LAB_0801094c:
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
      FUN_08007408(0x14,*param_1);
    }
    else if ((uVar3 & 0x7fff) != 0) {
      *param_1 = 0x8000;
    }
  }
  return;
}



/* ==== 08010a10 FUN_08010a10 ==== */

short FUN_08010a10(byte *param_1,int param_2)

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



/* ==== 08010a30 FUN_08010a30 ==== */

void FUN_08010a30(void)

{
  FUN_08009f9e();
  FUN_0800aea4(8);
  FUN_08009f44();
  FUN_0800aea4(8);
  FUN_08009fb4();
  FUN_0800aea4(8);
  FUN_08009f50();
  FUN_0800aea4(8);
  return;
}



/* ==== 08010a5c __ARM_common_switch8 ==== */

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
                    /* WARNING: Could not recover jumptable at 0x08010a74. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(unaff_lr + (uint)*(byte *)(unaff_lr + uVar1) * 2))();
  return;
}



/* ==== 08010a78 FUN_08010a78 ==== */

uint FUN_08010a78(int param_1,uint param_2)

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



/* ==== 08010aa4 FUN_08010aa4 ==== */

void FUN_08010aa4(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08010abc FUN_08010abc ==== */

void FUN_08010abc(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08010ad4 FUN_08010ad4 ==== */

void FUN_08010ad4(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08010aec FUN_08010aec ==== */

void FUN_08010aec(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08010b04 FUN_08010b04 ==== */

void FUN_08010b04(uint param_1,uint param_2)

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



/* ==== 08010b48 FUN_08010b48 ==== */

void FUN_08010b48(void)

{
  DataSynchronizationBarrier(0xf);
  DAT_e000ed0c = 0x5fa0004;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08010b64 FUN_08010b64 ==== */

void FUN_08010b64(void)

{
  DataSynchronizationBarrier(0xf);
  DAT_e000ed0c = 0x5fa0004;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08010b80 FUN_08010b80 ==== */

void FUN_08010b80(undefined4 *param_1,uint param_2,undefined4 param_3,undefined4 param_4)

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



/* ==== 08010c2c FUN_08010c2c ==== */

void FUN_08010c2c(void)

{
  FUN_08003c14(0,0x3ff00000,0,0);
  return;
}



/* ==== 08010c40 FUN_08010c40 ==== */

void FUN_08010c40(undefined4 param_1,undefined4 param_2)

{
  FUN_080043b0(param_1,param_2,1);
  return;
}



/* ==== 08010c4a FUN_08010c4a ==== */

void FUN_08010c4a(void)

{
  FUN_08003c14(0,0,0,0);
  return;
}



/* ==== 08010c5c FUN_08010c5c ==== */

void FUN_08010c5c(void)

{
  FUN_080043b0(0,0x70000000,0x301);
  return;
}



/* ==== 08010c70 FUN_08010c70 ==== */

void FUN_08010c70(void)

{
  FUN_080043b0(0,0x10000000);
  return;
}



/* ==== 08010c84 FUN_08010c84 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08010c84(short param_1)

{
  short sVar1;
  
  sVar1 = FUN_080036f4((short)(_DAT_08500c6c - param_1) * 0x3c,(int)_DAT_08500c6c - (int)_DAT_08500c68);
  return (int)(short)(sVar1 + 0x19);
}



/* ==== 08010cac vec22_08010cac ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec22_08010cac(void)

{
  DAT_40006058 = 0;
  *DAT_20000050 = DAT_4004500f;
  DAT_20000050 = DAT_20000050 + 1;
  *DAT_20000054 = _DAT_4004500e;
  DAT_20000054 = DAT_20000054 + 1;
  DAT_20000058 = DAT_20000058 + 1;
  DAT_2000004c = FUN_08010c84((int)_DAT_4004500e);
  return;
}



/* ==== 08010cec FUN_08010cec ==== */

void FUN_08010cec(void)

{
  int iVar1;
  undefined1 auStack_28 [36];
  
  FUN_080036dc(auStack_28,0x20);
  iVar1 = FUN_0801127c(3,auStack_28,0x20);
  DAT_2000703e = (undefined1)iVar1;
  if (iVar1 == 0) {
    FUN_080114e4(auStack_28,0x20,3);
    iVar1 = FUN_0801127c(4,auStack_28,0x20);
    if (iVar1 == 0) {
      FUN_080114e4(auStack_28,0x20,4);
      FUN_08010fe4();
      FUN_08011034();
    }
  }
  return;
}



/* ==== 08010d3c FUN_08010d3c ==== */

void FUN_08010d3c(void)

{
  if (DAT_20007037 == '\x01') {
    FUN_080118f0();
    DAT_20007037 = 2;
  }
  else {
    if (DAT_20007037 != '\x03') {
      return;
    }
    FUN_0801177c();
    FUN_08011a3c(1);
    DAT_20007037 = 0;
  }
  return;
}



/* ==== 08010d68 FUN_08010d68 ==== */

void FUN_08010d68(void)

{
  int iVar1;
  undefined1 auStack_28 [32];
  
  FUN_080036dc(auStack_28,0x20);
  iVar1 = FUN_0801127c(5,auStack_28,0x20);
  if (iVar1 != 0) {
    return;
  }
  FUN_08011800(auStack_28,0x20);
  if ((DAT_20006ff8 < 0x42a00001) && (DAT_20006ffc < 0xc1a00001)) {
    DAT_2000700f = 0;
    DAT_20007012 = 0;
  }
  else {
    if (DAT_20007012 < 3) {
      DAT_20007012 = DAT_20007012 + 1;
      return;
    }
    if (DAT_20007012 != 3) {
      return;
    }
    DAT_2000700f = 1;
  }
  return;
}



/* ==== 08010dd0 FUN_08010dd0 ==== */

undefined4 FUN_08010dd0(undefined2 *param_1,char *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (*param_2 == '~') {
    uVar1 = FUN_08011e4e(param_2 + 9);
    if (((~((uVar1 >> 8) + (uVar1 >> 4) + uVar1) + 1 & 0xf) == uVar1 >> 0xc) && (uVar1 = uVar1 & 0xfff, uVar1 + 0x12 < 0xfb)) {
      for (uVar2 = 0; uVar2 < uVar1 + 0xc; uVar2 = uVar2 + 1 & 0xff) {
        uVar3 = (byte)param_2[uVar2 + 1] + uVar3 & 0xffff;
      }
      uVar2 = FUN_08011e4e(param_2 + uVar1 + 0xd);
      if (uVar2 == (~uVar3 + 1 & 0xffff)) {
        *param_1 = (short)uVar1;
        return 1;
      }
    }
  }
  return 0;
}



/* ==== 08010e3c FUN_08010e3c ==== */

void FUN_08010e3c(int param_1)

{
  DAT_20000034 = param_1;
  do {
  } while (0 < param_1);
  return;
}



/* ==== 08010e4c FUN_08010e4c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08010e4c(undefined4 param_1)

{
  DAT_20000038 = param_1;
  _DAT_20000000 = 1;
  return;
}



/* ==== 08010e5c FUN_08010e5c ==== */

void FUN_08010e5c(int param_1)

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



/* ==== 08010e90 FUN_08010e90 ==== */

void FUN_08010e90(byte *param_1,uint param_2)

{
  uint uVar1;
  
  DAT_2000700d = *param_1 & 3;
  DAT_2000700a = 0;
  DAT_2000700c = 0;
  for (uVar1 = 0; uVar1 < param_2 >> 5; uVar1 = uVar1 + 1 & 0xff) {
    DAT_2000700a = DAT_2000700a | (byte)(((param_1[uVar1 * 8] & 0x1f) >> 4) << uVar1) |
                   (byte)(((param_1[uVar1 * 8] & 0x3f) >> 5) << (uVar1 + 4 & 0xff));
    DAT_2000700c = DAT_2000700c | (byte)(((param_1[uVar1 * 8 + 1] & 3) >> 1) << (uVar1 + 4 & 0xff));
  }
  DAT_2000700c = DAT_2000700c | param_1[1] & 1;
  DAT_2000700b = *param_1 >> 1 & 6;
  uVar1 = (param_1[1] & 0x7f) >> 6 | (uint)(*param_1 >> 7) << 1;
  DAT_2000700e = (char)uVar1;
  if (((*param_1 >> 1 & 6) != 0 || DAT_2000700a != 0) || (DAT_2000700c != 0 || uVar1 != 0)) {
    DAT_20007008 = 1;
  }
  return;
}



/* ==== 08010f24 FUN_08010f24 ==== */

void FUN_08010f24(void)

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
      (&DAT_2000701b)[uVar2] = cVar1;
    }
    uVar2 = uVar2 + 1 & 0xff;
    cVar3 = cVar1;
  } while (uVar2 < 0x18);
  return;
}



/* ==== 08010f74 FUN_08010f74 ==== */

void FUN_08010f74(int param_1,uint param_2)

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
    (&DAT_20006fc4)[uVar3] = uVar2;
    uVar6 = FUN_08003bb4((int)uVar6,uVar4,(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
  }
  DAT_20006fd4 = FUN_08003840((int)uVar6,uVar4);
  return;
}



/* ==== 08010fe4 FUN_08010fe4 ==== */

void FUN_08010fe4(void)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  
  uVar1 = 1;
  DAT_20006fbc = DAT_20006f6c;
  do {
    bVar2 = false;
    bVar3 = uVar1 == 0;
    FUN_08014610((&DAT_20006f6c)[uVar1],DAT_20006fbc);
    if (!bVar2 || bVar3) {
      DAT_20006fbc = (&DAT_20006f6c)[uVar1];
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x14);
  return;
}



/* ==== 08011034 FUN_08011034 ==== */

void FUN_08011034(void)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  
  uVar1 = 1;
  DAT_20006fc0 = DAT_20006f6c;
  do {
    bVar2 = false;
    bVar3 = uVar1 == 0;
    FUN_08014610(DAT_20006fc0,(&DAT_20006f6c)[uVar1]);
    if (!bVar2 || bVar3) {
      DAT_20006fc0 = (&DAT_20006f6c)[uVar1];
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x14);
  return;
}



/* ==== 0801105c FUN_0801105c ==== */

undefined4 FUN_0801105c(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 auStack_28 [36];
  
  FUN_080036dc(auStack_28,0x20);
  FUN_080118b8();
  iVar1 = FUN_0801127c(2,auStack_28,0x20);
  if ((iVar1 != 0) || (iVar1 = FUN_080118ca(auStack_28,0x20), uVar2 = 0, iVar1 != 0)) {
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 0801108c FUN_0801108c ==== */

void FUN_0801108c(void)

{
  undefined4 in_r3;
  undefined4 uStack_8;
  
  uStack_8 = in_r3;
  FUN_080117ac(&uStack_8);
  return;
}



/* ==== 08011098 FUN_08011098 ==== */

void FUN_08011098(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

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
    if ((bool)cVar9) goto LAB_0801112a;
    uVar5 = (uint)DAT_200003d6;
    uVar6 = uVar5 + 1;
    uVar7 = uVar6 & 0xff;
    DAT_200003d6 = (byte)uVar6;
    if ((int)uVar2 <= *(int *)(&DAT_20000428 + uVar5 * 4) + 6) {
      uVar2 = FUN_080036e0(uVar2,3,*(int *)(&DAT_20000428 + uVar5 * 4) + 6,&DAT_200003d4,param_4);
    }
    *(uint *)(&DAT_20000424 + uVar7 * 4) = uVar2;
    cVar9 = '\0';
    if (uVar7 < 5) goto LAB_0801112a;
    DAT_200003d6 = 0;
    puVar3 = &DAT_20000428;
  }
  else {
    uVar5 = (uint)DAT_200003d7;
    uVar6 = uVar5 + 1;
    uVar7 = uVar6 & 0xff;
    DAT_200003d7 = (byte)uVar6;
    if (*(int *)(&DAT_2000043c + uVar5 * 4) + -5 <= (int)uVar2) {
      cVar9 = (uVar2 + 0xffff & 1) != 0;
      uVar2 = uVar2 + 0xffff >> 1;
      DAT_200003d7 = 1;
      DAT_20000440 = uVar2;
      goto LAB_0801112a;
    }
    *(uint *)(&DAT_20000438 + uVar7 * 4) = uVar2;
    cVar9 = '\0';
    if (uVar7 < 5) goto LAB_0801112a;
    DAT_200003d7 = 0;
    puVar3 = &DAT_2000043c;
  }
  cVar9 = '\0';
  uVar1 = FUN_08011e30(puVar3,5);
  uVar2 = (uint)uVar1;
LAB_0801112a:
  uVar10 = FUN_08004152((int)(short)uVar2);
  uVar10 = FUN_08004168((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0x5c28f5c3,0x4022028f);
  uVar10 = FUN_08003c14((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0,0x408f4000);
  uVar8 = (undefined4)((ulonglong)uVar10 >> 0x20);
  uVar4 = (undefined4)uVar10;
  FUN_080143c4(uVar4,uVar8,0x33333333,0x3fd33333);
  if (cVar9 == '\0') {
    DAT_20007036 = 2;
  }
  else {
    FUN_08014360(uVar4,uVar8,0x33333333,0xbfd33333);
    if (cVar9 == '\0') {
      DAT_20007036 = 1;
    }
    else {
      DAT_20007036 = 0;
    }
  }
  DAT_20007000 = FUN_08003840(uVar4,uVar8);
  FUN_08014560(DAT_20007000,0xc47a0000);
  FUN_0800aff4();
  return;
}



/* ==== 080111ac FUN_080111ac ==== */

void FUN_080111ac(void)

{
  FUN_08010f24();
  FUN_08008d00(&DAT_20007034,0,0x14);
  return;
}



/* ==== 080111c4 FUN_080111c4 ==== */

void FUN_080111c4(undefined4 param_1)

{
  FUN_08011470(param_1,0);
  return;
}



/* ==== 080111d0 FUN_080111d0 ==== */

void FUN_080111d0(undefined4 param_1)

{
  FUN_08011470(param_1,0,1);
  return;
}



/* ==== 080111dc FUN_080111dc ==== */

undefined4 FUN_080111dc(int param_1,undefined1 *param_2,uint param_3)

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
  FUN_080091e8(1,6);
  FUN_08010e5c(iVar4);
  uVar3 = 0;
  local_28 = &DAT_080148fc + local_20 * 4;
  do {
    FUN_0800a010(local_28[uVar3],iVar4);
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 4);
  for (uVar3 = 0; uVar3 < param_3; uVar3 = uVar3 + 1 & 0xff) {
    uVar1 = FUN_0800a010(0xff,iVar4);
    local_48[uVar3] = uVar1;
  }
  FUN_08010e5c(iVar4);
  switchD_08009228::caseD_4a(1,6);
  FUN_08010e5c(iVar4 << 1);
  iVar4 = FUN_08011ae8(local_48,param_3,auStack_24);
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



/* ==== 0801127c FUN_0801127c ==== */

undefined4 FUN_0801127c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  byte bVar2;
  
  bVar2 = 0;
  do {
    iVar1 = FUN_080111dc(param_1,param_2,param_3);
    if (iVar1 == 0) {
      return 0;
    }
    bVar2 = bVar2 + 1;
  } while (bVar2 < 3);
  return 5;
}



/* ==== 080112a0 FUN_080112a0 ==== */

undefined4 FUN_080112a0(int param_1,undefined1 *param_2,uint param_3)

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
      goto LAB_08011302;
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
    FUN_08011aa8(auStack_4d + uVar4,6);
  }
LAB_08011302:
  FUN_080091e8(1,6);
  local_24 = local_28 << 1;
  FUN_08010e5c();
  uVar5 = 0;
  iVar3 = local_20 * 4;
  do {
    FUN_0800a010((&DAT_080148fc)[uVar5 + iVar3],local_28);
    FUN_08010e5c(local_28);
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 4);
  for (uVar5 = 0; uVar5 < param_3; uVar5 = uVar5 + 1 & 0xff) {
    FUN_0800a010(local_48[uVar5],local_28);
    FUN_08010e5c(local_28);
  }
  FUN_08010e5c(local_28);
  switchD_08009228::caseD_4a(1,6);
  FUN_08010e5c(local_24);
  return 0;
}



/* ==== 0801136c FUN_0801136c ==== */

undefined4 FUN_0801136c(int param_1,int param_2,uint param_3)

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
    iVar1 = FUN_080112a0(local_20,local_1c,local_18,local_48 + 0x34);
    if (iVar1 == 0) {
      if (local_20 == 0) {
        local_28 = 6;
      }
      else if (local_20 == 1) {
        local_28 = 7;
      }
      iVar1 = FUN_0801127c(local_28,local_48,local_18);
      if (iVar1 == 0) {
        uVar3 = 0;
        do {
          if (local_18 >> 3 <= uVar3) {
            return 0;
          }
          uVar2 = 0;
          do {
            if (*(char *)(uVar3 * 6 + local_1c + uVar2) != local_48[uVar3 * 8 + uVar2]) goto LAB_080113e0;
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 6);
          uVar3 = uVar3 + 1 & 0xff;
        } while( true );
      }
    }
LAB_080113e0:
    bVar4 = bVar4 + 1;
    if (2 < bVar4) {
      return 5;
    }
  } while( true );
}



/* ==== 080113ec FUN_080113ec ==== */

undefined4 FUN_080113ec(int param_1,int param_2,uint param_3)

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
    iVar1 = FUN_080112a0(local_20,local_1c,local_18,local_48 + 0x34);
    enableIRQinterrupts();
    if (iVar1 == 0) {
      if (local_20 == 0) {
        local_28 = 6;
      }
      else if (local_20 == 1) {
        local_28 = 7;
      }
      iVar1 = FUN_0801127c(local_28,local_48,local_18);
      if (iVar1 == 0) {
        uVar3 = 0;
        do {
          if (local_18 >> 3 <= uVar3) {
            return 0;
          }
          uVar2 = 0;
          do {
            if (*(char *)(uVar3 * 6 + local_1c + uVar2) != local_48[uVar3 * 8 + uVar2]) goto LAB_08011464;
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 6);
          uVar3 = uVar3 + 1 & 0xff;
        } while( true );
      }
    }
LAB_08011464:
    bVar4 = bVar4 + 1;
    if (2 < bVar4) {
      return 5;
    }
  } while( true );
}



/* ==== 08011470 FUN_08011470 ==== */
/* failed */

/* ==== 080114e4 FUN_080114e4 ==== */

void FUN_080114e4(int param_1,uint param_2,int param_3)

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
        cVar1 = (&DAT_2000701b)[uVar7 * 6 + uVar6];
      }
      else {
        cVar1 = (&DAT_2000701e)[uVar7 * 6 + uVar6];
      }
      if (cVar1 != '\0') {
        uVar3 = (uint)(byte)(cVar1 - 1);
        uVar4 = uVar7 * 8 + uVar6 * 2 & 0xff;
        uVar8 = FUN_08004a5c(*(undefined1 *)(param_1 + uVar4),*(undefined1 *)(param_1 + uVar4 + 1));
        FUN_08003c14((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0,0x412e8480,uVar2,uVar3,iVar9,param_2);
        uVar5 = FUN_08003840();
        (&DAT_20006f6c)[uVar3] = uVar5;
      }
      uVar6 = uVar6 + 1 & 0xff;
    } while (uVar6 < 3);
  }
  return;
}



/* ==== 08011564 FUN_08011564 ==== */

void FUN_08011564(int param_1,undefined4 param_2)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined1 auStack_48 [52];
  
  uVar4 = DAT_200003ec;
  uVar2 = param_1 * 0x19;
  DAT_20000412 = DAT_20000412 & 0xf;
  if (uVar2 < 0x640) {
    if (uVar2 < 900) {
      if (uVar2 < 500) goto LAB_080115ac;
      bVar1 = 0x10;
    }
    else {
      bVar1 = 0x20;
    }
  }
  else {
    bVar1 = 0x30;
  }
  DAT_20000412 = DAT_20000412 | bVar1;
LAB_080115ac:
  if ((int)((uint)DAT_20000410 << 0x18) < 0) {
    uVar3 = FUN_08004688(param_2);
  }
  else {
    uVar4 = DAT_200003e8;
    uVar3 = FUN_08004688(param_2);
  }
  FUN_08004464(uVar3,uVar4);
  bVar1 = FUN_08004610();
  if (bVar1 < 0xf) {
    if (bVar1 != 0) {
      DAT_20000412 = DAT_20000412 & 0xf0 | bVar1;
    }
  }
  else {
    DAT_20000412 = DAT_20000412 & 0xf0 | 0xf;
  }
  FUN_080032d4(auStack_48,"scurr %x %d %x  %d ",DAT_20000412,param_2,bVar1,(int)DAT_200065be);
  FUN_0800ccdc(auStack_48,0x32);
  FUN_08011a18();
  return;
}



/* ==== 0801162c FUN_0801162c ==== */

void FUN_0801162c(int param_1,int param_2)

{
  uint uVar1;
  byte bVar2;
  byte bVar3;
  
  uVar1 = 0;
  do {
    if (param_1 == 0x12) {
      if (param_2 != 0) {
        bVar2 = (&DAT_200003f8)[uVar1 * 6];
        bVar3 = 0x80;
        goto LAB_0801166a;
      }
      bVar2 = (&DAT_200003f8)[uVar1 * 6] & 0x7f;
LAB_08011690:
      (&DAT_200003f8)[uVar1 * 6] = bVar2;
    }
    else {
      if (param_1 == 0x17) {
        if (param_2 == 0) {
          bVar2 = (&DAT_200003f8)[uVar1 * 6];
          bVar3 = 0xfb;
LAB_0801168e:
          bVar2 = bVar2 & bVar3;
          goto LAB_08011690;
        }
        bVar2 = (&DAT_200003f8)[uVar1 * 6];
        bVar3 = 4;
LAB_0801166a:
        bVar2 = bVar2 | bVar3;
        goto LAB_08011690;
      }
      if (param_1 == 0x18) {
        if (param_2 == 0) {
          bVar2 = (&DAT_200003f8)[uVar1 * 6];
          bVar3 = 0xef;
          goto LAB_0801168e;
        }
        bVar2 = (&DAT_200003f8)[uVar1 * 6];
        bVar3 = 0x10;
        goto LAB_0801166a;
      }
      if (param_1 == 0x19) {
        if (param_2 == 0) {
          bVar2 = (&DAT_200003f8)[uVar1 * 6];
          bVar3 = 0xf7;
          goto LAB_0801168e;
        }
        bVar2 = (&DAT_200003f8)[uVar1 * 6];
        bVar3 = 8;
        goto LAB_0801166a;
      }
    }
    uVar1 = uVar1 + 1 & 0xff;
    if (3 < uVar1) {
      FUN_0801136c(0,&DAT_200003f8,0x20);
      return;
    }
  } while( true );
}



/* ==== 080116c4 FUN_080116c4 ==== */

void FUN_080116c4(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined1 *puVar2;
  byte bVar3;
  byte bVar4;
  
  uVar1 = 0;
  do {
    if (param_1 == 0x10) {
      (&DAT_200003fa)[uVar1 * 6] = (&DAT_200003fa)[uVar1 * 6] & 199 | (byte)(param_2 << 3);
    }
    else {
      if (param_1 == 0x15) {
        if (param_2 == 0) {
          puVar2 = &DAT_200003f8 + uVar1 * 6;
          bVar3 = (&DAT_200003fb)[uVar1 * 6] & 0xcf;
        }
        else {
          if (param_2 == 1) {
            puVar2 = &DAT_200003f8 + uVar1 * 6;
            bVar3 = (&DAT_200003fb)[uVar1 * 6] & 0xcf;
            bVar4 = 0x10;
          }
          else if (param_2 == 2) {
            puVar2 = &DAT_200003f8 + uVar1 * 6;
            bVar3 = (&DAT_200003fb)[uVar1 * 6] & 0xcf;
            bVar4 = 0x20;
          }
          else {
            puVar2 = &DAT_200003f8 + uVar1 * 6;
            bVar3 = (&DAT_200003fb)[uVar1 * 6];
            bVar4 = 0x30;
          }
LAB_0801170a:
          bVar3 = bVar3 | bVar4;
        }
      }
      else {
        if (param_1 != 0x16) goto LAB_08011756;
        if (param_2 != 0) {
          if (param_2 == 1) {
            puVar2 = &DAT_200003f8 + uVar1 * 6;
            bVar3 = (&DAT_200003fb)[uVar1 * 6] & 0xf3;
            bVar4 = 8;
          }
          else {
            puVar2 = &DAT_200003f8 + uVar1 * 6;
            bVar3 = (&DAT_200003fb)[uVar1 * 6];
            bVar4 = 0xc;
          }
          goto LAB_0801170a;
        }
        puVar2 = &DAT_200003f8 + uVar1 * 6;
        bVar3 = (&DAT_200003fb)[uVar1 * 6] & 0xf3;
      }
      puVar2[3] = bVar3;
    }
LAB_08011756:
    uVar1 = uVar1 + 1 & 0xff;
    if (3 < uVar1) {
      FUN_0801136c(0,&DAT_200003f8,0x20,&DAT_200003f8,param_4);
      return;
    }
  } while( true );
}



/* ==== 0801177c FUN_0801177c ==== */

void FUN_0801177c(void)

{
  switchD_08009228::caseD_4a(1,4);
  FUN_08010e5c(1);
  FUN_080091e8(1,4);
  FUN_08010e5c(1);
  switchD_08009228::caseD_4a(1,4);
  FUN_08010e5c(1000);
  return;
}



/* ==== 080117ac FUN_080117ac ==== */

void FUN_080117ac(undefined1 *param_1)

{
  int iVar1;
  undefined1 local_30;
  undefined1 local_2f;
  undefined1 local_29;
  
  FUN_080036dc(&local_30,0x20);
  iVar1 = FUN_0801127c(2,&local_30,0x20);
  DAT_200003f0 = local_30;
  DAT_200003f1 = local_2f;
  DAT_200003f2 = local_29;
  if (iVar1 == 0) {
    FUN_08010f74(&local_30,0x20);
    FUN_08011098(&local_30,8);
    FUN_08010e90(&local_30,0x20);
  }
  *param_1 = (char)iVar1;
  return;
}



/* ==== 08011800 FUN_08011800 ==== */

void FUN_08011800(int param_1,uint param_2)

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
    (&DAT_20006fd8)[uVar3] = uVar2;
    uVar1 = uVar3 * 8 + 2 & 0xff;
    uVar5 = FUN_08004a5c(*(undefined1 *)(param_1 + uVar1),*(undefined1 *)(param_1 + uVar1 + 1));
    uVar5 = FUN_08003c14((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x412e8480);
    uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x6f69446,0xc06f245f);
    FUN_08003bb4((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x147ae148,0x4081dc2e);
    uVar2 = FUN_08003840();
    (&DAT_20006fe8)[uVar3] = uVar2;
  }
  DAT_20006ff8 = DAT_20006fd8;
  DAT_20006ffc = DAT_20006fd8;
  if (1 < param_2) {
    for (uVar3 = 1; uVar3 < param_2; uVar3 = uVar3 + 1 & 0xff) {
      cVar4 = 0xdfff9093 < uVar3 * 4;
      FUN_0801450c(DAT_20006ff8,(&DAT_20006fd8)[uVar3]);
      if (cVar4 == '\0') {
        DAT_20006ff8 = (&DAT_20006fd8)[uVar3];
      }
      FUN_08014610(DAT_20006ffc,(&DAT_20006fd8)[uVar3]);
      if (cVar4 == '\0') {
        DAT_20006ffc = (&DAT_20006fd8)[uVar3];
      }
    }
  }
  return;
}



/* ==== 080118b8 FUN_080118b8 ==== */

void FUN_080118b8(void)

{
  undefined4 in_r3;
  undefined1 local_8;
  undefined3 uStack_7;
  
  _local_8 = CONCAT31((int3)((uint)in_r3 >> 8),0xff);
  FUN_080112a0(8,&local_8,1);
  return;
}



/* ==== 080118ca FUN_080118ca ==== */

undefined4 FUN_080118ca(int param_1)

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



/* ==== 080118f0 FUN_080118f0 ==== */

longlong FUN_080118f0(void)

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
    FUN_080112a0(9,&local_10,1);
    iVar1 = FUN_0801127c(6,local_18,8);
    if (iVar1 != 0) {
      return (ulonglong)local_18[0] << 0x20;
    }
    bVar2 = bVar2 + 1;
  } while (bVar2 < 3);
  return CONCAT44(local_18[0],5);
}



/* ==== 08011928 FUN_08011928 ==== */
/* failed */

/* ==== 08011a18 FUN_08011a18 ==== */

void FUN_08011a18(void)

{
  int iVar1;
  byte bVar2;
  
  bVar2 = 0;
  do {
    iVar1 = FUN_0801136c(1,&DAT_20000410,8);
    if (iVar1 == 0) {
      return;
    }
    bVar2 = bVar2 + 1;
  } while (bVar2 < 3);
  return;
}



/* ==== 08011a3c FUN_08011a3c ==== */

void FUN_08011a3c(int param_1)

{
  int iVar1;
  byte bVar2;
  
  FUN_08008438();
  if (param_1 == 0) {
    DAT_20000412 = 0x2e;
    *(undefined1 *)(DAT_200003f4 + 2) = 0x2e;
  }
  bVar2 = 0;
  while ((iVar1 = FUN_080113ec(0,&DAT_200003f8,0x20), iVar1 != 0 || (iVar1 = FUN_0801136c(1,&DAT_20000410,0x20), iVar1 != 0))) {
    bVar2 = bVar2 + 1;
    if (2 < bVar2) {
      return;
    }
  }
  return;
}



/* ==== 08011a84 FUN_08011a84 ==== */

undefined4 FUN_08011a84(void)

{
  int iVar1;
  
  DAT_20007037 = 4;
  iVar1 = FUN_080116c4(0x15,3);
  if (iVar1 == 0) {
    DAT_2000703d = 8;
    return 0;
  }
  return 0xff;
}



/* ==== 08011aa8 FUN_08011aa8 ==== */

void FUN_08011aa8(int param_1,uint param_2)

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



/* ==== 08011ae8 FUN_08011ae8 ==== */

undefined4 FUN_08011ae8(char *param_1,uint param_2,undefined1 *param_3)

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
    FUN_08011aa8(local_28,6);
    if ((local_22 != pcVar3[1]) || (local_21 != pcVar3[2])) {
      uVar5 = 1 << uVar4 & 0xffU | uVar5;
    }
    param_1 = pcVar3 + 3;
  }
  if (uVar5 == 0) {
    uVar2 = 0;
    DAT_20000048 = 0;
    DAT_200003d5 = 0;
  }
  else {
    *local_18 = (char)uVar5;
    uVar2 = 3;
  }
  return uVar2;
}



/* ==== 08011b58 FUN_08011b58 ==== */

undefined4 FUN_08011b58(int param_1)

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
  FUN_0801324c();
  puVar1 = *(undefined4 **)(param_1 + 0x14);
  FUN_08013264();
  if ((puVar1 != DAT_20000168) && (puVar1 != DAT_2000016c)) {
    if (puVar1 != (undefined4 *)&DAT_20000970) {
      if ((puVar1 == &DAT_2000095c) || (puVar1 == (undefined4 *)0x0)) {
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



/* ==== 08011bb4 FUN_08011bb4 ==== */

int FUN_08011bb4(int param_1,uint param_2)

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
        iVar1 = FUN_08010c40(param_1);
        return iVar1;
      }
      if ((int)param_2 < 0) {
        return 0;
      }
      return param_1;
    }
    FUN_080143c4(param_1,param_2,0xfefa39ef);
    if (cVar8 == '\0') {
      FUN_080046a8(2);
      iVar1 = FUN_08010c5c();
      return iVar1;
    }
    FUN_08014360(param_1,param_2,0xd52d3051,0xc0874910);
    if (cVar8 == '\0') {
      FUN_080046a8(2);
      iVar1 = FUN_08010c70();
      return iVar1;
    }
  }
  if (uVar7 < 0x3fd62e43) {
    cVar8 = 0x3e2fffff < uVar7;
    if (!(bool)cVar8) {
      uVar11 = FUN_08003bb4(param_1,param_2,0x8800759c,0x7e37e43c);
      FUN_080143c4((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),0,0x3ff00000);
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
      uVar9 = FUN_08003bce(param_1,param_2,*(undefined4 *)(&DAT_08014a70 + iVar1),*(undefined4 *)(&DAT_08014a74 + iVar1));
      uVar12 = *(undefined8 *)(&DAT_08014a80 + iVar1);
      iVar1 = ((int)param_2 >> 0x1f) * 2 + 1;
    }
    else {
      uVar9 = FUN_08004168(param_1,param_2,0x652b82fe,0x3ff71547);
      FUN_08003bb4((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),*(undefined4 *)(&DAT_08014a60 + iVar1),*(undefined4 *)(&DAT_08014a64 + iVar1));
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
  uVar12 = FUN_08010b80(&LAB_08014a90,5,(int)uVar9,uVar3);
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
  iVar2 = FUN_08010a78();
  if (iVar2 == 4) {
    FUN_08010c70();
  }
  return iVar1;
}



/* ==== 08011e30 FUN_08011e30 ==== */

void FUN_08011e30(int param_1,int param_2)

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



/* ==== 08011e4e FUN_08011e4e ==== */

ushort FUN_08011e4e(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  byte bVar2;
  int extraout_r3;
  
  uVar1 = FUN_0800c9a8(*param_1,param_1[1],param_3,param_1,param_4);
  bVar2 = FUN_0800c9a8(*(undefined1 *)(extraout_r3 + 2),*(undefined1 *)(extraout_r3 + 3));
  return CONCAT11(bVar2,uVar1) << 8 | (ushort)bVar2;
}



/* ==== 08011e70 FUN_08011e70 ==== */

void FUN_08011e70(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint in_r3;
  uint uVar4;
  undefined8 uVar5;
  uint local_18;
  
  uVar1 = DAT_200001b8;
  DAT_200003f9 = 0;
  DAT_200003ff = 0;
  DAT_20000405 = 0;
  DAT_2000040b = 0;
  if (0x13 < DAT_200001ad) {
    DAT_200001ad = 0;
  }
  uVar4 = 0;
  local_18 = in_r3;
  do {
    if ((uVar1 & 1 << uVar4) != 0) {
      for (uVar2 = uVar4; uVar2 < 0x18; uVar2 = uVar2 + 1 & 0xff) {
        if ((byte)(&DAT_2000701b)[uVar2] - 1 == uVar4) {
          local_18 = uVar2;
          break;
        }
      }
      uVar5 = FUN_080036e0(local_18,6);
      iVar3 = (int)uVar5 * 6;
      (&DAT_200003f9)[iVar3] = (&DAT_200003f9)[iVar3] | (byte)(1 << ((uint)((ulonglong)uVar5 >> 0x20) & 0xff));
    }
    uVar4 = uVar4 + 1 & 0xff;
    if (0x13 < uVar4) {
      if (uVar1 != DAT_200001c0) {
        DAT_200001c0 = uVar1;
        FUN_080113ec(0,&DAT_200003f8,0x20);
      }
      return;
    }
  } while( true );
}



/* ==== 08011ef8 FUN_08011ef8 ==== */

undefined4 FUN_08011ef8(int param_1,int param_2)

{
  if (*(char *)(param_1 + param_2) == '*') {
    return 1;
  }
  return 0;
}



/* ==== 08011f08 FUN_08011f08 ==== */

undefined4 FUN_08011f08(void)

{
  return DAT_200002fc;
}



/* ==== 08011f14 FUN_08011f14 ==== */

undefined8 FUN_08011f14(undefined4 param_1,int param_2,char param_3)

{
  int iVar1;
  bool bVar2;
  undefined4 local_18;
  
  iVar1 = 0;
  local_18 = param_2;
  while (bVar2 = param_3 != '\0', param_3 = param_3 + -1, bVar2) {
    *(char *)((int)&local_18 + iVar1) = (&DAT_08014886)[param_2 + iVar1] + -0x30;
    iVar1 = (int)(char)((char)iVar1 + '\x01');
  }
  return CONCAT44(local_18,(uint)(ushort)((char)local_18 * 100 + local_18._2_1_ * 10 + (short)local_18._3_1_));
}



/* ==== 080120c8 vec1_080120c8 ==== */

void vec1_080120c8(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007d94(1);
  cVar2 = FUN_08007d94(0x21);
  if (cVar1 != '\0') {
    FUN_08007ad4(1);
    DAT_2000032c = 0;
    DAT_20000060 = DAT_20000060 + 1;
  }
  if (cVar2 != '\0') {
    FUN_08007ad4(0x21);
    DAT_20000070 = DAT_20000070 + 1;
  }
  return;
}



/* ==== 08012118 vec2_08012118 ==== */

void vec2_08012118(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007d94(2);
  cVar2 = FUN_08007d94(0x22);
  if (cVar1 != '\0') {
    FUN_08007ad4(2);
    DAT_2000032c = 0;
    DAT_20000064 = DAT_20000064 + 1;
  }
  if (cVar2 != '\0') {
    FUN_08007ad4(0x22);
    DAT_20000074 = DAT_20000074 + 1;
  }
  return;
}



/* ==== 08012168 vec3_08012168 ==== */

void vec3_08012168(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007d94(3);
  cVar2 = FUN_08007d94(0x23);
  if (cVar1 != '\0') {
    FUN_08007ad4(3);
    DAT_2000032c = 0;
    DAT_20000068 = DAT_20000068 + 1;
  }
  if (cVar2 != '\0') {
    FUN_08007ad4(0x23);
    DAT_2000032c = 0;
    DAT_20000078 = DAT_20000078 + 1;
  }
  return;
}



/* ==== 080121b8 vec4_080121b8 ==== */

void vec4_080121b8(void)

{
  char cVar1;
  char cVar2;
  int iVar3;
  
  cVar1 = FUN_08007d94(4);
  cVar2 = FUN_08007d94(0x24);
  if (cVar1 != '\0') {
    FUN_08007ad4(4);
    DAT_2000006c = DAT_2000006c + 1;
  }
  if (cVar2 != '\0') {
    DAT_2000032c = 0;
    DAT_2000007c = DAT_2000007c + 1;
    iVar3 = FUN_080091fc(1,5);
    if (iVar3 == 0) {
      DAT_2000005c = 0;
      DAT_2000024c = 5;
      if (DAT_20007037 == '\x04') {
        DAT_20007037 = '\x06';
      }
    }
    FUN_08007ad4(0x24);
  }
  return;
}



/* ==== 08012230 FUN_08012230 ==== */

undefined4 FUN_08012230(uint param_1)

{
  int extraout_r1;
  int extraout_r1_00;
  
  if (((param_1 & 3) == 0) && ((FUN_080036f4(param_1,100), extraout_r1 != 0 || (FUN_080036f4(param_1,400), extraout_r1_00 == 0)))) {
    return 1;
  }
  return 0;
}



/* ==== 08012258 FUN_08012258 ==== */

uint FUN_08012258(uint param_1)

{
  return (~(param_1 + ((param_1 & 0xff) >> 4) + ((param_1 & 0xfff) >> 8)) + 1) * 0x1000 + (param_1 & 0xfff) & 0xffff;
}



/* ==== 08012274 FUN_08012274 ==== */

undefined4 FUN_08012274(int param_1,uint param_2)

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
    uVar1 = FUN_08010c40();
    return uVar1;
  }
  if ((int)param_2 < 0x100000) {
    if ((param_2 & 0x7fffffff) == 0 && param_1 == 0) {
      FUN_080046a8(2);
      uVar1 = FUN_08010c2c();
      return uVar1;
    }
    if ((int)param_2 < 0) {
      FUN_080046a8(1);
      uVar1 = FUN_08010c4a();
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
    FUN_080142fc(uVar1,uVar6,0,0);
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
    uVar17 = FUN_08010b80(&DAT_08014ab8,3,uVar5,uVar10);
    uVar17 = FUN_08004168((int)uVar17,(int)((ulonglong)uVar17 >> 0x20),uVar5,uVar10);
    uVar18 = FUN_08010b80(&DAT_08014ad0,4,uVar5,uVar10);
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



/* ==== 080125c8 FUN_080125c8 ==== */

void FUN_080125c8(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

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
    FUN_08010c40(param_1);
    return;
  }
  if ((int)param_2 < 0x100000) {
    if ((param_2 & 0x7fffffff) == 0 && param_1 == 0) {
      FUN_080046a8(2);
      FUN_08010c2c();
      return;
    }
    if ((int)param_2 < 0) {
      FUN_080046a8(1);
      FUN_08010c4a();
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
  uVar5 = FUN_08012274((int)uVar5,uVar2 & 0xfffff | (iVar4 + 0x3ff) * 0x100000);
  uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x1526e50e,0x3fdbcb7b);
  uVar7 = FUN_08004168((int)uVar6,uVar3,0x11f12b36,0x3d59fef3);
  uVar5 = FUN_08003bb4((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
  uVar6 = FUN_08004168((int)uVar6,uVar3,0x509f6000,0x3fd34413);
  FUN_08003bb4((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
  return;
}



/* ==== 080126b4 FUN_080126b4 ==== */

undefined8 FUN_080126b4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *extraout_r2;
  undefined4 *puVar2;
  uint extraout_r3;
  uint uVar3;
  undefined4 uVar4;
  
  DAT_200065ae = 0;
  FUN_0800c1f8();
  FUN_0800c1e8();
  uVar4 = DAT_20000450;
  iVar1 = FUN_080036e0(DAT_20000450,1000);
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
  FUN_08010e4c();
  FUN_0800c814();
  FUN_08006ef4();
  FUN_08004df0();
  FUN_08006e2c();
  FUN_0800c24c();
  FUN_08008414();
  uVar4 = 1;
  iVar1 = FUN_08013cc8(&LAB_08004e2c_1,"AppTaskCreate",0x80,0,1,&DAT_20000004);
  if (iVar1 != 1) {
    return CONCAT44(uVar4,0xffffffff);
  }
  FUN_080136a8();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0801276c FUN_0801276c ==== */

undefined8 FUN_0801276c(uint param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uStack_20;
  
  iVar4 = (param_1 & 0xff) + 2000;
  iVar1 = FUN_08012230(iVar4);
  iVar3 = ((param_1 >> 0x18) - 8) * 0xe10 + (param_2 & 0xff) * 0x3c +
          (param_2 >> 8 & 0xff) +
          ((uint)*(ushort *)(&UNK_080148ca + iVar1 * 0x18 + (param_1 >> 8 & 0xff) * 2) + (param_1 >> 0x10 & 0xff)) * 0x15180 +
          ((param_1 & 0xff) + 0x1e) * 0x1e13380 + -0x15180;
  for (iVar1 = 0x7b2; iVar1 < iVar4; iVar1 = iVar1 + 1) {
    iVar2 = FUN_08012230(iVar1);
    if (iVar2 != 0) {
      iVar3 = iVar3 + 0x15180;
    }
  }
  return CONCAT44(uStack_20,iVar3);
}



/* ==== 080127f4 FUN_080127f4 ==== */

void FUN_080127f4(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = DAT_20000134;
  FUN_080130fc(DAT_20000128 + 4);
  if ((param_1 == -1) && (param_2 != 0)) {
    FUN_08013234(&DAT_20000970,DAT_20000128 + 4);
    return;
  }
  uVar2 = uVar1 + param_1;
  *(uint *)(DAT_20000128 + 4) = uVar2;
  if (uVar2 < uVar1) {
    FUN_08013204(DAT_2000016c,DAT_20000128 + 4);
  }
  else {
    FUN_08013204(DAT_20000168,DAT_20000128 + 4);
    if (uVar2 < DAT_20000150) {
      DAT_20000150 = uVar2;
      return;
    }
  }
  return;
}



/* ==== 0801284c FUN_0801284c ==== */

void FUN_0801284c(int param_1)

{
  uint uVar1;
  
  FUN_0801324c();
  DAT_20000130 = DAT_20000130 + 1;
  if (DAT_20000128 == 0) {
    DAT_20000128 = param_1;
    if (DAT_20000130 == 1) {
      uVar1 = 0;
      do {
        FUN_080131e8(&DAT_200007f4 + uVar1 * 5);
        uVar1 = uVar1 + 1;
      } while (uVar1 < 0xf);
      FUN_080131e8(&DAT_20000920);
      FUN_080131e8(&DAT_20000934);
      FUN_080131e8(&DAT_20000948);
      FUN_080131e8(&DAT_2000095c);
      FUN_080131e8(&DAT_20000970);
      DAT_20000168 = &DAT_20000920;
      DAT_2000016c = &DAT_20000934;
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
  FUN_08013234(&DAT_200007f4 + uVar1 * 5,param_1 + 4);
  FUN_08013264();
  if ((DAT_2000013c != 0) && (*(uint *)(DAT_20000128 + 0x2c) < *(uint *)(param_1 + 0x2c))) {
    FUN_080132c4();
  }
  return;
}



/* ==== 08012908 FUN_08012908 ==== */

void FUN_08012908(void)

{
  FUN_0801324c();
  if (DAT_20000170 == 0) {
    FUN_080131e8(&DAT_20000984);
    FUN_080131e8(&DAT_20000998);
    DAT_2000017c = &DAT_20000984;
    DAT_20000180 = &DAT_20000998;
    DAT_20000170 = FUN_080138dc(10,0xc,0);
    if (DAT_20000170 != 0) {
      FUN_080132dc(DAT_20000170,&LAB_08012950);
    }
  }
  FUN_08013264();
  return;
}



/* ==== 08012958 FUN_08012958 ==== */

void FUN_08012958(void)

{
  int iVar1;
  bool bVar2;
  
  while (DAT_2000012c != 0) {
    FUN_080136fc();
    bVar2 = DAT_2000095c != 0;
    FUN_08013fe8();
    if (bVar2) {
      FUN_0801324c();
      iVar1 = *(int *)(DAT_20000968 + 0xc);
      FUN_080130fc(iVar1 + 4);
      DAT_20000130 = DAT_20000130 + -1;
      DAT_2000012c = DAT_2000012c + -1;
      FUN_08013264();
      FUN_08012a46(iVar1);
    }
  }
  return;
}



/* ==== 080129b0 FUN_080129b0 ==== */

void FUN_080129b0(uint *param_1,undefined4 param_2)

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



/* ==== 080129d6 FUN_080129d6 ==== */

undefined4 FUN_080129d6(uint *param_1,undefined4 param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  uVar2 = param_1[0xe];
  uVar3 = 0;
  if (param_1[0x10] == 0) {
    if (*param_1 == 0) {
      uVar3 = FUN_08013f20(param_1[1]);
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



/* ==== 08012a46 FUN_08012a46 ==== */

void FUN_08012a46(int param_1)

{
  FUN_08013280(*(undefined4 *)(param_1 + 0x30));
  FUN_08013280(param_1);
  return;
}



/* ==== 08012a58 FUN_08012a58 ==== */

void FUN_08012a58(void)

{
  DAT_200001a0 = &DAT_200009b0;
  DAT_200001a4 = 0;
  DAT_20000190 = &DAT_200065a0;
  DAT_200065a4 = 0;
  DAT_200065a0 = 0;
  DAT_200009b0 = &DAT_200065a0;
  DAT_200009b4 = 0x5bf0;
  DAT_20000198 = 0x5bf0;
  DAT_20000194 = 0x5bf0;
  DAT_2000019c = 0x80000000;
  return;
}



/* ==== 08012ab4 FUN_08012ab4 ==== */

/* WARNING: Removing unreachable block (ram,0x08012ad8) */
/* WARNING: Removing unreachable block (ram,0x08012ada) */

void FUN_08012ab4(undefined4 param_1,int param_2,int param_3,undefined4 param_4,uint param_5,undefined4 *param_6,undefined4 *param_7)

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
  FUN_080131fe(param_7 + 1);
  FUN_080131fe(param_7 + 6);
  param_7[4] = param_7;
  param_7[9] = param_7;
  param_7[6] = 0xf - param_5;
  param_7[0x15] = 0;
  param_7[0x16] = 0;
  *(undefined1 *)(param_7 + 0x17) = 0;
  uVar3 = FUN_08012fc0(iVar1 + param_3 * 4 + -4 & 0xfffffff8,param_1,param_4);
  *param_7 = uVar3;
  if (param_6 != (undefined4 *)0x0) {
    *param_6 = param_7;
  }
  return;
}



/* ==== 08012b40 FUN_08012b40 ==== */

void FUN_08012b40(undefined4 *param_1)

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
      goto LAB_08012b7c;
    }
    param_1[1] = param_1[1] + puVar2[1];
    puVar2 = *(undefined4 **)*puVar1;
  }
  *param_1 = puVar2;
LAB_08012b7c:
  if (puVar1 != param_1) {
    *puVar1 = param_1;
  }
  return;
}



/* ==== 08012b8c FUN_08012b8c ==== */

undefined4 FUN_08012b8c(int param_1,uint param_2,uint param_3,uint param_4)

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
  FUN_08013204(uVar1,param_1 + 4);
  return 0;
}



/* ==== 08012bc4 FUN_08012bc4 ==== */

bool FUN_08012bc4(int param_1)

{
  int iVar1;
  
  FUN_0801324c();
  iVar1 = *(int *)(param_1 + 0x38);
  FUN_08013264();
  return iVar1 == 0;
}



/* ==== 08012be0 FUN_08012be0 ==== */

int FUN_08012be0(int param_1,int *param_2,undefined4 param_3)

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
      FUN_080133ec(iVar4,iVar2 * 0x24 + param_1,1,param_3);
      iVar2 = iVar2 + 1;
    } while (iVar4 != iVar3);
  }
  return iVar2;
}



/* ==== 08012c38 FUN_08012c38 ==== */
/* failed */

/* ==== 08012ce0 FUN_08012ce0 ==== */

void FUN_08012ce0(uint param_1,int param_2,int param_3,undefined4 param_4)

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
  FUN_080136fc();
  uVar1 = FUN_08012d9c(&local_1c);
  if (local_1c == 0) {
    if (param_2 == 0) {
      uVar4 = 0;
      if (param_1 <= uVar1) {
        FUN_08013fe8();
        iVar3 = *(int *)(*(int *)(DAT_2000017c + 0xc) + 0xc);
        FUN_080130fc(iVar3 + 4);
        if ((*(int *)(iVar3 + 0x1c) == 1) && (iVar2 = FUN_08012b8c(iVar3,*(int *)(iVar3 + 0x18) + param_1,uVar1,param_1,iVar2), iVar2 != 0)) {
          iVar2 = FUN_08014118(iVar3,0,param_1,0,0);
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
    FUN_08013300(DAT_20000170,param_1 - uVar1,uVar4);
    iVar2 = FUN_08013fe8();
    if (iVar2 == 0) {
      FUN_080132c4();
      return;
    }
  }
  else {
    FUN_08013fe8();
  }
  return;
}



/* ==== 08012d7c FUN_08012d7c ==== */

void FUN_08012d7c(void)

{
  if (*DAT_20000168 == 0) {
    DAT_20000150 = 0xffffffff;
  }
  else {
    DAT_20000150 = *(undefined4 *)(*(int *)(DAT_20000168[3] + 0xc) + 4);
  }
  return;
}



/* ==== 08012d9c FUN_08012d9c ==== */

uint FUN_08012d9c(uint *param_1)

{
  uint uVar1;
  bool bVar2;
  
  uVar1 = FUN_08013ddc();
  bVar2 = uVar1 < DAT_20000178;
  if (bVar2) {
    FUN_08012dc4();
  }
  *param_1 = (uint)bVar2;
  DAT_20000178 = uVar1;
  return uVar1;
}



/* ==== 08012dc4 FUN_08012dc4 ==== */

void FUN_08012dc4(void)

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
        FUN_080130fc(uVar4 + 4);
        (**(code **)(uVar4 + 0x24))(uVar4);
      } while (*(int *)(uVar4 + 0x1c) != 1);
      uVar2 = *(int *)(uVar4 + 0x18) + uVar5;
      if (uVar2 <= uVar5) break;
      *(uint *)(uVar4 + 0x10) = uVar4;
      *(uint *)(uVar4 + 4) = uVar2;
      FUN_08013204(DAT_2000017c,uVar4 + 4);
    }
    iVar3 = FUN_08014118(uVar4,0,uVar5,0,0);
  } while (iVar3 != 0);
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08012e64 FUN_08012e64 ==== */

void FUN_08012e64(int param_1)

{
  char cVar1;
  int iVar2;
  
  FUN_0801324c();
  cVar1 = *(char *)(param_1 + 0x45);
  while (('\0' < cVar1 && (*(int *)(param_1 + 0x24) != 0))) {
    iVar2 = FUN_08013f84(param_1 + 0x24);
    if (iVar2 != 0) {
      FUN_080135cc();
    }
    cVar1 = cVar1 + -1;
  }
  *(undefined1 *)(param_1 + 0x45) = 0xff;
  FUN_08013264();
  FUN_0801324c();
  cVar1 = *(char *)(param_1 + 0x44);
  while (('\0' < cVar1 && (*(int *)(param_1 + 0x10) != 0))) {
    iVar2 = FUN_08013f84(param_1 + 0x10);
    if (iVar2 != 0) {
      FUN_080135cc();
    }
    cVar1 = cVar1 + -1;
  }
  *(undefined1 *)(param_1 + 0x44) = 0xff;
  FUN_08013264();
  return;
}



/* ==== 08012ed4 FUN_08012ed4 ==== */

int FUN_08012ed4(int param_1)

{
  uint uVar1;
  
  FUN_080034dc();
  for (uVar1 = FUN_08003528(param_1); uVar1 < 0xf; uVar1 = uVar1 + 1) {
    *(undefined1 *)(param_1 + uVar1) = 0x20;
  }
  *(undefined1 *)(param_1 + uVar1) = 0;
  return param_1 + uVar1;
}



/* ==== 08012ef8 FUN_08012ef8 ==== */

uint FUN_08012ef8(uint param_1)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = 0;
  FUN_080136fc();
  if (DAT_20000190 == (int *)0x0) {
    FUN_08012a58();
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
          FUN_08012b40();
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
  FUN_08013fe8();
  if ((uVar4 & 7) == 0) {
    return uVar4;
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08012fa8 FUN_08012fa8 ==== */

int FUN_08012fa8(void)

{
  if (DAT_20000128 != 0) {
    *(int *)(DAT_20000128 + 0x50) = *(int *)(DAT_20000128 + 0x50) + 1;
  }
  return DAT_20000128;
}



/* ==== 08012fc0 FUN_08012fc0 ==== */

int FUN_08012fc0(int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + -4) = 0x1000000;
  *(undefined4 *)(param_1 + -8) = param_2;
  *(undefined **)(param_1 + -0xc) = &DAT_08012e25;
  *(undefined4 *)(param_1 + -0x20) = param_3;
  return param_1 + -0x40;
}



/* ==== 08012fe0 vec23_08012fe0 ==== */

void vec23_08012fe0(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007dc0(0x17);
  cVar2 = FUN_08007dc0(0x37);
  if (cVar1 != '\0') {
    if ((int)((uint)DAT_40044f5e << 0x1b) < 0) {
      DAT_40044f5e = DAT_40044f5e & 0xef;
      FUN_08007b2c(0x17);
    }
    if ((int)((uint)DAT_40044f5e << 0x1c) < 0) {
      DAT_40044f5e = DAT_40044f5e & 0xf7;
      FUN_08007b2c(0x17);
      DAT_20000080 = DAT_20000080 + 1;
    }
  }
  if (cVar2 != '\0') {
    FUN_08007b2c(0x37);
    DAT_20000084 = DAT_20000084 + 1;
  }
  return;
}



/* ==== 0801304c vec8_0801304c ==== */

void vec8_0801304c(void)

{
  FUN_08007b84(8);
  (&DAT_200005b4)[DAT_20000106 & 0x1ff] = DAT_40041112;
  DAT_20000106 = DAT_20000106 + 1;
  return;
}



/* ==== 0801307c vec7_0801307c ==== */

void vec7_0801307c(void)

{
  FUN_08007b84(7);
  if (DAT_20000104 != 0) {
    DAT_40041110 = *DAT_20000100;
    DAT_20000100 = DAT_20000100 + 1;
    DAT_20000104 = DAT_20000104 + -1;
  }
  return;
}



/* ==== 080130b0 vec11_080130b0 ==== */

void vec11_080130b0(void)

{
  FUN_08007b84(0xb);
  (&DAT_20006764)[DAT_20000108 & 0x1ff] = DAT_40041312;
  DAT_20000108 = DAT_20000108 + 1;
  return;
}



/* ==== 080130e0 vec10_080130e0 ==== */

void vec10_080130e0(void)

{
  FUN_08007b84(10);
  DAT_40041310 = *DAT_200000d0;
  return;
}



/* ==== 080130fc FUN_080130fc ==== */

void FUN_080130fc(int param_1)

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



/* ==== 08013120 FUN_08013120 ==== */

int FUN_08013120(int param_1,undefined4 param_2,undefined4 *param_3,undefined4 param_4)

{
  int iVar1;
  uint extraout_r2;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 0xf;
  FUN_080136fc(param_1,param_2,param_2,param_4,param_4);
  if (DAT_20000130 <= extraout_r2) {
    do {
      iVar3 = iVar3 + -1;
      iVar1 = FUN_08012be0(iVar2 * 0x24 + param_1,&DAT_200007f4 + iVar3 * 5,1);
      iVar2 = iVar1 + iVar2;
    } while (iVar3 != 0);
    iVar3 = FUN_08012be0(iVar2 * 0x24 + param_1,DAT_20000168,2);
    iVar1 = FUN_08012be0((iVar3 + iVar2) * 0x24 + param_1,DAT_2000016c,2);
    iVar1 = iVar1 + iVar3 + iVar2;
    iVar3 = FUN_08012be0(iVar1 * 0x24 + param_1,&DAT_2000095c,4);
    iVar3 = iVar3 + iVar1;
    iVar2 = FUN_08012be0(iVar3 * 0x24 + param_1,&DAT_20000970,3);
    iVar2 = iVar2 + iVar3;
    if (param_3 != (undefined4 *)0x0) {
      *param_3 = DAT_20000164;
    }
  }
  FUN_08013fe8();
  return iVar2;
}



/* ==== 080131b4 FUN_080131b4 ==== */

void FUN_080131b4(undefined4 param_1,undefined4 param_2)

{
  undefined1 auStack_38 [52];
  
  FUN_080032d4(auStack_38,&DAT_080131d0,param_2);
  FUN_0800ccdc(auStack_38,0x32);
  return;
}



/* ==== 080131e8 FUN_080131e8 ==== */

void FUN_080131e8(undefined4 *param_1)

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



/* ==== 080131fe FUN_080131fe ==== */

void FUN_080131fe(int param_1)

{
  *(undefined4 *)(param_1 + 0x10) = 0;
  return;
}



/* ==== 08013204 FUN_08013204 ==== */

void FUN_08013204(int *param_1,uint *param_2)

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



/* ==== 08013234 FUN_08013234 ==== */

void FUN_08013234(int *param_1,int param_2)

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



/* ==== 0801324c FUN_0801324c ==== */

void FUN_0801324c(void)

{
  disableIRQinterrupts();
  DAT_200001a8 = DAT_200001a8 + 1;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}



/* ==== 08013264 FUN_08013264 ==== */

void FUN_08013264(void)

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



/* ==== 08013280 FUN_08013280 ==== */

void FUN_08013280(int param_1)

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
    FUN_080136fc();
    DAT_20000194 = *(int *)(param_1 + -4) + DAT_20000194;
    FUN_08012b40((int *)(param_1 + -8));
    FUN_08013fe8();
  }
  return;
}



/* ==== 080132c4 FUN_080132c4 ==== */

void FUN_080132c4(void)

{
  DAT_e000ed04 = 0x10000000;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}



/* ==== 080132dc FUN_080132dc ==== */

void FUN_080132dc(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if ((&DAT_200007b4)[uVar1 * 2] == 0) {
      (&DAT_200007b4)[uVar1 * 2] = param_2;
      *(undefined4 *)(uVar1 * 8 + 0x200007b8) = param_1;
      return;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  return;
}



/* ==== 08013300 FUN_08013300 ==== */

void FUN_08013300(int param_1,undefined4 param_2,undefined4 param_3)

{
  FUN_0801324c();
  if (*(char *)(param_1 + 0x44) == -1) {
    *(undefined1 *)(param_1 + 0x44) = 0;
  }
  if (*(char *)(param_1 + 0x45) == -1) {
    *(undefined1 *)(param_1 + 0x45) = 0;
  }
  FUN_08013264();
  if (*(int *)(param_1 + 0x38) == 0) {
    FUN_080135fc(param_1 + 0x24,param_2,param_3);
  }
  FUN_08012e64(param_1);
  return;
}



/* ==== 08013344 FUN_08013344 ==== */

void FUN_08013344(int param_1)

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
    FUN_080136fc();
    FUN_080127f4(extraout_r2,0);
    iVar1 = FUN_08013fe8();
    if (iVar1 != 0) {
      return;
    }
  }
  FUN_080132c4();
  return;
}



/* ==== 08013374 FUN_08013374 ==== */

void FUN_08013374(int param_1)

{
  FUN_0801324c();
  if (param_1 == 0) {
    param_1 = DAT_20000128;
  }
  FUN_080130fc(param_1 + 4);
  if (*(int *)(param_1 + 0x28) != 0) {
    FUN_080130fc(param_1 + 0x18);
  }
  DAT_2000014c = DAT_2000014c + 1;
  if (param_1 == DAT_20000128) {
    FUN_08013234(&DAT_2000095c,param_1 + 4);
    DAT_2000012c = DAT_2000012c + 1;
  }
  else {
    DAT_20000130 = DAT_20000130 + -1;
    FUN_08012a46(param_1);
    FUN_08012d7c();
  }
  FUN_08013264();
  if ((DAT_2000013c != 0) && (param_1 == DAT_20000128)) {
    if (DAT_20000158 != 0) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    FUN_080132c4();
  }
  return;
}



/* ==== 080133ec FUN_080133ec ==== */

void FUN_080133ec(int param_1,int *param_2,int param_3,int param_4)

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
    FUN_080136fc();
    if (*(int *)(iVar5 + 0x28) != 0) {
      *(undefined1 *)(param_2 + 3) = 2;
    }
    FUN_08013fe8();
  }
  param_2[5] = *(int *)(iVar5 + 0x4c);
  param_2[6] = *(int *)(iVar5 + 0x54);
  if (param_4 == 5) {
    uVar1 = FUN_08011b58(param_1);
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



/* ==== 08013468 FUN_08013468 ==== */

void FUN_08013468(undefined1 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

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
  iVar1 = FUN_08012ef8(DAT_20000130 * 0x24);
  if (iVar1 != 0) {
    uVar2 = FUN_08013120(iVar1,iVar3,&local_18);
    local_18 = FUN_080036e0(local_18,100);
    if (local_18 != 0) {
      for (local_20 = 0; local_20 < uVar2; local_20 = local_20 + 1) {
        iVar4 = local_20 * 0x24 + iVar1;
        iVar3 = FUN_080036e0(*(undefined4 *)(iVar4 + 0x18),local_18);
        iVar4 = FUN_08012ed4(param_1,*(undefined4 *)(iVar4 + 4));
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
    FUN_08013280(iVar1);
  }
  return;
}



/* ==== 08013520 FUN_08013520 ==== */

undefined8 FUN_08013520(undefined1 *param_1,undefined4 param_2)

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
  iVar2 = FUN_08012ef8(DAT_20000130 * 0x24);
  local_20 = param_1;
  local_1c = param_2;
  if (iVar2 != 0) {
    uVar3 = FUN_08013120(iVar2,iVar4,0);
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
      iVar4 = FUN_08012ed4(param_1,*(undefined4 *)(iVar4 + 4));
      iVar5 = local_14 * 0x24 + iVar2;
      local_20 = (undefined1 *)(uint)*(ushort *)(iVar5 + 0x20);
      local_1c = *(undefined4 *)(iVar5 + 8);
      FUN_080032d4(iVar4,"\t%c\t%u\t%u\t%u\r\n",uVar6,*(undefined4 *)(iVar5 + 0x10));
      iVar5 = FUN_08003528(iVar4);
      param_1 = (undefined1 *)(iVar5 + iVar4);
    }
    FUN_08013280(iVar2);
  }
  return CONCAT44(local_1c,local_20);
}



/* ==== 080135cc FUN_080135cc ==== */

void FUN_080135cc(void)

{
  DAT_20000144 = 1;
  return;
}



/* ==== 080135d8 FUN_080135d8 ==== */

void FUN_080135d8(int param_1,undefined4 param_2)

{
  if (param_1 != 0) {
    FUN_08013204(param_1,DAT_20000128 + 0x18);
    FUN_080127f4(param_2,1);
    return;
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080135fc FUN_080135fc ==== */

void FUN_080135fc(int param_1,undefined4 param_2,int param_3)

{
  if (param_1 == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  FUN_08013234(param_1,DAT_20000128 + 0x18);
  if (param_3 != 0) {
    param_2 = 0xffffffff;
  }
  FUN_080127f4(param_2,param_3);
  return;
}



/* ==== 0801362c FUN_0801362c ==== */

void FUN_0801362c(int param_1)

{
  uint uVar1;
  
  if ((param_1 != 0) && (*(uint *)(param_1 + 0x2c) < *(uint *)(DAT_20000128 + 0x2c))) {
    if (-1 < *(int *)(param_1 + 0x18)) {
      *(int *)(param_1 + 0x18) = 0xf - *(int *)(DAT_20000128 + 0x2c);
    }
    if (*(undefined4 **)(param_1 + 0x14) != &DAT_200007f4 + *(int *)(param_1 + 0x2c) * 5) {
      *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(DAT_20000128 + 0x2c);
      return;
    }
    FUN_080130fc(param_1 + 4);
    uVar1 = *(uint *)(DAT_20000128 + 0x2c);
    *(uint *)(param_1 + 0x2c) = uVar1;
    if (DAT_20000138 < uVar1) {
      DAT_20000138 = uVar1;
    }
    FUN_08013234(&DAT_200007f4 + uVar1 * 5,param_1 + 4);
  }
  return;
}



/* ==== 08013690 FUN_08013690 ==== */

void FUN_08013690(undefined4 *param_1)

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



/* ==== 080136a8 FUN_080136a8 ==== */

void FUN_080136a8(void)

{
  int iVar1;
  
  iVar1 = FUN_08013cc8(&LAB_08012a9c_1,"IDLE",0x80,0,0,&DAT_20000154);
  if ((iVar1 == 1) && (iVar1 = FUN_080140d8(), iVar1 == 1)) {
    disableIRQinterrupts();
    DAT_20000150 = 0xffffffff;
    DAT_2000013c = 1;
    DAT_20000134 = 0;
    FUN_0801386c(DAT_20000164);
  }
  else if (iVar1 == -1) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  return;
}



/* ==== 080136fc FUN_080136fc ==== */

void FUN_080136fc(void)

{
  DAT_20000158 = DAT_20000158 + 1;
  return;
}



/* ==== 0801370c FUN_0801370c ==== */

void FUN_0801370c(void)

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
    FUN_080131b4(DAT_20000128,DAT_20000128 + 0xd);
  }
  while( true ) {
    if ((&DAT_200007f4)[DAT_20000138 * 5] != 0) {
      iVar2 = DAT_20000138 * 0x14;
      iVar3 = *(int *)(*(int *)(&DAT_200007f8 + iVar2) + 4);
      *(int *)(&DAT_200007f8 + iVar2) = iVar3;
      if (iVar3 == iVar2 + 0x200007fc) {
        iVar3 = *(int *)(iVar3 + 4);
        *(int *)(&DAT_200007f8 + iVar2) = iVar3;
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



/* ==== 0801385c vec-14_0801385c ==== */

void vec_14_0801385c(void)

{
  DAT_20000124 = DAT_20000124 + 1;
  return;
}



/* ==== 0801386c FUN_0801386c ==== */

undefined4 FUN_0801386c(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = DAT_e000ed20;
  DAT_e000ed20 = uVar1 | 0xff0000;
  uVar1 = DAT_e000ed20;
  DAT_e000ed20 = uVar1 | 0xff000000;
  iVar2 = FUN_080036e0(DAT_20000450,1000);
  DAT_e000e014 = iVar2 + -1;
  DAT_e000e010 = 7;
  DAT_200001a8 = 0;
  FUN_080031a4();
  return 0;
}



/* ==== 080138b8 FUN_080138b8 ==== */

void FUN_080138b8(void)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = FUN_080031cc();
  iVar2 = FUN_08013de8();
  if (iVar2 != 0) {
    DAT_e000ed04 = 0x10000000;
  }
  FUN_080031d4(uVar1);
  return;
}



/* ==== 080138dc FUN_080138dc ==== */

int * FUN_080138dc(int param_1,int param_2,undefined1 param_3)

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
  piVar2 = (int *)FUN_08012ef8(iVar1 + 0x50);
  if (piVar2 != (int *)0x0) {
    if (param_2 == 0) {
      *piVar2 = (int)piVar2;
    }
    else {
      *piVar2 = (int)(piVar2 + 0x14);
    }
    piVar2[0x10] = param_2;
    piVar2[0xf] = param_1;
    FUN_08013a5a(piVar2,1);
    *(undefined1 *)(piVar2 + 0x13) = param_3;
  }
  return piVar2;
}



/* ==== 08013920 FUN_08013920 ==== */

undefined4 FUN_08013920(int *param_1,int param_2,int param_3,int param_4)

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
  iVar2 = FUN_08013dbc();
  if ((iVar2 == 0) && (local_1c != 0)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  while( true ) {
    FUN_0801324c();
    iVar2 = param_1[0xe];
    if (iVar2 != 0) break;
    if (local_1c == 0) {
      FUN_08013264();
      return 0;
    }
    if (!bVar1) {
      FUN_08013690(auStack_30);
      bVar1 = true;
    }
    FUN_08013264();
    FUN_080136fc();
    FUN_0801324c();
    if ((char)param_1[0x11] == -1) {
      *(undefined1 *)(param_1 + 0x11) = 0;
    }
    if (*(char *)((int)param_1 + 0x45) == -1) {
      *(undefined1 *)((int)param_1 + 0x45) = 0;
    }
    FUN_08013264();
    iVar2 = FUN_08013c74(auStack_30,&local_1c);
    if (iVar2 == 0) {
      iVar2 = FUN_08012bc4(param_1);
      if (iVar2 == 0) {
        FUN_08012e64(param_1);
        FUN_08013fe8();
      }
      else {
        if (*param_1 == 0) {
          FUN_0801324c();
          FUN_0801362c(param_1[1]);
          FUN_08013264();
        }
        FUN_080135d8(param_1 + 9,local_1c);
        FUN_08012e64(param_1);
        iVar2 = FUN_08013fe8();
        if (iVar2 == 0) {
          FUN_080132c4();
        }
      }
    }
    else {
      FUN_08012e64();
      FUN_08013fe8();
      iVar2 = FUN_08012bc4(param_1);
      if (iVar2 != 0) {
        return 0;
      }
    }
  }
  iVar3 = param_1[3];
  FUN_080129b0(param_1,local_20);
  if (local_18 == 0) {
    param_1[0xe] = iVar2 + -1;
    if (*param_1 == 0) {
      iVar2 = FUN_08012fa8();
      param_1[1] = iVar2;
    }
    if (param_1[4] == 0) goto LAB_08013988;
    param_1 = param_1 + 4;
  }
  else {
    param_1[3] = iVar3;
    if (param_1[9] == 0) goto LAB_08013988;
    param_1 = param_1 + 9;
  }
  iVar2 = FUN_08013f84(param_1);
  if (iVar2 != 0) {
    FUN_080132c4();
  }
LAB_08013988:
  FUN_08013264();
  return 1;
}



/* ==== 08013a5a FUN_08013a5a ==== */

undefined4 FUN_08013a5a(int *param_1,int param_2)

{
  int iVar1;
  
  if (param_1 == (int *)0x0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  FUN_0801324c();
  param_1[1] = param_1[0x10] * param_1[0xf] + *param_1;
  param_1[0xe] = 0;
  param_1[2] = *param_1;
  param_1[3] = param_1[0x10] * (param_1[0xf] + -1) + *param_1;
  *(undefined1 *)(param_1 + 0x11) = 0xff;
  *(undefined1 *)((int)param_1 + 0x45) = 0xff;
  if (param_2 == 0) {
    if ((param_1[4] != 0) && (iVar1 = FUN_08013f84(param_1 + 4), iVar1 != 0)) {
      FUN_080132c4();
    }
  }
  else {
    FUN_080131e8();
    FUN_080131e8(param_1 + 9);
  }
  FUN_08013264();
  return 1;
}



/* ==== 08013ac8 FUN_08013ac8 ==== */

undefined4 FUN_08013ac8(int param_1,int param_2,int param_3,int param_4)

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
  iVar2 = FUN_08013dbc();
  if ((iVar2 == 0) && (local_1c != 0)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  while( true ) {
    FUN_0801324c();
    if ((*(uint *)(param_1 + 0x38) < *(uint *)(param_1 + 0x3c)) || (param_4 == 2)) {
      iVar2 = FUN_080129d6(param_1,local_20,param_4);
      if (*(int *)(param_1 + 0x24) != 0) {
        iVar2 = FUN_08013f84(param_1 + 0x24);
      }
      if (iVar2 != 0) {
        FUN_080132c4();
      }
      FUN_08013264();
      return 1;
    }
    if (local_1c == 0) {
      FUN_08013264();
      return 0;
    }
    if (!bVar1) {
      FUN_08013690(auStack_30);
      bVar1 = true;
    }
    FUN_08013264();
    FUN_080136fc();
    FUN_0801324c();
    if (*(char *)(param_1 + 0x44) == -1) {
      *(undefined1 *)(param_1 + 0x44) = 0;
    }
    if (*(char *)(param_1 + 0x45) == -1) {
      *(undefined1 *)(param_1 + 0x45) = 0;
    }
    FUN_08013264();
    iVar2 = FUN_08013c74(auStack_30,&local_1c);
    if (iVar2 != 0) break;
    FUN_0801324c();
    iVar2 = *(int *)(param_1 + 0x38);
    iVar3 = *(int *)(param_1 + 0x3c);
    FUN_08013264();
    if (iVar2 == iVar3) {
      FUN_080135d8(param_1 + 0x10,local_1c);
      FUN_08012e64(param_1);
      iVar2 = FUN_08013fe8();
      if (iVar2 == 0) {
        FUN_080132c4();
      }
    }
    else {
      FUN_08012e64(param_1);
      FUN_08013fe8();
    }
  }
  FUN_08012e64(param_1);
  FUN_08013fe8();
  return 0;
}



/* ==== 08013be6 FUN_08013be6 ==== */

undefined4 FUN_08013be6(int param_1,int param_2,undefined4 *param_3,int param_4)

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
    FUN_080129d6(param_1,param_2,param_4);
    if (cVar1 == -1) {
      if (((*(int *)(param_1 + 0x24) != 0) && (iVar3 = FUN_08013f84(param_1 + 0x24), iVar3 != 0)) && (param_3 != (undefined4 *)0x0)) {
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



/* ==== 08013c74 FUN_08013c74 ==== */

undefined4 FUN_08013c74(int *param_1,uint *param_2)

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
  FUN_0801324c();
  uVar1 = *param_2;
  if (uVar1 == 0xffffffff) {
LAB_08013cae:
    uVar2 = 0;
  }
  else {
    if ((*param_1 == DAT_20000148) || (DAT_20000134 < (uint)param_1[1])) {
      if (DAT_20000134 - param_1[1] < uVar1) {
        *param_2 = uVar1 - (DAT_20000134 - param_1[1]);
        FUN_08013690(param_1);
        goto LAB_08013cae;
      }
    }
    uVar2 = 1;
  }
  FUN_08013264();
  return uVar2;
}



/* ==== 08013cc8 FUN_08013cc8 ==== */

undefined4 FUN_08013cc8(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_08012ef8(param_3 << 2);
  if (iVar1 != 0) {
    iVar2 = FUN_08012ef8(0x60);
    if (iVar2 != 0) {
      *(int *)(iVar2 + 0x30) = iVar1;
      FUN_08012ab4(param_1,param_2,param_3,param_4,param_5,param_6,iVar2,0);
      FUN_0801284c(iVar2);
      return 1;
    }
    FUN_08013280(iVar1);
  }
  return 0xffffffff;
}



/* ==== 08013d18 FUN_08013d18 ==== */
/* failed */

/* ==== 08013dbc FUN_08013dbc ==== */

undefined4 FUN_08013dbc(void)

{
  if (DAT_2000013c == 0) {
    return 1;
  }
  if (DAT_20000158 == 0) {
    return 2;
  }
  return 0;
}



/* ==== 08013ddc FUN_08013ddc ==== */

undefined4 FUN_08013ddc(void)

{
  return DAT_20000134;
}



/* ==== 08013de8 FUN_08013de8 ==== */

undefined4 FUN_08013de8(void)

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
      FUN_08012d7c();
    }
    if (DAT_20000150 <= uVar4) {
      while (*DAT_20000168 != 0) {
        iVar3 = *(int *)(DAT_20000168[3] + 0xc);
        uVar2 = *(uint *)(iVar3 + 4);
        if (uVar4 < uVar2) goto LAB_08013e46;
        FUN_080130fc(iVar3 + 4);
        if (*(int *)(iVar3 + 0x28) != 0) {
          FUN_080130fc(iVar3 + 0x18);
        }
        uVar2 = *(uint *)(iVar3 + 0x2c);
        if (DAT_20000138 < uVar2) {
          DAT_20000138 = uVar2;
        }
        FUN_08013234(&DAT_200007f4 + uVar2 * 5,iVar3 + 4);
        if (*(uint *)(DAT_20000128 + 0x2c) <= *(uint *)(iVar3 + 0x2c)) {
          uVar5 = 1;
        }
      }
      uVar2 = 0xffffffff;
LAB_08013e46:
      DAT_20000150 = uVar2;
    }
    if (1 < (uint)(&DAT_200007f4)[*(int *)(DAT_20000128 + 0x2c) * 5]) {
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



/* ==== 08013ea4 FUN_08013ea4 ==== */

bool FUN_08013ea4(uint param_1,uint param_2,undefined4 *param_3,int param_4)

{
  bool bVar1;
  
  FUN_0801324c();
  if (*(char *)(DAT_20000128 + 0x5c) != '\x02') {
    *(uint *)(DAT_20000128 + 0x58) = *(uint *)(DAT_20000128 + 0x58) & ~param_1;
    *(undefined1 *)(DAT_20000128 + 0x5c) = 1;
    if (param_4 != 0) {
      FUN_080127f4(param_4);
      FUN_080132c4();
    }
  }
  FUN_08013264();
  FUN_0801324c();
  if (param_3 != (undefined4 *)0x0) {
    *param_3 = *(undefined4 *)(DAT_20000128 + 0x58);
  }
  bVar1 = *(char *)(DAT_20000128 + 0x5c) != '\x01';
  if (bVar1) {
    *(uint *)(DAT_20000128 + 0x58) = *(uint *)(DAT_20000128 + 0x58) & ~param_2;
  }
  *(undefined1 *)(DAT_20000128 + 0x5c) = 0;
  FUN_08013264();
  return bVar1;
}



/* ==== 08013f20 FUN_08013f20 ==== */

undefined4 FUN_08013f20(int param_1)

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
      FUN_080130fc(param_1 + 4);
      *(int *)(param_1 + 0x2c) = *(int *)(param_1 + 0x4c);
      *(int *)(param_1 + 0x18) = 0xf - *(int *)(param_1 + 0x4c);
      uVar2 = *(uint *)(param_1 + 0x2c);
      if (DAT_20000138 < uVar2) {
        DAT_20000138 = uVar2;
      }
      FUN_08013234(&DAT_200007f4 + uVar2 * 5,param_1 + 4);
      uVar1 = 1;
    }
  }
  return uVar1;
}



/* ==== 08013f84 FUN_08013f84 ==== */

undefined4 FUN_08013f84(int param_1)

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
  FUN_080130fc();
  if (DAT_20000158 == 0) {
    FUN_080130fc(iVar4 + 4);
    uVar3 = *(uint *)(iVar4 + 0x2c);
    if (DAT_20000138 < uVar3) {
      DAT_20000138 = uVar3;
    }
    puVar2 = &DAT_200007f4 + uVar3 * 5;
    iVar1 = iVar4 + 4;
  }
  else {
    puVar2 = &DAT_20000948;
  }
  FUN_08013234(puVar2,iVar1);
  if (*(uint *)(DAT_20000128 + 0x2c) < *(uint *)(iVar4 + 0x2c)) {
    DAT_20000144 = 1;
    return 1;
  }
  return 0;
}



/* ==== 08013fe8 FUN_08013fe8 ==== */

undefined4 FUN_08013fe8(void)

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
  FUN_0801324c();
  DAT_20000158 = DAT_20000158 + -1;
  if ((DAT_20000158 == 0) && (DAT_20000130 != 0)) {
    while (DAT_20000948 != 0) {
      iVar3 = *(int *)(DAT_20000954 + 0xc);
      FUN_080130fc(iVar3 + 0x18);
      FUN_080130fc(iVar3 + 4);
      uVar1 = *(uint *)(iVar3 + 0x2c);
      if (DAT_20000138 < uVar1) {
        DAT_20000138 = uVar1;
      }
      FUN_08013234(&DAT_200007f4 + uVar1 * 5,iVar3 + 4);
      if (*(uint *)(DAT_20000128 + 0x2c) <= *(uint *)(iVar3 + 0x2c)) {
        DAT_20000144 = 1;
      }
    }
    if (iVar3 != 0) {
      FUN_08012d7c();
    }
    iVar3 = DAT_20000140;
    if (DAT_20000140 != 0) {
      do {
        iVar2 = FUN_08013de8();
        if (iVar2 != 0) {
          DAT_20000144 = 1;
        }
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
      DAT_20000140 = 0;
    }
    if (DAT_20000144 != 0) {
      uVar4 = 1;
      FUN_080132c4();
    }
  }
  FUN_08013264();
  return uVar4;
}



/* ==== 08014094 FUN_08014094 ==== */

undefined4 * FUN_08014094(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_08012ef8(0x2c);
  if (puVar1 != (undefined4 *)0x0) {
    if (param_2 == 0) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    FUN_08012908();
    *puVar1 = param_1;
    puVar1[6] = param_2;
    puVar1[7] = param_3;
    puVar1[8] = param_4;
    puVar1[9] = param_5;
    FUN_080131fe(puVar1 + 1);
  }
  return puVar1;
}



/* ==== 080140d8 FUN_080140d8 ==== */

void FUN_080140d8(void)

{
  int iVar1;
  
  FUN_08012908();
  if (DAT_20000170 != 0) {
    iVar1 = FUN_08013cc8(&LAB_08012e38_1,"Tmr Svc",0x100,0,7,&DAT_20000174);
    if (iVar1 != 0) {
      return;
    }
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08014118 FUN_08014118 ==== */

undefined8 FUN_08014118(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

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
      uVar1 = FUN_08013be6(DAT_20000170,&local_20,param_4,0);
      return CONCAT44(local_20,uVar1);
    }
    iVar2 = FUN_08013dbc((int)register0x00000054 + -0x14);
    if (iVar2 != 2) {
      param_5 = 0;
    }
    uVar1 = FUN_08013ac8(DAT_20000170,&local_20,param_5,0);
  }
  return CONCAT44(local_20,uVar1);
}



/* ==== 08014194 FUN_08014194 ==== */

undefined4 FUN_08014194(undefined4 *param_1)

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



/* ==== 080141ce FUN_080141ce ==== */

void FUN_080141ce(undefined1 *param_1,uint param_2,undefined1 *param_3)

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



/* ==== 08014204 FUN_08014204 ==== */

void FUN_08014204(undefined1 *param_1,uint param_2,int param_3)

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



/* ==== 08014220 vec31_08014220 ==== */

void vec31_08014220(void)

{
  DAT_4000607c = 0;
  return;
}



/* ==== 08014228 FUN_08014228 ==== */

undefined4 FUN_08014228(char *param_1,uint param_2,undefined1 *param_3)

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
        FUN_08014194(pcVar6);
        param_3 = local_218;
        param_2 = 0x200;
      }
      else {
        FUN_08014194(pcVar6);
        FUN_08014194(pcVar3);
        param_3 = local_218;
        param_2 = 0x400;
      }
    }
    FUN_080141ce(pcVar6,param_2,param_3);
  }
  else {
    local_21c = 0x80;
  }
  return local_21c;
}



/* ==== 080142fc FUN_080142fc ==== */

void FUN_080142fc(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  
  uVar1 = param_2 | param_4;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x100000)) {
      if ((param_2 << 1 < 0xffe00000) && (param_4 << 1 < 0xffe00000)) {
        return;
      }
      goto LAB_0801434e;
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
LAB_0801434e:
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



/* ==== 08014360 FUN_08014360 ==== */

void FUN_08014360(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  
  uVar1 = param_2 | param_4;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x100000)) {
      if ((param_2 << 1 < 0xffe00000) && (param_4 << 1 < 0xffe00000)) {
        return;
      }
      goto LAB_080143b2;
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
LAB_080143b2:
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



/* ==== 080143c4 FUN_080143c4 ==== */

void FUN_080143c4(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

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
      goto LAB_08014416;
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
LAB_08014416:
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



/* ==== 0801442c FUN_0801442c ==== */

uint FUN_0801442c(uint param_1,uint param_2)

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
    FUN_0801468c(param_1,param_2 ^ 0x80000000);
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
    if (!CARRY4(uVar1,uVar4)) goto LAB_0801445e;
  }
  uVar6 = uVar6 >> 1 | (uVar6 | 1) << 0x1f;
  uVar2 = uVar2 + 1;
  unaff_r6 = unaff_r6 + 1;
LAB_0801445e:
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



/* ==== 08014438 FUN_08014438 ==== */

uint FUN_08014438(uint param_1,uint param_2)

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



/* ==== 080144b8 FUN_080144b8 ==== */

void FUN_080144b8(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_1 | param_2;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x800000)) {
      if ((param_1 << 1 < 0xff000000) && (param_2 << 1 < 0xff000000)) {
        return;
      }
      goto LAB_080144fc;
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
LAB_080144fc:
      FUN_08004884(param_1,param_2,0x4120009);
      return;
    }
    if (-1 < (int)(uVar1 - 0x800000)) {
      return;
    }
  }
  return;
}



/* ==== 0801450c FUN_0801450c ==== */

void FUN_0801450c(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_1 | param_2;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x800000)) {
      if ((param_1 << 1 < 0xff000000) && (param_2 << 1 < 0xff000000)) {
        return;
      }
      goto LAB_08014550;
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
LAB_08014550:
      FUN_08004884(param_1,param_2,0x4160009);
      return;
    }
    if (-1 < (int)(uVar1 - 0x800000)) {
      return;
    }
  }
  return;
}



/* ==== 08014560 FUN_08014560 ==== */

int FUN_08014560(uint param_1,uint param_2)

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
LAB_080145e4:
    if ((uVar2 != 0xff) && (uVar4 != 0xff)) {
      return iVar6 * -0x80000000;
    }
  }
  else {
    uVar4 = (param_2 & 0x7fffffff) >> 0x17;
    if (uVar4 == 0) goto LAB_080145e4;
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
      goto LAB_080145d8;
    }
  }
  if (((0xff000000 < param_1 * 2) || (0xff000000 < param_2 * 2)) || (uVar2 + uVar4 == 0xff)) {
    return 0x7fc00000;
  }
LAB_080145d8:
  return (iVar6 * 0x100 | 0xffU) << 0x17;
}



/* ==== 08014610 FUN_08014610 ==== */

void FUN_08014610(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_2 | param_1;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x800000)) {
      if ((param_2 << 1 < 0xff000000) && (param_1 << 1 < 0xff000000)) {
        return;
      }
      goto LAB_08014654;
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
LAB_08014654:
      FUN_08004884(param_2,param_1,0x4160009);
      return;
    }
    if (-1 < (int)(uVar1 - 0x800000)) {
      return;
    }
  }
  return;
}



/* ==== 08014668 FUN_08014668 ==== */

uint FUN_08014668(uint param_1,uint param_2)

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
    FUN_0801468c(param_1 ^ 0x80000000,param_2 ^ 0x80000000);
  }
  uVar8 = FUN_08014438();
  uVar6 = (uint)(uVar8 >> 0x20);
  uVar4 = (uint)uVar8;
  uVar5 = uVar4 ^ uVar6;
  if ((int)uVar5 < 0) {
    uVar9 = FUN_08014438(uVar4,uVar6 ^ 0x80000000);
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
LAB_08014730:
        return (uVar7 + 0xc0 >> 8) << 0x1f;
      }
      uVar6 = (uVar6 & 0x3fffffff) << 1;
      uVar7 = uVar7 - 1;
      if (uVar3 == 1) goto LAB_08014730;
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



/* ==== 08014680 FUN_08014680 ==== */

uint FUN_08014680(uint param_1,uint param_2)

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
    uVar7 = FUN_08014438(param_1,param_2 ^ 0x80000000);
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
LAB_08014730:
        return (uVar6 + 0xc0 >> 8) << 0x1f;
      }
      uVar5 = (uVar5 & 0x3fffffff) << 1;
      uVar6 = uVar6 - 1;
      if (uVar2 == 1) goto LAB_08014730;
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



/* ==== 0801468c FUN_0801468c ==== */

uint FUN_0801468c(uint param_1,uint param_2)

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
LAB_080146c0:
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
    if (uVar3 != 1) goto LAB_080146c0;
  }
  return (uVar6 + 0xc0 >> 8) << 0x1f;
}


