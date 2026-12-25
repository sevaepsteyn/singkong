/* Automatic Ghidra output, not original source. Types, names and control flow may be wrong. */

/* ==== 080030d0 FUN_080030d0 ==== */

/* WARNING: Removing unreachable block (ram,0x080030e8) */
/* WARNING: Removing unreachable block (ram,0x080030fa) */

void FUN_080030d0(void)

{
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x8004a08)(&DAT_080146d0,0x20000000,0x594);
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
  undefined1 uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint extraout_r1;
  uint uVar4;
  undefined4 extraout_r2;
  uint extraout_r3;
  uint uVar5;
  uint uVar6;
  int iVar7;
  char cVar8;
  byte bVar9;
  int iVar10;
  uint uVar11;
  undefined8 uVar12;
  undefined4 uStack_58;
  undefined1 auStack_54 [52];
  undefined4 uStack_20;
  undefined4 *puStack_1c;
  undefined4 uStack_18;
  
  uVar2 = FUN_0800494c();
  FUN_08003160(uVar2,extraout_r2);
  FUN_0801220c();
  uVar12 = FUN_0800498a();
  FUN_08003164();
  FUN_080049fc((int)uVar12,(int)((ulonglong)uVar12 >> 0x20));
  puStack_1c = (undefined4 *)getProcessStackPointer();
  uStack_18 = 0x8003187;
  uStack_20 = *puStack_1c;
  uStack_58 = puStack_1c[1];
  uVar6 = puStack_1c[4];
  uVar2 = puStack_1c[5];
  iVar10 = puStack_1c[6];
  uVar11 = puStack_1c[7];
  FUN_080032d4(auStack_54,&LAB_08011b70,&LAB_08011b60);
  FUN_0800d46c(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_08011b74,uStack_20);
  FUN_0800d46c(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_08011b80,uStack_58);
  FUN_0800d46c(auStack_54,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011b8c,uVar6);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011b98,uVar2);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011bac,iVar10);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011bc0,uVar11);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011bd4,uStack_18);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_08010724();
  uVar3 = extraout_r1;
  uVar5 = extraout_r3;
  do {
    *(char *)(uVar6 + 9) = (char)uVar3;
    *(int *)(uVar6 + 0x14) = iVar10;
    bVar9 = *(byte *)(iVar10 + *(int *)(iVar10 + 0x44));
    uVar6 = (uint)bVar9;
    *(char *)(uVar6 + 0xc) = (char)(uVar3 >> 8);
    uVar4 = uVar3 + 0xa4;
    uVar1 = (undefined1)uVar5;
    *(undefined1 *)(uVar3 + 99) = uVar1;
    *(uint *)(uVar6 + 0x34) = uVar4;
    *(uint *)((uVar4 >> 8) + 0x54) = uVar5;
    *(ushort *)(uVar4 * 2) = (ushort)bVar9;
    *(undefined1 *)(uVar3 + 0xb5) = uVar1;
    *(uint *)(uVar6 + 0x34) = uVar4;
    *(undefined1 *)(uVar3 + 0xb5) = uVar1;
    *(uint *)(uVar6 + 0x34) = uVar4;
    *(undefined2 *)(uVar3 + 0xc4) = 100;
    *(char *)(iVar10 + 9) = (char)uVar4;
    *(ushort *)(uVar4 * 2) = (ushort)bVar9;
    uVar3 = uVar11 >> 0x15;
    iVar7 = 0;
    for (uVar5 = 0; uVar5 < uVar4; uVar5 = uVar5 + 2) {
      bVar9 = *(byte *)(uVar3 + uVar5);
      if (bVar9 < 0x3a) {
        cVar8 = bVar9 - 0x30;
      }
      else {
        cVar8 = bVar9 - 0x37;
      }
      bVar9 = *(byte *)(uVar3 + uVar5 + 1);
      if (bVar9 < 0x3a) {
        bVar9 = bVar9 - 0x30;
      }
      else {
        bVar9 = bVar9 - 0x37;
      }
      *(byte *)(uVar4 + iVar7) = cVar8 << 4 | bVar9;
      iVar7 = iVar7 + 1;
    }
    uVar3 = uVar4;
  } while( true );
}



/* ==== 0800317a FUN_0800317a ==== */

/* WARNING: Removing unreachable block (ram,0x08003196) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800317a(undefined4 param_1,undefined4 param_2)

{
  undefined1 uVar1;
  uint uVar2;
  uint extraout_r1;
  uint uVar3;
  uint extraout_r3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  char cVar7;
  undefined4 uVar8;
  byte bVar9;
  int iVar10;
  uint uVar11;
  undefined4 uStack_58;
  undefined1 auStack_54 [52];
  undefined4 uStack_20;
  undefined4 *puStack_1c;
  undefined4 uStack_18;
  
  FUN_08003164();
  FUN_080049fc(param_1,param_2);
  puStack_1c = (undefined4 *)getProcessStackPointer();
  uStack_18 = 0x8003187;
  uStack_20 = *puStack_1c;
  uStack_58 = puStack_1c[1];
  uVar5 = puStack_1c[4];
  uVar8 = puStack_1c[5];
  iVar10 = puStack_1c[6];
  uVar11 = puStack_1c[7];
  FUN_080032d4(auStack_54,&LAB_08011b70,&LAB_08011b60);
  FUN_0800d46c(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_08011b74,uStack_20);
  FUN_0800d46c(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_08011b80,uStack_58);
  FUN_0800d46c(auStack_54,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011b8c,uVar5);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011b98,uVar8);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011bac,iVar10);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011bc0,uVar11);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011bd4,uStack_18);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_08010724();
  uVar2 = extraout_r1;
  uVar4 = extraout_r3;
  do {
    *(char *)(uVar5 + 9) = (char)uVar2;
    *(int *)(uVar5 + 0x14) = iVar10;
    bVar9 = *(byte *)(iVar10 + *(int *)(iVar10 + 0x44));
    uVar5 = (uint)bVar9;
    *(char *)(uVar5 + 0xc) = (char)(uVar2 >> 8);
    uVar3 = uVar2 + 0xa4;
    uVar1 = (undefined1)uVar4;
    *(undefined1 *)(uVar2 + 99) = uVar1;
    *(uint *)(uVar5 + 0x34) = uVar3;
    *(uint *)((uVar3 >> 8) + 0x54) = uVar4;
    *(ushort *)(uVar3 * 2) = (ushort)bVar9;
    *(undefined1 *)(uVar2 + 0xb5) = uVar1;
    *(uint *)(uVar5 + 0x34) = uVar3;
    *(undefined1 *)(uVar2 + 0xb5) = uVar1;
    *(uint *)(uVar5 + 0x34) = uVar3;
    *(undefined2 *)(uVar2 + 0xc4) = 100;
    *(char *)(iVar10 + 9) = (char)uVar3;
    *(ushort *)(uVar3 * 2) = (ushort)bVar9;
    uVar2 = uVar11 >> 0x15;
    iVar6 = 0;
    for (uVar4 = 0; uVar4 < uVar3; uVar4 = uVar4 + 2) {
      bVar9 = *(byte *)(uVar2 + uVar4);
      if (bVar9 < 0x3a) {
        cVar7 = bVar9 - 0x30;
      }
      else {
        cVar7 = bVar9 - 0x37;
      }
      bVar9 = *(byte *)(uVar2 + uVar4 + 1);
      if (bVar9 < 0x3a) {
        bVar9 = bVar9 - 0x30;
      }
      else {
        bVar9 = bVar9 - 0x37;
      }
      *(byte *)(uVar3 + iVar6) = cVar7 << 4 | bVar9;
      iVar6 = iVar6 + 1;
    }
    uVar2 = uVar3;
  } while( true );
}



/* ==== 08003188 vec-13_08003188 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec_13_08003188(void)

{
  undefined1 uVar1;
  uint uVar2;
  uint extraout_r1;
  uint uVar3;
  uint extraout_r3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  char cVar7;
  undefined4 uVar8;
  byte bVar9;
  int iVar10;
  uint uVar11;
  uint unaff_lr;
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
  uVar5 = puStack_1c[4];
  uVar8 = puStack_1c[5];
  iVar10 = puStack_1c[6];
  uVar11 = puStack_1c[7];
  FUN_080032d4(auStack_54,&LAB_08011b70,&LAB_08011b60);
  FUN_0800d46c(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_08011b74,uStack_20);
  FUN_0800d46c(auStack_54,0x32);
  FUN_080032d4(auStack_54,&LAB_08011b80,uStack_58);
  FUN_0800d46c(auStack_54,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011b8c,uVar5);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011b98,uVar8);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011bac,iVar10);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011bc0,uVar11);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_080032d4(&uStack_58,&LAB_08011bd4,unaff_lr);
  FUN_0800d46c(&uStack_58,0x32);
  FUN_08010724();
  uVar2 = extraout_r1;
  uVar4 = extraout_r3;
  do {
    *(char *)(uVar5 + 9) = (char)uVar2;
    *(int *)(uVar5 + 0x14) = iVar10;
    bVar9 = *(byte *)(iVar10 + *(int *)(iVar10 + 0x44));
    uVar5 = (uint)bVar9;
    *(char *)(uVar5 + 0xc) = (char)(uVar2 >> 8);
    uVar3 = uVar2 + 0xa4;
    uVar1 = (undefined1)uVar4;
    *(undefined1 *)(uVar2 + 99) = uVar1;
    *(uint *)(uVar5 + 0x34) = uVar3;
    *(uint *)((uVar3 >> 8) + 0x54) = uVar4;
    *(ushort *)(uVar3 * 2) = (ushort)bVar9;
    *(undefined1 *)(uVar2 + 0xb5) = uVar1;
    *(uint *)(uVar5 + 0x34) = uVar3;
    *(undefined1 *)(uVar2 + 0xb5) = uVar1;
    *(uint *)(uVar5 + 0x34) = uVar3;
    *(undefined2 *)(uVar2 + 0xc4) = 100;
    *(char *)(iVar10 + 9) = (char)uVar3;
    *(ushort *)(uVar3 * 2) = (ushort)bVar9;
    uVar2 = uVar11 >> 0x15;
    iVar6 = 0;
    for (uVar4 = 0; uVar4 < uVar3; uVar4 = uVar4 + 2) {
      bVar9 = *(byte *)(uVar2 + uVar4);
      if (bVar9 < 0x3a) {
        cVar7 = bVar9 - 0x30;
      }
      else {
        cVar7 = bVar9 - 0x37;
      }
      bVar9 = *(byte *)(uVar2 + uVar4 + 1);
      if (bVar9 < 0x3a) {
        bVar9 = bVar9 - 0x30;
      }
      else {
        bVar9 = bVar9 - 0x37;
      }
      *(byte *)(uVar3 + iVar6) = cVar7 << 4 | bVar9;
      iVar6 = iVar6 + 1;
    }
    uVar2 = uVar3;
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
    setProcessStackPointer(*DAT_2000011c + 0x20);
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
  *DAT_2000011c = iVar2 + -0x20;
  *(undefined4 *)(iVar2 + -0x20) = unaff_r4;
  *(undefined4 *)(iVar2 + -0x1c) = unaff_r5;
  *(undefined4 *)(iVar2 + -0x18) = unaff_r6;
  *(undefined4 *)(iVar2 + -0x14) = unaff_r7;
  *(undefined4 *)(iVar2 + -0x10) = unaff_r8;
  *(undefined4 *)(iVar2 + -0xc) = unaff_r9;
  *(undefined4 *)(iVar2 + -8) = unaff_r10;
  *(undefined4 *)(iVar2 + -4) = unaff_r11;
  disableIRQinterrupts();
  FUN_080132ac(iVar2);
  enableIRQinterrupts();
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setProcessStackPointer(*DAT_2000011c + 0x20);
  }
  return *DAT_2000011c + 0x10;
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
  FUN_0800c92c();
  FUN_080030d0();
  FUN_08003168();
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x8004a08)(&DAT_080146d0,0x20000000,0x594);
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
  return 0x2000767820006e28;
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
    puVar3 = &DAT_08014530;
  }
  else {
    puVar3 = (undefined *)0x8014544;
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
  uVar10 = (uint)(byte)(&DAT_080144d8)[uVar7 >> 0x18];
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
    iVar6 = (uint)(byte)(&UNK_08014657)[-(uVar8 >> 0x11)] * 2;
    uVar3 = (iVar4 >> 0x10) + iVar4;
    if (uVar1 < uVar8) {
      uVar1 = uVar1 << 1;
    }
    else {
      uVar3 = uVar3 + 1;
    }
    uVar5 = -uVar8;
    iVar4 = (iVar6 * ((int)(iVar6 * uVar5) >> 4) >> 0x15) + (uint)(byte)(&UNK_08014657)[-(uVar8 >> 0x11)] * 0x100;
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
  return &DAT_20006dc8;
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
  return &DAT_20006dc8;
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



/* ==== 080049fc FUN_080049fc ==== */

void FUN_080049fc(void)

{
  software_bkpt(0xab);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08004a60 FUN_08004a60 ==== */

void FUN_08004a60(int param_1,int param_2)

{
  undefined8 uVar1;
  
  uVar1 = FUN_08004162(param_1 * 0x100 + param_2);
  FUN_08004168((int)uVar1,(int)((ulonglong)uVar1 >> 0x20),0x33333333,0x4066e333);
  return;
}



/* ==== 08004a7c FUN_08004a7c ==== */

void FUN_08004a7c(int param_1,int param_2)

{
  undefined8 uVar1;
  
  uVar1 = FUN_08004162(param_1 * 0x100 + param_2);
  FUN_08004168((int)uVar1,(int)((ulonglong)uVar1 >> 0x20),0xd70a3d71,0x3ff770a3);
  return;
}



/* ==== 08004a98 FUN_08004a98 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_08004a98(undefined4 param_1,uint param_2,ushort *param_3)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 0;
  FUN_08007d18(0x16);
  DAT_40045002 = 8;
  DAT_40045006 = 0;
  DAT_40045000 = DAT_40045000 & 0xfe | 1;
  DAT_40045008 = (undefined1)param_1;
  for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1) {
    DAT_40045000 = DAT_40045000 | 0x80;
    do {
      iVar2 = FUN_08007e78(0x16);
    } while (iVar2 == 0);
    FUN_08007b8c(0x16);
    *param_3 = _DAT_4004500e;
    iVar4 = (uint)_DAT_4004500e + iVar4;
    param_3 = param_3 + 1;
  }
  uVar1 = FUN_080036e0(iVar4,param_2);
  return CONCAT44(param_1,(uint)uVar1);
}



/* ==== 08004b00 FUN_08004b00 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08004b00(void)

{
  byte bVar1;
  
  FUN_08007d18(0x16);
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 | 1;
  DAT_40045000 = 0;
  FUN_08007b8c(0x16);
  FUN_08010680(0x16);
  _DAT_40040050 = _DAT_40040050 | 7;
  DAT_40045002 = 0;
  DAT_40045004 = 0;
  DAT_40045006 = 0;
  DAT_4004500b = 0xff;
  DAT_4004500a = 0;
  DAT_40045000 = 0x29;
  return;
}



/* ==== 08004b68 FUN_08004b68 ==== */

void FUN_08004b68(void)

{
  DAT_40045000 = DAT_40045000 & 0xfe;
  return;
}



/* ==== 08004b78 FUN_08004b78 ==== */

void FUN_08004b78(void)

{
  DAT_40045000 = DAT_40045000 & 0x7f;
  FUN_08007d18(0x16);
  FUN_08007b8c(0x16);
  FUN_08010680(0x16);
  return;
}



/* ==== 08004b9c FUN_08004b9c ==== */

void FUN_08004b9c(void)

{
  undefined4 uVar1;
  undefined4 in_r3;
  undefined4 uStack_10;
  
  uStack_10 = in_r3;
  if ((DAT_20006d93 == '\x02') || (DAT_20006d93 == '\x05')) goto LAB_08004c02;
  if (DAT_20006d93 == '\x04') {
    if (DAT_20006d97 == '\x03') {
      if (DAT_20006d99 == '\0') {
        DAT_20006d93 = '\x05';
      }
      else {
        DAT_20006d99 = DAT_20006d99 + -1;
      }
    }
    goto LAB_08004c02;
  }
  if (DAT_20006d97 == '\x01') {
LAB_08004bbe:
    DAT_20006d97 = '\0';
  }
  else if (DAT_20006d97 == '\x03') {
    uVar1 = FUN_0800b714(0x14,0x14,0);
    FUN_0800b764(0x1d,uVar1);
    DAT_20006da0 = DAT_20006da0 + 1;
    FUN_08010a30();
    FUN_080109b8();
    FUN_0801135c(&uStack_10);
    goto LAB_08004bbe;
  }
  FUN_080108c8();
LAB_08004c02:
  FUN_08010a08();
  FUN_08005b78();
  FUN_080092c8();
  return;
}



/* ==== 08004c14 FUN_08004c14 ==== */

void FUN_08004c14(void)

{
  DAT_20006d94 = DAT_20006d94 + 1;
  if ((DAT_20006d94 & 0x3f) == 0) {
    DAT_20006d97 = 1;
  }
  if ((DAT_20006d94 & 0xff) == 0) {
    DAT_20006d97 = 2;
  }
  if (DAT_20006d94 == 1000) {
    DAT_20006d97 = 3;
    DAT_20006d94 = 0;
  }
  return;
}



/* ==== 08004c48 FUN_08004c48 ==== */

byte FUN_08004c48(void)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  
  bVar3 = 0;
  FUN_0800a524();
  FUN_0800a564();
  FUN_0800b574(8);
  bVar2 = 0;
  do {
    FUN_0800a518();
    FUN_08006fce();
    iVar1 = FUN_080097ac(3,8);
    bVar3 = bVar3 << 1 | iVar1 != 0;
    FUN_0800a524();
    FUN_08006fce();
    bVar2 = bVar2 + 1;
  } while (bVar2 < 8);
  FUN_0800a564();
  FUN_0800b574(8);
  return bVar3;
}



/* ==== 08004c98 FUN_08004c98 ==== */

void FUN_08004c98(uint *param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  uint uVar6;
  ushort uVar7;
  bool bVar8;
  
  FUN_08004d8e();
  FUN_08006f9c(0x50);
  uVar7 = 0;
  do {
    uVar6 = FUN_08004d6c();
    if (uVar6 >> 7 == 0) break;
    FUN_0800b574(0x5e4);
    bVar8 = uVar7 < 100;
    uVar7 = uVar7 + 1;
  } while (bVar8);
  FUN_0801060c();
  FUN_08004dd8(0x71);
  FUN_0800a25c();
  FUN_08004c48();
  FUN_0800ac8c();
  uVar1 = FUN_08004c48();
  FUN_0800ac8c();
  uVar2 = FUN_08004c48();
  FUN_0800ac8c();
  uVar3 = FUN_08004c48();
  FUN_0800ac8c();
  uVar4 = FUN_08004c48();
  FUN_0800ac8c();
  uVar5 = FUN_08004c48();
  FUN_0800af7c();
  FUN_0800c5c0();
  *param_1 = (uint)(uint3)(CONCAT21(CONCAT11(uVar1,uVar2),uVar3) >> 4);
  param_1[1] = CONCAT21(CONCAT11(uVar3,uVar4),uVar5) & 0xfffff;
  return;
}



/* ==== 08004d6c FUN_08004d6c ==== */

undefined4 FUN_08004d6c(void)

{
  undefined4 uVar1;
  
  FUN_0801060c();
  FUN_08004dd8(0x71);
  FUN_0800a25c();
  uVar1 = FUN_08004c48();
  FUN_0800af7c();
  FUN_0800c5c0();
  return uVar1;
}



/* ==== 08004d8e FUN_08004d8e ==== */

void FUN_08004d8e(void)

{
  FUN_0801060c();
  FUN_08004dd8(0x70);
  FUN_0800a25c();
  FUN_08004dd8(0xac);
  FUN_0800a25c();
  FUN_08004dd8(0x33);
  FUN_0800a25c();
  FUN_08004dd8(0);
  FUN_0800a25c();
  FUN_0800c5c0();
  return;
}



/* ==== 08004dc2 FUN_08004dc2 ==== */

void FUN_08004dc2(void)

{
  FUN_08008b48(0x1b);
  FUN_08008b48(0x1c);
  FUN_08008b48(0x1e);
  return;
}



/* ==== 08004dd8 FUN_08004dd8 ==== */

void FUN_08004dd8(uint param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    FUN_0800a524();
    FUN_08006fb2();
    if ((param_1 & 0x80) == 0) {
      FUN_0800a588();
    }
    else {
      FUN_0800a572();
    }
    FUN_0800a518();
    FUN_08006fb2();
    bVar1 = bVar1 + 1;
    param_1 = (param_1 & 0x7f) << 1;
  } while (bVar1 < 8);
  FUN_0800a524();
  FUN_0800b574(8);
  FUN_0800a564();
  FUN_0800b574(8);
  return;
}



/* ==== 08004e20 FUN_08004e20 ==== */

void FUN_08004e20(void)

{
  FUN_080092b4(&DAT_20006cc8,0,0x9c);
  FUN_080092b4(&DAT_20006d64,0,9);
  FUN_080092b4(&DAT_20006d6d,0,10);
  FUN_080092b4(&DAT_20006d77,0,0x18);
  FUN_08010e08();
  return;
}



/* ==== 08005034 FUN_08005034 ==== */

void FUN_08005034(void)

{
  FUN_080101e4(0xf0,0x20);
  return;
}



/* ==== 08005040 FUN_08005040 ==== */

void FUN_08005040(void)

{
  uint uVar1;
  int extraout_r1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = FUN_08011a70();
  if (uVar1 < 0xc2c80001) {
    if (DAT_200001a4 == '\0') {
      DAT_200001ac = DAT_200001ac + 1;
      FUN_080036e0(DAT_200001ac,5);
      if (extraout_r1 != 0) {
        return;
      }
      if ((DAT_200002c7 & 0x3f) >> 4 == 0) {
        DAT_200001ae = DAT_200001ae + 1;
        if (DAT_200001ae < 0xb) {
          uVar1 = 0;
          do {
            if (DAT_200001e0 <= uVar1) {
              DAT_200001ac = 0;
              FUN_080119d8();
              return;
            }
            uVar3 = (uint)DAT_200002cc;
            uVar2 = (uint)DAT_200001a8;
            if ((((((int)(uVar2 - 500) < (int)uVar3) && (uVar2 < (ushort)(&DAT_2000660c)[uVar1])) &&
                 (uVar3 + DAT_200001aa < (uint)(ushort)(&DAT_2000660c)[uVar1])) ||
                ((0x1067 < (ushort)(&DAT_2000660c)[uVar1] && (uVar2 + DAT_200001aa < (uint)(ushort)(&DAT_2000660c)[uVar1])))) &&
               ((ushort)(&DAT_2000660c)[uVar1] < 0x10cc)) {
              uVar2 = DAT_200001b0 | 1 << uVar1;
LAB_0800514a:
              DAT_200001b0._0_2_ = (undefined2)uVar2;
              DAT_200001b4 = (undefined2)DAT_200001b0;
              DAT_200001b0._2_2_ = (undefined2)(uVar2 >> 0x10);
              DAT_200001b6 = DAT_200001b0._2_2_;
              DAT_200001b0 = uVar2;
            }
            else if (((ushort)(&DAT_2000660c)[uVar1] + 5 < uVar2) || ((ushort)(&DAT_2000660c)[uVar1] + 5 < uVar3 + DAT_200001aa)) {
              uVar2 = DAT_200001b0 & ~(1 << uVar1);
              goto LAB_0800514a;
            }
            uVar1 = uVar1 + 1 & 0xff;
          } while( true );
        }
        if (0xf < DAT_200001ae) {
          DAT_200001ae = 0;
        }
      }
      else {
        if (DAT_200001a6 == DAT_200002c7) {
          return;
        }
        DAT_200001a6 = DAT_200002c7;
      }
      goto LAB_0800509a;
    }
    if ((byte)(DAT_200001a4 + 1U) < 0xd) {
      DAT_200001a4 = DAT_200001a4 + '\x01';
      return;
    }
  }
  else if (DAT_200001b0 == 0) {
    return;
  }
  DAT_200001a4 = '\0';
LAB_0800509a:
  FUN_0800a4a4();
  return;
}



/* ==== 08005190 FUN_08005190 ==== */

void FUN_08005190(void)

{
  undefined4 uVar1;
  
  DAT_200001a8 = 0xed8;
  DAT_200001aa = 0x32;
  DAT_20000334 = 0x9c4;
  DAT_20000336 = 1;
  DAT_20000304 = 0x14;
  DAT_20000305 = 0x50;
  DAT_20000306 = 0x1e;
  DAT_20000307 = 0x50;
  DAT_20000308 = 0x1e;
  DAT_20000309 = 0x14;
  DAT_2000030a = 3;
  uVar1 = FUN_0800a530();
  DAT_2000030b = FUN_080036e0(uVar1,0x19);
  FUN_0800360c(&DAT_20006466,&DAT_080143c4,0x1a);
  FUN_0800360c(&DAT_20006496,&DAT_080143de,0x1c);
  FUN_0800360c(&DAT_20006480,&DAT_080143fa,0x16);
  DAT_200001ca = 10;
  DAT_200002d6 = 0x2120;
  DAT_200002d4 = 100;
  return;
}



/* ==== 0800523c FUN_0800523c ==== */

void FUN_0800523c(void)

{
  undefined4 uVar1;
  undefined8 uVar2;
  
  DAT_20000444 = DAT_20000444 + 1;
  if (0xfa < DAT_20000444) {
    DAT_20000444 = 0xfa;
    uVar1 = FUN_08014100(DAT_200001d4,0x42c80000);
    FUN_08004464(uVar1,DAT_200001d8);
    uVar2 = FUN_08004410();
    FUN_08003bb4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),0,0x3fe00000);
    DAT_200001e4 = FUN_080040c8();
    if ((((int)((uint)DAT_200002c5 << 0x1a) < 0) || (DAT_200001ca <= DAT_200001e4)) || ((int)((uint)DAT_200002ca << 0x18) < 0)) {
      if (-1 < (int)((uint)DAT_200002c5 << 0x1a)) {
        if (DAT_200001e4 < DAT_200001ca) {
          return;
        }
        if (-1 < (int)((uint)DAT_200002ca << 0x18)) {
          return;
        }
      }
      DAT_200002ca = DAT_200002ca & 0x7f;
    }
    else {
      DAT_200002ca = DAT_200002ca | 0x80;
    }
  }
  return;
}



/* ==== 080052d8 FUN_080052d8 ==== */

void FUN_080052d8(void)

{
  uint uVar1;
  
  if (DAT_20006392 == 0x20) {
    DAT_200002d0 = DAT_20006394;
  }
  else {
    DAT_200002d0 = 500;
  }
  uVar1 = (uint)DAT_200002cc;
  if (uVar1 + DAT_200002d0 < (uint)DAT_200002dc) {
    DAT_200002b6 = DAT_200002b6 + 1;
    if (DAT_200002b6 < 0x65) {
      if (99 < DAT_200002b6) {
        DAT_200002c9 = DAT_200002c9 | 0x40;
      }
      goto LAB_08005322;
    }
    DAT_200002b6 = 0;
  }
  else {
    DAT_200002b5 = 0;
  }
  DAT_200002c9 = DAT_200002c9 & 0xbf;
LAB_08005322:
  if ((-1 < (int)((uint)DAT_200002c6 << 0x18)) && (-1 < (int)((uint)DAT_200002c7 << 0x1b))) {
    if (((uint)DAT_200002dc <= uVar1 + 0x5dc) && (0x833 < uVar1)) {
      DAT_200002b5 = 0;
      DAT_2000028a = DAT_2000028a & 0xfe;
      return;
    }
    DAT_2000028a = DAT_2000028a | 1;
    DAT_200002b5 = DAT_200002b5 + 1;
    if (0x3b < DAT_200002b5) {
      DAT_200002b5 = 0;
      DAT_200002c7 = DAT_200002c7 | 0x10;
      FUN_0800b764(7,1);
    }
  }
  return;
}



/* ==== 08005388 FUN_08005388 ==== */

void FUN_08005388(void)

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
  
  uVar3 = FUN_08011a70();
  if (0x43fa0000 < (int)uVar3) {
    DAT_200063de = 0;
  }
  uVar4 = FUN_0800b7ac(0);
  uVar4 = uVar4 | DAT_2000032a;
  DAT_2000032a = (byte)uVar4;
  if (((DAT_20006be9 == '\0') && (DAT_20006bc9 == '\0')) && (-1 < (int)(uVar4 << 0x1e))) {
    uVar4 = FUN_0800b7ac(1);
    uVar8 = (uint)DAT_2000032a;
    DAT_2000032a = (byte)(uVar4 | uVar8);
    if (((DAT_20006bb1 == '\0') || (DAT_20006c19 == '\0')) && (-1 < (int)((uVar4 | uVar8) << 0x1d))) {
      return;
    }
    if ((DAT_20006bb1 != '\0') && (DAT_20006c19 != '\0')) {
      local_1c[0] = 1;
      FUN_0800b5c0(0x3eb);
    }
    FUN_080076e4(0x3eb,local_1c);
    if (((int)((uint)DAT_2000032a << 0x1d) < 0) || (((local_1c[0] != 0 && ((int)uVar3 < 0x42c80001)) && (uVar3 < 0xc2c80001)))) {
      if (DAT_200002cc - 1 < 0x8fb) {
        if ((byte)(DAT_20000312 + 1) < 4) {
          DAT_20000312 = DAT_20000312 + 1;
          return;
        }
        DAT_20000312 = '\0';
        FUN_0800bab4(3);
        FUN_0800a4e4(0x14);
        FUN_0800a4e4(0x10);
        FUN_080083f0();
        do {
          FUN_0800fd18();
          uVar3 = DAT_e000ed10;
          DAT_e000ed10 = uVar3 | 4;
          WaitForInterrupt();
        } while (DAT_20000058 < 1);
        FUN_0800fd18();
        DAT_2000032a = 0;
        FUN_0800a4e4(0x14);
        FUN_0800a4e4(0x10);
        uVar5 = FUN_0800b714(0x14,0x3c,0);
        FUN_0800b764(0xd,uVar5);
        uVar5 = FUN_0800b714(0x14,0x3c,0);
        uVar6 = 0x1a;
        goto LAB_08005602;
      }
      DAT_20000312 = '\0';
      DAT_200063dc = DAT_200002e2;
      FUN_0800bab4(0);
      DAT_20000320 = 0;
      while ((((FUN_080083c4(), DAT_20000058 < 1 && (DAT_2000005c < 1)) && (DAT_20000060 == 0)) && ((DAT_20000070 < 1 && (DAT_20000074 == 0))))) {
        uVar4 = DAT_e000ed10;
        DAT_e000ed10 = uVar4 | 4;
        WaitForInterrupt();
        if ((0 < DAT_20000058) || ((0 < DAT_2000005c || (0 < DAT_20000070)))) break;
        FUN_0800fd18();
        DAT_20000320 = DAT_20000320 + 1;
        if (0xe0f < DAT_20000320) break;
      }
      FUN_080083f0();
      FUN_0800fd30();
      FUN_080032d4(&local_50,&DAT_080057d4,&DAT_080057cc);
      FUN_0800d46c(&local_50,0x32);
      FUN_08009f38(0x60);
      uVar1 = FUN_08006f7c();
      local_50 = CONCAT31(local_50._1_3_,uVar1);
      FUN_08009f38(0x50);
      uVar1 = FUN_08006f7c();
      local_50._0_2_ = CONCAT11(uVar1,(undefined1)local_50);
      FUN_08009f38(0x40);
      uVar1 = FUN_08006f7c();
      local_50._0_3_ = CONCAT12(uVar1,(undefined2)local_50);
      FUN_08009f38(0x20);
      uVar1 = FUN_08006f7c();
      local_50 = CONCAT13(uVar1,(undefined3)local_50);
      FUN_08009f38(0x10);
      uVar1 = FUN_08006f7c();
      local_4c = CONCAT31(local_4c._1_3_,uVar1);
      FUN_08009f38(0);
      uVar1 = FUN_08006f7c();
      local_4c._0_2_ = CONCAT11(uVar1,(undefined1)local_4c);
      FUN_08010ce8();
      FUN_08014100(DAT_20006d30,0x42c80000);
      uVar2 = FUN_08004610();
      uVar5 = FUN_08004698(uVar2);
      FUN_08014100(uVar5,DAT_200002e4);
      DAT_200002e2 = FUN_08004610();
      DAT_200063de = DAT_200063de + (DAT_200063dc - DAT_200002e2);
      iVar7 = FUN_080122dc(local_50,local_4c);
      iVar7 = iVar7 - DAT_200063d8;
      if (iVar7 < 1) {
        iVar7 = 0;
        DAT_200063de = 0;
      }
      uVar4 = (uint)DAT_200063e8;
      if (iVar7 < 0x15181) {
        DAT_200063e0 = 7;
        if ((int)uVar4 < DAT_200063de * 10) {
          DAT_200063e0 = 6;
        }
      }
      else {
        FUN_08009f38(0x60);
        DAT_200063d2 = FUN_08006f7c();
        FUN_08009f38(0x50);
        DAT_200063d3 = FUN_08006f7c();
        FUN_08009f38(0x40);
        DAT_200063d4 = FUN_08006f7c();
        FUN_08009f38(0x20);
        DAT_200063d5 = FUN_08006f7c();
        FUN_08009f38(0x10);
        DAT_200063d6 = FUN_08006f7c();
        FUN_08009f38(0);
        DAT_200063d7 = FUN_08006f7c();
        if (DAT_200063de * 10 < (int)uVar4) {
          DAT_200063e0 = 5;
        }
        DAT_200063de = 0;
      }
      FUN_0800901c();
      uVar5 = FUN_0800b714(0x14,0x3c,0);
      FUN_0800b764(0xd,uVar5);
      uVar5 = FUN_0800b714(0x14,0x3c,0);
      FUN_0800b764(0x1a,uVar5);
      DAT_2000032a = 0;
      DAT_2000030c = 0;
      DAT_200001e8 = 1;
      FUN_0800b6f4(0x8010279);
      if (0x42c7ffff < (int)uVar3) {
        return;
      }
      if (0xc2c7ffff < uVar3) {
        return;
      }
      if (DAT_200002c3 != '\0') {
        return;
      }
      if (DAT_200002c4 != '\0') {
        return;
      }
      if (DAT_200002c7 != '\0') {
        return;
      }
      DAT_20000310 = 1;
      uVar5 = FUN_0800b714(0x14,0x14,0);
      uVar6 = 0x11;
    }
    else {
      if (DAT_20006bb1 == '\0') {
        return;
      }
      if (DAT_20006c19 == '\0') {
        return;
      }
      uVar5 = FUN_0800b714(0x14,0x3c,0);
      FUN_0800b764(0xd,uVar5);
      uVar5 = FUN_0800b714(0x14,0x3c,0);
      uVar6 = 0x1a;
    }
    FUN_0800b764(uVar6,uVar5);
  }
  else {
    local_50 = 0;
    if ((DAT_200002cc - 1 < 0x8fb) && ((int)(uVar4 << 0x1e) < 0)) {
      DAT_20000311 = DAT_20000311 + 1;
      if (DAT_20000311 < 4) {
        return;
      }
      FUN_0800bab4(3);
      FUN_0800a4e4(0x14);
      FUN_0800a4e4(0x10);
      FUN_080083f0();
      do {
        FUN_0800fd18();
        uVar3 = DAT_e000ed10;
        DAT_e000ed10 = uVar3 | 4;
        WaitForInterrupt();
      } while (DAT_20000058 < 1);
      FUN_0800fd18();
      DAT_2000032a = 0;
      FUN_0800a4e4(0x14);
      FUN_0800a4e4(0x10);
      uVar5 = FUN_0800b714(0x14,0x3c,0);
      FUN_0800b764(0xd,uVar5);
      uVar5 = FUN_0800b714(0x14,0x3c,0);
      FUN_0800b764(0x1a,uVar5);
      uVar5 = FUN_0800b714(0x14,0x3c,0);
      FUN_0800b764(0x1c,uVar5);
      uVar5 = FUN_0800b714(0x14,0x3c,0);
      uVar6 = 0x1d;
LAB_08005602:
      FUN_0800b764(uVar6,uVar5);
      FUN_0800fd30();
    }
    else {
      DAT_20000311 = 0;
      FUN_0800bab4(2);
      FUN_0800a4e4(0x14);
      FUN_0800a4e4(0x10);
      FUN_080083f0();
      while( true ) {
        FUN_0800fd18();
        uVar3 = DAT_e000ed10;
        DAT_e000ed10 = uVar3 | 4;
        WaitForInterrupt();
        if ((0 < DAT_20000058) || (0 < DAT_2000005c)) break;
        if ((DAT_20000060 != 0) || ((0 < DAT_20000070 || (DAT_20000074 != 0)))) break;
      }
      FUN_0800fd18();
      DAT_2000032a = 0;
      FUN_0800a4e4(0x14);
      FUN_0800a4e4(0x10);
      uVar5 = FUN_0800b714(0x14,0x3c,0);
      FUN_0800b764(0xd,uVar5);
      FUN_0800fd30();
    }
    DAT_2000030c = 0;
    DAT_200001e8 = 1;
    FUN_0800b6f4(0x8010279);
  }
  return;
}



/* ==== 080058e0 FUN_080058e0 ==== */

void FUN_080058e0(void)

{
  undefined4 uVar1;
  uint uVar2;
  undefined *puVar3;
  char cVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  
  uVar1 = FUN_08011a70();
  uVar2 = (uint)DAT_200001ce;
  if (uVar2 < 0x28b) {
    if (10 < uVar2) {
      if (uVar2 < 0x6f) {
        uVar5 = FUN_08004152(uVar2 * uVar2 + -10);
        uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0xeb1c432d,0x3f2a36e2);
        uVar5 = FUN_08003be4((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x33333333,0x408f3f33);
        uVar6 = FUN_08004162(DAT_200001d0);
        uVar5 = FUN_08004168((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
        uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0xd2f1a9fc,0x3f50624d);
        FUN_08003bb4((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x3fe00000);
      }
      else {
        uVar5 = FUN_08004152(uVar2 * uVar2 + -10);
        uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0xd2f1a9fc,0x3f40624d);
        uVar5 = FUN_08003be4((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x33333333,0x408f3f33);
        uVar6 = FUN_08004162(DAT_200001d0);
        uVar5 = FUN_08004168((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
        FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0xd2f1a9fc,0x3f50624d);
      }
      DAT_200001d8 = FUN_08003840();
    }
    puVar3 = (undefined *)FUN_08011a70();
    cVar4 = &UNK_4247ffff < puVar3;
    if (0x4247ffff < (int)puVar3) {
      uVar5 = FUN_08004410(uVar1);
      uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x9999999a,0x3fb99999);
      uVar5 = FUN_08003c14((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x40420000);
      uVar6 = FUN_08004410(DAT_20000478);
      FUN_08003bb4((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
      DAT_20000478 = FUN_08003840();
      uVar1 = FUN_080045c4();
      FUN_0800b5c0(0x3ee,uVar1);
      uVar5 = FUN_08004410(DAT_200001d8);
      uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x40220000);
      uVar6 = FUN_08004410(DAT_20000478);
      uVar6 = FUN_08004168((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),0x47ae147b,0x3f847ae1);
      FUN_08013f64((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
      if (cVar4 != '\0') {
        uVar5 = FUN_08004162(DAT_200001d0);
        uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x33333333,0x40203333);
        uVar6 = FUN_08004410(DAT_20000478);
        uVar6 = FUN_08004168((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),0x47ae147b,0x3f847ae1);
        FUN_08013f64((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
        if (cVar4 != '\0') {
          return;
        }
      }
      DAT_20000478 = 0;
      FUN_0800b5c0(0x3ee);
      DAT_200001ce = DAT_200001ce + 1;
      DAT_20000218 = 0x8007565;
      DAT_20000214 = 10;
      DAT_20000216 = DAT_200001ce;
    }
  }
  return;
}



/* ==== 08005a94 FUN_08005a94 ==== */
/* failed */

/* ==== 08005b3c FUN_08005b3c ==== */

void FUN_08005b3c(code *UNRECOVERED_JUMPTABLE,undefined4 param_2)

{
  if (UNRECOVERED_JUMPTABLE == (code *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x08005b42. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(param_2);
  return;
}



/* ==== 08005b48 FUN_08005b48 ==== */

byte FUN_08005b48(void)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if (((uint)DAT_200002cb & 1 << uVar1) != 0) {
      return DAT_200002cb;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 4);
  return 0;
}



/* ==== 08005b78 FUN_08005b78 ==== */

/* WARNING: Removing unreachable block (ram,0x08005cf2) */

void FUN_08005b78(void)

{
  int iVar1;
  undefined2 uVar2;
  ushort uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  undefined8 uVar9;
  
  DAT_200002da = 9999;
  DAT_200002d8 = 0;
  uVar8 = 0;
  do {
    uVar9 = FUN_08004410((&DAT_20006d34)[uVar8]);
    FUN_08004168((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),0xd2f1a9fc,0x3f50624d);
    iVar4 = FUN_08003840();
    uVar5 = FUN_08004698(DAT_20000328);
    uVar5 = FUN_08014220(uVar5,iVar4);
    uVar6 = FUN_08014100(iVar4,0x461c4000);
    uVar5 = FUN_08004464(uVar6,uVar5);
    FUN_08004464(uVar5,0x461c4000);
    FUN_08004410();
    uVar9 = FUN_08012120();
    uVar9 = FUN_08003c14((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),0,0x40aad600);
    uVar9 = FUN_08003bb4((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),0xdcb5db83,0x3f6b79e1);
    FUN_08003c14(0,0x40240000,(int)uVar9,(int)((ulonglong)uVar9 >> 0x20));
    uVar2 = FUN_080040c8();
    (&DAT_20006634)[uVar8] = uVar2;
    uVar9 = FUN_08004162();
    uVar9 = FUN_08003bce((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),0,0x40a55700);
    FUN_08004168((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),0x9999999a,0x3fb99999);
    uVar5 = FUN_08003840();
    FUN_08014220(uVar5,&DAT_42080000);
    uVar9 = FUN_08004410();
    uVar9 = FUN_08004168((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),0,0x40508000);
    uVar9 = FUN_08003c14((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),0,0x403f0000);
    FUN_08003bb4((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),0,0x40468000);
    uVar2 = FUN_080040c8();
    iVar7 = FUN_08004698(uVar2);
    if (0x41d80000 < iVar7) {
      uVar5 = FUN_08014220(iVar4,0x44c80000);
      uVar5 = FUN_08014100(uVar5,uVar5);
      uVar5 = FUN_08004464(uVar5,0x4805b100);
      iVar7 = FUN_08013fcc(uVar5,iVar7);
    }
    uVar5 = FUN_08014100(iVar7,0x41200000);
    FUN_08013fcc(uVar5,0x452ab000);
    uVar3 = FUN_08004610();
    (&DAT_20006634)[uVar8] = uVar3;
    if (iVar4 + 0xbe7fffffU < 0x3c53fff) {
      DAT_200002cb = DAT_200002cb & ~(byte)(1 << uVar8);
    }
    else {
      DAT_200002cb = DAT_200002cb | (byte)(1 << uVar8);
    }
    (&DAT_200065ec)[uVar8 * 4] = (char)uVar8;
    (&DAT_200065ee)[uVar8 * 2] = (&DAT_20006634)[uVar8];
    if (((uint)DAT_200002cb & 1 << uVar8) == 0) {
      if (DAT_200002d8 < uVar3) {
        DAT_200002d8 = uVar3;
      }
      if (uVar3 < DAT_200002da) {
        DAT_200002da = uVar3;
      }
    }
    uVar8 = uVar8 + 1 & 0xff;
  } while (uVar8 < 4);
  FUN_08011c1c(&DAT_200065ec,4);
  iVar4 = 0;
  do {
    iVar7 = iVar4 * 4;
    (&DAT_200065fe)[iVar4 * 2] = (&DAT_200065ee)[iVar4 * 2];
    iVar4 = (int)(char)((char)iVar4 + '\x01');
    (&DAT_200065fc)[iVar7] = (&DAT_200065ec)[iVar7];
  } while (iVar4 < 4);
  iVar7 = 0;
  iVar4 = 1;
  do {
    iVar1 = iVar4 * 2;
    iVar4 = (int)(char)((char)iVar4 + '\x01');
    iVar7 = (int)(short)((&DAT_200065fe)[iVar1] + (short)iVar7);
  } while (iVar4 < 3);
  iVar7 = iVar7 / 2;
  iVar4 = 3;
  do {
    if ((iVar7 < 0xc9e) && (0x78 < (iVar7 - (short)(&DAT_200065fe)[iVar4 * 2]) + 0x3cU)) {
      DAT_20000289 = (byte)(1 << (&DAT_200065fc)[iVar4 * 4]) | DAT_20000289;
      DAT_200002da = *(ushort *)(iVar4 * 4 + 0x200065fa);
    }
    else if ((iVar7 < 0xc9e) && ((iVar7 - (short)(&DAT_200065fe)[iVar4 * 2]) + 0x3bU < 0x77)) {
      DAT_20000289 = DAT_20000289 & ~(byte)(1 << (&DAT_200065fc)[iVar4 * 4]);
    }
    iVar4 = (int)(char)((char)iVar4 + -1);
  } while (-1 < iVar4);
  DAT_20000289 = DAT_20000289 & 0xf;
  if (DAT_200002c0 == '\0') {
    DAT_200002c0 = '\x01';
    DAT_20000289 = FUN_080074e4(0x154);
  }
  return;
}



/* ==== 08005e2c FUN_08005e2c ==== */

void FUN_08005e2c(void)

{
  ushort uVar1;
  undefined4 uVar2;
  uint uVar3;
  char cVar4;
  undefined8 uVar5;
  
  DAT_200002dc = 0;
  for (uVar3 = 0; uVar3 < DAT_200001e0; uVar3 = uVar3 + 1 & 0xff) {
    FUN_08014100((&DAT_20006cc8)[uVar3],0x447a0000);
    uVar1 = FUN_08004610();
    uVar1 = FUN_080036f4((uint)DAT_20000326 * (uint)uVar1,0xce4);
    (&DAT_2000660c)[uVar3] = uVar1;
    if (((DAT_200002dc < uVar1) && (DAT_200001b4 == 0)) && (DAT_200001b6 == 0)) {
      DAT_200002de = uVar1;
    }
    DAT_200002dc = DAT_200002de;
    uVar2 = FUN_08004698();
    cVar4 = '\x01';
    FUN_080140ac(uVar2,DAT_200002f8);
    if (((cVar4 == '\0') && (DAT_200001b4 == 0)) && (DAT_200001b6 == 0)) {
      if ((&DAT_2000660c)[uVar3] != 0) {
        DAT_200002f8 = FUN_08004698();
        DAT_200002e0 = FUN_08004610();
      }
    }
    else if (DAT_200002e0 != 0) {
      DAT_200002f8 = FUN_08004698();
    }
  }
  DAT_200002f0 = DAT_200002f0 + 1;
  if (DAT_200002f0 < 0x12d) {
    DAT_200002f4 = FUN_08013fcc(DAT_200002f4,DAT_200002f8);
  }
  else {
    DAT_200002f0 = 0;
    uVar5 = FUN_08004410(DAT_200002f4);
    FUN_08003c14((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x4072c000);
    DAT_200002cc = FUN_080040c8();
    DAT_200002f4 = 0;
    DAT_200002f8 = 0x461c3c00;
  }
  if ((DAT_200001b4 == 0) && (DAT_200001b6 == 0)) {
    DAT_2000028f = 1;
  }
  else {
    DAT_2000028f = 0;
  }
  DAT_20000290 = DAT_2000028f;
  return;
}



/* ==== 080060d0 FUN_080060d0 ==== */

undefined4 FUN_080060d0(void)

{
  int iVar1;
  undefined1 local_50 [24];
  undefined1 auStack_38 [44];
  
  iVar1 = FUN_0800356c(&DAT_20000396,"KSC02",5);
  if (((iVar1 != 0) || (0x19 < DAT_2000039b - 0x41)) || (0x19 < DAT_2000039c - 0x41)) {
    FUN_0800fd18();
    FUN_08007490(0x3c,auStack_38,0x14);
    FUN_0800356c(auStack_38,"KSC02",5);
    FUN_0800321c(local_50,"KSC02AV0222408***",0x18);
    iVar1 = 0;
    do {
      (&DAT_20000396)[iVar1] = local_50[iVar1];
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x14);
    FUN_0800a3ec(0x3c);
    if (((DAT_200001ce != 0) && (DAT_200001ce < 2)) && (1800000 < DAT_20006398)) {
      DAT_20006398 = 0;
      FUN_0800a3ec(0x6e);
    }
    if ((0xefff < DAT_200063a0) || (DAT_200063a5 != -0x45)) {
      DAT_200063a5 = -0x45;
      DAT_200063a0 = 0;
      FUN_0800a3ec(0x76);
      FUN_0800a3ec(0x7b);
    }
    if (2000 < DAT_200063e8) {
      DAT_200063e8 = 300;
      FUN_0800a3ec(0x80);
    }
  }
  return 0;
}



/* ==== 080061b0 FUN_080061b0 ==== */

undefined4 FUN_080061b0(int param_1,undefined4 param_2,undefined4 param_3)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  ushort uVar7;
  int extraout_r3;
  int extraout_r3_00;
  int extraout_r3_01;
  
  uVar7 = 0;
  iVar3 = FUN_0800d138(*(undefined1 *)(param_1 + 9),*(undefined1 *)(param_1 + 10),param_3,param_1);
  iVar4 = FUN_0800d138(*(undefined1 *)(extraout_r3 + 0xb),*(undefined1 *)(extraout_r3 + 0xc));
  uVar5 = (iVar4 + iVar3 * 0x100 & 0xfffU) + 0xc;
  for (uVar6 = 1; uVar6 <= uVar5; uVar6 = uVar6 + 1 & 0xffff) {
    uVar7 = *(byte *)(extraout_r3_00 + uVar6) + uVar7;
  }
  iVar3 = extraout_r3_00 + uVar5;
  sVar1 = FUN_0800d138(*(undefined1 *)(iVar3 + 1),*(undefined1 *)(iVar3 + 2));
  sVar2 = FUN_0800d138(*(undefined1 *)(extraout_r3_01 + 3),*(undefined1 *)(extraout_r3_01 + 4));
  if ((ushort)(~uVar7 + 1) == (ushort)(sVar2 + sVar1 * 0x100)) {
    return 1;
  }
  return 0;
}



/* ==== 0800620c FUN_0800620c ==== */

undefined4 FUN_0800620c(int param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  uint uVar2;
  int extraout_r3;
  
  uVar1 = FUN_0800d138(*(undefined1 *)(param_1 + 9),*(undefined1 *)(param_1 + 10),param_3,param_1);
  uVar2 = FUN_0800d138(*(undefined1 *)(extraout_r3 + 0xb),*(undefined1 *)(extraout_r3 + 0xc));
  if ((~(uVar1 + (uVar2 >> 4) + uVar2) + 1 & 0xf) == uVar1 >> 4) {
    return 1;
  }
  return 0;
}



/* ==== 080065a4 FUN_080065a4 ==== */

void FUN_080065a4(void)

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
  
  uVar2 = FUN_08011a70();
  local_18 = 0;
  DAT_2000043c = DAT_2000043c + 1;
  if (DAT_2000043c < 100) goto LAB_08006c18;
  DAT_2000043c = 0;
  if (DAT_20000440 + 10 < (uint)DAT_200002e2) {
    DAT_20000440 = DAT_20000440 + 3;
  }
  else if (DAT_200002e2 + 10 < (uint)DAT_20000440) {
    DAT_20000440 = DAT_20000440 - 3;
  }
  else {
    DAT_20000440 = DAT_200002e2;
  }
  uVar3 = 0x47435000;
  if ((int)uVar2 < 0x47435001) {
    uVar3 = 0xc7c35000;
    if (0xc7c35000 < uVar2) goto LAB_080065f2;
  }
  else {
LAB_080065f2:
    uVar2 = uVar3;
  }
  FUN_080076e4(0x3ef,&local_18);
  uVar4 = FUN_08014100(uVar2,DAT_20000450);
  uVar4 = FUN_08004464(uVar4,0x48afc800);
  DAT_20000470 = FUN_08013fcc(uVar4,DAT_20000470);
  DAT_2000044c = FUN_0800fc08(DAT_20000440);
  if ((int)uVar2 < 0x3f800001) {
    if (0xc0000000 < uVar2) {
      if (0x7fffff < (int)DAT_2000044c) {
        DAT_20000454 = FUN_08004464(DAT_20000470);
      }
      if (0x3f8ccccc < DAT_20000454) {
        uVar13 = FUN_08004410();
        uVar13 = FUN_08003c14(0,0x3ff00000,(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
        FUN_08003be4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0,0x40000000);
        DAT_20000450 = FUN_08003840();
        iVar6 = 0x3f800000;
        if (0x3f800000 < DAT_20000450) goto LAB_080066a2;
        goto LAB_08006698;
      }
    }
    DAT_20000450 = 0x3f800000;
  }
  else {
    if (0x7fffff < (int)DAT_2000044c) {
      DAT_20000454 = FUN_08004464(DAT_20000470);
    }
    iVar6 = 0x3f800000;
    if (DAT_20000454 < 0x3f800000) {
      DAT_20000450 = FUN_08013fcc();
      iVar6 = 0x3fe66666;
      if (DAT_20000450 < 0x3fe66667) goto LAB_080066a2;
    }
LAB_08006698:
    DAT_20000450 = iVar6;
  }
LAB_080066a2:
  DAT_2000045c = DAT_2000045c + 1;
  uVar10 = 199 < DAT_2000045c;
  uVar8 = DAT_2000045c == 200;
  if ((bool)uVar10) {
    DAT_2000045c = 200;
  }
  else {
    uVar3 = FUN_0800fc08(DAT_200002e2);
    DAT_2000044c = uVar3;
    DAT_20000470 = uVar3;
    uVar4 = FUN_08004698(DAT_200001d0);
    FUN_080140ac(uVar4,uVar3);
    if ((bool)uVar10 && !(bool)uVar8) {
      if ((int)DAT_2000044c < 0x800000) {
        DAT_20000470 = 0;
      }
    }
    else {
      DAT_20000470 = DAT_200001d8;
    }
  }
  if (((DAT_20000440 - 6000 < 0x8fd) && (DAT_200002dc < 0x1037)) && (2999 < DAT_200002cc)) {
    if (((DAT_20000440 - 0x1900 < 0x6a5) && (uVar2 < 0xc3fa0000)) && ((int)uVar2 < 0x43fa0000)) {
      uVar13 = FUN_08004410(DAT_200001d8);
      uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x33333333,0x3fc33333);
      uVar3 = FUN_08014220(DAT_20000470,DAT_2000044c);
      cVar11 = '\0';
      uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
      FUN_08013f64((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      if (cVar11 == '\0') {
        if ((int)DAT_20000464 < 0x3ecccccd) {
          if ((int)DAT_20000464 < 0x3f000000) goto LAB_08006972;
        }
        else {
          DAT_20000464 = 0x3ba3d70a;
LAB_08006972:
          uVar13 = FUN_08004410(DAT_20000464);
          FUN_08003bb4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x47ae147b,0x3f747ae1);
          DAT_20000464 = FUN_08003840();
        }
        uVar3 = DAT_20000464;
        FUN_08014100(DAT_2000044c);
        uVar13 = FUN_08004410();
        uVar14 = FUN_08004410(uVar3);
        uVar4 = 0;
        uVar7 = 0x3ff00000;
        goto LAB_0800680e;
      }
    }
LAB_08006a4c:
    DAT_20000464 = 0x3ba3d70a;
  }
  else if ((int)uVar2 < 0x42c80001) {
    if (uVar2 < 0xc2c80001) {
      DAT_20000450 = 0x3f800000;
      uVar13 = FUN_08004410(DAT_200001d8);
      uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x9999999a,0x3fa99999);
      uVar3 = FUN_08014220(DAT_20000470,DAT_2000044c);
      cVar11 = '\0';
      uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
      FUN_08013f64((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      if (cVar11 == '\0') {
        cVar11 = 0x3effffff < DAT_20000464;
        if (0x3f000000 < (int)DAT_20000464) {
          DAT_20000464 = 0x3a83126f;
        }
        uVar13 = FUN_08004410(DAT_20000464);
        uVar14 = FUN_08003be4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x9999999a,0x3fe99999);
        goto LAB_0800689a;
      }
      uVar13 = FUN_08004410(DAT_200001d8);
      uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0xeb851eb8,0x3f9eb851);
      uVar3 = FUN_08014220(DAT_20000470,DAT_2000044c);
      cVar11 = '\0';
      uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
      FUN_08013f64((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      if (cVar11 != '\0') {
        if ((((uint)DAT_20000440 < DAT_2000639c + 0x28) || (0xc2c7ffff < uVar2)) || (0x43f9ffff < (int)uVar2)) goto LAB_08006a4c;
        local_18 = 1;
        FUN_0800b5c0(0x3ef);
        DAT_20000470 = DAT_200001d8;
        goto LAB_08006a4e;
      }
LAB_080068e4:
      cVar11 = 0x3f333332 < DAT_20000464;
      if (0x3f333333 < (int)DAT_20000464) {
        DAT_20000464 = 0x3ba3d70a;
      }
      uVar13 = FUN_08004410(DAT_20000464);
      uVar4 = (undefined4)((ulonglong)uVar13 >> 0x20);
      uVar14 = FUN_08003be4((int)uVar13,uVar4,0x9999999a,0x3fe99999);
      FUN_08013f00((int)uVar13,uVar4,(int)uVar14,(int)((ulonglong)uVar14 >> 0x20));
      if (cVar11 == '\0') {
        uVar13 = FUN_08004410(DAT_20000464);
        FUN_08003bb4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0xd2f1a9fc,0x3f50624d);
        DAT_20000464 = FUN_08003840();
      }
      uVar3 = DAT_20000464;
      FUN_08014100(DAT_2000044c);
      uVar13 = FUN_08004410();
LAB_08006800:
      uVar14 = FUN_08004410(uVar3);
      uVar4 = 0x9999999a;
      uVar7 = 0x3fe99999;
LAB_0800680e:
      local_1c = (undefined4)((ulonglong)uVar13 >> 0x20);
      local_20 = (undefined4)uVar13;
      uVar13 = FUN_08003be4((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),uVar4,uVar7);
      uVar14 = FUN_08004410(DAT_20000470);
      uVar13 = FUN_08004168((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
      FUN_08003bb4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),local_20,local_1c);
      DAT_20000470 = FUN_08003840();
    }
    else {
      if (uVar2 < 0xc4fa0000) {
        uVar13 = FUN_08004410(DAT_200001d8);
        uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x9999999a,0x3fa99999);
        uVar3 = FUN_08014220(DAT_20000470,DAT_2000044c);
        cVar11 = '\0';
        uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
        FUN_08013f64((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
        if (cVar11 == '\0') goto LAB_080068e4;
        goto LAB_08006740;
      }
      DAT_20000464 = 0x3ba3d70a;
      DAT_20000450 = 0x3f800000;
    }
  }
  else {
    if (0x44bb7fff < (int)uVar2) goto LAB_08006a4c;
    uVar13 = FUN_08004410(DAT_200001d8);
    uVar13 = FUN_08004168((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x47ae147b,0x3fa47ae1);
    uVar3 = FUN_08014220(DAT_20000470,DAT_2000044c);
    cVar11 = '\0';
    uVar14 = FUN_08004410(uVar3 & 0x7fffffff);
    FUN_08013f64((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
LAB_08006740:
    if (cVar11 == '\0') {
      cVar11 = 0x3f333332 < DAT_20000464;
      if (0x3f333333 < (int)DAT_20000464) {
        DAT_20000464 = 0x3ba3d70a;
      }
      uVar13 = FUN_08004410(DAT_20000464);
      uVar14 = FUN_08003be4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0x9999999a,0x3fe99999);
LAB_0800689a:
      FUN_08013f00((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),(int)uVar14,(int)((ulonglong)uVar14 >> 0x20));
      if (cVar11 == '\0') {
        uVar13 = FUN_08004410(DAT_20000464);
        FUN_08003bb4((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0xd2f1a9fc,0x3f50624d);
        DAT_20000464 = FUN_08003840();
      }
      uVar3 = DAT_20000464;
      FUN_08014100(DAT_2000044c);
      uVar13 = FUN_08004410();
      goto LAB_08006800;
    }
  }
LAB_08006a4e:
  bVar12 = 0x7fffff < DAT_20000470;
  bVar9 = DAT_20000470 == 0x800000;
  if ((int)DAT_20000470 < 0x800000) {
    DAT_20000470 = 0;
  }
  else {
    FUN_080141b0(DAT_20000470,DAT_200001d8);
    if (bVar12 && !bVar9) {
      if (((DAT_2000639c <= DAT_20000440) && (0x1054 < DAT_200002dc)) && ((int)uVar2 < 0x43fa0000)) {
        DAT_20000470 = DAT_200001d8;
      }
    }
    else {
      DAT_20000470 = DAT_200001d8;
      if (((DAT_2000639c + 0x32 <= (uint)DAT_20000440) && (uVar2 + 0xbd37ffff < 0x14dffff)) &&
         (uVar3 = DAT_2000639c + 0x14, DAT_2000639c = (ushort)uVar3, 0x20a7 < (uVar3 & 0xffff))) {
        DAT_2000639c = 0x2076;
      }
    }
  }
  uVar1 = FUN_080036e0((uint)DAT_200002e2 * 10,0x14);
  uVar3 = 0;
  do {
    if ((uint)(ushort)(&DAT_080144dc)[uVar3 * 2] <= (uint)uVar1) break;
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x15);
  if (uVar3 == 0x15) {
    uVar3 = 0;
  }
  else if (uVar3 == 0) {
    uVar3 = 1000;
  }
  else {
    iVar6 = FUN_080036f4(((uint)uVar1 - (uint)(ushort)(&DAT_080144dc)[uVar3 * 2]) * 0x32,
                         (uint)*(ushort *)(&DAT_080144d8 + uVar3 * 4) - (uint)(ushort)(&DAT_080144dc)[uVar3 * 2]);
    uVar3 = iVar6 + (uint)*(ushort *)(&UNK_080144de + uVar3 * 4) & 0xffff;
  }
  uVar4 = FUN_08004698(uVar3);
  uVar4 = FUN_08014100(uVar4,DAT_200001d8);
  DAT_2000046c = FUN_08004464(uVar4,0x447a0000);
  DAT_20000468 = DAT_20000468 + 1;
  if (DAT_20000468 < 0x1e) {
    DAT_200001d4 = DAT_2000046c;
    DAT_20000470 = DAT_2000046c;
    DAT_20000474 = DAT_2000046c;
  }
  if ((int)uVar2 < 0x42c80001) {
    cVar11 = 0xc2c7ffff < uVar2;
    if (uVar2 < 0xc2c80001) {
      FUN_080140ac(DAT_200001d4,DAT_2000046c);
      if (cVar11 == '\0') {
        DAT_20000434 = '\x01';
      }
      if (DAT_20000442 < uVar3) {
        DAT_20000474 = DAT_2000046c;
        DAT_20000434 = '\x01';
        DAT_20000442 = (ushort)uVar3;
      }
      if ((uVar3 + 3 < (uint)DAT_20000442) || (uVar3 == 0)) goto LAB_08006ba0;
    }
    else {
      DAT_20000434 = '\0';
      if (DAT_20000442 < uVar3) {
        DAT_20000442 = (ushort)uVar3;
      }
      if (uVar3 + 3 < (uint)DAT_20000442) {
LAB_08006ba0:
        DAT_20000442 = (ushort)uVar3;
        DAT_20000474 = DAT_2000046c;
      }
    }
  }
  else {
    DAT_20000434 = '\0';
    uVar5 = (uint)DAT_20000442;
    if (uVar3 < uVar5) {
      uVar3 = uVar5;
    }
    if (uVar5 + 3 < uVar3) goto LAB_08006ba0;
  }
  uVar3 = DAT_20000468;
  FUN_080036e0(DAT_20000468,0x50);
  cVar11 = DAT_20000434;
  if ((extraout_r1 == 0 && DAT_20000434 == '\0') || ((FUN_080036e0(uVar3,0xb4), extraout_r1_00 == 0 && (cVar11 == '\x01')))) {
    DAT_20000468 = 0x1e;
    FUN_08014220(DAT_200001d4,DAT_20000474);
    uVar1 = FUN_080045c4();
    cVar11 = 0xfffa < uVar1;
    if (((short)uVar1 < -5) && (FUN_080140ac(DAT_200001d4,DAT_200001d8), cVar11 == '\0')) {
      DAT_200001d4 = FUN_08013fcc(DAT_200001d4,0x40a00000);
    }
    else if (((short)uVar1 < 6) || ((int)DAT_200001d4 < 0x40a00000)) {
      DAT_200001d4 = DAT_20000474;
      DAT_20000434 = '\0';
    }
    else {
      DAT_200001d4 = FUN_08014220(DAT_200001d4);
    }
  }
  FUN_0800523c();
  FUN_080058e0();
LAB_08006c18:
  DAT_2000043e = DAT_2000043e + 1;
  if ((DAT_2000043e < 1000) || (uVar2 < 0x80800000)) {
    DAT_20000460 = 0;
  }
  else {
    DAT_2000043e = 0;
    uVar13 = FUN_08004410(uVar2);
    uVar14 = FUN_08004162(DAT_200002e2);
    uVar14 = FUN_08004168((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),0x47ae147b,0xbf847ae1);
    uVar13 = FUN_08004168((int)uVar14,(int)((ulonglong)uVar14 >> 0x20),(int)uVar13,(int)((ulonglong)uVar13 >> 0x20));
    FUN_08003c14((int)uVar13,(int)((ulonglong)uVar13 >> 0x20),0,0x40ac2000);
    uVar4 = FUN_08003840();
    DAT_20000460 = uVar4;
    uVar7 = FUN_08004698(DAT_20006398);
    FUN_08013fcc(uVar7,uVar4);
    DAT_20006398 = FUN_08004610();
  }
  return;
}



/* ==== 08006e4c FUN_08006e4c ==== */

void FUN_08006e4c(void)

{
  undefined4 uVar1;
  
  FUN_0800fd18();
  FUN_0800a5a0();
  FUN_08010b80();
  FUN_0800fd18();
  uVar1 = FUN_0800b714(0x14,0x14,0);
  FUN_0800b764(0x1d,uVar1);
  FUN_080115c8();
  DAT_20006d9c = 0;
  DAT_20006da0 = 0;
  return;
}



/* ==== 08006e84 FUN_08006e84 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08006e84(undefined4 param_1,int param_2,int param_3,undefined4 param_4)

{
  undefined2 *puVar1;
  code *pcVar2;
  
  if (param_2 != 0) {
    if (param_2 == 1) {
      if ((code *)(&DAT_200068a4)[param_3 * 0xc] != (code *)0x0) {
        (*(code *)(&DAT_200068a4)[param_3 * 0xc])
                  (param_1,(&DAT_200068a0)[param_3 * 0xc],&DAT_2000689c + param_3 * 0x18,&DAT_2000689e + param_3 * 0x18,param_4);
      }
      (&DAT_2000689c)[param_3 * 0x18] = 0;
      (&DAT_2000689e)[param_3 * 0x18] = 0;
      (&DAT_200068a4)[param_3 * 0xc] = 0;
      return;
    }
    if (param_2 == 3) {
      if ((code *)(&DAT_200068ac)[param_3 * 0xc] != (code *)0x0) {
        (*(code *)(&DAT_200068ac)[param_3 * 0xc])(param_3);
      }
      (&DAT_200068b4)[param_3 * 0x18] = 0;
      (&DAT_200068b6)[param_3 * 0x18] = 0;
      (&DAT_200068ac)[param_3 * 0xc] = 0;
    }
    return;
  }
  if (param_3 == 1) {
    DAT_200068d4 = &LAB_08008afc_1;
    puVar1 = &DAT_200068cc;
    DAT_200068d0 = &DAT_2000670c;
    DAT_200068cc = DAT_20000354;
    DAT_200068ce = DAT_20000352;
    DAT_200068ec = &DAT_2000670c;
    DAT_200068e4 = 0;
    DAT_200068e6 = 0;
    pcVar2 = FUN_0800d7f8 + 1;
  }
  else if (param_3 == 2) {
    puVar1 = &DAT_200068fc;
    DAT_20006904 = &LAB_08008afc_1;
    DAT_20006900 = &DAT_200067d4;
    DAT_200068fc = DAT_2000035a;
    DAT_200068fe = DAT_2000035c;
    DAT_2000691c = &DAT_200067d4;
    DAT_20006914 = 0;
    DAT_20006916 = 0;
    pcVar2 = FUN_08008740 + 1;
  }
  else {
    if (param_3 == 0) {
      DAT_200068a4 = 0;
      DAT_200068a0 = &DAT_20006644;
      DAT_2000689c = _DAT_20000358;
      DAT_2000689e = DAT_20000356;
      DAT_200068b4 = 0;
      DAT_200068b6 = 0;
      DAT_200068bc = &DAT_2000695c;
      DAT_200068b0 = &LAB_0800d5b4_1;
      return;
    }
    if (param_3 != 3) {
      return;
    }
    puVar1 = &DAT_2000692c;
    DAT_20006934 = 0;
    DAT_20006930 = &DAT_20006644;
    DAT_2000692c = 0;
    DAT_2000692e = 0;
    DAT_20006944 = 0;
    DAT_20006946 = 0;
    DAT_2000694c = &DAT_20006a24;
    pcVar2 = (code *)&LAB_080088ac_1;
  }
  *(code **)(puVar1 + 10) = pcVar2;
  return;
}



/* ==== 08006f7c FUN_08006f7c ==== */

uint FUN_08006f7c(uint param_1)

{
  return (param_1 & 0xf) + (param_1 >> 4) * 10 & 0xff;
}



/* ==== 08006f8c FUN_08006f8c ==== */

uint FUN_08006f8c(undefined4 param_1)

{
  undefined8 uVar1;
  
  uVar1 = FUN_080036e0(param_1,10);
  return (int)((ulonglong)uVar1 >> 0x20) + (int)uVar1 * 0x10 & 0xff;
}



/* ==== 08006f9c FUN_08006f9c ==== */

void FUN_08006f9c(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 extraout_r1;
  undefined4 extraout_r2;
  int extraout_r3;
  
  while (param_1 != 0) {
    FUN_0800b574(1000,param_2,param_3,param_1 + -1);
    param_1 = extraout_r3;
    param_2 = extraout_r1;
    param_3 = extraout_r2;
  }
  return;
}



/* ==== 08006fb2 FUN_08006fb2 ==== */

void FUN_08006fb2(void)

{
  thunk_FUN_08006ffa(1);
  thunk_FUN_08006ffa(1);
  thunk_FUN_08006ffa(1);
  thunk_FUN_08006ffa(1);
  return;
}



/* ==== 08006fce FUN_08006fce ==== */

void FUN_08006fce(void)

{
  thunk_FUN_08006ffa(1);
  thunk_FUN_08006ffa(1);
  thunk_FUN_08006ffa(1);
  thunk_FUN_08006ffa(1);
  thunk_FUN_08006ffa(1);
  return;
}



/* ==== 08006ff0 thunk_FUN_08006ffa ==== */

void thunk_FUN_08006ffa(int param_1)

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



/* ==== 08006ffa FUN_08006ffa ==== */

void FUN_08006ffa(int param_1)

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



/* ==== 08007004 FUN_08007004 ==== */

void FUN_08007004(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_080086f4();
  FUN_08005034();
  FUN_080097c4(0,10,1);
  FUN_080084a0();
  FUN_08004b00();
  FUN_0800b588(1);
  FUN_0800b77c(0);
  FUN_0800b644(1);
  FUN_0800b610(1);
  FUN_08007688(1);
  FUN_08008c88();
  FUN_08008c8c();
  FUN_0800cfa0();
  FUN_0800834c(1,0x7fff);
  FUN_0800cc3c(1,0x20);
  FUN_0800cc3c(2,1);
  FUN_0800870c();
  FUN_0800871a();
  FUN_08008730();
  iVar1 = FUN_0800d388(DAT_20000430,0x2580);
  if ((iVar1 != 0) && (iVar1 = FUN_0800d388(DAT_20000430,0x2580), iVar1 != 0)) {
    DataSynchronizationBarrier(0xf);
    DAT_e000ed0c = 0x5fa0004;
    DataSynchronizationBarrier(0xf);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  FUN_0800d4cc(0xb);
  iVar1 = FUN_0800d22c(DAT_20000430,0x2580);
  if ((iVar1 != 0) && (iVar1 = FUN_0800d22c(DAT_20000430,0x2580), iVar1 != 0)) {
    uVar2 = FUN_0800b714(0x14,0x3c,0);
    FUN_0800b764(0x12,uVar2);
  }
  FUN_0800d304(8);
  FUN_080076be(1);
  FUN_0800d4b4(0x76);
  return;
}



/* ==== 080070f4 FUN_080070f4 ==== */

undefined1 * FUN_080070f4(void)

{
  uint uVar1;
  
  if ((((int)((uint)DAT_20000288 * 0x2000000) < 0) || (DAT_200001c4 == '\x01')) || (DAT_200002e8 < 0xc2480000)) {
    uVar1 = (uint)DAT_200002ca;
    DAT_200002a8 = 0;
    DAT_200002a9 = 0;
    DAT_200002aa = 0;
    DAT_200002ca = (char)(undefined1 *)(uVar1 & 0xfd);
    return (undefined1 *)(uVar1 & 0xfd);
  }
  if (DAT_200002d8 < DAT_20006474) {
    DAT_200002a8 = 0;
    if ((-1 < (int)((uint)DAT_200002ca << 0x1e)) || (DAT_200002aa = DAT_200002aa + 1, DAT_200002aa < 5)) goto LAB_0800716e;
    DAT_200002ca = DAT_200002ca & 0xfd;
  }
  else {
    DAT_200002aa = 0;
    if (((int)((uint)DAT_200002ca << 0x1e) < 0) || (DAT_200002a8 = DAT_200002a8 + 1, DAT_200002a8 < 4)) goto LAB_0800716e;
    DAT_200002ca = DAT_200002ca | 2;
  }
  DAT_200002aa = 0;
  DAT_200002a8 = 0;
LAB_0800716e:
  if ((((int)((uint)DAT_200002c4 << 0x1e) < 0) || (0x7fffff < (int)DAT_200002e8)) || (DAT_200002d8 < DAT_200064a6)) {
    DAT_200002a9 = 0;
    return &DAT_200002a8;
  }
  if ((byte)(DAT_200002a9 + 1) < 4) {
    DAT_200002a9 = DAT_200002a9 + 1;
    return &DAT_200002a8;
  }
  DAT_200002a9 = 0;
  DAT_200002c4 = DAT_200002c4 | 2;
  return (undefined1 *)(uint)DAT_200002c6;
}



/* ==== 080071b4 FUN_080071b4 ==== */

undefined1 * FUN_080071b4(void)

{
  uint uVar1;
  
  if (((int)((uint)DAT_20000288 * 0x1000000) < 0) || (0x42c80000 < DAT_200002e8)) {
    uVar1 = (uint)DAT_200002ca;
    DAT_200002ae = 0;
    DAT_200002af = 0;
    DAT_200002b0 = 0;
    DAT_200002ca = (char)(undefined1 *)(uVar1 & 0xf7);
    return (undefined1 *)(uVar1 & 0xf7);
  }
  if ((int)DAT_20006478 < (int)(uint)DAT_200002da) {
    DAT_200002ae = 0;
    if ((-1 < (int)((uint)DAT_200002ca << 0x1c)) || (DAT_200002b0 = DAT_200002b0 + 1, DAT_200002b0 < 5)) goto LAB_08007228;
    DAT_200002ca = DAT_200002ca & 0xf7;
  }
  else {
    DAT_200002b0 = 0;
    if (((int)((uint)DAT_200002ca << 0x1c) < 0) || (DAT_200002ae = DAT_200002ae + 1, DAT_200002ae < 4)) goto LAB_08007228;
    DAT_200002ca = DAT_200002ca | 8;
  }
  DAT_200002b0 = 0;
  DAT_200002ae = 0;
LAB_08007228:
  if ((((int)((uint)DAT_200002c4 << 0x1c) < 0) || (0x7fffff < DAT_200002e8)) || ((int)DAT_200064aa < (int)(uint)DAT_200002da)) {
    DAT_200002af = 0;
    return &DAT_200002a8;
  }
  if ((byte)(DAT_200002af + 1) < 4) {
    DAT_200002af = DAT_200002af + 1;
    return &DAT_200002a8;
  }
  DAT_200002af = 0;
  DAT_200002c4 = DAT_200002c4 | 8;
  return (undefined1 *)(uint)DAT_200002c6;
}



/* ==== 08007274 FUN_08007274 ==== */

void FUN_08007274(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  uVar2 = DAT_200002e8;
  uVar4 = 1;
  if (-1 < (int)((uint)DAT_200002c3 * 0x4000000)) {
    uVar3 = 0;
    uVar1 = FUN_08004688((int)DAT_200064a2);
    uVar1 = FUN_08014100(uVar1,0x447a0000);
    FUN_080141b0(uVar1,uVar2);
    if (!(bool)uVar4 || (bool)uVar3) {
      DAT_200002a3 = DAT_200002a3 + 1;
      if ((uint)DAT_2000030a * 0x19 < (uint)DAT_200002a3 * 2) {
        DAT_200002a3 = 0;
        DAT_200002c5 = DAT_200002c5 & 0xfb;
        DAT_200002c3 = DAT_200002c3 & 0xfa | 0x20;
        DAT_200002c4 = DAT_200002c4 & 0x7f;
        DAT_20000274 = &LAB_08006ccc_1;
        FUN_08005b3c(&LAB_08006ccc_1,4);
        DAT_20000274 = (undefined1 *)0x0;
        if (DAT_20006b71 == '\0') {
          DAT_2000028d = DAT_2000028d + '\x01';
        }
        else {
          DAT_2000028d = '\0';
        }
        uVar2 = FUN_0800b714(0x14,0x32,0);
        FUN_0800b764(5,uVar2);
      }
      return;
    }
  }
  DAT_200002a3 = 0;
  return;
}



/* ==== 0800732c FUN_0800732c ==== */

void FUN_0800732c(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  
  uVar1 = DAT_200002e8;
  uVar4 = 1;
  if ((int)((uint)DAT_20000288 * 0x4000000) < 0) {
    DAT_200002a0 = 0;
    DAT_200002a2 = 0;
    DAT_200002c9 = DAT_200002c9 & 0xdf;
  }
  else {
    FUN_08004688((int)DAT_20006470);
    FUN_08004410();
    uVar3 = 1;
    uVar5 = FUN_08004168();
    uVar6 = FUN_08004410(uVar1);
    uVar2 = (undefined4)((ulonglong)uVar6 >> 0x20);
    FUN_08013f00((int)uVar6,uVar2,(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
    if ((bool)uVar4 && !(bool)uVar3) {
      DAT_200002a0 = 0;
      if (((int)((uint)DAT_200002c9 << 0x1a) < 0) && (DAT_200002a2 = DAT_200002a2 + 1, 10 < DAT_200002a2)) {
        DAT_200002a2 = 0;
        DAT_200002c9 = DAT_200002c9 & 0xdf;
      }
    }
    else {
      DAT_200002a2 = 0;
      if ((-1 < (int)((uint)DAT_200002c9 << 0x1a)) && (DAT_200002a0 = DAT_200002a0 + 1, 9 < DAT_200002a0)) {
        DAT_200002a0 = 0;
        DAT_200002c9 = DAT_200002c9 | 0x20;
        DAT_200063ba = FUN_080045c4(uVar1);
      }
    }
    uVar4 = (DAT_200002c3 & 0x40) != 0;
    if (-1 < (int)((uint)DAT_200002c3 << 0x1a)) {
      FUN_08004688((int)DAT_200064a0);
      FUN_08004410();
      uVar3 = 1;
      uVar5 = FUN_08004168();
      FUN_08013f00((int)uVar6,uVar2,(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
      if (!(bool)uVar4 || (bool)uVar3) {
        if ((byte)(DAT_200002a1 + 1) <= DAT_20000309) {
          DAT_200002a1 = DAT_200002a1 + 1;
          return;
        }
        DAT_200002a1 = 0;
        DAT_200002c5 = DAT_200002c5 & 0xfb;
        DAT_200002c3 = DAT_200002c3 & 0xfa | 0x20;
        DAT_200002c4 = DAT_200002c4 & 0x7f;
        DAT_20000274 = &LAB_08006ccc_1;
        FUN_08005b3c(&LAB_08006ccc_1,4);
        DAT_20000274 = (undefined1 *)0x0;
        DAT_200063ba = FUN_080045c4(uVar1);
        if (DAT_20006b71 == '\0') {
          DAT_2000028d = DAT_2000028d + '\x01';
        }
        else {
          DAT_2000028d = '\0';
        }
        uVar1 = FUN_0800b714(0x14,0x14,0);
        FUN_0800b764(5,uVar1);
        return;
      }
    }
  }
  DAT_200002a1 = 0;
  return;
}



/* ==== 08007490 FUN_08007490 ==== */

void FUN_08007490(int param_1,undefined1 *param_2,uint param_3)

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



/* ==== 080074b0 FUN_080074b0 ==== */

undefined1 FUN_080074b0(int param_1)

{
  return *(undefined1 *)(param_1 + 0x8500200);
}



/* ==== 080074bc FUN_080074bc ==== */

undefined4 FUN_080074bc(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined1 *puVar2;
  undefined4 local_10;
  
  puVar2 = (undefined1 *)(param_1 + 0x8500200);
  local_10 = param_4;
  FUN_08010ab8(100);
  uVar1 = 0;
  do {
    *(undefined1 *)((int)&local_10 + uVar1) = *puVar2;
    uVar1 = uVar1 + 1 & 0xff;
    puVar2 = puVar2 + 1;
  } while (uVar1 < 4);
  return local_10;
}



/* ==== 080074e4 FUN_080074e4 ==== */

undefined2 FUN_080074e4(int param_1)

{
  return *(undefined2 *)(param_1 + 0x8500200);
}



/* ==== 080074f0 FUN_080074f0 ==== */

bool FUN_080074f0(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = FUN_08013dc8(param_1 + 0x8500200,param_3,param_2);
  return iVar1 != 0;
}



/* ==== 0800750c FUN_0800750c ==== */

undefined4 FUN_0800750c(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_14;
  
  local_14 = param_2;
  FUN_08013dc8(param_1 + 0x8500200,1,&local_14,param_4,param_1);
  if (*(char *)((param_1 & 0xff) + 0x8500200) == (char)local_14) {
    return 0;
  }
  return 1;
}



/* ==== 08007538 FUN_08007538 ==== */

undefined4 FUN_08007538(int param_1,undefined4 param_2)

{
  uint uVar1;
  undefined4 local_18;
  
  uVar1 = 0;
  local_18 = param_2;
  do {
    FUN_08010ab8(100);
    FUN_08013dc8(param_1 + 0x8500200 + uVar1,1,(int)&local_18 + uVar1);
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 4);
  return 1;
}



/* ==== 08007564 FUN_08007564 ==== */

undefined4 FUN_08007564(int param_1,undefined4 param_2)

{
  undefined4 local_c;
  
  local_c = param_2;
  FUN_0800fd18();
  disableIRQinterrupts();
  FUN_08013dc8((short *)(param_1 + 0x8500200),2,&local_c);
  enableIRQinterrupts();
  if (*(short *)(param_1 + 0x8500200) == (short)local_c) {
    return 0;
  }
  return 1;
}



/* ==== 080075c0 FUN_080075c0 ==== */

void FUN_080075c0(int param_1,int param_2)

{
  if (((param_1 != 0) && (param_1 == 1)) && (param_2 != 0)) {
    DAT_200068d0 = param_2 + 8;
    DAT_200068cc = 0;
    DAT_200068ce = *(undefined2 *)(param_2 + 4);
    DAT_200068dc = &LAB_0800d7c0_1;
    DAT_200068d4 = &LAB_08008afc_1;
    FUN_08006e84(0x800d4b5,3,1);
    FUN_08006e84(0x800d4b5,1);
  }
  return;
}



/* ==== 08007688 FUN_08007688 ==== */

void FUN_08007688(int param_1)

{
  if (param_1 == 0) {
    FUN_080097c4(0,3,1);
    FUN_08007efc(4,1);
    FUN_08008174(4);
    return;
  }
  if (param_1 == 1) {
    FUN_080097c4(0,3,1);
    FUN_080081fa(4);
  }
  return;
}



/* ==== 080076be FUN_080076be ==== */

void FUN_080076be(int param_1)

{
  FUN_080097c4(2,6,4);
  if (param_1 == 0) {
    FUN_08009798(2,6);
    return;
  }
  switchD_080097d8::caseD_4a(2,6);
  return;
}



/* ==== 080076e4 FUN_080076e4 ==== */

void FUN_080076e4(int param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  
  if (param_1 - 1000U < 9) {
    uVar1 = *(undefined4 *)(&DAT_20005e04 + param_1 * 4);
  }
  else {
    uVar1 = 0;
  }
  *param_2 = uVar1;
  return;
}



/* ==== 0800770c FUN_0800770c ==== */

void FUN_0800770c(undefined2 *param_1)

{
  undefined2 uVar1;
  undefined8 uVar2;
  
  uVar2 = FUN_08004162(DAT_200003f2 & 0xf);
  uVar2 = FUN_08004168((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),0xcccccccd,0x4016cccc);
  uVar2 = FUN_08003bb4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),0x66666666,0x40236666);
  FUN_08003bb4((int)uVar2,(int)((ulonglong)uVar2 >> 0x20),0,0x3fe00000);
  uVar1 = FUN_0800405c();
  *param_1 = uVar1;
  return;
}



/* ==== 08007754 FUN_08007754 ==== */

void FUN_08007754(void)

{
  if (DAT_200001f4 != (code *)0x0) {
    (*DAT_200001f4)();
    DAT_200001f4 = (code *)0x0;
  }
  return;
}



/* ==== 0800776c FUN_0800776c ==== */

void FUN_0800776c(void)

{
  int iVar1;
  
  iVar1 = FUN_080097ac(0,3);
  if (iVar1 == 0) {
    if (DAT_20006b41 == '\0') {
      DAT_20006b41 = '\x01';
      DAT_20006b38 = 0;
    }
    else if ((DAT_20006b41 == '\x01') && (1000 < DAT_20006b38)) {
      DAT_20006b3f = 1;
      DAT_20006b41 = '\0';
    }
  }
  iVar1 = FUN_080097ac(0,3);
  if (iVar1 != 0) {
    if (DAT_20006b41 == '\x01') {
      DAT_20006b41 = '\0';
      if (DAT_20006b43 == '\0') {
        DAT_20006b43 = 1;
        DAT_20006b3c = 0;
        return;
      }
      if (DAT_20006b3c < 0x1c2) {
        DAT_20006b43 = 0;
        DAT_20006b40 = 1;
        return;
      }
    }
    else if ((DAT_20006b43 == '\x01') && (200 < DAT_20006b3c)) {
      DAT_20006b43 = '\0';
      DAT_20006b3e = 1;
    }
  }
  return;
}



/* ==== 080077e8 FUN_080077e8 ==== */

void FUN_080077e8(void)

{
  int iVar1;
  ushort uVar2;
  
  uVar2 = (ushort)DAT_2000030b;
  if (((int)((uint)DAT_200002c3 * 0x1000000) < 0) && (iVar1 = FUN_08011344(3), iVar1 == 0)) {
    DAT_200002d2 = 0;
  }
  else {
    iVar1 = FUN_080097ac(1,5);
    if ((((iVar1 != 0) || ((iVar1 = FUN_080097ac(2,7), iVar1 != 0 || (DAT_200002d2 = DAT_200002d2 + 1, (ushort)(uVar2 * 0x19) <= DAT_200002d2)))) &&
        (iVar1 = FUN_080097ac(1,5), iVar1 == 0)) && ((iVar1 = FUN_080097ac(2,7), iVar1 == 0 && ((ushort)(uVar2 * 0x19) <= DAT_200002d2)))) {
      DAT_200002d2 = 0;
      DAT_20000240 = 5;
      DAT_200002c5 = DAT_200002c5 & 0xfb;
      DAT_200002c3 = DAT_200002c3 & 0xfa | 0x80;
      DAT_20000274 = &LAB_08006ccc_1;
      FUN_08005b3c(&LAB_08006ccc_1,2);
      DAT_20000274 = (undefined1 *)0x0;
      FUN_0800b6f4(0x8010279);
      DAT_20000210 = 0x8007565;
      DAT_200064b2 = DAT_200064b2 + 1;
      DAT_2000020e = DAT_200064b2;
      DAT_2000020c = 0x6c;
      return;
    }
  }
  return;
}



/* ==== 080078c0 FUN_080078c0 ==== */

void FUN_080078c0(uint param_1,char *param_2)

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



/* ==== 080078e0 FUN_080078e0 ==== */

void FUN_080078e0(void)

{
  int iVar1;
  
  if (((DAT_20006afa == '\0') && (iVar1 = FUN_080097ac(0,10), iVar1 == 0)) && (900 < DAT_200063a6)) {
    if ((byte)(DAT_200002b4 + 1) < 0x28) {
      DAT_200002b4 = DAT_200002b4 + 1;
      return;
    }
    DAT_200002c9 = DAT_200002c9 | 0x80;
  }
  else {
    DAT_200002c9 = DAT_200002c9 & 0x7f;
  }
  DAT_200002b4 = 0;
  return;
}



/* ==== 08007938 FUN_08007938 ==== */

void FUN_08007938(void)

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



/* ==== 0800794c FUN_0800794c ==== */

void FUN_0800794c(void)

{
  FUN_08009798(3,0xb);
  FUN_08007938();
  switchD_080097d8::caseD_4a(3,10);
  FUN_08007938();
  switchD_080097d8::caseD_4a(3,0xb);
  FUN_08007938();
  FUN_08009798(3,0xb);
  FUN_08007938();
  return;
}



/* ==== 08007980 FUN_08007980 ==== */

undefined4 FUN_08007980(uint param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08007a74();
  if (iVar1 != 0) {
    FUN_08007a26(0xa0);
    iVar1 = FUN_08007af6();
    if (iVar1 != 0) {
      FUN_08007a26(param_1 >> 8);
      FUN_08007af6();
      FUN_08007a26(param_1 & 0xff);
      FUN_08007af6();
      FUN_08007a74();
      FUN_08007a26(0xa1);
      FUN_08007af6();
      uVar2 = FUN_080079d6();
      FUN_0800794c();
      FUN_08007ac2();
      return uVar2;
    }
  }
  FUN_08007ac2();
  return 0;
}



/* ==== 080079d6 FUN_080079d6 ==== */

uint FUN_080079d6(void)

{
  int iVar1;
  uint unaff_r4;
  char cVar2;
  char cVar3;
  
  switchD_080097d8::caseD_4a(3,10);
  cVar2 = '\b';
  while (cVar3 = cVar2 + -1, cVar2 != '\0') {
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    FUN_08009798(3,0xb);
    FUN_08007938();
    switchD_080097d8::caseD_4a(3,0xb);
    FUN_08007938();
    iVar1 = FUN_080097ac(3,10);
    cVar2 = cVar3;
    if (iVar1 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08009798(3,0xb);
  return unaff_r4;
}



/* ==== 08007a26 FUN_08007a26 ==== */

void FUN_08007a26(uint param_1)

{
  char cVar1;
  
  cVar1 = '\b';
  while (cVar1 != '\0') {
    FUN_08009798(3,0xb);
    if ((int)(param_1 << 0x18) < 0) {
      switchD_080097d8::caseD_4a(3,10);
    }
    else {
      FUN_08009798(3,10);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08007938();
    switchD_080097d8::caseD_4a(3,0xb);
    FUN_08007938();
    cVar1 = cVar1 + -1;
  }
  FUN_08009798(3,0xb);
  return;
}



/* ==== 08007a74 FUN_08007a74 ==== */

undefined4 FUN_08007a74(void)

{
  int iVar1;
  
  switchD_080097d8::caseD_4a(3,10);
  switchD_080097d8::caseD_4a(3,0xb);
  FUN_08007938();
  iVar1 = FUN_080097ac(3,10);
  if (iVar1 != 0) {
    FUN_08009798(3,10);
    FUN_08007938();
    iVar1 = FUN_080097ac(3,10);
    if (iVar1 == 0) {
      FUN_08009798(3,10);
      FUN_08007938();
      return 1;
    }
  }
  return 0;
}



/* ==== 08007ac2 FUN_08007ac2 ==== */

void FUN_08007ac2(void)

{
  FUN_08009798(3,0xb);
  FUN_08007938();
  FUN_08009798(3,10);
  FUN_08007938();
  switchD_080097d8::caseD_4a(3,0xb);
  FUN_08007938();
  switchD_080097d8::caseD_4a(3,10);
  FUN_08007938();
  return;
}



/* ==== 08007af6 FUN_08007af6 ==== */

undefined4 FUN_08007af6(void)

{
  int iVar1;
  
  FUN_08009798(3,0xb);
  FUN_08007938();
  switchD_080097d8::caseD_4a(3,10);
  FUN_08007938();
  switchD_080097d8::caseD_4a(3,0xb);
  FUN_08007938();
  iVar1 = FUN_080097ac(3,10);
  if (iVar1 == 0) {
    FUN_08009798(3,0xb);
    return 1;
  }
  FUN_08009798(3,0xb);
  return 0;
}



/* ==== 08007b40 FUN_08007b40 ==== */

undefined4 FUN_08007b40(uint param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_08007a74();
  if (iVar1 != 0) {
    FUN_08007a26(0xa0);
    iVar1 = FUN_08007af6();
    if (iVar1 != 0) {
      FUN_08007a26(param_1 >> 8);
      FUN_08007af6();
      FUN_08007a26(param_1 & 0xff);
      FUN_08007af6();
      FUN_08007a26(param_2);
      FUN_08007af6();
      FUN_08007ac2();
      return 1;
    }
  }
  FUN_08007ac2();
  return 0;
}



/* ==== 08007b8c FUN_08007b8c ==== */

void FUN_08007b8c(int param_1)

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



/* ==== 08007bb8 FUN_08007bb8 ==== */

void FUN_08007bb8(int param_1)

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



/* ==== 08007be4 FUN_08007be4 ==== */

void FUN_08007be4(int param_1)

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



/* ==== 08007c10 FUN_08007c10 ==== */

void FUN_08007c10(int param_1)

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



/* ==== 08007c3c FUN_08007c3c ==== */

void FUN_08007c3c(int param_1)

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



/* ==== 08007c68 FUN_08007c68 ==== */

void FUN_08007c68(int param_1)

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



/* ==== 08007c94 FUN_08007c94 ==== */

void FUN_08007c94(int param_1)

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



/* ==== 08007cc0 FUN_08007cc0 ==== */

void FUN_08007cc0(int param_1)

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



/* ==== 08007cec FUN_08007cec ==== */

void FUN_08007cec(int param_1)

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



/* ==== 08007d18 FUN_08007d18 ==== */

void FUN_08007d18(int param_1)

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



/* ==== 08007d44 FUN_08007d44 ==== */

void FUN_08007d44(int param_1)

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



/* ==== 08007d70 FUN_08007d70 ==== */

void FUN_08007d70(int param_1)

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



/* ==== 08007d9c FUN_08007d9c ==== */

void FUN_08007d9c(int param_1)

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



/* ==== 08007dc8 FUN_08007dc8 ==== */

void FUN_08007dc8(int param_1)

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



/* ==== 08007df4 FUN_08007df4 ==== */

void FUN_08007df4(int param_1)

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



/* ==== 08007e20 FUN_08007e20 ==== */

void FUN_08007e20(int param_1)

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



/* ==== 08007e4c FUN_08007e4c ==== */

void FUN_08007e4c(int param_1)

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



/* ==== 08007e78 FUN_08007e78 ==== */

undefined1 FUN_08007e78(int param_1)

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



/* ==== 08007ea4 FUN_08007ea4 ==== */

undefined1 FUN_08007ea4(int param_1)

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



/* ==== 08007ed0 FUN_08007ed0 ==== */

undefined1 FUN_08007ed0(int param_1)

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



/* ==== 08007efc FUN_08007efc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007efc(uint param_1,uint param_2)

{
  byte bVar1;
  uint uVar2;
  
  uVar2 = param_2 & 1;
  if ((param_1 & 1) != 0) {
    DAT_400409e0 = 5;
    _DAT_40040014 = _DAT_40040014 | 0x20;
    _DAT_40040054 = _DAT_40040054 & 0xffdf;
    FUN_08007d44(1);
    FUN_08007bb8(1);
    DAT_40045b39 = DAT_40045b39 & 0xfe | (byte)uVar2;
    DAT_40045b38 = DAT_40045b38 & 0xfe | (byte)((param_2 & 3) >> 1);
  }
  param_2 = param_2 & 2;
  if ((int)(param_1 * 0x40000000) < 0) {
    DAT_400409e1 = 6;
    _DAT_40040014 = _DAT_40040014 | 0x400;
    _DAT_40040054 = _DAT_40040054 & 0xfbff;
    FUN_08007d44(2);
    FUN_08007bb8(2);
    DAT_40045b39 = DAT_40045b39 & 0xfd | (byte)(uVar2 << 1);
    DAT_40045b38 = DAT_40045b38 & 0xfd | (byte)param_2;
  }
  if ((int)(param_1 << 0x1d) < 0) {
    DAT_400409e2 = 3;
    _DAT_40040010 = _DAT_40040010 | 8;
    _DAT_40040050 = _DAT_40040050 & 0xfff7;
    FUN_08007d44(3);
    FUN_08007bb8(3);
    DAT_40045b39 = DAT_40045b39 & 0xfb | (byte)(uVar2 << 2);
    DAT_40045b38 = DAT_40045b38 & 0xfb | (byte)(param_2 << 1);
  }
  if ((int)(param_1 << 0x1c) < 0) {
    DAT_400409e3 = 0;
    _DAT_40040010 = _DAT_40040010 | 0x10;
    _DAT_40040050 = _DAT_40040050 & 0xffef;
    FUN_08007d44(4);
    FUN_08007bb8(4);
    DAT_40045b39 = DAT_40045b39 & 0xf7 | (byte)(uVar2 << 3);
    DAT_40045b38 = DAT_40045b38 & 0xf7 | (byte)(param_2 << 2);
  }
  if ((int)(param_1 << 0x1b) < 0) {
    DAT_400409e4 = 1;
    _DAT_40040016 = _DAT_40040016 | 2;
    _DAT_40040056 = _DAT_40040056 & 0xfffd;
    FUN_08007d44(0x21);
    FUN_08007bb8(0x21);
    DAT_40045b39 = DAT_40045b39 & 0xef | (byte)(uVar2 << 4);
    DAT_40045b38 = DAT_40045b38 & 0xef | (byte)(param_2 << 3);
  }
  if ((int)(param_1 << 0x1a) < 0) {
    DAT_400409e5 = 4;
    _DAT_40040016 = _DAT_40040016 | 0x100;
    _DAT_40040056 = _DAT_40040056 & 0xfeff;
    FUN_08007d44(0x22);
    FUN_08007bb8(0x22);
    DAT_40045b39 = DAT_40045b39 & 0xdf | (byte)(uVar2 << 5);
    DAT_40045b38 = DAT_40045b38 & 0xdf | (byte)(param_2 << 4);
  }
  if ((int)(param_1 << 0x19) < 0) {
    DAT_400409e6 = 3;
    _DAT_4004001e = _DAT_4004001e | 4;
    _DAT_4004004e = _DAT_4004004e & 0xfffb;
    FUN_08007d44(0x23);
    FUN_08007bb8(0x23);
    DAT_40045b39 = DAT_40045b39 & 0xbf | (byte)(uVar2 << 6);
    DAT_40045b38 = DAT_40045b38 & 0xbf | (byte)(param_2 << 5);
  }
  if ((int)(param_1 << 0x18) < 0) {
    DAT_400409e7 = 2;
    _DAT_40040012 = _DAT_40040012 | 0x20;
    _DAT_40040052 = _DAT_40040052 & 0xffdf;
    FUN_08007d44(0x24);
    FUN_08007bb8(0x24);
    DAT_40045b39 = DAT_40045b39 & 0x7f | (byte)(uVar2 << 7);
    DAT_40045b38 = DAT_40045b38 & 0x7f | (byte)(param_2 << 6);
  }
  for (bVar1 = 0; bVar1 < 2; bVar1 = bVar1 + 1) {
  }
  return;
}



/* ==== 08008174 FUN_08008174 ==== */

void FUN_08008174(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_08007bb8(1);
    FUN_08007dc8(1);
  }
  if ((int)(param_1 << 0x1e) < 0) {
    FUN_08007bb8(2);
    FUN_08007dc8(2);
  }
  if ((int)(param_1 << 0x1d) < 0) {
    FUN_08007bb8(3);
    FUN_08007dc8(3);
  }
  if ((int)(param_1 << 0x1c) < 0) {
    FUN_08007bb8(4);
    FUN_08007dc8(4);
  }
  if ((int)(param_1 << 0x1b) < 0) {
    FUN_08007bb8(0x21);
    FUN_08007dc8(0x21);
  }
  if ((int)(param_1 << 0x1a) < 0) {
    FUN_08007bb8(0x22);
    FUN_08007dc8(0x22);
  }
  if ((int)(param_1 << 0x19) < 0) {
    FUN_08007bb8(0x23);
    FUN_08007dc8(0x23);
  }
  if ((int)(param_1 << 0x18) < 0) {
    FUN_08007bb8(0x24);
    FUN_08007dc8(0x24);
  }
  return;
}



/* ==== 080081fa FUN_080081fa ==== */

void FUN_080081fa(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_08007d44(1);
    FUN_08007bb8(1);
  }
  if ((int)(param_1 << 0x1e) < 0) {
    FUN_08007d44(2);
    FUN_08007bb8(2);
  }
  if ((int)(param_1 << 0x1d) < 0) {
    FUN_08007d44(3);
    FUN_08007bb8(3);
  }
  if ((int)(param_1 << 0x1c) < 0) {
    FUN_08007d44(4);
    FUN_08007bb8(4);
  }
  if ((int)(param_1 << 0x1b) < 0) {
    FUN_08007d44(0x21);
    FUN_08007bb8(0x21);
  }
  if ((int)(param_1 << 0x1a) < 0) {
    FUN_08007d44(1);
    FUN_08007bb8(0x22);
  }
  if ((int)(param_1 << 0x19) < 0) {
    FUN_08007d44(0x23);
    FUN_08007bb8(0x23);
  }
  if ((int)(param_1 << 0x18) < 0) {
    FUN_08007d44(0x24);
    FUN_08007bb8(0x24);
  }
  return;
}



/* ==== 08008280 vec18_08008280 ==== */

void vec18_08008280(void)

{
  FUN_08007cec(0x12);
  if (0 < DAT_20000034) {
    DAT_20000034 = DAT_20000034 + -1;
  }
  DAT_20000114 = DAT_20000114 + 1;
  if (0x13 < DAT_20000114) {
    DAT_20000114 = 0;
    FUN_0800cf30();
  }
  FUN_0800d9b8();
  return;
}



/* ==== 080082b8 vec19_080082b8 ==== */

void vec19_080082b8(void)

{
  FUN_08007cec(0x13);
  DAT_20000108 = DAT_20000108 + 1;
  DAT_20000158 = DAT_20000158 + 1;
  return;
}



/* ==== 080082dc vec20_080082dc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec20_080082dc(void)

{
  FUN_08007cec(0x14);
  DAT_2000010c = DAT_2000010c + 1;
  if ((_DAT_40041da4 & 1) == 0) {
    DAT_20000100 = _DAT_40041f64 + 1;
  }
  else {
    DAT_20000100 = _DAT_40041f64 + 0x10001;
  }
  return;
}



/* ==== 08008314 vec21_08008314 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec21_08008314(void)

{
  FUN_08007cec(0x15);
  DAT_20000110 = DAT_20000110 + 1;
  if ((_DAT_40041da6 & 1) == 0) {
    DAT_20000104 = _DAT_40041f66 + 1;
  }
  else {
    DAT_20000104 = _DAT_40041f66 + 0x10001;
  }
  return;
}



/* ==== 0800834c FUN_0800834c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800834c(int param_1,undefined2 param_2)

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
  FUN_08007d70(0x37);
  FUN_08007c10(0x37);
  _DAT_40044f50 = param_2;
  return;
}



/* ==== 080083c4 FUN_080083c4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080083c4(void)

{
  FUN_08007c10(0x37);
  FUN_08010698(0x37);
  FUN_08007df4(0x37);
  _DAT_40044f50 = _DAT_40044f50 | 0x8000;
  do {
  } while (-1 < (int)((uint)_DAT_40044f50 << 0x10));
  return;
}



/* ==== 080083f0 FUN_080083f0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080083f0(void)

{
  FUN_08007d70(0x37);
  FUN_08007c10(0x37);
  FUN_08010698(0x37);
  _DAT_40044f50 = _DAT_40044f50 & 0x7fff;
  return;
}



/* ==== 08008414 FUN_08008414 ==== */

void FUN_08008414(void)

{
  uint uVar1;
  
  FUN_080097c4(3,9,4);
  switchD_080097d8::caseD_4a(3,9);
  FUN_080086cc();
  FUN_08006f9c(500);
  uVar1 = FUN_08004d6c();
  if ((uVar1 & 0x1f) >> 3 != 3) {
    FUN_08004dc2();
    FUN_08006f9c(10);
  }
  return;
}



/* ==== 0800844c FUN_0800844c ==== */

undefined4 FUN_0800844c(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  do {
    iVar2 = iVar1 + 1;
    (&DAT_20006da4)[iVar1] = (&DAT_08014314)[iVar1 * 5];
    iVar1 = iVar2;
  } while (iVar2 < 9);
  return 1;
}



/* ==== 08008474 FUN_08008474 ==== */

void FUN_08008474(undefined4 *param_1)

{
  *param_1 = 0x800ac09;
  param_1[1] = &LAB_0800a90c_1;
  param_1[2] = &LAB_0800a974_1;
  param_1[3] = &LAB_0800aa6c_1;
  param_1[4] = &LAB_0800ab64_1;
  return;
}



/* ==== 080084a0 FUN_080084a0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080084a0(void)

{
  FUN_080097c4(0,0,4);
  FUN_080097c4(0,1,4);
  FUN_080097c4(0,2,4);
  _DAT_40040000 = _DAT_40040000 | 7;
  return;
}



/* ==== 080084e0 FUN_080084e0 ==== */

void FUN_080084e0(void)

{
  undefined2 uVar1;
  uint uVar2;
  
  if (DAT_2000039c - 0x41 < 0x16) {
    uVar2 = 0;
    do {
      if ((uint)(byte)(&DAT_08014456)[uVar2 * 4] == (uint)DAT_2000039c) {
        DAT_200001d0 = ((byte)s_222408____2000039e[0] - 0x30) * *(short *)(&DAT_08014454 + uVar2 * 4);
        DAT_200001d8 = FUN_08004698();
        break;
      }
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < 0xc);
  }
  else {
    DAT_200001d0 = 1000;
    DAT_200001d8 = 0x447a0000;
  }
  uVar1 = FUN_08004610(DAT_200001d8);
  FUN_08007564(8,uVar1);
  FUN_08007564(0xc,DAT_200001d0);
  return;
}



/* ==== 08008554 FUN_08008554 ==== */

void FUN_08008554(void)

{
  DAT_20006aec = 0;
  DAT_20006af0 = 0;
  DAT_20006af4 = 0;
  DAT_20006af6 = 0;
  DAT_20006b00 = &DAT_20000370;
  DAT_20006b04 = 0;
  DAT_20006afa = 0;
  DAT_20006af8 = 0;
  DAT_20006afc = 0;
  DAT_20006afb = 0;
  FUN_08008474(&DAT_20006b08);
  return;
}



/* ==== 08008580 FUN_08008580 ==== */

void FUN_08008580(void)

{
  if (DAT_200003cc == '\0') {
    DAT_200003cc = '\x01';
    DAT_200003d8 = 0xff;
  }
  else {
    if (((((DAT_200002c3 & 0xea) != 0) || ((DAT_200002c4 & 0x7a) != 0)) || ((DAT_200002c7 & 0x50) != 0)) && ((int)((uint)DAT_200003d0 << 0x1e) < 0)) {
      DAT_200002c5 = DAT_200002c5 & 0xfb;
      FUN_08010e24(2);
      DAT_200003d8 = DAT_200003d8 & 0xfd | 0xfc;
    }
    if (((((DAT_200002c3 & 0x95) != 0) || ((DAT_200002c4 & 0xf5) != 0)) || ((int)((uint)DAT_200002c7 << 0x1b) < 0)) && ((DAT_200003d0 & 1) != 0)) {
      DAT_200002c5 = DAT_200002c5 & 0xfd;
      FUN_08010e24(1);
      DAT_200003d8 = DAT_200003d8 & 0xfe | 0xfc;
    }
    DAT_200003d8 = DAT_200003d8 | 0xfc;
  }
  DAT_200003d9 = 0;
  DAT_200003da = 0x10;
  DAT_200003db = 0xc0;
  DAT_200003dc = 0xfd;
  DAT_200003dd = 0xff;
  DAT_200003de = 0xfc;
  DAT_200003df = 0;
  DAT_200003e0 = 0x10;
  DAT_200003e1 = 0xe4;
  DAT_200003e2 = 0x8c;
  DAT_200003e3 = 0xf;
  DAT_200003e4 = 0x84;
  DAT_200003e5 = 0;
  DAT_200003e6 = 0x10;
  DAT_200003e7 = 0;
  DAT_200003e8 = 0x8c;
  DAT_200003e9 = 0xf;
  DAT_200003ea = 0x84;
  DAT_200003eb = 0;
  DAT_200003ec = 0x10;
  DAT_200003ed = 0;
  DAT_200003ee = 0x8c;
  DAT_200003ef = 0xf;
  DAT_200003f0 = 0xff;
  DAT_200003f1 = 0x7f;
  DAT_200003f3 = 0xf;
  DAT_200003f4 = 0xff;
  DAT_200003f5 = 0;
  DAT_200003f6 = 0;
  DAT_200003f7 = 0;
  DAT_200003f8 = 0;
  DAT_200003f9 = 0xf;
  DAT_200003fa = 0xff;
  DAT_200003fb = 0;
  DAT_200003fc = 0;
  DAT_200003fd = 0;
  DAT_200003fe = 0;
  DAT_200003ff = 0xf;
  DAT_20000400 = 0xff;
  DAT_20000401 = 0;
  DAT_20000402 = 0;
  DAT_20000403 = 0;
  DAT_20000404 = 0;
  DAT_20000405 = 0xf;
  DAT_20000406 = 0xff;
  DAT_20000407 = 0;
  return;
}



/* ==== 080086cc FUN_080086cc ==== */

void FUN_080086cc(void)

{
  FUN_080097c4(3,7,4);
  switchD_080097d8::caseD_4a(3,7);
  FUN_080097c4(3,8,4);
  switchD_080097d8::caseD_4a(3,8);
  return;
}



/* ==== 080086f4 FUN_080086f4 ==== */

void FUN_080086f4(void)

{
  FUN_080097c4(3,0xb,5);
  FUN_080097c4(3,10,5);
  return;
}



/* ==== 0800870c FUN_0800870c ==== */

void FUN_0800870c(void)

{
  FUN_080097c4(2,9,4);
  return;
}



/* ==== 0800871a FUN_0800871a ==== */

void FUN_0800871a(void)

{
  FUN_080097c4(2,8,4);
  FUN_08009798(2,8);
  return;
}



/* ==== 08008730 FUN_08008730 ==== */

void FUN_08008730(void)

{
  FUN_080097c4(2,7,0);
  return;
}



/* ==== 08008740 FUN_08008740 ==== */
/* failed */

/* ==== 08008b48 FUN_08008b48 ==== */

void FUN_08008b48(uint param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  FUN_0801060c();
  FUN_08004dd8(0x70);
  FUN_0800a25c();
  FUN_08004dd8(param_1);
  FUN_0800a25c();
  FUN_08004dd8(0);
  FUN_0800a25c();
  FUN_08004dd8(0);
  FUN_0800a25c();
  FUN_0800c5c0();
  FUN_08006f9c(5);
  FUN_0801060c();
  FUN_08004dd8(0x71);
  FUN_0800a25c();
  FUN_08004c48();
  FUN_0800ac8c();
  uVar1 = FUN_08004c48();
  FUN_0800ac8c();
  uVar2 = FUN_08004c48();
  FUN_0800af7c();
  FUN_0800c5c0();
  FUN_08006f9c(10);
  FUN_0801060c();
  FUN_08004dd8(0x70);
  FUN_0800a25c();
  FUN_08004dd8(param_1 | 0xb0);
  FUN_0800a25c();
  FUN_08004dd8(uVar1);
  FUN_0800a25c();
  FUN_08004dd8(uVar2);
  FUN_0800a25c();
  FUN_0800c5c0();
  return;
}



/* ==== 08008bec FUN_08008bec ==== */

void FUN_08008bec(void)

{
  if (DAT_20006b44 == '\x01') {
    if (0xfffa < DAT_20006b38) {
      DAT_20006b34 = 0;
      DAT_20006b38 = 0;
      DAT_20006b3a = 0;
      DAT_20006b3c = 0;
    }
    DAT_20006b34 = DAT_20006b34 + 1;
    DAT_20006b38 = DAT_20006b38 + 1;
    DAT_20006b3a = DAT_20006b3a + 1;
    DAT_20006b3c = DAT_20006b3c + 1;
  }
  return;
}



/* ==== 08008c28 FUN_08008c28 ==== */

undefined1 FUN_08008c28(void)

{
  undefined1 uVar1;
  
  if ((DAT_20006b44 == '\x01') && (10 < DAT_20006b34)) {
    DAT_20006b34 = 0;
    FUN_0800776c();
    uVar1 = FUN_08008c50();
    return uVar1;
  }
  return 0xff;
}



/* ==== 08008c50 FUN_08008c50 ==== */

undefined4 FUN_08008c50(void)

{
  if (DAT_20006b3e == '\x01') {
    DAT_20006b3e = 0;
    DAT_20006b44 = 0;
    return 0;
  }
  if (DAT_20006b3f == '\x01') {
    DAT_20006b3f = 0;
    DAT_20006b44 = 0;
    return 1;
  }
  if (DAT_20006b40 == '\x01') {
    DAT_20006b40 = 0;
    DAT_20006b44 = 0;
    return 2;
  }
  return 0xffffffff;
}



/* ==== 08008c88 FUN_08008c88 ==== */

void FUN_08008c88(void)

{
  return;
}



/* ==== 08008c8c FUN_08008c8c ==== */

void FUN_08008c8c(void)

{
  DAT_20006b34 = 0;
  DAT_20006b38 = 0;
  DAT_20006b3a = 0;
  DAT_20006b3c = 0;
  DAT_20006b3e = 0;
  DAT_20006b3f = 0;
  DAT_20006b40 = 0;
  DAT_20006b41 = 0;
  DAT_20006b42 = 0;
  DAT_20006b43 = 0;
  DAT_20006b44 = 0;
  return;
}



/* ==== 08008db8 FUN_08008db8 ==== */

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x08008dc6) */
/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x08008dc6) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008db8(byte *param_1)

{
  char cVar1;
  byte bVar2;
  byte *pbVar3;
  undefined4 uVar4;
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
  undefined1 **ppuVar12;
  undefined4 in_cr7;
  undefined8 in_d0;
  undefined8 in_d4;
  undefined8 in_d5;
  undefined8 in_d7;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  ppuVar12 = (undefined1 **)((int)register0x00000054 + -0x14);
  pbVar8 = &DAT_00000100;
  bVar11 = false;
  pbVar5 = (byte *)0x0;
  pbVar3 = &DAT_40040000;
  puVar7 = &DAT_20000240;
  bVar9 = (int)param_1 < 0;
  bVar10 = param_1 == (byte *)0x0;
  if (param_1 < (byte *)0x7) {
    bVar2 = param_1[0x8008dcb];
  }
  else {
    bVar2 = 0x12;
  }
  pbVar6 = (byte *)((uint)bVar2 * 2);
  switch(bVar2) {
  case 0:
  case 1:
switchD_08008dc6_caseD_2:
switchD_08008dc6_caseD_3:
    pbVar5 = &DAT_00000012;
switchD_08008dc6_caseD_4:
switchD_08008dc6_caseD_5:
    pbVar6 = (byte *)(uint)DAT_20000243;
switchD_08008dc6_caseD_6:
    bVar11 = (byte *)0xc7 < pbVar6;
    bVar10 = pbVar6 == (byte *)0xc8;
switchD_08008dc6_caseD_7:
    if (bVar11 && !bVar10) {
switchD_08008dc6_caseD_8:
      DAT_20000243 = (byte)pbVar5;
    }
switchD_08008dc6_caseD_9:
    pbVar6 = (byte *)(uint)DAT_20000243;
switchD_08008dc6_caseD_a:
    pbVar6 = pbVar6 + 1;
switchD_08008dc6_caseD_b:
    pbVar6 = (byte *)((uint)pbVar6 & 0xff);
switchD_08008dc6_caseD_c:
    DAT_20000243 = (byte)pbVar6;
switchD_08008dc6_caseD_d:
    bVar11 = &DAT_00000013 < pbVar6;
    bVar10 = pbVar6 == &BusFault;
switchD_08008dc6_caseD_e:
    if (bVar11 && !bVar10) {
switchD_08008dc6_caseD_22:
      pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_08008dc6_caseD_23:
      pbVar6 = (byte *)((uint)pbVar6 & 0xfffffeff);
switchD_08008dc6_caseD_24:
    }
    else {
switchD_08008dc6_caseD_f:
      pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_08008dc6_caseD_10:
      pbVar6 = (byte *)((uint)pbVar6 | 0x100);
    }
switchD_08008dc6_caseD_11:
    _DAT_40040004 = (ushort)pbVar6;
switchD_08008dc6_caseD_12:
    pbVar6 = (byte *)(uint)DAT_20000244;
switchD_08008dc6_caseD_13:
    bVar10 = pbVar6 == param_1;
switchD_08008dc6_caseD_14:
    if (!bVar10) {
switchD_08008dc6_caseD_15:
      DAT_20000244 = (byte)param_1;
switchD_08008dc6_caseD_16:
      DAT_2000024c = pbVar5;
    }
switchD_08008dc6_caseD_17:
    pbVar6 = (byte *)(uint)DAT_20000240;
switchD_08008dc6_caseD_18:
    param_1 = (byte *)0x1;
switchD_08008dc6_caseD_19:
    param_1 = (byte *)((int)param_1 << 9);
switchD_08008dc6_caseD_1a:
    DAT_20000241 = SUB41(pbVar6,0);
switchD_08008dc6_caseD_1b:
    bVar11 = pbVar6 != (byte *)0x0;
    bVar10 = pbVar6 == (byte *)0x1;
switchD_08008dc6_caseD_1c:
    if (!bVar11 || bVar10) {
switchD_08008dc6_caseD_1f:
      pbVar5 = (byte *)(uint)_DAT_40040004;
switchD_08008dc6_caseD_20:
      pbVar5 = (byte *)((uint)pbVar5 & ~(uint)param_1);
switchD_08008dc6_caseD_21:
    }
    else {
switchD_08008dc6_caseD_1d:
      bVar11 = &Reset < pbVar6;
      bVar10 = pbVar6 == (byte *)0x5;
switchD_08008dc6_caseD_1e:
      if (bVar11 && !bVar10) goto switchD_08008dc6_caseD_1f;
switchD_08008dc6_caseD_25:
      pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_08008dc6_caseD_26:
      pbVar6 = (byte *)((uint)pbVar6 & 0xfffffeff);
switchD_08008dc6_caseD_27:
      _DAT_40040004 = (ushort)pbVar6;
switchD_08008dc6_caseD_28:
      pbVar8 = &DAT_20000240;
switchD_08008dc6_caseD_29:
      pbVar6 = (byte *)(uint)DAT_20000245;
switchD_08008dc6_caseD_2a:
      unaff_r7 = (uint)*pbVar8;
switchD_08008dc6_caseD_2b:
      unaff_r7 = unaff_r7 - 2;
switchD_08008dc6_caseD_2c:
      bVar10 = pbVar6 == (byte *)0x0;
switchD_08008dc6_caseD_2d:
      if (!bVar10) {
switchD_08008dc6_caseD_2e:
        pbVar8 = (byte *)0x4b;
switchD_08008dc6_caseD_2f:
        pbVar8 = (byte *)((int)pbVar8 << 3);
switchD_08008dc6_caseD_30:
        unaff_r6 = (undefined1 *)0x64;
switchD_08008dc6_caseD_31:
        bVar10 = pbVar6 == (byte *)0x1;
switchD_08008dc6_caseD_32:
        if (bVar10) {
switchD_08008dc6_caseD_59:
          bVar11 = 2 < unaff_r7;
          bVar10 = unaff_r7 == 3;
switchD_08008dc6_caseD_5a:
          if (!bVar11 || bVar10) {
switchD_08008dc6_caseD_5b:
            pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_08008dc6_caseD_5c:
            pbVar6 = (byte *)((uint)pbVar6 | (uint)param_1);
switchD_08008dc6_caseD_5d:
            _DAT_40040004 = (ushort)pbVar6;
          }
switchD_08008dc6_caseD_5e:
          pbVar6 = (byte *)(uint)DAT_20000244;
switchD_08008dc6_caseD_5f:
          bVar10 = pbVar6 == (byte *)0x2;
switchD_08008dc6_caseD_60:
          if (bVar10) {
switchD_08008dc6_caseD_6b:
            DAT_20000248 = (ushort)pbVar8;
switchD_08008dc6_caseD_6c:
          }
          else {
switchD_08008dc6_caseD_61:
            bVar10 = pbVar6 == (byte *)0x3;
switchD_08008dc6_caseD_62:
            if (bVar10) goto switchD_08008dc6_caseD_6b;
switchD_08008dc6_caseD_63:
            DAT_20000248 = (ushort)unaff_r6;
          }
switchD_08008dc6_caseD_64:
          pbVar8 = (byte *)(uint)DAT_20000248;
switchD_08008dc6_caseD_65:
          pbVar6 = DAT_2000024c;
switchD_08008dc6_caseD_66:
          bVar11 = pbVar8 <= pbVar6;
switchD_08008dc6_caseD_67:
          if (!bVar11) {
            return;
          }
switchD_08008dc6_caseD_68:
          pbVar6 = (byte *)0x2;
switchD_08008dc6_caseD_69:
          DAT_20000245 = (byte)pbVar6;
switchD_08008dc6_caseD_6a:
        }
        else {
switchD_08008dc6_caseD_33:
          bVar10 = pbVar6 == (byte *)0x2;
switchD_08008dc6_caseD_34:
          if (bVar10) {
switchD_08008dc6_caseD_6f:
            pbVar8 = (byte *)0xff;
switchD_08008dc6_caseD_70:
            pbVar6 = DAT_2000024c;
switchD_08008dc6_caseD_71:
            pbVar8 = pbVar8 + 0x2d;
switchD_08008dc6_caseD_72:
            bVar11 = pbVar8 <= pbVar6;
switchD_08008dc6_caseD_73:
            if (!bVar11) {
              return;
            }
switchD_08008dc6_caseD_74:
            pbVar6 = (byte *)0x3;
            goto switchD_08008dc6_caseD_75;
          }
switchD_08008dc6_caseD_35:
          bVar10 = pbVar6 == (byte *)0x3;
switchD_08008dc6_caseD_36:
          if (!bVar10) {
            return;
          }
switchD_08008dc6_caseD_37:
          bVar11 = 2 < unaff_r7;
          bVar10 = unaff_r7 == 3;
switchD_08008dc6_caseD_38:
          if (!bVar11 || bVar10) {
switchD_08008dc6_caseD_39:
            pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_08008dc6_caseD_3a:
            pbVar6 = (byte *)((uint)pbVar6 | (uint)param_1);
switchD_08008dc6_caseD_3b:
            _DAT_40040004 = (ushort)pbVar6;
          }
switchD_08008dc6_caseD_3c:
          pbVar6 = (byte *)(uint)DAT_20000244;
switchD_08008dc6_caseD_3d:
          bVar10 = pbVar6 == (byte *)0x2;
switchD_08008dc6_caseD_3e:
          if (bVar10) {
switchD_08008dc6_caseD_7c:
            DAT_20000248 = (ushort)pbVar8;
switchD_08008dc6_caseD_7d:
          }
          else {
switchD_08008dc6_caseD_3f:
            bVar10 = pbVar6 == (byte *)0x3;
switchD_08008dc6_caseD_40:
            if (!bVar10) {
switchD_08008dc6_caseD_41:
              bVar10 = pbVar6 == &Reset;
switchD_08008dc6_caseD_42:
              if (bVar10) goto switchD_08008dc6_caseD_7c;
            }
switchD_08008dc6_caseD_43:
            DAT_20000248 = (ushort)unaff_r6;
          }
switchD_08008dc6_caseD_44:
          pbVar8 = (byte *)(uint)DAT_20000248;
switchD_08008dc6_caseD_45:
          pbVar6 = DAT_2000024c;
switchD_08008dc6_caseD_46:
          bVar11 = pbVar8 <= pbVar6;
switchD_08008dc6_caseD_47:
          if (!bVar11) {
            return;
          }
switchD_08008dc6_caseD_48:
          DAT_20000245 = (byte)pbVar5;
        }
switchD_08008dc6_caseD_49:
        DAT_2000024c = pbVar5;
switchD_08008dc6_caseD_4a:
        bVar11 = 2 < unaff_r7;
        bVar10 = unaff_r7 == 3;
switchD_08008dc6_caseD_4b:
        if (bVar11 && !bVar10) {
switchD_08008dc6_caseD_4c:
          return;
        }
        goto switchD_08008dc6_caseD_1f;
      }
switchD_08008dc6_caseD_4d:
      bVar11 = 2 < unaff_r7;
      bVar10 = unaff_r7 == 3;
switchD_08008dc6_caseD_4e:
      if (!bVar11 || bVar10) {
switchD_08008dc6_caseD_4f:
        pbVar6 = (byte *)(uint)_DAT_40040004;
switchD_08008dc6_caseD_50:
        pbVar6 = (byte *)((uint)pbVar6 & ~(uint)param_1);
switchD_08008dc6_caseD_51:
        _DAT_40040004 = (ushort)pbVar6;
      }
switchD_08008dc6_caseD_52:
      pbVar8 = (byte *)0x7d;
switchD_08008dc6_caseD_53:
      pbVar6 = DAT_2000024c;
switchD_08008dc6_caseD_54:
      pbVar8 = (byte *)((int)pbVar8 << 3);
switchD_08008dc6_caseD_55:
      bVar11 = pbVar8 <= pbVar6;
switchD_08008dc6_caseD_56:
      if (!bVar11) {
        return;
      }
switchD_08008dc6_caseD_57:
      pbVar6 = (byte *)0x1;
switchD_08008dc6_caseD_58:
switchD_08008dc6_caseD_75:
      DAT_20000245 = (byte)pbVar6;
switchD_08008dc6_caseD_76:
      DAT_2000024c = pbVar5;
switchD_08008dc6_caseD_77:
      bVar11 = 2 < unaff_r7;
      bVar10 = unaff_r7 == 3;
switchD_08008dc6_caseD_78:
      if (bVar11 && !bVar10) {
        return;
      }
switchD_08008dc6_caseD_79:
      pbVar5 = (byte *)(uint)_DAT_40040004;
switchD_08008dc6_caseD_7a:
      pbVar5 = (byte *)((uint)pbVar5 | (uint)param_1);
switchD_08008dc6_caseD_7b:
    }
switchD_08008dc6_caseD_6d:
    _DAT_40040004 = (ushort)pbVar5;
switchD_08008dc6_caseD_6e:
    return;
  case 2:
    goto switchD_08008dc6_caseD_2;
  case 3:
    goto switchD_08008dc6_caseD_3;
  case 4:
    goto switchD_08008dc6_caseD_4;
  case 5:
    goto switchD_08008dc6_caseD_5;
  case 6:
    goto switchD_08008dc6_caseD_6;
  case 7:
    goto switchD_08008dc6_caseD_7;
  case 8:
    goto switchD_08008dc6_caseD_8;
  case 9:
    goto switchD_08008dc6_caseD_9;
  case 10:
    goto switchD_08008dc6_caseD_a;
  case 0xb:
    goto switchD_08008dc6_caseD_b;
  case 0xc:
    goto switchD_08008dc6_caseD_c;
  case 0xd:
    goto switchD_08008dc6_caseD_d;
  case 0xe:
    goto switchD_08008dc6_caseD_e;
  case 0xf:
    goto switchD_08008dc6_caseD_f;
  case 0x10:
    goto switchD_08008dc6_caseD_10;
  case 0x11:
    goto switchD_08008dc6_caseD_11;
  case 0x12:
    goto switchD_08008dc6_caseD_12;
  case 0x13:
    goto switchD_08008dc6_caseD_13;
  case 0x14:
    goto switchD_08008dc6_caseD_14;
  case 0x15:
    goto switchD_08008dc6_caseD_15;
  case 0x16:
    goto switchD_08008dc6_caseD_16;
  case 0x17:
    goto switchD_08008dc6_caseD_17;
  case 0x18:
    goto switchD_08008dc6_caseD_18;
  case 0x19:
    goto switchD_08008dc6_caseD_19;
  case 0x1a:
    goto switchD_08008dc6_caseD_1a;
  case 0x1b:
    goto switchD_08008dc6_caseD_1b;
  case 0x1c:
    goto switchD_08008dc6_caseD_1c;
  case 0x1d:
    goto switchD_08008dc6_caseD_1d;
  case 0x1e:
    goto switchD_08008dc6_caseD_1e;
  case 0x1f:
    goto switchD_08008dc6_caseD_1f;
  case 0x20:
    goto switchD_08008dc6_caseD_20;
  case 0x21:
    goto switchD_08008dc6_caseD_21;
  case 0x22:
    goto switchD_08008dc6_caseD_22;
  case 0x23:
    goto switchD_08008dc6_caseD_23;
  case 0x24:
    goto switchD_08008dc6_caseD_24;
  case 0x25:
    goto switchD_08008dc6_caseD_25;
  case 0x26:
    goto switchD_08008dc6_caseD_26;
  case 0x27:
    goto switchD_08008dc6_caseD_27;
  case 0x28:
    goto switchD_08008dc6_caseD_28;
  case 0x29:
    goto switchD_08008dc6_caseD_29;
  case 0x2a:
    goto switchD_08008dc6_caseD_2a;
  case 0x2b:
    goto switchD_08008dc6_caseD_2b;
  case 0x2c:
    goto switchD_08008dc6_caseD_2c;
  case 0x2d:
    goto switchD_08008dc6_caseD_2d;
  case 0x2e:
    goto switchD_08008dc6_caseD_2e;
  case 0x2f:
    goto switchD_08008dc6_caseD_2f;
  case 0x30:
    goto switchD_08008dc6_caseD_30;
  case 0x31:
    goto switchD_08008dc6_caseD_31;
  case 0x32:
    goto switchD_08008dc6_caseD_32;
  case 0x33:
    goto switchD_08008dc6_caseD_33;
  case 0x34:
    goto switchD_08008dc6_caseD_34;
  case 0x35:
    goto switchD_08008dc6_caseD_35;
  case 0x36:
    goto switchD_08008dc6_caseD_36;
  case 0x37:
    goto switchD_08008dc6_caseD_37;
  case 0x38:
    goto switchD_08008dc6_caseD_38;
  case 0x39:
    goto switchD_08008dc6_caseD_39;
  case 0x3a:
    goto switchD_08008dc6_caseD_3a;
  case 0x3b:
    goto switchD_08008dc6_caseD_3b;
  case 0x3c:
    goto switchD_08008dc6_caseD_3c;
  case 0x3d:
    goto switchD_08008dc6_caseD_3d;
  case 0x3e:
    goto switchD_08008dc6_caseD_3e;
  case 0x3f:
    goto switchD_08008dc6_caseD_3f;
  case 0x40:
    goto switchD_08008dc6_caseD_40;
  case 0x41:
    goto switchD_08008dc6_caseD_41;
  case 0x42:
    goto switchD_08008dc6_caseD_42;
  case 0x43:
    goto switchD_08008dc6_caseD_43;
  case 0x44:
    goto switchD_08008dc6_caseD_44;
  case 0x45:
    goto switchD_08008dc6_caseD_45;
  case 0x46:
    goto switchD_08008dc6_caseD_46;
  case 0x47:
    goto switchD_08008dc6_caseD_47;
  case 0x48:
    goto switchD_08008dc6_caseD_48;
  case 0x49:
    goto switchD_08008dc6_caseD_49;
  case 0x4a:
    goto switchD_08008dc6_caseD_4a;
  case 0x4b:
    goto switchD_08008dc6_caseD_4b;
  case 0x4c:
    goto switchD_08008dc6_caseD_4c;
  case 0x4d:
    goto switchD_08008dc6_caseD_4d;
  case 0x4e:
    goto switchD_08008dc6_caseD_4e;
  case 0x4f:
    goto switchD_08008dc6_caseD_4f;
  case 0x50:
    goto switchD_08008dc6_caseD_50;
  case 0x51:
    goto switchD_08008dc6_caseD_51;
  case 0x52:
    goto switchD_08008dc6_caseD_52;
  case 0x53:
    goto switchD_08008dc6_caseD_53;
  case 0x54:
    goto switchD_08008dc6_caseD_54;
  case 0x55:
    goto switchD_08008dc6_caseD_55;
  case 0x56:
    goto switchD_08008dc6_caseD_56;
  case 0x57:
    goto switchD_08008dc6_caseD_57;
  case 0x58:
    goto switchD_08008dc6_caseD_58;
  case 0x59:
    goto switchD_08008dc6_caseD_59;
  case 0x5a:
    goto switchD_08008dc6_caseD_5a;
  case 0x5b:
    goto switchD_08008dc6_caseD_5b;
  case 0x5c:
    goto switchD_08008dc6_caseD_5c;
  case 0x5d:
    goto switchD_08008dc6_caseD_5d;
  case 0x5e:
    goto switchD_08008dc6_caseD_5e;
  case 0x5f:
    goto switchD_08008dc6_caseD_5f;
  case 0x60:
    goto switchD_08008dc6_caseD_60;
  case 0x61:
    goto switchD_08008dc6_caseD_61;
  case 0x62:
    goto switchD_08008dc6_caseD_62;
  case 99:
    goto switchD_08008dc6_caseD_63;
  case 100:
    goto switchD_08008dc6_caseD_64;
  case 0x65:
    goto switchD_08008dc6_caseD_65;
  case 0x66:
    goto switchD_08008dc6_caseD_66;
  case 0x67:
    goto switchD_08008dc6_caseD_67;
  case 0x68:
    goto switchD_08008dc6_caseD_68;
  case 0x69:
    goto switchD_08008dc6_caseD_69;
  case 0x6a:
    goto switchD_08008dc6_caseD_6a;
  case 0x6b:
    goto switchD_08008dc6_caseD_6b;
  case 0x6c:
    goto switchD_08008dc6_caseD_6c;
  case 0x6d:
    goto switchD_08008dc6_caseD_6d;
  case 0x6e:
    goto switchD_08008dc6_caseD_6e;
  case 0x6f:
    goto switchD_08008dc6_caseD_6f;
  case 0x70:
    goto switchD_08008dc6_caseD_70;
  case 0x71:
    goto switchD_08008dc6_caseD_71;
  case 0x72:
    goto switchD_08008dc6_caseD_72;
  case 0x73:
    goto switchD_08008dc6_caseD_73;
  case 0x74:
    goto switchD_08008dc6_caseD_74;
  case 0x75:
    goto switchD_08008dc6_caseD_75;
  case 0x76:
    goto switchD_08008dc6_caseD_76;
  case 0x77:
    goto switchD_08008dc6_caseD_77;
  case 0x78:
    goto switchD_08008dc6_caseD_78;
  case 0x79:
    goto switchD_08008dc6_caseD_79;
  case 0x7a:
    goto switchD_08008dc6_caseD_7a;
  case 0x7b:
    goto switchD_08008dc6_caseD_7b;
  case 0x7c:
    goto switchD_08008dc6_caseD_7c;
  case 0x7d:
    goto switchD_08008dc6_caseD_7d;
  case 0x7e:
  case 0x7f:
switchD_08008dc6_caseD_80:
switchD_08008dc6_caseD_81:
switchD_08008dc6_caseD_82:
switchD_08008dc6_caseD_83:
switchD_08008dc6_caseD_84:
    pbVar3 = &DAT_200002c3;
switchD_08008dc6_caseD_85:
    pbVar6 = (byte *)(uint)*pbVar3;
switchD_08008dc6_caseD_86:
    pbVar5 = &DAT_200002c4;
switchD_08008dc6_caseD_87:
    param_1 = &DAT_20000240;
switchD_08008dc6_caseD_88:
    bVar10 = pbVar6 == (byte *)0x0;
switchD_08008dc6_caseD_89:
    if (bVar10) {
switchD_08008dc6_caseD_8a:
      pbVar6 = (byte *)(uint)*pbVar5;
switchD_08008dc6_caseD_8b:
      bVar10 = pbVar6 == (byte *)0x0;
switchD_08008dc6_caseD_8c:
      if (!bVar10) goto switchD_08008dc6_caseD_8d;
switchD_08008dc6_caseD_9a:
      pbVar3 = &DAT_200002c7;
switchD_08008dc6_caseD_9b:
      pbVar3 = (byte *)(uint)*pbVar3;
switchD_08008dc6_caseD_9c:
      bVar10 = pbVar3 == (byte *)0x0;
switchD_08008dc6_caseD_9d:
      if (bVar10) {
switchD_08008dc6_caseD_a0:
        pbVar3 = &DAT_200002c5;
switchD_08008dc6_caseD_a1:
        pbVar3 = (byte *)(uint)*pbVar3;
switchD_08008dc6_caseD_a2:
        bVar9 = (int)pbVar3 << 0x1a < 0;
switchD_08008dc6_caseD_a3:
        if (bVar9) {
switchD_08008dc6_caseD_a4:
          pbVar3 = (byte *)0x1;
switchD_08008dc6_caseD_a5:
        }
        else {
switchD_08008dc6_caseD_a6:
          pbVar3 = &DAT_200002c9;
switchD_08008dc6_caseD_a7:
          pbVar3 = (byte *)(uint)*pbVar3;
switchD_08008dc6_caseD_a8:
          bVar10 = pbVar3 == (byte *)0x0;
switchD_08008dc6_caseD_a9:
          if (bVar10) {
switchD_08008dc6_caseD_aa:
            pbVar3 = &DAT_200002ca;
switchD_08008dc6_caseD_ab:
            pbVar3 = (byte *)(uint)*pbVar3;
switchD_08008dc6_caseD_ac:
            bVar10 = pbVar3 == (byte *)0x0;
switchD_08008dc6_caseD_ad:
            if (bVar10) goto switchD_08008dc6_caseD_af;
          }
switchD_08008dc6_caseD_ae:
          pbVar3 = (byte *)0x2;
        }
      }
      else {
switchD_08008dc6_caseD_9e:
        pbVar3 = &Reset;
switchD_08008dc6_caseD_9f:
      }
switchD_08008dc6_caseD_af:
      *param_1 = (byte)pbVar3;
    }
    else {
switchD_08008dc6_caseD_8d:
      pbVar6 = (byte *)(uint)*pbVar3;
switchD_08008dc6_caseD_8e:
      bVar10 = (uint)pbVar6 >> 6 == 0;
switchD_08008dc6_caseD_8f:
      if (!bVar10) {
switchD_08008dc6_caseD_90:
        pbVar3 = (byte *)0x5;
switchD_08008dc6_caseD_91:
        goto switchD_08008dc6_caseD_af;
      }
switchD_08008dc6_caseD_92:
      pbVar3 = (byte *)(uint)*pbVar3;
switchD_08008dc6_caseD_93:
      bVar10 = ((uint)pbVar3 & 0x3f) == 0;
switchD_08008dc6_caseD_94:
      if (!bVar10) {
switchD_08008dc6_caseD_98:
        pbVar3 = (byte *)0x3;
switchD_08008dc6_caseD_99:
        goto switchD_08008dc6_caseD_af;
      }
switchD_08008dc6_caseD_95:
      pbVar3 = (byte *)(uint)*pbVar5;
switchD_08008dc6_caseD_96:
      bVar10 = ((uint)pbVar3 & 0x7f) == 0;
switchD_08008dc6_caseD_97:
      if (!bVar10) goto switchD_08008dc6_caseD_98;
    }
switchD_08008dc6_caseD_b0:
    param_1 = (byte *)(uint)*param_1;
switchD_08008dc6_caseD_b1:
    FUN_08008db8(param_1);
switchD_08008dc6_caseD_b3:
    return;
  case 0x80:
    goto switchD_08008dc6_caseD_80;
  case 0x81:
    goto switchD_08008dc6_caseD_81;
  case 0x82:
    goto switchD_08008dc6_caseD_82;
  case 0x83:
    goto switchD_08008dc6_caseD_83;
  case 0x84:
    goto switchD_08008dc6_caseD_84;
  case 0x85:
    goto switchD_08008dc6_caseD_85;
  case 0x86:
    goto switchD_08008dc6_caseD_86;
  case 0x87:
    goto switchD_08008dc6_caseD_87;
  case 0x88:
    goto switchD_08008dc6_caseD_88;
  case 0x89:
    goto switchD_08008dc6_caseD_89;
  case 0x8a:
    goto switchD_08008dc6_caseD_8a;
  case 0x8b:
    goto switchD_08008dc6_caseD_8b;
  case 0x8c:
    goto switchD_08008dc6_caseD_8c;
  case 0x8d:
    goto switchD_08008dc6_caseD_8d;
  case 0x8e:
    goto switchD_08008dc6_caseD_8e;
  case 0x8f:
    goto switchD_08008dc6_caseD_8f;
  case 0x90:
    goto switchD_08008dc6_caseD_90;
  case 0x91:
    goto switchD_08008dc6_caseD_91;
  case 0x92:
    goto switchD_08008dc6_caseD_92;
  case 0x93:
    goto switchD_08008dc6_caseD_93;
  case 0x94:
    goto switchD_08008dc6_caseD_94;
  case 0x95:
    goto switchD_08008dc6_caseD_95;
  case 0x96:
    goto switchD_08008dc6_caseD_96;
  case 0x97:
    goto switchD_08008dc6_caseD_97;
  case 0x98:
    goto switchD_08008dc6_caseD_98;
  case 0x99:
    goto switchD_08008dc6_caseD_99;
  case 0x9a:
    goto switchD_08008dc6_caseD_9a;
  case 0x9b:
    goto switchD_08008dc6_caseD_9b;
  case 0x9c:
    goto switchD_08008dc6_caseD_9c;
  case 0x9d:
    goto switchD_08008dc6_caseD_9d;
  case 0x9e:
    goto switchD_08008dc6_caseD_9e;
  case 0x9f:
    goto switchD_08008dc6_caseD_9f;
  case 0xa0:
    goto switchD_08008dc6_caseD_a0;
  case 0xa1:
    goto switchD_08008dc6_caseD_a1;
  case 0xa2:
    goto switchD_08008dc6_caseD_a2;
  case 0xa3:
    goto switchD_08008dc6_caseD_a3;
  case 0xa4:
    goto switchD_08008dc6_caseD_a4;
  case 0xa5:
    goto switchD_08008dc6_caseD_a5;
  case 0xa6:
    goto switchD_08008dc6_caseD_a6;
  case 0xa7:
    goto switchD_08008dc6_caseD_a7;
  case 0xa8:
    goto switchD_08008dc6_caseD_a8;
  case 0xa9:
    goto switchD_08008dc6_caseD_a9;
  case 0xaa:
    goto switchD_08008dc6_caseD_aa;
  case 0xab:
    goto switchD_08008dc6_caseD_ab;
  case 0xac:
    goto switchD_08008dc6_caseD_ac;
  case 0xad:
    goto switchD_08008dc6_caseD_ad;
  case 0xae:
    goto switchD_08008dc6_caseD_ae;
  case 0xaf:
    goto switchD_08008dc6_caseD_af;
  case 0xb0:
    goto switchD_08008dc6_caseD_b0;
  case 0xb1:
    goto switchD_08008dc6_caseD_b1;
  case 0xb2:
    FloatVectorPairwiseAdd(in_d4,in_d0,2);
  case 0xb4:
switchD_08008dc6_caseD_b5:
switchD_08008dc6_caseD_b6:
    param_1 = (byte *)0x0;
switchD_08008dc6_caseD_b7:
    puVar7 = (undefined1 *)((int)param_1 << 0xb);
switchD_08008dc6_caseD_b8:
switchD_08008dc6_caseD_b9:
switchD_08008dc6_caseD_ba:
switchD_08008dc6_caseD_bb:
switchD_08008dc6_caseD_bc:
switchD_08008dc6_caseD_bd:
switchD_08008dc6_caseD_be:
switchD_08008dc6_caseD_bf:
switchD_08008dc6_caseD_c0:
switchD_08008dc6_caseD_c1:
switchD_08008dc6_caseD_c2:
switchD_08008dc6_caseD_c3:
switchD_08008dc6_caseD_c4:
    param_1 = (byte *)0x0;
switchD_08008dc6_caseD_c5:
    param_1 = (byte *)((uint)param_1 >> 0x1c);
switchD_08008dc6_caseD_c6:
switchD_08008dc6_caseD_c7:
switchD_08008dc6_caseD_c8:
switchD_08008dc6_caseD_c9:
switchD_08008dc6_caseD_ca:
    param_1 = (byte *)~(uint)param_1;
switchD_08008dc6_caseD_cb:
    param_1 = param_1 + 1;
switchD_08008dc6_caseD_cc:
    pbVar3 = (byte *)0x0;
switchD_08008dc6_caseD_cd:
    puStack_20 = puVar7;
switchD_08008dc6_caseD_ce:
    param_1 = (byte *)((int)param_1 << 0xc);
switchD_08008dc6_caseD_cf:
    pbVar3 = (byte *)((uint)pbVar3 >> 0x14);
switchD_08008dc6_caseD_d0:
    param_1 = param_1 + (int)pbVar3;
switchD_08008dc6_caseD_d1:
    puVar7 = (undefined1 *)((uint)param_1 & 0xffff);
switchD_08008dc6_caseD_d2:
    param_1 = (byte *)((uint)puVar7 >> 8);
switchD_08008dc6_caseD_d3:
    pbVar3 = &DAT_20000394;
switchD_08008dc6_caseD_d4:
    FUN_080078c0(param_1,pbVar3);
    pbVar6 = extraout_r3;
switchD_08008dc6_caseD_d6:
    pbVar8 = &DAT_20000394;
    break;
  case 0xb3:
    goto switchD_08008dc6_caseD_b3;
  case 0xb5:
    goto switchD_08008dc6_caseD_b5;
  case 0xb6:
    goto switchD_08008dc6_caseD_b6;
  case 0xb7:
    goto switchD_08008dc6_caseD_b7;
  case 0xb8:
    goto switchD_08008dc6_caseD_b8;
  case 0xb9:
    goto switchD_08008dc6_caseD_b9;
  case 0xba:
    goto switchD_08008dc6_caseD_ba;
  case 0xbb:
    goto switchD_08008dc6_caseD_bb;
  case 0xbc:
    goto switchD_08008dc6_caseD_bc;
  case 0xbd:
    goto switchD_08008dc6_caseD_bd;
  case 0xbe:
    goto switchD_08008dc6_caseD_be;
  case 0xbf:
    goto switchD_08008dc6_caseD_bf;
  case 0xc0:
    goto switchD_08008dc6_caseD_c0;
  case 0xc1:
    goto switchD_08008dc6_caseD_c1;
  case 0xc2:
    goto switchD_08008dc6_caseD_c2;
  case 0xc3:
    goto switchD_08008dc6_caseD_c3;
  case 0xc4:
    goto switchD_08008dc6_caseD_c4;
  case 0xc5:
    goto switchD_08008dc6_caseD_c5;
  case 0xc6:
    goto switchD_08008dc6_caseD_c6;
  case 199:
    goto switchD_08008dc6_caseD_c7;
  case 200:
    goto switchD_08008dc6_caseD_c8;
  case 0xc9:
    goto switchD_08008dc6_caseD_c9;
  case 0xca:
    goto switchD_08008dc6_caseD_ca;
  case 0xcb:
    goto switchD_08008dc6_caseD_cb;
  case 0xcc:
    goto switchD_08008dc6_caseD_cc;
  case 0xcd:
    goto switchD_08008dc6_caseD_cd;
  case 0xce:
    goto switchD_08008dc6_caseD_ce;
  case 0xcf:
    goto switchD_08008dc6_caseD_cf;
  case 0xd0:
    goto switchD_08008dc6_caseD_d0;
  case 0xd1:
    goto switchD_08008dc6_caseD_d1;
  case 0xd2:
    goto switchD_08008dc6_caseD_d2;
  case 0xd3:
    goto switchD_08008dc6_caseD_d3;
  case 0xd4:
    goto switchD_08008dc6_caseD_d4;
  case 0xd5:
    VectorUnsignedSignedDotProduct(in_d5,in_d7);
    break;
  case 0xd6:
    goto switchD_08008dc6_caseD_d6;
  case 0xd8:
    goto switchD_08008dc6_caseD_d8;
  case 0xd9:
    goto switchD_08008dc6_caseD_d9;
  case 0xda:
    goto switchD_08008dc6_caseD_da;
  case 0xdb:
    goto switchD_08008dc6_caseD_db;
  case 0xdc:
    goto switchD_08008dc6_caseD_dc;
  case 0xdd:
    goto switchD_08008dc6_caseD_dd;
  case 0xde:
    coprocessor_load(8,in_cr7,pbVar6 + 0x8008dcb);
    goto switchD_08008dc6_caseD_e0;
  case 0xdf:
    goto switchD_08008dc6_caseD_df;
  case 0xe0:
    goto switchD_08008dc6_caseD_e0;
  case 0xe1:
    goto switchD_08008dc6_caseD_e1;
  case 0xe2:
    goto switchD_08008dc6_caseD_e2;
  case 0xe3:
    goto switchD_08008dc6_caseD_e3;
  case 0xe4:
  case 0xe5:
    puVar7 = (undefined1 *)0x0;
code_r0x08008f96:
switchD_08008dc6_caseD_e7:
    puStack_20 = (undefined1 *)0x100;
    ppuVar12 = &puStack_24;
    puStack_24 = puVar7;
switchD_08008dc6_caseD_e8:
    param_1 = &DAT_200003d0;
switchD_08008dc6_caseD_e9:
    unaff_r6 = &DAT_20000288;
switchD_08008dc6_caseD_ea:
    param_1 = (byte *)(uint)*param_1;
switchD_08008dc6_caseD_eb:
    puVar7 = unaff_r6;
    unaff_r6 = puVar7;
switchD_08008dc6_caseD_ec:
    param_1 = (byte *)((int)param_1 << 0x1e);
switchD_08008dc6_caseD_ed:
switchD_08008dc6_caseD_ee:
    puVar7 = puVar7 + 0x20;
switchD_08008dc6_caseD_ef:
    bVar9 = (int)param_1 < 0;
switchD_08008dc6_caseD_f0:
    if (bVar9) {
switchD_08008dc6_caseD_f1:
      puVar7[0x12] = 0;
switchD_08008dc6_caseD_f2:
      unaff_r6[6] = 0;
switchD_08008dc6_caseD_f3:
      param_1 = (byte *)(uint)(byte)puVar7[0x1d];
switchD_08008dc6_caseD_f4:
      param_1 = (byte *)((int)param_1 << 0x19);
switchD_08008dc6_caseD_f5:
      param_1 = (byte *)((uint)param_1 >> 0x19);
switchD_08008dc6_caseD_f6:
      puVar7[0x1d] = (char)param_1;
    }
    else {
switchD_08008dc6_caseD_f8:
      pbVar3 = (byte *)0x7;
switchD_08008dc6_caseD_f9:
      param_1 = (byte *)0x2;
switchD_08008dc6_caseD_fa:
      param_1 = (byte *)FUN_080097ac(param_1,pbVar3);
switchD_08008dc6_caseD_fc:
      pbVar3 = (byte *)0x1;
switchD_08008dc6_caseD_fd:
      bVar10 = param_1 == (byte *)0x0;
switchD_08008dc6_caseD_fe:
      if (bVar10) {
        puVar7[0x11] = 0;
        if (puVar7[0x12] != '\0') {
          return;
        }
        puVar7[0x12] = (char)pbVar3;
        puVar7[0x1d] = puVar7[0x1d] | 0x80;
        uVar4 = 8;
LAB_08008fec:
        uVar4 = FUN_0800b714(0x14,uVar4,0);
        FUN_0800b764(0x18,uVar4);
        return;
      }
switchD_08008dc6_caseD_ff:
      cVar1 = puVar7[0x11];
      puVar7[0x11] = cVar1 + 1U;
      if (4 < (byte)(cVar1 + 1U)) {
        puVar7[0x12] = 0;
        puVar7[0x11] = 0;
        unaff_r6[6] = (char)pbVar3;
        puVar7[0x1d] = puVar7[0x1d] & 0x7f;
        if ((int)((uint)(byte)puVar7[0x1b] << 0x18) < 0) {
          uVar4 = 3;
          goto LAB_08008fec;
        }
      }
    }
switchD_08008dc6_caseD_f7:
                    /* WARNING: Could not recover jumptable at 0x08008fb8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)((int)ppuVar12 + 0xc))();
    return;
  case 0xe6:
    goto code_r0x08008f96;
  case 0xe7:
    goto switchD_08008dc6_caseD_e7;
  case 0xe8:
    goto switchD_08008dc6_caseD_e8;
  case 0xe9:
    goto switchD_08008dc6_caseD_e9;
  case 0xea:
    goto switchD_08008dc6_caseD_ea;
  case 0xeb:
    goto switchD_08008dc6_caseD_eb;
  case 0xec:
    goto switchD_08008dc6_caseD_ec;
  case 0xed:
    goto switchD_08008dc6_caseD_ed;
  case 0xee:
    goto switchD_08008dc6_caseD_ee;
  case 0xef:
    goto switchD_08008dc6_caseD_ef;
  case 0xf0:
    goto switchD_08008dc6_caseD_f0;
  case 0xf1:
    goto switchD_08008dc6_caseD_f1;
  case 0xf2:
    goto switchD_08008dc6_caseD_f2;
  case 0xf3:
    goto switchD_08008dc6_caseD_f3;
  case 0xf4:
    goto switchD_08008dc6_caseD_f4;
  case 0xf5:
    goto switchD_08008dc6_caseD_f5;
  case 0xf6:
    goto switchD_08008dc6_caseD_f6;
  case 0xf7:
    goto switchD_08008dc6_caseD_f7;
  case 0xf8:
    goto switchD_08008dc6_caseD_f8;
  case 0xf9:
    goto switchD_08008dc6_caseD_f9;
  case 0xfa:
    goto switchD_08008dc6_caseD_fa;
  case 0xfb:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  case 0xfc:
    goto switchD_08008dc6_caseD_fc;
  case 0xfd:
    goto switchD_08008dc6_caseD_fd;
  case 0xfe:
    goto switchD_08008dc6_caseD_fe;
  case 0xff:
    goto switchD_08008dc6_caseD_ff;
  }
  param_1 = (byte *)(uint)*pbVar8;
switchD_08008dc6_caseD_d8:
  pbVar6[9] = (byte)param_1;
switchD_08008dc6_caseD_d9:
  param_1 = (byte *)(uint)pbVar8[1];
switchD_08008dc6_caseD_da:
  pbVar6[10] = (byte)param_1;
switchD_08008dc6_caseD_db:
  param_1 = (byte *)((uint)puVar7 & 0xff);
switchD_08008dc6_caseD_dc:
  pbVar3 = pbVar8;
  pbVar8 = pbVar3;
switchD_08008dc6_caseD_dd:
  FUN_080078c0(param_1,pbVar3);
  pbVar6 = extraout_r3_00;
switchD_08008dc6_caseD_df:
  param_1 = (byte *)(uint)*pbVar8;
switchD_08008dc6_caseD_e0:
  pbVar6[0xb] = (byte)param_1;
switchD_08008dc6_caseD_e1:
  param_1 = (byte *)(uint)pbVar8[1];
switchD_08008dc6_caseD_e2:
  pbVar6[0xc] = (byte)param_1;
switchD_08008dc6_caseD_e3:
  return;
}



/* ==== 08008ed0 caseD_83 ==== */

void switchD_08008dc6::caseD_83(void)

{
  if ((DAT_200002c3 == 0) && (DAT_200002c4 == 0)) {
    if (DAT_200002c7 == '\0') {
      if ((int)((uint)DAT_200002c5 << 0x1a) < 0) {
        DAT_20000240 = 1;
      }
      else if ((DAT_200002c9 != '\0') || (DAT_20000240 = 0, DAT_200002ca != '\0')) {
        DAT_20000240 = 2;
      }
    }
    else {
      DAT_20000240 = 4;
    }
  }
  else if (DAT_200002c3 >> 6 == 0) {
    if (((DAT_200002c3 & 0x3f) != 0) || ((DAT_200002c4 & 0x7f) != 0)) {
      DAT_20000240 = 3;
    }
  }
  else {
    DAT_20000240 = 5;
  }
  FUN_08008db8(DAT_20000240);
  return;
}



/* ==== 08008f50 caseD_c3 ==== */

void switchD_08008dc6::caseD_c3(undefined4 param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int extraout_r3;
  int extraout_r3_00;
  
  uVar2 = (param_2 & 0xfff) >> 8;
  uVar1 = (~(param_2 + ((param_2 & 0xff) >> 4) + uVar2) + 1) * 0x1000 + (param_2 & 0xfff);
  FUN_080078c0((uVar1 & 0xffff) >> 8,&DAT_20000394,uVar2,param_1);
  *(undefined1 *)(extraout_r3 + 9) = DAT_20000394;
  *(undefined1 *)(extraout_r3 + 10) = DAT_20000395;
  FUN_080078c0(uVar1 & 0xff,&DAT_20000394);
  *(undefined1 *)(extraout_r3_00 + 0xb) = DAT_20000394;
  *(undefined1 *)(extraout_r3_00 + 0xc) = DAT_20000395;
  return;
}



/* ==== 0800901c FUN_0800901c ==== */

void FUN_0800901c(void)

{
  int iVar1;
  uint uVar2;
  ushort uVar3;
  undefined4 in_r3;
  uint uVar4;
  
  iVar1 = FUN_08011a70();
  if ((DAT_200002c9 != '\0') || (DAT_200063ec = 0, DAT_200002ca != '\0')) {
    DAT_200063ec = 1;
  }
  uVar4 = (uint)DAT_200001e0;
  for (uVar2 = 0; uVar2 < uVar4; uVar2 = uVar2 + 1 & 0xff) {
    *(undefined2 *)(&DAT_200063ee + uVar2 * 2) = (&DAT_2000660c)[uVar2];
  }
  uVar2 = 0;
  do {
    uVar3 = (&DAT_20006634)[uVar2];
    if (uVar3 < 0x91b) goto LAB_08009094;
    uVar4 = uVar2;
    while( true ) {
      uVar2 = uVar4 + 1 & 0xff;
      (&DAT_20006430)[uVar4] = uVar3;
      if (7 < uVar2) {
        DAT_2000643c = DAT_20000300;
        DAT_2000643e = DAT_20000302;
        if (iVar1 - 0x800000U < 0x451c4000) {
          iVar1 = FUN_08013fcc(iVar1,&DAT_42480000);
        }
        else if (iVar1 + 0x7f800000U < 0x451c4000) {
          iVar1 = FUN_08014220(iVar1,&DAT_42480000,&DAT_42480000,iVar1 + 0x7f800000U,in_r3);
        }
        FUN_08004464(iVar1,0x41200000);
        DAT_20006444 = FUN_080045c4();
        DAT_20006446 = DAT_200002e2;
        DAT_20006448 = FUN_08004610(DAT_200001d4);
        DAT_2000644a = DAT_20000289;
        DAT_2000644c = FUN_08004610(DAT_200001d8);
        DAT_20006458 = DAT_200002ca;
        DAT_20006457 = DAT_200002c9;
        DAT_20006456 = DAT_200002c7;
        DAT_20006455 = DAT_200002c6;
        DAT_20006454 = DAT_200002c5;
        DAT_20006453 = DAT_200002c4;
        DAT_20006452 = DAT_200002c3;
        DAT_20006450 = DAT_200001d0;
        DAT_2000644e = DAT_200001ce;
        DAT_2000645a = DAT_200001b4;
        DAT_2000645e = DAT_200001e0;
        DAT_2000645c = DAT_200001b6;
        return;
      }
      if (uVar2 < 4) break;
LAB_08009094:
      uVar3 = 0;
      uVar4 = uVar2;
    }
  } while( true );
}



/* ==== 080092b4 FUN_080092b4 ==== */

void FUN_080092b4(undefined1 *param_1,undefined1 param_2,uint param_3)

{
  uint uVar1;
  
  for (uVar1 = 0; uVar1 < param_3; uVar1 = uVar1 + 1 & 0xff) {
    *param_1 = param_2;
    param_1 = param_1 + 1;
  }
  return;
}



/* ==== 080092c8 FUN_080092c8 ==== */

void FUN_080092c8(void)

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
  FUN_08004a98(2,8,&local_28);
  uVar2 = FUN_08004698();
  uVar3 = FUN_08004698(DAT_20000324);
  uVar3 = FUN_08004464(uVar3,0x457ff000);
  iVar4 = FUN_08014100(uVar3,uVar2);
  if (iVar4 + 0xbe7fffffU < 0x3c53fff) {
    DAT_2000028b = DAT_2000028b & 0xfd;
  }
  else {
    DAT_2000028b = DAT_2000028b | 2;
  }
  uVar2 = FUN_08014220(0x454e4000,iVar4);
  uVar3 = FUN_08014100(iVar4,0x461c4000);
  uVar2 = FUN_08004464(uVar3,uVar2);
  FUN_08004464(uVar2,0x461c4000);
  FUN_08004410();
  uVar7 = FUN_08012120();
  uVar7 = FUN_08003c14((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40aad600);
  uVar7 = FUN_08003bb4((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0xdcb5db83,0x3f6b79e1);
  uVar7 = FUN_08003c14(0,0x3ff00000,(int)uVar7,(int)((ulonglong)uVar7 >> 0x20));
  FUN_08004168((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40240000);
  DAT_20000302 = FUN_080040c8();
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
    uVar2 = FUN_08014220(iVar4,0x44c80000);
    uVar2 = FUN_08014100(uVar2,uVar2);
    uVar2 = FUN_08004464(uVar2,0x4805b100);
    iVar5 = FUN_08013fcc(uVar2,iVar5);
  }
  uVar2 = FUN_08014100(iVar5,0x41200000);
  FUN_08013fcc(uVar2,0x452ab000);
  DAT_20000302 = FUN_08004610();
  uVar6 = 0;
  do {
    iVar4 = uVar6 * 2;
    uVar6 = uVar6 + 1 & 0xff;
    *(undefined2 *)((int)&local_28 + iVar4) = 0;
  } while (uVar6 < 8);
  FUN_08004a98(1,local_18,&local_28);
  uVar2 = FUN_08004698();
  uVar3 = FUN_08004698(DAT_20000324);
  uVar3 = FUN_08004464(uVar3,0x457ff000);
  iVar4 = FUN_08014100(uVar3,uVar2);
  if (iVar4 + 0xbe7fffffU < 0x3c53fff) {
    DAT_2000028b = DAT_2000028b & 0xfe;
  }
  else {
    DAT_2000028b = DAT_2000028b | 1;
  }
  local_18 = FUN_08014220(0x454e4000,iVar4);
  uVar2 = FUN_08014100(iVar4,0x461c4000);
  uVar2 = FUN_08004464(uVar2,local_18);
  FUN_08004464(uVar2,0x461c4000);
  FUN_08004410();
  uVar7 = FUN_08012120();
  uVar7 = FUN_08003c14((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40aad600);
  uVar7 = FUN_08003bb4((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0xdcb5db83,0x3f6b79e1);
  uVar7 = FUN_08003c14(0,0x3ff00000,(int)uVar7,(int)((ulonglong)uVar7 >> 0x20));
  FUN_08004168((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),0,0x40240000);
  DAT_20000300 = FUN_080040c8();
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
    uVar2 = FUN_08014220(iVar4,0x44c80000);
    uVar2 = FUN_08014100(uVar2,uVar2);
    uVar2 = FUN_08004464(uVar2,0x4805b100);
    iVar5 = FUN_08013fcc(uVar2,iVar5);
  }
  uVar2 = FUN_08014100(iVar5,0x41200000);
  FUN_08013fcc(uVar2,0x452ab000);
  DAT_20000300 = FUN_08004610();
  return;
}



/* ==== 08009568 FUN_08009568 ==== */

void FUN_08009568(void)

{
  int iVar1;
  
  if ((-1 < (int)((uint)DAT_200002c7 << 0x1d)) &&
     (((iVar1 = FUN_08005b48(), iVar1 == 0 && (DAT_2000028b == '\0')) || (DAT_200002b8 = DAT_200002b8 + 1, 9 < DAT_200002b8)))) {
    DAT_200002b8 = 0;
  }
  return;
}



/* ==== 08009798 FUN_08009798 ==== */

void FUN_08009798(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040070) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 080097ac FUN_080097ac ==== */

uint FUN_080097ac(int param_1,uint param_2)

{
  return (uint)*(ushort *)(param_1 * 2 + 0x40040080) & 1 << (param_2 & 0xff) & 0xffffU;
}



/* ==== 080097c4 FUN_080097c4 ==== */

/* WARNING: Function: __ARM_common_switch8 replaced with injection: switch8_r3 */
/* WARNING (jumptable): Removing unreachable block (ram,0x080097d8) */
/* WARNING: Removing unreachable block (ram,0x080097d8) */

ulonglong FUN_080097c4(int param_1,uint param_2,ushort *param_3)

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
  undefined4 unaff_r8;
  int unaff_r10;
  undefined4 unaff_r11;
  bool bVar10;
  bool bVar11;
  ushort **ppuVar12;
  undefined4 in_cr4;
  undefined4 in_cr5;
  undefined4 in_cr9;
  undefined4 in_cr11;
  undefined4 in_cr13;
  undefined4 in_cr15;
  undefined8 in_d2;
  undefined8 in_d4;
  undefined8 unaff_d15;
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
    bVar1 = *(byte *)((int)param_3 + 0x80097dd);
  }
  else {
    bVar1 = 0x23;
  }
  puVar7 = (ushort *)((uint)bVar1 * 2);
  switch(bVar1) {
  case 0:
  case 1:
switchD_080097d8_caseD_2:
    puVar8 = (ushort *)&Reserved2;
switchD_080097d8_caseD_3:
switchD_080097d8_caseD_4:
switchD_080097d8_caseD_5:
    param_3 = (ushort *)(uint)puVar8[8];
switchD_080097d8_caseD_6:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_080097d8_caseD_7:
    puVar8[8] = (ushort)param_3;
switchD_080097d8_caseD_8:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar6);
switchD_080097d8_caseD_9:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar4);
switchD_080097d8_caseD_a:
    *(short *)(&DAT_40040010 + uVar6) = (short)param_3;
switchD_080097d8_caseD_b:
    param_3 = (ushort *)(uint)*puVar8;
switchD_080097d8_caseD_c:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_080097d8_caseD_d:
    *puVar8 = (ushort)param_3;
switchD_080097d8_caseD_e:
    param_3 = (ushort *)(uint)*(ushort *)(uVar6 + 0x40040020);
switchD_080097d8_caseD_f:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar4);
switchD_080097d8_caseD_10:
    *(short *)(uVar6 + 0x40040020) = (short)param_3;
switchD_080097d8_caseD_11:
    param_3 = (ushort *)(uint)*(ushort *)(uVar6 + 0x40040030);
switchD_080097d8_caseD_12:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_080097d8_caseD_13:
switchD_080097d8_caseD_45:
    *(short *)(uVar6 + 0x40040030) = (short)param_3;
switchD_080097d8_caseD_46:
    return CONCAT44(uVar5,puVar2) & 0xffffffffffff;
  case 2:
    goto switchD_080097d8_caseD_2;
  case 3:
    goto switchD_080097d8_caseD_3;
  case 4:
    goto switchD_080097d8_caseD_4;
  case 5:
    goto switchD_080097d8_caseD_5;
  case 6:
    goto switchD_080097d8_caseD_6;
  case 7:
    goto switchD_080097d8_caseD_7;
  case 8:
    goto switchD_080097d8_caseD_8;
  case 9:
    goto switchD_080097d8_caseD_9;
  case 10:
    goto switchD_080097d8_caseD_a;
  case 0xb:
    goto switchD_080097d8_caseD_b;
  case 0xc:
    goto switchD_080097d8_caseD_c;
  case 0xd:
    goto switchD_080097d8_caseD_d;
  case 0xe:
    goto switchD_080097d8_caseD_e;
  case 0xf:
    goto switchD_080097d8_caseD_f;
  case 0x10:
    goto switchD_080097d8_caseD_10;
  case 0x11:
    goto switchD_080097d8_caseD_11;
  case 0x12:
    goto switchD_080097d8_caseD_12;
  case 0x13:
    goto switchD_080097d8_caseD_13;
  case 0x14:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar6);
  case 0x15:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_080097d8_caseD_16:
    *(short *)(&DAT_40040050 + uVar6) = (short)param_3;
switchD_080097d8_caseD_17:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar6);
switchD_080097d8_caseD_18:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar4);
switchD_080097d8_caseD_19:
    *(short *)(&DAT_40040010 + uVar6) = (short)param_3;
switchD_080097d8_caseD_1a:
    param_3 = (ushort *)(uint)*puVar8;
switchD_080097d8_caseD_1b:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_080097d8_caseD_1c:
    *puVar8 = (ushort)param_3;
switchD_080097d8_caseD_1d:
    param_3 = (ushort *)(uint)*(ushort *)(uVar6 + 0x40040020);
switchD_080097d8_caseD_1e:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_080097d8_caseD_1f:
    goto switchD_080097d8_caseD_10;
  case 0x16:
    goto switchD_080097d8_caseD_16;
  case 0x17:
    goto switchD_080097d8_caseD_17;
  case 0x18:
    goto switchD_080097d8_caseD_18;
  case 0x19:
    goto switchD_080097d8_caseD_19;
  case 0x1a:
    goto switchD_080097d8_caseD_1a;
  case 0x1b:
    goto switchD_080097d8_caseD_1b;
  case 0x1c:
    goto switchD_080097d8_caseD_1c;
  case 0x1d:
    goto switchD_080097d8_caseD_1d;
  case 0x1e:
    goto switchD_080097d8_caseD_1e;
  case 0x1f:
    goto switchD_080097d8_caseD_1f;
  case 0x20:
    puVar2 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar6);
  case 0x21:
    puVar2 = (ushort *)((uint)puVar2 | (uint)puVar4);
switchD_080097d8_caseD_22:
    *(short *)(&DAT_40040050 + uVar6) = (short)puVar2;
switchD_080097d8_caseD_23:
    return CONCAT44(uVar5,puVar2) & 0xffffffffffff;
  case 0x22:
    goto switchD_080097d8_caseD_22;
  case 0x23:
    goto switchD_080097d8_caseD_23;
  case 0x24:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar6);
  case 0x25:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_080097d8_caseD_26:
    *(short *)(&DAT_40040050 + uVar6) = (short)param_3;
switchD_080097d8_caseD_27:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar6);
switchD_080097d8_caseD_28:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_080097d8_caseD_29:
    *(short *)(&DAT_40040010 + uVar6) = (short)param_3;
switchD_080097d8_caseD_2a:
    puVar2 = (ushort *)(uint)*puVar8;
switchD_080097d8_caseD_2b:
    puVar2 = (ushort *)((uint)puVar2 & ~(uint)puVar4);
switchD_080097d8_caseD_2c:
switchD_080097d8_caseD_35:
    *puVar8 = (ushort)puVar2;
switchD_080097d8_caseD_36:
    return CONCAT44(uVar5,puVar2) & 0xffffffffffff;
  case 0x26:
    goto switchD_080097d8_caseD_26;
  case 0x27:
    goto switchD_080097d8_caseD_27;
  case 0x28:
    goto switchD_080097d8_caseD_28;
  case 0x29:
    goto switchD_080097d8_caseD_29;
  case 0x2a:
    goto switchD_080097d8_caseD_2a;
  case 0x2b:
    goto switchD_080097d8_caseD_2b;
  case 0x2c:
    goto switchD_080097d8_caseD_2c;
  case 0x2d:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar6);
  case 0x2e:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_080097d8_caseD_2f:
    *(short *)(&DAT_40040050 + uVar6) = (short)param_3;
switchD_080097d8_caseD_30:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar6);
switchD_080097d8_caseD_31:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_080097d8_caseD_32:
    *(short *)(&DAT_40040010 + uVar6) = (short)param_3;
switchD_080097d8_caseD_33:
    puVar2 = (ushort *)(uint)*puVar8;
switchD_080097d8_caseD_34:
    puVar2 = (ushort *)((uint)puVar2 | (uint)puVar4);
    goto switchD_080097d8_caseD_35;
  case 0x2f:
    goto switchD_080097d8_caseD_2f;
  case 0x30:
    goto switchD_080097d8_caseD_30;
  case 0x31:
    goto switchD_080097d8_caseD_31;
  case 0x32:
    goto switchD_080097d8_caseD_32;
  case 0x33:
    goto switchD_080097d8_caseD_33;
  case 0x34:
    goto switchD_080097d8_caseD_34;
  case 0x35:
    goto switchD_080097d8_caseD_35;
  case 0x36:
    goto switchD_080097d8_caseD_36;
  case 0x37:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040050 + uVar6);
  case 0x38:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_080097d8_caseD_39:
    *(short *)(&DAT_40040050 + uVar6) = (short)param_3;
switchD_080097d8_caseD_3a:
    param_3 = (ushort *)(uint)*(ushort *)(&DAT_40040010 + uVar6);
switchD_080097d8_caseD_3b:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar4);
switchD_080097d8_caseD_3c:
    *(short *)(&DAT_40040010 + uVar6) = (short)param_3;
switchD_080097d8_caseD_3d:
    param_3 = (ushort *)(uint)*puVar8;
switchD_080097d8_caseD_3e:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_080097d8_caseD_3f:
    *puVar8 = (ushort)param_3;
switchD_080097d8_caseD_40:
    param_3 = (ushort *)(uint)*(ushort *)(uVar6 + 0x40040020);
switchD_080097d8_caseD_41:
    param_3 = (ushort *)((uint)param_3 & ~(uint)puVar4);
switchD_080097d8_caseD_42:
    *(short *)(uVar6 + 0x40040020) = (short)param_3;
switchD_080097d8_caseD_43:
    param_3 = (ushort *)(uint)*(ushort *)(uVar6 + 0x40040030);
switchD_080097d8_caseD_44:
    param_3 = (ushort *)((uint)param_3 | (uint)puVar4);
    goto switchD_080097d8_caseD_45;
  case 0x39:
    goto switchD_080097d8_caseD_39;
  case 0x3a:
    goto switchD_080097d8_caseD_3a;
  case 0x3b:
    goto switchD_080097d8_caseD_3b;
  case 0x3c:
    goto switchD_080097d8_caseD_3c;
  case 0x3d:
    goto switchD_080097d8_caseD_3d;
  case 0x3e:
    goto switchD_080097d8_caseD_3e;
  case 0x3f:
    goto switchD_080097d8_caseD_3f;
  case 0x40:
    goto switchD_080097d8_caseD_40;
  case 0x41:
    goto switchD_080097d8_caseD_41;
  case 0x42:
    goto switchD_080097d8_caseD_42;
  case 0x43:
    goto switchD_080097d8_caseD_43;
  case 0x44:
    goto switchD_080097d8_caseD_44;
  case 0x45:
    goto switchD_080097d8_caseD_45;
  case 0x46:
    goto switchD_080097d8_caseD_46;
  case 0x47:
  case 0x48:
    puVar2 = (ushort *)((int)puVar2 * 2);
switchD_080097d8_caseD_49:
switchD_080097d8_caseD_4a:
    param_3 = (ushort *)0x1;
switchD_080097d8_caseD_4b:
    param_3 = (ushort *)((int)param_3 << (uVar5 & 0xff));
switchD_080097d8_caseD_4c:
    puVar4 = (ushort *)0x40040040;
switchD_080097d8_caseD_4d:
    puVar2 = (ushort *)((int)puVar2 << 1);
switchD_080097d8_caseD_4e:
    puVar2 = (ushort *)((int)puVar2 + (int)puVar4);
switchD_080097d8_caseD_4f:
    puVar2[0x10] = (ushort)param_3;
switchD_080097d8_caseD_50:
    return CONCAT44(puVar4,puVar2);
  case 0x49:
    goto switchD_080097d8_caseD_49;
  case 0x4a:
    goto switchD_080097d8_caseD_4a;
  case 0x4b:
    goto switchD_080097d8_caseD_4b;
  case 0x4c:
    goto switchD_080097d8_caseD_4c;
  case 0x4d:
    goto switchD_080097d8_caseD_4d;
  case 0x4e:
    goto switchD_080097d8_caseD_4e;
  case 0x4f:
    goto switchD_080097d8_caseD_4f;
  case 0x50:
    goto switchD_080097d8_caseD_50;
  case 0x51:
  case 0x52:
    puVar2 = (ushort *)((int)puVar2 * 2);
switchD_080097d8_caseD_53:
switchD_080097d8_caseD_54:
    ppuVar12 = &puStack_24;
    puStack_24 = puVar2;
    puStack_20 = puVar4;
    puStack_1c = param_3;
switchD_080097d8_caseD_55:
    puVar4 = (ushort *)&NMI;
switchD_080097d8_caseD_56:
    param_3 = (ushort *)ppuVar12;
    ppuVar12 = (ushort **)param_3;
switchD_080097d8_caseD_57:
    puVar2 = (ushort *)0x0;
switchD_080097d8_caseD_58:
    FUN_08004a98(puVar2,puVar4,param_3);
switchD_080097d8_caseD_5a:
    puVar2 = (ushort *)FUN_08004698();
switchD_080097d8_caseD_5c:
    puVar8 = puVar2;
switchD_080097d8_caseD_5d:
    puVar2 = &DAT_20000324;
switchD_080097d8_caseD_5e:
    puVar2 = (ushort *)(uint)*puVar2;
switchD_080097d8_caseD_5f:
    puVar2 = (ushort *)FUN_08004698(puVar2);
switchD_080097d8_caseD_61:
    puVar4 = (ushort *)0x457ff000;
    break;
  case 0x53:
    goto switchD_080097d8_caseD_53;
  case 0x54:
    goto switchD_080097d8_caseD_54;
  case 0x55:
    goto switchD_080097d8_caseD_55;
  case 0x56:
    goto switchD_080097d8_caseD_56;
  case 0x57:
    goto switchD_080097d8_caseD_57;
  case 0x58:
    goto switchD_080097d8_caseD_58;
  case 0x59:
    *(undefined8 *)puVar8 = unaff_d15;
    puVar8 = (ushort *)((int)puVar8 + unaff_r10);
  case 0x5b:
    VectorMax(in_d2,in_d4,1,1);
    goto switchD_080097d8_caseD_5d;
  case 0x5a:
    goto switchD_080097d8_caseD_5a;
  case 0x5c:
    goto switchD_080097d8_caseD_5c;
  case 0x5d:
    goto switchD_080097d8_caseD_5d;
  case 0x5e:
    goto switchD_080097d8_caseD_5e;
  case 0x5f:
    goto switchD_080097d8_caseD_5f;
  case 0x60:
    coprocessor_function2(9,0xf,0,in_cr4,in_cr13,in_cr9);
    break;
  case 0x61:
    goto switchD_080097d8_caseD_61;
  case 99:
    puVar2 = (ushort *)(uVar6 + 0x40040084);
    coprocessor_storelong(6,in_cr4,puVar2);
    goto switchD_080097d8_caseD_65;
  case 100:
    goto switchD_080097d8_caseD_64;
  case 0x65:
    goto switchD_080097d8_caseD_65;
  case 0x66:
    coprocessor_store(9,in_cr4,unaff_r11);
    goto switchD_080097d8_caseD_68;
  case 0x67:
    goto switchD_080097d8_caseD_67;
  case 0x68:
    goto switchD_080097d8_caseD_68;
  case 0x69:
    coprocessor_store(9,in_cr4,unaff_r8);
    goto switchD_080097d8_caseD_6b;
  case 0x6a:
    goto switchD_080097d8_caseD_6a;
  case 0x6b:
    goto switchD_080097d8_caseD_6b;
  case 0x6c:
    coprocessor_loadlong(7,in_cr15,unaff_r7 + 1000);
  case 0x6e:
    coprocessor_function2(9,10,0,in_cr4,in_cr11,in_cr5);
    goto switchD_080097d8_caseD_70;
  case 0x6d:
    goto switchD_080097d8_caseD_6d;
  case 0x6f:
    goto switchD_080097d8_caseD_6f;
  case 0x70:
    goto switchD_080097d8_caseD_70;
  case 0x71:
    goto switchD_080097d8_caseD_71;
  case 0x72:
    bVar11 = ((int)puVar8 * 0x800 & 0x80000000U) != 0;
    puVar8 = (ushort *)((int)puVar8 * 0x1000);
  case 0x73:
    puVar2 = (ushort *)0x0;
switchD_080097d8_caseD_74:
    puVar9 = (ushort *)((uint)puVar2 & 0xff000000);
  case 0x76:
switchD_080097d8_caseD_76:
    bVar10 = puVar2 == (ushort *)0x0;
switchD_080097d8_caseD_77:
    switch(bVar1) {
    case 0:
switchD_080097d8_caseD_79:
      puVar4 = (ushort *)0x0;
    case 1:
switchD_080097d8_caseD_7a:
      *(ushort **)(puVar4 + 0x1c) = puVar8;
    case 2:
switchD_080097d8_caseD_7b:
      puVar2 = (ushort *)0x0;
    case 3:
switchD_080097d8_caseD_7c:
    case 4:
switchD_080097d8_caseD_7d:
      puVar4 = (ushort *)0x7a;
    case 5:
switchD_080097d8_caseD_7e:
      puVar7 = (ushort *)0x0;
    case 6:
switchD_080097d8_caseD_7f:
      puVar2 = (ushort *)((int)puVar4 * (int)puVar2);
    case 7:
switchD_080097d8_caseD_80:
      puVar8 = (ushort *)&DAT_200063ec;
    case 8:
switchD_080097d8_caseD_81:
      puVar9 = (ushort *)&DAT_200001e0;
    case 9:
switchD_080097d8_caseD_82:
      *(byte *)((int)puVar8 + (int)puVar2) = (byte)puVar7;
    case 10:
switchD_080097d8_caseD_83:
      puVar2 = (ushort *)((int)puVar2 + (int)puVar8);
    case 0xb:
switchD_080097d8_caseD_84:
      *(byte *)((int)puVar2 + 1) = (byte)puVar7;
    case 0xc:
switchD_080097d8_caseD_85:
      puVar4 = puVar7;
      puVar7 = puVar4;
    case 0xd:
switchD_080097d8_caseD_86:
      do {
        param_3 = (ushort *)0x7a;
switchD_080097d8_caseD_87:
        param_3 = (ushort *)((int)puVar4 * (int)param_3);
switchD_080097d8_caseD_88:
        param_3 = (ushort *)((int)param_3 + (int)puVar8);
switchD_080097d8_caseD_89:
        unaff_r7 = (int)puVar4 << 2;
switchD_080097d8_caseD_8a:
        unaff_r6 = (uint)*(byte *)((int)param_3 + 1);
switchD_080097d8_caseD_8b:
        unaff_r7 = (uint)*(byte *)((int)puVar9 + unaff_r7);
switchD_080097d8_caseD_8c:
        unaff_r6 = unaff_r6 + unaff_r7;
switchD_080097d8_caseD_8d:
        puVar4 = (ushort *)((int)puVar4 + 1);
switchD_080097d8_caseD_8e:
        puVar4 = (ushort *)((int)puVar4 << 0x18);
switchD_080097d8_caseD_8f:
        *(byte *)((int)param_3 + 1) = (byte)unaff_r6;
switchD_080097d8_caseD_90:
        puVar4 = (ushort *)((uint)puVar4 >> 0x18);
        bVar10 = puVar4 == (ushort *)0x0;
switchD_080097d8_caseD_91:
      } while (bVar10);
    case 0x19:
switchD_080097d8_caseD_92:
      puVar4 = (ushort *)0x0;
    case 0x1a:
switchD_080097d8_caseD_93:
    case 0x20:
switchD_080097d8_caseD_99:
      while( true ) {
        param_3 = (ushort *)(uint)*(byte *)((int)puVar2 + 1);
switchD_080097d8_caseD_9a:
        bVar11 = puVar4 <= param_3;
        bVar10 = param_3 == puVar4;
switchD_080097d8_caseD_9b:
        if (!bVar11 || bVar10) break;
switchD_080097d8_caseD_94:
        param_3 = (ushort *)((int)puVar4 << 1);
switchD_080097d8_caseD_95:
        param_3 = (ushort *)((int)puVar2 + (int)param_3);
switchD_080097d8_caseD_96:
        puVar4 = (ushort *)((int)puVar4 + 1);
switchD_080097d8_caseD_97:
        param_3[1] = (ushort)puVar7;
switchD_080097d8_caseD_98:
        puVar4 = (ushort *)((uint)puVar4 & 0xff);
      }
    case 0x23:
switchD_080097d8_caseD_9c:
      param_3 = puVar2;
    case 0x24:
switchD_080097d8_caseD_9d:
      puVar4 = (ushort *)&NMI;
    case 0x25:
switchD_080097d8_caseD_9e:
      param_3 = param_3 + 0x20;
    case 0x26:
switchD_080097d8_caseD_9f:
      *(byte *)(param_3 + 1) = (byte)puVar4;
    case 0x27:
switchD_080097d8_caseD_a0:
      puVar8 = (ushort *)0xaaa;
    case 0x28:
switchD_080097d8_caseD_a1:
      puVar4 = (ushort *)0x0;
    case 0x29:
switchD_080097d8_caseD_a2:
      do {
        bVar11 = (ushort *)0x3 < puVar4;
switchD_080097d8_caseD_a3:
        if (bVar11) {
switchD_080097d8_caseD_a9:
          puVar9 = (ushort *)((int)puVar4 << 1);
switchD_080097d8_caseD_aa:
          puVar9 = (ushort *)((int)puVar2 + (int)puVar9);
switchD_080097d8_caseD_ab:
          puVar9 = puVar9 + 0x20;
switchD_080097d8_caseD_ac:
          puVar9[2] = (ushort)puVar7;
        }
        else {
switchD_080097d8_caseD_a4:
          puVar9 = (ushort *)((int)puVar4 << 1);
switchD_080097d8_caseD_a5:
          puVar9 = (ushort *)((int)puVar2 + (int)puVar9);
switchD_080097d8_caseD_a6:
          puVar9 = puVar9 + 0x20;
switchD_080097d8_caseD_a7:
          puVar9[2] = (ushort)puVar8;
switchD_080097d8_caseD_a8:
        }
switchD_080097d8_caseD_ad:
        puVar4 = (ushort *)((int)puVar4 + 1);
switchD_080097d8_caseD_ae:
        puVar9 = (ushort *)(uint)(byte)param_3[1];
switchD_080097d8_caseD_af:
        puVar4 = (ushort *)((uint)puVar4 & 0xff);
switchD_080097d8_caseD_b0:
        bVar11 = puVar4 <= puVar9;
        bVar10 = puVar9 == puVar4;
switchD_080097d8_caseD_b1:
      } while (bVar11 && !bVar10);
    case 0x39:
switchD_080097d8_caseD_b2:
      param_3[0xc] = (ushort)puVar7;
    case 0x3a:
switchD_080097d8_caseD_b3:
      param_3[0xd] = (ushort)puVar7;
    case 0x3b:
switchD_080097d8_caseD_b4:
      param_3[0xe] = (ushort)puVar7;
    case 0x3c:
switchD_080097d8_caseD_b5:
      puVar4 = (ushort *)0x3;
    case 0x3d:
switchD_080097d8_caseD_b6:
      *(byte *)(param_3 + 0xf) = (byte)puVar4;
    case 0x3e:
switchD_080097d8_caseD_b7:
      param_3[0x10] = (ushort)puVar7;
    case 0x3f:
switchD_080097d8_caseD_b8:
      param_3[0x11] = (ushort)puVar7;
    case 0x40:
switchD_080097d8_caseD_b9:
      puVar4 = puVar2;
    case 0x41:
switchD_080097d8_caseD_ba:
      param_3[0x12] = (ushort)puVar7;
    case 0x42:
switchD_080097d8_caseD_bb:
      puVar4 = puVar4 + 0x30;
    case 0x43:
switchD_080097d8_caseD_bc:
      *(byte *)(puVar4 + 3) = (byte)puVar7;
    case 0x44:
switchD_080097d8_caseD_bd:
      *(byte *)((int)puVar4 + 7) = (byte)puVar7;
    case 0x45:
switchD_080097d8_caseD_be:
      *(byte *)(puVar4 + 4) = (byte)puVar7;
    case 0x46:
switchD_080097d8_caseD_bf:
      *(byte *)((int)puVar4 + 9) = (byte)puVar7;
    case 0x47:
switchD_080097d8_caseD_c0:
      *(byte *)(puVar4 + 5) = (byte)puVar7;
    case 0x48:
switchD_080097d8_caseD_c1:
      *(byte *)((int)puVar4 + 0xb) = (byte)puVar7;
    case 0x49:
switchD_080097d8_caseD_c2:
      *(byte *)(puVar4 + 6) = (byte)puVar7;
    case 0x4a:
switchD_080097d8_caseD_c3:
      puVar4 = (ushort *)0x0;
    case 0x4b:
switchD_080097d8_caseD_c4:
      do {
        param_3 = (ushort *)((int)puVar4 << 1);
switchD_080097d8_caseD_c5:
        param_3 = (ushort *)((int)puVar2 + (int)param_3);
switchD_080097d8_caseD_c6:
        param_3 = param_3 + 0x20;
switchD_080097d8_caseD_c7:
        puVar4 = (ushort *)((int)puVar4 + 1);
switchD_080097d8_caseD_c8:
        puVar4 = (ushort *)((int)puVar4 << 0x18);
switchD_080097d8_caseD_c9:
        param_3[0x17] = (ushort)puVar7;
switchD_080097d8_caseD_ca:
        puVar4 = (ushort *)((uint)puVar4 >> 0x18);
        bVar10 = puVar4 == (ushort *)0x0;
switchD_080097d8_caseD_cb:
      } while (bVar10);
    case 0x53:
switchD_080097d8_caseD_cc:
      puVar2 = (ushort *)&DAT_200063ec;
    case 0x54:
switchD_080097d8_caseD_cd:
      puVar2 = puVar2 + -0x30;
    case 0x55:
switchD_080097d8_caseD_ce:
      *puVar2 = (ushort)puVar7;
switchD_080097d8_caseD_cf:
      return CONCAT44(puVar4,puVar2);
    case 0xe:
      goto switchD_080097d8_caseD_87;
    case 0xf:
      goto switchD_080097d8_caseD_88;
    case 0x10:
      goto switchD_080097d8_caseD_89;
    case 0x11:
      goto switchD_080097d8_caseD_8a;
    case 0x12:
      goto switchD_080097d8_caseD_8b;
    case 0x13:
      goto switchD_080097d8_caseD_8c;
    case 0x14:
      goto switchD_080097d8_caseD_8d;
    case 0x15:
      goto switchD_080097d8_caseD_8e;
    case 0x16:
      goto switchD_080097d8_caseD_8f;
    case 0x17:
      goto switchD_080097d8_caseD_90;
    case 0x18:
      goto switchD_080097d8_caseD_91;
    case 0x1b:
      goto switchD_080097d8_caseD_94;
    case 0x1c:
      goto switchD_080097d8_caseD_95;
    case 0x1d:
      goto switchD_080097d8_caseD_96;
    case 0x1e:
      goto switchD_080097d8_caseD_97;
    case 0x1f:
      goto switchD_080097d8_caseD_98;
    case 0x21:
      goto switchD_080097d8_caseD_9a;
    case 0x22:
      goto switchD_080097d8_caseD_9b;
    case 0x2a:
      goto switchD_080097d8_caseD_a3;
    case 0x2b:
      goto switchD_080097d8_caseD_a4;
    case 0x2c:
      goto switchD_080097d8_caseD_a5;
    case 0x2d:
      goto switchD_080097d8_caseD_a6;
    case 0x2e:
      goto switchD_080097d8_caseD_a7;
    case 0x2f:
      goto switchD_080097d8_caseD_a8;
    case 0x30:
      goto switchD_080097d8_caseD_a9;
    case 0x31:
      goto switchD_080097d8_caseD_aa;
    case 0x32:
      goto switchD_080097d8_caseD_ab;
    case 0x33:
      goto switchD_080097d8_caseD_ac;
    case 0x34:
      goto switchD_080097d8_caseD_ad;
    case 0x35:
      goto switchD_080097d8_caseD_ae;
    case 0x36:
      goto switchD_080097d8_caseD_af;
    case 0x37:
      goto switchD_080097d8_caseD_b0;
    case 0x38:
      goto switchD_080097d8_caseD_b1;
    case 0x4c:
      goto switchD_080097d8_caseD_c5;
    case 0x4d:
      goto switchD_080097d8_caseD_c6;
    case 0x4e:
      goto switchD_080097d8_caseD_c7;
    case 0x4f:
      goto switchD_080097d8_caseD_c8;
    case 0x50:
      goto switchD_080097d8_caseD_c9;
    case 0x51:
      goto switchD_080097d8_caseD_ca;
    case 0x52:
      goto switchD_080097d8_caseD_cb;
    case 0x56:
      goto switchD_080097d8_caseD_cf;
    case 0x57:
switchD_080097d8_caseD_d0:
      *(ushort **)(puVar9 + 0x1e) = puVar8;
    case 0x58:
switchD_080097d8_caseD_d1:
switchD_080097d8_caseD_d2:
switchD_080097d8_caseD_d3:
switchD_080097d8_caseD_d4:
switchD_080097d8_caseD_d5:
switchD_080097d8_caseD_d6:
switchD_080097d8_caseD_d7:
      puVar4 = &DAT_20006466;
switchD_080097d8_caseD_d8:
      puVar2 = (ushort *)0x0;
switchD_080097d8_caseD_d9:
      param_3 = (ushort *)(uint)puVar4[4];
switchD_080097d8_caseD_da:
      bVar10 = param_3 == (ushort *)0x6;
switchD_080097d8_caseD_db:
      if (!bVar10) {
switchD_080097d8_caseD_dc:
        puVar2 = (ushort *)0x1;
switchD_080097d8_caseD_dd:
        param_3 = (ushort *)0x6;
switchD_080097d8_caseD_de:
        puVar4[4] = (ushort)param_3;
      }
switchD_080097d8_caseD_df:
      param_3 = (ushort *)0xa;
switchD_080097d8_caseD_e0:
      param_3 = (ushort *)(int)*(short *)((int)puVar4 + (int)param_3);
switchD_080097d8_caseD_e1:
      bVar10 = param_3 == (ushort *)0xffffffdd;
switchD_080097d8_caseD_e2:
      if (!bVar10) {
switchD_080097d8_caseD_e3:
        puVar2 = (ushort *)0x1;
switchD_080097d8_caseD_e4:
        param_3 = (ushort *)0x22;
switchD_080097d8_caseD_e5:
        param_3 = (ushort *)~(uint)param_3;
switchD_080097d8_caseD_e6:
        puVar4[5] = (ushort)param_3;
      }
switchD_080097d8_caseD_e7:
      puVar7 = (ushort *)(uint)puVar4[6];
switchD_080097d8_caseD_e8:
      param_3 = (ushort *)0xcbc;
switchD_080097d8_caseD_e9:
      bVar10 = puVar7 == param_3;
switchD_080097d8_caseD_ea:
      if (!bVar10) {
switchD_080097d8_caseD_eb:
        puVar2 = (ushort *)0x1;
switchD_080097d8_caseD_ec:
        puVar4[6] = (ushort)param_3;
      }
switchD_080097d8_caseD_ed:
      puVar7 = (ushort *)(uint)puVar4[7];
switchD_080097d8_caseD_ee:
      param_3 = (ushort *)0xcd;
switchD_080097d8_caseD_ef:
      param_3 = (ushort *)((int)param_3 << 4);
switchD_080097d8_caseD_f0:
      bVar10 = puVar7 == param_3;
switchD_080097d8_caseD_f1:
      if (!bVar10) {
switchD_080097d8_caseD_f2:
        puVar2 = (ushort *)0x1;
switchD_080097d8_caseD_f3:
        puVar4[7] = (ushort)param_3;
      }
switchD_080097d8_caseD_f4:
      puVar7 = (ushort *)&MemManage;
switchD_080097d8_caseD_f5:
      puVar7 = (ushort *)(int)*(short *)((int)puVar4 + (int)puVar7);
switchD_080097d8_caseD_f6:
      param_3 = (ushort *)0xac8;
switchD_080097d8_caseD_f7:
      bVar10 = puVar7 == param_3;
switchD_080097d8_caseD_f8:
      if (!bVar10) {
switchD_080097d8_caseD_f9:
        puVar2 = (ushort *)0x1;
switchD_080097d8_caseD_fa:
        puVar4[8] = (ushort)param_3;
      }
switchD_080097d8_caseD_fb:
      puVar7 = (ushort *)&DAT_00000012;
switchD_080097d8_caseD_fc:
      param_3 = (ushort *)0xac8;
switchD_080097d8_caseD_fd:
      puVar7 = (ushort *)(int)*(short *)((int)puVar4 + (int)puVar7);
switchD_080097d8_caseD_fe:
      param_3 = param_3 + -0x41;
switchD_080097d8_caseD_ff:
      bVar10 = puVar7 == param_3;
switchD_080098ca_caseD_87:
      if (!bVar10) {
switchD_080098ca_caseD_88:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_89:
        puVar4[9] = (ushort)param_3;
      }
switchD_080098ca_caseD_8a:
      puVar7 = (ushort *)(uint)puVar4[10];
switchD_080098ca_caseD_8b:
      param_3 = (ushort *)0xe2e;
switchD_080098ca_caseD_8c:
      bVar10 = puVar7 == param_3;
switchD_080098ca_caseD_8d:
      if (!bVar10) {
switchD_080098ca_caseD_8e:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_8f:
        puVar4[10] = (ushort)param_3;
      }
switchD_080098ca_caseD_90:
      puVar7 = (ushort *)&DAT_00000016;
switchD_080098ca_caseD_91:
      param_3 = (ushort *)0xcbc;
switchD_080098ca_caseD_92:
      puVar7 = (ushort *)(int)*(short *)((int)puVar4 + (int)puVar7);
switchD_080098ca_caseD_93:
      param_3 = param_3 + 0x3c;
switchD_080098ca_caseD_94:
      bVar10 = puVar7 == param_3;
switchD_080098ca_caseD_95:
      if (!bVar10) {
switchD_080098ca_caseD_96:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_97:
        puVar4[0xb] = (ushort)param_3;
      }
switchD_080098ca_caseD_98:
      puVar7 = (ushort *)&UsageFault;
switchD_080098ca_caseD_99:
      param_3 = (ushort *)0xac8;
switchD_080098ca_caseD_9a:
      puVar7 = (ushort *)(int)*(short *)((int)puVar4 + (int)puVar7);
switchD_080098ca_caseD_9b:
      param_3 = param_3 + -0x73;
switchD_080098ca_caseD_9c:
      bVar10 = puVar7 == param_3;
switchD_080098ca_caseD_9d:
      if (!bVar10) {
switchD_080098ca_caseD_9e:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_9f:
        puVar4[0xc] = (ushort)param_3;
      }
switchD_080098ca_caseD_a0:
      puVar4 = &DAT_20006466;
switchD_080098ca_caseD_a1:
      param_3 = (ushort *)0x73;
switchD_080098ca_caseD_a2:
      puVar4 = puVar4 + 0x18;
switchD_080098ca_caseD_a3:
      puVar7 = (ushort *)(uint)puVar4[0xb];
switchD_080098ca_caseD_a4:
      param_3 = (ushort *)((int)param_3 << 5);
switchD_080098ca_caseD_a5:
      bVar10 = puVar7 == param_3;
switchD_080098ca_caseD_a6:
      if (!bVar10) {
switchD_080098ca_caseD_a7:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_a8:
        puVar4[0xb] = (ushort)param_3;
      }
switchD_080098ca_caseD_a9:
      puVar7 = (ushort *)&DAT_0000001a;
switchD_080098ca_caseD_aa:
      puVar7 = (ushort *)(int)*(short *)((int)puVar4 + (int)puVar7);
switchD_080098ca_caseD_ab:
      param_3 = (ushort *)0x97e;
switchD_080098ca_caseD_ac:
      bVar10 = puVar7 == param_3;
switchD_080098ca_caseD_ad:
      if (!bVar10) {
switchD_080098ca_caseD_ae:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_af:
        puVar4[0xd] = (ushort)param_3;
      }
switchD_080098ca_caseD_b0:
      param_3 = (ushort *)&HardFault;
switchD_080098ca_caseD_b1:
      param_3 = (ushort *)(int)*(short *)((int)puVar4 + (int)param_3);
switchD_080098ca_caseD_b2:
      bVar10 = param_3 == (ushort *)0xffffff9c;
switchD_080098ca_caseD_b3:
      if (!bVar10) {
switchD_080098ca_caseD_b4:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_b5:
        param_3 = (ushort *)0x63;
switchD_080098ca_caseD_b6:
        param_3 = (ushort *)~(uint)param_3;
switchD_080098ca_caseD_b7:
        puVar4[6] = (ushort)param_3;
      }
switchD_080098ca_caseD_b8:
      puVar4 = (ushort *)&DAT_20000304;
switchD_080098ca_caseD_b9:
      param_3 = (ushort *)&BusFault;
switchD_080098ca_caseD_ba:
      puVar7 = (ushort *)(uint)(byte)*puVar4;
switchD_080098ca_caseD_bb:
      bVar10 = puVar7 == (ushort *)&BusFault;
switchD_080098ca_caseD_bc:
      if (!bVar10) {
switchD_080098ca_caseD_bd:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_be:
        *(byte *)puVar4 = (byte)param_3;
      }
switchD_080098ca_caseD_bf:
      puVar7 = (ushort *)(uint)*(byte *)((int)puVar4 + 1);
switchD_080098ca_caseD_c0:
      puVar8 = (ushort *)0x50;
switchD_080098ca_caseD_c1:
      bVar10 = puVar7 == (ushort *)0x50;
switchD_080098ca_caseD_c2:
      if (!bVar10) {
switchD_080098ca_caseD_c3:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_c4:
        *(byte *)((int)puVar4 + 1) = (byte)puVar8;
      }
switchD_080098ca_caseD_c5:
      puVar9 = (ushort *)(uint)(byte)puVar4[1];
switchD_080098ca_caseD_c6:
      puVar7 = (ushort *)0x1e;
switchD_080098ca_caseD_c7:
      bVar10 = puVar9 == (ushort *)0x1e;
switchD_080098ca_caseD_c8:
      if (!bVar10) {
switchD_080098ca_caseD_c9:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_ca:
        *(byte *)(puVar4 + 1) = (byte)puVar7;
      }
switchD_080098ca_caseD_cb:
      puVar9 = (ushort *)(uint)*(byte *)((int)puVar4 + 3);
switchD_080098ca_caseD_cc:
      bVar10 = puVar9 == (ushort *)0x50;
switchD_080098ca_caseD_cd:
      if (!bVar10) {
switchD_080098ca_caseD_ce:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_cf:
        *(byte *)((int)puVar4 + 3) = (byte)puVar8;
      }
switchD_080098ca_caseD_d0:
      puVar8 = (ushort *)(uint)(byte)puVar4[2];
switchD_080098ca_caseD_d1:
      bVar10 = puVar8 == (ushort *)0x1e;
switchD_080098ca_caseD_d2:
      if (!bVar10) {
switchD_080098ca_caseD_d3:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_d4:
        *(byte *)(puVar4 + 2) = (byte)puVar7;
      }
switchD_080098ca_caseD_d5:
      puVar7 = (ushort *)(uint)*(byte *)((int)puVar4 + 5);
switchD_080098ca_caseD_d6:
      bVar10 = puVar7 == (ushort *)&BusFault;
switchD_080098ca_caseD_d7:
      if (!bVar10) {
switchD_080098ca_caseD_d8:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_d9:
        *(byte *)((int)puVar4 + 5) = (byte)param_3;
      }
switchD_080098ca_caseD_da:
      param_3 = (ushort *)(uint)(byte)puVar4[3];
switchD_080098ca_caseD_db:
      bVar10 = param_3 == (ushort *)0x3;
switchD_080098ca_caseD_dc:
      if (!bVar10) {
switchD_080098ca_caseD_dd:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_de:
        param_3 = (ushort *)0x3;
switchD_080098ca_caseD_df:
        *(byte *)(puVar4 + 3) = (byte)param_3;
      }
switchD_080098ca_caseD_e0:
      param_3 = (ushort *)(uint)*(byte *)((int)puVar4 + 7);
switchD_080098ca_caseD_e1:
      bVar10 = param_3 == (ushort *)&Reserved3;
switchD_080098ca_caseD_e2:
      if (!bVar10) {
switchD_080098ca_caseD_e3:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_e4:
        param_3 = (ushort *)&Reserved3;
switchD_080098ca_caseD_e5:
        *(byte *)((int)puVar4 + 7) = (byte)param_3;
      }
switchD_080098ca_caseD_e6:
      puVar4 = (ushort *)&DAT_200001c8;
switchD_080098ca_caseD_e7:
      param_3 = (ushort *)(uint)(byte)puVar4[1];
switchD_080098ca_caseD_e8:
      bVar10 = param_3 == (ushort *)0xa;
switchD_080098ca_caseD_e9:
      if (!bVar10) {
switchD_080098ca_caseD_ea:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_eb:
        param_3 = (ushort *)0xa;
switchD_080098ca_caseD_ec:
        *(byte *)(puVar4 + 1) = (byte)param_3;
      }
switchD_080098ca_caseD_ed:
      puVar4 = &DAT_200002d4;
switchD_080098ca_caseD_ee:
      param_3 = (ushort *)(uint)*puVar4;
switchD_080098ca_caseD_ef:
      bVar10 = param_3 == (ushort *)0x64;
switchD_080098ca_caseD_f0:
      if (!bVar10) {
switchD_080098ca_caseD_f1:
        puVar2 = (ushort *)0x1;
switchD_080098ca_caseD_f2:
        param_3 = (ushort *)0x64;
switchD_080098ca_caseD_f3:
        *puVar4 = (ushort)param_3;
      }
      goto switchD_080098ca_caseD_f4;
    case 0x59:
      goto switchD_080097d8_caseD_d2;
    case 0x5a:
      goto switchD_080097d8_caseD_d3;
    case 0x5b:
      goto switchD_080097d8_caseD_d4;
    case 0x5c:
      goto switchD_080097d8_caseD_d5;
    case 0x5d:
      goto switchD_080097d8_caseD_d6;
    case 0x5e:
      goto switchD_080097d8_caseD_d7;
    case 0x5f:
      goto switchD_080097d8_caseD_d8;
    case 0x60:
      goto switchD_080097d8_caseD_d9;
    case 0x61:
      goto switchD_080097d8_caseD_da;
    case 0x62:
      goto switchD_080097d8_caseD_db;
    case 99:
      goto switchD_080097d8_caseD_dc;
    case 100:
      goto switchD_080097d8_caseD_dd;
    case 0x65:
      goto switchD_080097d8_caseD_de;
    case 0x66:
      goto switchD_080097d8_caseD_df;
    case 0x67:
      goto switchD_080097d8_caseD_e0;
    case 0x68:
      goto switchD_080097d8_caseD_e1;
    case 0x69:
      goto switchD_080097d8_caseD_e2;
    case 0x6a:
      goto switchD_080097d8_caseD_e3;
    case 0x6b:
      goto switchD_080097d8_caseD_e4;
    case 0x6c:
      goto switchD_080097d8_caseD_e5;
    case 0x6d:
      goto switchD_080097d8_caseD_e6;
    case 0x6e:
      goto switchD_080097d8_caseD_e7;
    case 0x6f:
      goto switchD_080097d8_caseD_e8;
    case 0x70:
      goto switchD_080097d8_caseD_e9;
    case 0x71:
      goto switchD_080097d8_caseD_ea;
    case 0x72:
      goto switchD_080097d8_caseD_eb;
    case 0x73:
      goto switchD_080097d8_caseD_ec;
    case 0x74:
      goto switchD_080097d8_caseD_ed;
    case 0x75:
      goto switchD_080097d8_caseD_ee;
    case 0x76:
      goto switchD_080097d8_caseD_ef;
    case 0x77:
      goto switchD_080097d8_caseD_f0;
    case 0x78:
      goto switchD_080097d8_caseD_f1;
    case 0x79:
      goto switchD_080097d8_caseD_f2;
    case 0x7a:
      goto switchD_080097d8_caseD_f3;
    case 0x7b:
      goto switchD_080097d8_caseD_f4;
    case 0x7c:
      goto switchD_080097d8_caseD_f5;
    case 0x7d:
      goto switchD_080097d8_caseD_f6;
    case 0x7e:
      goto switchD_080097d8_caseD_f7;
    case 0x7f:
      goto switchD_080097d8_caseD_f8;
    case 0x80:
      goto switchD_080097d8_caseD_f9;
    case 0x81:
      goto switchD_080097d8_caseD_fa;
    case 0x82:
      goto switchD_080097d8_caseD_fb;
    case 0x83:
      goto switchD_080097d8_caseD_fc;
    case 0x84:
      goto switchD_080097d8_caseD_fd;
    case 0x85:
      goto switchD_080097d8_caseD_fe;
    case 0x86:
      goto switchD_080097d8_caseD_ff;
    case 0x87:
      goto switchD_080098ca_caseD_87;
    case 0x88:
      goto switchD_080098ca_caseD_88;
    case 0x89:
      goto switchD_080098ca_caseD_89;
    case 0x8a:
      goto switchD_080098ca_caseD_8a;
    case 0x8b:
      goto switchD_080098ca_caseD_8b;
    case 0x8c:
      goto switchD_080098ca_caseD_8c;
    case 0x8d:
      goto switchD_080098ca_caseD_8d;
    case 0x8e:
      goto switchD_080098ca_caseD_8e;
    case 0x8f:
      goto switchD_080098ca_caseD_8f;
    case 0x90:
      goto switchD_080098ca_caseD_90;
    case 0x91:
      goto switchD_080098ca_caseD_91;
    case 0x92:
      goto switchD_080098ca_caseD_92;
    case 0x93:
      goto switchD_080098ca_caseD_93;
    case 0x94:
      goto switchD_080098ca_caseD_94;
    case 0x95:
      goto switchD_080098ca_caseD_95;
    case 0x96:
      goto switchD_080098ca_caseD_96;
    case 0x97:
      goto switchD_080098ca_caseD_97;
    case 0x98:
      goto switchD_080098ca_caseD_98;
    case 0x99:
      goto switchD_080098ca_caseD_99;
    case 0x9a:
      goto switchD_080098ca_caseD_9a;
    case 0x9b:
      goto switchD_080098ca_caseD_9b;
    case 0x9c:
      goto switchD_080098ca_caseD_9c;
    case 0x9d:
      goto switchD_080098ca_caseD_9d;
    case 0x9e:
      goto switchD_080098ca_caseD_9e;
    case 0x9f:
      goto switchD_080098ca_caseD_9f;
    case 0xa0:
      goto switchD_080098ca_caseD_a0;
    case 0xa1:
      goto switchD_080098ca_caseD_a1;
    case 0xa2:
      goto switchD_080098ca_caseD_a2;
    case 0xa3:
      goto switchD_080098ca_caseD_a3;
    case 0xa4:
      goto switchD_080098ca_caseD_a4;
    case 0xa5:
      goto switchD_080098ca_caseD_a5;
    case 0xa6:
      goto switchD_080098ca_caseD_a6;
    case 0xa7:
      goto switchD_080098ca_caseD_a7;
    case 0xa8:
      goto switchD_080098ca_caseD_a8;
    case 0xa9:
      goto switchD_080098ca_caseD_a9;
    case 0xaa:
      goto switchD_080098ca_caseD_aa;
    case 0xab:
      goto switchD_080098ca_caseD_ab;
    case 0xac:
      goto switchD_080098ca_caseD_ac;
    case 0xad:
      goto switchD_080098ca_caseD_ad;
    case 0xae:
      goto switchD_080098ca_caseD_ae;
    case 0xaf:
      goto switchD_080098ca_caseD_af;
    case 0xb0:
      goto switchD_080098ca_caseD_b0;
    case 0xb1:
      goto switchD_080098ca_caseD_b1;
    case 0xb2:
      goto switchD_080098ca_caseD_b2;
    case 0xb3:
      goto switchD_080098ca_caseD_b3;
    case 0xb4:
      goto switchD_080098ca_caseD_b4;
    case 0xb5:
      goto switchD_080098ca_caseD_b5;
    case 0xb6:
      goto switchD_080098ca_caseD_b6;
    case 0xb7:
      goto switchD_080098ca_caseD_b7;
    case 0xb8:
      goto switchD_080098ca_caseD_b8;
    case 0xb9:
      goto switchD_080098ca_caseD_b9;
    case 0xba:
      goto switchD_080098ca_caseD_ba;
    case 0xbb:
      goto switchD_080098ca_caseD_bb;
    case 0xbc:
      goto switchD_080098ca_caseD_bc;
    case 0xbd:
      goto switchD_080098ca_caseD_bd;
    case 0xbe:
      goto switchD_080098ca_caseD_be;
    case 0xbf:
      goto switchD_080098ca_caseD_bf;
    case 0xc0:
      goto switchD_080098ca_caseD_c0;
    case 0xc1:
      goto switchD_080098ca_caseD_c1;
    case 0xc2:
      goto switchD_080098ca_caseD_c2;
    case 0xc3:
      goto switchD_080098ca_caseD_c3;
    case 0xc4:
      goto switchD_080098ca_caseD_c4;
    case 0xc5:
      goto switchD_080098ca_caseD_c5;
    case 0xc6:
      goto switchD_080098ca_caseD_c6;
    case 199:
      goto switchD_080098ca_caseD_c7;
    case 200:
      goto switchD_080098ca_caseD_c8;
    case 0xc9:
      goto switchD_080098ca_caseD_c9;
    case 0xca:
      goto switchD_080098ca_caseD_ca;
    case 0xcb:
      goto switchD_080098ca_caseD_cb;
    case 0xcc:
      goto switchD_080098ca_caseD_cc;
    case 0xcd:
      goto switchD_080098ca_caseD_cd;
    case 0xce:
      goto switchD_080098ca_caseD_ce;
    case 0xcf:
      goto switchD_080098ca_caseD_cf;
    case 0xd0:
      goto switchD_080098ca_caseD_d0;
    case 0xd1:
      goto switchD_080098ca_caseD_d1;
    case 0xd2:
      goto switchD_080098ca_caseD_d2;
    case 0xd3:
      goto switchD_080098ca_caseD_d3;
    case 0xd4:
      goto switchD_080098ca_caseD_d4;
    case 0xd5:
      goto switchD_080098ca_caseD_d5;
    case 0xd6:
      goto switchD_080098ca_caseD_d6;
    case 0xd7:
      goto switchD_080098ca_caseD_d7;
    case 0xd8:
      goto switchD_080098ca_caseD_d8;
    case 0xd9:
      goto switchD_080098ca_caseD_d9;
    case 0xda:
      goto switchD_080098ca_caseD_da;
    case 0xdb:
      goto switchD_080098ca_caseD_db;
    case 0xdc:
      goto switchD_080098ca_caseD_dc;
    case 0xdd:
      goto switchD_080098ca_caseD_dd;
    case 0xde:
      goto switchD_080098ca_caseD_de;
    case 0xdf:
      goto switchD_080098ca_caseD_df;
    case 0xe0:
      goto switchD_080098ca_caseD_e0;
    case 0xe1:
      goto switchD_080098ca_caseD_e1;
    case 0xe2:
      goto switchD_080098ca_caseD_e2;
    case 0xe3:
      goto switchD_080098ca_caseD_e3;
    case 0xe4:
      goto switchD_080098ca_caseD_e4;
    case 0xe5:
      goto switchD_080098ca_caseD_e5;
    case 0xe6:
      goto switchD_080098ca_caseD_e6;
    case 0xe7:
      goto switchD_080098ca_caseD_e7;
    case 0xe8:
      goto switchD_080098ca_caseD_e8;
    case 0xe9:
      goto switchD_080098ca_caseD_e9;
    case 0xea:
      goto switchD_080098ca_caseD_ea;
    case 0xeb:
      goto switchD_080098ca_caseD_eb;
    case 0xec:
      goto switchD_080098ca_caseD_ec;
    case 0xed:
      goto switchD_080098ca_caseD_ed;
    case 0xee:
      goto switchD_080098ca_caseD_ee;
    case 0xef:
      goto switchD_080098ca_caseD_ef;
    case 0xf0:
      goto switchD_080098ca_caseD_f0;
    case 0xf1:
      goto switchD_080098ca_caseD_f1;
    case 0xf2:
      goto switchD_080098ca_caseD_f2;
    case 0xf3:
      goto switchD_080098ca_caseD_f3;
    case 0xf4:
      goto switchD_080098ca_caseD_f4;
    case 0xf5:
      goto switchD_080098ca_caseD_f5;
    case 0xf6:
      goto switchD_080098ca_caseD_f6;
    case 0xf7:
      goto switchD_080098ca_caseD_f7;
    case 0xf8:
      goto switchD_080098ca_caseD_f8;
    case 0xf9:
switchD_080098ca_caseD_f9:
      *puVar4 = (ushort)puVar2;
      break;
    case 0xfa:
      break;
    case 0xfb:
      *(uint *)(puVar8 + 0x22) = unaff_r6;
    case 0xfc:
switchD_080098ca_caseD_fd:
switchD_080098ca_caseD_fe:
switchD_080098ca_caseD_ff:
      uVar3 = 0;
      if (0x4b0 < DAT_20006466 - 0xce4) {
        uVar3 = 2;
        DAT_20006466 = 0x1090;
      }
      if (0x640 < DAT_20006468 - 2000) {
        uVar3 = 2;
        DAT_20006468 = 3000;
      }
      if (0xa6a < DAT_2000646a - 6000) {
        uVar3 = 2;
        DAT_2000646a = 0x2120;
      }
      if (2000 < DAT_2000646c - 4000) {
        uVar3 = 2;
        DAT_2000646c = 6000;
      }
      if (0x4b0 < DAT_20006496 - 0xce4) {
        uVar3 = 2;
        DAT_20006496 = 0x109a;
      }
      if (0x640 < DAT_20006498 - 2000) {
        uVar3 = 2;
        DAT_20006498 = 0x9c4;
      }
      if (0xa6a < DAT_2000649a - 6000) {
        uVar3 = 2;
        DAT_2000649a = 0x2198;
      }
      if (2000 < DAT_2000649c - 4000) {
        uVar3 = 2;
        DAT_2000649c = 0x12c0;
      }
      if (10 < DAT_2000649e) {
        uVar3 = 2;
        DAT_2000649e = 7;
      }
      if (0x3b < (int)DAT_200064a0 + 0x3cU) {
        uVar3 = 2;
        DAT_200064a0 = -0x28;
      }
      if (0x316 < DAT_200064a4 - 0xab4) {
        uVar3 = 2;
        DAT_200064a4 = 0xcd0;
      }
      if (0x316 < DAT_200064a6 - 0xab4) {
        uVar3 = 2;
        DAT_200064a6 = 0xd02;
      }
      if (600 < (int)DAT_200064a8 - 0xa46U) {
        uVar3 = 2;
        DAT_200064a8 = 0xaa0;
      }
      if (0x44c < (int)DAT_200064aa - 0x97eU) {
        uVar3 = 2;
        DAT_200064aa = 0x9e2;
      }
      if (1000 < (int)DAT_200064ae - 0xaaaU) {
        uVar3 = 2;
        DAT_200064ae = 0xd66;
      }
      if (3000 < DAT_200001a8 - 2000) {
        uVar3 = 2;
        DAT_200001a8 = 0xed8;
      }
      if (0x5a < DAT_200001aa - 10) {
        uVar3 = 2;
        DAT_200001aa = 0x32;
      }
      if (0xd05 < DAT_200002d6 - 0x14d5) {
        uVar3 = 2;
        DAT_200002d6 = 0x2120;
      }
      if (3000 < DAT_20000334 - 2000) {
        uVar3 = 2;
        DAT_20000334 = 0x9c4;
      }
      return CONCAT44(&DAT_20000334,uVar3);
    case 0xfd:
      goto switchD_080098ca_caseD_fd;
    case 0xfe:
      goto switchD_080098ca_caseD_fe;
    case 0xff:
      goto switchD_080098ca_caseD_ff;
    }
    goto switchD_080098ca_caseD_fa;
  case 0x74:
    goto switchD_080097d8_caseD_74;
  case 0x75:
    bVar11 = 0x80098c9 < unaff_r7;
    goto switchD_080097d8_caseD_76;
  case 0x77:
    goto switchD_080097d8_caseD_77;
  case 0x78:
  case 0x79:
    goto switchD_080097d8_caseD_79;
  case 0x7a:
    goto switchD_080097d8_caseD_7a;
  case 0x7b:
    goto switchD_080097d8_caseD_7b;
  case 0x7c:
    goto switchD_080097d8_caseD_7c;
  case 0x7d:
    goto switchD_080097d8_caseD_7d;
  case 0x7e:
    goto switchD_080097d8_caseD_7e;
  case 0x7f:
    goto switchD_080097d8_caseD_7f;
  case 0x80:
    goto switchD_080097d8_caseD_80;
  case 0x81:
    goto switchD_080097d8_caseD_81;
  case 0x82:
    goto switchD_080097d8_caseD_82;
  case 0x83:
    goto switchD_080097d8_caseD_83;
  case 0x84:
    goto switchD_080097d8_caseD_84;
  case 0x85:
    goto switchD_080097d8_caseD_85;
  case 0x86:
    goto switchD_080097d8_caseD_86;
  case 0x87:
    goto switchD_080097d8_caseD_87;
  case 0x88:
    goto switchD_080097d8_caseD_88;
  case 0x89:
    goto switchD_080097d8_caseD_89;
  case 0x8a:
    goto switchD_080097d8_caseD_8a;
  case 0x8b:
    goto switchD_080097d8_caseD_8b;
  case 0x8c:
    goto switchD_080097d8_caseD_8c;
  case 0x8d:
    goto switchD_080097d8_caseD_8d;
  case 0x8e:
    goto switchD_080097d8_caseD_8e;
  case 0x8f:
    goto switchD_080097d8_caseD_8f;
  case 0x90:
    goto switchD_080097d8_caseD_90;
  case 0x91:
    goto switchD_080097d8_caseD_91;
  case 0x92:
    goto switchD_080097d8_caseD_92;
  case 0x93:
    goto switchD_080097d8_caseD_93;
  case 0x94:
    goto switchD_080097d8_caseD_94;
  case 0x95:
    goto switchD_080097d8_caseD_95;
  case 0x96:
    goto switchD_080097d8_caseD_96;
  case 0x97:
    goto switchD_080097d8_caseD_97;
  case 0x98:
    goto switchD_080097d8_caseD_98;
  case 0x99:
    goto switchD_080097d8_caseD_99;
  case 0x9a:
    goto switchD_080097d8_caseD_9a;
  case 0x9b:
    goto switchD_080097d8_caseD_9b;
  case 0x9c:
    goto switchD_080097d8_caseD_9c;
  case 0x9d:
    goto switchD_080097d8_caseD_9d;
  case 0x9e:
    goto switchD_080097d8_caseD_9e;
  case 0x9f:
    goto switchD_080097d8_caseD_9f;
  case 0xa0:
    goto switchD_080097d8_caseD_a0;
  case 0xa1:
    goto switchD_080097d8_caseD_a1;
  case 0xa2:
    goto switchD_080097d8_caseD_a2;
  case 0xa3:
    goto switchD_080097d8_caseD_a3;
  case 0xa4:
    goto switchD_080097d8_caseD_a4;
  case 0xa5:
    goto switchD_080097d8_caseD_a5;
  case 0xa6:
    goto switchD_080097d8_caseD_a6;
  case 0xa7:
    goto switchD_080097d8_caseD_a7;
  case 0xa8:
    goto switchD_080097d8_caseD_a8;
  case 0xa9:
    goto switchD_080097d8_caseD_a9;
  case 0xaa:
    goto switchD_080097d8_caseD_aa;
  case 0xab:
    goto switchD_080097d8_caseD_ab;
  case 0xac:
    goto switchD_080097d8_caseD_ac;
  case 0xad:
    goto switchD_080097d8_caseD_ad;
  case 0xae:
    goto switchD_080097d8_caseD_ae;
  case 0xaf:
    goto switchD_080097d8_caseD_af;
  case 0xb0:
    goto switchD_080097d8_caseD_b0;
  case 0xb1:
    goto switchD_080097d8_caseD_b1;
  case 0xb2:
    goto switchD_080097d8_caseD_b2;
  case 0xb3:
    goto switchD_080097d8_caseD_b3;
  case 0xb4:
    goto switchD_080097d8_caseD_b4;
  case 0xb5:
    goto switchD_080097d8_caseD_b5;
  case 0xb6:
    goto switchD_080097d8_caseD_b6;
  case 0xb7:
    goto switchD_080097d8_caseD_b7;
  case 0xb8:
    goto switchD_080097d8_caseD_b8;
  case 0xb9:
    goto switchD_080097d8_caseD_b9;
  case 0xba:
    goto switchD_080097d8_caseD_ba;
  case 0xbb:
    goto switchD_080097d8_caseD_bb;
  case 0xbc:
    goto switchD_080097d8_caseD_bc;
  case 0xbd:
    goto switchD_080097d8_caseD_bd;
  case 0xbe:
    goto switchD_080097d8_caseD_be;
  case 0xbf:
    goto switchD_080097d8_caseD_bf;
  case 0xc0:
    goto switchD_080097d8_caseD_c0;
  case 0xc1:
    goto switchD_080097d8_caseD_c1;
  case 0xc2:
    goto switchD_080097d8_caseD_c2;
  case 0xc3:
    goto switchD_080097d8_caseD_c3;
  case 0xc4:
    goto switchD_080097d8_caseD_c4;
  case 0xc5:
    goto switchD_080097d8_caseD_c5;
  case 0xc6:
    goto switchD_080097d8_caseD_c6;
  case 199:
    goto switchD_080097d8_caseD_c7;
  case 200:
    goto switchD_080097d8_caseD_c8;
  case 0xc9:
    goto switchD_080097d8_caseD_c9;
  case 0xca:
    goto switchD_080097d8_caseD_ca;
  case 0xcb:
    goto switchD_080097d8_caseD_cb;
  case 0xcc:
    goto switchD_080097d8_caseD_cc;
  case 0xcd:
    goto switchD_080097d8_caseD_cd;
  case 0xce:
    goto switchD_080097d8_caseD_ce;
  case 0xcf:
    goto switchD_080097d8_caseD_cf;
  case 0xd0:
    goto switchD_080097d8_caseD_d0;
  case 0xd1:
    goto switchD_080097d8_caseD_d1;
  case 0xd2:
    goto switchD_080097d8_caseD_d2;
  case 0xd3:
    goto switchD_080097d8_caseD_d3;
  case 0xd4:
    goto switchD_080097d8_caseD_d4;
  case 0xd5:
    goto switchD_080097d8_caseD_d5;
  case 0xd6:
    goto switchD_080097d8_caseD_d6;
  case 0xd7:
    goto switchD_080097d8_caseD_d7;
  case 0xd8:
    goto switchD_080097d8_caseD_d8;
  case 0xd9:
    goto switchD_080097d8_caseD_d9;
  case 0xda:
    goto switchD_080097d8_caseD_da;
  case 0xdb:
    goto switchD_080097d8_caseD_db;
  case 0xdc:
    goto switchD_080097d8_caseD_dc;
  case 0xdd:
    goto switchD_080097d8_caseD_dd;
  case 0xde:
    goto switchD_080097d8_caseD_de;
  case 0xdf:
    goto switchD_080097d8_caseD_df;
  case 0xe0:
    goto switchD_080097d8_caseD_e0;
  case 0xe1:
    goto switchD_080097d8_caseD_e1;
  case 0xe2:
    goto switchD_080097d8_caseD_e2;
  case 0xe3:
    goto switchD_080097d8_caseD_e3;
  case 0xe4:
    goto switchD_080097d8_caseD_e4;
  case 0xe5:
    goto switchD_080097d8_caseD_e5;
  case 0xe6:
    goto switchD_080097d8_caseD_e6;
  case 0xe7:
    goto switchD_080097d8_caseD_e7;
  case 0xe8:
    goto switchD_080097d8_caseD_e8;
  case 0xe9:
    goto switchD_080097d8_caseD_e9;
  case 0xea:
    goto switchD_080097d8_caseD_ea;
  case 0xeb:
    goto switchD_080097d8_caseD_eb;
  case 0xec:
    goto switchD_080097d8_caseD_ec;
  case 0xed:
    goto switchD_080097d8_caseD_ed;
  case 0xee:
    goto switchD_080097d8_caseD_ee;
  case 0xef:
    goto switchD_080097d8_caseD_ef;
  case 0xf0:
    goto switchD_080097d8_caseD_f0;
  case 0xf1:
    goto switchD_080097d8_caseD_f1;
  case 0xf2:
    goto switchD_080097d8_caseD_f2;
  case 0xf3:
    goto switchD_080097d8_caseD_f3;
  case 0xf4:
    goto switchD_080097d8_caseD_f4;
  case 0xf5:
    goto switchD_080097d8_caseD_f5;
  case 0xf6:
    goto switchD_080097d8_caseD_f6;
  case 0xf7:
    goto switchD_080097d8_caseD_f7;
  case 0xf8:
    goto switchD_080097d8_caseD_f8;
  case 0xf9:
    goto switchD_080097d8_caseD_f9;
  case 0xfa:
    goto switchD_080097d8_caseD_fa;
  case 0xfb:
    goto switchD_080097d8_caseD_fb;
  case 0xfc:
    goto switchD_080097d8_caseD_fc;
  case 0xfd:
    goto switchD_080097d8_caseD_fd;
  case 0xfe:
    goto switchD_080097d8_caseD_fe;
  case 0xff:
    goto switchD_080097d8_caseD_ff;
  }
  puVar2 = (ushort *)FUN_08004464(puVar2,puVar4);
switchD_080097d8_caseD_64:
  puVar4 = puVar8;
switchD_080097d8_caseD_65:
  puVar2 = (ushort *)FUN_08014100(puVar2,puVar4);
switchD_080097d8_caseD_67:
  puVar4 = (ushort *)0x449f4000;
switchD_080097d8_caseD_68:
  puVar2 = (ushort *)FUN_08014100(puVar2,puVar4);
switchD_080097d8_caseD_6a:
  puVar4 = (ushort *)0x43890000;
switchD_080097d8_caseD_6b:
  FUN_08004464(puVar2,puVar4);
switchD_080097d8_caseD_6d:
  puVar2 = (ushort *)FUN_08004610();
switchD_080097d8_caseD_6f:
  puVar4 = &DAT_2000638c;
switchD_080097d8_caseD_70:
  *puVar4 = (ushort)puVar2;
switchD_080097d8_caseD_71:
  return *(ulonglong *)ppuVar12;
switchD_080098ca_caseD_f4:
  puVar4 = &DAT_20000336;
switchD_080098ca_caseD_f5:
  param_3 = (ushort *)(uint)*puVar4;
switchD_080098ca_caseD_f6:
  bVar10 = param_3 == (ushort *)0x1;
switchD_080098ca_caseD_f7:
  if (!bVar10) {
switchD_080098ca_caseD_f8:
    puVar2 = (ushort *)0x1;
    goto switchD_080098ca_caseD_f9;
  }
switchD_080098ca_caseD_fa:
  return CONCAT44(puVar4,puVar2);
}



/* ==== 08009870 caseD_4a ==== */

void switchD_080097d8::caseD_4a(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040060) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 080098d4 caseD_7c ==== */

void switchD_080097d8::caseD_7c(int param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = param_1 * 0x7a;
  (&DAT_200063ec)[iVar1] = 0;
  (&DAT_200063ed)[iVar1] = 0;
  DAT_200063ed = DAT_200063ed + DAT_200001e0;
  for (uVar2 = 0; uVar2 < (byte)(&DAT_200063ed)[iVar1]; uVar2 = uVar2 + 1 & 0xff) {
    *(undefined2 *)(&DAT_200063ec + uVar2 * 2 + iVar1 + 2) = 0;
  }
  (&DAT_2000642e)[iVar1] = 8;
  uVar2 = 0;
  do {
    if (uVar2 < 4) {
      *(undefined2 *)(&DAT_200063ec + uVar2 * 2 + iVar1 + 0x44) = 0xaaa;
    }
    else {
      *(undefined2 *)(&DAT_200063ec + uVar2 * 2 + iVar1 + 0x44) = 0;
    }
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < (byte)(&DAT_2000642e)[iVar1]);
  (&DAT_20006444)[param_1 * 0x3d] = 0;
  (&DAT_20006446)[param_1 * 0x3d] = 0;
  (&DAT_20006448)[param_1 * 0x3d] = 0;
  (&DAT_2000644a)[iVar1] = 3;
  (&DAT_2000644c)[param_1 * 0x3d] = 0;
  (&DAT_2000644e)[param_1 * 0x3d] = 0;
  (&DAT_20006450)[param_1 * 0x3d] = 0;
  (&DAT_20006452)[iVar1] = 0;
  (&DAT_20006453)[iVar1] = 0;
  (&DAT_20006454)[iVar1] = 0;
  (&DAT_20006455)[iVar1] = 0;
  (&DAT_20006456)[iVar1] = 0;
  (&DAT_20006457)[iVar1] = 0;
  (&DAT_20006458)[iVar1] = 0;
  (&DAT_2000645a)[param_1 * 0x3d] = 0;
  DAT_2000638c = 0;
  return;
}



/* ==== 08009988 caseD_d6 ==== */

bool switchD_080097d8::caseD_d6(void)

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
  
  bVar1 = DAT_2000646e != 6;
  if (bVar1) {
    DAT_2000646e = 6;
  }
  bVar2 = DAT_20006470 != -0x23;
  if (bVar2) {
    DAT_20006470 = -0x23;
  }
  bVar3 = DAT_20006472 != 0xcbc;
  if (bVar3) {
    DAT_20006472 = 0xcbc;
  }
  bVar4 = DAT_20006474 != 0xcd0;
  if (bVar4) {
    DAT_20006474 = 0xcd0;
  }
  bVar5 = DAT_20006476 != 0xac8;
  if (bVar5) {
    DAT_20006476 = 0xac8;
  }
  bVar6 = DAT_20006478 != 0xa46;
  if (bVar6) {
    DAT_20006478 = 0xa46;
  }
  bVar7 = DAT_2000647a != 0xe2e;
  if (bVar7) {
    DAT_2000647a = 0xe2e;
  }
  bVar8 = DAT_2000647c != 0xd34;
  if (bVar8) {
    DAT_2000647c = 0xd34;
  }
  bVar9 = DAT_2000647e != 0x9e2;
  if (bVar9) {
    DAT_2000647e = 0x9e2;
  }
  bVar10 = DAT_200064ac != 0xe60;
  if (bVar10) {
    DAT_200064ac = 0xe60;
  }
  bVar11 = DAT_200064b0 != 0x97e;
  if (bVar11) {
    DAT_200064b0 = 0x97e;
  }
  bVar12 = DAT_200064a2 != -100;
  if (bVar12) {
    DAT_200064a2 = -100;
  }
  bVar13 = DAT_20000304 != '\x14';
  if (bVar13) {
    DAT_20000304 = '\x14';
  }
  bVar14 = DAT_20000305 != 'P';
  if (bVar14) {
    DAT_20000305 = 'P';
  }
  bVar15 = DAT_20000306 != '\x1e';
  if (bVar15) {
    DAT_20000306 = '\x1e';
  }
  bVar16 = DAT_20000307 != 'P';
  if (bVar16) {
    DAT_20000307 = 'P';
  }
  bVar17 = DAT_20000308 != '\x1e';
  if (bVar17) {
    DAT_20000308 = '\x1e';
  }
  bVar18 = DAT_20000309 != '\x14';
  if (bVar18) {
    DAT_20000309 = '\x14';
  }
  bVar19 = DAT_2000030a != '\x03';
  if (bVar19) {
    DAT_2000030a = '\x03';
  }
  bVar20 = DAT_2000030b != '$';
  if (bVar20) {
    DAT_2000030b = '$';
  }
  bVar21 = DAT_200001ca != '\n';
  if (bVar21) {
    DAT_200001ca = '\n';
  }
  bVar22 = DAT_200002d4 != 100;
  if (bVar22) {
    DAT_200002d4 = 100;
  }
  bVar23 = DAT_20000336 != 1;
  if (bVar23) {
    DAT_20000336 = 1;
  }
  return bVar23 || (bVar22 ||
                   (bVar21 ||
                   (bVar20 ||
                   (bVar19 ||
                   (bVar18 ||
                   (bVar17 ||
                   (bVar16 ||
                   (bVar15 ||
                   (bVar14 ||
                   (bVar13 ||
                   (bVar12 || (bVar11 || (bVar10 || (bVar9 || (bVar8 || (bVar7 || (bVar6 || (bVar5 || (bVar4 || (bVar3 || (bVar2 || bVar1)))))))))))))
                   ))))))));
}



/* ==== 08009ae8 FUN_08009ae8 ==== */

undefined4 FUN_08009ae8(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (0x4b0 < DAT_20006466 - 0xce4) {
    uVar1 = 2;
    DAT_20006466 = 0x1090;
  }
  if (0x640 < DAT_20006468 - 2000) {
    uVar1 = 2;
    DAT_20006468 = 3000;
  }
  if (0xa6a < DAT_2000646a - 6000) {
    uVar1 = 2;
    DAT_2000646a = 0x2120;
  }
  if (2000 < DAT_2000646c - 4000) {
    uVar1 = 2;
    DAT_2000646c = 6000;
  }
  if (0x4b0 < DAT_20006496 - 0xce4) {
    uVar1 = 2;
    DAT_20006496 = 0x109a;
  }
  if (0x640 < DAT_20006498 - 2000) {
    uVar1 = 2;
    DAT_20006498 = 0x9c4;
  }
  if (0xa6a < DAT_2000649a - 6000) {
    uVar1 = 2;
    DAT_2000649a = 0x2198;
  }
  if (2000 < DAT_2000649c - 4000) {
    uVar1 = 2;
    DAT_2000649c = 0x12c0;
  }
  if (10 < DAT_2000649e) {
    uVar1 = 2;
    DAT_2000649e = 7;
  }
  if (0x3b < (int)DAT_200064a0 + 0x3cU) {
    uVar1 = 2;
    DAT_200064a0 = -0x28;
  }
  if (0x316 < DAT_200064a4 - 0xab4) {
    uVar1 = 2;
    DAT_200064a4 = 0xcd0;
  }
  if (0x316 < DAT_200064a6 - 0xab4) {
    uVar1 = 2;
    DAT_200064a6 = 0xd02;
  }
  if (600 < (int)DAT_200064a8 - 0xa46U) {
    uVar1 = 2;
    DAT_200064a8 = 0xaa0;
  }
  if (0x44c < (int)DAT_200064aa - 0x97eU) {
    uVar1 = 2;
    DAT_200064aa = 0x9e2;
  }
  if (1000 < (int)DAT_200064ae - 0xaaaU) {
    uVar1 = 2;
    DAT_200064ae = 0xd66;
  }
  if (3000 < DAT_200001a8 - 2000) {
    uVar1 = 2;
    DAT_200001a8 = 0xed8;
  }
  if (0x5a < DAT_200001aa - 10) {
    uVar1 = 2;
    DAT_200001aa = 0x32;
  }
  if (0xd05 < DAT_200002d6 - 0x14d5) {
    uVar1 = 2;
    DAT_200002d6 = 0x2120;
  }
  if (3000 < DAT_20000334 - 2000) {
    uVar1 = 2;
    DAT_20000334 = 0x9c4;
  }
  return uVar1;
}



/* ==== 08009cb0 FUN_08009cb0 ==== */

void FUN_08009cb0(void)

{
  DAT_200001cd = 0;
  DAT_200001cc = 0;
  DAT_200001dc = 0;
  DAT_200001c8 = 0;
  return;
}



/* ==== 08009cc4 FUN_08009cc4 ==== */

void FUN_08009cc4(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = 0xc0;
  }
  else {
    iVar1 = 0x240;
  }
  DAT_20006466 = FUN_080074e4(iVar1 + 2);
  DAT_20006496 = FUN_080074e4(iVar1 + 4);
  DAT_20006480 = FUN_080074e4(iVar1 + 6);
  DAT_20000304 = FUN_080074e4(iVar1 + 8);
  DAT_20006468 = FUN_080074e4(iVar1 + 10);
  DAT_20006498 = FUN_080074e4(iVar1 + 0xc);
  DAT_20006482 = FUN_080074e4(iVar1 + 0xe);
  DAT_20000305 = FUN_080074e4(iVar1 + 0x10);
  DAT_2000646a = FUN_080074e4(iVar1 + 0x12);
  DAT_2000649a = FUN_080074e4(iVar1 + 0x14);
  DAT_20006484 = FUN_080074e4(iVar1 + 0x16);
  DAT_20000306 = FUN_080074e4(iVar1 + 0x18);
  DAT_2000646c = FUN_080074e4(iVar1 + 0x1a);
  DAT_2000649c = FUN_080074e4(iVar1 + 0x1c);
  DAT_20006486 = FUN_080074e4(iVar1 + 0x1e);
  DAT_20000307 = FUN_080074e4(iVar1 + 0x20);
  DAT_2000646e = FUN_080074e4(iVar1 + 0x22);
  DAT_2000649e = FUN_080074e4(iVar1 + 0x24);
  DAT_20000308 = FUN_080074e4(iVar1 + 0x26);
  DAT_20006470 = FUN_080074e4(iVar1 + 0x28);
  DAT_200064a0 = FUN_080074e4(iVar1 + 0x2a);
  DAT_20000309 = FUN_080074e4(iVar1 + 0x2c);
  DAT_20006472 = FUN_080074e4(iVar1 + 0x2e);
  DAT_200064a4 = FUN_080074e4(iVar1 + 0x30);
  DAT_20006488 = FUN_080074e4(iVar1 + 0x32);
  DAT_20006474 = FUN_080074e4(iVar1 + 0x34);
  DAT_200064a6 = FUN_080074e4(iVar1 + 0x36);
  DAT_2000648a = FUN_080074e4(iVar1 + 0x38);
  DAT_20006476 = FUN_080074e4(iVar1 + 0x3a);
  DAT_200064a8 = FUN_080074e4(iVar1 + 0x3c);
  DAT_2000648c = FUN_080074e4(iVar1 + 0x3e);
  DAT_20006478 = FUN_080074e4(iVar1 + 0x40);
  DAT_200064aa = FUN_080074e4(iVar1 + 0x42);
  DAT_2000648e = FUN_080074e4(iVar1 + 0x44);
  DAT_2000647a = FUN_080074e4(iVar1 + 0x46);
  DAT_200064ac = FUN_080074e4(iVar1 + 0x48);
  DAT_20006490 = FUN_080074e4(iVar1 + 0x4a);
  DAT_2000647c = FUN_080074e4(iVar1 + 0x4c);
  DAT_2000647e = FUN_080074e4(iVar1 + 0x4e);
  DAT_200064a2 = FUN_080074e4(iVar1 + 0x50);
  if (0 < DAT_200064a2) {
    DAT_200064a2 = -DAT_200064a2;
  }
  DAT_2000030a = FUN_080074e4(iVar1 + 0x52);
  DAT_2000030b = FUN_080074e4(iVar1 + 0x54);
  DAT_20000334 = FUN_080074e4(iVar1 + 100);
  DAT_20000336 = FUN_080074e4(iVar1 + 0x66);
  DAT_200001a8 = FUN_080074e4(iVar1 + 0x68);
  DAT_200001aa = FUN_080074e4(iVar1 + 0x6a);
  DAT_200002d6 = FUN_080074e4(iVar1 + 0x6c);
  DAT_200002d4 = FUN_080074e4(iVar1 + 0x6e);
  DAT_200064ae = FUN_080074e4(iVar1 + 0x70);
  DAT_20006492 = FUN_080074e4(iVar1 + 0x72);
  DAT_200064b0 = FUN_080074e4(iVar1 + 0x74);
  DAT_20006494 = FUN_080074e4(iVar1 + 0x76);
  DAT_200001ca = FUN_080074e4(iVar1 + 0x92);
  return;
}



/* ==== 08009f38 FUN_08009f38 ==== */

undefined4 FUN_08009f38(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08007a74();
  if (iVar1 != 0) {
    FUN_08007a26(100);
    iVar1 = FUN_08007af6();
    if (iVar1 != 0) {
      FUN_08007a26(param_1);
      FUN_08007af6();
      FUN_08007a74();
      FUN_08007a26(0x65);
      FUN_08007af6();
      uVar2 = FUN_080079d6();
      FUN_0800794c();
      FUN_08007ac2();
      return uVar2;
    }
  }
  FUN_08007ac2();
  return 0;
}



/* ==== 08009f84 thunk_FUN_08009f8a ==== */

void thunk_FUN_08009f8a(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  for (; param_1 < param_2; param_1 = param_1 + 1) {
    *param_3 = *param_1;
    param_3 = param_3 + 1;
  }
  return;
}



/* ==== 08009f8a FUN_08009f8a ==== */

void FUN_08009f8a(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  for (; param_1 < param_2; param_1 = param_1 + 1) {
    *param_3 = *param_1;
    param_3 = param_3 + 1;
  }
  return;
}



/* ==== 08009f90 FUN_08009f90 ==== */

void FUN_08009f90(void)

{
  disableIRQinterrupts();
  DAT_200001bc = FUN_08009f38(0x60);
  DAT_200001bd = FUN_08009f38(0x50);
  DAT_200001be = FUN_08009f38(0x40);
  DAT_200001bf = FUN_08009f38(0x20);
  DAT_200001c0 = FUN_08009f38(0x10);
  DAT_200001c1 = FUN_08009f38(0);
  enableIRQinterrupts();
  return;
}



/* ==== 08009fd0 FUN_08009fd0 ==== */

void FUN_08009fd0(int param_1)

{
  byte bVar1;
  undefined4 uVar2;
  
  if (param_1 == 0) {
    DAT_200001cd = FUN_080074e4(2);
    DAT_200001cc = FUN_080074e4(4);
    FUN_080074e4(6);
    DAT_200001d4 = FUN_08004698();
    FUN_080074e4(8);
    DAT_200001d8 = FUN_08004698();
    DAT_200001ce = FUN_080074e4(10);
    DAT_200001d0 = FUN_080074e4(0xc);
    DAT_200001c8 = FUN_080074e4(0x10);
    DAT_200001f2 = FUN_080074e4(0x14);
    DAT_20000236 = FUN_080074e4(0x16);
    DAT_200001cb = FUN_080074e4(0x18);
    DAT_20000324 = FUN_080074e4(0x1c);
    DAT_200001e2 = FUN_080074e4(0x1e);
    DAT_200001e6 = FUN_080074e4(0x20);
    DAT_2000032c = FUN_080074bc(0x24);
    DAT_20000330 = FUN_080074bc(0x28);
    DAT_200002e4 = FUN_080074bc(0x2c);
    bVar1 = FUN_080074e4(0x38);
    DAT_200002c6 = bVar1 & 0x79;
    DAT_200002c8 = FUN_080074e4(0x3a);
    DAT_200001e0 = FUN_080074e4(0x32);
    FUN_08007490(0x3c,&DAT_20000396,0x14);
    DAT_200064ba = FUN_080074e4(100);
    DAT_200064b8 = FUN_080074e4(0x66);
    DAT_200064b6 = FUN_080074e4(0x68);
    DAT_200064b4 = FUN_080074e4(0x6a);
    DAT_200064b2 = FUN_080074e4(0x6c);
    FUN_080074bc(0x6e);
    DAT_20006398 = FUN_08004610();
    uVar2 = FUN_08004698();
    FUN_08007538(0x6e,uVar2);
    DAT_200063a0 = FUN_080074e4(0x76);
    DAT_200063a2 = FUN_080074b0(0x78);
    DAT_200063a3 = FUN_080074b0(0x79);
    DAT_200063a4 = FUN_080074b0(0x7a);
    DAT_200063aa = FUN_080074e4(0x7c);
    DAT_200063e8 = FUN_080074e4(0x80);
    DAT_200063a5 = FUN_080074b0(0x7b);
  }
  if (DAT_200001d8 < 0x3f800000) {
    DAT_200001d8 = 0x448c6000;
  }
  if (DAT_200001d0 == 0) {
    DAT_200001d0 = 1000;
  }
  if (0x15 < DAT_200001cb - 0x4b) {
    DAT_200001cb = 0x60;
  }
  if (400 < DAT_20000324 - 0xb86) {
    DAT_20000324 = 0xce4;
  }
  if (100 < DAT_200001e2 - 0xcb2) {
    DAT_200001e2 = 0xce4;
  }
  if (100 < DAT_200001e6 - 0xcb2) {
    DAT_200001e6 = 0xce4;
  }
  if (0x1600000 < DAT_20000330 + 0xc1000000U) {
    DAT_20000330 = 0x3f800000;
  }
  if (0xc00000 < DAT_2000032c + 0xc1000000U) {
    DAT_2000032c = 0x3f800000;
  }
  if (0x1b00000 < DAT_200002e4 + 0xc1000000U) {
    DAT_200002e4 = 0x3f800000;
  }
  DAT_200001e0 = 0x14;
  if (DAT_200001ce < 0x385) {
    if ((DAT_200001ce < 2) && (1800000 < DAT_20006398)) {
      DAT_20006398 = 0;
    }
  }
  else {
    DAT_200001ce = 10;
  }
  if (0x6b < DAT_2000639c - 0x203d) {
    DAT_2000639c = 0x203d;
  }
  if (DAT_200063a5 != -0x45) {
    DAT_200063a0 = 0;
    DAT_200063a2 = 0;
    DAT_200063a3 = 0;
    DAT_200063a4 = 0;
    DAT_200063a5 = -0x45;
  }
  if (0xf5 < DAT_200063aa - 10) {
    DAT_200063aa = 10;
  }
  if (2000 < DAT_200063e8) {
    DAT_200063e8 = 300;
  }
  return;
}



/* ==== 0800a25c FUN_0800a25c ==== */

undefined4 FUN_0800a25c(void)

{
  int iVar1;
  ushort uVar2;
  
  FUN_0800a524();
  FUN_0800a564();
  FUN_0800b574(8);
  FUN_0800a518();
  FUN_0800b574(8);
  for (uVar2 = 0; (iVar1 = FUN_080097ac(3,8), iVar1 != 0 && (uVar2 < 100)); uVar2 = uVar2 + 1) {
  }
  if (uVar2 == 100) {
    return 0;
  }
  FUN_0800a524();
  FUN_0800b574(8);
  return 1;
}



/* ==== 0800a2a4 FUN_0800a2a4 ==== */

void FUN_0800a2a4(void)

{
  undefined2 uVar1;
  short sVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined *puVar5;
  bool bVar6;
  bool bVar7;
  
  if ((int)((uint)DAT_200002c6 << 0x18) < 0) {
    return;
  }
  if (DAT_200001e8 == '\0') {
    if ((DAT_200001ec == DAT_200002c3) && ((DAT_200002c4 & 0x7f) == DAT_200001ed)) {
      if ((DAT_200002c7 & 0x7f) == DAT_200001ee) {
        if (((DAT_200002c9 & 0x7f) == DAT_200001ef) && (DAT_200001f0 == DAT_200002ca)) goto LAB_0800a31c;
        DAT_200001ef = DAT_200002c9 & 0x7f;
        DAT_200001f0 = DAT_200002ca;
      }
      else {
        DAT_200001ee = DAT_200002c7 & 0x7f;
      }
    }
    else {
      DAT_200001ec = DAT_200002c3;
      DAT_200001ed = DAT_200002c4 & 0x7f;
    }
    DAT_200001e8 = '\x01';
  }
LAB_0800a31c:
  FUN_08010278(&DAT_200001f2,0);
  FUN_0800fd18();
  uVar3 = FUN_08011a70();
  bVar6 = false;
  bVar7 = (uVar3 & 0x7fffffff) == 0;
  FUN_080140ac(uVar3 & 0x7fffffff,0x447a0000);
  if ((bVar6 && !bVar7) && (DAT_20006be1 != '\0')) {
    uVar4 = FUN_0800b714(0x14,0,100);
    FUN_0800b764(0x13,uVar4);
    DAT_200001f1 = DAT_200001f1 + 1;
    if (4 < DAT_200001f1) {
      DAT_200001f1 = 0;
      if ((int)uVar3 < 0x800000) {
        if (uVar3 < 0x80800000) {
          DAT_200001f1 = 0;
          return;
        }
        uVar1 = FUN_080045c4(uVar3);
        puVar5 = &DAT_200001fc;
      }
      else {
        uVar1 = FUN_080045c4(uVar3);
        puVar5 = &DAT_20000200;
      }
      *(undefined2 *)(puVar5 + 2) = uVar1;
      uVar4 = FUN_08004688();
      FUN_08014208(uVar4,uVar3);
      sVar2 = FUN_080045c4();
      if ((int)sVar2 + 2000U < 0xfa1) {
        return;
      }
      FUN_08010a98(10);
      FUN_08010278(&DAT_200001f2,0);
    }
  }
  return;
}



/* ==== 0800a3ec FUN_0800a3ec ==== */

undefined4 FUN_0800a3ec(uint param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  char cVar5;
  undefined1 auStack_40 [52];
  
  uVar4 = 0;
  if ((param_1 < 0xc1) && (param_1 == 0x6e)) {
    uVar1 = FUN_08004698(DAT_20006398);
    FUN_08007538(0x6e,uVar1);
    uVar1 = FUN_08004698(DAT_20006398);
    cVar5 = '\0';
    uVar2 = FUN_080074bc();
    FUN_08014058(uVar2,uVar1);
    if (cVar5 == '\0') {
      uVar4 = 1;
    }
    goto LAB_0800a46a;
  }
  if (param_1 == 0x76) {
    FUN_08007564(0x76,DAT_200063a0);
    iVar3 = FUN_080074e4(0x76);
    if (iVar3 == DAT_200063a0) goto LAB_0800a46a;
  }
  else {
    if (param_1 != 0x3c) goto LAB_0800a46a;
    FUN_080074f0(0x3c,&DAT_20000396,0x14);
    FUN_0800360c(auStack_40,&DAT_20000396,0x14);
    iVar3 = FUN_08003480(auStack_40,&DAT_20000396,0x14);
    if (iVar3 == 0) goto LAB_0800a46a;
  }
  uVar4 = 1;
LAB_0800a46a:
  FUN_0800fd18();
  FUN_080032d4(auStack_40,"RenewSysconf %d ",uVar4);
  FUN_0800d46c(auStack_40,0x32);
  return uVar4;
}



/* ==== 0800a4a4 FUN_0800a4a4 ==== */

void FUN_0800a4a4(void)

{
  uint uVar1;
  
  FUN_0800a5a0();
  uVar1 = 0;
  do {
    (&DAT_200001b4)[uVar1] = 0;
    DAT_200001b0 = 0;
    DAT_200001b8 = 0;
    DAT_200003d9 = 0;
    DAT_200003df = 0;
    DAT_200003e5 = 0;
    uVar1 = uVar1 + 1 & 0xff;
    DAT_200003eb = 0;
  } while (uVar1 < 2);
  FUN_0801104c(0,&DAT_200003d8,0x20);
  return;
}



/* ==== 0800a4e4 FUN_0800a4e4 ==== */

void FUN_0800a4e4(int param_1)

{
  (&DAT_20006b48)[param_1 * 8] = 0;
  (&DAT_20006b49)[param_1 * 8] = 0;
  return;
}



/* ==== 0800a4f8 FUN_0800a4f8 ==== */

void FUN_0800a4f8(undefined4 param_1,undefined4 param_2)

{
  int extraout_r3;
  
  FUN_080078c0(param_2,&DAT_20000394,param_2,param_1);
  *(undefined1 *)(extraout_r3 + 7) = DAT_20000394;
  *(undefined1 *)(extraout_r3 + 8) = DAT_20000395;
  return;
}



/* ==== 0800a518 FUN_0800a518 ==== */

void FUN_0800a518(void)

{
  switchD_080097d8::caseD_4a(3,7);
  return;
}



/* ==== 0800a524 FUN_0800a524 ==== */

void FUN_0800a524(void)

{
  FUN_08009798(3,7);
  return;
}



/* ==== 0800a530 FUN_0800a530 ==== */

undefined4 FUN_0800a530(void)

{
  uint uVar1;
  
  uVar1 = (DAT_200003f2 & 0x3f) >> 4;
  if (uVar1 == 1) {
    return 500;
  }
  if (uVar1 == 2) {
    return 900;
  }
  if ((~(DAT_200003f2 >> 4) & 3) == 0) {
    return 0x640;
  }
  return 400;
}



/* ==== 0800a564 FUN_0800a564 ==== */

void FUN_0800a564(void)

{
  FUN_080097c4(3,8,0);
  return;
}



/* ==== 0800a572 FUN_0800a572 ==== */

void FUN_0800a572(void)

{
  FUN_080097c4(3,8,4);
  switchD_080097d8::caseD_4a(3,8);
  return;
}



/* ==== 0800a588 FUN_0800a588 ==== */

void FUN_0800a588(void)

{
  FUN_080097c4(3,8,4);
  FUN_08009798(3,8);
  return;
}



/* ==== 0800a5a0 FUN_0800a5a0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800a5a0(void)

{
  _DAT_40040052 = _DAT_40040052 & 0xffbf;
  _DAT_40040012 = _DAT_40040012 & 0xffbf;
  _DAT_40040054 = _DAT_40040054 & 0xfffc;
  _DAT_40040014 = _DAT_40040014 & 0xfffc;
  FUN_080097c4(2,2,1);
  return;
}



/* ==== 0800a5e4 FUN_0800a5e4 ==== */

uint FUN_0800a5e4(uint param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  byte bVar3;
  
  uVar2 = 0;
  bVar3 = 0;
  do {
    FUN_08009798(2,0);
    if ((int)(param_1 << 0x18) < 0) {
      switchD_080097d8::caseD_4a(2,1);
    }
    else {
      FUN_08009798(2,1);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08010ab8(param_2);
    switchD_080097d8::caseD_4a(2,0);
    uVar2 = (uVar2 & 0x7f) * 2;
    iVar1 = FUN_080097ac(2);
    if (iVar1 != 0) {
      uVar2 = uVar2 + 1;
    }
    FUN_08010ab8(param_2);
    bVar3 = bVar3 + 1;
  } while (bVar3 < 8);
  return uVar2;
}



/* ==== 0800a644 vec-5_0800a644 ==== */

void vec_5_0800a644(void)

{
  return;
}



/* ==== 0800ac08 FUN_0800ac08 ==== */

void FUN_0800ac08(void)

{
  undefined1 auStack_20 [20];
  
  FUN_0800321c(auStack_20,&DAT_0800ac60,0x14);
  DAT_2000033a = 0;
  DAT_20006afa = 1;
  DAT_20006af8 = 500;
  FUN_0800368e(&DAT_20006644,0x14,0xff);
  FUN_0800321c(&DAT_20006644,auStack_20,0x14);
  DAT_200068a0 = &DAT_20006644;
  DAT_2000689c = 0;
  DAT_2000689e = 0x14;
  DAT_200068ac = 0;
  DAT_200068a4 = &LAB_08008afc_1;
  FUN_08006e84(0x800d2ed,1,0);
  DAT_20006afc = 0x7e;
  return;
}



/* ==== 0800ac8c FUN_0800ac8c ==== */

void FUN_0800ac8c(void)

{
  FUN_0800a524();
  FUN_0800b574(8);
  FUN_0800a588();
  FUN_0800b574(8);
  FUN_0800a518();
  FUN_0800b574(8);
  FUN_0800a524();
  FUN_0800b574(8);
  FUN_0800a564();
  FUN_0800b574(8);
  return;
}



/* ==== 0800acc4 FUN_0800acc4 ==== */

void FUN_0800acc4(int param_1,ushort *param_2,undefined4 param_3,undefined1 *param_4)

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
  (&DAT_200063ed)[iVar6] = 0;
  cVar3 = DAT_200001e0;
  cVar2 = (&DAT_200063ed)[iVar6] + DAT_200001e0;
  (&DAT_200063ed)[iVar6] = cVar2;
  FUN_080078c0(cVar2,&DAT_20000394,&DAT_200001e0,cVar3,param_4);
  uVar4 = DAT_20000394;
  puVar8 = &DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  iVar7 = uVar1 + 1;
  *param_2 = (ushort)iVar7;
  (&DAT_2000670c)[uVar1] = bVar5;
  for (uVar9 = 0; uVar9 < (byte)(&DAT_200063ed)[iVar6]; uVar9 = uVar9 + 1 & 0xff) {
    param_4 = &DAT_200063ec + uVar9 * 2 + iVar6;
    FUN_080078c0(*(ushort *)(param_4 + 2) >> 8,&DAT_20000394);
    uVar4 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar4;
    bVar5 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = bVar5;
    FUN_080078c0(param_4[2],&DAT_20000394);
    uVar4 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar4;
    bVar5 = DAT_20000395;
    uVar1 = *param_2;
    iVar7 = uVar1 + 1;
    *param_2 = (ushort)iVar7;
    (&DAT_2000670c)[uVar1] = bVar5;
    puVar8 = extraout_r3;
  }
  (&DAT_2000642e)[iVar6] = 8;
  FUN_080078c0(8,&DAT_20000394,iVar7,puVar8,param_4);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  uVar9 = uVar1 + 1;
  *param_2 = (ushort)uVar9;
  (&DAT_2000670c)[uVar1] = bVar5;
  iVar7 = extraout_r3_00;
  for (uVar10 = 0; uVar10 < (byte)(&DAT_2000642e)[iVar6]; uVar10 = uVar10 + 1 & 0xff) {
    iVar7 = uVar10 * 2 + iVar6;
    param_4 = &DAT_200063ec + iVar7 + 0x40;
    FUN_080078c0(*(ushort *)(&DAT_200063ec + iVar7 + 0x44) >> 8,&DAT_20000394);
    uVar4 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar4;
    bVar5 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = bVar5;
    FUN_080078c0(param_4[4],&DAT_20000394);
    uVar4 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar4;
    bVar5 = DAT_20000395;
    uVar9 = (uint)DAT_20000395;
    uVar1 = *param_2;
    iVar7 = uVar1 + 1;
    *param_2 = (ushort)iVar7;
    (&DAT_2000670c)[uVar1] = bVar5;
  }
  FUN_080078c0((ushort)(&DAT_20006444)[param_1 * 0x3d] >> 8,&DAT_20000394,uVar9,iVar7,param_4);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = bVar5;
  FUN_080078c0(*(undefined1 *)(&DAT_20006444 + param_1 * 0x3d),&DAT_20000394);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = bVar5;
  FUN_080078c0((ushort)(&DAT_20006446)[param_1 * 0x3d] >> 8,&DAT_20000394);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = bVar5;
  FUN_080078c0(*(undefined1 *)(&DAT_20006446 + param_1 * 0x3d),&DAT_20000394);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = bVar5;
  FUN_080078c0((ushort)(&DAT_20006448)[param_1 * 0x3d] >> 8,&DAT_20000394);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = bVar5;
  FUN_080078c0(*(undefined1 *)(&DAT_20006448 + param_1 * 0x3d),&DAT_20000394);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = bVar5;
  FUN_080078c0((&DAT_2000644a)[iVar6],&DAT_20000394);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = bVar5;
  FUN_080078c0((ushort)(&DAT_2000644c)[param_1 * 0x3d] >> 8,&DAT_20000394);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = bVar5;
  FUN_080078c0((char)(&DAT_2000644c)[param_1 * 0x3d],&DAT_20000394);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = bVar5;
  FUN_080078c0((ushort)(&DAT_2000644e)[param_1 * 0x3d] >> 8,&DAT_20000394);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = bVar5;
  FUN_080078c0((char)(&DAT_2000644e)[param_1 * 0x3d],&DAT_20000394);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = bVar5;
  FUN_080078c0((ushort)(&DAT_20006450)[param_1 * 0x3d] >> 8,&DAT_20000394);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = bVar5;
  FUN_080078c0((char)(&DAT_20006450)[param_1 * 0x3d],&DAT_20000394);
  uVar4 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar4;
  bVar5 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = bVar5;
  return;
}



/* ==== 0800af7c FUN_0800af7c ==== */

void FUN_0800af7c(void)

{
  FUN_0800a524();
  FUN_0800b574(8);
  FUN_0800a572();
  FUN_0800b574(8);
  FUN_0800a518();
  FUN_0800b574(8);
  FUN_0800a524();
  FUN_0800b574(8);
  FUN_0800a588();
  FUN_0800b574(8);
  return;
}



/* ==== 0800afb4 FUN_0800afb4 ==== */

void FUN_0800afb4(int param_1,ushort *param_2)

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
  (&DAT_200063ed)[iVar3] = 0;
  cVar9 = (&DAT_200063ed)[iVar3] + DAT_200001e0;
  (&DAT_200063ed)[iVar3] = cVar9;
  FUN_080078c0(cVar9,&DAT_20000394);
  uVar8 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  uVar8 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  for (uVar4 = 0; uVar4 < (byte)(&DAT_200063ed)[iVar3]; uVar4 = uVar4 + 1 & 0xff) {
    uVar1 = *(ushort *)(&DAT_200063ec + uVar4 * 2 + iVar3 + 2);
    if ((DAT_20006466 < uVar1) && ((DAT_20000288 & 1) == 0)) {
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_2000670c)[uVar1] = 0x30;
      uVar8 = 0x32;
LAB_0800b034:
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_2000670c)[uVar1] = uVar8;
    }
    else {
      if ((uVar1 < DAT_20006468) && (-1 < (int)((uint)DAT_20000288 << 0x1e))) {
        uVar1 = *param_2;
        *param_2 = uVar1 + 1;
        (&DAT_2000670c)[uVar1] = 0x30;
        uVar8 = 0x31;
        goto LAB_0800b034;
      }
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_2000670c)[uVar1] = 0x30;
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_2000670c)[uVar1] = 0x30;
    }
  }
  FUN_080078c0((&DAT_2000642e)[iVar3],&DAT_20000394);
  uVar8 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  uVar8 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  for (uVar4 = 0; (int)uVar4 < (int)((byte)(&DAT_2000642e)[iVar3] - 2); uVar4 = uVar4 + 1 & 0xff) {
    if (DAT_200001c4 == '\x01') {
      if ((1 << uVar4 & (uint)DAT_20000289) != 0) goto LAB_0800b0ac;
      uVar7 = (uint)*(ushort *)(&DAT_200063ec + uVar4 * 2 + iVar3 + 0x44);
      if ((uVar7 <= DAT_20006472) || ((int)((uint)DAT_20000288 << 0x19) < 0)) {
        sVar2 = DAT_20006476;
        goto LAB_0800b164;
      }
LAB_0800b0e4:
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_2000670c)[uVar1] = 0x30;
      uVar8 = 0x32;
LAB_0800b110:
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_2000670c)[uVar1] = uVar8;
    }
    else {
      if ((1 << uVar4 & (uint)DAT_20000289) == 0) {
        uVar7 = (uint)*(ushort *)(&DAT_200063ec + uVar4 * 2 + iVar3 + 0x44);
        if ((DAT_20006474 < uVar7) && (-1 < (int)((uint)DAT_20000288 << 0x19))) goto LAB_0800b0e4;
        sVar2 = DAT_20006478;
LAB_0800b164:
        if (((int)uVar7 < (int)sVar2) && (-1 < (int)((uint)DAT_20000288 << 0x18))) {
          uVar1 = *param_2;
          *param_2 = uVar1 + 1;
          (&DAT_2000670c)[uVar1] = 0x30;
          uVar8 = 0x31;
        }
        else {
          uVar1 = *param_2;
          uVar8 = 0x30;
          *param_2 = uVar1 + 1;
          (&DAT_2000670c)[uVar1] = 0x30;
        }
        goto LAB_0800b110;
      }
LAB_0800b0ac:
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_2000670c)[uVar1] = 0x30;
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_2000670c)[uVar1] = 0x46;
    }
  }
  if (DAT_2000647a < *(ushort *)(&DAT_200063ec + (uint)(byte)(&DAT_2000642e)[iVar3] * 2 + iVar3 + 0x40)) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x30;
    uVar8 = 0x32;
  }
  else {
    uVar1 = *param_2;
    uVar8 = 0x30;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x30;
  }
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  uVar4 = (uint)*(ushort *)(&DAT_200063ec + (uint)(byte)(&DAT_2000642e)[iVar3] * 2 + iVar3 + 0x42);
  if ((int)DAT_2000647c < (int)uVar4) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x30;
    uVar8 = 0x32;
LAB_0800b1ba:
    uVar4 = (uint)*param_2;
    *param_2 = *param_2 + 1;
    (&DAT_2000670c)[uVar4] = uVar8;
  }
  else {
    if ((int)uVar4 < (int)DAT_2000647e) {
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_2000670c)[uVar1] = 0x30;
      uVar8 = 0x31;
      goto LAB_0800b1ba;
    }
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x30;
    uVar4 = (uint)*param_2;
    *param_2 = *param_2 + 1;
    (&DAT_2000670c)[uVar4] = 0x30;
  }
  cVar9 = 0xfffffffe < uVar4;
  uVar5 = FUN_08004698((uint)DAT_2000646e * 100);
  uVar6 = FUN_08004688((int)(short)(&DAT_20006444)[param_1 * 0x3d]);
  FUN_080141b0(uVar6,uVar5);
  if ((cVar9 == '\0') && (-1 < (int)((uint)DAT_20000288 << 0x1b))) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x30;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x32;
  }
  else {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x30;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x30;
  }
  if ((DAT_2000646a < (ushort)(&DAT_20006446)[param_1 * 0x3d]) && (-1 < (int)((uint)DAT_20000288 << 0x1d))) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x30;
    uVar8 = 0x32;
  }
  else {
    if ((DAT_2000646c <= (ushort)(&DAT_20006446)[param_1 * 0x3d]) || ((int)((uint)DAT_20000288 << 0x1c) < 0)) {
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_2000670c)[uVar1] = 0x30;
      uVar1 = *param_2;
      *param_2 = uVar1 + 1;
      (&DAT_2000670c)[uVar1] = 0x30;
      goto LAB_0800b27a;
    }
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x30;
    uVar8 = 0x31;
  }
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
LAB_0800b27a:
  if (((int)(short)(&DAT_20006444)[param_1 * 0x3d] < DAT_20006470 * 100) && (-1 < (int)((uint)DAT_20000288 << 0x1a))) {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x30;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x32;
  }
  else {
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x30;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = 0x30;
  }
  iVar3 = param_1 * 0x7a;
  if (DAT_20006390 == '\x01') {
    FUN_080078c0(DAT_200063ac,&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    FUN_080078c0(DAT_200063ad,&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    FUN_080078c0(DAT_200063ae,&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    FUN_080078c0(DAT_200063b2,&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    FUN_080078c0(DAT_200063af,&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
  }
  else {
    FUN_080078c0((&DAT_20006452)[iVar3],&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    FUN_080078c0((&DAT_20006453)[iVar3],&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    FUN_080078c0((&DAT_20006454)[iVar3],&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    FUN_080078c0((&DAT_20006455)[iVar3],&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    FUN_080078c0((&DAT_20006456)[iVar3],&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
  }
  (&DAT_2000670c)[uVar1] = uVar8;
  FUN_080078c0((char)(&DAT_2000645a)[param_1 * 0x3d],&DAT_20000394);
  uVar8 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  uVar8 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  FUN_080078c0((ushort)(&DAT_2000645a)[param_1 * 0x3d] >> 8,&DAT_20000394);
  uVar8 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  uVar8 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  if (DAT_20006390 == '\x01') {
    FUN_080078c0(DAT_200063b0,&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_200063b1;
  }
  else {
    FUN_080078c0((&DAT_20006457)[iVar3],&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = (&DAT_20006458)[iVar3];
  }
  FUN_080078c0(uVar8,&DAT_20000394);
  uVar8 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  uVar8 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  FUN_080078c0(1,&DAT_20000394);
  uVar8 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  uVar8 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  FUN_080078c0((&DAT_2000645e)[iVar3],&DAT_20000394);
  uVar8 = DAT_20000394;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  uVar8 = DAT_20000395;
  uVar1 = *param_2;
  *param_2 = uVar1 + 1;
  (&DAT_2000670c)[uVar1] = uVar8;
  if (0x10 < (byte)(&DAT_2000645e)[iVar3]) {
    FUN_080078c0((&DAT_2000645e)[iVar3] - 0x10,&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    FUN_080078c0((char)(&DAT_2000645c)[param_1 * 0x3d],&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    FUN_080078c0((ushort)(&DAT_2000645c)[param_1 * 0x3d] >> 8,&DAT_20000394);
    uVar8 = DAT_20000394;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
    uVar8 = DAT_20000395;
    uVar1 = *param_2;
    *param_2 = uVar1 + 1;
    (&DAT_2000670c)[uVar1] = uVar8;
  }
  return;
}



/* ==== 0800b574 FUN_0800b574 ==== */

void FUN_0800b574(int param_1)

{
  int extraout_r2;
  
  if (param_1 != 2) {
    do {
      thunk_FUN_08006ffa(1);
    } while (extraout_r2 != 1);
  }
  return;
}



/* ==== 0800b588 FUN_0800b588 ==== */

void FUN_0800b588(int param_1)

{
  if (param_1 == 0) {
    FUN_080097c4(1,5,0);
    FUN_08007efc(0x80,1);
    FUN_08008174(0x80);
    return;
  }
  if (param_1 == 1) {
    FUN_080081fa(0x80);
    FUN_080097c4(1,5);
  }
  return;
}



/* ==== 0800b5c0 FUN_0800b5c0 ==== */

undefined4 FUN_0800b5c0(int param_1,int param_2)

{
  int iVar1;
  
  if (param_1 - 1000U < 9) {
    iVar1 = param_1 * 0x14;
    if ((param_2 <= *(int *)(iVar1 + 0x800f4f8) + *(int *)(iVar1 + 0x800f500)) &&
       (*(int *)(iVar1 + 0x800f4fc) - *(int *)(iVar1 + 0x800f500) <= param_2)) {
      *(int *)(&DAT_20005e04 + param_1 * 4) = param_2;
      return 1;
    }
  }
  return 0;
}



/* ==== 0800b610 FUN_0800b610 ==== */

void FUN_0800b610(int param_1)

{
  if (param_1 == 0) {
    FUN_080097c4(2,5,0);
    FUN_08007efc(1,2);
    FUN_08008174(1);
    return;
  }
  if (param_1 == 1) {
    FUN_080081fa();
    FUN_080097c4(2,5,0);
  }
  return;
}



/* ==== 0800b644 FUN_0800b644 ==== */

void FUN_0800b644(int param_1)

{
  if (param_1 == 0) {
    FUN_080097c4(2,10,1);
    FUN_08007efc(2,1);
    FUN_08008174(2);
    FUN_080097c4(7,2,6);
    FUN_08007efc(0x40,2);
    FUN_08008174(0x40);
    return;
  }
  if (param_1 == 1) {
    FUN_080081fa(2);
    FUN_080097c4(2,10,4);
    switchD_080097d8::caseD_4a(2,10);
    FUN_080081fa(0x40);
    FUN_080097c4(7,2,4);
    FUN_08009798(7,2);
  }
  return;
}



/* ==== 0800b6b4 FUN_0800b6b4 ==== */

void FUN_0800b6b4(int param_1)

{
  undefined4 *puVar1;
  
  if (param_1 < 0x800000) {
    puVar1 = &DAT_2000032c;
  }
  else {
    puVar1 = &DAT_20000330;
  }
  DAT_200002e8 = FUN_08014100(param_1,*puVar1);
  if (((int)DAT_200002e8 < 0x42480000) && (DAT_200002e8 < 0xc2480000)) {
    DAT_200002e8 = 0;
  }
  return;
}



/* ==== 0800b6f4 FUN_0800b6f4 ==== */

undefined4 FUN_0800b6f4(undefined4 param_1)

{
  if ((DAT_200001f8 == DAT_200001f4) || (DAT_200001f4 != 0)) {
    return 0;
  }
  DAT_200001f4 = param_1;
  DAT_200001f8 = param_1;
  return 1;
}



/* ==== 0800b714 FUN_0800b714 ==== */

undefined4 FUN_0800b714(undefined4 param_1,int param_2,int param_3)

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



/* ==== 0800b738 FUN_0800b738 ==== */

void FUN_0800b738(void)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    (&DAT_200001b4)[uVar1] = 0xffff;
    DAT_200001b0 = 0xffffff;
    uVar1 = uVar1 + 1 & 0xff;
    DAT_200001b8 = 0xffffff;
  } while (uVar1 < 2);
  return;
}



/* ==== 0800b764 FUN_0800b764 ==== */

void FUN_0800b764(int param_1,undefined4 param_2)

{
  param_1 = param_1 * 8;
  (&DAT_20006b49)[param_1] = 0;
  *(undefined4 *)(&DAT_20006b4c + param_1) = param_2;
  (&DAT_20006b48)[param_1] = 1;
  return;
}



/* ==== 0800b77c FUN_0800b77c ==== */

void FUN_0800b77c(int param_1)

{
  if (param_1 == 0) {
    FUN_080097c4(1,4);
    FUN_08007688(0);
    return;
  }
  if (param_1 == 1) {
    FUN_080097c4(1,4,6);
    DAT_20000060 = 0;
  }
  return;
}



/* ==== 0800b7ac FUN_0800b7ac ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong FUN_0800b7ac(int param_1,uint param_2,undefined4 param_3)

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
  uVar2 = FUN_08011a70();
  if (param_1 != 0) {
    if (param_1 != 1) {
      if (param_1 == 3) {
        uVar3 = FUN_0800b714(0x14,0,1);
        FUN_0800b764(0x14,uVar3);
        uVar3 = FUN_0800b714(0x14,0x3c,0);
        FUN_0800b764(0xd,uVar3);
        uVar3 = FUN_0800b714(0x14,0x3c,0);
        FUN_0800b764(0x1a,uVar3);
        uVar3 = FUN_0800b714(0x14,0x3c,0);
        FUN_0800b764(0x11,uVar3);
        DAT_2000032a = DAT_2000032a & 0xfb | 2;
        goto LAB_0800ba72;
      }
      if (param_1 != 4) goto LAB_0800ba72;
      DAT_20000310 = '\x01';
      DAT_2000032a = DAT_2000032a | 0x20;
      uVar3 = FUN_0800b714(0x14,0,1);
      FUN_0800b764(0xd,uVar3);
      uVar3 = FUN_0800b714(0x14,0,1);
      FUN_0800b764(0x1a,uVar3);
      uVar3 = FUN_0800b714(0x14,0,5);
      uVar4 = 0x11;
LAB_0800ba10:
      FUN_0800b764(uVar4,uVar3);
      goto LAB_0800ba72;
    }
    uVar3 = 0;
    if (DAT_20000310 == '\0') goto LAB_0800b9ee;
    if ((((int)uVar2 < 0x42c80000) && (uVar2 < 0xc2c80000)) && ((DAT_20006bd1 != '\0' || ((DAT_20006bb1 != '\0' && (DAT_20006c19 != '\0')))))) {
      FUN_0800a4e4(0x11);
      return CONCAT44(local_20,4);
    }
    if ((DAT_20006bd0 == '\0') || (((int)uVar2 < 0x43480001 && (uVar2 < 0xc3fa0001)))) goto LAB_0800ba72;
    uVar3 = 0x11;
LAB_0800ba6e:
    FUN_0800a4e4(uVar3);
LAB_0800ba72:
    return (ulonglong)local_20 << 0x20;
  }
  uVar5 = FUN_0800b7ac(1);
  uVar8 = (uint)DAT_2000032a;
  DAT_2000032a = (byte)(uVar5 | uVar8);
  if ((((DAT_20006bb1 == '\0') || (DAT_20006c19 == '\0')) || (0x4347ffff < (int)uVar2)) && (-1 < (int)((uVar5 | uVar8) << 0x1d))) {
    if ((0xc3fa0000 < uVar2) || (0x43fa0000 < (int)uVar2)) {
      DAT_20000316 = DAT_20000316 + 1;
      FUN_080036e0(DAT_20000316,0x32);
      if (extraout_r1 == 0) {
        FUN_08009f38(0x60);
        uVar1 = FUN_08006f7c();
        _DAT_200063cc = CONCAT31(_DAT_200063cd,uVar1);
        FUN_08009f38(0x50);
        uVar1 = FUN_08006f7c();
        _DAT_200063cc = CONCAT11(uVar1,DAT_200063cc);
        FUN_08009f38(0x40);
        uVar1 = FUN_08006f7c();
        _DAT_200063cc = CONCAT12(uVar1,_DAT_200063cc);
        FUN_08009f38(0x20);
        uVar1 = FUN_08006f7c();
        _DAT_200063cc = CONCAT13(uVar1,_DAT_200063cc);
        FUN_08009f38(0x10);
        uVar1 = FUN_08006f7c();
        _DAT_200063d0 = CONCAT31(_DAT_200063d1,uVar1);
        FUN_08009f38(0);
        uVar1 = FUN_08006f7c();
        _DAT_200063d0 = CONCAT11(uVar1,DAT_200063d0);
        FUN_0800360c(&DAT_200063d2,&DAT_200063cc,6);
        FUN_0800360c(&local_20,&DAT_200063d2,6);
        iVar6 = FUN_080122dc(local_20,local_1c);
        DAT_200063d8 = iVar6 + 0x1518;
      }
    }
LAB_0800b9a6:
    if (((0x42c7ffff < (int)uVar2) || (DAT_20000318 = DAT_20000318 + 1, DAT_20000318 < 0x33)) || (DAT_20000334 < DAT_200002cc)) {
      if (DAT_200002cc <= DAT_20000334) goto LAB_0800ba72;
      DAT_20000318 = 0;
      DAT_20000314 = 0;
      uVar3 = 0x15;
      goto LAB_0800ba6e;
    }
    DAT_20000318 = 0;
    if ((DAT_20006bf1 != '\0') && (DAT_20000314 == 1)) goto LAB_0800b910;
    FUN_080076e4(0x3eb,&local_18);
    if ((0xc2c80000 < uVar2) && (local_18 == 0)) {
      if (DAT_20000314 != 0) goto LAB_0800ba72;
      DAT_20000314 = 1;
      uVar3 = FUN_0800b714(0x14,DAT_20000336 * 0x3c,0);
      uVar4 = 0x15;
      goto LAB_0800ba10;
    }
  }
  else {
    FUN_08009f38(0x60);
    uVar1 = FUN_08006f7c();
    local_20 = CONCAT31(local_20._1_3_,uVar1);
    FUN_08009f38(0x50);
    uVar1 = FUN_08006f7c();
    local_20._0_2_ = CONCAT11(uVar1,(undefined1)local_20);
    FUN_08009f38(0x40);
    uVar1 = FUN_08006f7c();
    local_20._0_3_ = CONCAT12(uVar1,(undefined2)local_20);
    FUN_08009f38(0x20);
    uVar1 = FUN_08006f7c();
    local_20 = CONCAT13(uVar1,(undefined3)local_20);
    FUN_08009f38(0x10);
    uVar1 = FUN_08006f7c();
    local_1c = CONCAT31(local_1c._1_3_,uVar1);
    FUN_08009f38(0);
    uVar1 = FUN_08006f7c();
    local_1c._0_2_ = CONCAT11(uVar1,(undefined1)local_1c);
    iVar6 = FUN_080122dc(local_20,local_1c);
    iVar7 = FUN_080122dc(_DAT_200063cc,_DAT_200063d0);
    DAT_200063e4 = iVar6 - iVar7;
    if (DAT_200063e4 < 1) {
      DAT_200063e4 = 0;
    }
    if (DAT_200063e4 < 0x69781) goto LAB_0800b9a6;
LAB_0800b910:
    FUN_0800a4e4(0x15);
  }
  uVar3 = 2;
LAB_0800b9ee:
  return CONCAT44(local_20,uVar3);
}



/* ==== 0800bab4 FUN_0800bab4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800bab4(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  bool bVar4;
  undefined4 uStack_18;
  
  uStack_18 = param_4;
  FUN_08004b78();
  FUN_08004b68();
  FUN_080083f0();
  if (DAT_2000031c < DAT_20006398) {
    DAT_2000031c = DAT_20006398;
    uVar2 = FUN_08004698(DAT_20006398);
    FUN_08007538(0x6e,uVar2);
  }
  FUN_0800fbd4();
  FUN_080115c8();
  FUN_0800a4a4();
  bVar4 = param_1 == 0;
LAB_0800baf8:
  if (!bVar4) goto code_r0x0800bafa;
  FUN_0800a4e4(0x11);
  disableIRQinterrupts();
  DAT_200002c5 = DAT_200002c5 & 0xfd;
  FUN_08010e24(1);
  iVar3 = 0;
  do {
    FUN_08010e24(1);
    FUN_0801135c(&uStack_18);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 10);
  DAT_200003d3 = 1;
  DAT_200003d8 = DAT_200003d8 & 0xaf | 2;
  FUN_080111c4(0x12,0);
  FUN_0801125c(0x16,1);
  FUN_0801160c();
  FUN_0800b77c(1);
  FUN_0800d51c();
  FUN_08007688(0);
  FUN_0800b644(0);
  FUN_0800b610(0);
  FUN_0800b588(0);
  goto LAB_0800bba0;
code_r0x0800bafa:
  bVar4 = param_1 == 1;
  if (!bVar4) goto code_r0x0800bafe;
  goto LAB_0800baf8;
code_r0x0800bafe:
  if (param_1 == 2) {
    disableIRQinterrupts();
    DAT_200002c5 = DAT_200002c5 & 0xf9;
    FUN_08010e24(2);
    FUN_08010e24(1);
    DAT_200003d3 = 2;
    FUN_0801125c(0x15,1);
    DAT_20006d93 = 1;
    FUN_08010a08();
    FUN_0800b77c(1);
    FUN_0800d51c();
    FUN_08007688(0);
    FUN_0800b644(0);
    FUN_0800b610(0);
    FUN_0800b588(0);
    FUN_080076be(0);
  }
  else {
    if (param_1 != 3) goto LAB_0800bbaa;
    disableIRQinterrupts();
    DAT_200002c5 = DAT_200002c5 & 0xf9;
    FUN_08010e24(2);
    FUN_08010e24(1);
    DAT_200003d3 = 2;
    FUN_0801125c(0x15,1);
    DAT_20006d93 = 1;
    FUN_08010a08();
    FUN_0800b77c(1);
    FUN_0800d51c();
    FUN_0800b644(1);
    FUN_0800b588(1);
    FUN_08007688(1);
    FUN_0800b610(0);
  }
LAB_0800bba0:
  FUN_080097c4(1,0,6);
LAB_0800bbaa:
  DAT_20000058 = 0;
  DAT_2000005c = 0xfffffffc;
  DAT_20000070 = 0xfffffffc;
  DAT_20000074 = 0;
  DAT_20000060 = 0;
  enableIRQinterrupts();
  FUN_080083f0();
  uVar1 = DAT_e000e010;
  DAT_e000e010 = uVar1 & 0xfffffffe;
  FUN_0800cc2c(1);
  FUN_0800cc2c(2);
  FUN_080097c4(2,3);
  FUN_080097c4(2,4,3);
  FUN_080097c4(3,0xb,4);
  switchD_080097d8::caseD_4a(3,10);
  switchD_080097d8::caseD_4a(3,0xb);
  FUN_080097c4(3,9,4);
  FUN_08009798(3,9);
  FUN_080097c4(3,7,4);
  FUN_08009798(3,7);
  FUN_080097c4(3,8,4);
  FUN_08009798(3,8);
  FUN_080097c4(2,2,4);
  switchD_080097d8::caseD_4a(2);
  FUN_080097c4(2,1,3);
  FUN_080097c4(1,6,3);
  _DAT_40040004 = _DAT_40040004 & 0xfcff;
  DAT_20000240 = 6;
  DAT_20000241 = 0xb;
  FUN_080097c4(3,7,6);
  FUN_080097c4(0,0xf,6);
  FUN_080097c4(0,10);
  FUN_080097c4(2,0xb,6);
  FUN_08009798(2,6);
  FUN_08004b68();
  FUN_080097c4(0,0,6);
  FUN_080097c4(0,1,6);
  FUN_080097c4(0,2,6);
  return;
}



/* ==== 0800c5c0 FUN_0800c5c0 ==== */

void FUN_0800c5c0(void)

{
  FUN_0800a588();
  FUN_0800b574(8);
  FUN_0800a518();
  FUN_0800b574(8);
  FUN_0800a572();
  FUN_0800b574(8);
  return;
}



/* ==== 0800c5e4 FUN_0800c5e4 ==== */

char FUN_0800c5e4(void)

{
  int iVar1;
  
  iVar1 = FUN_080097ac(0,3);
  if (iVar1 == 0) {
    DAT_20006b44 = 1;
  }
  DAT_20000391 = FUN_08008c28();
  if (DAT_20000391 == '\x02') {
    DAT_20000392 = 0;
    DAT_2000032a = 0;
    DAT_20000390 = '\x01';
  }
  else if (DAT_20000391 == '\0') {
    DAT_20000392 = 0;
    DAT_2000032a = 0;
  }
  else if (DAT_20000391 == '\x01') {
    DAT_20000392 = 0;
    if (DAT_20000390 == '\x01') {
      FUN_0800b764(0x10,1);
    }
    else {
      DAT_2000032a = 0;
      FUN_0800a4e4(0x10);
      DAT_20000390 = '\0';
    }
  }
  return DAT_20000391;
}



/* ==== 0800c650 FUN_0800c650 ==== */

undefined4 FUN_0800c650(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  short local_1c8 [6];
  undefined2 local_1bc;
  undefined2 local_1ba;
  undefined2 local_1b8;
  undefined2 local_1b6;
  undefined2 local_1b4;
  undefined2 local_1b2;
  undefined2 local_1b0;
  undefined2 local_1ae;
  undefined2 local_1ac;
  undefined2 local_1aa;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined2 local_198;
  undefined2 local_196;
  undefined2 local_194;
  undefined2 local_192;
  undefined2 local_190;
  undefined2 uStack_164;
  undefined2 uStack_162;
  undefined2 uStack_160;
  undefined2 uStack_15e;
  undefined2 uStack_15c;
  undefined2 uStack_15a;
  uint local_158;
  undefined2 uStack_154;
  undefined2 uStack_152;
  undefined1 uStack_14d;
  undefined2 uStack_14c;
  short local_148 [64];
  undefined4 local_c8 [32];
  undefined1 auStack_48 [52];
  
  while ((DAT_200001c9 = DAT_200001c9 + 1, DAT_200001c9 < 4 && (iVar1 = FUN_080074e4(0), iVar1 != 0x9873))) {
    FUN_08010ab8(500);
    FUN_080032d4(local_c8,&DAT_0800c884,"goto0x9875");
    FUN_0800d46c(local_c8,0x32);
  }
  thunk_FUN_08009f8a(0x8500200,0x85002c0,local_1c8);
  iVar1 = FUN_080074e4(0);
  if (iVar1 == 0x9873) {
    DAT_200001c9 = 2;
    if ((local_148[0] != -0x678d) || (local_1c8[0] != -0x678d)) {
      FUN_0800321c(local_148,local_1c8,0xc0);
      FUN_080032d4(local_c8,"%s %x ","Rease+writebk  ",0x803a000);
      FUN_0800d46c(local_c8,0x32);
    }
  }
  else {
    DAT_200001c9 = 1;
    FUN_0800fd18();
    local_1c8[0] = -0x678d;
    local_1c8[1] = 0;
    local_1c8[2] = 1;
    local_1c8[3] = 700;
    local_1c8[4] = 1000;
    local_1c8[5] = DAT_200001ce;
    local_1bc = 1000;
    local_1ba = 0;
    local_1b8 = 0;
    local_1b6 = 0;
    local_1b4 = 0;
    local_1b2 = 0x60;
    local_1b0 = 0xce4;
    local_1ae = 0xce4;
    local_1ac = 0xce4;
    local_1aa = 0;
    local_1a4 = 0x3f800000;
    local_1a0 = 0x3f800000;
    local_19c = 0;
    local_198 = 0x14;
    local_196 = 0;
    local_194 = 0;
    local_192 = 0x10;
    local_190 = 0;
    uVar3 = 0x3c;
    do {
      uVar2 = uVar3 + 1 & 0xffff;
      *(undefined1 *)((int)&DAT_2000035a + uVar3) = *(undefined1 *)((int)local_1c8 + uVar3);
      uVar3 = uVar2;
    } while (uVar2 < 0x50);
    uStack_164 = 0;
    uStack_162 = 0;
    uStack_160 = 0;
    uStack_15e = 0;
    uStack_15c = 0;
    uStack_15a = 0;
    local_158 = DAT_20006398;
    DAT_2000639c = 0x203d;
    FUN_0800fd18();
    local_158 = local_158 & 0xffff;
    uStack_154 = 0;
    if (DAT_200063a5 != -0x45) {
      DAT_200063a0 = 0;
      DAT_200063a2 = 0;
      DAT_200063a3 = 0;
      DAT_200063a4 = 0;
      DAT_200063a5 = -0x45;
      uVar3 = 0x76;
      uStack_152 = 0;
      do {
        *(undefined1 *)((int)local_1c8 + uVar3) = 0;
        uVar3 = uVar3 + 1 & 0xffff;
      } while (uVar3 < 0x7b);
      uStack_14d = 0xbb;
    }
    uStack_14c = 10;
    DAT_200063e8 = 300;
    local_148[0] = 300;
    FUN_0800fd18();
    FUN_08013dc8(0x8500200,0xc0,local_1c8);
    thunk_FUN_08009f8a(0x8500200,0x85002c0,local_c8);
    iVar1 = FUN_08003480(local_1c8,local_c8,0xc0);
    if (iVar1 == 0) {
      uVar4 = FUN_080074e4(0);
      FUN_080032d4(auStack_48,"flash_write ok %x %d ",0x8500200,uVar4);
    }
    else {
      FUN_08013dc8(0x8500200,0xc0,local_1c8);
      FUN_080032d4(auStack_48,&DAT_0800c8a8,"Rease+write  ");
    }
    FUN_0800d46c(auStack_48,0x32);
    if ((local_148[0] != -0x678d) && (local_148[0] != local_1c8[0])) {
      FUN_0800321c(local_148,local_1c8,0xc0);
      FUN_080032d4(local_c8,"%s %x ","Rease+writebk  ",0x803a000);
      FUN_0800d46c(local_c8,0x32);
    }
    if (3 < DAT_200001c9) {
      DataSynchronizationBarrier(0xf);
      DAT_e000ed0c = 0x5fa0004;
      DataSynchronizationBarrier(0xf);
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
  }
  local_c8[0] = 0;
  FUN_08013dc8(0x8500bf1,1,local_c8);
  return 0;
}



/* ==== 0800c8f0 vec-1_0800c8f0 ==== */

void vec_1_0800c8f0(void)

{
  int iVar1;
  
  DAT_2000024c = DAT_2000024c + 1;
  FUN_080077e8();
  FUN_08004c14();
  FUN_080065a4();
  FUN_08008bec();
  iVar1 = FUN_0801395c();
  if (iVar1 != 1) {
    FUN_08013458();
  }
  return;
}



/* ==== 0800c91c FUN_0800c91c ==== */

void FUN_0800c91c(void)

{
  DAT_20000430 = FUN_08005a94();
  return;
}



/* ==== 0800c92c FUN_0800c92c ==== */

void FUN_0800c92c(void)

{
  DAT_20000430 = FUN_08005a94();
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



/* ==== 0800c980 FUN_0800c980 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800c980(void)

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
  DAT_200002c3 = '\0';
  DAT_200002c4 = '\0';
  DAT_200002c5 = 0;
  DAT_200002c6 = 0;
  DAT_200002c7 = 0;
  DAT_20000288 = 0;
  DAT_200002c8 = 0;
  DAT_200002c9 = 0;
  DAT_200002ca = 0;
  FUN_0800c650();
  FUN_08009fd0(0);
  FUN_0800fd18();
  FUN_0800a4a4();
  FUN_08005190();
  FUN_08007490(0x3c,local_34[0],0x14);
  iVar3 = FUN_0800356c(local_34[0],"KSC02",5);
  if (((iVar3 != 0) || (0x19 < local_5b - 0x41)) || (0x19 < local_5a - 0x41)) {
    FUN_0800321c(local_34,"KSC02AV0222408***",0x18);
    iVar3 = FUN_0800356c(local_1c,"KSC02",5);
    if (((iVar3 != 0) || (0x19 < local_46 - 0x41)) || (0x19 < local_45 - 0x41)) {
      do {
        (&DAT_200003ab)[uVar5] = *(undefined1 *)((int)local_34 + uVar5);
        uVar5 = uVar5 + 1 & 0xff;
      } while (uVar5 < 0x14);
    }
    uVar5 = 0;
    do {
      (&DAT_20000396)[uVar5] = *(undefined1 *)((int)local_34 + uVar5);
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 0x14);
    FUN_0800fd18();
    FUN_080074f0(0x3c,&DAT_20000396,0x14);
    FUN_080084e0();
    FUN_0800fd18();
    FUN_08007564(0xc0,0);
    FUN_08007564(0x30,0);
    FUN_08007564(0x3a,0);
    FUN_0800fd18();
    DAT_20000288 = 0;
    DAT_200002c8 = 0;
    FUN_08005190();
    FUN_0800fd18();
    FUN_0800ff58(0);
  }
  FUN_0800fd18();
  FUN_08005190();
  iVar3 = switchD_080097d8::caseD_d6();
  iVar4 = FUN_08009ae8();
  if ((iVar4 + iVar3 + uVar5 & 0xff) != 0) {
    FUN_08007564(0xc0,0);
    FUN_08007564(0x30,0);
    FUN_08007564(0x3a,0);
    DAT_20000288 = 0;
    DAT_200002c8 = 0;
    FUN_0800ff58(0);
  }
  FUN_0800ff58(0);
  FUN_0800fd18();
  FUN_08009cc4(0);
  FUN_0800844c();
  FUN_080084e0();
  FUN_0800770c(&DAT_2000639e);
  switchD_080097d8::caseD_7c(0);
  FUN_0800fd18();
  FUN_08009cb0();
  bVar1 = DAT_200002c5 & 0xfe;
  if (((DAT_200002c3 == '\0') && (DAT_200002c4 == '\0')) && (((DAT_200002c6 & 7) >> 1 == 0 && ((DAT_200002c7 & 0x7f) == 0)))) {
    DAT_200002c5 = DAT_200002c5 & 0xf6 | 6;
    FUN_08010e30(1);
    FUN_08010e30(2);
    bVar1 = DAT_200002c5;
  }
  DAT_200002c5 = bVar1;
  FUN_0800901c();
  FUN_08009f38(0x60);
  uVar2 = FUN_08006f7c();
  _DAT_200063cc = CONCAT31(_DAT_200063cd,uVar2);
  FUN_08009f38(0x50);
  uVar2 = FUN_08006f7c();
  _DAT_200063cc = CONCAT11(uVar2,DAT_200063cc);
  FUN_08009f38(0x40);
  uVar2 = FUN_08006f7c();
  _DAT_200063cc = CONCAT12(uVar2,_DAT_200063cc);
  FUN_08009f38(0x20);
  uVar2 = FUN_08006f7c();
  _DAT_200063cc = CONCAT13(uVar2,_DAT_200063cc);
  FUN_08009f38(0x10);
  uVar2 = FUN_08006f7c();
  _DAT_200063d0 = CONCAT31(_DAT_200063d1,uVar2);
  FUN_08009f38(0);
  uVar2 = FUN_08006f7c();
  _DAT_200063d0 = CONCAT11(uVar2,DAT_200063d0);
  FUN_0800360c(&DAT_200063d2,&DAT_200063cc,6);
  DAT_200063d8 = FUN_080122dc(_DAT_200063cc,_DAT_200063d0);
  DAT_200063de = 0;
  DAT_200063e4 = 0;
  return;
}



/* ==== 0800cbf4 FUN_0800cbf4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cbf4(int param_1)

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
    if (param_1 != 8) goto LAB_0800cc14;
    uVar1 = 0x15;
  }
  FUN_08007e4c(uVar1);
LAB_0800cc14:
  _DAT_40041db2 = _DAT_40041db2 | (ushort)param_1;
  return;
}



/* ==== 0800cc2c FUN_0800cc2c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cc2c(ushort param_1)

{
  _DAT_40041db4 = _DAT_40041db4 | param_1;
  return;
}



/* ==== 0800cc3c FUN_0800cc3c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cc3c(int param_1,undefined4 param_2)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  short extraout_r3;
  
  bVar2 = DAT_40020420;
  DAT_40020420 = bVar2 | 1;
  _DAT_40041db6 = 0xa0;
  FUN_0800cc2c(param_1,bVar2 | 1,1,param_2);
  sVar1 = extraout_r3 + -1;
  if (param_1 == 1) {
    FUN_08007cc0(0x12);
    FUN_080106c8(0x12);
    _DAT_40041d90 = 0x8000;
    _DAT_40041dba = _DAT_40041dba & 0xfffe;
    _DAT_40041f18 = sVar1;
  }
  else {
    if (param_1 == 2) {
      FUN_08007cc0(0x13);
      FUN_080106c8(0x13);
      _DAT_40041d92 = 0x8000;
      uVar3 = 2;
      _DAT_40041f1a = sVar1;
    }
    else if (param_1 == 4) {
      FUN_08007cc0(0x14);
      FUN_080106c8(0x14);
      _DAT_40041d94 = 0x8000;
      uVar3 = 4;
      _DAT_40041f64 = sVar1;
    }
    else {
      if (param_1 != 8) goto LAB_0800ccac;
      FUN_08007cc0(0x15);
      FUN_080106c8(0x15);
      _DAT_40041d96 = 0x8000;
      uVar3 = 8;
      _DAT_40041f66 = sVar1;
    }
    _DAT_40041dba = _DAT_40041dba & ~uVar3;
  }
LAB_0800ccac:
  FUN_0800cbf4(param_1);
  return;
}



/* ==== 0800ccf8 FUN_0800ccf8 ==== */

undefined4 FUN_0800ccf8(int param_1,int param_2)

{
  DAT_20000310 = 0;
  (**(code **)(param_1 + param_2 * 4))(0);
  return 0;
}



/* ==== 0800cf30 FUN_0800cf30 ==== */

void FUN_0800cf30(void)

{
  char cVar1;
  
  DAT_20000393 = 0;
  for (cVar1 = '\0'; cVar1 < '\x1e'; cVar1 = cVar1 + '\x01') {
    if ((&DAT_20006b48)[cVar1 * 8] != '\0') {
      if (*(int *)(&DAT_20006b4c + cVar1 * 8) == 0) {
        (&DAT_20006b48)[cVar1 * 8] = 0;
        (&DAT_20006b49)[cVar1 * 8] = 1;
      }
      else {
        *(int *)(&DAT_20006b4c + cVar1 * 8) = *(int *)(&DAT_20006b4c + cVar1 * 8) + -1;
      }
    }
  }
  return;
}



/* ==== 0800cfa0 FUN_0800cfa0 ==== */

void FUN_0800cfa0(void)

{
  undefined4 uVar1;
  
  FUN_0800b764(0,1);
  FUN_0800b764(1);
  FUN_0800b764(2,1);
  uVar1 = FUN_0800b714(1,0,500);
  FUN_0800b764(3,uVar1);
  FUN_0800b764(0x17,1);
  uVar1 = FUN_0800b714(0x14,10,0);
  FUN_0800b764(0xe,uVar1);
  FUN_0800b764(0xb,1);
  uVar1 = FUN_0800b714(0x14,0x3c,0);
  FUN_0800b764(0xd,uVar1);
  uVar1 = FUN_0800b714(0x14,0x3c,0);
  FUN_0800b764(0x1a,uVar1);
  uVar1 = FUN_0800b714(0x14,0x3c,0);
  FUN_0800b764(0x1b,uVar1);
  FUN_0800a4e4(0x12);
  FUN_0800a4e4(0x14);
  FUN_0800a4e4(0x15);
  FUN_0800a4e4(10);
  FUN_0800a4e4(0x18);
  FUN_0800a4e4(4);
  FUN_0800a4e4(5);
  FUN_0800a4e4(7);
  FUN_0800a4e4(6);
  FUN_0800a4e4(8);
  FUN_0800a4e4(0xf);
  FUN_0800a4e4(0xc);
  FUN_0800a4e4(0x10);
  FUN_0800a4e4(0x16);
  return;
}



/* ==== 0800d07c FUN_0800d07c ==== */

void FUN_0800d07c(void)

{
  undefined4 uVar1;
  
  FUN_08012dec();
  DAT_20000028 = FUN_08013c34("LedTIMERS",10,1,1,&LAB_08008cac_1);
  DAT_2000002c = FUN_08013c34("Dsg_OverTIMERS",2,1,2,&LAB_0800726c_1);
  DAT_20000030 = FUN_08013c34("WORK_TIMERS",1,1,3,&LAB_0800fef4_1);
  uVar1 = FUN_0801397c();
  FUN_08013cb8(DAT_20000028,1,uVar1,0,0);
  uVar1 = FUN_0801397c();
  FUN_08013cb8(DAT_2000002c,1,uVar1,0,0);
  uVar1 = FUN_0801397c();
  FUN_08013cb8(DAT_20000030,1,uVar1,0,0);
  FUN_08012f14(DAT_20000040);
  FUN_08012e04();
  return;
}



/* ==== 0800d138 FUN_0800d138 ==== */

uint FUN_0800d138(int param_1,int param_2)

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
        goto LAB_0800d160;
      }
      bVar3 = (char)param_1 + 0xa9;
    }
    uVar4 = (uint)bVar3;
  }
LAB_0800d160:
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



/* ==== 0800d190 FUN_0800d190 ==== */

undefined4 FUN_0800d190(uint param_1,uint param_2,uint param_3,uint param_4)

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
LAB_0800d1e2:
    uVar1 = 1;
  }
  else {
    if ((param_3 & 0xff) <= (param_1 & 0xff)) {
      local_13 = (byte)(param_1 >> 8);
      local_b = (byte)(param_3 >> 8);
      if (local_b < local_13) goto LAB_0800d1e2;
      if (local_b <= local_13) {
        local_12 = (byte)(param_1 >> 0x10);
        local_a = (byte)(param_3 >> 0x10);
        if (local_a < local_12) goto LAB_0800d1e2;
        if (local_a <= local_12) {
          local_11 = (byte)(param_1 >> 0x18);
          local_9 = (byte)(param_3 >> 0x18);
          if (local_9 < local_11) goto LAB_0800d1e2;
          if (local_9 <= local_11) {
            if (((param_4 & 0xff) < (param_2 & 0xff)) ||
               (((param_4 & 0xff) <= (param_2 & 0xff) && (local_f = (byte)(param_2 >> 8), local_7 = (byte)(param_4 >> 8), local_7 < local_f))))
            goto LAB_0800d1e2;
          }
        }
      }
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800d1ec FUN_0800d1ec ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d1ec(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_10;
  
  local_10 = param_4;
  iVar1 = FUN_0800d550(param_1,param_2,&local_10);
  if (iVar1 == 0) {
    _DAT_40041014 = 3;
    _DAT_40041016 = _DAT_40041016 & 0xfff0 | (ushort)(byte)local_10;
    _DAT_40041110 = (ushort)local_10._1_1_ << 9;
    _DAT_40041012 = _DAT_40041012 | 3;
    _DAT_40041112 = _DAT_40041110;
  }
  return;
}



/* ==== 0800d22c FUN_0800d22c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d22c(undefined4 param_1)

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
  FUN_0800d1ec(param_1);
  return;
}



/* ==== 0800d2ec FUN_0800d2ec ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d2ec(undefined1 param_1)

{
  DAT_40041110 = param_1;
  do {
  } while ((_DAT_40041000 & 0x7f) >> 5 != 0);
  return;
}



/* ==== 0800d304 FUN_0800d304 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d304(int param_1)

{
  undefined4 uVar1;
  
  _DAT_40041018 = _DAT_40041018 | 1;
  _DAT_4004101a = _DAT_4004101a | 1;
  _DAT_40041012 = _DAT_40041012 | 3;
  if (param_1 == 7) {
    FUN_08007c68(7);
    FUN_080106b0(7);
    uVar1 = 7;
  }
  else {
    FUN_08007c68(8);
    FUN_080106b0(8);
    FUN_080106e0(8,5);
    uVar1 = 8;
  }
  FUN_08007e20(uVar1);
  return;
}



/* ==== 0800d354 FUN_0800d354 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d354(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_10;
  
  local_10 = param_4;
  iVar1 = FUN_0800d550(param_1,param_2,&local_10);
  if (iVar1 == 0) {
    _DAT_40041214 = 3;
    _DAT_40041216 = (ushort)(byte)local_10;
    _DAT_40041310 = (ushort)local_10._1_1_ << 9;
    _DAT_40041212 = _DAT_40041212 | 3;
    _DAT_40041312 = _DAT_40041310;
  }
  return;
}



/* ==== 0800d388 FUN_0800d388 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d388(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 8;
  _DAT_40041214 = _DAT_40041214 | 3;
  FUN_08007d9c(10);
  FUN_08007d9c(0xb);
  FUN_08007d9c(0xc);
  FUN_08007c68(10);
  FUN_08007c68(0xb);
  FUN_08007c68(0xc);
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
  FUN_0800d354(param_1,param_2);
  return;
}



/* ==== 0800d46c FUN_0800d46c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800d46c(char *param_1,int param_2)

{
  if (param_2 == 0) {
    return 0x81;
  }
  DAT_20000096 = (short)param_2;
  for (DAT_200000c8 = param_1; *DAT_200000c8 != '\0'; DAT_200000c8 = DAT_200000c8 + 1) {
    DAT_40041310 = *DAT_200000c8;
    do {
    } while ((_DAT_40041200 & 0x7f) >> 5 != 0);
    DAT_20000096 = DAT_20000096 + -1;
  }
  return 0;
}



/* ==== 0800d4b4 FUN_0800d4b4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d4b4(undefined1 param_1)

{
  DAT_40041310 = param_1;
  do {
  } while ((_DAT_40041200 & 0x7f) >> 5 != 0);
  return;
}



/* ==== 0800d4cc FUN_0800d4cc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d4cc(int param_1)

{
  undefined4 uVar1;
  
  _DAT_40041218 = _DAT_40041218 | 1;
  _DAT_4004121a = _DAT_4004121a | 1;
  _DAT_40041212 = _DAT_40041212 | 3;
  if (param_1 == 10) {
    FUN_08007c68(10);
    FUN_080106b0(10);
    uVar1 = 10;
  }
  else {
    FUN_08007c68(0xb);
    FUN_080106b0(0xb);
    FUN_080106e0(0xb,0);
    uVar1 = 0xb;
  }
  FUN_08007e20(uVar1);
  return;
}



/* ==== 0800d51c FUN_0800d51c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d51c(void)

{
  FUN_08007d9c(10);
  FUN_08007d9c(0xb);
  _DAT_40041214 = _DAT_40041214 | 3;
  _DAT_4004121a = _DAT_4004121a & 0xfffe;
  FUN_08007c68(10);
  FUN_08007c68(0xb);
  return;
}



/* ==== 0800d550 FUN_0800d550 ==== */

undefined4 FUN_0800d550(undefined4 param_1,undefined4 param_2,undefined1 *param_3)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = 0;
  do {
    uVar1 = FUN_080036e0(param_1,(&DAT_080142f0)[uVar4]);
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



/* ==== 0800d7f8 FUN_0800d7f8 ==== */
/* failed */

/* ==== 0800d9b8 FUN_0800d9b8 ==== */

void FUN_0800d9b8(void)

{
  undefined4 uVar1;
  int iVar2;
  
  if (DAT_20000338 != '\0') {
    DAT_20000338 = '\0';
    FUN_0800a4e4(0x11);
    uVar1 = FUN_0800d138(DAT_20006713,DAT_20006714);
    iVar2 = FUN_080061b0(&DAT_2000670c);
    if (iVar2 == 0) {
      uVar1 = 2;
    }
    else {
      iVar2 = FUN_0800620c(&DAT_2000670c);
      if (iVar2 == 0) {
        uVar1 = 3;
      }
    }
    FUN_0800da48(uVar1);
    if (DAT_20000352 <= DAT_20000354) {
      DAT_20000354 = 0;
      DAT_20000352 = 0;
      return;
    }
    for (DAT_2000036c = 0; DAT_2000036c < DAT_20000352; DAT_2000036c = DAT_2000036c + 1) {
      if (DAT_200001c3 == '\x02') {
        FUN_0800d2ec((&DAT_2000670c)[DAT_20000354]);
      }
      else {
        FUN_0800d4b4();
      }
      DAT_20000354 = DAT_20000354 + 1;
    }
    DAT_20000354 = 0;
  }
  return;
}



/* ==== 0800da48 FUN_0800da48 ==== */
/* failed */

/* ==== 0800e74a FUN_0800e74a ==== */

void FUN_0800e74a(void)

{
  ushort uVar1;
  uint uVar2;
  int unaff_r4;
  uint unaff_r5;
  undefined1 *unaff_r6;
  int unaff_r7;
  
  FUN_080078c0();
  uVar1 = *(ushort *)(unaff_r7 + 0x1a);
  *(undefined1 *)(unaff_r4 + (uint)uVar1) = *unaff_r6;
  uVar2 = uVar1 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  *(short *)(unaff_r7 + 0x1a) = (short)uVar2 + 1;
  do {
    do {
      FUN_0800f8c2();
    } while (1 < unaff_r5);
    FUN_0800acc4(unaff_r5 - 1 & 0xff,&DAT_20000352);
  } while( true );
}



/* ==== 0800e894 FUN_0800e894 ==== */

void FUN_0800e894(void)

{
  uint uVar1;
  int unaff_r4;
  uint unaff_r5;
  undefined1 *unaff_r6;
  
  FUN_080078c0();
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar1 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar1 + 1;
  do {
    do {
      FUN_0800f8c2();
    } while (1 < unaff_r5);
    FUN_0800acc4(unaff_r5 - 1 & 0xff,&DAT_20000352);
  } while( true );
}



/* ==== 0800ea34 FUN_0800ea34 ==== */

void FUN_0800ea34(undefined1 param_1)

{
  short sVar1;
  uint uVar2;
  uint uVar3;
  undefined1 uVar4;
  int unaff_r4;
  undefined1 *unaff_r6;
  
  FUN_0800e74a(param_1,&DAT_20000394);
  uVar2 = (uint)DAT_2000639e;
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  FUN_080078c0((uVar2 & 0xffff) >> 8,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar3 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = unaff_r6[1];
  sVar1 = (short)uVar3;
  do {
    DAT_20000352 = sVar1 + 1;
    FUN_0800ea34(uVar2);
    if ((int)((uint)DAT_20000288 << 0x18) < 0) {
      uVar4 = 0x30;
      *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = 0x30;
    }
    else {
      *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = 0x30;
      uVar4 = 0x31;
    }
    *(undefined1 *)(unaff_r4 + (uint)(ushort)(DAT_20000352 + 1)) = uVar4;
    DAT_20000352 = DAT_20000352 + 2;
    FUN_080078c0(DAT_20006476 >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_20006476,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_200064a8 >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_200064a8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_2000648c >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_2000648c,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_20006478 >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_20006478,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_200064aa >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_200064aa,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_2000648e >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    sVar1 = (short)uVar2;
    uVar2 = (uint)(byte)DAT_2000648e;
  } while( true );
}



/* ==== 0800f356 FUN_0800f356 ==== */

void FUN_0800f356(void)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  undefined1 uVar4;
  int unaff_r4;
  undefined1 *unaff_r6;
  
  if ((int)((uint)DAT_20000288 << 0x19) < 0) {
    uVar4 = 0x30;
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = 0x30;
  }
  else {
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = 0x30;
    uVar4 = 0x31;
  }
  *(undefined1 *)(unaff_r4 + (uint)(ushort)(DAT_20000352 + 1)) = uVar4;
  DAT_20000352 = DAT_20000352 + 2;
  FUN_080078c0(DAT_20006472 >> 8,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar2 + 1;
  FUN_080078c0((undefined1)DAT_20006472,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar2 + 1;
  iVar3 = FUN_08011a60(&DAT_20000396,0xe);
  if (iVar3 == 0) {
    DAT_200064a4 = FUN_080074e4(0xf0);
    DAT_200064a6 = FUN_080074e4(0xf6);
  }
  FUN_080078c0(DAT_200064a4 >> 8,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar2 + 1;
  FUN_080078c0((undefined1)DAT_200064a4,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar2 + 1;
  FUN_080078c0(DAT_20006488 >> 8,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar2 + 1;
  FUN_080078c0((undefined1)DAT_20006488,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar2 + 1;
  FUN_080078c0(DAT_20006474 >> 8,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar2 + 1;
  FUN_080078c0((undefined1)DAT_20006474,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar2 + 1;
  FUN_080078c0(DAT_200064a6 >> 8,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar2 + 1;
  FUN_080078c0((undefined1)DAT_200064a6,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar2 + 1;
  FUN_080078c0(DAT_2000648a >> 8,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  sVar1 = (short)uVar2;
  uVar4 = (undefined1)DAT_2000648a;
  do {
    DAT_20000352 = sVar1 + 1;
    FUN_0800ea34(uVar4);
    if ((int)((uint)DAT_20000288 << 0x18) < 0) {
      uVar4 = 0x30;
      *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = 0x30;
    }
    else {
      *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = 0x30;
      uVar4 = 0x31;
    }
    *(undefined1 *)(unaff_r4 + (uint)(ushort)(DAT_20000352 + 1)) = uVar4;
    DAT_20000352 = DAT_20000352 + 2;
    FUN_080078c0(DAT_20006476 >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_20006476,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_200064a8 >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_200064a8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_2000648c >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_2000648c,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_20006478 >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_20006478,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_200064aa >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_200064aa,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_2000648e >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    sVar1 = (short)uVar2;
    uVar4 = (undefined1)DAT_2000648e;
  } while( true );
}



/* ==== 0800f50a FUN_0800f50a ==== */

void FUN_0800f50a(void)

{
  uint uVar1;
  undefined1 uVar2;
  int unaff_r4;
  undefined1 *unaff_r6;
  
  do {
    if ((int)((uint)DAT_20000288 << 0x18) < 0) {
      uVar2 = 0x30;
      *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = 0x30;
    }
    else {
      *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = 0x30;
      uVar2 = 0x31;
    }
    *(undefined1 *)(unaff_r4 + (uint)(ushort)(DAT_20000352 + 1)) = uVar2;
    DAT_20000352 = DAT_20000352 + 2;
    FUN_080078c0(DAT_20006476 >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar1 + 1;
    FUN_080078c0((undefined1)DAT_20006476,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar1 + 1;
    FUN_080078c0(DAT_200064a8 >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar1 + 1;
    FUN_080078c0((undefined1)DAT_200064a8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar1 + 1;
    FUN_080078c0(DAT_2000648c >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar1 + 1;
    FUN_080078c0((undefined1)DAT_2000648c,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar1 + 1;
    FUN_080078c0(DAT_20006478 >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar1 + 1;
    FUN_080078c0((undefined1)DAT_20006478,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar1 + 1;
    FUN_080078c0(DAT_200064aa >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar1 + 1;
    FUN_080078c0((undefined1)DAT_200064aa,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar1 + 1;
    FUN_080078c0(DAT_2000648e >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar1 + 1;
    FUN_0800ea34((undefined1)DAT_2000648e);
  } while( true );
}



/* ==== 0800f750 FUN_0800f750 ==== */

void FUN_0800f750(void)

{
  short sVar1;
  uint uVar2;
  undefined1 uVar3;
  int unaff_r4;
  undefined1 *unaff_r6;
  uint uStack00000000;
  
  uStack00000000 = (uint)DAT_200064a2;
  if ((int)uStack00000000 < 0) {
    uStack00000000 = -uStack00000000;
  }
  FUN_080078c0((uStack00000000 & 0xffff) >> 8,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar2 + 1;
  FUN_080078c0(uStack00000000 & 0xff,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar2 + 1;
  FUN_0800e74a(DAT_2000030a,&DAT_20000394);
  uStack00000000 = (uint)DAT_2000639e;
  if ((int)uStack00000000 < 0) {
    uStack00000000 = -uStack00000000;
  }
  FUN_080078c0((uStack00000000 & 0xffff) >> 8,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar2 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
  sVar1 = (short)uVar2;
  uVar2 = uStack00000000;
  do {
    DAT_20000352 = sVar1 + 1;
    FUN_0800ea34(uVar2);
    if ((int)((uint)DAT_20000288 << 0x18) < 0) {
      uVar3 = 0x30;
      *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = 0x30;
    }
    else {
      *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = 0x30;
      uVar3 = 0x31;
    }
    *(undefined1 *)(unaff_r4 + (uint)(ushort)(DAT_20000352 + 1)) = uVar3;
    DAT_20000352 = DAT_20000352 + 2;
    FUN_080078c0(DAT_20006476 >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_20006476,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_200064a8 >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_200064a8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_2000648c >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_2000648c,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_20006478 >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_20006478,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_200064aa >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0((undefined1)DAT_200064aa,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar2 + 1;
    FUN_080078c0(DAT_2000648e >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar2 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar2 & 0xffff)) = unaff_r6[1];
    sVar1 = (short)uVar2;
    uVar2 = (uint)(byte)DAT_2000648e;
  } while( true );
}



/* ==== 0800f7f8 FUN_0800f7f8 ==== */

void FUN_0800f7f8(void)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int unaff_r4;
  int unaff_r5;
  undefined1 *unaff_r6;
  int unaff_r7;
  uint uStack00000000;
  int iStack00000004;
  undefined4 in_stack_00000024;
  uint in_stack_00000034;
  int in_stack_00000098;
  
  uStack00000000 = 0;
  iStack00000004 = unaff_r7 + 0x18;
  do {
    iVar1 = FUN_08010edc(7,iStack00000004,8);
    if (iVar1 == 0) {
      uVar2 = FUN_0800a530();
      DAT_2000030b = FUN_080036e0(uVar2,0x19);
      break;
    }
    *(undefined1 *)(unaff_r7 + 0x1a) = 0x2f;
    uVar2 = FUN_0800a530();
    DAT_2000030b = FUN_080036e0(uVar2,0x19);
    uStack00000000 = uStack00000000 + 1 & 0xff;
  } while (uStack00000000 < 3);
  FUN_080078c0(DAT_2000030b,&DAT_20000394);
  *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
  uVar3 = DAT_20000352 + 1;
  *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = unaff_r6[1];
  DAT_20000352 = (short)uVar3 + 1;
  FUN_0800fd18();
  FUN_0800a4f8(&DAT_2000670c,in_stack_00000024);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (unaff_r5 == 0xff)) && (1 < DAT_200001c2)) {
    switchD_08008dc6::caseD_c3(&DAT_2000670c,(ushort)DAT_200001c2 * (DAT_20000352 - 0x11) + 4);
    DAT_20000360 = 0;
    DAT_20000339 = (undefined1)in_stack_00000098;
    for (uVar3 = 1; uVar3 < DAT_20000352; uVar3 = uVar3 + 1 & 0xffff) {
      DAT_20000360 = (ushort)*(byte *)(unaff_r4 + uVar3) + DAT_20000360;
    }
  }
  else {
    if (0xc < DAT_20000352) {
      switchD_08008dc6::caseD_c3(&DAT_2000670c,DAT_20000352 - 0xd);
    }
    for (uVar3 = 1; uVar3 < DAT_20000352; uVar3 = uVar3 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar3) + in_stack_00000034 & 0xffff;
    }
    FUN_080078c0((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar3 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar3 + 1;
    FUN_080078c0(~in_stack_00000034 + 1 & 0xff,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar3 = DAT_20000352 + 1 & 0xffff;
    *(undefined1 *)(unaff_r4 + uVar3) = unaff_r6[1];
    uVar3 = uVar3 + 1;
    *(undefined1 *)(unaff_r4 + (uVar3 & 0xffff)) = 0xd;
    DAT_20000352 = (short)uVar3 + 1;
  }
  DAT_20000354 = 0;
  return;
}



/* ==== 0800f8a6 FUN_0800f8a6 ==== */

void FUN_0800f8a6(void)

{
  uint uVar1;
  undefined1 uVar2;
  int unaff_r4;
  int unaff_r5;
  undefined1 *unaff_r6;
  undefined4 in_stack_00000024;
  uint in_stack_00000034;
  int in_stack_00000098;
  
  if (DAT_200001c3 == '\x01') {
    FUN_080078c0(DAT_200001c2,&DAT_20000394);
    uVar1 = (uint)DAT_20000352;
    *(undefined1 *)(unaff_r4 + uVar1) = *unaff_r6;
    uVar2 = unaff_r6[1];
  }
  else {
    uVar1 = (uint)DAT_20000352;
    *(undefined1 *)(unaff_r4 + uVar1) = 0x30;
    uVar2 = 0x31;
  }
  *(undefined1 *)(unaff_r4 + (uVar1 + 1 & 0xffff)) = uVar2;
  DAT_20000352 = (short)(uVar1 + 1) + 1;
  FUN_0800fd18();
  FUN_0800a4f8(&DAT_2000670c,in_stack_00000024);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (unaff_r5 == 0xff)) && (1 < DAT_200001c2)) {
    switchD_08008dc6::caseD_c3(&DAT_2000670c,(ushort)DAT_200001c2 * (DAT_20000352 - 0x11) + 4);
    DAT_20000360 = 0;
    DAT_20000339 = (undefined1)in_stack_00000098;
    for (uVar1 = 1; uVar1 < DAT_20000352; uVar1 = uVar1 + 1 & 0xffff) {
      DAT_20000360 = (ushort)*(byte *)(unaff_r4 + uVar1) + DAT_20000360;
    }
  }
  else {
    if (0xc < DAT_20000352) {
      switchD_08008dc6::caseD_c3(&DAT_2000670c,DAT_20000352 - 0xd);
    }
    for (uVar1 = 1; uVar1 < DAT_20000352; uVar1 = uVar1 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar1) + in_stack_00000034 & 0xffff;
    }
    FUN_080078c0((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar1 + 1;
    FUN_080078c0(~in_stack_00000034 + 1 & 0xff,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1 & 0xffff;
    *(undefined1 *)(unaff_r4 + uVar1) = unaff_r6[1];
    uVar1 = uVar1 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = 0xd;
    DAT_20000352 = (short)uVar1 + 1;
  }
  DAT_20000354 = 0;
  return;
}



/* ==== 0800f8c2 FUN_0800f8c2 ==== */

void FUN_0800f8c2(void)

{
  uint uVar1;
  int unaff_r4;
  int unaff_r5;
  undefined1 *unaff_r6;
  undefined4 in_stack_00000024;
  uint in_stack_00000034;
  int in_stack_00000098;
  
  FUN_0800fd18();
  FUN_0800a4f8(&DAT_2000670c,in_stack_00000024);
  if ((((in_stack_00000098 == 0x42) || (in_stack_00000098 == 0x44)) && (unaff_r5 == 0xff)) && (1 < DAT_200001c2)) {
    switchD_08008dc6::caseD_c3(&DAT_2000670c,(ushort)DAT_200001c2 * (DAT_20000352 - 0x11) + 4);
    DAT_20000360 = 0;
    DAT_20000339 = (undefined1)in_stack_00000098;
    for (uVar1 = 1; uVar1 < DAT_20000352; uVar1 = uVar1 + 1 & 0xffff) {
      DAT_20000360 = (ushort)*(byte *)(unaff_r4 + uVar1) + DAT_20000360;
    }
  }
  else {
    if (0xc < DAT_20000352) {
      switchD_08008dc6::caseD_c3(&DAT_2000670c,DAT_20000352 - 0xd);
    }
    for (uVar1 = 1; uVar1 < DAT_20000352; uVar1 = uVar1 + 1 & 0xffff) {
      in_stack_00000034 = *(byte *)(unaff_r4 + uVar1) + in_stack_00000034 & 0xffff;
    }
    FUN_080078c0((~in_stack_00000034 + 1 & 0xffff) >> 8,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = unaff_r6[1];
    DAT_20000352 = (short)uVar1 + 1;
    FUN_080078c0(~in_stack_00000034 + 1 & 0xff,&DAT_20000394);
    *(undefined1 *)(unaff_r4 + (uint)DAT_20000352) = *unaff_r6;
    uVar1 = DAT_20000352 + 1 & 0xffff;
    *(undefined1 *)(unaff_r4 + uVar1) = unaff_r6[1];
    uVar1 = uVar1 + 1;
    *(undefined1 *)(unaff_r4 + (uVar1 & 0xffff)) = 0xd;
    DAT_20000352 = (short)uVar1 + 1;
  }
  DAT_20000354 = 0;
  return;
}



/* ==== 0800f9f0 FUN_0800f9f0 ==== */

undefined1 * FUN_0800f9f0(void)

{
  undefined1 *puVar1;
  
  if (((int)((uint)DAT_20000288 * 0x40000000) < 0) || (0x42480000 < DAT_200002e8)) {
    DAT_20000294 = 0;
    DAT_20000295 = 0;
    DAT_20000296 = 0;
    DAT_200002c9 = DAT_200002c9 & 0xfd;
    return &DAT_200002c8;
  }
  if ((undefined1 *)(uint)DAT_200002cc < (undefined1 *)(uint)DAT_20006468) {
    DAT_20000296 = 0;
    if (((int)((uint)DAT_200002c9 << 0x1e) < 0) || (DAT_20000294 = DAT_20000294 + 1, DAT_20000294 < 0x14)) goto LAB_0800fa5e;
    DAT_200002c9 = DAT_200002c9 | 2;
  }
  else {
    DAT_20000294 = 0;
    if ((-1 < (int)((uint)DAT_200002c9 << 0x1e)) || (DAT_20000296 = DAT_20000296 + 1, DAT_20000296 < 0x15)) goto LAB_0800fa5e;
    DAT_200002c9 = DAT_200002c9 & 0xfd;
  }
  DAT_20000296 = 0;
  DAT_20000294 = 0;
LAB_0800fa5e:
  puVar1 = (undefined1 *)((uint)DAT_200002c3 << 0x1e);
  if (((int)puVar1 < 0) || (puVar1 = (undefined1 *)(uint)DAT_20006498, puVar1 <= (undefined1 *)(uint)DAT_200002cc)) {
    DAT_20000295 = 0;
    return puVar1;
  }
  DAT_20000295 = DAT_20000295 + 1;
  puVar1 = (undefined1 *)(uint)DAT_20000295;
  if ((undefined1 *)(uint)DAT_20000305 <= puVar1) {
    DAT_20000295 = 0;
    DAT_200002c3 = DAT_200002c3 | 2;
    FUN_0800b764(7,1);
    puVar1 = (undefined1 *)((uint)DAT_200002c3 << 0x1c);
    if (-1 < (int)puVar1) {
      return (undefined1 *)(uint)DAT_200002c6;
    }
  }
  return puVar1;
}



/* ==== 0800fbd4 FUN_0800fbd4 ==== */

void FUN_0800fbd4(void)

{
  FUN_08007564(0x76,DAT_200063a0);
  FUN_0800750c(0x78,DAT_200063a2);
  FUN_0800750c(0x79,DAT_200063a3);
  FUN_0800750c(0x7a,DAT_200063a4);
  FUN_0800750c(0x7b,DAT_200063a5);
  return;
}



/* ==== 0800fc08 FUN_0800fc08 ==== */

undefined4 FUN_0800fc08(uint param_1)

{
  byte bVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  bool bVar5;
  bool bVar6;
  undefined8 uVar7;
  
  bVar1 = DAT_2000039c;
  DAT_20000448 = param_1;
  uVar2 = FUN_08004698();
  bVar6 = 0x55 < bVar1;
  bVar5 = bVar1 == 0x56;
  if (bVar5) {
    FUN_080140ac(uVar2,0x46027800);
    if (!bVar6 || bVar5) {
      uVar3 = FUN_08014220(uVar2,0x46027800);
      uVar3 = FUN_08004464(uVar3,0x44b5b0db);
      uVar2 = FUN_08014208(uVar2,0x46027800);
      uVar4 = 0x44b5b0db;
LAB_0800fc4e:
      uVar2 = FUN_08004464(uVar2,uVar4);
      FUN_08014100(uVar2,uVar3);
      FUN_08004410();
      uVar7 = FUN_0801173c();
      uVar2 = 0x408f9000;
LAB_0800fc68:
      FUN_08004168(0,uVar2,(int)uVar7,(int)((ulonglong)uVar7 >> 0x20));
      uVar2 = FUN_08003840();
      goto LAB_0800fcd8;
    }
  }
  else {
    bVar6 = 0x51 < bVar1;
    bVar5 = bVar1 == 0x52;
    if (bVar5) {
      FUN_080140ac(uVar2,0x46027800);
      if (!bVar6 || bVar5) {
        uVar3 = FUN_08014220(uVar2,0x46027800);
        uVar3 = FUN_08004464(uVar3,0x44b9cf91);
        uVar2 = FUN_08014208(uVar2,0x46027800);
        uVar2 = FUN_08004464(uVar2,0x44b9cf91);
        FUN_08014100(uVar2,uVar3);
        FUN_08004410();
        uVar7 = FUN_0801173c();
        uVar2 = 0x40892800;
        goto LAB_0800fc68;
      }
    }
    else {
      FUN_080140ac(uVar2,0x46027800);
      if (!bVar6 || bVar5) {
        uVar3 = FUN_08014220(uVar2,0x46027800);
        uVar3 = FUN_08004464(uVar3,0x44b9cf91);
        uVar2 = FUN_08014208(uVar2,0x46027800);
        uVar4 = 0x44b9cf91;
        goto LAB_0800fc4e;
      }
    }
  }
  uVar2 = DAT_200001d8;
LAB_0800fcd8:
  if ((param_1 < 0x1518) && (DAT_20000458 = DAT_20000458 + 1, 0x32 < DAT_20000458)) {
    DAT_20000458 = 0x32;
    uVar2 = 0;
  }
  return uVar2;
}



/* ==== 0800fd18 FUN_0800fd18 ==== */

void FUN_0800fd18(void)

{
  DAT_40021001 = 0xac;
  DAT_40020405 = 1;
  return;
}



/* ==== 0800fd30 FUN_0800fd30 ==== */

void FUN_0800fd30(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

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
  switchD_080097d8::caseD_4a(2,3);
  DAT_2000032a = 0;
  DAT_20000310 = 0;
  DAT_20000338 = 0;
  FUN_0800c92c();
  FUN_0800c91c();
  local_1c = DAT_20000430;
  iVar3 = FUN_080036e0(DAT_20000430,1000);
  if (iVar3 - 1U < 0x1000000) {
    DAT_e000e014 = iVar3 - 1U;
    uVar1 = DAT_e000ed20;
    DAT_e000ed20 = uVar1 & 0xffffff | 0xc0000000;
    DAT_e000e018 = 0;
    DAT_e000e010 = 7;
  }
  FUN_080036e0(local_1c,1000000);
  FUN_08010aa8();
  disableIRQinterrupts();
  FUN_08007004();
  enableIRQinterrupts();
  FUN_08008414();
  FUN_0800b644(1);
  FUN_0800b610(1);
  FUN_0800b588(1);
  FUN_08007688(1);
  FUN_0800d22c(DAT_20000430,0x2580);
  FUN_0800d304(8);
  DAT_20000240 = 0;
  FUN_0800fd18();
  FUN_0800901c();
  FUN_080076e4(0x3ef,&local_20);
  if (local_20 < 0xc) {
    local_20 = local_20 + 1;
  }
  else {
    local_20 = 1;
  }
  FUN_0800b5c0(0x3ef);
  FUN_0800a5a0();
  DAT_20006d93 = 3;
  FUN_08010a08();
  DAT_20000240 = 0;
  FUN_0800b77c(0);
  FUN_0800a5a0();
  FUN_08010b80();
  FUN_08010ce8();
  DAT_200002c6 = DAT_200002c6 & 0xf9;
  DAT_200002c5 = DAT_200002c5 | 8;
  FUN_0800a4e4(10);
  FUN_0800b764(0xb,1);
  uVar4 = FUN_0800b714(0x14,0x3c,0);
  FUN_0800b764(0xd,uVar4);
  DAT_20000240 = 0;
  FUN_08008554();
  FUN_08006e84(0,0);
  FUN_08006e84(0,0,2);
  FUN_08006e84(0,0,3);
  FUN_08012ee4(600);
  FUN_08010ce8();
  FUN_08014100(DAT_20006d30,0x42c80000);
  uVar2 = FUN_08004610();
  uVar4 = FUN_08004698(uVar2);
  FUN_08014100(uVar4,DAT_200002e4);
  DAT_200002e2 = FUN_08004610();
  FUN_08005e2c();
  FUN_0800901c();
  return;
}



/* ==== 0800ff58 FUN_0800ff58 ==== */

void FUN_0800ff58(int param_1)

{
  int iVar1;
  int iVar2;
  
  if (param_1 == 0) {
    iVar2 = 0xc0;
  }
  else {
    iVar2 = 0x240;
  }
  iVar1 = FUN_080074e4(iVar2);
  if (iVar1 != 0x3467) {
    FUN_08007564(iVar2 + 2,DAT_20006466);
    FUN_08007564(iVar2 + 4,DAT_20006496);
    FUN_08007564(iVar2 + 6,DAT_20006480);
    FUN_08007564(iVar2 + 8,DAT_20000304);
    FUN_08007564(iVar2 + 10,DAT_20006468);
    FUN_08007564(iVar2 + 0xc,DAT_20006498);
    FUN_08007564(iVar2 + 0xe,DAT_20006482);
    FUN_08007564(iVar2 + 0x10,DAT_20000305);
    FUN_08007564(iVar2 + 0x12,DAT_2000646a);
    FUN_08007564(iVar2 + 0x14,DAT_2000649a);
    FUN_08007564(iVar2 + 0x16,DAT_20006484);
    FUN_08007564(iVar2 + 0x18,DAT_20000306);
    FUN_08007564(iVar2 + 0x1a,DAT_2000646c);
    FUN_08007564(iVar2 + 0x1c,DAT_2000649c);
    FUN_08007564(iVar2 + 0x1e,DAT_20006486);
    FUN_08007564(iVar2 + 0x20,DAT_20000307);
    FUN_08007564(iVar2 + 0x22,DAT_2000646e);
    FUN_08007564(iVar2 + 0x24,DAT_2000649e);
    FUN_08007564(iVar2 + 0x26,DAT_20000308);
    FUN_08007564(iVar2 + 0x28,DAT_20006470);
    FUN_08007564(iVar2 + 0x2a,DAT_200064a0);
    FUN_08007564(iVar2 + 0x2c,DAT_20000309);
    FUN_08007564(iVar2 + 0x2e,DAT_20006472);
    FUN_08007564(iVar2 + 0x30,DAT_200064a4);
    FUN_08007564(iVar2 + 0x32,DAT_20006488);
    FUN_08007564(iVar2 + 0x34,DAT_20006474);
    FUN_08007564(iVar2 + 0x36,DAT_200064a6);
    FUN_08007564(iVar2 + 0x38,DAT_2000648a);
    FUN_08007564(iVar2 + 0x3a,DAT_20006476);
    FUN_08007564(iVar2 + 0x3c,DAT_200064a8);
    FUN_08007564(iVar2 + 0x3e,DAT_2000648c);
    FUN_08007564(iVar2 + 0x40,DAT_20006478);
    FUN_08007564(iVar2 + 0x42,DAT_200064aa);
    FUN_08007564(iVar2 + 0x44,DAT_2000648e);
    FUN_0800fd18();
    FUN_08007564(iVar2 + 0x46,DAT_2000647a);
    FUN_08007564(iVar2 + 0x48,DAT_200064ac);
    FUN_08007564(iVar2 + 0x4a,DAT_20006490);
    FUN_08007564(iVar2 + 0x4c,DAT_2000647c);
    FUN_08007564(iVar2 + 0x4e,DAT_2000647e);
    FUN_08007564(iVar2 + 0x50,DAT_200064a2);
    FUN_08007564(iVar2 + 0x52,DAT_2000030a);
    FUN_08007564(iVar2 + 0x54,DAT_2000030b);
    FUN_08007564(iVar2 + 100,DAT_20000334);
    FUN_08007564(iVar2 + 0x66,DAT_20000336);
    FUN_08007564(iVar2 + 0x68,DAT_200001a8);
    FUN_08007564(iVar2 + 0x6a,DAT_200001aa);
    FUN_08007564(iVar2 + 0x6c,DAT_200002d6);
    FUN_08007564(iVar2 + 0x6e,DAT_200002d4);
    FUN_08007564(iVar2 + 0x70,DAT_200064ae);
    FUN_08007564(iVar2 + 0x72,DAT_20006492);
    FUN_08007564(iVar2 + 0x74,DAT_200064b0);
    FUN_08007564(iVar2 + 0x76,DAT_20006494);
    FUN_08007564(iVar2 + 0x92,DAT_200001ca);
    FUN_08007564(iVar2,0x3467);
  }
  return;
}



/* ==== 080101e4 FUN_080101e4 ==== */

undefined4 FUN_080101e4(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_08007a74();
  if (iVar1 != 0) {
    FUN_08007a26(100);
    iVar1 = FUN_08007af6();
    if (iVar1 != 0) {
      FUN_08007a26(param_1);
      FUN_08007af6();
      FUN_08007a26(param_2);
      FUN_08007af6();
      FUN_08007ac2();
      return 1;
    }
  }
  FUN_08007ac2();
  return 0;
}



/* ==== 08010224 FUN_08010224 ==== */

undefined4 FUN_08010224(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_080101e4(0x60,DAT_200001bc);
  uVar2 = 0;
  if ((((iVar1 != 0) && (iVar1 = FUN_080101e4(0x50,DAT_200001bd), uVar2 = 0, iVar1 != 0)) &&
      (iVar1 = FUN_080101e4(0x40,DAT_200001be), uVar2 = 0, iVar1 != 0)) &&
     (((iVar1 = FUN_080101e4(0x20,DAT_200001bf), uVar2 = 0, iVar1 != 0 && (iVar1 = FUN_080101e4(0x10,DAT_200001c0), uVar2 = 0, iVar1 != 0)) &&
      (iVar1 = FUN_080101e4(0,DAT_200001c1), uVar2 = 0, iVar1 != 0)))) {
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 08010278 FUN_08010278 ==== */

void FUN_08010278(ushort *param_1,int param_2,int param_3)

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
  int local_28 [2];
  ushort *puStack_20;
  int local_1c;
  int local_18;
  
  local_28[0] = 0;
  if (DAT_200001e8 == '\0') {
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
  if ((DAT_200001e9 == '\0') || (local_18 == 0)) {
    DAT_200001e9 = '\x01';
    DAT_200001ea = 0;
    FUN_0800901c();
    FUN_080076e4(0x3f0,local_28);
    if ((local_28[0] < 0) || (0x13 < local_28[0])) {
      local_28[0] = 1;
    }
    else {
      local_28[0] = local_28[0] + 1;
    }
    FUN_0800b5c0(0x3f0,local_28[0]);
    FUN_08009f90();
    uVar1 = FUN_08006f7c(DAT_200001bc);
    (&DAT_200065bc)[DAT_200001ea] = uVar1;
    DAT_200001ea = DAT_200001ea + 1;
    uVar1 = FUN_08006f7c(DAT_200001bd);
    (&DAT_200065bc)[DAT_200001ea] = uVar1;
    DAT_200001ea = DAT_200001ea + 1;
    uVar1 = FUN_08006f7c(DAT_200001be);
    (&DAT_200065bc)[DAT_200001ea] = uVar1;
    DAT_200001ea = DAT_200001ea + 1;
    uVar1 = FUN_08006f7c(DAT_200001bf);
    (&DAT_200065bc)[DAT_200001ea] = uVar1;
    DAT_200001ea = DAT_200001ea + 1;
    uVar1 = FUN_08006f7c(DAT_200001c0);
    (&DAT_200065bc)[DAT_200001ea] = uVar1;
    DAT_200001ea = DAT_200001ea + 1;
    uVar1 = FUN_08006f7c(DAT_200001c1);
    (&DAT_200065bc)[DAT_200001ea] = uVar1;
    uVar4 = DAT_200001ea + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (undefined1)DAT_200063aa;
    uVar2 = DAT_200002dc;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)((ushort)DAT_200002dc >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)uVar2;
    uVar2 = DAT_200002cc;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)((ushort)DAT_200002cc >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)uVar2;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = DAT_200063e0;
    uVar2 = DAT_200002d8;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)((ushort)DAT_200002d8 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)uVar2;
    uVar2 = DAT_200002da;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)((ushort)DAT_200002da >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)uVar2;
    uVar2 = DAT_2000643c;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)((ushort)DAT_2000643c >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)uVar2;
    uVar2 = DAT_2000643e;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)((ushort)DAT_2000643e >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)uVar2;
    uVar4 = uVar4 + 1 & 0xff;
    if (((DAT_200002c3 & 0x34) == 0) && ((DAT_200002c9 & 0x3f) >> 4 == 0)) {
      uVar2 = DAT_20006444;
    }
    else {
      uVar2 = DAT_200063ba;
    }
    (&DAT_200065bc)[uVar4] = (char)((ushort)uVar2 >> 8);
    uVar4 = uVar4 + 1;
    (&DAT_200065bc)[uVar4 & 0xff] = (char)uVar2;
    uVar2 = DAT_20006446;
    uVar4 = (uint)(byte)((char)uVar4 + 1);
    (&DAT_200065bc)[uVar4] = (char)((ushort)DAT_20006446 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)uVar2;
    uVar6 = (uint)DAT_20006448;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)(uVar6 * 10 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)(uVar6 * 10);
    uVar2 = DAT_2000644c;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)((ushort)DAT_2000644c >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)uVar2;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = DAT_20006452;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = DAT_20006453;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = DAT_20006456;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = DAT_20006457;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = DAT_20006458;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = DAT_20006454;
    uVar2 = DAT_2000644e;
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)((ushort)DAT_2000644e >> 8);
    uVar4 = uVar4 + 1;
    (&DAT_200065bc)[uVar4 & 0xff] = (char)uVar2;
    DAT_200001ea = (char)uVar4 + 1;
    uVar2 = FUN_08011a7c("KSS16BA-3028-1.72",0xd,4);
    uVar4 = (uint)DAT_200001ea;
    (&DAT_200065bc)[uVar4] = (char)((ushort)uVar2 >> 8);
    uVar4 = uVar4 + 1 & 0xff;
    (&DAT_200065bc)[uVar4] = (char)uVar2;
    uVar4 = uVar4 + 1 & 0xff;
    uVar8 = FUN_08004162(DAT_2000638c);
    FUN_08004168((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0x47ae147b,0x3f847ae1);
    uVar1 = FUN_080040c8();
    (&DAT_200065bc)[uVar4] = uVar1;
    uVar4 = uVar4 + 1;
    uVar8 = FUN_08004162(DAT_200063a6);
    FUN_08004168((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0x9999999a,0x3fb99999);
    uVar1 = FUN_080040c8();
    (&DAT_200065bc)[uVar4 & 0xff] = uVar1;
    DAT_200001ea = (char)uVar4 + 1;
    if (local_18 == 0) {
      for (uVar4 = 0; uVar4 < DAT_200001ea; uVar4 = uVar4 + 1 & 0xff) {
        disableIRQinterrupts();
        iVar5 = (*DAT_20000238)(uVar7 + uVar4,(&DAT_200065bc)[uVar4]);
        if (iVar5 == 0) {
          DAT_200001e8 = 0;
          DAT_200001e9 = 0;
          DAT_200001eb = 0;
          return;
        }
        enableIRQinterrupts();
        FUN_08010ab8(3000);
        DAT_200001eb = DAT_200001eb + 1;
      }
      goto LAB_08010510;
    }
  }
  iVar5 = (*DAT_20000238)(uVar7 + DAT_200001eb,(&DAT_200065bc)[DAT_200001eb]);
  if (iVar5 == 0) {
    DAT_200001e8 = 0;
    DAT_200001e9 = 0;
    DAT_200001eb = 0;
    return;
  }
  DAT_200001eb = DAT_200001eb + 1;
LAB_08010510:
  if (DAT_200001ea <= DAT_200001eb) {
    DAT_200001e8 = '\0';
    DAT_200001eb = 0;
    DAT_200001e9 = '\0';
    uVar3 = *param_1 + 1;
    *param_1 = uVar3;
    if (local_1c == 0) {
      if (0x7ffe < (uVar3 & 0x7fff)) {
        *param_1 = 0;
      }
      FUN_08007564(0x14,*param_1);
    }
    else if ((uVar3 & 0x7fff) != 0) {
      *param_1 = 0x8000;
    }
  }
  return;
}



/* ==== 080105ec FUN_080105ec ==== */

short FUN_080105ec(byte *param_1,int param_2)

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



/* ==== 0801060c FUN_0801060c ==== */

void FUN_0801060c(void)

{
  FUN_0800a572();
  FUN_0800b574(8);
  FUN_0800a518();
  FUN_0800b574(8);
  FUN_0800a588();
  FUN_0800b574(8);
  FUN_0800a524();
  FUN_0800b574(8);
  return;
}



/* ==== 08010638 __ARM_common_switch8 ==== */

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
                    /* WARNING: Could not recover jumptable at 0x08010650. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(unaff_lr + (uint)*(byte *)(unaff_lr + uVar1) * 2))();
  return;
}



/* ==== 08010654 FUN_08010654 ==== */

uint FUN_08010654(int param_1,uint param_2)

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



/* ==== 08010680 FUN_08010680 ==== */

void FUN_08010680(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08010698 FUN_08010698 ==== */

void FUN_08010698(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 080106b0 FUN_080106b0 ==== */

void FUN_080106b0(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 080106c8 FUN_080106c8 ==== */

void FUN_080106c8(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 080106e0 FUN_080106e0 ==== */

void FUN_080106e0(uint param_1,uint param_2)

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



/* ==== 08010724 FUN_08010724 ==== */

void FUN_08010724(void)

{
  DataSynchronizationBarrier(0xf);
  DAT_e000ed0c = 0x5fa0004;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08010740 FUN_08010740 ==== */

void FUN_08010740(void)

{
  DataSynchronizationBarrier(0xf);
  DAT_e000ed0c = 0x5fa0004;
  DataSynchronizationBarrier(0xf);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0801075c FUN_0801075c ==== */

void FUN_0801075c(undefined4 *param_1,uint param_2,undefined4 param_3,undefined4 param_4)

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



/* ==== 08010808 FUN_08010808 ==== */

void FUN_08010808(void)

{
  FUN_08003c14(0,0x3ff00000,0,0);
  return;
}



/* ==== 0801081c FUN_0801081c ==== */

void FUN_0801081c(undefined4 param_1,undefined4 param_2)

{
  FUN_080043b0(param_1,param_2,1);
  return;
}



/* ==== 08010826 FUN_08010826 ==== */

void FUN_08010826(void)

{
  FUN_08003c14(0,0,0,0);
  return;
}



/* ==== 08010838 FUN_08010838 ==== */

void FUN_08010838(void)

{
  FUN_080043b0(0,0x70000000,0x301);
  return;
}



/* ==== 0801084c FUN_0801084c ==== */

void FUN_0801084c(void)

{
  FUN_080043b0(0,0x10000000);
  return;
}



/* ==== 08010860 FUN_08010860 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08010860(short param_1)

{
  short sVar1;
  
  sVar1 = FUN_080036f4((short)(_DAT_08500c6c - param_1) * 0x3c,(int)_DAT_08500c6c - (int)_DAT_08500c68);
  return (int)(short)(sVar1 + 0x19);
}



/* ==== 08010888 vec22_08010888 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec22_08010888(void)

{
  DAT_40006058 = 0;
  *DAT_2000004c = DAT_4004500f;
  DAT_2000004c = DAT_2000004c + 1;
  *DAT_20000050 = _DAT_4004500e;
  DAT_20000050 = DAT_20000050 + 1;
  DAT_20000054 = DAT_20000054 + 1;
  DAT_20000048 = FUN_08010860((int)_DAT_4004500e);
  return;
}



/* ==== 080108c8 FUN_080108c8 ==== */

void FUN_080108c8(void)

{
  undefined4 in_r3;
  undefined4 uVar1;
  undefined4 extraout_r3;
  int iVar2;
  
  iVar2 = 0;
  if ((DAT_20006d64 == '\0') && (DAT_20006d65 == '\0')) {
    return;
  }
  if (DAT_20006d66 == 0) goto LAB_0801095c;
  if (DAT_20006d66 >> 4 == 0) {
    if ((DAT_20006d66 & 0xf) == 0) {
      if ((DAT_20006d66 >> 4 != 0) && ((DAT_20006d66 & 0xf) != 0)) goto LAB_0801090c;
    }
    else if ((DAT_20006d66 >> 4 == 0) && (0x403ccccc < DAT_20006d1c)) {
      DAT_20006d73 = 0;
      DAT_20006d72 = 1;
    }
    else {
LAB_0801090c:
      DAT_20006d73 = 0;
      DAT_20006d72 = 0;
    }
  }
  else {
    if ((DAT_20006d66 & 0xf) != 0) goto LAB_0801090c;
    DAT_20006d72 = 0;
    DAT_20006d73 = 1;
  }
  uVar1 = 0x40866666;
  if ((DAT_20006d18 < 0x40866667) && (0x403fffff < DAT_20006d1c)) {
    DAT_20006d72 = 1;
    DAT_20006d73 = 1;
    if (DAT_20006d75 != '\0') {
      FUN_080110d0(4,0,0,0x40866666,in_r3);
      DAT_20006d75 = '\0';
      uVar1 = extraout_r3;
    }
    if (DAT_20006d76 != '\0') {
      FUN_080110d0(5,0,0,uVar1,in_r3);
      DAT_20006d76 = '\0';
    }
    iVar2 = 1;
  }
LAB_0801095c:
  if (DAT_20006d67 == '\0') {
    if (DAT_20006d71 != 0) {
      DAT_20006d71 = 0;
    }
  }
  else if (DAT_20006d71 < 3) {
    FUN_08012ee4(2000);
    DAT_20006d71 = DAT_20006d71 + 1;
    iVar2 = iVar2 + 1;
  }
  else {
    DAT_20006d73 = 0;
    DAT_20006d72 = 0;
  }
  if (DAT_20006d6a != '\0') {
    iVar2 = iVar2 + 1;
  }
  if (DAT_20006d6b != '\0') {
    DAT_20006d72 = 0;
    DAT_20006d73 = 0;
  }
  if (iVar2 != 0) {
    FUN_08010cb8();
    DAT_20006d64 = '\0';
    DAT_20006d65 = '\0';
  }
  return;
}



/* ==== 080109b8 FUN_080109b8 ==== */

void FUN_080109b8(void)

{
  int iVar1;
  undefined1 auStack_28 [36];
  
  FUN_080036dc(auStack_28,0x20);
  iVar1 = FUN_08010edc(3,auStack_28,0x20);
  DAT_20006d9a = (undefined1)iVar1;
  if (iVar1 == 0) {
    FUN_08011144(auStack_28,0x20,3);
    iVar1 = FUN_08010edc(4,auStack_28,0x20);
    if (iVar1 == 0) {
      FUN_08011144(auStack_28,0x20,4);
      FUN_08010c40();
      FUN_08010c90();
    }
  }
  return;
}



/* ==== 08010a08 FUN_08010a08 ==== */

void FUN_08010a08(void)

{
  if (DAT_20006d93 == '\x01') {
    FUN_080114a0();
    DAT_20006d93 = 2;
  }
  else {
    if (DAT_20006d93 != '\x03') {
      return;
    }
    FUN_08011314();
    FUN_080115c8();
    DAT_20006d93 = 0;
  }
  return;
}



/* ==== 08010a30 FUN_08010a30 ==== */

void FUN_08010a30(void)

{
  int iVar1;
  undefined1 auStack_28 [32];
  
  FUN_080036dc(auStack_28,0x20);
  iVar1 = FUN_08010edc(5,auStack_28,0x20);
  if (iVar1 != 0) {
    return;
  }
  FUN_080113b0(auStack_28,0x20);
  if ((DAT_20006d54 < 0x42a00001) && (DAT_20006d58 < 0xc1a00001)) {
    DAT_20006d6b = 0;
    DAT_20006d6e = 0;
  }
  else {
    if (DAT_20006d6e < 3) {
      DAT_20006d6e = DAT_20006d6e + 1;
      return;
    }
    if (DAT_20006d6e != 3) {
      return;
    }
    DAT_20006d6b = 1;
  }
  return;
}



/* ==== 08010a98 FUN_08010a98 ==== */

void FUN_08010a98(int param_1)

{
  DAT_20000034 = param_1;
  do {
  } while (0 < param_1);
  return;
}



/* ==== 08010aa8 FUN_08010aa8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08010aa8(undefined4 param_1)

{
  DAT_20000038 = param_1;
  _DAT_20000000 = 1;
  return;
}



/* ==== 08010ab8 FUN_08010ab8 ==== */

void FUN_08010ab8(int param_1)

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



/* ==== 08010aec FUN_08010aec ==== */

void FUN_08010aec(byte *param_1,uint param_2)

{
  uint uVar1;
  
  DAT_20006d69 = *param_1 & 3;
  DAT_20006d66 = 0;
  DAT_20006d68 = 0;
  for (uVar1 = 0; uVar1 < param_2 >> 5; uVar1 = uVar1 + 1 & 0xff) {
    DAT_20006d66 = DAT_20006d66 | (byte)(((param_1[uVar1 * 8] & 0x1f) >> 4) << uVar1) |
                   (byte)(((param_1[uVar1 * 8] & 0x3f) >> 5) << (uVar1 + 4 & 0xff));
    DAT_20006d68 = DAT_20006d68 | (byte)(((param_1[uVar1 * 8 + 1] & 3) >> 1) << (uVar1 + 4 & 0xff));
  }
  DAT_20006d68 = DAT_20006d68 | param_1[1] & 1;
  DAT_20006d67 = *param_1 >> 1 & 6;
  uVar1 = (param_1[1] & 0x7f) >> 6 | (uint)(*param_1 >> 7) << 1;
  DAT_20006d6a = (char)uVar1;
  if (((*param_1 >> 1 & 6) != 0 || DAT_20006d66 != 0) || (DAT_20006d68 != 0 || uVar1 != 0)) {
    DAT_20006d64 = 1;
  }
  return;
}



/* ==== 08010b80 FUN_08010b80 ==== */

void FUN_08010b80(void)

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
      (&DAT_20006d77)[uVar2] = cVar1;
    }
    uVar2 = uVar2 + 1 & 0xff;
    cVar3 = cVar1;
  } while (uVar2 < 0x18);
  return;
}



/* ==== 08010bd0 FUN_08010bd0 ==== */

void FUN_08010bd0(int param_1,uint param_2)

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
    uVar5 = FUN_08004a7c(*(undefined1 *)(param_1 + uVar1),*(undefined1 *)(param_1 + uVar1 + 1));
    uVar5 = FUN_08003c14((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x408f4000);
    uVar2 = FUN_08003840();
    (&DAT_20006d20)[uVar3] = uVar2;
    uVar6 = FUN_08003bb4((int)uVar6,uVar4,(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
  }
  DAT_20006d30 = FUN_08003840((int)uVar6,uVar4);
  return;
}



/* ==== 08010c40 FUN_08010c40 ==== */

void FUN_08010c40(void)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  
  uVar1 = 1;
  DAT_20006d18 = DAT_20006cc8;
  do {
    bVar2 = false;
    bVar3 = uVar1 == 0;
    FUN_080141b0((&DAT_20006cc8)[uVar1],DAT_20006d18);
    if (!bVar2 || bVar3) {
      DAT_20006d18 = (&DAT_20006cc8)[uVar1];
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x14);
  return;
}



/* ==== 08010c90 FUN_08010c90 ==== */

void FUN_08010c90(void)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  
  uVar1 = 1;
  DAT_20006d1c = DAT_20006cc8;
  do {
    bVar2 = false;
    bVar3 = uVar1 == 0;
    FUN_080141b0(DAT_20006d1c,(&DAT_20006cc8)[uVar1]);
    if (!bVar2 || bVar3) {
      DAT_20006d1c = (&DAT_20006cc8)[uVar1];
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x14);
  return;
}



/* ==== 08010cb8 FUN_08010cb8 ==== */

undefined4 FUN_08010cb8(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 auStack_28 [36];
  
  FUN_080036dc(auStack_28,0x20);
  FUN_08011468();
  iVar1 = FUN_08010edc(2,auStack_28,0x20);
  if ((iVar1 != 0) || (iVar1 = FUN_0801147a(auStack_28,0x20), uVar2 = 0, iVar1 != 0)) {
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 08010ce8 FUN_08010ce8 ==== */

void FUN_08010ce8(void)

{
  undefined4 in_r3;
  undefined4 uStack_8;
  
  uStack_8 = in_r3;
  FUN_0801135c(&uStack_8);
  return;
}



/* ==== 08010cf4 FUN_08010cf4 ==== */

void FUN_08010cf4(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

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
    if ((bool)cVar9) goto LAB_08010d86;
    uVar5 = (uint)DAT_200003ce;
    uVar6 = uVar5 + 1;
    uVar7 = uVar6 & 0xff;
    DAT_200003ce = (byte)uVar6;
    if ((int)uVar2 <= *(int *)(&DAT_20000408 + uVar5 * 4) + 6) {
      uVar2 = FUN_080036e0(uVar2,3,*(int *)(&DAT_20000408 + uVar5 * 4) + 6,&DAT_200003cc,param_4);
    }
    *(uint *)(&DAT_20000404 + uVar7 * 4) = uVar2;
    cVar9 = '\0';
    if (uVar7 < 5) goto LAB_08010d86;
    DAT_200003ce = 0;
    puVar3 = &DAT_20000408;
  }
  else {
    uVar5 = (uint)DAT_200003cf;
    uVar6 = uVar5 + 1;
    uVar7 = uVar6 & 0xff;
    DAT_200003cf = (byte)uVar6;
    if (*(int *)(&DAT_2000041c + uVar5 * 4) + -5 <= (int)uVar2) {
      cVar9 = (uVar2 + 0xffff & 1) != 0;
      uVar2 = uVar2 + 0xffff >> 1;
      DAT_200003cf = 1;
      DAT_20000420 = uVar2;
      goto LAB_08010d86;
    }
    *(uint *)(&DAT_20000418 + uVar7 * 4) = uVar2;
    cVar9 = '\0';
    if (uVar7 < 5) goto LAB_08010d86;
    DAT_200003cf = 0;
    puVar3 = &DAT_2000041c;
  }
  cVar9 = '\0';
  uVar1 = FUN_080119b8(puVar3,5);
  uVar2 = (uint)uVar1;
LAB_08010d86:
  uVar10 = FUN_08004152((int)(short)uVar2);
  uVar10 = FUN_08004168((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0x5c28f5c3,0x4022028f);
  uVar10 = FUN_08003c14((int)uVar10,(int)((ulonglong)uVar10 >> 0x20),0,0x408f4000);
  uVar8 = (undefined4)((ulonglong)uVar10 >> 0x20);
  uVar4 = (undefined4)uVar10;
  FUN_08013f64(uVar4,uVar8,0x33333333,0x3fd33333);
  if (cVar9 == '\0') {
    DAT_20006d92 = 2;
  }
  else {
    FUN_08013f00(uVar4,uVar8,0x33333333,0xbfd33333);
    if (cVar9 == '\0') {
      DAT_20006d92 = 1;
    }
    else {
      DAT_20006d92 = 0;
    }
  }
  DAT_20006d5c = FUN_08003840(uVar4,uVar8);
  FUN_08014100(DAT_20006d5c,0xc47a0000);
  FUN_0800b6b4();
  return;
}



/* ==== 08010e08 FUN_08010e08 ==== */

void FUN_08010e08(void)

{
  FUN_08010b80();
  FUN_080092b4(&DAT_20006d90,0,0x14);
  FUN_08008580();
  return;
}



/* ==== 08010e24 FUN_08010e24 ==== */

void FUN_08010e24(undefined4 param_1)

{
  FUN_080110d0(param_1,0);
  return;
}



/* ==== 08010e30 FUN_08010e30 ==== */

void FUN_08010e30(undefined4 param_1)

{
  FUN_080110d0(param_1,0,1);
  return;
}



/* ==== 08010e3c FUN_08010e3c ==== */

undefined4 FUN_08010e3c(int param_1,undefined1 *param_2,uint param_3)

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
  FUN_08009798(1,6);
  FUN_08010ab8(iVar4);
  uVar3 = 0;
  local_28 = &DAT_080144b4 + local_20 * 4;
  do {
    FUN_0800a5e4(local_28[uVar3],iVar4);
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 4);
  for (uVar3 = 0; uVar3 < param_3; uVar3 = uVar3 + 1 & 0xff) {
    uVar1 = FUN_0800a5e4(0xff,iVar4);
    local_48[uVar3] = uVar1;
  }
  FUN_08010ab8(iVar4);
  switchD_080097d8::caseD_4a(1,6);
  FUN_08010ab8(iVar4 << 1);
  iVar4 = FUN_08011670(local_48,param_3,auStack_24);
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



/* ==== 08010edc FUN_08010edc ==== */

undefined4 FUN_08010edc(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  byte bVar2;
  
  bVar2 = 0;
  do {
    iVar1 = FUN_08010e3c(param_1,param_2,param_3);
    if (iVar1 == 0) {
      return 0;
    }
    bVar2 = bVar2 + 1;
  } while (bVar2 < 3);
  return 5;
}



/* ==== 08010f00 FUN_08010f00 ==== */

undefined4 FUN_08010f00(int param_1,undefined1 *param_2,uint param_3)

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
      goto LAB_08010f62;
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
    FUN_08011630(auStack_4d + uVar4,6);
  }
LAB_08010f62:
  FUN_08009798(1,6);
  local_24 = local_28 << 1;
  FUN_08010ab8();
  uVar5 = 0;
  iVar3 = local_20 * 4;
  do {
    FUN_0800a5e4((&DAT_080144b4)[uVar5 + iVar3],local_28);
    FUN_08010ab8(local_28);
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 4);
  for (uVar5 = 0; uVar5 < param_3; uVar5 = uVar5 + 1 & 0xff) {
    FUN_0800a5e4(local_48[uVar5],local_28);
    FUN_08010ab8(local_28);
  }
  FUN_08010ab8(local_28);
  switchD_080097d8::caseD_4a(1,6);
  FUN_08010ab8(local_24);
  return 0;
}



/* ==== 08010fcc FUN_08010fcc ==== */

undefined4 FUN_08010fcc(int param_1,int param_2,uint param_3)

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
    iVar1 = FUN_08010f00(local_20,local_1c,local_18,local_48 + 0x34);
    if (iVar1 == 0) {
      if (local_20 == 0) {
        local_28 = 6;
      }
      else if (local_20 == 1) {
        local_28 = 7;
      }
      iVar1 = FUN_08010edc(local_28,local_48,local_18);
      if (iVar1 == 0) {
        uVar3 = 0;
        do {
          if (local_18 >> 3 <= uVar3) {
            return 0;
          }
          uVar2 = 0;
          do {
            if (*(char *)(uVar3 * 6 + local_1c + uVar2) != local_48[uVar3 * 8 + uVar2]) goto LAB_08011040;
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 6);
          uVar3 = uVar3 + 1 & 0xff;
        } while( true );
      }
    }
LAB_08011040:
    bVar4 = bVar4 + 1;
    if (2 < bVar4) {
      return 5;
    }
  } while( true );
}



/* ==== 0801104c FUN_0801104c ==== */

undefined4 FUN_0801104c(int param_1,int param_2,uint param_3)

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
    iVar1 = FUN_08010f00(local_20,local_1c,local_18,local_48 + 0x34);
    enableIRQinterrupts();
    if (iVar1 == 0) {
      if (local_20 == 0) {
        local_28 = 6;
      }
      else if (local_20 == 1) {
        local_28 = 7;
      }
      iVar1 = FUN_08010edc(local_28,local_48,local_18);
      if (iVar1 == 0) {
        uVar3 = 0;
        do {
          if (local_18 >> 3 <= uVar3) {
            return 0;
          }
          uVar2 = 0;
          do {
            if (*(char *)(uVar3 * 6 + local_1c + uVar2) != local_48[uVar3 * 8 + uVar2]) goto LAB_080110c4;
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 6);
          uVar3 = uVar3 + 1 & 0xff;
        } while( true );
      }
    }
LAB_080110c4:
    bVar4 = bVar4 + 1;
    if (2 < bVar4) {
      return 5;
    }
  } while( true );
}



/* ==== 080110d0 FUN_080110d0 ==== */
/* failed */

/* ==== 08011144 FUN_08011144 ==== */

void FUN_08011144(int param_1,uint param_2,int param_3)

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
        cVar1 = (&DAT_20006d77)[uVar7 * 6 + uVar6];
      }
      else {
        cVar1 = (&DAT_20006d7a)[uVar7 * 6 + uVar6];
      }
      if (cVar1 != '\0') {
        uVar3 = (uint)(byte)(cVar1 - 1);
        uVar4 = uVar7 * 8 + uVar6 * 2 & 0xff;
        uVar8 = FUN_08004a60(*(undefined1 *)(param_1 + uVar4),*(undefined1 *)(param_1 + uVar4 + 1));
        FUN_08003c14((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),0,0x412e8480,uVar2,uVar3,iVar9,param_2);
        uVar5 = FUN_08003840();
        (&DAT_20006cc8)[uVar3] = uVar5;
      }
      uVar6 = uVar6 + 1 & 0xff;
    } while (uVar6 < 3);
  }
  return;
}



/* ==== 080111c4 FUN_080111c4 ==== */

void FUN_080111c4(int param_1,int param_2)

{
  uint uVar1;
  byte bVar2;
  byte bVar3;
  
  uVar1 = 0;
  do {
    if (param_1 == 0x12) {
      if (param_2 != 0) {
        bVar2 = (&DAT_200003d8)[uVar1 * 6];
        bVar3 = 0x80;
        goto LAB_08011202;
      }
      bVar2 = (&DAT_200003d8)[uVar1 * 6] & 0x7f;
LAB_08011228:
      (&DAT_200003d8)[uVar1 * 6] = bVar2;
    }
    else {
      if (param_1 == 0x17) {
        if (param_2 == 0) {
          bVar2 = (&DAT_200003d8)[uVar1 * 6];
          bVar3 = 0xfb;
LAB_08011226:
          bVar2 = bVar2 & bVar3;
          goto LAB_08011228;
        }
        bVar2 = (&DAT_200003d8)[uVar1 * 6];
        bVar3 = 4;
LAB_08011202:
        bVar2 = bVar2 | bVar3;
        goto LAB_08011228;
      }
      if (param_1 == 0x18) {
        if (param_2 == 0) {
          bVar2 = (&DAT_200003d8)[uVar1 * 6];
          bVar3 = 0xef;
          goto LAB_08011226;
        }
        bVar2 = (&DAT_200003d8)[uVar1 * 6];
        bVar3 = 0x10;
        goto LAB_08011202;
      }
      if (param_1 == 0x19) {
        if (param_2 == 0) {
          bVar2 = (&DAT_200003d8)[uVar1 * 6];
          bVar3 = 0xf7;
          goto LAB_08011226;
        }
        bVar2 = (&DAT_200003d8)[uVar1 * 6];
        bVar3 = 8;
        goto LAB_08011202;
      }
    }
    uVar1 = uVar1 + 1 & 0xff;
    if (3 < uVar1) {
      FUN_08010fcc(0,&DAT_200003d8,0x20);
      return;
    }
  } while( true );
}



/* ==== 0801125c FUN_0801125c ==== */

void FUN_0801125c(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined1 *puVar2;
  byte bVar3;
  byte bVar4;
  
  uVar1 = 0;
  do {
    if (param_1 == 0x10) {
      (&DAT_200003da)[uVar1 * 6] = (&DAT_200003da)[uVar1 * 6] & 199 | (byte)(param_2 << 3);
    }
    else {
      if (param_1 == 0x15) {
        if (param_2 == 0) {
          puVar2 = &DAT_200003d8 + uVar1 * 6;
          bVar3 = (&DAT_200003db)[uVar1 * 6] & 0xcf;
        }
        else {
          if (param_2 == 1) {
            puVar2 = &DAT_200003d8 + uVar1 * 6;
            bVar3 = (&DAT_200003db)[uVar1 * 6] & 0xcf;
            bVar4 = 0x10;
          }
          else if (param_2 == 2) {
            puVar2 = &DAT_200003d8 + uVar1 * 6;
            bVar3 = (&DAT_200003db)[uVar1 * 6] & 0xcf;
            bVar4 = 0x20;
          }
          else {
            puVar2 = &DAT_200003d8 + uVar1 * 6;
            bVar3 = (&DAT_200003db)[uVar1 * 6];
            bVar4 = 0x30;
          }
LAB_080112a2:
          bVar3 = bVar3 | bVar4;
        }
      }
      else {
        if (param_1 != 0x16) goto LAB_080112ee;
        if (param_2 != 0) {
          if (param_2 == 1) {
            puVar2 = &DAT_200003d8 + uVar1 * 6;
            bVar3 = (&DAT_200003db)[uVar1 * 6] & 0xf3;
            bVar4 = 8;
          }
          else {
            puVar2 = &DAT_200003d8 + uVar1 * 6;
            bVar3 = (&DAT_200003db)[uVar1 * 6];
            bVar4 = 0xc;
          }
          goto LAB_080112a2;
        }
        puVar2 = &DAT_200003d8 + uVar1 * 6;
        bVar3 = (&DAT_200003db)[uVar1 * 6] & 0xf3;
      }
      puVar2[3] = bVar3;
    }
LAB_080112ee:
    uVar1 = uVar1 + 1 & 0xff;
    if (3 < uVar1) {
      FUN_08010fcc(0,&DAT_200003d8,0x20,&DAT_200003d8,param_4);
      return;
    }
  } while( true );
}



/* ==== 08011314 FUN_08011314 ==== */

void FUN_08011314(void)

{
  switchD_080097d8::caseD_4a(1,4);
  FUN_08010ab8(1);
  FUN_08009798(1,4);
  FUN_08010ab8(1);
  switchD_080097d8::caseD_4a(1,4);
  FUN_08010ab8(1000);
  return;
}



/* ==== 08011344 FUN_08011344 ==== */

byte FUN_08011344(int param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  if (param_1 == 3) {
    bVar1 = DAT_200003d0 & 8;
  }
  return bVar1;
}



/* ==== 0801135c FUN_0801135c ==== */

void FUN_0801135c(undefined1 *param_1)

{
  int iVar1;
  undefined1 local_30;
  undefined1 local_2f;
  undefined1 local_29;
  
  FUN_080036dc(&local_30,0x20);
  iVar1 = FUN_08010edc(2,&local_30,0x20);
  DAT_200003d0 = local_30;
  DAT_200003d1 = local_2f;
  DAT_200003d2 = local_29;
  if (iVar1 == 0) {
    FUN_08010bd0(&local_30,0x20);
    FUN_08010cf4(&local_30,8);
    FUN_08010aec(&local_30,0x20);
  }
  *param_1 = (char)iVar1;
  return;
}



/* ==== 080113b0 FUN_080113b0 ==== */

void FUN_080113b0(int param_1,uint param_2)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  char cVar4;
  undefined8 uVar5;
  
  param_2 = param_2 >> 3;
  for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1 & 0xff) {
    uVar1 = uVar3 * 8 & 0xff;
    FUN_08004a60(*(undefined1 *)(param_1 + uVar1),*(undefined1 *)(param_1 + uVar1 + 1));
    uVar2 = FUN_08003840();
    (&DAT_20006d34)[uVar3] = uVar2;
    uVar1 = uVar3 * 8 + 2 & 0xff;
    uVar5 = FUN_08004a60(*(undefined1 *)(param_1 + uVar1),*(undefined1 *)(param_1 + uVar1 + 1));
    uVar5 = FUN_08003c14((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0,0x412e8480);
    uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x6f69446,0xc06f245f);
    FUN_08003bb4((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x147ae148,0x4081dc2e);
    uVar2 = FUN_08003840();
    (&DAT_20006d44)[uVar3] = uVar2;
  }
  DAT_20006d54 = DAT_20006d34;
  DAT_20006d58 = DAT_20006d34;
  if (1 < param_2) {
    for (uVar3 = 1; uVar3 < param_2; uVar3 = uVar3 + 1 & 0xff) {
      cVar4 = 0xdfff9337 < uVar3 * 4;
      FUN_080140ac(DAT_20006d54,(&DAT_20006d34)[uVar3]);
      if (cVar4 == '\0') {
        DAT_20006d54 = (&DAT_20006d34)[uVar3];
      }
      FUN_080141b0(DAT_20006d58,(&DAT_20006d34)[uVar3]);
      if (cVar4 == '\0') {
        DAT_20006d58 = (&DAT_20006d34)[uVar3];
      }
    }
  }
  return;
}



/* ==== 08011468 FUN_08011468 ==== */

void FUN_08011468(void)

{
  undefined4 in_r3;
  undefined1 local_8;
  undefined3 uStack_7;
  
  _local_8 = CONCAT31((int3)((uint)in_r3 >> 8),0xff);
  FUN_08010f00(8,&local_8,1);
  return;
}



/* ==== 0801147a FUN_0801147a ==== */

undefined4 FUN_0801147a(int param_1)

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



/* ==== 080114a0 FUN_080114a0 ==== */

longlong FUN_080114a0(void)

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
    FUN_08010f00(9,&local_10,1);
    iVar1 = FUN_08010edc(6,local_18,8);
    if (iVar1 != 0) {
      return (ulonglong)local_18[0] << 0x20;
    }
    bVar2 = bVar2 + 1;
  } while (bVar2 < 3);
  return CONCAT44(local_18[0],5);
}



/* ==== 080114d8 FUN_080114d8 ==== */
/* failed */

/* ==== 080115c8 FUN_080115c8 ==== */

void FUN_080115c8(void)

{
  int iVar1;
  byte bVar2;
  
  DAT_200003f2 = 0x2f;
  *(undefined1 *)(DAT_200003d4 + 2) = 0x2f;
  FUN_08008580();
  bVar2 = 0;
  while ((iVar1 = FUN_0801104c(0,&DAT_200003d8,0x20), iVar1 != 0 || (iVar1 = FUN_08010fcc(1,&DAT_200003f0,0x20), iVar1 != 0))) {
    bVar2 = bVar2 + 1;
    if (2 < bVar2) {
      return;
    }
  }
  return;
}



/* ==== 0801160c FUN_0801160c ==== */

undefined4 FUN_0801160c(void)

{
  int iVar1;
  
  iVar1 = FUN_0801125c(0x15,3);
  if (iVar1 == 0) {
    DAT_20006d99 = 8;
    DAT_20006d93 = 4;
    return 0;
  }
  return 0xff;
}



/* ==== 08011630 FUN_08011630 ==== */

void FUN_08011630(int param_1,uint param_2)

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



/* ==== 08011670 FUN_08011670 ==== */

undefined4 FUN_08011670(char *param_1,uint param_2,undefined1 *param_3)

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
    FUN_08011630(local_28,6);
    if ((local_22 != pcVar3[1]) || (local_21 != pcVar3[2])) {
      uVar5 = 1 << uVar4 & 0xffU | uVar5;
    }
    param_1 = pcVar3 + 3;
  }
  if (uVar5 == 0) {
    uVar2 = 0;
    DAT_20000044 = 0;
    DAT_200003cd = 0;
  }
  else {
    *local_18 = (char)uVar5;
    uVar2 = 3;
  }
  return uVar2;
}



/* ==== 080116e0 FUN_080116e0 ==== */

undefined4 FUN_080116e0(int param_1)

{
  undefined4 *puVar1;
  
  if (param_1 == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (param_1 == DAT_2000011c) {
    return 0;
  }
  FUN_08012dec();
  puVar1 = *(undefined4 **)(param_1 + 0x14);
  FUN_08012e04();
  if ((puVar1 != DAT_2000015c) && (puVar1 != DAT_20000160)) {
    if (puVar1 != (undefined4 *)&DAT_20000750) {
      if ((puVar1 == &DAT_2000073c) || (puVar1 == (undefined4 *)0x0)) {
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



/* ==== 0801173c FUN_0801173c ==== */

int FUN_0801173c(int param_1,uint param_2)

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
        iVar1 = FUN_0801081c(param_1);
        return iVar1;
      }
      if ((int)param_2 < 0) {
        return 0;
      }
      return param_1;
    }
    FUN_08013f64(param_1,param_2,0xfefa39ef);
    if (cVar8 == '\0') {
      FUN_080046a8(2);
      iVar1 = FUN_08010838();
      return iVar1;
    }
    FUN_08013f00(param_1,param_2,0xd52d3051,0xc0874910);
    if (cVar8 == '\0') {
      FUN_080046a8(2);
      iVar1 = FUN_0801084c();
      return iVar1;
    }
  }
  if (uVar7 < 0x3fd62e43) {
    cVar8 = 0x3e2fffff < uVar7;
    if (!(bool)cVar8) {
      uVar11 = FUN_08003bb4(param_1,param_2,0x8800759c,0x7e37e43c);
      FUN_08013f64((int)uVar11,(int)((ulonglong)uVar11 >> 0x20),0,0x3ff00000);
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
      uVar9 = FUN_08003bce(param_1,param_2,*(undefined4 *)(&DAT_08014628 + iVar1),*(undefined4 *)(&DAT_0801462c + iVar1));
      uVar12 = *(undefined8 *)(&DAT_08014638 + iVar1);
      iVar1 = ((int)param_2 >> 0x1f) * 2 + 1;
    }
    else {
      uVar9 = FUN_08004168(param_1,param_2,0x652b82fe,0x3ff71547);
      FUN_08003bb4((int)uVar9,(int)((ulonglong)uVar9 >> 0x20),*(undefined4 *)(&DAT_08014618 + iVar1),*(undefined4 *)(&DAT_0801461c + iVar1));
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
  uVar12 = FUN_0801075c(&LAB_08014648,5,(int)uVar9,uVar3);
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
  iVar2 = FUN_08010654();
  if (iVar2 == 4) {
    FUN_0801084c();
  }
  return iVar1;
}



/* ==== 080119b8 FUN_080119b8 ==== */

void FUN_080119b8(int param_1,int param_2)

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



/* ==== 080119d8 FUN_080119d8 ==== */

void FUN_080119d8(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint in_r3;
  uint uVar4;
  undefined8 uVar5;
  uint local_18;
  
  uVar1 = DAT_200001b0;
  DAT_200003d9 = 0;
  DAT_200003df = 0;
  DAT_200003e5 = 0;
  DAT_200003eb = 0;
  if (0x13 < DAT_200001a5) {
    DAT_200001a5 = 0;
  }
  uVar4 = 0;
  local_18 = in_r3;
  do {
    if ((uVar1 & 1 << uVar4) != 0) {
      for (uVar2 = uVar4; uVar2 < 0x18; uVar2 = uVar2 + 1 & 0xff) {
        if ((byte)(&DAT_20006d77)[uVar2] - 1 == uVar4) {
          local_18 = uVar2;
          break;
        }
      }
      uVar5 = FUN_080036e0(local_18,6);
      iVar3 = (int)uVar5 * 6;
      (&DAT_200003d9)[iVar3] = (&DAT_200003d9)[iVar3] | (byte)(1 << ((uint)((ulonglong)uVar5 >> 0x20) & 0xff));
    }
    uVar4 = uVar4 + 1 & 0xff;
    if (0x13 < uVar4) {
      if (uVar1 != DAT_200001b8) {
        DAT_200001b8 = uVar1;
        FUN_0801104c(0,&DAT_200003d8,0x20);
      }
      return;
    }
  } while( true );
}



/* ==== 08011a60 FUN_08011a60 ==== */

undefined4 FUN_08011a60(int param_1,int param_2)

{
  if (*(char *)(param_1 + param_2) == '*') {
    return 1;
  }
  return 0;
}



/* ==== 08011a70 FUN_08011a70 ==== */

undefined4 FUN_08011a70(void)

{
  return DAT_200002e8;
}



/* ==== 08011a7c FUN_08011a7c ==== */

undefined8 FUN_08011a7c(undefined4 param_1,int param_2,char param_3)

{
  int iVar1;
  bool bVar2;
  undefined4 local_18;
  
  iVar1 = 0;
  local_18 = param_2;
  while (bVar2 = param_3 != '\0', param_3 = param_3 + -1, bVar2) {
    *(char *)((int)&local_18 + iVar1) = "KSS16BA-3028-1.72"[param_2 + iVar1] + -0x30;
    iVar1 = (int)(char)((char)iVar1 + '\x01');
  }
  return CONCAT44(local_18,(uint)(ushort)((char)local_18 * 100 + local_18._2_1_ * 10 + (short)local_18._3_1_));
}



/* ==== 08011c1c FUN_08011c1c ==== */

void FUN_08011c1c(int param_1,int param_2)

{
  undefined2 uVar1;
  short sVar2;
  undefined2 *puVar3;
  int iVar4;
  int iVar5;
  
  for (iVar5 = 1; iVar5 < param_2; iVar5 = iVar5 + 1) {
    puVar3 = (undefined2 *)(iVar5 * 4 + param_1);
    uVar1 = *puVar3;
    sVar2 = puVar3[1];
    iVar4 = iVar5;
    while ((iVar4 = iVar4 + -1, -1 < iVar4 && (puVar3 = (undefined2 *)(iVar4 * 4 + param_1), (short)puVar3[1] < sVar2))) {
      puVar3[2] = *puVar3;
      puVar3[3] = puVar3[1];
    }
    iVar4 = iVar4 * 4 + param_1;
    *(undefined2 *)(iVar4 + 4) = uVar1;
    *(short *)(iVar4 + 6) = sVar2;
  }
  return;
}



/* ==== 08011c64 vec1_08011c64 ==== */

void vec1_08011c64(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007ea4(1);
  cVar2 = FUN_08007ea4(0x21);
  if (cVar1 != '\0') {
    FUN_08007be4(1);
    DAT_20000310 = 0;
    DAT_20000058 = DAT_20000058 + 1;
  }
  if (cVar2 != '\0') {
    FUN_08007be4(0x21);
    DAT_20000068 = DAT_20000068 + 1;
  }
  return;
}



/* ==== 08011cb4 vec2_08011cb4 ==== */

void vec2_08011cb4(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007ea4(2);
  cVar2 = FUN_08007ea4(0x22);
  if (cVar1 != '\0') {
    FUN_08007be4(2);
    DAT_20000310 = 0;
    DAT_2000005c = DAT_2000005c + 1;
  }
  if (cVar2 != '\0') {
    FUN_08007be4(0x22);
    DAT_2000006c = DAT_2000006c + 1;
  }
  return;
}



/* ==== 08011d04 vec3_08011d04 ==== */

void vec3_08011d04(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007ea4(3);
  cVar2 = FUN_08007ea4(0x23);
  if (cVar1 != '\0') {
    FUN_08007be4(3);
    DAT_20000310 = 0;
    DAT_20000060 = DAT_20000060 + 1;
  }
  if (cVar2 != '\0') {
    FUN_08007be4(0x23);
    DAT_20000310 = 0;
    DAT_20000070 = DAT_20000070 + 1;
  }
  return;
}



/* ==== 08011d54 vec4_08011d54 ==== */

void vec4_08011d54(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007ea4(4);
  cVar2 = FUN_08007ea4(0x24);
  if (cVar1 != '\0') {
    FUN_08007be4(4);
    DAT_20000064 = DAT_20000064 + 1;
  }
  if (cVar2 != '\0') {
    FUN_08007be4(0x24);
    DAT_20000310 = 0;
    DAT_20000074 = DAT_20000074 + 1;
  }
  return;
}



/* ==== 08011da4 FUN_08011da4 ==== */

undefined4 FUN_08011da4(uint param_1)

{
  int extraout_r1;
  int extraout_r1_00;
  
  if (((param_1 & 3) == 0) && ((FUN_080036f4(param_1,100), extraout_r1 != 0 || (FUN_080036f4(param_1,400), extraout_r1_00 == 0)))) {
    return 1;
  }
  return 0;
}



/* ==== 08011dcc FUN_08011dcc ==== */

undefined4 FUN_08011dcc(int param_1,uint param_2)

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
    uVar1 = FUN_0801081c();
    return uVar1;
  }
  if ((int)param_2 < 0x100000) {
    if ((param_2 & 0x7fffffff) == 0 && param_1 == 0) {
      FUN_080046a8(2);
      uVar1 = FUN_08010808();
      return uVar1;
    }
    if ((int)param_2 < 0) {
      FUN_080046a8(1);
      uVar1 = FUN_08010826();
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
    FUN_08013e9c(uVar1,uVar6,0,0);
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
    uVar17 = FUN_0801075c(&DAT_08014670,3,uVar5,uVar10);
    uVar17 = FUN_08004168((int)uVar17,(int)((ulonglong)uVar17 >> 0x20),uVar5,uVar10);
    uVar18 = FUN_0801075c(&DAT_08014688,4,uVar5,uVar10);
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



/* ==== 08012120 FUN_08012120 ==== */

void FUN_08012120(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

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
    FUN_0801081c(param_1);
    return;
  }
  if ((int)param_2 < 0x100000) {
    if ((param_2 & 0x7fffffff) == 0 && param_1 == 0) {
      FUN_080046a8(2);
      FUN_08010808();
      return;
    }
    if ((int)param_2 < 0) {
      FUN_080046a8(1);
      FUN_08010826();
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
  uVar5 = FUN_08011dcc((int)uVar5,uVar2 & 0xfffff | (iVar4 + 0x3ff) * 0x100000);
  uVar5 = FUN_08004168((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),0x1526e50e,0x3fdbcb7b);
  uVar7 = FUN_08004168((int)uVar6,uVar3,0x11f12b36,0x3d59fef3);
  uVar5 = FUN_08003bb4((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
  uVar6 = FUN_08004168((int)uVar6,uVar3,0x509f6000,0x3fd34413);
  FUN_08003bb4((int)uVar6,(int)((ulonglong)uVar6 >> 0x20),(int)uVar5,(int)((ulonglong)uVar5 >> 0x20));
  return;
}



/* ==== 0801220c FUN_0801220c ==== */

undefined8 FUN_0801220c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 *extraout_r2;
  undefined4 *puVar2;
  uint extraout_r3;
  uint uVar3;
  undefined4 uVar4;
  
  DAT_2000638e = 0;
  FUN_0800c92c();
  FUN_0800c91c();
  uVar4 = DAT_20000430;
  iVar1 = FUN_080036e0(DAT_20000430,1000);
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
  FUN_08010aa8();
  FUN_08007004();
  FUN_08004e20();
  FUN_08006e4c();
  FUN_0800c980();
  FUN_08008554();
  FUN_08006e84(0,0);
  FUN_08006e84(0,0,2);
  FUN_08006e84(0,0,3);
  uVar4 = 1;
  iVar1 = FUN_08013868(&LAB_08004e5c_1,"AppTaskCreate",0x80,0,1,&DAT_20000004);
  if (iVar1 != 1) {
    return CONCAT44(uVar4,0xffffffff);
  }
  FUN_08013248();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080122dc FUN_080122dc ==== */

undefined8 FUN_080122dc(uint param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uStack_20;
  
  iVar4 = (param_1 & 0xff) + 2000;
  iVar1 = FUN_08011da4(iVar4);
  iVar3 = ((param_1 >> 0x18) - 8) * 0xe10 + (param_2 & 0xff) * 0x3c +
          (param_2 >> 8 & 0xff) +
          ((uint)*(ushort *)(&UNK_08014482 + iVar1 * 0x18 + (param_1 >> 8 & 0xff) * 2) + (param_1 >> 0x10 & 0xff)) * 0x15180 +
          ((param_1 & 0xff) + 0x1e) * 0x1e13380 + -0x15180;
  for (iVar1 = 0x7b2; iVar1 < iVar4; iVar1 = iVar1 + 1) {
    iVar2 = FUN_08011da4(iVar1);
    if (iVar2 != 0) {
      iVar3 = iVar3 + 0x15180;
    }
  }
  return CONCAT44(uStack_20,iVar3);
}



/* ==== 08012364 FUN_08012364 ==== */

void FUN_08012364(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = DAT_20000128;
  FUN_08012ca0(DAT_2000011c + 4);
  if ((param_1 == -1) && (param_2 != 0)) {
    FUN_08012dd4(&DAT_20000750,DAT_2000011c + 4);
    return;
  }
  uVar2 = uVar1 + param_1;
  *(uint *)(DAT_2000011c + 4) = uVar2;
  if (uVar2 < uVar1) {
    FUN_08012da4(DAT_20000160,DAT_2000011c + 4);
  }
  else {
    FUN_08012da4(DAT_2000015c,DAT_2000011c + 4);
    if (uVar2 < DAT_20000144) {
      DAT_20000144 = uVar2;
      return;
    }
  }
  return;
}



/* ==== 080123bc FUN_080123bc ==== */

void FUN_080123bc(int param_1)

{
  uint uVar1;
  
  FUN_08012dec();
  DAT_20000124 = DAT_20000124 + 1;
  if (DAT_2000011c == 0) {
    DAT_2000011c = param_1;
    if (DAT_20000124 == 1) {
      uVar1 = 0;
      do {
        FUN_08012d88(&DAT_200005d4 + uVar1 * 5);
        uVar1 = uVar1 + 1;
      } while (uVar1 < 0xf);
      FUN_08012d88(&DAT_20000700);
      FUN_08012d88(&DAT_20000714);
      FUN_08012d88(&DAT_20000728);
      FUN_08012d88(&DAT_2000073c);
      FUN_08012d88(&DAT_20000750);
      DAT_2000015c = &DAT_20000700;
      DAT_20000160 = &DAT_20000714;
    }
  }
  else if ((DAT_20000130 == 0) && (*(uint *)(DAT_2000011c + 0x2c) <= *(uint *)(param_1 + 0x2c))) {
    DAT_2000011c = param_1;
  }
  DAT_20000140 = DAT_20000140 + 1;
  *(int *)(param_1 + 0x44) = DAT_20000140;
  uVar1 = *(uint *)(param_1 + 0x2c);
  if (DAT_2000012c < uVar1) {
    DAT_2000012c = uVar1;
  }
  FUN_08012dd4(&DAT_200005d4 + uVar1 * 5,param_1 + 4);
  FUN_08012e04();
  if ((DAT_20000130 != 0) && (*(uint *)(DAT_2000011c + 0x2c) < *(uint *)(param_1 + 0x2c))) {
    FUN_08012e64();
  }
  return;
}



/* ==== 08012478 FUN_08012478 ==== */

void FUN_08012478(void)

{
  FUN_08012dec();
  if (DAT_20000168 == 0) {
    FUN_08012d88(&DAT_20000764);
    FUN_08012d88(&DAT_20000778);
    DAT_20000174 = &DAT_20000764;
    DAT_20000178 = &DAT_20000778;
    DAT_20000168 = FUN_0801347c(10,0xc,0);
    if (DAT_20000168 != 0) {
      FUN_08012e7c(DAT_20000168,&LAB_080124c0);
    }
  }
  FUN_08012e04();
  return;
}



/* ==== 080124c8 FUN_080124c8 ==== */

void FUN_080124c8(void)

{
  int iVar1;
  bool bVar2;
  
  while (DAT_20000120 != 0) {
    FUN_0801329c();
    bVar2 = DAT_2000073c != 0;
    FUN_08013b88();
    if (bVar2) {
      FUN_08012dec();
      iVar1 = *(int *)(DAT_20000748 + 0xc);
      FUN_08012ca0(iVar1 + 4);
      DAT_20000124 = DAT_20000124 + -1;
      DAT_20000120 = DAT_20000120 + -1;
      FUN_08012e04();
      FUN_080125b6(iVar1);
    }
  }
  return;
}



/* ==== 08012520 FUN_08012520 ==== */

void FUN_08012520(uint *param_1,undefined4 param_2)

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



/* ==== 08012546 FUN_08012546 ==== */

undefined4 FUN_08012546(uint *param_1,undefined4 param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  uVar2 = param_1[0xe];
  uVar3 = 0;
  if (param_1[0x10] == 0) {
    if (*param_1 == 0) {
      uVar3 = FUN_08013ac0(param_1[1]);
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



/* ==== 080125b6 FUN_080125b6 ==== */

void FUN_080125b6(int param_1)

{
  FUN_08012e20(*(undefined4 *)(param_1 + 0x30));
  FUN_08012e20(param_1);
  return;
}



/* ==== 080125c8 FUN_080125c8 ==== */

void FUN_080125c8(void)

{
  DAT_2000019c = &DAT_20000790;
  DAT_200001a0 = 0;
  DAT_2000018c = &DAT_20006380;
  DAT_20006384 = 0;
  DAT_20006380 = 0;
  DAT_20000790 = &DAT_20006380;
  DAT_20000794 = 0x5bf0;
  DAT_20000194 = 0x5bf0;
  DAT_20000190 = 0x5bf0;
  DAT_20000198 = 0x80000000;
  return;
}



/* ==== 08012624 FUN_08012624 ==== */

/* WARNING: Removing unreachable block (ram,0x08012648) */
/* WARNING: Removing unreachable block (ram,0x0801264a) */

void FUN_08012624(undefined4 param_1,int param_2,int param_3,undefined4 param_4,uint param_5,undefined4 *param_6,undefined4 *param_7)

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
  FUN_08012d9e(param_7 + 1);
  FUN_08012d9e(param_7 + 6);
  param_7[4] = param_7;
  param_7[9] = param_7;
  param_7[6] = 0xf - param_5;
  param_7[0x15] = 0;
  param_7[0x16] = 0;
  *(undefined1 *)(param_7 + 0x17) = 0;
  uVar3 = FUN_08012b30(iVar1 + param_3 * 4 + -4 & 0xfffffff8,param_1,param_4);
  *param_7 = uVar3;
  if (param_6 != (undefined4 *)0x0) {
    *param_6 = param_7;
  }
  return;
}



/* ==== 080126b0 FUN_080126b0 ==== */

void FUN_080126b0(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  
  puVar1 = &DAT_2000019c;
  while (puVar2 = (undefined4 *)*puVar1, puVar2 < param_1) {
    puVar1 = puVar2;
  }
  if ((undefined4 *)(puVar1[1] + (int)puVar1) == param_1) {
    puVar1[1] = puVar1[1] + param_1[1];
    param_1 = puVar1;
  }
  if ((undefined4 *)(param_1[1] + (int)param_1) == puVar2) {
    if (puVar2 == DAT_2000018c) {
      *param_1 = DAT_2000018c;
      goto LAB_080126ec;
    }
    param_1[1] = param_1[1] + puVar2[1];
    puVar2 = *(undefined4 **)*puVar1;
  }
  *param_1 = puVar2;
LAB_080126ec:
  if (puVar1 != param_1) {
    *puVar1 = param_1;
  }
  return;
}



/* ==== 080126fc FUN_080126fc ==== */

undefined4 FUN_080126fc(int param_1,uint param_2,uint param_3,uint param_4)

{
  undefined4 uVar1;
  
  *(uint *)(param_1 + 4) = param_2;
  *(int *)(param_1 + 0x10) = param_1;
  if (param_3 < param_2) {
    if ((param_3 < param_4) && (param_4 <= param_2)) {
      return 1;
    }
    uVar1 = DAT_20000174;
  }
  else {
    if (*(uint *)(param_1 + 0x18) <= param_3 - param_4) {
      return 1;
    }
    uVar1 = DAT_20000178;
  }
  FUN_08012da4(uVar1,param_1 + 4);
  return 0;
}



/* ==== 08012734 FUN_08012734 ==== */

bool FUN_08012734(int param_1)

{
  int iVar1;
  
  FUN_08012dec();
  iVar1 = *(int *)(param_1 + 0x38);
  FUN_08012e04();
  return iVar1 == 0;
}



/* ==== 08012750 FUN_08012750 ==== */

int FUN_08012750(int param_1,int *param_2,undefined4 param_3)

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
      FUN_08012f8c(iVar4,iVar2 * 0x24 + param_1,1,param_3);
      iVar2 = iVar2 + 1;
    } while (iVar4 != iVar3);
  }
  return iVar2;
}



/* ==== 080127a8 FUN_080127a8 ==== */
/* failed */

/* ==== 08012850 FUN_08012850 ==== */

void FUN_08012850(uint param_1,int param_2,int param_3,undefined4 param_4)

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
  FUN_0801329c();
  uVar1 = FUN_0801290c(&local_1c);
  if (local_1c == 0) {
    if (param_2 == 0) {
      uVar4 = 0;
      if (param_1 <= uVar1) {
        FUN_08013b88();
        iVar3 = *(int *)(*(int *)(DAT_20000174 + 0xc) + 0xc);
        FUN_08012ca0(iVar3 + 4);
        if ((*(int *)(iVar3 + 0x1c) == 1) && (iVar2 = FUN_080126fc(iVar3,*(int *)(iVar3 + 0x18) + param_1,uVar1,param_1,iVar2), iVar2 != 0)) {
          iVar2 = FUN_08013cb8(iVar3,0,param_1,0,0);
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
    else if (*DAT_20000178 == 0) {
      uVar4 = 1;
    }
    else {
      uVar4 = 0;
    }
    FUN_08012ea0(DAT_20000168,param_1 - uVar1,uVar4);
    iVar2 = FUN_08013b88();
    if (iVar2 == 0) {
      FUN_08012e64();
      return;
    }
  }
  else {
    FUN_08013b88();
  }
  return;
}



/* ==== 080128ec FUN_080128ec ==== */

void FUN_080128ec(void)

{
  if (*DAT_2000015c == 0) {
    DAT_20000144 = 0xffffffff;
  }
  else {
    DAT_20000144 = *(undefined4 *)(*(int *)(DAT_2000015c[3] + 0xc) + 4);
  }
  return;
}



/* ==== 0801290c FUN_0801290c ==== */

uint FUN_0801290c(uint *param_1)

{
  uint uVar1;
  bool bVar2;
  
  uVar1 = FUN_0801397c();
  bVar2 = uVar1 < DAT_20000170;
  if (bVar2) {
    FUN_08012934();
  }
  *param_1 = (uint)bVar2;
  DAT_20000170 = uVar1;
  return uVar1;
}



/* ==== 08012934 FUN_08012934 ==== */

void FUN_08012934(void)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  do {
    while( true ) {
      do {
        piVar1 = DAT_20000174;
        if (*DAT_20000174 == 0) {
          DAT_20000174 = DAT_20000178;
          DAT_20000178 = piVar1;
          return;
        }
        uVar4 = ((uint *)DAT_20000174[3])[3];
        uVar5 = *(uint *)DAT_20000174[3];
        FUN_08012ca0(uVar4 + 4);
        (**(code **)(uVar4 + 0x24))(uVar4);
      } while (*(int *)(uVar4 + 0x1c) != 1);
      uVar2 = *(int *)(uVar4 + 0x18) + uVar5;
      if (uVar2 <= uVar5) break;
      *(uint *)(uVar4 + 0x10) = uVar4;
      *(uint *)(uVar4 + 4) = uVar2;
      FUN_08012da4(DAT_20000174,uVar4 + 4);
    }
    iVar3 = FUN_08013cb8(uVar4,0,uVar5,0,0);
  } while (iVar3 != 0);
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080129d4 FUN_080129d4 ==== */

void FUN_080129d4(int param_1)

{
  char cVar1;
  int iVar2;
  
  FUN_08012dec();
  cVar1 = *(char *)(param_1 + 0x45);
  while (('\0' < cVar1 && (*(int *)(param_1 + 0x24) != 0))) {
    iVar2 = FUN_08013b24(param_1 + 0x24);
    if (iVar2 != 0) {
      FUN_0801316c();
    }
    cVar1 = cVar1 + -1;
  }
  *(undefined1 *)(param_1 + 0x45) = 0xff;
  FUN_08012e04();
  FUN_08012dec();
  cVar1 = *(char *)(param_1 + 0x44);
  while (('\0' < cVar1 && (*(int *)(param_1 + 0x10) != 0))) {
    iVar2 = FUN_08013b24(param_1 + 0x10);
    if (iVar2 != 0) {
      FUN_0801316c();
    }
    cVar1 = cVar1 + -1;
  }
  *(undefined1 *)(param_1 + 0x44) = 0xff;
  FUN_08012e04();
  return;
}



/* ==== 08012a44 FUN_08012a44 ==== */

int FUN_08012a44(int param_1)

{
  uint uVar1;
  
  FUN_080034dc();
  for (uVar1 = FUN_08003528(param_1); uVar1 < 0xf; uVar1 = uVar1 + 1) {
    *(undefined1 *)(param_1 + uVar1) = 0x20;
  }
  *(undefined1 *)(param_1 + uVar1) = 0;
  return param_1 + uVar1;
}



/* ==== 08012a68 FUN_08012a68 ==== */

uint FUN_08012a68(uint param_1)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = 0;
  FUN_0801329c();
  if (DAT_2000018c == (int *)0x0) {
    FUN_080125c8();
  }
  if (((param_1 & DAT_20000198) == 0) && (param_1 != 0)) {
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
    if ((uVar3 != 0) && (uVar3 <= DAT_20000190)) {
      piVar1 = (int *)&DAT_2000019c;
      piVar2 = DAT_2000019c;
      while (((uint)piVar2[1] < uVar3 && ((int *)*piVar2 != (int *)0x0))) {
        piVar1 = piVar2;
        piVar2 = (int *)*piVar2;
      }
      if (piVar2 != DAT_2000018c) {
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
          FUN_080126b0();
        }
        DAT_20000190 = DAT_20000190 - piVar2[1];
        if (DAT_20000190 < DAT_20000194) {
          DAT_20000194 = DAT_20000190;
        }
        uVar3 = piVar2[1] | DAT_20000198;
        *piVar2 = 0;
        piVar2[1] = uVar3;
      }
    }
  }
  FUN_08013b88();
  if ((uVar4 & 7) == 0) {
    return uVar4;
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08012b18 FUN_08012b18 ==== */

int FUN_08012b18(void)

{
  if (DAT_2000011c != 0) {
    *(int *)(DAT_2000011c + 0x50) = *(int *)(DAT_2000011c + 0x50) + 1;
  }
  return DAT_2000011c;
}



/* ==== 08012b30 FUN_08012b30 ==== */

int FUN_08012b30(int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + -4) = 0x1000000;
  *(undefined4 *)(param_1 + -8) = param_2;
  *(undefined **)(param_1 + -0xc) = &DAT_08012995;
  *(undefined4 *)(param_1 + -0x20) = param_3;
  return param_1 + -0x40;
}



/* ==== 08012b50 vec23_08012b50 ==== */

void vec23_08012b50(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007ed0(0x17);
  cVar2 = FUN_08007ed0(0x37);
  if (cVar1 != '\0') {
    if ((int)((uint)DAT_40044f5e << 0x1b) < 0) {
      DAT_40044f5e = DAT_40044f5e & 0xef;
      FUN_08007c3c(0x17);
    }
    if ((int)((uint)DAT_40044f5e << 0x1c) < 0) {
      DAT_40044f5e = DAT_40044f5e & 0xf7;
      FUN_08007c3c(0x17);
      DAT_20000078 = DAT_20000078 + 1;
    }
  }
  if (cVar2 != '\0') {
    FUN_08007c3c(0x37);
    DAT_2000007c = DAT_2000007c + 1;
  }
  return;
}



/* ==== 08012bbc vec8_08012bbc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec8_08012bbc(void)

{
  undefined1 uVar1;
  byte local_10;
  
  FUN_08007c94(8);
  uVar1 = DAT_40041112;
  local_10 = (byte)_DAT_40041002 & 7;
  _DAT_40041006 = (ushort)local_10;
  if (DAT_20006940 != (code *)0x0) {
    (*DAT_20006940)(DAT_40041112,&DAT_20006946);
  }
  if (DAT_200068b0 != (code *)0x0) {
    (*DAT_200068b0)(uVar1,&DAT_200068b6);
  }
  return;
}



/* ==== 08012c18 vec7_08012c18 ==== */

void vec7_08012c18(void)

{
  FUN_08007c94(7);
  if (DAT_200000fc != 0) {
    DAT_40041110 = *DAT_200000f8;
    DAT_200000f8 = DAT_200000f8 + 1;
    DAT_200000fc = DAT_200000fc + -1;
  }
  return;
}



/* ==== 08012c4c vec11_08012c4c ==== */

void vec11_08012c4c(void)

{
  undefined1 uVar1;
  
  FUN_08007c94(0xb);
  uVar1 = DAT_40041312;
  FUN_0800d7f8(DAT_40041312,&DAT_20000098);
  if (DAT_20006910 != (code *)0x0) {
    (*DAT_20006910)(uVar1,&DAT_20006916);
  }
  return;
}



/* ==== 08012c84 vec10_08012c84 ==== */

void vec10_08012c84(void)

{
  FUN_08007c94(10);
  DAT_40041310 = *DAT_200000c8;
  return;
}



/* ==== 08012ca0 FUN_08012ca0 ==== */

void FUN_08012ca0(int param_1)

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



/* ==== 08012cc4 FUN_08012cc4 ==== */

int FUN_08012cc4(int param_1,undefined4 param_2,undefined4 *param_3,undefined4 param_4)

{
  int iVar1;
  uint extraout_r2;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 0xf;
  FUN_0801329c(param_1,param_2,param_2,param_4,param_4);
  if (DAT_20000124 <= extraout_r2) {
    do {
      iVar3 = iVar3 + -1;
      iVar1 = FUN_08012750(iVar2 * 0x24 + param_1,&DAT_200005d4 + iVar3 * 5,1);
      iVar2 = iVar1 + iVar2;
    } while (iVar3 != 0);
    iVar3 = FUN_08012750(iVar2 * 0x24 + param_1,DAT_2000015c,2);
    iVar1 = FUN_08012750((iVar3 + iVar2) * 0x24 + param_1,DAT_20000160,2);
    iVar1 = iVar1 + iVar3 + iVar2;
    iVar3 = FUN_08012750(iVar1 * 0x24 + param_1,&DAT_2000073c,4);
    iVar3 = iVar3 + iVar1;
    iVar2 = FUN_08012750(iVar3 * 0x24 + param_1,&DAT_20000750,3);
    iVar2 = iVar2 + iVar3;
    if (param_3 != (undefined4 *)0x0) {
      *param_3 = DAT_20000158;
    }
  }
  FUN_08013b88();
  return iVar2;
}



/* ==== 08012d58 FUN_08012d58 ==== */

void FUN_08012d58(undefined4 param_1,undefined4 param_2)

{
  FUN_0800d46c(&DAT_08012d70,1);
  FUN_0800d46c(param_2,1);
  return;
}



/* ==== 08012d88 FUN_08012d88 ==== */

void FUN_08012d88(undefined4 *param_1)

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



/* ==== 08012d9e FUN_08012d9e ==== */

void FUN_08012d9e(int param_1)

{
  *(undefined4 *)(param_1 + 0x10) = 0;
  return;
}



/* ==== 08012da4 FUN_08012da4 ==== */

void FUN_08012da4(int *param_1,uint *param_2)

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



/* ==== 08012dd4 FUN_08012dd4 ==== */

void FUN_08012dd4(int *param_1,int param_2)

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



/* ==== 08012dec FUN_08012dec ==== */

void FUN_08012dec(void)

{
  disableIRQinterrupts();
  DAT_20000188 = DAT_20000188 + 1;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}



/* ==== 08012e04 FUN_08012e04 ==== */

void FUN_08012e04(void)

{
  if (DAT_20000188 == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  DAT_20000188 = DAT_20000188 + -1;
  if (DAT_20000188 == 0) {
    enableIRQinterrupts();
  }
  return;
}



/* ==== 08012e20 FUN_08012e20 ==== */

void FUN_08012e20(int param_1)

{
  if (param_1 != 0) {
    if ((*(uint *)(param_1 + -4) & DAT_20000198) == 0) {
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
    *(uint *)(param_1 + -4) = *(uint *)(param_1 + -4) & ~DAT_20000198;
    FUN_0801329c();
    DAT_20000190 = *(int *)(param_1 + -4) + DAT_20000190;
    FUN_080126b0((int *)(param_1 + -8));
    FUN_08013b88();
  }
  return;
}



/* ==== 08012e64 FUN_08012e64 ==== */

void FUN_08012e64(void)

{
  DAT_e000ed04 = 0x10000000;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}



/* ==== 08012e7c FUN_08012e7c ==== */

void FUN_08012e7c(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if ((&DAT_20000594)[uVar1 * 2] == 0) {
      (&DAT_20000594)[uVar1 * 2] = param_2;
      *(undefined4 *)(uVar1 * 8 + 0x20000598) = param_1;
      return;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  return;
}



/* ==== 08012ea0 FUN_08012ea0 ==== */

void FUN_08012ea0(int param_1,undefined4 param_2,undefined4 param_3)

{
  FUN_08012dec();
  if (*(char *)(param_1 + 0x44) == -1) {
    *(undefined1 *)(param_1 + 0x44) = 0;
  }
  if (*(char *)(param_1 + 0x45) == -1) {
    *(undefined1 *)(param_1 + 0x45) = 0;
  }
  FUN_08012e04();
  if (*(int *)(param_1 + 0x38) == 0) {
    FUN_0801319c(param_1 + 0x24,param_2,param_3);
  }
  FUN_080129d4(param_1);
  return;
}



/* ==== 08012ee4 FUN_08012ee4 ==== */

void FUN_08012ee4(int param_1)

{
  int iVar1;
  undefined4 extraout_r2;
  
  if (param_1 != 0) {
    if (DAT_2000014c != 0) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    FUN_0801329c();
    FUN_08012364(extraout_r2,0);
    iVar1 = FUN_08013b88();
    if (iVar1 != 0) {
      return;
    }
  }
  FUN_08012e64();
  return;
}



/* ==== 08012f14 FUN_08012f14 ==== */

void FUN_08012f14(int param_1)

{
  FUN_08012dec();
  if (param_1 == 0) {
    param_1 = DAT_2000011c;
  }
  FUN_08012ca0(param_1 + 4);
  if (*(int *)(param_1 + 0x28) != 0) {
    FUN_08012ca0(param_1 + 0x18);
  }
  DAT_20000140 = DAT_20000140 + 1;
  if (param_1 == DAT_2000011c) {
    FUN_08012dd4(&DAT_2000073c,param_1 + 4);
    DAT_20000120 = DAT_20000120 + 1;
  }
  else {
    DAT_20000124 = DAT_20000124 + -1;
    FUN_080125b6(param_1);
    FUN_080128ec();
  }
  FUN_08012e04();
  if ((DAT_20000130 != 0) && (param_1 == DAT_2000011c)) {
    if (DAT_2000014c != 0) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    FUN_08012e64();
  }
  return;
}



/* ==== 08012f8c FUN_08012f8c ==== */

void FUN_08012f8c(int param_1,int *param_2,int param_3,int param_4)

{
  undefined1 uVar1;
  undefined2 uVar2;
  char *pcVar3;
  uint uVar4;
  int iVar5;
  
  if (param_1 == 0) {
    iVar5 = DAT_2000011c;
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
    FUN_0801329c();
    if (*(int *)(iVar5 + 0x28) != 0) {
      *(undefined1 *)(param_2 + 3) = 2;
    }
    FUN_08013b88();
  }
  param_2[5] = *(int *)(iVar5 + 0x4c);
  param_2[6] = *(int *)(iVar5 + 0x54);
  if (param_4 == 5) {
    uVar1 = FUN_080116e0(param_1);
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



/* ==== 08013008 FUN_08013008 ==== */

void FUN_08013008(undefined1 *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint local_20;
  int local_18;
  
  *param_1 = 0;
  iVar3 = DAT_20000124;
  local_18 = param_4;
  iVar1 = FUN_08012a68(DAT_20000124 * 0x24);
  if (iVar1 != 0) {
    uVar2 = FUN_08012cc4(iVar1,iVar3,&local_18);
    local_18 = FUN_080036e0(local_18,100);
    if (local_18 != 0) {
      for (local_20 = 0; local_20 < uVar2; local_20 = local_20 + 1) {
        iVar4 = local_20 * 0x24 + iVar1;
        iVar3 = FUN_080036e0(*(undefined4 *)(iVar4 + 0x18),local_18);
        iVar4 = FUN_08012a44(param_1,*(undefined4 *)(iVar4 + 4));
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
    FUN_08012e20(iVar1);
  }
  return;
}



/* ==== 080130c0 FUN_080130c0 ==== */

undefined8 FUN_080130c0(undefined1 *param_1,undefined4 param_2)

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
  iVar4 = DAT_20000124;
  iVar2 = FUN_08012a68(DAT_20000124 * 0x24);
  local_20 = param_1;
  local_1c = param_2;
  if (iVar2 != 0) {
    uVar3 = FUN_08012cc4(iVar2,iVar4,0);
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
      iVar4 = FUN_08012a44(param_1,*(undefined4 *)(iVar4 + 4));
      iVar5 = local_14 * 0x24 + iVar2;
      local_20 = (undefined1 *)(uint)*(ushort *)(iVar5 + 0x20);
      local_1c = *(undefined4 *)(iVar5 + 8);
      FUN_080032d4(iVar4,"\t%c\t%u\t%u\t%u\r\n",uVar6,*(undefined4 *)(iVar5 + 0x10));
      iVar5 = FUN_08003528(iVar4);
      param_1 = (undefined1 *)(iVar5 + iVar4);
    }
    FUN_08012e20(iVar2);
  }
  return CONCAT44(local_1c,local_20);
}



/* ==== 0801316c FUN_0801316c ==== */

void FUN_0801316c(void)

{
  DAT_20000138 = 1;
  return;
}



/* ==== 08013178 FUN_08013178 ==== */

void FUN_08013178(int param_1,undefined4 param_2)

{
  if (param_1 != 0) {
    FUN_08012da4(param_1,DAT_2000011c + 0x18);
    FUN_08012364(param_2,1);
    return;
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0801319c FUN_0801319c ==== */

void FUN_0801319c(int param_1,undefined4 param_2,int param_3)

{
  if (param_1 == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  FUN_08012dd4(param_1,DAT_2000011c + 0x18);
  if (param_3 != 0) {
    param_2 = 0xffffffff;
  }
  FUN_08012364(param_2,param_3);
  return;
}



/* ==== 080131cc FUN_080131cc ==== */

void FUN_080131cc(int param_1)

{
  uint uVar1;
  
  if ((param_1 != 0) && (*(uint *)(param_1 + 0x2c) < *(uint *)(DAT_2000011c + 0x2c))) {
    if (-1 < *(int *)(param_1 + 0x18)) {
      *(int *)(param_1 + 0x18) = 0xf - *(int *)(DAT_2000011c + 0x2c);
    }
    if (*(undefined4 **)(param_1 + 0x14) != &DAT_200005d4 + *(int *)(param_1 + 0x2c) * 5) {
      *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(DAT_2000011c + 0x2c);
      return;
    }
    FUN_08012ca0(param_1 + 4);
    uVar1 = *(uint *)(DAT_2000011c + 0x2c);
    *(uint *)(param_1 + 0x2c) = uVar1;
    if (DAT_2000012c < uVar1) {
      DAT_2000012c = uVar1;
    }
    FUN_08012dd4(&DAT_200005d4 + uVar1 * 5,param_1 + 4);
  }
  return;
}



/* ==== 08013230 FUN_08013230 ==== */

void FUN_08013230(undefined4 *param_1)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = DAT_2000013c;
    param_1[1] = DAT_20000128;
    return;
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08013248 FUN_08013248 ==== */

void FUN_08013248(void)

{
  int iVar1;
  
  iVar1 = FUN_08013868(&LAB_0801260c_1,"IDLE",0x80,0,0,&DAT_20000148);
  if ((iVar1 == 1) && (iVar1 = FUN_08013c78(), iVar1 == 1)) {
    disableIRQinterrupts();
    DAT_20000144 = 0xffffffff;
    DAT_20000130 = 1;
    DAT_20000128 = 0;
    FUN_0801340c(DAT_20000158);
  }
  else if (iVar1 == -1) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  return;
}



/* ==== 0801329c FUN_0801329c ==== */

void FUN_0801329c(void)

{
  DAT_2000014c = DAT_2000014c + 1;
  return;
}



/* ==== 080132ac FUN_080132ac ==== */

void FUN_080132ac(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = DAT_20000158;
  if (DAT_2000014c != 0) {
    DAT_20000138 = 1;
    return;
  }
  DAT_20000138 = 0;
  DAT_20000154 = DAT_20000158;
  if (DAT_20000150 < DAT_20000158) {
    DAT_2000011c[0x15] = DAT_2000011c[0x15] + (DAT_20000158 - DAT_20000150);
  }
  DAT_20000150 = uVar1;
  if (*DAT_2000011c <= DAT_2000011c[0xc]) {
    FUN_08012d58(DAT_2000011c,DAT_2000011c + 0xd);
  }
  while( true ) {
    if ((&DAT_200005d4)[DAT_2000012c * 5] != 0) {
      iVar2 = DAT_2000012c * 0x14;
      iVar3 = *(int *)(*(int *)(&DAT_200005d8 + iVar2) + 4);
      *(int *)(&DAT_200005d8 + iVar2) = iVar3;
      if (iVar3 == iVar2 + 0x200005dc) {
        iVar3 = *(int *)(iVar3 + 4);
        *(int *)(&DAT_200005d8 + iVar2) = iVar3;
      }
      DAT_2000011c = (uint *)*(undefined4 *)(iVar3 + 0xc);
      return;
    }
    if (DAT_2000012c == 0) break;
    DAT_2000012c = DAT_2000012c + -1;
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080133fc vec-14_080133fc ==== */

void vec_14_080133fc(void)

{
  DAT_20000118 = DAT_20000118 + 1;
  return;
}



/* ==== 0801340c FUN_0801340c ==== */

undefined4 FUN_0801340c(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = DAT_e000ed20;
  DAT_e000ed20 = uVar1 | 0xff0000;
  uVar1 = DAT_e000ed20;
  DAT_e000ed20 = uVar1 | 0xff000000;
  iVar2 = FUN_080036e0(DAT_20000430,1000);
  DAT_e000e014 = iVar2 + -1;
  DAT_e000e010 = 7;
  DAT_20000188 = 0;
  FUN_080031a4();
  return 0;
}



/* ==== 08013458 FUN_08013458 ==== */

void FUN_08013458(void)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = FUN_080031cc();
  iVar2 = FUN_08013988();
  if (iVar2 != 0) {
    DAT_e000ed04 = 0x10000000;
  }
  FUN_080031d4(uVar1);
  return;
}



/* ==== 0801347c FUN_0801347c ==== */

int * FUN_0801347c(int param_1,int param_2,undefined1 param_3)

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
  piVar2 = (int *)FUN_08012a68(iVar1 + 0x50);
  if (piVar2 != (int *)0x0) {
    if (param_2 == 0) {
      *piVar2 = (int)piVar2;
    }
    else {
      *piVar2 = (int)(piVar2 + 0x14);
    }
    piVar2[0x10] = param_2;
    piVar2[0xf] = param_1;
    FUN_080135fa(piVar2,1);
    *(undefined1 *)(piVar2 + 0x13) = param_3;
  }
  return piVar2;
}



/* ==== 080134c0 FUN_080134c0 ==== */

undefined4 FUN_080134c0(int *param_1,int param_2,int param_3,int param_4)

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
  iVar2 = FUN_0801395c();
  if ((iVar2 == 0) && (local_1c != 0)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  while( true ) {
    FUN_08012dec();
    iVar2 = param_1[0xe];
    if (iVar2 != 0) break;
    if (local_1c == 0) {
      FUN_08012e04();
      return 0;
    }
    if (!bVar1) {
      FUN_08013230(auStack_30);
      bVar1 = true;
    }
    FUN_08012e04();
    FUN_0801329c();
    FUN_08012dec();
    if ((char)param_1[0x11] == -1) {
      *(undefined1 *)(param_1 + 0x11) = 0;
    }
    if (*(char *)((int)param_1 + 0x45) == -1) {
      *(undefined1 *)((int)param_1 + 0x45) = 0;
    }
    FUN_08012e04();
    iVar2 = FUN_08013814(auStack_30,&local_1c);
    if (iVar2 == 0) {
      iVar2 = FUN_08012734(param_1);
      if (iVar2 == 0) {
        FUN_080129d4(param_1);
        FUN_08013b88();
      }
      else {
        if (*param_1 == 0) {
          FUN_08012dec();
          FUN_080131cc(param_1[1]);
          FUN_08012e04();
        }
        FUN_08013178(param_1 + 9,local_1c);
        FUN_080129d4(param_1);
        iVar2 = FUN_08013b88();
        if (iVar2 == 0) {
          FUN_08012e64();
        }
      }
    }
    else {
      FUN_080129d4();
      FUN_08013b88();
      iVar2 = FUN_08012734(param_1);
      if (iVar2 != 0) {
        return 0;
      }
    }
  }
  iVar3 = param_1[3];
  FUN_08012520(param_1,local_20);
  if (local_18 == 0) {
    param_1[0xe] = iVar2 + -1;
    if (*param_1 == 0) {
      iVar2 = FUN_08012b18();
      param_1[1] = iVar2;
    }
    if (param_1[4] == 0) goto LAB_08013528;
    param_1 = param_1 + 4;
  }
  else {
    param_1[3] = iVar3;
    if (param_1[9] == 0) goto LAB_08013528;
    param_1 = param_1 + 9;
  }
  iVar2 = FUN_08013b24(param_1);
  if (iVar2 != 0) {
    FUN_08012e64();
  }
LAB_08013528:
  FUN_08012e04();
  return 1;
}



/* ==== 080135fa FUN_080135fa ==== */

undefined4 FUN_080135fa(int *param_1,int param_2)

{
  int iVar1;
  
  if (param_1 == (int *)0x0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  FUN_08012dec();
  param_1[1] = param_1[0x10] * param_1[0xf] + *param_1;
  param_1[0xe] = 0;
  param_1[2] = *param_1;
  param_1[3] = param_1[0x10] * (param_1[0xf] + -1) + *param_1;
  *(undefined1 *)(param_1 + 0x11) = 0xff;
  *(undefined1 *)((int)param_1 + 0x45) = 0xff;
  if (param_2 == 0) {
    if ((param_1[4] != 0) && (iVar1 = FUN_08013b24(param_1 + 4), iVar1 != 0)) {
      FUN_08012e64();
    }
  }
  else {
    FUN_08012d88();
    FUN_08012d88(param_1 + 9);
  }
  FUN_08012e04();
  return 1;
}



/* ==== 08013668 FUN_08013668 ==== */

undefined4 FUN_08013668(int param_1,int param_2,int param_3,int param_4)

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
  iVar2 = FUN_0801395c();
  if ((iVar2 == 0) && (local_1c != 0)) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  while( true ) {
    FUN_08012dec();
    if ((*(uint *)(param_1 + 0x38) < *(uint *)(param_1 + 0x3c)) || (param_4 == 2)) {
      iVar2 = FUN_08012546(param_1,local_20,param_4);
      if (*(int *)(param_1 + 0x24) != 0) {
        iVar2 = FUN_08013b24(param_1 + 0x24);
      }
      if (iVar2 != 0) {
        FUN_08012e64();
      }
      FUN_08012e04();
      return 1;
    }
    if (local_1c == 0) {
      FUN_08012e04();
      return 0;
    }
    if (!bVar1) {
      FUN_08013230(auStack_30);
      bVar1 = true;
    }
    FUN_08012e04();
    FUN_0801329c();
    FUN_08012dec();
    if (*(char *)(param_1 + 0x44) == -1) {
      *(undefined1 *)(param_1 + 0x44) = 0;
    }
    if (*(char *)(param_1 + 0x45) == -1) {
      *(undefined1 *)(param_1 + 0x45) = 0;
    }
    FUN_08012e04();
    iVar2 = FUN_08013814(auStack_30,&local_1c);
    if (iVar2 != 0) break;
    FUN_08012dec();
    iVar2 = *(int *)(param_1 + 0x38);
    iVar3 = *(int *)(param_1 + 0x3c);
    FUN_08012e04();
    if (iVar2 == iVar3) {
      FUN_08013178(param_1 + 0x10,local_1c);
      FUN_080129d4(param_1);
      iVar2 = FUN_08013b88();
      if (iVar2 == 0) {
        FUN_08012e64();
      }
    }
    else {
      FUN_080129d4(param_1);
      FUN_08013b88();
    }
  }
  FUN_080129d4(param_1);
  FUN_08013b88();
  return 0;
}



/* ==== 08013786 FUN_08013786 ==== */

undefined4 FUN_08013786(int param_1,int param_2,undefined4 *param_3,int param_4)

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
    FUN_08012546(param_1,param_2,param_4);
    if (cVar1 == -1) {
      if (((*(int *)(param_1 + 0x24) != 0) && (iVar3 = FUN_08013b24(param_1 + 0x24), iVar3 != 0)) && (param_3 != (undefined4 *)0x0)) {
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



/* ==== 08013814 FUN_08013814 ==== */

undefined4 FUN_08013814(int *param_1,uint *param_2)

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
  FUN_08012dec();
  uVar1 = *param_2;
  if (uVar1 == 0xffffffff) {
LAB_0801384e:
    uVar2 = 0;
  }
  else {
    if ((*param_1 == DAT_2000013c) || (DAT_20000128 < (uint)param_1[1])) {
      if (DAT_20000128 - param_1[1] < uVar1) {
        *param_2 = uVar1 - (DAT_20000128 - param_1[1]);
        FUN_08013230(param_1);
        goto LAB_0801384e;
      }
    }
    uVar2 = 1;
  }
  FUN_08012e04();
  return uVar2;
}



/* ==== 08013868 FUN_08013868 ==== */

undefined4 FUN_08013868(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_08012a68(param_3 << 2);
  if (iVar1 != 0) {
    iVar2 = FUN_08012a68(0x60);
    if (iVar2 != 0) {
      *(int *)(iVar2 + 0x30) = iVar1;
      FUN_08012624(param_1,param_2,param_3,param_4,param_5,param_6,iVar2,0);
      FUN_080123bc(iVar2);
      return 1;
    }
    FUN_08012e20(iVar1);
  }
  return 0xffffffff;
}



/* ==== 080138b8 FUN_080138b8 ==== */
/* failed */

/* ==== 0801395c FUN_0801395c ==== */

undefined4 FUN_0801395c(void)

{
  if (DAT_20000130 == 0) {
    return 1;
  }
  if (DAT_2000014c == 0) {
    return 2;
  }
  return 0;
}



/* ==== 0801397c FUN_0801397c ==== */

undefined4 FUN_0801397c(void)

{
  return DAT_20000128;
}



/* ==== 08013988 FUN_08013988 ==== */

undefined4 FUN_08013988(void)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  
  piVar1 = DAT_2000015c;
  uVar5 = 0;
  if (DAT_2000014c == 0) {
    uVar4 = DAT_20000128 + 1;
    DAT_20000128 = uVar4;
    if (uVar4 == 0) {
      if (*DAT_2000015c != 0) {
        disableIRQinterrupts();
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
      DAT_2000015c = DAT_20000160;
      DAT_20000160 = piVar1;
      DAT_2000013c = DAT_2000013c + 1;
      FUN_080128ec();
    }
    if (DAT_20000144 <= uVar4) {
      while (*DAT_2000015c != 0) {
        iVar3 = *(int *)(DAT_2000015c[3] + 0xc);
        uVar2 = *(uint *)(iVar3 + 4);
        if (uVar4 < uVar2) goto LAB_080139e6;
        FUN_08012ca0(iVar3 + 4);
        if (*(int *)(iVar3 + 0x28) != 0) {
          FUN_08012ca0(iVar3 + 0x18);
        }
        uVar2 = *(uint *)(iVar3 + 0x2c);
        if (DAT_2000012c < uVar2) {
          DAT_2000012c = uVar2;
        }
        FUN_08012dd4(&DAT_200005d4 + uVar2 * 5,iVar3 + 4);
        if (*(uint *)(DAT_2000011c + 0x2c) <= *(uint *)(iVar3 + 0x2c)) {
          uVar5 = 1;
        }
      }
      uVar2 = 0xffffffff;
LAB_080139e6:
      DAT_20000144 = uVar2;
    }
    if (1 < (uint)(&DAT_200005d4)[*(int *)(DAT_2000011c + 0x2c) * 5]) {
      uVar5 = 1;
    }
  }
  else {
    DAT_20000134 = DAT_20000134 + 1;
  }
  if (DAT_20000138 != 0) {
    uVar5 = 1;
  }
  return uVar5;
}



/* ==== 08013a44 FUN_08013a44 ==== */

bool FUN_08013a44(uint param_1,uint param_2,undefined4 *param_3,int param_4)

{
  bool bVar1;
  
  FUN_08012dec();
  if (*(char *)(DAT_2000011c + 0x5c) != '\x02') {
    *(uint *)(DAT_2000011c + 0x58) = *(uint *)(DAT_2000011c + 0x58) & ~param_1;
    *(undefined1 *)(DAT_2000011c + 0x5c) = 1;
    if (param_4 != 0) {
      FUN_08012364(param_4);
      FUN_08012e64();
    }
  }
  FUN_08012e04();
  FUN_08012dec();
  if (param_3 != (undefined4 *)0x0) {
    *param_3 = *(undefined4 *)(DAT_2000011c + 0x58);
  }
  bVar1 = *(char *)(DAT_2000011c + 0x5c) != '\x01';
  if (bVar1) {
    *(uint *)(DAT_2000011c + 0x58) = *(uint *)(DAT_2000011c + 0x58) & ~param_2;
  }
  *(undefined1 *)(DAT_2000011c + 0x5c) = 0;
  FUN_08012e04();
  return bVar1;
}



/* ==== 08013ac0 FUN_08013ac0 ==== */

undefined4 FUN_08013ac0(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = 0;
  if (param_1 != 0) {
    if (param_1 != DAT_2000011c) {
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
      FUN_08012ca0(param_1 + 4);
      *(int *)(param_1 + 0x2c) = *(int *)(param_1 + 0x4c);
      *(int *)(param_1 + 0x18) = 0xf - *(int *)(param_1 + 0x4c);
      uVar2 = *(uint *)(param_1 + 0x2c);
      if (DAT_2000012c < uVar2) {
        DAT_2000012c = uVar2;
      }
      FUN_08012dd4(&DAT_200005d4 + uVar2 * 5,param_1 + 4);
      uVar1 = 1;
    }
  }
  return uVar1;
}



/* ==== 08013b24 FUN_08013b24 ==== */

undefined4 FUN_08013b24(int param_1)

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
  FUN_08012ca0();
  if (DAT_2000014c == 0) {
    FUN_08012ca0(iVar4 + 4);
    uVar3 = *(uint *)(iVar4 + 0x2c);
    if (DAT_2000012c < uVar3) {
      DAT_2000012c = uVar3;
    }
    puVar2 = &DAT_200005d4 + uVar3 * 5;
    iVar1 = iVar4 + 4;
  }
  else {
    puVar2 = &DAT_20000728;
  }
  FUN_08012dd4(puVar2,iVar1);
  if (*(uint *)(DAT_2000011c + 0x2c) < *(uint *)(iVar4 + 0x2c)) {
    DAT_20000138 = 1;
    return 1;
  }
  return 0;
}



/* ==== 08013b88 FUN_08013b88 ==== */

undefined4 FUN_08013b88(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = 0;
  uVar4 = 0;
  if (DAT_2000014c == 0) {
    disableIRQinterrupts();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  FUN_08012dec();
  DAT_2000014c = DAT_2000014c + -1;
  if ((DAT_2000014c == 0) && (DAT_20000124 != 0)) {
    while (DAT_20000728 != 0) {
      iVar3 = *(int *)(DAT_20000734 + 0xc);
      FUN_08012ca0(iVar3 + 0x18);
      FUN_08012ca0(iVar3 + 4);
      uVar1 = *(uint *)(iVar3 + 0x2c);
      if (DAT_2000012c < uVar1) {
        DAT_2000012c = uVar1;
      }
      FUN_08012dd4(&DAT_200005d4 + uVar1 * 5,iVar3 + 4);
      if (*(uint *)(DAT_2000011c + 0x2c) <= *(uint *)(iVar3 + 0x2c)) {
        DAT_20000138 = 1;
      }
    }
    if (iVar3 != 0) {
      FUN_080128ec();
    }
    iVar3 = DAT_20000134;
    if (DAT_20000134 != 0) {
      do {
        iVar2 = FUN_08013988();
        if (iVar2 != 0) {
          DAT_20000138 = 1;
        }
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
      DAT_20000134 = 0;
    }
    if (DAT_20000138 != 0) {
      uVar4 = 1;
      FUN_08012e64();
    }
  }
  FUN_08012e04();
  return uVar4;
}



/* ==== 08013c34 FUN_08013c34 ==== */

undefined4 * FUN_08013c34(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_08012a68(0x2c);
  if (puVar1 != (undefined4 *)0x0) {
    if (param_2 == 0) {
      disableIRQinterrupts();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
    FUN_08012478();
    *puVar1 = param_1;
    puVar1[6] = param_2;
    puVar1[7] = param_3;
    puVar1[8] = param_4;
    puVar1[9] = param_5;
    FUN_08012d9e(puVar1 + 1);
  }
  return puVar1;
}



/* ==== 08013c78 FUN_08013c78 ==== */

void FUN_08013c78(void)

{
  int iVar1;
  
  FUN_08012478();
  if (DAT_20000168 != 0) {
    iVar1 = FUN_08013868(&LAB_080129a8_1,"Tmr Svc",0x100,0,7,&DAT_2000016c);
    if (iVar1 != 0) {
      return;
    }
  }
  disableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08013cb8 FUN_08013cb8 ==== */

undefined8 FUN_08013cb8(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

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
  if (DAT_20000168 != 0) {
    uStack_1c = param_3;
    uStack_18 = param_1;
    if (5 < param_2) {
      uVar1 = FUN_08013786(DAT_20000168,&local_20,param_4,0);
      return CONCAT44(local_20,uVar1);
    }
    iVar2 = FUN_0801395c((int)register0x00000054 + -0x14);
    if (iVar2 != 2) {
      param_5 = 0;
    }
    uVar1 = FUN_08013668(DAT_20000168,&local_20,param_5,0);
  }
  return CONCAT44(local_20,uVar1);
}



/* ==== 08013d34 FUN_08013d34 ==== */

undefined4 FUN_08013d34(undefined4 *param_1)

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



/* ==== 08013d6e FUN_08013d6e ==== */

void FUN_08013d6e(undefined1 *param_1,uint param_2,undefined1 *param_3)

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



/* ==== 08013da4 FUN_08013da4 ==== */

void FUN_08013da4(undefined1 *param_1,uint param_2,int param_3)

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



/* ==== 08013dc0 vec31_08013dc0 ==== */

void vec31_08013dc0(void)

{
  DAT_4000607c = 0;
  return;
}



/* ==== 08013dc8 FUN_08013dc8 ==== */

undefined4 FUN_08013dc8(char *param_1,uint param_2,undefined1 *param_3)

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
        FUN_08013d34(pcVar6);
        param_3 = local_218;
        param_2 = 0x200;
      }
      else {
        FUN_08013d34(pcVar6);
        FUN_08013d34(pcVar3);
        param_3 = local_218;
        param_2 = 0x400;
      }
    }
    FUN_08013d6e(pcVar6,param_2,param_3);
  }
  else {
    local_21c = 0x80;
  }
  return local_21c;
}



/* ==== 08013e9c FUN_08013e9c ==== */

void FUN_08013e9c(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  
  uVar1 = param_2 | param_4;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x100000)) {
      if ((param_2 << 1 < 0xffe00000) && (param_4 << 1 < 0xffe00000)) {
        return;
      }
      goto LAB_08013eee;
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
LAB_08013eee:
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



/* ==== 08013f00 FUN_08013f00 ==== */

void FUN_08013f00(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  
  uVar1 = param_2 | param_4;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x100000)) {
      if ((param_2 << 1 < 0xffe00000) && (param_4 << 1 < 0xffe00000)) {
        return;
      }
      goto LAB_08013f52;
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
LAB_08013f52:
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



/* ==== 08013f64 FUN_08013f64 ==== */

void FUN_08013f64(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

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
      goto LAB_08013fb6;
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
LAB_08013fb6:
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



/* ==== 08013fcc FUN_08013fcc ==== */

uint FUN_08013fcc(uint param_1,uint param_2)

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
    FUN_0801422c(param_1,param_2 ^ 0x80000000);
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
    if (!CARRY4(uVar1,uVar4)) goto LAB_08013ffe;
  }
  uVar6 = uVar6 >> 1 | (uVar6 | 1) << 0x1f;
  uVar2 = uVar2 + 1;
  unaff_r6 = unaff_r6 + 1;
LAB_08013ffe:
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



/* ==== 08013fd8 FUN_08013fd8 ==== */

uint FUN_08013fd8(uint param_1,uint param_2)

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



/* ==== 08014058 FUN_08014058 ==== */

void FUN_08014058(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_1 | param_2;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x800000)) {
      if ((param_1 << 1 < 0xff000000) && (param_2 << 1 < 0xff000000)) {
        return;
      }
      goto LAB_0801409c;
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
LAB_0801409c:
      FUN_08004884(param_1,param_2,0x4120009);
      return;
    }
    if (-1 < (int)(uVar1 - 0x800000)) {
      return;
    }
  }
  return;
}



/* ==== 080140ac FUN_080140ac ==== */

void FUN_080140ac(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_1 | param_2;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x800000)) {
      if ((param_1 << 1 < 0xff000000) && (param_2 << 1 < 0xff000000)) {
        return;
      }
      goto LAB_080140f0;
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
LAB_080140f0:
      FUN_08004884(param_1,param_2,0x4160009);
      return;
    }
    if (-1 < (int)(uVar1 - 0x800000)) {
      return;
    }
  }
  return;
}



/* ==== 08014100 FUN_08014100 ==== */

int FUN_08014100(uint param_1,uint param_2)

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
LAB_08014184:
    if ((uVar2 != 0xff) && (uVar4 != 0xff)) {
      return iVar6 * -0x80000000;
    }
  }
  else {
    uVar4 = (param_2 & 0x7fffffff) >> 0x17;
    if (uVar4 == 0) goto LAB_08014184;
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
      goto LAB_08014178;
    }
  }
  if (((0xff000000 < param_1 * 2) || (0xff000000 < param_2 * 2)) || (uVar2 + uVar4 == 0xff)) {
    return 0x7fc00000;
  }
LAB_08014178:
  return (iVar6 * 0x100 | 0xffU) << 0x17;
}



/* ==== 080141b0 FUN_080141b0 ==== */

void FUN_080141b0(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_2 | param_1;
  if ((int)uVar1 < 0) {
    if (-1 < (int)(uVar1 + 0x800000)) {
      if ((param_2 << 1 < 0xff000000) && (param_1 << 1 < 0xff000000)) {
        return;
      }
      goto LAB_080141f4;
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
LAB_080141f4:
      FUN_08004884(param_2,param_1,0x4160009);
      return;
    }
    if (-1 < (int)(uVar1 - 0x800000)) {
      return;
    }
  }
  return;
}



/* ==== 08014208 FUN_08014208 ==== */

uint FUN_08014208(uint param_1,uint param_2)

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
    FUN_0801422c(param_1 ^ 0x80000000,param_2 ^ 0x80000000);
  }
  uVar8 = FUN_08013fd8();
  uVar6 = (uint)(uVar8 >> 0x20);
  uVar4 = (uint)uVar8;
  uVar5 = uVar4 ^ uVar6;
  if ((int)uVar5 < 0) {
    uVar9 = FUN_08013fd8(uVar4,uVar6 ^ 0x80000000);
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
LAB_080142d0:
        return (uVar7 + 0xc0 >> 8) << 0x1f;
      }
      uVar6 = (uVar6 & 0x3fffffff) << 1;
      uVar7 = uVar7 - 1;
      if (uVar3 == 1) goto LAB_080142d0;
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



/* ==== 08014220 FUN_08014220 ==== */

uint FUN_08014220(uint param_1,uint param_2)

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
    uVar7 = FUN_08013fd8(param_1,param_2 ^ 0x80000000);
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
LAB_080142d0:
        return (uVar6 + 0xc0 >> 8) << 0x1f;
      }
      uVar5 = (uVar5 & 0x3fffffff) << 1;
      uVar6 = uVar6 - 1;
      if (uVar2 == 1) goto LAB_080142d0;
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



/* ==== 0801422c FUN_0801422c ==== */

uint FUN_0801422c(uint param_1,uint param_2)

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
LAB_08014260:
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
    if (uVar3 != 1) goto LAB_08014260;
  }
  return (uVar6 + 0xc0 >> 8) << 0x1f;
}


