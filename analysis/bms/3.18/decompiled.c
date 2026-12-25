/* Automatic Ghidra output, not original source. Types, names and control flow may be wrong. */

/* ==== 080030d0 FUN_080030d0 ==== */

/* WARNING: Removing unreachable block (ram,0x080030e8) */
/* WARNING: Removing unreachable block (ram,0x080030fa) */

void FUN_080030d0(void)

{
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x80036aa)(&DAT_0801231c,&DAT_20000200,0x6b4);
  return;
}



/* ==== 08003128 FUN_08003128 ==== */

undefined8 FUN_08003128(undefined4 param_1,undefined4 param_2)

{
  return CONCAT44(param_2,param_1);
}



/* ==== 0800312c FUN_0800312c ==== */

void FUN_0800312c(void)

{
  return;
}



/* ==== 08003130 FUN_08003130 ==== */

void FUN_08003130(void)

{
  undefined4 uVar1;
  undefined4 extraout_r2;
  uint extraout_r2_00;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined1 *puVar5;
  undefined4 *puVar6;
  uint uVar7;
  bool bVar8;
  undefined8 uVar9;
  
  uVar1 = FUN_08003644();
  FUN_08003128(uVar1,extraout_r2);
  FUN_08003700();
  uVar9 = FUN_08003682();
  FUN_0800312c();
  uVar9 = FUN_0800369c((int)uVar9,(int)((ulonglong)uVar9 >> 0x20));
  for (uVar7 = extraout_r2_00; puVar4 = (undefined4 *)((ulonglong)uVar9 >> 0x20), puVar6 = (undefined4 *)uVar9, 0xf < uVar7; uVar7 = uVar7 - 0x10) {
    uVar1 = puVar4[1];
    uVar2 = puVar4[2];
    uVar3 = puVar4[3];
    *puVar6 = *puVar4;
    puVar6[1] = uVar1;
    puVar6[2] = uVar2;
    puVar6[3] = uVar3;
    uVar9 = CONCAT44(puVar4 + 4,puVar6 + 4);
  }
  if (7 < uVar7) {
    uVar1 = puVar4[1];
    *puVar6 = *puVar4;
    puVar6[1] = uVar1;
    uVar9 = CONCAT44(puVar4 + 2,puVar6 + 2);
    uVar7 = uVar7 - 8;
  }
  puVar4 = (undefined4 *)((ulonglong)uVar9 >> 0x20);
  if (3 < uVar7) {
    *(undefined4 *)uVar9 = *puVar4;
    uVar9 = CONCAT44(puVar4 + 1,(undefined4 *)uVar9 + 1);
    uVar7 = uVar7 - 4;
  }
  while (puVar5 = (undefined1 *)((ulonglong)uVar9 >> 0x20), bVar8 = uVar7 != 0, uVar7 = uVar7 - 1, bVar8) {
    *(undefined1 *)uVar9 = *puVar5;
    uVar9 = CONCAT44(puVar5 + 1,(undefined1 *)uVar9 + 1);
  }
  return;
}



/* ==== 08003142 FUN_08003142 ==== */

void FUN_08003142(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  uint extraout_r2;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined1 *puVar5;
  undefined4 *puVar6;
  uint uVar7;
  bool bVar8;
  undefined8 uVar9;
  
  FUN_0800312c();
  uVar9 = FUN_0800369c(param_1,param_2);
  for (uVar7 = extraout_r2; puVar4 = (undefined4 *)((ulonglong)uVar9 >> 0x20), puVar6 = (undefined4 *)uVar9, 0xf < uVar7; uVar7 = uVar7 - 0x10) {
    uVar1 = puVar4[1];
    uVar2 = puVar4[2];
    uVar3 = puVar4[3];
    *puVar6 = *puVar4;
    puVar6[1] = uVar1;
    puVar6[2] = uVar2;
    puVar6[3] = uVar3;
    uVar9 = CONCAT44(puVar4 + 4,puVar6 + 4);
  }
  if (7 < uVar7) {
    uVar1 = puVar4[1];
    *puVar6 = *puVar4;
    puVar6[1] = uVar1;
    uVar9 = CONCAT44(puVar4 + 2,puVar6 + 2);
    uVar7 = uVar7 - 8;
  }
  puVar4 = (undefined4 *)((ulonglong)uVar9 >> 0x20);
  if (3 < uVar7) {
    *(undefined4 *)uVar9 = *puVar4;
    uVar9 = CONCAT44(puVar4 + 1,(undefined4 *)uVar9 + 1);
    uVar7 = uVar7 - 4;
  }
  while (puVar5 = (undefined1 *)((ulonglong)uVar9 >> 0x20), bVar8 = uVar7 != 0, uVar7 = uVar7 - 1, bVar8) {
    *(undefined1 *)uVar9 = *puVar5;
    uVar9 = CONCAT44(puVar5 + 1,(undefined1 *)uVar9 + 1);
  }
  return;
}



/* ==== 08003150 FUN_08003150 ==== */

void FUN_08003150(undefined4 *param_1,undefined4 *param_2,uint param_3)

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



/* ==== 08003188 Reset ==== */

/* WARNING: Removing unreachable block (ram,0x080030e8) */
/* WARNING: Removing unreachable block (ram,0x080030fa) */

void Reset(void)

{
  FUN_080087a8();
  FUN_080030d0();
  FUN_08003130();
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x80036aa)(&DAT_0801231c,&DAT_20000200,0x6b4);
  return;
}



/* ==== 0800319a vec-5_0800319a ==== */

void vec_5_0800319a(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080031a2 vec0_080031a2 ==== */

void vec0_080031a2(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080031ac vec5_080031ac ==== */

void vec5_080031ac(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080031ae vec6_080031ae ==== */

void vec6_080031ae(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080031b4 vec9_080031b4 ==== */

void vec9_080031b4(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080031ba vec12_080031ba ==== */

void vec12_080031ba(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080031c0 vec15_080031c0 ==== */

void vec15_080031c0(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080031c2 vec16_080031c2 ==== */

void vec16_080031c2(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080031c4 vec17_080031c4 ==== */

void vec17_080031c4(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080031d2 vec24_080031d2 ==== */

void vec24_080031d2(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080031d4 vec25_080031d4 ==== */

void vec25_080031d4(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080031d6 vec26_080031d6 ==== */

void vec26_080031d6(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080031e4 FUN_080031e4 ==== */

undefined8 FUN_080031e4(void)

{
  return 0x20003f4820003a48;
}



/* ==== 08003208 FUN_08003208 ==== */

undefined4 FUN_08003208(void)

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



/* ==== 08003210 FUN_08003210 ==== */

void FUN_08003210(uint param_1)

{
  bool bVar1;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    enableIRQinterrupts((param_1 & 1) == 1);
  }
  return;
}



/* ==== 08003216 FUN_08003216 ==== */

void FUN_08003216(undefined4 param_1,undefined4 param_2)

{
  if (DAT_20000864 != 1) {
    DAT_20000864 = 1;
    DAT_2000085c = param_1;
  }
  DAT_20000860 = param_2;
  DAT_e000ed04 = 0x10000000;
  return;
}



/* ==== 08003232 vec-2_08003232 ==== */

/* WARNING: Control flow encountered bad instruction data */

void vec_2_08003232(void)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  undefined4 unaff_r6;
  undefined4 unaff_r7;
  undefined4 unaff_r8;
  undefined4 unaff_r9;
  undefined4 unaff_r10;
  undefined4 unaff_r11;
  
  uVar3 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar3 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  if (DAT_20000864 != 0) {
    DAT_20000864 = 0;
    if (DAT_2000085c != (int *)0x0) {
      iVar2 = getProcessStackPointer();
      *DAT_2000085c = iVar2 + -0x20;
      *(undefined4 *)(iVar2 + -0x20) = unaff_r4;
      *(undefined4 *)(iVar2 + -0x1c) = unaff_r5;
      *(undefined4 *)(iVar2 + -0x18) = unaff_r6;
      *(undefined4 *)(iVar2 + -0x14) = unaff_r7;
      *(undefined4 *)(iVar2 + -0x10) = unaff_r8;
      *(undefined4 *)(iVar2 + -0xc) = unaff_r9;
      *(undefined4 *)(iVar2 + -8) = unaff_r10;
      *(undefined4 *)(iVar2 + -4) = unaff_r11;
    }
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setProcessStackPointer(*DAT_20000860 + 0x20);
    }
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    enableIRQinterrupts((uVar3 & 1) == 1);
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



/* ==== 08003286 FUN_08003286 ==== */

undefined4 FUN_08003286(undefined4 param_1)

{
  bool bVar1;
  undefined4 *puVar2;
  uint uVar3;
  
  DAT_20000860 = param_1;
  DAT_2000085c = 0;
  DAT_20000864 = 1;
  uVar3 = DAT_e000ed20;
  DAT_e000ed20 = uVar3 | 0xff0000;
  DAT_e000ed04 = 0x10000000;
  puVar2 = (undefined4 *)DAT_e000ed08;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setMainStackPointer(*puVar2);
  }
  enableIRQinterrupts();
  return *puVar2;
}



/* ==== 080032b4 vec-13_080032b4 ==== */

void vec_13_080032b4(void)

{
  undefined4 uVar1;
  
  uVar1 = getProcessStackPointer();
  FUN_0800ed28(uVar1);
  return;
}



/* ==== 080032e0 FUN_080032e0 ==== */

void FUN_080032e0(uint *param_1,undefined1 *param_2,uint param_3)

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
      FUN_08003150();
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



/* ==== 0800339a FUN_0800339a ==== */

void FUN_0800339a(undefined4 *param_1,uint param_2)

{
  if (param_2 != 0) {
    if (((uint)param_1 & 1) != 0) {
      *(undefined1 *)param_1 = 0;
      param_1 = (undefined4 *)((int)param_1 + 1);
      param_2 = param_2 - 1;
    }
    if ((1 < param_2) && ((int)param_1 << 0x1e < 0)) {
      *(undefined2 *)param_1 = 0;
      param_1 = (undefined4 *)((int)param_1 + 2);
      param_2 = param_2 - 2;
    }
  }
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



/* ==== 0800339e FUN_0800339e ==== */

void FUN_0800339e(undefined4 *param_1,uint param_2)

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



/* ==== 080033a2 FUN_080033a2 ==== */

undefined4 FUN_080033a2(undefined4 *param_1)

{
  return *param_1;
}



/* ==== 080033c4 FUN_080033c4 ==== */

void FUN_080033c4(undefined4 param_1,undefined1 *param_2)

{
  *param_2 = (char)param_1;
  param_2[1] = (char)((uint)param_1 >> 8);
  param_2[2] = (char)((uint)param_1 >> 0x10);
  param_2[3] = (char)((uint)param_1 >> 0x18);
  return;
}



/* ==== 080033d4 FUN_080033d4 ==== */

undefined8 FUN_080033d4(undefined8 *param_1)

{
  return *param_1;
}



/* ==== 0800340e FUN_0800340e ==== */

void FUN_0800340e(undefined4 param_1,undefined4 param_2,undefined1 *param_3)

{
  *param_3 = (char)param_1;
  param_3[1] = (char)((uint)param_1 >> 8);
  param_3[2] = (char)((uint)param_1 >> 0x10);
  param_3[3] = (char)((uint)param_1 >> 0x18);
  param_3[4] = (char)param_2;
  param_3[5] = (char)((uint)param_2 >> 8);
  param_3[6] = (char)((uint)param_2 >> 0x10);
  param_3[7] = (char)((uint)param_2 >> 0x18);
  return;
}



/* ==== 0800343a FUN_0800343a ==== */

/* WARNING: Removing unreachable block (ram,0x0800357e) */
/* WARNING: Removing unreachable block (ram,0x08003578) */
/* WARNING: Removing unreachable block (ram,0x08003588) */

longlong FUN_0800343a(uint param_1,uint param_2)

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



/* ==== 0800344e FUN_0800344e ==== */

longlong FUN_0800344e(uint param_1,uint param_2)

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
    if (param_1 >> 4 < param_2) goto LAB_08003542;
    uVar1 = param_2;
    if (param_1 >> 8 < param_2) goto LAB_08003512;
LAB_080034ec:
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
LAB_08003512:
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
LAB_08003542:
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
  if (param_1 >> 1 < param_2) goto LAB_080034c0;
  if (param_2 <= param_1 >> 4) {
    if (param_2 <= param_1 >> 8) {
      uVar5 = 0;
      uVar1 = param_2;
      goto LAB_080034ec;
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
LAB_080034c0:
  uVar5 = param_1 - param_2;
  if (param_2 > param_1) {
    uVar5 = param_1;
  }
  return CONCAT44(uVar5,iVar3 * 2 + (uint)(param_2 <= param_1));
}



/* ==== 0800359a FUN_0800359a ==== */

uint FUN_0800359a(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = param_1 << 8;
  uVar2 = (int)param_1 >> 0x17;
  if ((uVar2 == 0) || (uVar1 = uVar1 | 0x80000000, -1 < (int)uVar2)) {
    if ((int)(0x9e - uVar2) < 1) {
LAB_080035d0:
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
    if (((int)uVar2 < 0) || (uVar2 = uVar1 >> (uVar2 & 0xff), uVar1 = -uVar2, uVar2 != 0 && -1 < (int)uVar1)) goto LAB_080035d0;
  }
  return uVar1;
}



/* ==== 0800362e FUN_0800362e ==== */

uint FUN_0800362e(uint param_1)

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



/* ==== 08003644 FUN_08003644 ==== */

void FUN_08003644(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 unaff_lr;
  uint *puVar3;
  
  uVar1 = FUN_08003694();
  *(undefined4 *)((uVar1 & 0xfffffff8) + 0x5c) = unaff_lr;
  puVar3 = (uint *)((uVar1 & 0xfffffff8) + 0x58);
  *puVar3 = uVar1;
  FUN_080031e4();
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



/* ==== 08003682 FUN_08003682 ==== */

void FUN_08003682(undefined4 param_1)

{
  FUN_08003142(param_1);
  return;
}



/* ==== 08003694 FUN_08003694 ==== */

undefined * FUN_08003694(void)

{
  return &DAT_200039e8;
}



/* ==== 0800369c FUN_0800369c ==== */

void FUN_0800369c(void)

{
  software_bkpt(0xab);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08003700 FUN_08003700 ==== */

undefined4 FUN_08003700(void)

{
  FUN_08003208();
  FUN_0800f92c();
  return 0;
}



/* ==== 08003710 FUN_08003710 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 FUN_08003710(undefined1 param_1,uint param_2,ushort *param_3)

{
  undefined2 uVar1;
  int iVar2;
  uint uVar3;
  int local_18;
  
  local_18 = 0;
  FUN_08007374(0x16);
  DAT_40045002 = 8;
  DAT_40045006 = 0;
  DAT_40045000 = DAT_40045000 & 0xfe | 1;
  DAT_40045008 = param_1;
  for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1) {
    DAT_40045000 = DAT_40045000 | 0x80;
    do {
      iVar2 = FUN_08007574(0x16);
    } while (iVar2 == 0);
    FUN_0800708c(0x16);
    *param_3 = _DAT_4004500e;
    param_3 = param_3 + 1;
    local_18 = (uint)_DAT_4004500e + local_18;
  }
  uVar1 = FUN_0800343a(local_18,param_2);
  return uVar1;
}



/* ==== 08003790 FUN_08003790 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08003790(void)

{
  byte bVar1;
  
  FUN_08007374(0x16);
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 | 1;
  DAT_40045000 = 0;
  FUN_0800708c(0x16);
  FUN_08009694(0x16);
  _DAT_40040050 = _DAT_40040050 | 7;
  DAT_40045002 = 0;
  DAT_40045004 = 0;
  DAT_40045006 = 0;
  DAT_4004500b = 0xff;
  DAT_4004500a = 0;
  DAT_40045000 = 0x29;
  return;
}



/* ==== 0800381c FUN_0800381c ==== */

void FUN_0800381c(void)

{
  DAT_40045000 = DAT_40045000 & 0xfe;
  return;
}



/* ==== 08003830 FUN_08003830 ==== */

void FUN_08003830(void)

{
  DAT_40045000 = DAT_40045000 & 0x7f;
  FUN_08007374(0x16);
  FUN_0800708c(0x16);
  FUN_08009694(0x16);
  return;
}



/* ==== 08003858 FUN_08003858 ==== */

void FUN_08003858(int param_1)

{
  FUN_08007fc4((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4],5);
  FUN_08007f98((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_08007f98((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_080038c4();
  FUN_08008194((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_080038c4();
  FUN_08007f98((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_080038c4();
  return;
}



/* ==== 080038c4 FUN_080038c4 ==== */

void FUN_080038c4(void)

{
  char cVar1;
  bool bVar2;
  
  cVar1 = '\x0f';
  do {
    bVar2 = cVar1 != '\0';
    cVar1 = cVar1 + -1;
  } while (bVar2);
  return;
}



/* ==== 080038dc FUN_080038dc ==== */

void FUN_080038dc(int param_1)

{
  FUN_08007fc4((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4],5);
  FUN_08007f98((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_08008194((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_080038c4();
  FUN_08008194((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_080038c4();
  FUN_08007f98((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_080038c4();
  return;
}



/* ==== 08003948 FUN_08003948 ==== */

uint FUN_08003948(int param_1)

{
  byte bVar1;
  int iVar2;
  uint unaff_r5;
  
  FUN_08007fc4((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4],0);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007f98((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
    FUN_080038c4();
    FUN_08008194((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
    FUN_080038c4();
    unaff_r5 = (unaff_r5 & 0x7f) << 1;
    iVar2 = FUN_08007fac((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
    if (iVar2 != 0) {
      unaff_r5 = unaff_r5 | 1;
    }
  }
  FUN_08007f98((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  return unaff_r5;
}



/* ==== 080039cc FUN_080039cc ==== */

void FUN_080039cc(uint param_1,int param_2)

{
  byte bVar1;
  
  FUN_08007fc4((&DAT_20000686)[param_2 * 4],(&DAT_20000687)[param_2 * 4],5);
  FUN_08007f98((&DAT_20000684)[param_2 * 4],(&DAT_20000685)[param_2 * 4]);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007f98((&DAT_20000686)[param_2 * 4],(&DAT_20000687)[param_2 * 4]);
    }
    else {
      FUN_08008194((&DAT_20000686)[param_2 * 4],(&DAT_20000687)[param_2 * 4]);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_080038c4();
    FUN_08008194((&DAT_20000684)[param_2 * 4],(&DAT_20000685)[param_2 * 4]);
    FUN_080038c4();
    FUN_08007f98((&DAT_20000684)[param_2 * 4],(&DAT_20000685)[param_2 * 4]);
    FUN_080038c4();
  }
  return;
}



/* ==== 08003a68 FUN_08003a68 ==== */

undefined4 FUN_08003a68(int param_1)

{
  FUN_08007fc4((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4],5);
  FUN_08008194((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_08008194((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_080038c4();
  FUN_08007f98((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_080038c4();
  FUN_08007f98((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_080038c4();
  return 1;
}



/* ==== 08003ad8 FUN_08003ad8 ==== */

void FUN_08003ad8(int param_1)

{
  FUN_08007fc4((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4],5);
  FUN_08007f98((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_08007f98((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_080038c4();
  FUN_08008194((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_080038c4();
  FUN_08008194((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_080038c4();
  return;
}



/* ==== 08003b48 FUN_08003b48 ==== */

undefined4 FUN_08003b48(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 9999;
  FUN_08007fc4((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4],0);
  FUN_08008194((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_080038c4();
  FUN_08008194((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_080038c4();
  do {
    iVar1 = FUN_08007fac((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
    if (iVar1 == 0) {
      FUN_08007f98((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_08003ad8(param_1);
  return 0;
}



/* ==== 08003bd0 FUN_08003bd0 ==== */

void FUN_08003bd0(void)

{
  FUN_08007fc4(DAT_20000684,DAT_20000685,5);
  FUN_08007fc4(DAT_20000686,DAT_20000687,5);
  return;
}



/* ==== 08003bf0 FUN_08003bf0 ==== */

undefined4 FUN_08003bf0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  byte local_144 [288];
  undefined4 uStack_24;
  undefined4 local_20;
  int local_1c;
  int iStack_18;
  
  uStack_24 = param_1;
  local_20 = param_2;
  local_1c = param_3;
  iStack_18 = param_4;
  FUN_0800339e(local_144,0x120);
  iVar2 = FUN_08003a68(param_1);
  if (iVar2 == 0) {
    FUN_08003ad8(param_1);
    uVar3 = 0;
  }
  else {
    FUN_080039cc(0x40,param_1);
    iVar2 = FUN_08003b48(param_1);
    if (iVar2 == 0) {
      FUN_08003ad8(param_1);
      uVar3 = 0;
    }
    else {
      FUN_080039cc(local_20,param_1);
      iVar2 = FUN_08003b48(param_1);
      if (iVar2 == 0) {
        FUN_08003ad8(param_1);
        uVar3 = 0;
      }
      else {
        iVar2 = FUN_08003a68(param_1);
        if (iVar2 == 0) {
          FUN_08003ad8(param_1);
          uVar3 = 0;
        }
        else {
          FUN_080039cc(0x41,param_1);
          iVar2 = FUN_08003b48(param_1);
          if (iVar2 == 0) {
            FUN_08003ad8(param_1);
            uVar3 = 0;
          }
          else {
            uVar3 = FUN_0800d120(0x40,0);
            uVar3 = FUN_0800d120(local_20,uVar3);
            uVar3 = FUN_0800d120(0x41,uVar3);
            for (uVar5 = 0; (int)uVar5 < param_4; uVar5 = uVar5 + 1 & 0xffff) {
              bVar1 = FUN_08003948(param_1);
              local_144[uVar5 * 2] = bVar1;
              FUN_08003858(param_1);
              bVar1 = FUN_08003948(param_1);
              local_144[uVar5 * 2 + 1] = bVar1;
              if ((int)(uVar5 + 1) < param_4) {
                FUN_08003858(param_1);
              }
              else {
                FUN_080038dc(param_1);
              }
            }
            FUN_08003ad8(param_1);
            for (uVar5 = 0; (int)uVar5 < param_4; uVar5 = uVar5 + 1 & 0xffff) {
              uVar4 = FUN_0800d120(local_144[uVar5 * 2],uVar3);
              if (local_144[uVar5 * 2 + 1] != uVar4) {
                return 0;
              }
              *(byte *)(local_1c + uVar5) = local_144[uVar5 * 2];
              uVar3 = 0;
            }
            uVar3 = 1;
          }
        }
      }
    }
  }
  return uVar3;
}



/* ==== 08003d1e FUN_08003d1e ==== */

undefined4 FUN_08003d1e(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 local_28;
  
  iVar1 = FUN_08003a68(param_1);
  if (iVar1 == 0) {
    FUN_08003ad8(param_1);
    uVar2 = 0;
  }
  else {
    FUN_080039cc(0x40,param_1);
    iVar1 = FUN_08003b48(param_1);
    if (iVar1 == 0) {
      FUN_08003ad8(param_1);
      uVar2 = 0;
    }
    else {
      FUN_080039cc(param_2,param_1);
      iVar1 = FUN_08003b48(param_1);
      if (iVar1 == 0) {
        FUN_08003ad8(param_1);
        uVar2 = 0;
      }
      else {
        uVar2 = FUN_0800d120(0x40,0);
        local_28 = FUN_0800d120(param_2,uVar2);
        for (uVar3 = 0; (int)uVar3 < param_4; uVar3 = uVar3 + 1 & 0xff) {
          uVar2 = FUN_0800d120(*(undefined1 *)(param_3 + uVar3),local_28);
          FUN_080039cc(*(undefined1 *)(param_3 + uVar3),param_1);
          iVar1 = FUN_08003b48(param_1);
          if (iVar1 == 0) {
            FUN_08003ad8(param_1);
            return 0;
          }
          FUN_080039cc(uVar2,param_1);
          iVar1 = FUN_08003b48(param_1);
          if (iVar1 == 0) {
            FUN_08003ad8(param_1);
            return 0;
          }
          local_28 = 0;
        }
        FUN_08003ad8(param_1);
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}



/* ==== 08003de8 FUN_08003de8 ==== */

void FUN_08003de8(void)

{
  FUN_08007f98(3,7);
  FUN_08007f98(3,8);
  FUN_08003e18();
  FUN_08008194(3,7);
  FUN_08003e18();
  FUN_08007f98(3,7);
  FUN_08003e18();
  return;
}



/* ==== 08003e18 FUN_08003e18 ==== */

void FUN_08003e18(void)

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



/* ==== 08003e30 FUN_08003e30 ==== */

void FUN_08003e30(void)

{
  FUN_08007f98(3,7);
  FUN_08008194(3,8);
  FUN_08003e18();
  FUN_08008194(3,7);
  FUN_08003e18();
  FUN_08007f98(3,7);
  FUN_08003e18();
  return;
}



/* ==== 08003e60 FUN_08003e60 ==== */

uint FUN_08003e60(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_08008194(3,8);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007f98(3,7);
    FUN_08003e18();
    FUN_08008194(3,7);
    FUN_08003e18();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_08007fac(3,8);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08007f98(3,7);
  return unaff_r4;
}



/* ==== 08003eae FUN_08003eae ==== */

void FUN_08003eae(uint param_1)

{
  byte bVar1;
  
  FUN_08007f98(3,7);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007f98(3,8);
    }
    else {
      FUN_08008194(3,8);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08003e18();
    FUN_08008194(3,7);
    FUN_08003e18();
    FUN_08007f98(3,7);
    FUN_08003e18();
  }
  FUN_08007f98(3,7);
  return;
}



/* ==== 08003f0c FUN_08003f0c ==== */

undefined4 FUN_08003f0c(void)

{
  FUN_08008194(3,8);
  FUN_08008194(3,7);
  FUN_08003e18();
  FUN_08007f98(3,8);
  FUN_08003e18();
  FUN_08007f98(3,8);
  FUN_08003e18();
  return 1;
}



/* ==== 08003f3e FUN_08003f3e ==== */

void FUN_08003f3e(void)

{
  FUN_08007f98(3,7);
  FUN_08007f98(3,8);
  FUN_08003e18();
  FUN_08008194(3,7);
  FUN_08003e18();
  FUN_08008194(3,8);
  FUN_08003e18();
  return;
}



/* ==== 08003f6e FUN_08003f6e ==== */

undefined4 FUN_08003f6e(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_08008194(3,8);
  FUN_08003e18();
  FUN_08008194(3,7);
  FUN_08003e18();
  do {
    iVar1 = FUN_08007fac(3,8);
    if (iVar1 == 0) {
      FUN_08007f98(3,7);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_08003f3e();
  return 0;
}



/* ==== 08003fb2 FUN_08003fb2 ==== */

void FUN_08003fb2(void)

{
  FUN_08007fc4(0,10);
  FUN_08007fc4(3,9,5);
  FUN_08007f98(3,9);
  FUN_08007fc4(3,7,5);
  FUN_08007f98(3,7);
  FUN_08007fc4(3,8,5);
  FUN_08007f98(3,8);
  return;
}



/* ==== 08003ff6 FUN_08003ff6 ==== */

void FUN_08003ff6(void)

{
  FUN_08007fc4(3,9,4);
  FUN_08007fc4(3,7,5);
  FUN_08007fc4(3,8,5);
  FUN_08008194(3,9);
  FUN_08008194(3,8);
  FUN_08008194(3,7);
  return;
}



/* ==== 08004030 FUN_08004030 ==== */

undefined4 FUN_08004030(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08003f0c();
  if (iVar1 == 0) {
    FUN_08003f3e();
    uVar2 = 0;
  }
  else {
    FUN_08003eae(0x70);
    iVar1 = FUN_08003f6e();
    if (iVar1 == 0) {
      FUN_08003f3e();
      uVar2 = 0;
    }
    else {
      FUN_08003eae(0xbe);
      iVar1 = FUN_08003f6e();
      if (iVar1 == 0) {
        FUN_08003f3e();
        uVar2 = 0;
      }
      else {
        FUN_08003eae(8);
        iVar1 = FUN_08003f6e();
        if (iVar1 == 0) {
          FUN_08003f3e();
          uVar2 = 0;
        }
        else {
          FUN_08003eae(0);
          iVar1 = FUN_08003f6e();
          if (iVar1 == 0) {
            FUN_08003f3e();
            uVar2 = 0;
          }
          else {
            FUN_08003f3e();
            uVar2 = 1;
          }
        }
      }
    }
  }
  return uVar2;
}



/* ==== 080040a2 FUN_080040a2 ==== */

undefined4 FUN_080040a2(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_08003f0c();
  if (iVar2 == 0) {
    FUN_08003f3e();
    uVar3 = 0;
  }
  else {
    FUN_08003eae(0x71);
    iVar2 = FUN_08003f6e();
    if (iVar2 == 0) {
      FUN_08003f3e();
      uVar3 = 0;
    }
    else {
      for (uVar4 = 0; uVar4 < 6; uVar4 = uVar4 + 1 & 0xff) {
        uVar1 = FUN_08003e60();
        *(undefined1 *)(param_1 + uVar4) = uVar1;
        if (uVar4 + 1 < 6) {
          FUN_08003de8();
        }
        else {
          FUN_08003e30();
        }
      }
      FUN_08003f3e();
      uVar3 = 1;
    }
  }
  return uVar3;
}



/* ==== 080040f6 FUN_080040f6 ==== */

short FUN_080040f6(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = FUN_08003f0c();
  if (iVar2 == 0) {
    FUN_08003f3e();
    sVar1 = 0;
  }
  else {
    FUN_08003eae(0x71);
    iVar2 = FUN_08003f6e();
    if (iVar2 == 0) {
      FUN_08003f3e();
      sVar1 = 0;
    }
    else {
      sVar1 = FUN_08003e60();
      FUN_08003e30();
      FUN_08003f3e();
      sVar1 = sVar1 * 0x100 + 1;
    }
  }
  return sVar1;
}



/* ==== 08004134 FUN_08004134 ==== */

undefined4 FUN_08004134(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08003f0c();
  if (iVar1 == 0) {
    FUN_08003f3e();
    uVar2 = 0;
  }
  else {
    FUN_08003eae(0x70);
    iVar1 = FUN_08003f6e();
    if (iVar1 == 0) {
      FUN_08003f3e();
      uVar2 = 0;
    }
    else {
      FUN_08003eae(0xba);
      FUN_08003f6e();
      FUN_08003f3e();
      uVar2 = 1;
    }
  }
  return uVar2;
}



/* ==== 0800416e FUN_0800416e ==== */

undefined4 FUN_0800416e(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08003f0c();
  if (iVar1 == 0) {
    FUN_08003f3e();
    uVar2 = 0;
  }
  else {
    FUN_08003eae(0x70);
    iVar1 = FUN_08003f6e();
    if (iVar1 == 0) {
      FUN_08003f3e();
      uVar2 = 0;
    }
    else {
      FUN_08003eae(0xac);
      iVar1 = FUN_08003f6e();
      if (iVar1 == 0) {
        FUN_08003f3e();
        uVar2 = 0;
      }
      else {
        FUN_08003eae(0x33);
        iVar1 = FUN_08003f6e();
        if (iVar1 == 0) {
          FUN_08003f3e();
          uVar2 = 0;
        }
        else {
          FUN_08003eae(0);
          iVar1 = FUN_08003f6e();
          if (iVar1 == 0) {
            FUN_08003f3e();
            uVar2 = 0;
          }
          else {
            FUN_08003f3e();
            uVar2 = 1;
          }
        }
      }
    }
  }
  return uVar2;
}



/* ==== 080041e0 FUN_080041e0 ==== */

void FUN_080041e0(void)

{
  FUN_08003ff6();
  return;
}



/* ==== 080041e8 FUN_080041e8 ==== */

void FUN_080041e8(void)

{
  uint uVar1;
  
  if (DAT_20000568 == '\0') {
    FUN_08004134();
    DAT_20000568 = '\x01';
  }
  else if (DAT_20000568 == '\x01') {
    uVar1 = FUN_080040f6();
    if ((uVar1 & 1) != 0) {
      if ((uVar1 & 0x800) == 0) {
        FUN_08004030();
      }
      else {
        FUN_0800416e();
        DAT_20000568 = '\x03';
      }
    }
  }
  else if (DAT_20000568 == '\x02') {
    FUN_0800416e();
    DAT_20000568 = '\x03';
  }
  else if (DAT_20000568 == '\x03') {
    FUN_080040a2(&DAT_2000056a);
    FUN_0800d0a0();
    DAT_20000568 = '\0';
  }
  return;
}



/* ==== 08004264 FUN_08004264 ==== */

void FUN_08004264(void)

{
  FUN_08003fb2();
  return;
}



/* ==== 0800426c FUN_0800426c ==== */

void FUN_0800426c(void)

{
  FUN_08003ff6();
  return;
}



/* ==== 08004274 FUN_08004274 ==== */

void FUN_08004274(void)

{
  FUN_08007f98(3,0xb);
  FUN_08007f98(3,10);
  FUN_080042a4();
  FUN_08008194(3,0xb);
  FUN_080042a4();
  FUN_08007f98(3,0xb);
  FUN_080042a4();
  return;
}



/* ==== 080042a4 FUN_080042a4 ==== */

void FUN_080042a4(void)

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



/* ==== 080042bc FUN_080042bc ==== */

void FUN_080042bc(void)

{
  FUN_08007f98(3,0xb);
  FUN_08008194(3,10);
  FUN_080042a4();
  FUN_08008194(3,0xb);
  FUN_080042a4();
  FUN_08007f98(3,0xb);
  FUN_080042a4();
  return;
}



/* ==== 080042ec FUN_080042ec ==== */

void FUN_080042ec(void)

{
  FUN_0800ff94();
  return;
}



/* ==== 080042f4 FUN_080042f4 ==== */

void FUN_080042f4(void)

{
  FUN_0800ff94();
  return;
}



/* ==== 080042fc FUN_080042fc ==== */

undefined4 FUN_080042fc(void)

{
  return 0;
}



/* ==== 08004304 FUN_08004304 ==== */

uint FUN_08004304(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_08008194(3,10);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007f98(3,0xb);
    FUN_080042a4();
    FUN_08008194(3,0xb);
    FUN_080042a4();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_08007fac(3,10);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08007f98(3,0xb);
  return unaff_r4;
}



/* ==== 08004352 FUN_08004352 ==== */

void FUN_08004352(uint param_1)

{
  byte bVar1;
  
  FUN_08007f98(3,0xb);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007f98(3,10);
    }
    else {
      FUN_08008194(3,10);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_080042a4();
    FUN_08008194(3,0xb);
    FUN_080042a4();
    FUN_08007f98(3,0xb);
    FUN_080042a4();
  }
  FUN_08007f98(3,0xb);
  return;
}



/* ==== 080043b0 FUN_080043b0 ==== */

undefined4 FUN_080043b0(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_08008194(3,10);
  FUN_08008194(3,0xb);
  FUN_080042a4();
  iVar1 = FUN_08007fac(3,10);
  uVar2 = 0;
  if (iVar1 != 0) {
    FUN_08007f98(3,10);
    FUN_080042a4();
    iVar1 = FUN_08007fac(3,10);
    if (iVar1 == 0) {
      FUN_08007f98(3,10);
      FUN_080042a4();
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* ==== 08004400 FUN_08004400 ==== */

void FUN_08004400(void)

{
  FUN_08007f98(3,0xb);
  FUN_08007f98(3,10);
  FUN_080042a4();
  FUN_08008194(3,0xb);
  FUN_080042a4();
  FUN_08008194(3,10);
  FUN_080042a4();
  return;
}



/* ==== 08004430 FUN_08004430 ==== */

undefined4 FUN_08004430(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_08008194(3,10);
  FUN_080042a4();
  FUN_08008194(3,0xb);
  FUN_080042a4();
  do {
    iVar1 = FUN_08007fac(3,10);
    if (iVar1 == 0) {
      FUN_08007f98(3,0xb);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_08004400();
  return 0;
}



/* ==== 08004474 FUN_08004474 ==== */

void FUN_08004474(void)

{
  FUN_08007fc4(3,0xb,5);
  FUN_08008194(3,0xb);
  FUN_08007fc4(3,10,5);
  FUN_08008194(3,10);
  return;
}



/* ==== 0800449c FUN_0800449c ==== */

void FUN_0800449c(void)

{
  FUN_08007fc4(3,0xb,5);
  FUN_08007fc4(3,10,5);
  return;
}



/* ==== 080044b4 FUN_080044b4 ==== */

undefined4 FUN_080044b4(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_080043b0();
  if (iVar1 == 0) {
    FUN_08004400();
    uVar2 = 0;
  }
  else {
    FUN_08004352(100);
    iVar1 = FUN_08004430();
    if (iVar1 == 0) {
      FUN_08004400();
      uVar2 = 0;
    }
    else {
      FUN_08004352(param_1);
      iVar1 = FUN_08004430();
      if (iVar1 == 0) {
        FUN_08004400();
        uVar2 = 0;
      }
      else {
        FUN_08004352(param_2);
        iVar1 = FUN_08004430();
        if (iVar1 == 0) {
          FUN_08004400();
          uVar2 = 0;
        }
        else {
          FUN_08004400();
          uVar2 = 1;
        }
      }
    }
  }
  return uVar2;
}



/* ==== 08004514 FUN_08004514 ==== */

undefined4 FUN_08004514(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_080043b0();
  if (iVar2 == 0) {
    FUN_08004400();
    uVar3 = 0;
  }
  else {
    FUN_08004352(0x65);
    iVar2 = FUN_08004430();
    if (iVar2 == 0) {
      FUN_08004400();
      uVar3 = 0;
    }
    else {
      for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1 & 0xff) {
        uVar1 = FUN_08004304();
        *(undefined1 *)(param_1 + uVar4) = uVar1;
        if (uVar4 + 1 < 8) {
          FUN_08004274();
        }
        else {
          FUN_080042bc();
        }
      }
      FUN_08004400();
      uVar3 = 1;
    }
  }
  return uVar3;
}



/* ==== 08004568 FUN_08004568 ==== */

undefined4 FUN_08004568(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = FUN_080043b0();
  if (iVar1 == 0) {
    FUN_08004400();
    uVar2 = 0;
  }
  else {
    FUN_08004352(100);
    iVar1 = FUN_08004430();
    if (iVar1 == 0) {
      FUN_08004400();
      uVar2 = 0;
    }
    else {
      FUN_08004352(0);
      iVar1 = FUN_08004430();
      if (iVar1 == 0) {
        FUN_08004400();
        uVar2 = 0;
      }
      else {
        for (uVar3 = 0; uVar3 < 7; uVar3 = uVar3 + 1 & 0xff) {
          FUN_08004352(*(undefined1 *)(param_1 + uVar3));
          iVar1 = FUN_08004430();
          if (iVar1 == 0) {
            FUN_08004400();
            return 0;
          }
        }
        FUN_08004400();
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}



/* ==== 080045d4 FUN_080045d4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080045d4(void)

{
  short sVar1;
  short sVar2;
  byte bVar3;
  undefined2 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  
  DAT_20001862 = 1;
  iVar5 = FUN_080033a2(&DAT_2000187a);
  FUN_080033c4(iVar5 + 1,&DAT_2000187a);
  uVar6 = FUN_080033a2(&DAT_2000187a);
  if ((uVar6 & 3) == 0) {
    iVar5 = FUN_080033a2(&DAT_20002234);
    FUN_080033c4(iVar5 + 1,&DAT_20002234);
  }
  if (DAT_20001886 != '\0') {
    DAT_20001886 = DAT_20001886 + -1;
  }
                    /* WARNING: Switch is manually overridden */
  switch(DAT_2000188c) {
  case 0:
    FUN_08008194(2,6);
  case 1:
    iVar5 = FUN_0800e2ac();
    if (iVar5 == 0) {
      FUN_0800e288(1);
      DAT_2000188a = '\x01';
    }
    else {
      iVar5 = FUN_080033a2(&DAT_2000221c);
      if (iVar5 != 0x20220430) {
        FUN_0800e288(0);
        DAT_2000188a = '\x01';
      }
    }
    if (CONCAT11(DAT_20001889,DAT_20001888) == 0) {
      FUN_08009b94(DAT_20002030,(uint)DAT_20002032 * 0x19,0x28,5000,CONCAT11(DAT_20002117,DAT_20002116),(uint)DAT_2000202e * 0x19);
    }
    else {
      FUN_08009b94(5,500,0x14,1000,CONCAT11(DAT_20002117,DAT_20002116),900);
    }
    FUN_0800a1cc((uint)CONCAT11(DAT_20002091,DAT_20002090) * 10,(uint)CONCAT11(DAT_20002093,DAT_20002092) * 10);
    DAT_200020c9 = 0;
    iVar5 = FUN_0800ea90();
    if (iVar5 == 0) {
      FUN_0800ea6c();
      DAT_2000188b = '\x01';
    }
    if (DAT_2000188d != '\0') {
      DAT_2000188d = '\0';
      iVar5 = FUN_080033a2(&DAT_2000222c);
      FUN_080033c4(iVar5 + 1,&DAT_2000222c);
      DAT_2000188b = '\x01';
    }
    FUN_080033a2(&DAT_2000223c);
    FUN_0800fa5c();
    iVar5 = FUN_080033a2(&DAT_20002230);
    uVar4 = FUN_0800fb04(_DAT_200017f2,iVar5 + (uint)CONCAT11(DAT_2000188f,DAT_2000188e));
    DAT_200017ee = (undefined1)uVar4;
    DAT_200017ef = (undefined1)((ushort)uVar4 >> 8);
    if (DAT_20001c1a != '\0') {
      DAT_20001819 = (DAT_20001819 & 0xf7) + 8;
    }
    DAT_2000188c = 2;
  case 9:
    break;
  case 2:
    uVar6 = FUN_080033a2(&DAT_2000187a);
    if (0x14 < uVar6) {
      if (DAT_20001864 == '\0') {
        FUN_0800d134(1);
      }
      else {
        FUN_0800d134(0x30);
      }
      DAT_2000188c = 3;
    }
  case 3:
    uVar6 = FUN_080033a2(&DAT_2000187a);
    if (10 < uVar6) {
      FUN_080116fc();
    }
    FUN_0800c8d8();
    iVar5 = FUN_0800c3bc();
    if ((iVar5 == 4) || (iVar5 == 5)) {
      FUN_080085f8();
      DAT_20000540 = '\x01';
      DAT_2000188c = (undefined1)iVar5;
    }
    break;
  case 4:
    if (DAT_20000540 == '\0') {
      DAT_2000188c = 3;
    }
    break;
  case 5:
    if (DAT_20000540 == '\0') {
      DAT_2000188c = 3;
    }
    break;
  case 6:
    break;
  case 7:
    break;
  case 8:
  }
  uVar6 = FUN_08007fac(0,3);
  DAT_20001836 = ~(byte)(uVar6 >> 3) & 1;
  uVar6 = FUN_08007fac(2,5);
  DAT_20001834 = (undefined1)((uVar6 & 0x20) >> 5);
  uVar6 = FUN_08007fac(2,10);
  DAT_20001835 = ~(byte)(uVar6 >> 10) & 1;
  uVar6 = FUN_08007fac(2,7);
  sVar2 = CONCAT11(DAT_2000184c,DAT_2000184b);
  sVar1 = CONCAT11(DAT_20001833,DAT_20001832);
  bVar3 = ~(byte)(uVar6 >> 7);
  DAT_20001837 = bVar3 & 1;
  DAT_20001817 = bVar3 << 7 | DAT_20001817 & 0x7f;
  if (0 < (int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832)) {
    sVar1 = ((ushort)(((uint)DAT_20001833 << 0x18) >> 0x10) | (ushort)DAT_20001832) - 1;
    DAT_20001866 = 1;
  }
  DAT_20001833 = (byte)((ushort)sVar1 >> 8);
  DAT_20001832 = (byte)sVar1;
  if (0 < (int)((int)((uint)DAT_2000184c << 0x18) >> 0x10 | (uint)DAT_2000184b)) {
    sVar2 = ((ushort)(((uint)DAT_2000184c << 0x18) >> 0x10) | (ushort)DAT_2000184b) - 1;
  }
  DAT_2000184c = (byte)((ushort)sVar2 >> 8);
  DAT_2000184b = (byte)sVar2;
  if ('\0' < DAT_20001846) {
    DAT_20001846 = DAT_20001846 + -1;
  }
  iVar5 = FUN_0800344e(DAT_200005d0,10);
  if (iVar5 < (int)(uint)CONCAT11(DAT_2000209b,DAT_2000209a)) {
    sVar1 = ((ushort)(((uint)DAT_2000184e << 0x18) >> 0x10) | (ushort)DAT_2000184d) + 1;
  }
  else {
    sVar1 = 0;
  }
  DAT_2000184e = (byte)((ushort)sVar1 >> 8);
  DAT_2000184d = (byte)sVar1;
  uVar6 = FUN_0800343a(DAT_200005d4,0x14);
  uVar7 = FUN_0800344e((uint)CONCAT11(DAT_2000209b,DAT_2000209a) << 2,5);
  if (uVar6 < uVar7) {
    sVar1 = ((ushort)(((uint)DAT_20001850 << 0x18) >> 0x10) | (ushort)DAT_2000184f) + 1;
  }
  else {
    sVar1 = 0;
  }
  DAT_20001850 = (byte)((ushort)sVar1 >> 8);
  DAT_2000184f = (byte)sVar1;
  if (DAT_2000188a != '\0') {
    FUN_0800e314();
    sVar1 = CONCAT11(DAT_20001850,DAT_2000184f);
    DAT_2000188a = '\0';
  }
  DAT_20001850 = (byte)((ushort)sVar1 >> 8);
  DAT_2000184f = (byte)sVar1;
  if (DAT_2000188b != '\0') {
    FUN_0800eac0();
    sVar1 = CONCAT11(DAT_20001850,DAT_2000184f);
    DAT_2000188b = '\0';
  }
  DAT_20001850 = (byte)((ushort)sVar1 >> 8);
  DAT_2000184f = (byte)sVar1;
  return;
}



/* ==== 08004a3c FUN_08004a3c ==== */

void FUN_08004a3c(void)

{
  undefined2 uVar1;
  int iVar2;
  
  DAT_20001886 = 0;
  DAT_2000183a = 1;
  DAT_2000183c = 0;
  DAT_2000183d = 0;
  DAT_20001840 = 0x30;
  DAT_20001841 = 0x30;
  FUN_08008420();
  FUN_0800846c();
  uVar1 = FUN_08008548(DAT_20001896,DAT_20001898);
  DAT_200017f2 = (undefined1)uVar1;
  DAT_200017f3 = (undefined1)((ushort)uVar1 >> 8);
  DAT_20001832 = 0;
  DAT_20001833 = 0;
  DAT_2000184a = 0;
  DAT_20001851 = 0;
  DAT_20001852 = 0;
  DAT_2000184b = 0;
  DAT_2000184c = 0;
  FUN_080033c4(0,&DAT_2000187a);
  FUN_08010aa8();
  DAT_20001864 = 0;
  DAT_2000188c = 0;
  iVar2 = FUN_0800ddf8();
  if (iVar2 != 0) {
    DAT_20001865 = 1;
    FUN_0800de20();
  }
  DAT_20001888 = 0;
  DAT_20001889 = 0;
  DAT_2000188d = 1;
  FUN_0800cdf0();
  return;
}



/* ==== 08004ad4 FUN_08004ad4 ==== */

void FUN_08004ad4(void)

{
  undefined2 uVar1;
  
  DAT_20001886 = 0;
  DAT_2000183a = 1;
  DAT_2000183c = 0;
  DAT_2000183d = 0;
  DAT_20001840 = 0x30;
  DAT_20001841 = 0x30;
  FUN_0800846c();
  uVar1 = FUN_08008548(DAT_20001896,DAT_20001898);
  DAT_200017f2 = (undefined1)uVar1;
  DAT_200017f3 = (undefined1)((ushort)uVar1 >> 8);
  DAT_20001832 = 0;
  DAT_20001833 = 0;
  DAT_2000184a = 0;
  DAT_20001851 = 0;
  DAT_20001852 = 0;
  DAT_2000184b = 0;
  DAT_2000184c = 0;
  FUN_080033c4(0,&DAT_2000187a);
  DAT_2000184d = 0;
  DAT_2000184e = 0;
  FUN_08010ad4();
  DAT_20001864 = 1;
  DAT_2000188c = 0;
  return;
}



/* ==== 08004b50 FUN_08004b50 ==== */

undefined8 FUN_08004b50(int param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  if ((int)param_2 < 2) {
    uVar1 = 0;
  }
  else {
    DAT_20002994 = 0xa5;
    for (uVar2 = 0; (int)uVar2 < (int)param_2; uVar2 = uVar2 + 1 & 0xffff) {
      (&DAT_20002995)[uVar2] = *(undefined1 *)(param_1 + uVar2);
    }
    param_2 = param_2 + 1 & 0xffff;
    DAT_20000698 = DAT_20000698 + 1;
    FUN_08004d54(0xb,9,0,0,param_2,&DAT_20002994,&DAT_40041110);
    uVar1 = FUN_08004e68(0xb);
  }
  return CONCAT44(param_2,uVar1);
}



/* ==== 08004c68 FUN_08004c68 ==== */

undefined4 FUN_08004c68(void)

{
  byte bVar1;
  undefined4 uVar2;
  uint uVar3;
  
  bVar1 = DAT_40021c20;
  uVar3 = DAT_080000c2 & 0xf8 | (uint)bVar1;
  uVar2 = 1000000;
  if (uVar3 == 0xea) {
    uVar2 = 8000000;
  }
  else if (uVar3 < 0xeb) {
                    /* WARNING: Switch is manually overridden */
    uVar2 = 1000000;
    switch((uint)(&switchD_08004c86::switchdataD_08004baa)[uVar3] * 2) {
    case 0x2c:
      uVar2 = 32000000;
      break;
    case 0x30:
      uVar2 = 24000000;
      break;
    case 0x34:
      uVar2 = 16000000;
      break;
    case 0x38:
      uVar2 = 12000000;
      break;
    case 0x40:
      uVar2 = 6000000;
      break;
    case 0x48:
      uVar2 = 3000000;
    }
  }
  else if (uVar3 == 0xed) {
    uVar2 = 1000000;
  }
  else if (uVar3 < 0xee) {
    if (uVar3 == 0xeb) {
      uVar2 = 4000000;
    }
    else if (uVar3 == 0xec) {
      uVar2 = 2000000;
    }
  }
  else if (uVar3 == 0xf0) {
    uVar2 = 48000000;
  }
  else if (uVar3 == 0xf8) {
    uVar2 = 64000000;
  }
  return uVar2;
}



/* ==== 08004d1c caseD_17 ==== */

void switchD_08004c86::caseD_17(void)

{
  FUN_0800ff88();
  FUN_08007fc4(2,3);
  FUN_08007fc4(2,4,3);
  FUN_08007fc4(1,0,5);
  FUN_08007f98(1,0);
  FUN_08007fc4(7,2,3);
  return;
}



/* ==== 08004d54 FUN_08004d54 ==== */

void FUN_08004d54(int param_1,int param_2,ushort param_3,short param_4,undefined2 param_5,uint param_6,uint param_7)

{
  byte bVar1;
  short sVar2;
  uint uVar3;
  bool bVar4;
  bool bVar5;
  
  bVar4 = (param_6 & 0xf0000000) != 0x40000000;
  bVar5 = (param_7 & 0xf0000000) != 0x40000000;
  if (bVar4 || !bVar5) {
    if (bVar5 || !bVar4) {
      sVar2 = 0;
    }
    else {
      sVar2 = 1;
    }
  }
  else {
    sVar2 = 0;
  }
  *(char *)(param_1 + 0x20000000) = (char)param_2;
  *(ushort *)(&DAT_20000040 + param_2 * 0x10) = param_4 * 0x40 + 0x20U | (ushort)bVar5 << 3 | (ushort)bVar4 << 2 | sVar2 << 1 | param_3;
  *(undefined2 *)(&DAT_20000042 + param_2 * 0x10) = 1;
  *(undefined2 *)(&DAT_20000044 + param_2 * 0x10) = param_5;
  *(undefined2 *)(&DAT_20000046 + param_2 * 0x10) = param_5;
  *(uint *)(&DAT_20000048 + param_2 * 0x10) = param_6;
  *(uint *)(&DAT_2000004c + param_2 * 0x10) = param_7;
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 | 8;
  DAT_40005008 = 0x20000000;
  uVar3 = param_1 >> 0x1f;
  (&DAT_40005000)[(int)((uVar3 >> 0x1d) + param_1) >> 3] =
       (&DAT_40005000)[(int)((uVar3 >> 0x1d) + param_1) >> 3] | (byte)(1 << (param_1 + ((int)((uVar3 >> 0x1d) + param_1) >> 3) * -8 & 0xffU));
  return;
}



/* ==== 08004e68 FUN_08004e68 ==== */

void FUN_08004e68(int param_1)

{
  DAT_4000500c = 0xf1;
  (&DAT_40005010)[(int)(((uint)(param_1 >> 0x1f) >> 0x1d) + param_1) >> 3] =
       (char)(1 << (param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1d) + param_1) >> 3) * -8 & 0xffU));
  DAT_4000500c = 0;
  return;
}



/* ==== 08004ea0 FUN_08004ea0 ==== */

void FUN_08004ea0(undefined4 param_1)

{
  undefined1 uVar1;
  undefined1 extraout_var;
  undefined1 extraout_var_02;
  undefined1 extraout_var_00;
  undefined1 extraout_var_01;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  DAT_20001aa4 = 0;
  DAT_20001aa5 = 0;
  DAT_20001aa6 = 0x14;
  uVar3 = 3;
  for (uVar4 = 0; uVar4 < 0x14; uVar4 = uVar4 + 1 & 0xff) {
    FUN_0800343a((&DAT_20002644)[uVar4],10);
    (&DAT_20001aa4)[uVar3] = extraout_var;
    uVar1 = FUN_0800343a((&DAT_20002644)[uVar4],10);
    (&DAT_20001aa5)[uVar3] = uVar1;
    uVar3 = uVar3 + 2 & 0xffff;
  }
  (&DAT_20001aa4)[uVar3] = 8;
  uVar3 = uVar3 + 1;
  for (uVar4 = 0; uVar3 = uVar3 & 0xffff, uVar4 < 8; uVar4 = uVar4 + 1 & 0xff) {
    (&DAT_20001aa4)[uVar3] = (char)((ushort)*(undefined2 *)(&DAT_200017d3 + uVar4 * 2) >> 8);
    (&DAT_20001aa5)[uVar3] = (&DAT_200017d3)[uVar4 * 2];
    uVar3 = uVar3 + 2;
  }
  (&DAT_20001aa4)[uVar3] = DAT_200017e8;
  (&DAT_20001aa5)[uVar3] = DAT_200017e7;
  uVar3 = uVar3 + 2 & 0xffff;
  (&DAT_20001aa4)[uVar3] = DAT_200017ea;
  (&DAT_20001aa5)[uVar3] = DAT_200017e9;
  uVar3 = uVar3 + 2 & 0xffff;
  FUN_0800344e(CONCAT11(DAT_200017ec,DAT_200017eb),10);
  (&DAT_20001aa4)[uVar3] = extraout_var_00;
  uVar1 = FUN_0800344e(CONCAT11(DAT_200017ec,DAT_200017eb),10);
  (&DAT_20001aa5)[uVar3] = uVar1;
  uVar3 = uVar3 + 2 & 0xffff;
  (&DAT_20001aa4)[uVar3] = 0;
  uVar3 = uVar3 + 1 & 0xffff;
  FUN_0800344e(CONCAT11(DAT_200017ef,DAT_200017ee),10);
  (&DAT_20001aa4)[uVar3] = extraout_var_01;
  uVar1 = FUN_0800344e(CONCAT11(DAT_200017ef,DAT_200017ee),10);
  (&DAT_20001aa5)[uVar3] = uVar1;
  uVar4 = uVar3 + 2 & 0xffff;
  iVar2 = FUN_080033a2(&DAT_20002230);
  uVar3 = iVar2 + (uint)CONCAT11(DAT_2000188f,DAT_2000188e) & 0xffff;
  DAT_200017f0 = (undefined1)uVar3;
  DAT_200017f1 = (undefined1)(uVar3 >> 8);
  (&DAT_20001aa4)[uVar4] = DAT_200017f1;
  (&DAT_20001aa5)[uVar4] = DAT_200017f0;
  uVar3 = uVar4 + 2 & 0xffff;
  FUN_0800344e(CONCAT11(DAT_200017f3,DAT_200017f2),10);
  (&DAT_20001aa4)[uVar3] = extraout_var_02;
  uVar1 = FUN_0800344e(CONCAT11(DAT_200017f3,DAT_200017f2),10);
  (&DAT_20001aa5)[uVar3] = uVar1;
  uVar3 = uVar3 + 2 & 0xffff;
  (&DAT_20001aa4)[uVar3] = 0;
  uVar3 = uVar3 + 1 & 0xffff;
  (&DAT_20001aa4)[uVar3] = DAT_2000182a;
  (&DAT_20001aa5)[uVar3] = DAT_20001829;
  uVar3 = uVar3 + 2 & 0xffff;
  (&DAT_20001aa4)[uVar3] = 0;
  uVar3 = uVar3 + 1 & 0xffff;
  (&DAT_20001aa4)[uVar3] = 0;
  uVar3 = uVar3 + 1 & 0xffff;
  (&DAT_20001aa4)[uVar3] = DAT_2000182c;
  (&DAT_20001aa5)[uVar3] = DAT_2000182b;
  uVar3 = uVar3 + 2 & 0xffff;
  (&DAT_20001aa4)[uVar3] = 0;
  uVar3 = uVar3 + 1 & 0xffff;
  (&DAT_20001aa4)[uVar3] = 0;
  uVar3 = uVar3 + 1 & 0xffff;
  uVar1 = FUN_0800344e(CONCAT11(DAT_2000182e,DAT_2000182d),10);
  (&DAT_20001aa4)[uVar3] = uVar1;
  uVar3 = uVar3 + 1 & 0xffff;
  uVar1 = FUN_0800344e(CONCAT11(DAT_20001830,DAT_2000182f),10);
  (&DAT_20001aa4)[uVar3] = uVar1;
  FUN_0800645c(param_1,0x42,&DAT_20001aa4,uVar3 + 1 & 0xffff);
  return;
}



/* ==== 08005168 FUN_08005168 ==== */

void FUN_08005168(undefined4 param_1)

{
  uint uVar1;
  undefined1 local_20;
  undefined1 local_1f;
  undefined1 local_1e;
  undefined1 local_1d;
  undefined1 auStack_1c [16];
  
  local_20 = 0x55;
  local_1f = 0x49;
  local_1e = 0x44;
  local_1d = 0x3d;
  for (uVar1 = 0; uVar1 < 0x10; uVar1 = uVar1 + 1 & 0xff) {
    auStack_1c[uVar1] = *(undefined1 *)(uVar1 + 0x8500e4c);
  }
  FUN_0800645c(param_1,0xc1,&local_20,0x14);
  return;
}



/* ==== 080051ac FUN_080051ac ==== */

void FUN_080051ac(undefined4 param_1)

{
  undefined1 auStack_1c [20];
  
  FUN_08003150(auStack_1c,"KSS16+B-3062-3.18",0x14);
  FUN_0800645c(param_1,0xc1,auStack_1c,0x14);
  return;
}



/* ==== 080051d0 FUN_080051d0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080051d0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  undefined4 local_18;
  undefined4 local_14;
  
  DAT_20001aa4 = 0;
  DAT_20001aa5 = 0;
  DAT_20001aa6 = 0x14;
  uVar2 = 3;
  for (uVar1 = 0; uVar1 < 0x14; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_20001aa4)[uVar2] = (&DAT_200017f6)[uVar1];
    uVar2 = uVar2 + 1 & 0xffff;
  }
  (&DAT_20001aa4)[uVar2] = 8;
  for (uVar1 = 0; uVar2 = uVar2 + 1 & 0xffff, uVar1 < 8; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_20001aa4)[uVar2] = (&DAT_2000180a)[uVar1];
  }
  (&DAT_20001aa4)[uVar2] = DAT_20001812;
  uVar1 = uVar2 + 1 & 0xffff;
  (&DAT_20001aa4)[uVar1] = DAT_20001813;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_20001aa4)[uVar1] = DAT_20001814;
  for (uVar2 = 0; uVar1 = uVar1 + 1 & 0xffff, uVar2 < 5; uVar2 = uVar2 + 1 & 0xff) {
    (&DAT_20001aa4)[uVar1] = (&DAT_20001815)[uVar2];
  }
  local_18 = param_3;
  local_14 = param_4;
  FUN_0800b20c(&local_18);
  DAT_2000181d = (undefined1)((uint)local_18 >> 0x10);
  DAT_2000181e = (undefined1)((uint)local_18 >> 0x18);
  DAT_2000181f = (undefined1)local_14;
  DAT_20001820 = (undefined1)((uint)local_14 >> 8);
  _DAT_2000181b = (undefined2)local_18;
  (&DAT_20001aa4)[uVar1] = (char)((uint)local_18 >> 8);
  (&DAT_20001aa5)[uVar1] = DAT_2000181b;
  uVar1 = uVar1 + 2;
  for (uVar2 = 0; uVar1 = uVar1 & 0xffff, uVar2 < 2; uVar2 = uVar2 + 1 & 0xff) {
    (&DAT_20001aa4)[uVar1] = (&DAT_20001823)[uVar2];
    uVar1 = uVar1 + 1;
  }
  (&DAT_20001aa4)[uVar1] = 1;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_20001aa4)[uVar1] = 0x14;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_20001aa4)[uVar1] = 0;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_20001aa4)[uVar1] = DAT_2000181e;
  (&DAT_20001aa5)[uVar1] = DAT_2000181d;
  FUN_0800645c(param_1,0x44,&DAT_20001aa4,uVar1 + 2 & 0xffff);
  return;
}



/* ==== 0800532c FUN_0800532c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0800532c(int param_1,undefined1 *param_2,undefined1 *param_3)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  undefined4 uVar8;
  int iVar9;
  int iVar10;
  
  uVar6 = DAT_20002116;
  uVar5 = DAT_2000210b;
  uVar4 = DAT_2000210a;
  uVar3 = DAT_20002109;
  uVar2 = DAT_20002108;
  uVar1 = DAT_20002106;
  if (param_1 == 0xab) {
    DAT_20002114 = param_2[1];
    DAT_20002115 = *param_2;
    DAT_2000188a = 1;
    param_1 = 0;
    *param_3 = 0;
  }
  else if (param_1 < 0xac) {
    if (param_1 == 0xa6) {
      *param_3 = DAT_20002107;
      param_3[1] = uVar1;
      param_3[2] = uVar3;
      param_3[3] = uVar2;
      param_3[4] = uVar5;
      param_3[5] = uVar4;
      param_1 = 6;
    }
    else if (param_1 < 0xa7) {
      if (param_1 == 0x31) {
        uVar8 = FUN_080033a2(&DAT_20002238);
        FUN_080033c4(uVar8,&DAT_20002118);
        iVar9 = FUN_080033a2(&DAT_20002118);
        iVar10 = FUN_0800343a(DAT_200002fc,0x168);
        iVar9 = iVar9 + iVar10;
        *param_3 = DAT_20001831;
        param_3[1] = (char)((uint)iVar9 >> 0x18);
        param_3[2] = (char)((uint)iVar9 >> 0x10);
        param_3[3] = (char)((uint)iVar9 >> 8);
        param_3[4] = (char)iVar9;
        param_1 = 5;
      }
      else if (param_1 == 0x33) {
        FUN_080033c4(CONCAT13(param_2[4],CONCAT12(param_2[5],CONCAT11(param_2[6],param_2[7]))),&DAT_20002118);
        uVar8 = FUN_080033a2(&DAT_20002118);
        FUN_080033c4(uVar8,&DAT_20002238);
        DAT_200002fc = 0;
        DAT_2000188b = 1;
        param_1 = 0;
        *param_3 = 0;
      }
    }
    else if (param_1 == 0xa7) {
      DAT_20002106 = param_2[1];
      DAT_20002107 = *param_2;
      DAT_20002108 = param_2[3];
      DAT_20002109 = param_2[2];
      DAT_2000210a = param_2[5];
      DAT_2000210b = param_2[4];
      DAT_2000188a = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xa9) {
      DAT_2000210c = param_2[1];
      DAT_2000210d = *param_2;
      DAT_2000188a = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xaa) {
      DAT_20002112 = param_2[1];
      DAT_20002113 = *param_2;
      DAT_2000188a = 1;
      param_1 = 0;
      *param_3 = 0;
    }
  }
  else if (param_1 == 0xbd) {
    FUN_080033c4(CONCAT11(*param_2,param_2[1]),&DAT_20002230);
    uVar7 = FUN_080033a2(&DAT_20002230);
    DAT_20002104 = (undefined1)uVar7;
    DAT_20002105 = (undefined1)((ushort)uVar7 >> 8);
    iVar9 = FUN_080033a2(&DAT_20002230);
    uVar7 = FUN_0800fb04(_DAT_200017f2,iVar9 + (uint)CONCAT11(DAT_2000188f,DAT_2000188e));
    DAT_200017ee = (undefined1)uVar7;
    DAT_200017ef = (undefined1)((ushort)uVar7 >> 8);
    DAT_2000188b = 1;
    param_1 = 0;
    *param_3 = 0;
  }
  else if (param_1 < 0xbe) {
    if (param_1 == 0xac) {
      DAT_20002110 = param_2[1];
      DAT_20002111 = *param_2;
      DAT_2000188a = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xad) {
      DAT_2000210e = param_2[1];
      DAT_2000210f = *param_2;
      DAT_2000188a = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xb4) {
      DAT_2000188a = 1;
      param_1 = 0;
      *param_3 = 0;
    }
  }
  else if (param_1 == 0xc4) {
    DAT_20002116 = param_2[1];
    DAT_20002117 = *param_2;
    DAT_2000188a = 1;
    FUN_0800a12c(CONCAT11(DAT_20002117,DAT_20002116),(uint)DAT_2000202e * 0x19);
    param_1 = 0;
    *param_3 = 0;
  }
  else if (param_1 == 0xc5) {
    *param_3 = DAT_20002117;
    param_3[1] = uVar6;
    param_1 = 2;
  }
  return param_1;
}



/* ==== 08005604 FUN_08005604 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_08005604(undefined1 *param_1,byte *param_2,byte *param_3)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  char cVar7;
  int iVar8;
  undefined4 uVar9;
  uint uVar10;
  byte extraout_r1;
  byte extraout_r1_00;
  byte extraout_r1_01;
  byte *pbVar11;
  bool bVar12;
  
  bVar6 = DAT_200020cf;
  bVar5 = DAT_200020ce;
  bVar4 = DAT_200020cd;
  bVar3 = DAT_200020cc;
  bVar2 = DAT_200020cb;
  if (param_1 == (undefined1 *)0xb7) {
    DAT_200020c8 = *param_2;
    DAT_200020c9 = 0;
    DAT_2000188a = 1;
    param_1 = (undefined1 *)0x0;
    goto LAB_0800566e;
  }
  if ((int)param_1 < 0xb8) {
    if (param_1 == (undefined1 *)0xa1) {
      iVar8 = FUN_0800d410(CONCAT11(*param_2,param_2[1]) & 0xfff);
      if (iVar8 == 0) {
        param_1 = (undefined1 *)0x30;
      }
      else {
        FUN_0800d67c(param_3);
        param_1 = (undefined1 *)0x30;
      }
      goto LAB_0800566e;
    }
    if ((int)param_1 < 0xa2) {
      if (param_1 == (undefined1 *)0x32) {
        param_1 = (undefined1 *)(uint)*param_2;
        if (param_1 != (undefined1 *)0x30) {
          if (*param_2 == 0x31) {
            FUN_0800af10();
            FUN_08010aa8();
            param_1 = &DAT_2000183a;
            DAT_20001848 = 0;
          }
          else {
            param_1 = (undefined1 *)(uint)*param_2;
            if (param_1 == (undefined1 *)0x20) {
              param_1 = (undefined1 *)(uint)param_2[1];
            }
          }
        }
        goto LAB_0800566e;
      }
      if (param_1 == (undefined1 *)0x35) goto LAB_0800566e;
      if (param_1 == (undefined1 *)0x9e) {
        *param_3 = DAT_20002103;
        param_3[1] = DAT_20002102;
        param_1 = (undefined1 *)0x2;
        goto LAB_0800566e;
      }
      bVar12 = param_1 == (undefined1 *)0x9f;
    }
    else {
      if (param_1 == (undefined1 *)0xb1) {
        *param_3 = DAT_20000594;
        param_3[1] = DAT_20000593;
        param_3[2] = DAT_20000592;
        param_3[3] = DAT_20000590;
        param_3[4] = DAT_2000058f;
        param_3[5] = DAT_2000058e;
        param_1 = (undefined1 *)0x6;
        goto LAB_0800566e;
      }
      if (param_1 == (undefined1 *)0xb2) {
        pbVar11 = (byte *)(uint)param_2[4];
        FUN_0800c20c(*param_2,param_2[1],param_2[2],param_2[3],pbVar11,param_2[5],0);
        param_1 = (undefined1 *)0x0;
        param_2 = pbVar11;
        goto LAB_0800566e;
      }
      bVar12 = false;
      if (param_1 == (undefined1 *)0xb3) {
        FUN_0800d498();
        param_1 = (undefined1 *)0x0;
        goto LAB_0800566e;
      }
    }
    if (bVar12) {
      DAT_20002103 = *param_2;
      DAT_20002102 = param_2[1];
      DAT_2000188a = 1;
      param_1 = (undefined1 *)0x0;
      goto LAB_0800566e;
    }
override_jmp_08005642_case_5:
  }
  else {
                    /* WARNING: Switch is manually overridden */
    pbVar11 = param_1 + 0x800558e;
    param_1 = param_1 + -0xb8;
    switch((uint)*pbVar11 * 2) {
    case 0x50:
      *param_3 = DAT_200020c8;
      param_1 = (undefined1 *)0x1;
      break;
    case 0x62:
      DAT_200020ca = *param_2;
      DAT_200020cb = param_2[1];
      DAT_200020cc = param_2[2];
      DAT_200020cd = param_2[3];
      DAT_200020ce = param_2[4];
      DAT_200020cf = param_2[5];
      DAT_2000188a = 1;
      param_1 = (undefined1 *)0x0;
      break;
    case 0x88:
      param_2 = (byte *)(uint)DAT_200020cf;
      *param_3 = DAT_200020ca;
      param_3[1] = bVar2;
      param_3[2] = bVar3;
      param_3[3] = bVar4;
      param_3[4] = bVar5;
      param_3[5] = bVar6;
      param_1 = (undefined1 *)0x6;
      break;
    case 0xb4:
      DAT_200020d0 = *param_2;
      DAT_200020d1 = param_2[1];
      DAT_200020d2 = param_2[2];
      DAT_200020d3 = param_2[3];
      DAT_200020d4 = param_2[4];
      DAT_200020d5 = param_2[5];
      DAT_2000188a = 1;
      param_1 = (undefined1 *)0x0;
      break;
    case 0xe0:
      goto override_jmp_08005642_case_5;
    case 0xe6:
      param_2 = (byte *)(uint)DAT_200020cf;
      *param_3 = DAT_200020ca;
      param_3[1] = bVar2;
      param_3[2] = bVar3;
      param_3[3] = bVar4;
      param_3[4] = bVar5;
      param_3[5] = bVar6;
      param_1 = (undefined1 *)0x6;
      break;
    case 0x152:
      param_1 = (undefined1 *)(uint)*param_2;
      if (param_1 == (undefined1 *)0x1) {
        DAT_200020d7 = param_2[1];
        DAT_200020d6 = param_2[2];
        DAT_200020d8 = param_2[3];
        DAT_200020d9 = param_2[4];
        DAT_200020da = param_2[5];
        *param_3 = 1;
        param_3[1] = DAT_200020d7;
        param_3[2] = DAT_200020d6;
        param_3[3] = DAT_200020d8;
        param_3[4] = DAT_200020d9;
        param_3[5] = DAT_200020da;
        FUN_080033c4(DAT_200020da,&DAT_20002234);
        uVar10 = (uint)DAT_200020d9;
        iVar8 = FUN_080033a2(&DAT_20002234);
        FUN_080033c4(iVar8 + uVar10 * 0x3c,&DAT_20002234);
        uVar10 = (uint)DAT_200020d8;
        iVar8 = FUN_080033a2(&DAT_20002234);
        FUN_080033c4(iVar8 + uVar10 * 0xe10,&DAT_20002234);
        uVar1 = CONCAT11(DAT_200020d7,DAT_200020d6);
        iVar8 = FUN_080033a2(&DAT_20002234);
        FUN_080033c4(iVar8 + (uint)uVar1 * 0x15180,&DAT_20002234);
        DAT_2000188b = 1;
        param_1 = (undefined1 *)0x6;
      }
      break;
    case 0x1f8:
      pbVar11 = param_2;
      uVar9 = FUN_080033a2(&DAT_20002234);
      FUN_0800343a(uVar9,0x3c);
      DAT_200020da = extraout_r1;
      uVar9 = FUN_0800343a(uVar9,0x3c);
      FUN_0800343a(uVar9,0x3c);
      DAT_200020d9 = extraout_r1_00;
      uVar9 = FUN_0800343a(uVar9,0x3c);
      FUN_0800343a(uVar9,0x18);
      DAT_200020d8 = extraout_r1_01;
      uVar10 = FUN_0800343a(uVar9,0x18);
      DAT_200020d6 = (byte)(uVar10 & 0xffff);
      DAT_200020d7 = (byte)((uVar10 & 0xffff) >> 8);
      param_3[1] = DAT_200020d7;
      param_3[2] = DAT_200020d6;
      param_3[3] = DAT_200020d8;
      param_3[4] = DAT_200020d9;
      param_3[5] = DAT_200020da;
      param_3[6] = (byte)((ushort)_DAT_2000182b >> 8);
      param_3[7] = DAT_2000182b;
      param_3[8] = (byte)((ushort)_DAT_20001829 >> 8);
      param_3[9] = DAT_20001829;
      if (_DAT_20001873 < 0x961) {
        cVar7 = FUN_0800344e(_DAT_20001873,10);
        param_3[10] = cVar7 + 10;
      }
      else {
        param_3[10] = 0xfa;
      }
      param_1 = (undefined1 *)(uint)*param_2;
      param_2 = pbVar11;
      if (((param_1 == (undefined1 *)0x1) || (param_1 == (undefined1 *)0x2)) || (param_1 == (undefined1 *)0x3)) {
        *param_3 = 3;
        param_1 = (undefined1 *)0xb;
      }
    }
  }
LAB_0800566e:
  return CONCAT44(param_2,param_1);
}



/* ==== 08005a2c FUN_08005a2c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 * FUN_08005a2c(int param_1,byte *param_2,byte *param_3)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  byte bVar13;
  byte bVar14;
  byte bVar15;
  byte bVar16;
  byte bVar17;
  byte bVar18;
  byte bVar19;
  byte bVar20;
  byte bVar21;
  byte bVar22;
  byte bVar23;
  byte bVar24;
  byte bVar25;
  byte bVar26;
  byte bVar27;
  byte bVar28;
  byte bVar29;
  byte bVar30;
  byte bVar31;
  byte bVar32;
  byte bVar33;
  byte bVar34;
  byte bVar35;
  byte bVar36;
  byte bVar37;
  byte bVar38;
  byte bVar39;
  byte bVar40;
  byte bVar41;
  byte bVar42;
  byte bVar43;
  byte bVar44;
  byte bVar45;
  byte bVar46;
  byte bVar47;
  byte bVar48;
  byte bVar49;
  byte bVar50;
  byte bVar51;
  byte bVar52;
  byte bVar53;
  byte bVar54;
  byte bVar55;
  byte bVar56;
  byte bVar57;
  byte bVar58;
  byte bVar59;
  byte bVar60;
  byte bVar61;
  byte bVar62;
  byte bVar63;
  byte bVar64;
  byte bVar65;
  byte bVar66;
  byte bVar67;
  byte bVar68;
  byte bVar69;
  byte bVar70;
  byte bVar71;
  byte bVar72;
  byte bVar73;
  byte bVar74;
  byte bVar75;
  byte bVar76;
  byte bVar77;
  byte bVar78;
  byte bVar79;
  byte bVar80;
  byte bVar81;
  byte bVar82;
  byte bVar83;
  byte bVar84;
  byte bVar85;
  byte bVar86;
  byte bVar87;
  byte bVar88;
  byte bVar89;
  byte bVar90;
  bool bVar91;
  
  bVar90 = DAT_2000209d;
  bVar89 = DAT_2000209c;
  bVar88 = DAT_20002098;
  bVar87 = DAT_20002097;
  bVar86 = DAT_20002096;
  bVar85 = DAT_20002094;
  bVar84 = DAT_20002093;
  bVar83 = DAT_20002092;
  bVar82 = DAT_2000208e;
  bVar81 = DAT_2000208d;
  bVar80 = DAT_2000208c;
  bVar79 = DAT_2000208b;
  bVar78 = DAT_2000208a;
  bVar77 = DAT_20002089;
  bVar76 = DAT_20002088;
  bVar75 = DAT_20002084;
  bVar74 = DAT_20002083;
  bVar73 = DAT_20002082;
  bVar72 = DAT_20002081;
  bVar71 = DAT_20002080;
  bVar70 = DAT_2000207f;
  bVar69 = DAT_2000207e;
  bVar68 = DAT_2000207a;
  bVar67 = DAT_20002079;
  bVar66 = DAT_20002078;
  bVar65 = DAT_20002077;
  bVar64 = DAT_20002076;
  bVar63 = DAT_20002075;
  bVar62 = DAT_20002074;
  bVar61 = DAT_20002070;
  bVar60 = DAT_2000206f;
  bVar59 = DAT_2000206e;
  bVar58 = DAT_2000206d;
  bVar57 = DAT_2000206c;
  bVar56 = DAT_2000206b;
  bVar55 = DAT_2000206a;
  bVar54 = DAT_20002066;
  bVar53 = DAT_20002065;
  bVar52 = DAT_20002064;
  bVar51 = DAT_20002063;
  bVar50 = DAT_20002062;
  bVar49 = DAT_2000205e;
  bVar48 = DAT_2000205d;
  bVar47 = DAT_2000205c;
  bVar46 = DAT_2000205b;
  bVar45 = DAT_2000205a;
  bVar44 = DAT_20002057;
  bVar43 = DAT_20002056;
  bVar42 = DAT_20002055;
  bVar41 = DAT_20002054;
  bVar40 = DAT_20002053;
  bVar39 = DAT_20002052;
  bVar38 = DAT_20002051;
  bVar37 = DAT_20002050;
  bVar36 = DAT_2000204f;
  bVar35 = DAT_2000204e;
  bVar34 = DAT_2000204d;
  bVar33 = DAT_2000204c;
  bVar32 = DAT_20002049;
  bVar31 = DAT_20002048;
  bVar30 = DAT_20002047;
  bVar29 = DAT_20002046;
  bVar28 = DAT_20002045;
  bVar27 = DAT_20002044;
  bVar26 = DAT_20002043;
  bVar25 = DAT_20002042;
  bVar24 = DAT_20002041;
  bVar23 = DAT_20002040;
  bVar22 = DAT_2000203f;
  bVar21 = DAT_2000203e;
  bVar20 = DAT_2000203b;
  bVar19 = DAT_2000203a;
  bVar18 = DAT_20002039;
  bVar17 = DAT_20002038;
  bVar16 = DAT_20002037;
  bVar15 = DAT_20002036;
  bVar14 = DAT_20002032;
  bVar13 = DAT_20002030;
  bVar12 = DAT_2000202d;
  bVar11 = DAT_2000202c;
  bVar10 = DAT_2000202b;
  bVar9 = DAT_2000202a;
  bVar8 = DAT_20002029;
  bVar7 = DAT_20002028;
  bVar6 = DAT_20002027;
  bVar5 = DAT_20002026;
  bVar4 = DAT_20002025;
  bVar3 = DAT_20002024;
  bVar2 = DAT_20002023;
  bVar1 = DAT_20002022;
  if (param_1 == 0xd8) {
    DAT_2000188a = 1;
    DAT_20002060 = *param_2;
    DAT_20002062 = param_2[2];
    DAT_20002063 = param_2[1];
    DAT_20002064 = param_2[4];
    DAT_20002065 = param_2[3];
    DAT_20002066 = param_2[5];
    return (undefined1 *)0x0;
  }
  if (param_1 < 0xd9) {
    if (param_1 == 0xd0) {
      DAT_2000188a = 1;
      DAT_20002086 = *param_2;
      DAT_20002088 = param_2[2];
      DAT_20002089 = param_2[1];
      DAT_2000208a = param_2[4];
      DAT_2000208b = param_2[3];
      DAT_2000208c = param_2[6];
      DAT_2000208d = param_2[5];
      DAT_2000208e = param_2[7];
      return (undefined1 *)0x0;
    }
    if (param_1 < 0xd1) {
      if (param_1 == 0xae) {
        DAT_2000188a = 1;
        DAT_20002094 = param_2[1];
        DAT_20002095 = *param_2;
        DAT_20002096 = param_2[3];
        DAT_20002097 = param_2[2];
        DAT_20002098 = param_2[4];
        return (undefined1 *)0x0;
      }
      if (param_1 < 0xaf) {
        if (param_1 == 0xa0) {
          bVar1 = DAT_2000209a;
          *param_3 = DAT_2000209b;
          param_3[1] = bVar1;
          param_3[2] = bVar90;
          param_3[3] = bVar89;
          return &Reset;
        }
        if (param_1 == 0xa4) {
          FUN_0800e288(1);
          FUN_08009b94(DAT_20002030,(uint)DAT_20002032 * 0x19,0x28,5000,CONCAT11(DAT_20002117,DAT_20002116),(uint)DAT_2000202e * 0x19);
          FUN_0800a1cc((uint)_DAT_20002090 * 10,(uint)CONCAT11(DAT_20002093,DAT_20002092) * 10);
          DAT_2000188a = 1;
          FUN_0800ea6c();
          FUN_0800fa5c(0x1441c);
          DAT_2000188b = 1;
          return &DAT_20001874;
        }
        bVar91 = param_1 == 0xa8;
      }
      else {
        if (param_1 == 0xaf) {
          *param_3 = DAT_20002095;
          param_3[1] = bVar85;
          param_3[2] = bVar87;
          param_3[3] = bVar86;
          param_3[4] = bVar88;
          return (undefined1 *)0x5;
        }
        if (param_1 == 0xb5) {
          _DAT_20002090 = CONCAT11(*param_2,param_2[1]);
          DAT_20002092 = param_2[3];
          DAT_20002093 = param_2[2];
          FUN_0800a1cc((uint)_DAT_20002090 * 10,(uint)CONCAT11(DAT_20002093,DAT_20002092) * 10);
          DAT_2000188a = 1;
          return (undefined1 *)0x0;
        }
        bVar91 = false;
        if (param_1 == 0xb6) {
          bVar1 = DAT_20002090;
          *param_3 = DAT_20002091;
          param_3[1] = bVar1;
          param_3[2] = bVar84;
          param_3[3] = bVar83;
          return &Reset;
        }
      }
      if (bVar91) {
        _DAT_2000209a = CONCAT11(*param_2,param_2[1]);
        if (0xed8 < _DAT_2000209a) {
          _DAT_2000209a = 0xed8;
        }
        DAT_2000188a = 1;
        DAT_2000209c = param_2[3];
        DAT_2000209d = param_2[2];
        return (undefined1 *)0x0;
      }
    }
    else {
      switch(param_1) {
      case 0xd1:
        *param_3 = DAT_20002086;
        param_3[1] = bVar77;
        param_3[2] = bVar76;
        param_3[3] = bVar79;
        param_3[4] = bVar78;
        param_3[5] = bVar81;
        param_3[6] = bVar80;
        param_3[7] = bVar82;
        return (undefined1 *)0x8;
      case 0xd2:
        DAT_2000188a = 1;
        DAT_2000207c = *param_2;
        DAT_2000207e = param_2[2];
        DAT_2000207f = param_2[1];
        DAT_20002080 = param_2[4];
        DAT_20002081 = param_2[3];
        DAT_20002082 = param_2[6];
        DAT_20002083 = param_2[5];
        DAT_20002084 = param_2[7];
        return (undefined1 *)0x0;
      case 0xd3:
        *param_3 = DAT_2000207c;
        param_3[1] = bVar70;
        param_3[2] = bVar69;
        param_3[3] = bVar72;
        param_3[4] = bVar71;
        param_3[5] = bVar74;
        param_3[6] = bVar73;
        param_3[7] = bVar75;
        return (undefined1 *)0x8;
      case 0xd4:
        DAT_2000188a = 1;
        DAT_20002072 = *param_2;
        DAT_20002074 = param_2[2];
        DAT_20002075 = param_2[1];
        DAT_20002076 = param_2[4];
        DAT_20002077 = param_2[3];
        DAT_20002078 = param_2[6];
        DAT_20002079 = param_2[5];
        DAT_2000207a = param_2[7];
        return (undefined1 *)0x0;
      case 0xd5:
        *param_3 = DAT_20002072;
        param_3[1] = bVar63;
        param_3[2] = bVar62;
        param_3[3] = bVar65;
        param_3[4] = bVar64;
        param_3[5] = bVar67;
        param_3[6] = bVar66;
        param_3[7] = bVar68;
        return (undefined1 *)0x8;
      case 0xd6:
        DAT_2000188a = 1;
        DAT_20002068 = *param_2;
        DAT_2000206a = param_2[2];
        DAT_2000206b = param_2[1];
        DAT_2000206c = param_2[4];
        DAT_2000206d = param_2[3];
        DAT_2000206e = param_2[6];
        DAT_2000206f = param_2[5];
        DAT_20002070 = param_2[7];
        return (undefined1 *)0x0;
      case 0xd7:
        *param_3 = DAT_20002068;
        param_3[1] = bVar56;
        param_3[2] = bVar55;
        param_3[3] = bVar58;
        param_3[4] = bVar57;
        param_3[5] = bVar60;
        param_3[6] = bVar59;
        param_3[7] = bVar61;
        return (undefined1 *)0x8;
      }
    }
  }
  else {
                    /* WARNING: Switch is manually overridden */
    switch((uint)*(byte *)(param_1 + 0x80059b1) * 2) {
    case 0x12:
      DAT_2000188a = 1;
      DAT_20002020 = *param_2;
      DAT_20002022 = param_2[2];
      DAT_20002023 = param_2[1];
      DAT_20002024 = param_2[4];
      DAT_20002025 = param_2[3];
      DAT_20002026 = param_2[6];
      DAT_20002027 = param_2[5];
      DAT_20002028 = param_2[8];
      DAT_20002029 = param_2[7];
      DAT_2000202a = param_2[10];
      DAT_2000202b = param_2[9];
      DAT_2000202c = param_2[0xc];
      DAT_2000202d = param_2[0xb];
      return (undefined1 *)0x0;
    case 0x84:
      *param_3 = DAT_20002020;
      param_3[1] = bVar2;
      param_3[2] = bVar1;
      param_3[3] = bVar4;
      param_3[4] = bVar3;
      param_3[5] = bVar6;
      param_3[6] = bVar5;
      param_3[7] = bVar8;
      param_3[8] = bVar7;
      param_3[9] = bVar10;
      param_3[10] = bVar9;
      param_3[0xb] = bVar12;
      param_3[0xc] = bVar11;
      return (undefined1 *)0xd;
    case 0x118:
      DAT_2000202e = *param_2;
      DAT_2000188a = 1;
      FUN_0800a12c(CONCAT11(DAT_20002117,DAT_20002116),(uint)DAT_2000202e * 0x19);
      return (undefined1 *)0x0;
    case 0x144:
      *param_3 = DAT_2000202e;
      return (undefined1 *)0x1;
    case 0x14e:
      DAT_20002030 = param_2[1];
      DAT_20002031 = *param_2;
      DAT_20002032 = param_2[2];
      DAT_2000188a = 1;
      FUN_0800a0a0(DAT_20002030,(uint)DAT_20002032 * 0x19,0x28,5000);
      return (undefined1 *)0x0;
    case 0x18c:
      *param_3 = DAT_20002031;
      param_3[1] = bVar13;
      param_3[2] = bVar14;
      return (undefined1 *)0x3;
    case 0x1a8:
      DAT_2000188a = 1;
      DAT_20002034 = *param_2;
      DAT_20002036 = param_2[2];
      DAT_20002037 = param_2[1];
      DAT_20002038 = param_2[4];
      DAT_20002039 = param_2[3];
      DAT_2000203a = param_2[6];
      DAT_2000203b = param_2[5];
      return (undefined1 *)0x0;
    case 0x1ea:
      *param_3 = DAT_2000203c;
      param_3[1] = bVar22;
      param_3[2] = bVar21;
      param_3[3] = bVar24;
      param_3[4] = bVar23;
      param_3[5] = bVar26;
      param_3[6] = bVar25;
      param_3[7] = bVar28;
      param_3[8] = bVar27;
      param_3[9] = bVar30;
      param_3[10] = bVar29;
      param_3[0xb] = bVar32;
      param_3[0xc] = bVar31;
      return (undefined1 *)0xd;
    case 0x1ec:
      DAT_2000188a = 1;
      DAT_2000203c = *param_2;
      DAT_2000203e = param_2[2];
      DAT_2000203f = param_2[1];
      DAT_20002040 = param_2[4];
      DAT_20002041 = param_2[3];
      DAT_20002042 = param_2[6];
      DAT_20002043 = param_2[5];
      DAT_20002044 = param_2[8];
      DAT_20002045 = param_2[7];
      DAT_20002046 = param_2[10];
      DAT_20002047 = param_2[9];
      DAT_20002048 = param_2[0xc];
      DAT_20002049 = param_2[0xb];
      return (undefined1 *)0x0;
    case 0x1ee:
      *param_3 = DAT_2000204a;
      param_3[1] = bVar34;
      param_3[2] = bVar33;
      param_3[3] = bVar36;
      param_3[4] = bVar35;
      param_3[5] = bVar38;
      param_3[6] = bVar37;
      param_3[7] = bVar40;
      param_3[8] = bVar39;
      param_3[9] = bVar42;
      param_3[10] = bVar41;
      param_3[0xb] = bVar44;
      param_3[0xc] = bVar43;
      return (undefined1 *)0xd;
    case 0x1f0:
      DAT_2000188a = 1;
      DAT_2000204a = *param_2;
      DAT_2000204c = param_2[2];
      DAT_2000204d = param_2[1];
      DAT_2000204e = param_2[4];
      DAT_2000204f = param_2[3];
      DAT_20002050 = param_2[6];
      DAT_20002051 = param_2[5];
      DAT_20002052 = param_2[8];
      DAT_20002053 = param_2[7];
      DAT_20002054 = param_2[10];
      DAT_20002055 = param_2[9];
      DAT_20002056 = param_2[0xc];
      DAT_20002057 = param_2[0xb];
      return (undefined1 *)0x0;
    case 0x1f2:
      *param_3 = DAT_20002058;
      param_3[1] = bVar46;
      param_3[2] = bVar45;
      param_3[3] = bVar48;
      param_3[4] = bVar47;
      param_3[5] = bVar49;
      return (undefined1 *)0x6;
    case 500:
      DAT_2000188a = 1;
      DAT_20002058 = *param_2;
      DAT_2000205a = param_2[2];
      DAT_2000205b = param_2[1];
      DAT_2000205c = param_2[4];
      DAT_2000205d = param_2[3];
      DAT_2000205e = param_2[5];
      return (undefined1 *)0x0;
    case 0x1f6:
      *param_3 = DAT_20002060;
      param_3[1] = bVar51;
      param_3[2] = bVar50;
      param_3[3] = bVar53;
      param_3[4] = bVar52;
      param_3[5] = bVar54;
      return (undefined1 *)0x6;
    case 0x1f8:
      *param_3 = DAT_20002034;
      param_3[1] = bVar16;
      param_3[2] = bVar15;
      param_3[3] = bVar18;
      param_3[4] = bVar17;
      param_3[5] = bVar20;
      param_3[6] = bVar19;
      return (undefined1 *)0x7;
    }
  }
  return (undefined1 *)0x0;
}



/* ==== 0800645c FUN_0800645c ==== */

void FUN_0800645c(int param_1,undefined4 param_2,int param_3,uint param_4)

{
  undefined4 uVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = (param_4 & 0xff) * 2;
  uVar1 = FUN_0800dfd6(iVar3);
  DAT_200018a4 = 0x7e;
  DAT_200018a5 = 0x32;
  DAT_200018a6 = 0x35;
  FUN_08006e98(param_1 + 1U & 0xff,&DAT_200018a7);
  DAT_200018a9 = 0x34;
  DAT_200018aa = 0x36;
  FUN_08006e98(param_2,&DAT_200018ab);
  FUN_08006e58(uVar1,&DAT_200018ad);
  for (uVar4 = 0; (int)uVar4 < (int)param_4; uVar4 = uVar4 + 1 & 0xffff) {
    FUN_08006e98(*(undefined1 *)(param_3 + uVar4),&DAT_200018b1 + uVar4 * 2);
  }
  uVar2 = 0;
  for (uVar4 = 0; uVar4 < iVar3 + 0xcU; uVar4 = uVar4 + 1 & 0xffff) {
    uVar2 = (byte)(&DAT_200018a5)[uVar4] + uVar2;
  }
  FUN_08006e58(~uVar2 + 1,&DAT_200018b1 + iVar3);
  (&DAT_200018b5)[iVar3] = 0xd;
  if (param_1 == 1) {
    func_0x08004bb0(&DAT_200018a4,iVar3 + 0x12);
  }
  else {
    func_0x08004c10(&DAT_200018a4,iVar3 + 0x12);
  }
  return;
}



/* ==== 08006534 FUN_08006534 ==== */

void FUN_08006534(void)

{
  int iVar1;
  
  for (iVar1 = 0; iVar1 < 4; iVar1 = iVar1 + 1) {
    (&DAT_20002604)[iVar1 * 8] = (&DAT_20002604)[iVar1 * 8] & 0x7f;
    (&DAT_20002604)[iVar1 * 8] = ((&DAT_20002604)[iVar1 * 8] & 0xfd) + 2;
    (&DAT_20002607)[iVar1 * 8] = ((&DAT_20002607)[iVar1 * 8] & 0xcf) + 0x30;
  }
  DAT_20002604 = ((DAT_20002604 & 0xbf) + 0x40 & 0xdf) + 0x20;
  FUN_0800da48(0,&DAT_20002604,0x20);
  return;
}



/* ==== 080065a0 FUN_080065a0 ==== */

void FUN_080065a0(void)

{
  FUN_08008840(1);
  return;
}



/* ==== 080065ac FUN_080065ac ==== */

void FUN_080065ac(void)

{
  DAT_200002e0 = 2000;
  FUN_08008850(1,60000);
  return;
}



/* ==== 080065c8 FUN_080065c8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080065c8(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  DAT_20000530 = FUN_08006ae0();
  uVar1 = FUN_0800344e(DAT_20000524 * DAT_2000053c,100);
  iVar2 = FUN_0800344e(param_1 * 100,uVar1);
  iVar3 = FUN_0800344e(iVar2 * DAT_20000530,0xf0a);
  DAT_20000300 = DAT_20000300 + iVar3;
  if (iVar2 < -300) {
    iVar4 = FUN_0800344e(-iVar2,10);
    iVar5 = FUN_0800343a(param_2,1000);
    iVar4 = FUN_0800343a(iVar5 * iVar4 * 9,0x26);
    DAT_200002fc = iVar4 + DAT_200002fc;
  }
  else if ((iVar2 < 300) && (360000 < DAT_200002fc)) {
    iVar4 = FUN_080033a2(&DAT_20002238);
    iVar5 = FUN_0800343a(DAT_200002fc,0x168);
    FUN_080033c4(iVar4 + iVar5,&DAT_20002238);
    DAT_200002fc = 0;
    DAT_2000188b = 1;
  }
  DAT_20000210 = DAT_20000210 + 1;
  DAT_20000208 = DAT_20000208 + iVar2;
  DAT_2000020c = DAT_2000020c + param_2;
  if (0x1f < DAT_20000210) {
    DAT_20000210 = 0;
    DAT_20000208 = 0;
    DAT_2000020c = 0;
  }
  iVar4 = FUN_0800dc5c(param_2,iVar2);
  iVar4 = FUN_0800344e(iVar2 * iVar4,100);
  DAT_20000304 = param_2 - iVar4;
  if (iVar2 < 0x3e9) {
    if (iVar2 < -1000) {
      iVar2 = 2;
    }
    else {
      iVar2 = 0;
    }
  }
  else {
    iVar2 = 1;
  }
  if (iVar2 == 0) {
    if (DAT_200002e0 < 0x65) {
      if (DAT_200002e0 < 0x1f) {
        if ((DAT_200002e0 < 0xf) && (DAT_20000210 == 0)) {
          DAT_200002e0 = DAT_200002e0 + 1;
        }
      }
      else {
        DAT_200002e0 = DAT_200002e0 + 10;
      }
    }
    else {
      DAT_200002e0 = DAT_200002e0 + -100;
    }
  }
  else if ((int)DAT_20000304 < 60000) {
    if (((iVar2 == 1) && (0 < DAT_200002e4)) || ((iVar2 == 2 && (DAT_200002e4 < 0)))) {
      if (DAT_200002e0 < 100) {
        DAT_200002e0 = DAT_200002e0 + 1;
      }
    }
    else if (DAT_200002e0 < 10) {
      DAT_200002e0 = DAT_200002e0 + 1;
    }
  }
  else if (DAT_20000520 < DAT_20000304) {
    if (((iVar2 == 1) && ((int)DAT_200002ec < DAT_200002e4)) || ((iVar2 == 2 && (DAT_200002e4 < (int)DAT_200002ec)))) {
      if (DAT_200002e0 < 100) {
        DAT_200002e0 = DAT_200002e0 + 1;
      }
    }
    else if (DAT_200002e0 < 10) {
      DAT_200002e0 = DAT_200002e0 + 1;
    }
  }
  else if (DAT_200002e0 < 0x65) {
    if (DAT_200002e0 < 0x15) {
      if (DAT_200002e0 < 6) {
        if (1 < DAT_200002e0) {
          DAT_200002e0 = DAT_200002e0 + -1;
        }
      }
      else {
        DAT_200002e0 = DAT_200002e0 + -5;
      }
    }
    else {
      DAT_200002e0 = 0x14;
    }
  }
  else {
    DAT_200002e0 = DAT_200002e0 + -100;
  }
  DAT_200002d4 = FUN_0800fb8c(DAT_20000520);
  DAT_200002d8 = FUN_0800fb8c(DAT_20000304);
  iVar2 = FUN_0800344e(DAT_200002dc,200);
  iVar5 = 2000 - DAT_200002e0;
  iVar4 = FUN_0800344e(DAT_200002d8,200);
  iVar2 = FUN_0800344e(iVar5 * iVar2 + DAT_200002e0 * iVar4,10);
  DAT_200002dc = iVar2 + iVar3;
  uVar1 = FUN_0800344e(DAT_200002d4,100);
  iVar2 = FUN_0800344e(DAT_200002dc,100);
  DAT_200002d0 = FUN_0800344e(iVar2 * 1000,uVar1);
  DAT_200002f0 = FUN_0800344e(DAT_200002dc,0x4ce);
  DAT_200002ec = (uint)_DAT_200017ee;
  uVar1 = FUN_0800344e(DAT_200002d4,1000);
  iVar2 = FUN_0800344e(DAT_200002dc,100);
  iVar4 = FUN_0800344e(DAT_200002ec,10);
  DAT_200002e4 = FUN_0800344e(iVar4 * iVar2,uVar1);
  uVar1 = FUN_0800344e(DAT_200002d4,1000);
  iVar2 = FUN_0800344e(DAT_200002d8,100);
  iVar4 = FUN_0800344e(DAT_200002ec,10);
  DAT_200002e8 = FUN_0800344e(iVar4 * iVar2,uVar1);
  uVar1 = FUN_0800344e(DAT_200002d4,1000);
  iVar2 = FUN_0800344e(DAT_200002f4,100);
  iVar4 = FUN_0800344e(DAT_200002ec,10);
  DAT_200002f8 = FUN_0800344e(iVar4 * iVar2,uVar1);
  if ((int)DAT_200002ec < DAT_200002e4) {
    DAT_200017eb = (undefined1)DAT_200002ec;
    DAT_200017ec = (undefined1)(DAT_200002ec >> 8);
  }
  else if (DAT_200002e4 < 0) {
    DAT_200017eb = 0;
    DAT_200017ec = 0;
  }
  else {
    DAT_200017eb = (undefined1)DAT_200002e4;
    DAT_200017ec = (undefined1)((uint)DAT_200002e4 >> 8);
  }
  if (((int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832) < 1) && (10 < DAT_20001c08)) {
    DAT_200002f4 = DAT_200002f4 + iVar3;
    iVar2 = FUN_0800344e(DAT_200002d4 * 9,10);
    if (iVar2 < DAT_200002f4) {
      DAT_200002f4 = 0;
      iVar2 = FUN_080033a2(&DAT_20002230);
      if (iVar2 + (uint)CONCAT11(DAT_2000188f,DAT_2000188e) < 0x60000) {
        iVar2 = FUN_080033a2(&DAT_20002230);
        FUN_080033c4(iVar2 + 1,&DAT_20002230);
      }
      iVar2 = FUN_080033a2(&DAT_20002230);
      _DAT_200017ee = FUN_0800fb04(_DAT_200017f2,iVar2 + (uint)CONCAT11(DAT_2000188f,DAT_2000188e));
      DAT_2000188b = 1;
    }
  }
  return;
}



/* ==== 08006ae0 FUN_08006ae0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08006ae0(void)

{
  short sVar1;
  
  sVar1 = -_DAT_40042180 - DAT_20000534;
  DAT_20000534 = -_DAT_40042180;
  return (int)sVar1;
}



/* ==== 08006b00 FUN_08006b00 ==== */

void FUN_08006b00(void)

{
  FUN_08007fc4(1,6,3);
  FUN_08007fc4(2,0,3);
  FUN_08007fc4(2,1,3);
  FUN_08007fc4(2,2,4);
  FUN_08008194(2);
  return;
}



/* ==== 08006b34 FUN_08006b34 ==== */

void FUN_08006b34(void)

{
  FUN_08007fc4(1,6,4);
  FUN_08007fc4(2,0,4);
  FUN_08007fc4(2,1,4);
  FUN_08007fc4(2,2,1);
  return;
}



/* ==== 08006b60 FUN_08006b60 ==== */

void FUN_08006b60(undefined1 *param_1,undefined1 *param_2,uint param_3)

{
  while (param_3 != 0) {
    *param_2 = *param_1;
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
    param_3 = param_3 - 1 & 0xff;
  }
  return;
}



/* ==== 08006b7a FUN_08006b7a ==== */

bool FUN_08006b7a(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = FUN_08011992(param_1,param_3,param_2);
  return iVar1 == 0;
}



/* ==== 08006b98 FUN_08006b98 ==== */

undefined8 FUN_08006b98(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  uStack_14 = param_2;
  uStack_10 = param_3;
  iVar1 = FUN_08011992(param_1,2,&uStack_14);
  return CONCAT44(param_1,(uint)(iVar1 == 0));
}



/* ==== 08006bb4 FUN_08006bb4 ==== */

void FUN_08006bb4(void)

{
  FUN_08007f98(3,0xb);
  FUN_08007f98(3,10);
  FUN_08006be4();
  FUN_08008194(3,0xb);
  FUN_08006be4();
  FUN_08007f98(3,0xb);
  FUN_08006be4();
  return;
}



/* ==== 08006be4 FUN_08006be4 ==== */

void FUN_08006be4(void)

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



/* ==== 08006bfc FUN_08006bfc ==== */

void FUN_08006bfc(void)

{
  FUN_08007f98(3,0xb);
  FUN_08008194(3,10);
  FUN_08006be4();
  FUN_08008194(3,0xb);
  FUN_08006be4();
  FUN_08007f98(3,0xb);
  FUN_08006be4();
  return;
}



/* ==== 08006c2c FUN_08006c2c ==== */

uint FUN_08006c2c(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_08008194(3,10);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007f98(3,0xb);
    FUN_08006be4();
    FUN_08008194(3,0xb);
    FUN_08006be4();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_08007fac(3,10);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08007f98(3,0xb);
  return unaff_r4;
}



/* ==== 08006c7a FUN_08006c7a ==== */

void FUN_08006c7a(uint param_1)

{
  byte bVar1;
  
  FUN_08007f98(3,0xb);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007f98(3,10);
    }
    else {
      FUN_08008194(3,10);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08006be4();
    FUN_08008194(3,0xb);
    FUN_08006be4();
    FUN_08007f98(3,0xb);
    FUN_08006be4();
  }
  FUN_08007f98(3,0xb);
  return;
}



/* ==== 08006cd8 FUN_08006cd8 ==== */

undefined4 FUN_08006cd8(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_08008194(3,10);
  FUN_08008194(3,0xb);
  FUN_08006be4();
  iVar1 = FUN_08007fac(3,10);
  uVar2 = 0;
  if (iVar1 != 0) {
    FUN_08007f98(3,10);
    FUN_08006be4();
    iVar1 = FUN_08007fac(3,10);
    if (iVar1 == 0) {
      FUN_08007f98(3,10);
      FUN_08006be4();
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* ==== 08006d28 FUN_08006d28 ==== */

void FUN_08006d28(void)

{
  FUN_08007f98(3,0xb);
  FUN_08007f98(3,10);
  FUN_08006be4();
  FUN_08008194(3,0xb);
  FUN_08006be4();
  FUN_08008194(3,10);
  FUN_08006be4();
  return;
}



/* ==== 08006d58 FUN_08006d58 ==== */

undefined4 FUN_08006d58(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_08008194(3,10);
  FUN_08006be4();
  FUN_08008194(3,0xb);
  FUN_08006be4();
  do {
    iVar1 = FUN_08007fac(3,10);
    if (iVar1 == 0) {
      FUN_08007f98(3,0xb);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_08006d28();
  return 0;
}



/* ==== 08006d9c FUN_08006d9c ==== */

void FUN_08006d9c(int param_1)

{
  if (param_1 == 0) {
    FUN_08007ae6(1);
  }
  else if (param_1 == 1) {
    FUN_08007684(1,2);
    FUN_08007a40(1);
  }
  return;
}



/* ==== 08006dc6 FUN_08006dc6 ==== */

void FUN_08006dc6(int param_1)

{
  if (param_1 == 0) {
    FUN_08007fc4(7,2,4);
    FUN_08007ae6(0x40);
  }
  else if (param_1 == 1) {
    FUN_08007fc4(7,2,6);
    FUN_08007684(0x40,2);
    FUN_08007a40(0x40);
  }
  return;
}



/* ==== 08006e04 FUN_08006e04 ==== */

void FUN_08006e04(int param_1)

{
  if (param_1 == 0) {
    FUN_08007ae6(2);
  }
  else if (param_1 == 1) {
    FUN_08007684(2,1);
    FUN_08007a40(2);
  }
  return;
}



/* ==== 08006e2e FUN_08006e2e ==== */

void FUN_08006e2e(int param_1)

{
  if (param_1 == 0) {
    FUN_08007ae6(4);
  }
  else if (param_1 == 1) {
    FUN_08007684(4,1);
    FUN_08007a40(4);
  }
  return;
}



/* ==== 08006e58 FUN_08006e58 ==== */

void FUN_08006e58(uint param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  
  for (uVar1 = 0; uVar1 < 4; uVar1 = uVar1 + 1 & 0xff) {
    uVar2 = param_1 & 0xf;
    if (uVar2 < 10) {
      *(char *)(param_2 + (3 - uVar1)) = (char)uVar2 + '0';
    }
    else if (uVar2 < 10) {
      *(undefined1 *)(param_2 + (3 - uVar1)) = 0;
    }
    else {
      *(char *)(param_2 + (3 - uVar1)) = (char)uVar2 + '7';
    }
    param_1 = (int)param_1 >> 4;
  }
  return;
}



/* ==== 08006e98 FUN_08006e98 ==== */

void FUN_08006e98(uint param_1,char *param_2)

{
  int iVar1;
  
  iVar1 = (int)param_1 >> 4;
  if (iVar1 < 10) {
    *param_2 = (char)iVar1 + '0';
  }
  else if (iVar1 < 10) {
    *param_2 = '\0';
  }
  else {
    *param_2 = (char)iVar1 + '7';
  }
  param_1 = param_1 & 0xf;
  if (param_1 < 10) {
    param_2[1] = (char)param_1 + '0';
  }
  else if (param_1 < 10) {
    param_2[1] = '\0';
  }
  else {
    param_2[1] = (char)param_1 + '7';
  }
  return;
}



/* ==== 08006eda FUN_08006eda ==== */

undefined4 FUN_08006eda(uint param_1,int param_2,int param_3,int param_4)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_08006cd8();
  if (iVar2 == 0) {
    FUN_08006d28();
    uVar3 = 0;
  }
  else {
    FUN_08006c7a(0xa0);
    iVar2 = FUN_08006d58();
    if (iVar2 == 0) {
      FUN_08006d28();
      uVar3 = 0;
    }
    else {
      if (param_2 == 1) {
        FUN_08006c7a(param_1 & 0xff);
        iVar2 = FUN_08006d58();
        if (iVar2 == 0) {
          FUN_08006d28();
          return 0;
        }
      }
      else {
        FUN_08006c7a((int)param_1 >> 8);
        iVar2 = FUN_08006d58();
        if (iVar2 == 0) {
          FUN_08006d28();
          return 0;
        }
        FUN_08006c7a(param_1 & 0xff);
        iVar2 = FUN_08006d58();
        if (iVar2 == 0) {
          FUN_08006d28();
          return 0;
        }
      }
      iVar2 = FUN_08006cd8();
      if (iVar2 == 0) {
        FUN_08006d28();
        uVar3 = 0;
      }
      else {
        FUN_08006c7a(0xa1);
        iVar2 = FUN_08006d58();
        if (iVar2 == 0) {
          FUN_08006d28();
          uVar3 = 0;
        }
        else {
          for (uVar4 = 0; (int)uVar4 < param_4; uVar4 = uVar4 + 1 & 0xff) {
            uVar1 = FUN_08006c2c();
            *(undefined1 *)(param_3 + uVar4) = uVar1;
            if ((int)(uVar4 + 1) < param_4) {
              FUN_08006bb4();
            }
            else {
              FUN_08006bfc();
            }
          }
          FUN_08006d28();
          uVar3 = 1;
        }
      }
    }
  }
  return uVar3;
}



/* ==== 08006fa4 FUN_08006fa4 ==== */

undefined4 FUN_08006fa4(uint param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = FUN_08006cd8();
  if (iVar1 == 0) {
    FUN_08006d28();
    uVar2 = 0;
  }
  else {
    FUN_08006c7a(0xa0);
    iVar1 = FUN_08006d58();
    if (iVar1 == 0) {
      FUN_08006d28();
      uVar2 = 0;
    }
    else {
      if (param_2 == 1) {
        FUN_08006c7a(param_1 & 0xff);
        iVar1 = FUN_08006d58();
        if (iVar1 == 0) {
          FUN_08006d28();
          return 0;
        }
      }
      else {
        FUN_08006c7a((int)param_1 >> 8);
        iVar1 = FUN_08006d58();
        if (iVar1 == 0) {
          FUN_08006d28();
          return 0;
        }
        FUN_08006c7a(param_1 & 0xff);
        iVar1 = FUN_08006d58();
        if (iVar1 == 0) {
          FUN_08006d28();
          return 0;
        }
      }
      for (uVar3 = 0; (int)uVar3 < param_4; uVar3 = uVar3 + 1 & 0xff) {
        FUN_08006c7a(*(undefined1 *)(param_3 + uVar3));
        iVar1 = FUN_08006d58();
        if (iVar1 == 0) {
          FUN_08006d28();
          return 0;
        }
      }
      FUN_08006d28();
      uVar2 = 1;
    }
  }
  return uVar2;
}



/* ==== 08007048 FUN_08007048 ==== */

void FUN_08007048(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 0800708c FUN_0800708c ==== */

void FUN_0800708c(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080070d0 FUN_080070d0 ==== */

void FUN_080070d0(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08007114 FUN_08007114 ==== */

void FUN_08007114(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08007158 FUN_08007158 ==== */

void FUN_08007158(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 0800719c FUN_0800719c ==== */

void FUN_0800719c(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080071e0 FUN_080071e0 ==== */

void FUN_080071e0(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08007224 FUN_08007224 ==== */

void FUN_08007224(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08007268 FUN_08007268 ==== */

void FUN_08007268(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080072ac FUN_080072ac ==== */

void FUN_080072ac(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080072f0 FUN_080072f0 ==== */

void FUN_080072f0(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08007334 FUN_08007334 ==== */

void FUN_08007334(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08007374 FUN_08007374 ==== */

void FUN_08007374(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 080073b4 FUN_080073b4 ==== */

void FUN_080073b4(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 080073f4 FUN_080073f4 ==== */

void FUN_080073f4(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08007434 FUN_08007434 ==== */

void FUN_08007434(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08007474 FUN_08007474 ==== */

void FUN_08007474(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080074b4 FUN_080074b4 ==== */

void FUN_080074b4(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080074f4 FUN_080074f4 ==== */

void FUN_080074f4(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08007534 FUN_08007534 ==== */

void FUN_08007534(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08007574 FUN_08007574 ==== */

undefined1 FUN_08007574(int param_1)

{
  undefined1 uVar1;
  
  if (param_1 < 0x20) {
    uVar1 = (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4];
  }
  else if (param_1 < 0x40) {
    uVar1 = (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4];
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 080075b8 FUN_080075b8 ==== */

undefined1 FUN_080075b8(int param_1)

{
  undefined1 uVar1;
  
  if (param_1 < 0x20) {
    uVar1 = (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4];
  }
  else if (param_1 < 0x40) {
    uVar1 = (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4];
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 080075fc FUN_080075fc ==== */

undefined1 FUN_080075fc(int param_1)

{
  undefined1 uVar1;
  
  if (param_1 < 0x20) {
    uVar1 = (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4];
  }
  else if (param_1 < 0x40) {
    uVar1 = (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4];
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 08007640 FUN_08007640 ==== */

undefined1 FUN_08007640(int param_1)

{
  undefined1 uVar1;
  
  if (param_1 < 0x20) {
    uVar1 = (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4];
  }
  else if (param_1 < 0x40) {
    uVar1 = (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4];
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 08007684 FUN_08007684 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007684(uint param_1,uint param_2)

{
  byte bVar1;
  
  if ((param_1 & 1) != 0) {
    DAT_400409e0 = 5;
    _DAT_40040014 = _DAT_40040014 | 0x20;
    _DAT_40040054 = _DAT_40040054 & 0xffdf;
    FUN_080073b4(1);
    FUN_080070d0(1);
    DAT_40045b39 = DAT_40045b39 & 0xfe | (byte)param_2 & 1;
    DAT_40045b38 = DAT_40045b38 & 0xfe | (byte)((param_2 & 2) >> 1);
  }
  if ((param_1 & 2) != 0) {
    DAT_400409e1 = 6;
    _DAT_40040014 = _DAT_40040014 | 0x400;
    _DAT_40040054 = _DAT_40040054 & 0xfbff;
    FUN_080073b4(2);
    FUN_080070d0(2);
    DAT_40045b39 = DAT_40045b39 & 0xfd | (byte)((param_2 & 1) << 1);
    DAT_40045b38 = DAT_40045b38 & 0xfd | (byte)param_2 & 2;
  }
  if ((param_1 & 4) != 0) {
    DAT_400409e2 = 3;
    _DAT_40040010 = _DAT_40040010 | 8;
    _DAT_40040050 = _DAT_40040050 & 0xfff7;
    FUN_080073b4(3);
    FUN_080070d0(3);
    DAT_40045b39 = DAT_40045b39 & 0xfb | (byte)((param_2 & 1) << 2);
    DAT_40045b38 = DAT_40045b38 & 0xfb | (byte)(((param_2 & 2) >> 1) << 2);
  }
  if ((param_1 & 8) != 0) {
    DAT_400409e3 = 0;
    _DAT_40040010 = _DAT_40040010 | 0x10;
    _DAT_40040050 = _DAT_40040050 & 0xffef;
    FUN_080073b4(4);
    FUN_080070d0(4);
    DAT_40045b39 = DAT_40045b39 & 0xf7 | (byte)((param_2 & 1) << 3);
    DAT_40045b38 = DAT_40045b38 & 0xf7 | (byte)(((param_2 & 2) >> 1) << 3);
  }
  if ((param_1 & 0x10) != 0) {
    DAT_400409e4 = 1;
    _DAT_40040016 = _DAT_40040016 | 2;
    _DAT_40040056 = _DAT_40040056 & 0xfffd;
    FUN_080073b4(0x21);
    FUN_080070d0(0x21);
    DAT_40045b39 = DAT_40045b39 & 0xef | (byte)((param_2 & 1) << 4);
    DAT_40045b38 = DAT_40045b38 & 0xef | (byte)(((param_2 & 2) >> 1) << 4);
  }
  if ((param_1 & 0x20) != 0) {
    DAT_400409e5 = 4;
    _DAT_40040016 = _DAT_40040016 | 0x100;
    _DAT_40040056 = _DAT_40040056 & 0xfeff;
    FUN_080073b4(0x22);
    FUN_080070d0(0x22);
    DAT_40045b39 = DAT_40045b39 & 0xdf | (byte)((param_2 & 1) << 5);
    DAT_40045b38 = DAT_40045b38 & 0xdf | (byte)(((param_2 & 2) >> 1) << 5);
  }
  if ((param_1 & 0x40) != 0) {
    DAT_400409e6 = 3;
    _DAT_4004001e = _DAT_4004001e | 4;
    _DAT_40040052 = _DAT_40040052 & 0xfffb;
    FUN_080073b4(0x23);
    FUN_080070d0(0x23);
    DAT_40045b39 = DAT_40045b39 & 0xbf | (byte)((param_2 & 1) << 6);
    DAT_40045b38 = DAT_40045b38 & 0xbf | (byte)(((param_2 & 2) >> 1) << 6);
  }
  if ((param_1 & 0x80) != 0) {
    DAT_400409e7 = 2;
    _DAT_40040012 = _DAT_40040012 | 0x20;
    _DAT_40040052 = _DAT_40040052 & 0xffdf;
    FUN_080073b4(0x24);
    FUN_080070d0(0x24);
    DAT_40045b39 = DAT_40045b39 & 0x7f | (byte)((param_2 & 1) << 7);
    DAT_40045b38 = DAT_40045b38 & 0x7f | (byte)(((param_2 & 2) >> 1) << 7);
  }
  for (bVar1 = 0; bVar1 < 2; bVar1 = bVar1 + 1) {
  }
  return;
}



/* ==== 08007a40 FUN_08007a40 ==== */

void FUN_08007a40(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_080070d0(1);
    FUN_080074b4(1);
  }
  if ((param_1 & 2) != 0) {
    FUN_080070d0(2);
    FUN_080074b4(2);
  }
  if ((param_1 & 4) != 0) {
    FUN_080070d0(3);
    FUN_080074b4(3);
  }
  if ((param_1 & 8) != 0) {
    FUN_080070d0(4);
    FUN_080074b4(4);
  }
  if ((param_1 & 0x10) != 0) {
    FUN_080070d0(0x21);
    FUN_080074b4(0x21);
  }
  if ((param_1 & 0x20) != 0) {
    FUN_080070d0(0x22);
    FUN_080074b4(0x22);
  }
  if ((param_1 & 0x40) != 0) {
    FUN_080070d0(0x23);
    FUN_080074b4(0x23);
  }
  if ((param_1 & 0x80) != 0) {
    FUN_080070d0(0x24);
    FUN_080074b4(0x24);
  }
  return;
}



/* ==== 08007ae6 FUN_08007ae6 ==== */

void FUN_08007ae6(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_080073b4(1);
    FUN_080070d0(1);
  }
  if ((param_1 & 2) != 0) {
    FUN_080073b4(2);
    FUN_080070d0(2);
  }
  if ((param_1 & 4) != 0) {
    FUN_080073b4(3);
    FUN_080070d0(3);
  }
  if ((param_1 & 8) != 0) {
    FUN_080073b4(4);
    FUN_080070d0(4);
  }
  if ((param_1 & 0x10) != 0) {
    FUN_080073b4(0x21);
    FUN_080070d0(0x21);
  }
  if ((param_1 & 0x20) != 0) {
    FUN_080073b4(1);
    FUN_080070d0(0x22);
  }
  if ((param_1 & 0x40) != 0) {
    FUN_080073b4(0x23);
    FUN_080070d0(0x23);
  }
  if ((param_1 & 0x80) != 0) {
    FUN_080073b4(0x24);
    FUN_080070d0(0x24);
  }
  return;
}



/* ==== 08007b8c vec13_08007b8c ==== */

void vec13_08007b8c(void)

{
  FUN_08007224(0xd);
  return;
}



/* ==== 08007b98 vec18_08007b98 ==== */

void vec18_08007b98(void)

{
  FUN_08007268(0x12);
  if (DAT_20000804 == 0) {
    FUN_08008820(1);
  }
  else {
    DAT_20000804 = DAT_20000804 + -1;
  }
  return;
}



/* ==== 08007bc0 vec19_08007bc0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec19_08007bc0(void)

{
  FUN_08007268(0x13);
  DAT_20000808 = DAT_20000808 + 1;
  if ((_DAT_40041da2 & 1) == 0) {
    DAT_200007f8 = _DAT_40041f1a + 1;
  }
  else {
    DAT_200007f8 = _DAT_40041f1a + 0x10001;
  }
  return;
}



/* ==== 08007c0c vec20_08007c0c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec20_08007c0c(void)

{
  FUN_08007268(0x14);
  DAT_2000080c = DAT_2000080c + 1;
  if ((_DAT_40041da4 & 1) == 0) {
    DAT_200007fc = _DAT_40041f64 + 1;
  }
  else {
    DAT_200007fc = _DAT_40041f64 + 0x10001;
  }
  return;
}



/* ==== 08007c58 vec21_08007c58 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec21_08007c58(void)

{
  FUN_08007268(0x15);
  DAT_20000810 = DAT_20000810 + 1;
  if ((_DAT_40041da6 & 1) == 0) {
    DAT_20000800 = _DAT_40041f66 + 1;
  }
  else {
    DAT_20000800 = _DAT_40041f66 + 0x10001;
  }
  return;
}



/* ==== 08007ca4 vec27_08007ca4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec27_08007ca4(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007640(0x1b);
  cVar2 = FUN_08007640(0x3b);
  if (cVar1 != '\0') {
    FUN_080072f0(0x1b);
    DAT_20000834 = DAT_20000834 + 1;
    if ((_DAT_400421a0 & 1) == 0) {
      DAT_20000814 = _DAT_40042318 + 1;
    }
    else {
      DAT_20000814 = _DAT_40042318 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_080072f0(0x3b);
    DAT_20000844 = DAT_20000844 + 1;
    if ((_DAT_400421a8 & 1) == 0) {
      DAT_20000824 = _DAT_40042368 + 1;
    }
    else {
      DAT_20000824 = _DAT_40042368 + 0x10001;
    }
  }
  return;
}



/* ==== 08007d54 vec28_08007d54 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec28_08007d54(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007640(0x1b);
  cVar2 = FUN_08007640(0x3b);
  if (cVar1 != '\0') {
    FUN_080072f0(0x1c);
    DAT_20000838 = DAT_20000838 + 1;
    if ((_DAT_400421a2 & 1) == 0) {
      DAT_20000818 = _DAT_4004231a + 1;
    }
    else {
      DAT_20000818 = _DAT_4004231a + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_080072f0(0x3c);
    DAT_20000848 = DAT_20000848 + 1;
    if ((_DAT_400421aa & 1) == 0) {
      DAT_20000828 = _DAT_4004236a + 1;
    }
    else {
      DAT_20000828 = _DAT_4004236a + 0x10001;
    }
  }
  return;
}



/* ==== 08007e04 vec29_08007e04 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec29_08007e04(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007640(0x1b);
  cVar2 = FUN_08007640(0x3b);
  if (cVar1 != '\0') {
    FUN_080072f0(0x1d);
    DAT_2000083c = DAT_2000083c + 1;
    if ((_DAT_400421a4 & 1) == 0) {
      DAT_2000081c = _DAT_40042364 + 1;
    }
    else {
      DAT_2000081c = _DAT_40042364 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_080072f0(0x3d);
    DAT_2000084c = DAT_2000084c + 1;
    if ((_DAT_400421ac & 1) == 0) {
      DAT_2000082c = _DAT_4004236c + 1;
    }
    else {
      DAT_2000082c = _DAT_4004236c + 0x10001;
    }
  }
  return;
}



/* ==== 08007eb0 vec30_08007eb0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec30_08007eb0(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007640(0x1b);
  cVar2 = FUN_08007640(0x3b);
  if (cVar1 != '\0') {
    FUN_080072f0(0x1e);
    DAT_20000840 = DAT_20000840 + 1;
    if ((_DAT_400421a6 & 1) == 0) {
      DAT_20000820 = _DAT_40042366 + 1;
    }
    else {
      DAT_20000820 = _DAT_40042366 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_080072f0(0x3e);
    DAT_20000850 = DAT_20000850 + 1;
    if ((_DAT_400421ae & 1) == 0) {
      DAT_20000830 = _DAT_4004236e + 1;
    }
    else {
      DAT_20000830 = _DAT_4004236e + 0x10001;
    }
  }
  return;
}



/* ==== 08007f5c FUN_08007f5c ==== */

undefined4 FUN_08007f5c(int param_1)

{
  undefined4 uVar1;
  int extraout_r1;
  int extraout_r1_00;
  
  if (param_1 == ((int)(((uint)(param_1 >> 0x1f) >> 0x1e) + param_1) >> 2) * 4) {
    FUN_0800344e(param_1,100);
    if (extraout_r1 == 0) {
      FUN_0800344e(param_1,400);
      if (extraout_r1_00 == 0) {
        uVar1 = 1;
      }
      else {
        uVar1 = 0;
      }
    }
    else {
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 08007f98 FUN_08007f98 ==== */

void FUN_08007f98(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040070) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 08007fac FUN_08007fac ==== */

uint FUN_08007fac(int param_1,uint param_2)

{
  return (uint)*(ushort *)(param_1 * 2 + 0x40040080) & 1 << (param_2 & 0xff) & 0xffffU;
}



/* ==== 08007fc4 FUN_08007fc4 ==== */

void FUN_08007fc4(int param_1,uint param_2,undefined4 param_3)

{
  ushort uVar1;
  
  uVar1 = (ushort)(1 << (param_2 & 0xff));
                    /* WARNING: Switch is manually overridden */
  switch(param_3) {
  case 0:
    *(ushort *)(&DAT_40040050 + param_1 * 2) = *(ushort *)(&DAT_40040050 + param_1 * 2) & ~uVar1;
    *(ushort *)(&DAT_40040010 + param_1 * 2) = *(ushort *)(&DAT_40040010 + param_1 * 2) | uVar1;
    *(ushort *)(param_1 * 2 + 0x40040040) = *(ushort *)(param_1 * 2 + 0x40040040) & ~uVar1;
    *(ushort *)(param_1 * 2 + 0x40040020) = *(ushort *)(param_1 * 2 + 0x40040020) & ~uVar1;
    *(ushort *)(param_1 * 2 + 0x40040030) = *(ushort *)(param_1 * 2 + 0x40040030) & ~uVar1;
    break;
  case 1:
    *(ushort *)(&DAT_40040050 + param_1 * 2) = *(ushort *)(&DAT_40040050 + param_1 * 2) & ~uVar1;
    *(ushort *)(&DAT_40040010 + param_1 * 2) = *(ushort *)(&DAT_40040010 + param_1 * 2) | uVar1;
    *(ushort *)(param_1 * 2 + 0x40040040) = *(ushort *)(param_1 * 2 + 0x40040040) & ~uVar1;
    *(ushort *)(param_1 * 2 + 0x40040020) = *(ushort *)(param_1 * 2 + 0x40040020) | uVar1;
    *(ushort *)(param_1 * 2 + 0x40040030) = *(ushort *)(param_1 * 2 + 0x40040030) & ~uVar1;
    break;
  case 2:
    *(ushort *)(&DAT_40040050 + param_1 * 2) = *(ushort *)(&DAT_40040050 + param_1 * 2) & ~uVar1;
    *(ushort *)(&DAT_40040010 + param_1 * 2) = *(ushort *)(&DAT_40040010 + param_1 * 2) | uVar1;
    *(ushort *)(param_1 * 2 + 0x40040040) = *(ushort *)(param_1 * 2 + 0x40040040) & ~uVar1;
    *(ushort *)(param_1 * 2 + 0x40040020) = *(ushort *)(param_1 * 2 + 0x40040020) & ~uVar1;
    *(ushort *)(param_1 * 2 + 0x40040030) = *(ushort *)(param_1 * 2 + 0x40040030) & ~uVar1;
    break;
  case 3:
    *(ushort *)(&DAT_40040050 + param_1 * 2) = *(ushort *)(&DAT_40040050 + param_1 * 2) | uVar1;
    break;
  case 4:
    *(ushort *)(&DAT_40040050 + param_1 * 2) = *(ushort *)(&DAT_40040050 + param_1 * 2) & ~uVar1;
    *(ushort *)(&DAT_40040010 + param_1 * 2) = *(ushort *)(&DAT_40040010 + param_1 * 2) & ~uVar1;
    *(ushort *)(param_1 * 2 + 0x40040040) = *(ushort *)(param_1 * 2 + 0x40040040) & ~uVar1;
    break;
  case 5:
    *(ushort *)(&DAT_40040050 + param_1 * 2) = *(ushort *)(&DAT_40040050 + param_1 * 2) & ~uVar1;
    *(ushort *)(&DAT_40040010 + param_1 * 2) = *(ushort *)(&DAT_40040010 + param_1 * 2) & ~uVar1;
    *(ushort *)(param_1 * 2 + 0x40040040) = *(ushort *)(param_1 * 2 + 0x40040040) | uVar1;
    break;
  case 6:
    *(ushort *)(&DAT_40040050 + param_1 * 2) = *(ushort *)(&DAT_40040050 + param_1 * 2) & ~uVar1;
    *(ushort *)(&DAT_40040010 + param_1 * 2) = *(ushort *)(&DAT_40040010 + param_1 * 2) | uVar1;
    *(ushort *)(param_1 * 2 + 0x40040040) = *(ushort *)(param_1 * 2 + 0x40040040) & ~uVar1;
    *(ushort *)(param_1 * 2 + 0x40040020) = *(ushort *)(param_1 * 2 + 0x40040020) & ~uVar1;
    *(ushort *)(param_1 * 2 + 0x40040030) = *(ushort *)(param_1 * 2 + 0x40040030) | uVar1;
  }
  return;
}



/* ==== 08008194 FUN_08008194 ==== */

void FUN_08008194(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040060) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 080081a8 FUN_080081a8 ==== */

void FUN_080081a8(int param_1,uint param_2)

{
  *(ushort *)(param_1 * 2 + 0x40040000) = *(ushort *)(param_1 * 2 + 0x40040000) ^ (ushort)(1 << (param_2 & 0xff));
  return;
}



/* ==== 080081c8 FUN_080081c8 ==== */

void FUN_080081c8(void)

{
  FUN_0800d5d8(DAT_20000594 + 2000,DAT_20000593,DAT_20000592,DAT_20000590,DAT_2000058f,DAT_2000058e);
  return;
}



/* ==== 080081f0 FUN_080081f0 ==== */

void FUN_080081f0(undefined1 *param_1)

{
  byte bVar1;
  
  do {
  } while ((DAT_40044f5e & 2) == 0);
  *param_1 = DAT_40044f52;
  param_1[1] = DAT_40044f53;
  param_1[2] = DAT_40044f54;
  param_1[3] = DAT_40044f56;
  param_1[4] = DAT_40044f55;
  param_1[5] = DAT_40044f57;
  param_1[6] = DAT_40044f58;
  bVar1 = DAT_40044f5e;
  DAT_40044f5e = DAT_40044f5e & 0xfe;
  do {
  } while ((bVar1 & 2) != 0);
  return;
}



/* ==== 08008254 FUN_08008254 ==== */

void FUN_08008254(int param_1)

{
  byte bVar1;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 0x80;
  if (param_1 == 0) {
    DAT_4004047c = 0;
  }
  if (param_1 == 1) {
    DAT_4004047c = 1;
    bVar1 = DAT_40020423;
    DAT_40020423 = bVar1 | 0x10;
  }
  if (param_1 == 2) {
    DAT_4004047c = 0xa2;
  }
  if (param_1 == 3) {
    DAT_4004047c = 0x82;
  }
  if (param_1 == 4) {
    DAT_4004047c = 0xc2;
  }
  if (param_1 == 5) {
    DAT_4004047c = 3;
  }
  if (param_1 == 6) {
    DAT_4004047c = 0x43;
  }
  DAT_40044f5d = 8;
  return;
}



/* ==== 080082d4 FUN_080082d4 ==== */

void FUN_080082d4(void)

{
  DAT_40044f5d = DAT_40044f5d & 0xf8;
  DAT_40044f5e = DAT_40044f5e & 0xf7;
  FUN_08007158(0x17);
  FUN_080096ac(0x17);
  return;
}



/* ==== 08008300 FUN_08008300 ==== */

undefined4 FUN_08008300(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((param_1 < 1) || (6 < param_1)) {
    uVar1 = 0x81;
  }
  else {
    FUN_080073f4(0x17);
    DAT_40044f5d = DAT_40044f5d & 0xf8 | (byte)param_1;
    DAT_40044f5e = DAT_40044f5e & 0xf7;
    FUN_08007158(0x17);
    FUN_080096ac(0x17);
    FUN_080074f4(0x17);
  }
  return uVar1;
}



/* ==== 0800834c FUN_0800834c ==== */

void FUN_0800834c(undefined1 *param_1)

{
  byte bVar1;
  
  bVar1 = DAT_40044f5e;
  do {
  } while ((DAT_40044f5e & 2) == 0);
  DAT_40044f52 = *param_1;
  DAT_40044f53 = param_1[1];
  DAT_40044f54 = param_1[2];
  DAT_40044f56 = param_1[3];
  DAT_40044f55 = param_1[4];
  DAT_40044f57 = param_1[5];
  DAT_40044f58 = param_1[6];
  DAT_40044f5e = DAT_40044f5e & 0xfe;
  do {
  } while ((bVar1 & 2) != 0);
  return;
}



/* ==== 080083a4 FUN_080083a4 ==== */

void FUN_080083a4(void)

{
  byte bVar1;
  
  FUN_08007158(0x17);
  FUN_080096ac(0x17);
  FUN_080074f4(0x17);
  bVar1 = DAT_40044f5e;
  DAT_40044f5d = DAT_40044f5d | 0x80;
  do {
  } while ((DAT_40044f5e & 2) == 0);
  DAT_40044f5e = DAT_40044f5e & 0xfe;
  do {
  } while ((bVar1 & 2) != 0);
  return;
}



/* ==== 08008400 FUN_08008400 ==== */

void FUN_08008400(void)

{
  DAT_40044f5d = 0;
  FUN_080073f4(0x17);
  FUN_08007158(0x17);
  FUN_080096ac(0x17);
  return;
}



/* ==== 08008420 FUN_08008420 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008420(void)

{
  DAT_2000188e = (undefined1)_DAT_0850020a;
  DAT_2000188f = (undefined1)(_DAT_0850020a >> 8);
  if (_DAT_0850020a == 0xffff) {
    DAT_2000188e = 0;
    DAT_2000188f = 0;
  }
  else if (200 < _DAT_0850020a) {
    DAT_2000188e = 200;
    DAT_2000188f = 0;
  }
  return;
}



/* ==== 0800846c FUN_0800846c ==== */

void FUN_0800846c(void)

{
  FUN_08006b60(0x850023c,&DAT_20001890,0x14);
  if ((((DAT_20001890 != 'K') || (DAT_20001891 != 'S')) || (DAT_20001892 != 'C')) &&
     (((FUN_08006b60(0x850023c,&DAT_20001890,0x14), DAT_20001890 != 'K' || (DAT_20001891 != 'S')) || (DAT_20001892 != 'C')))) {
    FUN_080032e0(&DAT_20001890,"KSC02AV0222D08***",0x14);
  }
  return;
}



/* ==== 080084e0 FUN_080084e0 ==== */

uint FUN_080084e0(uint param_1,undefined4 param_2)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007f98(2,0);
    if ((param_1 & 0x80) == 0) {
      FUN_08007f98(2,1);
    }
    else {
      FUN_08008194(2,1);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_0800fd7a(param_2);
    FUN_08008194(2,0);
    uVar3 = (uVar3 & 0x7f) * 2;
    iVar2 = FUN_08007fac(2);
    if (iVar2 != 0) {
      uVar3 = uVar3 + 1;
    }
    FUN_0800fd7a(param_2);
  }
  return uVar3;
}



/* ==== 08008548 FUN_08008548 ==== */

uint FUN_08008548(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
                    /* WARNING: Switch is manually overridden */
  switch((uint)*(byte *)(param_1 + 0x8008519) * 2) {
  case 0x18:
    iVar1 = 2000;
    break;
  case 0x1e:
    iVar1 = 0x9c4;
    break;
  case 0x22:
    iVar1 = 0xa28;
    break;
  case 0x28:
    iVar1 = 0xa8c;
    break;
  case 0x2e:
    iVar1 = 0xb54;
    break;
  case 0x32:
    iVar1 = 3000;
    break;
  case 0x38:
    iVar1 = 0xbea;
    break;
  case 0x3e:
    iVar1 = 0xc80;
    break;
  case 0x44:
    iVar1 = 0xdac;
    break;
  case 0x48:
    iVar1 = 4000;
    break;
  case 0x4e:
    iVar1 = 0x1068;
    break;
  case 0x52:
    iVar1 = 5000;
    break;
  case 0x56:
    iVar1 = 5000;
  }
  if ((param_2 < 0x31) || (0x35 < param_2)) {
    uVar2 = iVar1 << 1;
  }
  else {
    uVar2 = (param_2 + -0x30) * iVar1;
  }
  DAT_2000053c = FUN_0800344e(uVar2 * 100,10000);
  return uVar2 & 0xffff;
}



/* ==== 080085f8 FUN_080085f8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080085f8(void)

{
  ushort uVar1;
  undefined2 uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  undefined4 in_r3;
  
  if ((DAT_20001866 == '\x01') || (CONCAT11(DAT_20001868,DAT_20001867) == 0)) {
    if ((uint)((int)(uint)_DAT_200017f2 >> 2) < (uint)_DAT_200017eb) {
      iVar3 = FUN_0800344e((uint)_DAT_200017f2 * 9,10,(uint)_DAT_200017f2 * 8,DAT_200017f2,in_r3);
      if ((int)(uint)_DAT_200017eb < iVar3) {
        DAT_20001867 = (undefined1)_DAT_200017eb;
        DAT_20001868 = (undefined1)(_DAT_200017eb >> 8);
        uVar4 = FUN_080033a2(&DAT_2000186d);
        FUN_080033c4(uVar4,&DAT_20001869);
      }
    }
    DAT_20001871 = 0;
    DAT_20001872 = 0;
    DAT_20001866 = '\0';
  }
  else if ((0x9c4 < _DAT_200017eb) && (_DAT_200017eb < 9000)) {
    iVar3 = FUN_0800344e(_DAT_200017f2,1000,DAT_200017f3,DAT_200017f2,in_r3);
    if ((int)(iVar3 + (uint)_DAT_200017eb) < (int)(uint)CONCAT11(DAT_20001868,DAT_20001867)) {
      uVar5 = FUN_080033a2(&DAT_2000186d);
      iVar3 = FUN_080033a2(&DAT_20001869);
      if (iVar3 + 0x54600U < uVar5) {
        uVar1 = CONCAT11(DAT_20001868,DAT_20001867);
        uVar5 = (uint)_DAT_200017eb;
        iVar3 = FUN_080033a2(&DAT_2000186d);
        iVar6 = FUN_080033a2(&DAT_20001869);
        uVar4 = FUN_0800343a(iVar3 - iVar6,100);
        uVar2 = FUN_0800343a((uVar1 - uVar5) * 0x17a0,uVar4);
        DAT_20001871 = (undefined1)uVar2;
        DAT_20001872 = (undefined1)((ushort)uVar2 >> 8);
        DAT_20001873 = DAT_20001871;
        DAT_20001874 = DAT_20001872;
      }
    }
  }
  return;
}



/* ==== 08008788 vec-1_08008788 ==== */

void vec_1_08008788(void)

{
  FUN_0800ed74();
  FUN_0800f444();
  FUN_0800ed94();
  return;
}



/* ==== 08008798 FUN_08008798 ==== */

void FUN_08008798(void)

{
  DAT_20000858 = FUN_08004c68();
  return;
}



/* ==== 080087a8 FUN_080087a8 ==== */

void FUN_080087a8(void)

{
  disableIRQinterrupts();
  DAT_20000858 = FUN_08004c68();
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



/* ==== 08008820 FUN_08008820 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008820(ushort param_1)

{
  _DAT_40041db4 = _DAT_40041db4 | param_1;
  return;
}



/* ==== 08008830 FUN_08008830 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008830(ushort param_1)

{
  _DAT_400421b2 = _DAT_400421b2 | param_1;
  return;
}



/* ==== 08008840 FUN_08008840 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008840(ushort param_1)

{
  _DAT_400421b4 = _DAT_400421b4 | param_1;
  return;
}



/* ==== 08008850 FUN_08008850 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008850(int param_1,short param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 2;
  _DAT_400421b6 = 0xf0;
  FUN_08008840(param_1);
  if (param_1 == 1) {
    FUN_080072ac(0x1b);
    FUN_080096dc(0x1b);
    _DAT_40042190 = 0x8000;
    _DAT_40042318 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffe;
  }
  else if (param_1 == 2) {
    FUN_080072ac(0x1c);
    FUN_080096dc(0x1c);
    _DAT_40042192 = 0x8000;
    _DAT_4004231a = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffd;
  }
  else if (param_1 == 4) {
    FUN_080072ac(0x1d);
    FUN_080096dc(0x1d);
    _DAT_40042194 = 0x8000;
    _DAT_40042364 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffb;
  }
  else if (param_1 == 8) {
    FUN_080072ac(0x1e);
    FUN_080096dc(0x1e);
    _DAT_40042196 = 0x8000;
    _DAT_40042366 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfff7;
  }
  FUN_08008830(param_1);
  return;
}



/* ==== 08008944 FUN_08008944 ==== */

uint FUN_08008944(int param_1,int param_2)

{
  uint uVar1;
  
  if ((param_1 < 0x30) || (0x39 < param_1)) {
    if ((param_1 < 0x41) || (0x46 < param_1)) {
      if ((param_1 < 0x61) || (0x66 < param_1)) {
        uVar1 = 0;
      }
      else {
        uVar1 = param_1 - 0x57U & 0xff;
      }
    }
    else {
      uVar1 = param_1 - 0x37U & 0xff;
    }
  }
  else {
    uVar1 = param_1 - 0x30U & 0xff;
  }
  uVar1 = (uVar1 & 0xf) * 0x10;
  if ((param_2 < 0x30) || (0x39 < param_2)) {
    if ((param_2 < 0x41) || (0x46 < param_2)) {
      if ((0x60 < param_2) && (param_2 < 0x67)) {
        uVar1 = param_2 + -0x57 + uVar1 & 0xff;
      }
    }
    else {
      uVar1 = param_2 + -0x37 + uVar1 & 0xff;
    }
  }
  else {
    uVar1 = param_2 + -0x30 + uVar1 & 0xff;
  }
  return uVar1;
}



/* ==== 080089b8 FUN_080089b8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_080089b8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_18;
  
  local_18 = param_4;
  iVar1 = FUN_08008db8(param_1,param_2,&local_18);
  if (iVar1 == 0) {
    _DAT_40041014 = 3;
    _DAT_40041016 = _DAT_40041016 & 0xfff0 | (ushort)(byte)local_18;
    _DAT_40041110 = (ushort)local_18._1_1_ << 9;
    _DAT_40041112 = (ushort)local_18._1_1_ << 9;
    _DAT_40041012 = _DAT_40041012 | 3;
  }
  return iVar1;
}



/* ==== 08008a1c FUN_08008a1c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_08008a1c(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  undefined4 uVar2;
  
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
  uVar2 = FUN_080089b8(param_1,param_2);
  return uVar2;
}



/* ==== 08008b38 FUN_08008b38 ==== */

void FUN_08008b38(void)

{
  FUN_08007048(7);
  FUN_08007048(8);
  FUN_0800967c(7);
  FUN_0800967c(8);
  FUN_08007474(7);
  FUN_08007474(8);
  return;
}



/* ==== 08008b60 FUN_08008b60 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008b60(void)

{
  FUN_08007334(7);
  FUN_08007334(7);
  _DAT_40041014 = _DAT_40041014 | 3;
  _DAT_4004101a = _DAT_4004101a & 0xfffe;
  FUN_08007048(7);
  FUN_08007048(7);
  return;
}



/* ==== 08008b9c FUN_08008b9c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08008b9c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_18;
  
  local_18 = param_4;
  iVar1 = FUN_08008db8(param_1,param_2,&local_18);
  if (iVar1 == 0) {
    _DAT_40041214 = 3;
    _DAT_40041216 = (ushort)(byte)local_18;
    _DAT_40041310 = (ushort)local_18._1_1_ << 9;
    _DAT_40041312 = (ushort)local_18._1_1_ << 9;
    _DAT_40041212 = _DAT_40041212 | 3;
  }
  return iVar1;
}



/* ==== 08008bec FUN_08008bec ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_08008bec(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  undefined4 uVar2;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 8;
  _DAT_40041214 = _DAT_40041214 | 3;
  FUN_08007434(10);
  FUN_08007434(0xb);
  FUN_08007434(0xc);
  FUN_080071e0(10);
  FUN_080071e0(0xb);
  FUN_080071e0(0xc);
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
  uVar2 = FUN_08008b9c(param_1,param_2);
  FUN_08008d2c();
  return uVar2;
}



/* ==== 08008d2c FUN_08008d2c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008d2c(void)

{
  _DAT_40041218 = _DAT_40041218 | 1;
  _DAT_4004121a = _DAT_4004121a | 1;
  _DAT_40041212 = _DAT_40041212 | 3;
  FUN_080071e0(10);
  FUN_080071e0(0xb);
  FUN_080096c4(10);
  FUN_080096c4(0xb);
  FUN_08007534(10);
  FUN_08007534(0xb);
  return;
}



/* ==== 08008d7c FUN_08008d7c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008d7c(void)

{
  FUN_08007434(10);
  FUN_08007434(0xb);
  _DAT_40041214 = _DAT_40041214 | 3;
  _DAT_4004121a = _DAT_4004121a & 0xfffe;
  FUN_080071e0(10);
  FUN_080071e0(0xb);
  return;
}



/* ==== 08008db8 FUN_08008db8 ==== */

undefined4 FUN_08008db8(undefined4 param_1,undefined4 param_2,undefined1 *param_3)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  uVar4 = 0;
  do {
    if (0xf < uVar4) {
      return 0x80;
    }
    uVar1 = FUN_0800343a(param_1,(&DAT_080121aa)[uVar4]);
    for (uVar5 = 2; uVar5 < 0x80; uVar5 = uVar5 + 1 & 0xff) {
      uVar2 = FUN_0800343a(uVar1,uVar5 + 1);
      iVar3 = FUN_0800343a((uVar2 >> 1) * 10000,param_2);
      iVar3 = iVar3 + -10000;
      if (iVar3 < 0) {
        iVar3 = -iVar3;
      }
      if (iVar3 < 0x14) {
        *param_3 = (char)uVar4;
        param_3[1] = (char)uVar5;
        return 0;
      }
    }
    uVar4 = uVar4 + 1 & 0xff;
  } while( true );
}



/* ==== 08008e30 FUN_08008e30 ==== */

void FUN_08008e30(void)

{
  if (DAT_200007f0 != 0) {
    if (DAT_2000069a < DAT_200007f0) {
      DAT_2000069a = DAT_200007f0;
    }
    if (DAT_200007f0 + 4 < (uint)DAT_2000069a) {
      DAT_20000696 = DAT_20000696 + 1;
      FUN_080094e4(&DAT_20002ba2,DAT_200007f0);
      DAT_2000069a = 0;
      DAT_200007f0 = 0;
    }
    else {
      DAT_2000069a = DAT_2000069a + 1;
    }
  }
  return;
}



/* ==== 08008e98 FUN_08008e98 ==== */

void FUN_08008e98(void)

{
  if (DAT_200007f2 != 0) {
    if (DAT_2000068c < DAT_200007f2) {
      DAT_2000068c = DAT_200007f2;
    }
    if (DAT_200007f2 + 4 < (uint)DAT_2000068c) {
      DAT_20000690 = DAT_20000690 + 1;
      FUN_08009554(&DAT_20002da2,DAT_200007f2);
      DAT_2000068c = 0;
      DAT_200007f2 = 0;
    }
    else {
      DAT_2000068c = DAT_2000068c + 1;
    }
  }
  return;
}



/* ==== 08008f00 FUN_08008f00 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008f00(undefined4 param_1,char *param_2,int param_3)

{
  undefined1 uVar1;
  char cVar2;
  undefined2 uVar3;
  int iVar4;
  int iVar5;
  int extraout_r1;
  uint uVar6;
  bool bVar7;
  undefined1 auStack_a4 [64];
  char local_64 [64];
  ushort local_24 [2];
  undefined4 uStack_20;
  char *pcStack_1c;
  int local_18;
  
  uStack_20 = param_1;
  pcStack_1c = param_2;
  local_18 = param_3;
  FUN_0800339e(local_64,0x40);
  FUN_0800339e(auStack_a4,0x40);
  if (local_18 < 2) {
    return;
  }
  if (*param_2 != '~') {
    return;
  }
  FUN_08008944(param_2[1],param_2[2]);
  uVar1 = FUN_08008944(param_2[3],param_2[4]);
  FUN_08008944(param_2[5],param_2[6]);
  iVar4 = FUN_08008944(param_2[7],param_2[8]);
  iVar5 = FUN_0800c304(local_24,param_2);
  if (iVar5 == 0) {
    return;
  }
  DAT_2000053b = DAT_2000053b + '\x01';
  DAT_20000538 = (undefined1)iVar4;
  DAT_20000539 = (undefined1)param_1;
  DAT_20001886 = 200;
  DAT_2000053a = uVar1;
  for (uVar6 = 0; (int)uVar6 < (int)((uint)local_24[0] + ((int)(uint)local_24[0] >> 6) * -0x40); uVar6 = uVar6 + 1 & 0xffff) {
    cVar2 = FUN_08008944(param_2[uVar6 * 2 + 0xd],param_2[uVar6 * 2 + 0xe]);
    local_64[uVar6] = cVar2;
  }
  if (iVar4 == 0xb9) goto LAB_08009460;
  if (iVar4 < 0xba) {
    if (iVar4 == 0xa4) goto LAB_08009414;
    if (iVar4 < 0xa5) {
      if (iVar4 == 0x99) {
        FUN_0800645c(param_1,0x99,auStack_a4,0);
        return;
      }
      if (iVar4 < 0x9a) {
        if (iVar4 == 0x3d) {
          uVar6 = FUN_080033a2(&DAT_2000187a);
          if (uVar6 < 0x65) {
            return;
          }
          FUN_0800ce24();
          return;
        }
        if (iVar4 < 0x3e) {
          if (iVar4 == 0x31) goto LAB_080094a8;
          if (iVar4 == 0x32) goto LAB_08009460;
          if (iVar4 == 0x33) goto LAB_080094a8;
          bVar7 = iVar4 == 0x35;
        }
        else {
          if (iVar4 == 0x42) {
            if ((DAT_20001863 == 0) || (iVar4 = FUN_080042fc(), iVar4 != 1)) {
              FUN_08004ea0(param_1);
              return;
            }
            return;
          }
          if (iVar4 == 0x44) {
            if (DAT_20001863 != 0) {
              DAT_20001863 = DAT_20001863 - 1;
              FUN_0800344e(DAT_20001863,10);
              if (extraout_r1 != 2) {
                iVar4 = FUN_080042fc();
                if (iVar4 != 0) {
                  if (DAT_20001863 < 0x14) {
                    DAT_20001863 = 200;
                    return;
                  }
                  return;
                }
                if (10 < DAT_20001863) {
                  DAT_20001863 = 10;
                }
              }
            }
            if (local_64[1] == '\x01') {
              DAT_20001832 = 0;
              DAT_20001833 = 0;
            }
            else {
              DAT_20001832 = 0xe8;
              DAT_20001833 = 3;
            }
            FUN_080051d0(param_1);
            return;
          }
          if (iVar4 == 0x8c) goto LAB_080094a8;
          bVar7 = false;
          if (iVar4 == 0x93) {
            return;
          }
        }
        if (!bVar7) {
          return;
        }
      }
      else {
                    /* WARNING: Switch is manually overridden */
        switch((uint)*(byte *)(iVar4 + 0x8008f5a) * 2) {
        case 0xb2:
          goto LAB_08008f1e;
        case 0x1bc:
          break;
        case 0x1be:
          goto LAB_08009414;
        case 0x1c0:
          break;
        case 0x1c2:
          break;
        case 0x1c4:
          if (local_64[0] != '\0') {
            DAT_2000184a = 0;
            DAT_2000184b = 10;
            DAT_2000184c = 0;
          }
          FUN_0800645c(param_1,0x9d,auStack_a4,0);
          return;
        case 0x1c6:
          if (local_64[0] != '\0') {
            DAT_2000184a = 1;
            DAT_2000184b = 10;
            DAT_2000184c = 0;
          }
          FUN_0800645c(param_1,0x9c,auStack_a4,0);
          return;
        case 0x1c8:
          if (local_64[0] == '\0') {
            DAT_20001844 = 0x78;
            DAT_20001845 = 1;
            FUN_0800ac80(1);
          }
          else {
            DAT_20001845 = 0x78;
            DAT_20001844 = 1;
            FUN_0800ac80(0);
          }
          FUN_0800645c(param_1,0x9b,auStack_a4,0);
          return;
        case 0x1ca:
          if (local_64[0] == '\0') {
            DAT_20001842 = 0x78;
            DAT_20001843 = 1;
            FUN_0800ac70(1);
          }
          else {
            DAT_20001843 = 0x78;
            DAT_20001842 = 1;
            FUN_0800ac70(0);
          }
          FUN_0800645c(param_1,0x9a,auStack_a4,0);
          return;
        }
      }
      goto LAB_08009460;
    }
                    /* WARNING: Switch is manually overridden */
    switch((uint)*(byte *)(iVar4 + 0x8008f62) * 2) {
    case 0x9e:
LAB_08008f1e:
      return;
    case 0x1b8:
      goto LAB_08009460;
    case 0x1ba:
      goto LAB_08009460;
    case 0x1bc:
      goto LAB_08009414;
    case 0x1be:
      goto LAB_08009414;
    case 0x1c0:
      break;
    case 0x1c2:
      goto LAB_08009460;
    case 0x1c4:
      goto LAB_08009460;
    case 0x1c6:
      goto LAB_08009460;
    case 0x1c8:
      goto LAB_08009414;
    case 0x1ca:
      goto LAB_08009414;
    case 0x1cc:
      break;
    case 0x1ce:
      break;
    case 0x1d0:
      break;
    case 0x1d2:
      break;
    case 0x1d4:
      break;
    case 0x1d6:
      goto LAB_08009414;
    case 0x1d8:
      break;
    case 0x1da:
    }
LAB_080094a8:
    iVar4 = FUN_0800532c(iVar4,local_64,auStack_a4,local_24[0]);
    FUN_0800645c(param_1,0,auStack_a4,iVar4 + ((int)(((uint)(iVar4 >> 0x1f) >> 0x1a) + iVar4) >> 6) * -0x40 & 0xff);
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((uint)*(byte *)(iVar4 + 0x8008f6e) * 2) {
  case 0x48:
    if ((((local_64[0] == 'U') && (local_64[1] == 'I')) && (local_64[2] == 'D')) && (local_64[3] == '?')) {
      FUN_08005168(param_1);
    }
    else {
      FUN_080051ac(param_1);
    }
    DAT_20001866 = 1;
    return;
  case 0x7e:
    goto LAB_08008f1e;
  case 0x90:
    for (uVar6 = 0; uVar6 < 0x14; uVar6 = uVar6 + 1 & 0xff) {
      auStack_a4[uVar6] = (&DAT_20001890)[uVar6];
    }
    FUN_0800645c(param_1,0xc2,auStack_a4,0x14);
    return;
  case 0x158:
    for (uVar6 = 0; uVar6 < 0x14; uVar6 = uVar6 + 1 & 0xffff) {
      cVar2 = local_64[uVar6];
      (&DAT_200020ec)[uVar6] = cVar2;
      (&DAT_20001890)[uVar6] = cVar2;
    }
    if (DAT_20001890 != 'K') {
      return;
    }
    if (DAT_20001891 != 'S') {
      return;
    }
    if (DAT_20001892 == 'C') {
      DAT_2000188a = 1;
      FUN_0800645c(param_1,0xc3,auStack_a4,0);
      _DAT_200017f2 = FUN_08008548(DAT_20001896,DAT_20001898);
      iVar4 = FUN_080033a2(&DAT_20002230);
      uVar3 = FUN_0800fb04(_DAT_200017f2,iVar4 + (uint)CONCAT11(DAT_2000188f,DAT_2000188e));
      DAT_200017ee = (char)uVar3;
      DAT_200017ef = (char)((ushort)uVar3 >> 8);
      return;
    }
    return;
  case 0x1bc:
    if (local_64[0] == -0x20) {
      FUN_0800af10();
      FUN_08010aa8();
      DAT_20001848 = 0;
      DAT_20001866 = 1;
      FUN_0800645c(param_1,0xff,auStack_a4,0);
      return;
    }
    if (local_64[0] == 'P') {
      FUN_0800ce24();
      return;
    }
    return;
  case 0x1be:
    break;
  case 0x1c0:
    break;
  case 0x1c2:
    break;
  case 0x1c4:
    break;
  case 0x1c6:
    break;
  case 0x1c8:
    break;
  case 0x1ca:
    break;
  case 0x1cc:
    break;
  case 0x1ce:
    break;
  case 0x1d0:
    break;
  case 0x1d2:
    break;
  case 0x1d4:
    break;
  case 0x1d6:
    break;
  case 0x1d8:
    break;
  case 0x1da:
    break;
  case 0x1dc:
    break;
  case 0x1de:
    break;
  case 0x1e0:
    break;
  case 0x1e2:
    break;
  case 0x1e4:
    break;
  case 0x1e6:
    break;
  case 0x1e8:
    break;
  case 0x1ea:
    break;
  case 0x1ec:
    break;
  case 0x1ee:
    goto LAB_080094a8;
  case 0x1f0:
    goto LAB_080094a8;
  case 0x1f2:
    goto LAB_08009460;
  case 500:
    goto LAB_08009460;
  case 0x1f6:
    goto LAB_080094a8;
  case 0x1f8:
    goto LAB_08009460;
  case 0x1fa:
    goto LAB_08009460;
  case 0x1fc:
LAB_08009460:
    iVar4 = FUN_08005604(iVar4,local_64,auStack_a4,local_24[0]);
    FUN_0800645c(param_1,0,auStack_a4,iVar4 + ((int)(((uint)(iVar4 >> 0x1f) >> 0x1a) + iVar4) >> 6) * -0x40 & 0xff);
    return;
  }
LAB_08009414:
  iVar4 = FUN_08005a2c(iVar4,local_64,auStack_a4,local_24[0]);
  FUN_0800645c(param_1,0,auStack_a4,iVar4 + ((int)(((uint)(iVar4 >> 0x1f) >> 0x1a) + iVar4) >> 6) * -0x40 & 0xff);
  return;
}



/* ==== 080094e4 FUN_080094e4 ==== */

int FUN_080094e4(char *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (param_2 < 2) {
    iVar1 = 0;
  }
  else if (param_1[1] == '~') {
    iVar2 = FUN_08008944(param_1[2],param_1[3],param_3,param_4,param_4);
    iVar3 = FUN_08008944(param_1[4],param_1[5]);
    iVar4 = FUN_08008944(param_1[6],param_1[7]);
    iVar1 = iVar4;
    if (((iVar2 == 0x25) && (iVar1 = iVar3, iVar3 == 2)) && (iVar4 == 0x46)) {
      if (*param_1 == -0x5b) {
        FUN_08008f00(1,param_1 + 1,param_2 - 1U & 0xffff);
      }
      else if (*param_1 == -0x56) {
        func_0x08004c10(param_1 + 1,param_2 - 1U & 0xffff);
      }
      iVar1 = 0;
    }
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}



/* ==== 08009554 FUN_08009554 ==== */

undefined4 FUN_08009554(char *param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined1 auStack_30 [15];
  undefined1 local_21;
  int local_18;
  
  if (param_2 < 2) {
    uVar1 = 0;
  }
  else if (*param_1 == '~') {
    iVar2 = FUN_08008944(param_1[1],param_1[2]);
    local_18 = FUN_08008944(param_1[3],param_1[4]);
    iVar3 = FUN_08008944(param_1[5],param_1[6]);
    if (((iVar2 == 0x25) && (local_18 == 2)) && (iVar3 == 0x46)) {
      FUN_08004b50(param_1,param_2);
      uVar1 = 0;
    }
    else {
      uVar1 = FUN_08008f00(0,param_1,param_2);
    }
  }
  else {
    if (((*param_1 == -0x56) && (param_1[1] == 'U')) && (param_1[2] == 'a')) {
      local_21 = 0x30;
      FUN_0800645c(0,0x3d,auStack_30,0x10);
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 080095dc FUN_080095dc ==== */

void FUN_080095dc(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_08008a1c(DAT_20000858,param_1);
  FUN_08008b38();
  if (iVar1 != 0x80) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08009600 FUN_08009600 ==== */

void FUN_08009600(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_08008bec(DAT_20000858,param_1);
  if (iVar1 != 0x80) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08009620 FUN_08009620 ==== */

void FUN_08009620(void)

{
  DAT_40021001 = 0xac;
  return;
}



/* ==== 0800962c FUN_0800962c ==== */

bool FUN_0800962c(int param_1)

{
  bool bVar1;
  
  bVar1 = param_1 - 1U < 0x1000000;
  if (bVar1) {
    DAT_e000e014 = param_1 + -1;
    DAT_e000ed20._3_1_ = 0xff;
    DAT_e000e018 = 0;
    DAT_e000e010 = 7;
  }
  return !bVar1;
}



/* ==== 0800967c FUN_0800967c ==== */

void FUN_0800967c(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08009694 FUN_08009694 ==== */

void FUN_08009694(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 080096ac FUN_080096ac ==== */

void FUN_080096ac(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 080096c4 FUN_080096c4 ==== */

void FUN_080096c4(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 080096dc FUN_080096dc ==== */

void FUN_080096dc(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 080096f4 FUN_080096f4 ==== */

int FUN_080096f4(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_1 != 0) {
    if ((param_1 & 0xff) == 0) {
      if ((param_1 & 0xff00) == 0) {
        if ((param_1 & 0xff0000) == 0) {
          iVar1 = (byte)(&DAT_080121ca)[param_1 >> 0x18] + 0x19;
        }
        else {
          iVar1 = (byte)(&DAT_080121ca)[(int)(param_1 & 0xff0000) >> 0x10] + 0x11;
        }
      }
      else {
        iVar1 = (byte)(&DAT_080121ca)[(int)(param_1 & 0xff00) >> 8] + 9;
      }
    }
    else {
      iVar1 = (byte)(&DAT_080121ca)[param_1 & 0xff] + 1;
    }
  }
  return iVar1;
}



/* ==== 08009764 FUN_08009764 ==== */

longlong FUN_08009764(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6,undefined1 param_7,
                     undefined4 param_8)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = param_1 + 0x14;
  *(int *)(param_1 + 0x18) = iVar1;
  *(int *)iVar1 = iVar1;
  *(undefined4 *)(param_1 + 0x20) = param_3;
  *(undefined4 *)(param_1 + 0x24) = param_4;
  *(undefined4 *)(param_1 + 0x28) = param_5;
  *(undefined4 *)(param_1 + 0x2c) = param_6;
  FUN_0800edfe(*(undefined4 *)(param_1 + 0x28),0x23,*(undefined4 *)(param_1 + 0x2c),param_4,param_2,param_3,param_4);
  uVar2 = FUN_0800ed34(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24),*(int *)(param_1 + 0x28) + *(int *)(param_1 + 0x2c) + -4,
                       &LAB_0800f114_1,*(undefined4 *)(param_1 + 0x20));
  *(undefined4 *)(param_1 + 0x1c) = uVar2;
  *(undefined1 *)(param_1 + 0x36) = param_7;
  *(undefined1 *)(param_1 + 0x35) = param_7;
  *(undefined4 *)(param_1 + 0x38) = 0;
  *(undefined4 *)(param_1 + 0x3c) = param_8;
  *(undefined4 *)(param_1 + 0x40) = param_8;
  *(undefined4 *)(param_1 + 0x30) = 0;
  *(undefined1 *)(param_1 + 0x34) = 0;
  *(undefined4 *)(param_1 + 0x70) = 0;
  *(undefined4 *)(param_1 + 0x74) = 0;
  uVar3 = 0;
  FUN_0800f550(param_1 + 0x44,param_1,0x800f3b5,param_1,0,0);
  return (ulonglong)uVar3 << 0x20;
}



/* ==== 080097ec FUN_080097ec ==== */

void FUN_080097ec(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 9) = param_5;
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
  *(undefined4 *)(param_1 + 0x1c) = param_2;
  *(undefined4 *)(param_1 + 0x20) = param_3;
  *(undefined4 *)(param_1 + 0x28) = 0;
  *(undefined4 *)(param_1 + 0x24) = param_4;
  for (iVar1 = 0; iVar1 < 1; iVar1 = iVar1 + 1) {
    FUN_0800edba(iVar1 * 8 + param_1 + 0x14);
  }
  return;
}



/* ==== 08009828 FUN_08009828 ==== */

void FUN_08009828(int param_1)

{
  int *piVar1;
  int iVar2;
  
  for (iVar2 = 0; iVar2 < 1; iVar2 = iVar2 + 1) {
    piVar1 = (int *)(iVar2 * 8 + param_1 + 0x14);
    *(int *)(*piVar1 + 4) = piVar1[1];
    *(int *)piVar1[1] = *piVar1;
    piVar1[1] = (int)piVar1;
    *piVar1 = (int)piVar1;
  }
  return;
}



/* ==== 08009858 FUN_08009858 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08009858(short param_1)

{
  short sVar1;
  
  sVar1 = FUN_0800344e((short)(_DAT_08500c6c - param_1) * 0x3c,(int)_DAT_08500c6c - (int)_DAT_08500c68);
  return (int)(short)(sVar1 + 0x19);
}



/* ==== 08009884 FUN_08009884 ==== */

undefined2 FUN_08009884(void)

{
  undefined2 uVar1;
  
  DAT_2000200c = FUN_08003710(0,10,&DAT_20001fa8);
  uVar1 = FUN_0800343a(DAT_2000200c * 0x3d,0x66d);
  return uVar1;
}



/* ==== 080098b4 FUN_080098b4 ==== */

void FUN_080098b4(void)

{
  FUN_08003790();
  return;
}



/* ==== 080098bc vec22_080098bc ==== */

/* WARNING: Removing unreachable block (ram,0x080098de) */
/* WARNING: Removing unreachable block (ram,0x080098e2) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec22_080098bc(void)

{
  DAT_40006058 = 0;
  *DAT_2000069c = DAT_4004500f;
  DAT_2000069c = DAT_2000069c + 1;
  *DAT_200006a0 = _DAT_4004500e;
  DAT_200006a0 = DAT_200006a0 + 1;
  DAT_200006a4 = DAT_200006a4 + 1;
  DAT_200006a8 = FUN_08009858((int)_DAT_4004500e);
  return;
}



/* ==== 08009958 FUN_08009958 ==== */

void FUN_08009958(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  
  if (DAT_200005e0 == '\0') {
    DAT_2000200c = FUN_08003710(0,10,&DAT_20001fa8);
    DAT_20002010 = FUN_08003710(1,10,&DAT_20001fbc);
    DAT_20002014 = FUN_08003710(2,10,&DAT_20001fd0);
    DAT_20002018 = FUN_08003710(0x81,10,&DAT_20001fe4);
    DAT_2000201c = FUN_08003710(0x1a,10,&DAT_20001ff8);
    DAT_200005ae = FUN_0800343a(DAT_2000200c * 0x17d2,DAT_20002018);
    sVar1 = FUN_0800dd88(DAT_20002010);
    DAT_200005b0 = sVar1 + -4;
    sVar1 = FUN_0800dd88(DAT_20002014);
    DAT_200005b2 = sVar1 + -5;
    sVar2 = (DAT_200005b0 + 0x111) * 10;
    DAT_200017df = (undefined1)sVar2;
    DAT_200017e0 = (undefined1)((ushort)sVar2 >> 8);
    sVar1 = (sVar1 + 0x10c) * 10;
    DAT_200017e1 = (undefined1)sVar1;
    DAT_200017e2 = (undefined1)((ushort)sVar1 >> 8);
    DAT_200017a0 = (undefined1)DAT_200005b0;
    DAT_200017a1 = (undefined1)((ushort)DAT_200005b0 >> 8);
    DAT_200017a2 = (undefined1)DAT_200005b2;
    DAT_200017a3 = (undefined1)((ushort)DAT_200005b2 >> 8);
    uVar3 = FUN_0800343a(DAT_2000200c << 4,0x36);
    DAT_2000182d = (undefined1)uVar3;
    DAT_2000182e = (undefined1)((ushort)uVar3 >> 8);
    uVar3 = FUN_0800343a(DAT_2000201c << 4,0x32);
    DAT_2000182f = (undefined1)uVar3;
    DAT_20001830 = (undefined1)((ushort)uVar3 >> 8);
  }
  else {
    DAT_2000200c = FUN_08003710(0,10,&DAT_20001fa8);
    DAT_20002010 = FUN_08003710(1,10,&DAT_20001fbc);
    DAT_20002014 = FUN_08003710(2,10,&DAT_20001fd0);
    DAT_20002018 = FUN_08003710(0x81,10,&DAT_20001fe4);
    DAT_200005ae = FUN_0800343a(DAT_2000200c * 0x17d2,DAT_20002018);
    sVar1 = FUN_0800dd88(DAT_20002010);
    DAT_200005b0 = sVar1 + -4;
    sVar1 = FUN_0800dd88(DAT_20002014);
    DAT_200005b2 = sVar1 + -5;
    sVar2 = (DAT_200005b0 + 0x111) * 10;
    DAT_200017df = (undefined1)sVar2;
    DAT_200017e0 = (undefined1)((ushort)sVar2 >> 8);
    sVar1 = (sVar1 + 0x10c) * 10;
    DAT_200017e1 = (undefined1)sVar1;
    DAT_200017e2 = (undefined1)((ushort)sVar1 >> 8);
    DAT_200017a0 = (undefined1)DAT_200005b0;
    DAT_200017a1 = (undefined1)((ushort)DAT_200005b0 >> 8);
    DAT_200017a2 = (undefined1)DAT_200005b2;
    DAT_200017a3 = (undefined1)((ushort)DAT_200005b2 >> 8);
    DAT_20001831 = FUN_0800344e(DAT_200005ae,100);
    DAT_2000182f = 0;
    DAT_20001830 = 0;
    DAT_2000182d = 0;
    DAT_2000182e = 0;
  }
  return;
}



/* ==== 08009b64 FUN_08009b64 ==== */

void FUN_08009b64(void)

{
  byte bVar1;
  
  FUN_08003830();
  FUN_0800381c();
  DAT_40045000 = 0;
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 & 0xfe;
  return;
}



/* ==== 08009b8c FUN_08009b8c ==== */

void FUN_08009b8c(void)

{
  FUN_08003790();
  return;
}



/* ==== 08009b94 FUN_08009b94 ==== */

void FUN_08009b94(undefined1 param_1,undefined2 param_2,undefined4 param_3,undefined4 param_4,undefined2 param_5,undefined2 param_6)

{
  DAT_200024cd = (undefined1)param_3;
  DAT_200024d0 = (undefined2)param_4;
  DAT_200024d2 = param_5;
  DAT_200024d4 = param_6;
  DAT_200024cc = param_1;
  DAT_200024ce = param_2;
  FUN_08009bcc(3,6,param_3,param_4,param_4);
  DAT_200005ee = 1;
  return;
}



/* ==== 08009bcc FUN_08009bcc ==== */

/* WARNING: Removing unreachable block (ram,0x08009f78) */
/* WARNING: Removing unreachable block (ram,0x08009d56) */
/* WARNING: Removing unreachable block (ram,0x08009d5a) */
/* WARNING: Removing unreachable block (ram,0x08009d5c) */
/* WARNING: Removing unreachable block (ram,0x08009d60) */
/* WARNING: Removing unreachable block (ram,0x08009d62) */
/* WARNING: Removing unreachable block (ram,0x08009f1a) */
/* WARNING: Removing unreachable block (ram,0x08009f1e) */
/* WARNING: Removing unreachable block (ram,0x08009f20) */
/* WARNING: Removing unreachable block (ram,0x08009e06) */

undefined4 FUN_08009bcc(int param_1,int param_2)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  byte bVar4;
  uint uVar5;
  ushort uVar6;
  uint uVar7;
  ushort local_30 [4];
  uint local_28;
  uint local_24;
  undefined2 local_20;
  undefined1 uStack_1e;
  undefined1 uStack_1d;
  uint local_1c;
  undefined4 local_18;
  
  uVar1 = (undefined1)param_2;
  if (DAT_200005e0 == '\0') {
    if ((param_1 == 1) || (param_1 == 3)) {
      local_1c = 0;
      local_18 = 0;
      uVar5 = (uint)DAT_200024cc;
      uVar7 = (uint)DAT_200024cd;
      local_24 = (uint)DAT_200024ce;
      local_28 = (uint)DAT_200024d0;
      if (0xfc < uVar5) {
        uVar5 = 0xfc;
      }
      if (0xfc < uVar7) {
        uVar7 = 0xfc;
      }
      if (0x3fc < local_24) {
        local_24 = 0x3fc;
      }
      if (0x3fc < local_28) {
        local_28 = 0x3fc;
      }
      DAT_200024d6 = (char)((int)uVar5 >> 2) + 0x40;
      DAT_200024d7 = (char)((int)uVar7 >> 2) + 0x40;
      local_20 = CONCAT11(DAT_200024d7,DAT_200024d6);
      DAT_200024d8 = (undefined1)((local_24 & 0x3ff) >> 2);
      DAT_200024d9 = (undefined1)((local_28 & 0x3ff) >> 2);
      _local_20 = CONCAT13(DAT_200024d9,CONCAT12(DAT_200024d8,local_20));
      if (param_2 != 0) {
        DAT_200024dd = uVar1;
      }
      FUN_08003d1e(0,0x5e,&local_20,4);
    }
    if ((param_1 == 2) || (param_1 == 3)) {
      _local_20 = 0;
      local_1c = 0;
      local_18 = 0;
      uVar5 = (uint)DAT_200024d4;
      uVar6 = DAT_200024d2;
      if (0x276 < DAT_200024d2) {
        uVar6 = 0x276;
      }
      if (0x7f0 < uVar5) {
        uVar5 = 0x7f0;
      }
      cVar3 = FUN_0800344e(uVar6,10);
      DAT_200024da = cVar3 + 0x40;
      DAT_200024db = (char)((int)uVar5 >> 3) + '\x01';
      local_20 = CONCAT11(DAT_200024db,DAT_200024da);
      if (param_2 != 0) {
        DAT_200024de = uVar1;
      }
      FUN_08003d1e(0,0x62,&local_20,2);
    }
  }
  else {
    if ((param_1 == 1) || (param_1 == 3)) {
      local_18 = 4;
      local_1c = 4;
      FUN_08003150(local_30,&DAT_08012064,0x14);
      uVar5 = (uint)DAT_200024cc;
      uVar7 = (uint)DAT_200024cd;
      local_18 = (uint)DAT_200024ce;
      local_1c = (uint)DAT_200024d0;
      DAT_2000246c = (DAT_2000246c & 0x7f) + 0x80;
      if (0x5a < uVar5) {
        uVar5 = 0x5a;
      }
      if (0x5a < uVar7) {
        uVar7 = 0x5a;
      }
      bVar4 = FUN_0800344e(uVar5 * 10 + -0x2c,0x39);
      DAT_2000246d = bVar4 & 0xf | DAT_2000246d & 0xf0;
      bVar4 = FUN_0800344e(uVar7 * 10 + -0x2c,0x39);
      if (0x1400 < (int)local_18) {
        local_18 = 0x1400;
      }
      if (0x1400 < (int)local_1c) {
        local_1c = 0x1400;
      }
      for (uVar5 = 0; uVar5 < 8; uVar5 = uVar5 + 1 & 0xff) {
        if (((int)(uint)local_30[uVar5] <= (int)local_18) && ((int)local_18 <= (int)(uint)local_30[uVar5 + 1])) {
          DAT_2000246d = DAT_2000246d & 0x8f | (byte)((uVar5 & 7) << 4);
          break;
        }
      }
      for (uVar5 = 0; bVar2 = bVar4 & 0xf | DAT_2000246c & 0xf0, uVar5 < 8; uVar5 = uVar5 + 1 & 0xff) {
        if (((int)(uint)local_30[uVar5] <= (int)local_1c) && ((int)local_1c <= (int)(uint)local_30[uVar5 + 1])) {
          bVar2 = bVar4 & 0xf | DAT_2000246c & 0x80 | (byte)((uVar5 & 7) << 4);
          break;
        }
      }
      DAT_2000246c = bVar2;
      DAT_200024d6 = DAT_2000246d & 0xf;
      DAT_200024d7 = DAT_2000246c & 0xf;
      DAT_200024d8 = (undefined1)((DAT_2000246d & 0x7f) >> 4);
      DAT_200024d9 = (undefined1)((DAT_2000246c & 0x7f) >> 4);
      if (param_2 != 0) {
        DAT_200024dd = uVar1;
      }
    }
    if ((param_1 == 2) || (param_1 == 3)) {
      _local_20 = 0x1c20000;
      local_1c = 0x4e202bc;
      local_18 = 0x10640;
      uVar5 = (uint)DAT_200024d2;
      uVar6 = DAT_200024d4;
      if (0x640 < DAT_200024d4) {
        uVar6 = 0x640;
      }
      DAT_2000246c = (DAT_2000246c & 0x7f) + 0x80;
      if (0xbe < uVar5) {
        uVar5 = 0xbe;
      }
      bVar4 = FUN_0800344e(uVar5 * 10 + -0xbc,0x72,10,local_30 + 0xe);
      DAT_2000246e = bVar4 & 0xf | DAT_2000246e & 0xf0;
      for (uVar5 = 0; uVar5 < 4; uVar5 = uVar5 + 1 & 0xff) {
        if (((ushort)(&local_20)[uVar5] <= uVar6) && (uVar6 <= (ushort)(&local_20)[uVar5 + 1])) {
          DAT_2000246e = DAT_2000246e & 0xcf | (byte)((uVar5 & 3) << 4);
        }
      }
      DAT_200024da = DAT_2000246e & 0xf;
      DAT_200024db = (char)((DAT_2000246e & 0x3f) >> 4);
      if (param_2 != 0) {
        DAT_200024de = uVar1;
      }
    }
    FUN_0800da48(1,&DAT_2000246c,8);
  }
  return 1;
}



/* ==== 08009ffc FUN_08009ffc ==== */

bool FUN_08009ffc(void)

{
  bool bVar1;
  
  if (DAT_200005e0 == '\0') {
    bVar1 = DAT_20002544 == DAT_200024d8 && (DAT_20002543 == DAT_200024d7 && DAT_20002542 == DAT_200024d6);
    if (DAT_20002545 != DAT_200024d9) {
      bVar1 = false;
    }
  }
  else {
    bVar1 = (DAT_200024ad & 0x7f) >> 4 == (uint)DAT_200024d8 && ((DAT_200024ac & 0xf) == DAT_200024d7 && (DAT_200024ad & 0xf) == DAT_200024d6);
    if ((DAT_200024ac & 0x7f) >> 4 != (uint)DAT_200024d9) {
      bVar1 = false;
    }
  }
  return bVar1;
}



/* ==== 0800a0a0 FUN_0800a0a0 ==== */

void FUN_0800a0a0(undefined1 param_1,undefined2 param_2,undefined4 param_3,undefined4 param_4)

{
  DAT_200024cd = (undefined1)param_3;
  DAT_200024d0 = (undefined2)param_4;
  DAT_200024cc = param_1;
  DAT_200024ce = param_2;
  FUN_08009bcc(1,6,param_3,param_4,param_4);
  DAT_200005ee = 1;
  return;
}



/* ==== 0800a0cc FUN_0800a0cc ==== */

bool FUN_0800a0cc(void)

{
  bool bVar1;
  
  if (DAT_200005e0 == '\0') {
    bVar1 = DAT_20002546 == DAT_200024da;
    if (DAT_20002547 != DAT_200024db) {
      bVar1 = false;
    }
  }
  else {
    bVar1 = (DAT_200024ae & 0xf) == DAT_200024da;
    if ((DAT_200024ae & 0x3f) >> 4 != (uint)DAT_200024db) {
      bVar1 = false;
    }
  }
  return bVar1;
}



/* ==== 0800a12c FUN_0800a12c ==== */

void FUN_0800a12c(undefined2 param_1,undefined2 param_2)

{
  DAT_200024d2 = param_1;
  DAT_200024d4 = param_2;
  FUN_08009bcc(2,6);
  DAT_200005ee = 1;
  return;
}



/* ==== 0800a150 FUN_0800a150 ==== */

void FUN_0800a150(void)

{
  if ((DAT_200005e0 != '\0') &&
     (((((DAT_2000248d & 0x3f) != 0 || ((DAT_20002495 & 0x3f) != 0)) || ((DAT_2000249d & 0x3f) != 0)) || ((DAT_200024a5 & 0x3f) != 0)))) {
    DAT_2000244d = DAT_2000244d & 0xc0;
    DAT_20002455 = DAT_20002455 & 0xc0;
    DAT_2000245d = DAT_2000245d & 0xc0;
    DAT_20002465 = DAT_20002465 & 0xc0;
    FUN_0800da48(0,&DAT_2000244c,0x20);
  }
  return;
}



/* ==== 0800a1cc FUN_0800a1cc ==== */

void FUN_0800a1cc(uint param_1,uint param_2)

{
  DAT_20000650 = param_1;
  if (param_1 < 35000) {
    DAT_20000650 = 35000;
  }
  DAT_20000654 = param_2;
  if (param_2 < 10) {
    DAT_20000654 = 10;
  }
  return;
}



/* ==== 0800a200 FUN_0800a200 ==== */

void FUN_0800a200(void)

{
  undefined4 uVar1;
  uint uVar2;
  byte bVar3;
  uint extraout_r1;
  uint extraout_r1_00;
  uint uVar4;
  int iVar5;
  undefined4 local_10;
  undefined4 local_c;
  
  local_10 = 0;
  local_c = 0;
  if (DAT_200005e0 == '\0') {
    for (uVar4 = 0; uVar4 < 0x10; uVar4 = uVar4 + 1 & 0xff) {
      uVar1 = FUN_0800343a((&DAT_20002644)[uVar4] * 4 + (uint)*(ushort *)(&DAT_20002591 + uVar4 * 2),5);
      (&DAT_20002644)[uVar4] = uVar1;
    }
    for (uVar4 = 0; uVar4 < 4; uVar4 = uVar4 + 1 & 0xff) {
      uVar1 = FUN_0800343a((&DAT_20002644)[uVar4 + 0x10] * 4 + (uint)*(ushort *)(&DAT_20002591 + (uVar4 * 2 + 0x11) * 2),5);
      (&DAT_20002644)[uVar4 + 0x10] = uVar1;
    }
  }
  else {
    for (uVar4 = 0; uVar4 < 0x14; uVar4 = uVar4 + 1 & 0xff) {
      uVar1 = FUN_0800343a((&DAT_20002644)[uVar4] * 4 + (uint)(ushort)(&DAT_200023ec)[uVar4] * 10,5);
      (&DAT_20002644)[uVar4] = uVar1;
    }
  }
  DAT_2000065c = 0;
  DAT_20000660 = 50000;
  for (uVar4 = 0; uVar4 < 0x14; uVar4 = uVar4 + 1 & 0xff) {
    if (DAT_2000065c < (uint)(&DAT_20002644)[uVar4]) {
      DAT_2000065c = (&DAT_20002644)[uVar4];
      DAT_20000664 = (undefined1)uVar4;
    }
    if ((uint)(&DAT_20002644)[uVar4] < DAT_20000660) {
      DAT_20000660 = (&DAT_20002644)[uVar4];
    }
  }
  uVar4 = DAT_20000668 + 1;
  if (DAT_20000668 < 2) {
    iVar5 = 0;
    if (DAT_200005e0 == '\0') {
      DAT_20000668 = uVar4;
      for (uVar2 = 0; uVar2 < 0x14; uVar2 = uVar2 + 1 & 0xff) {
        (&DAT_20002644)[uVar2] = (uint)*(ushort *)(&DAT_20002591 + uVar2 * 2);
        iVar5 = (&DAT_20002644)[uVar2] + iVar5;
      }
    }
    else {
      DAT_20000668 = uVar4;
      for (uVar2 = 0; uVar2 < 0x14; uVar2 = uVar2 + 1 & 0xff) {
        (&DAT_20002644)[uVar2] = (uint)(ushort)(&DAT_200023ec)[uVar2];
        iVar5 = (&DAT_20002644)[uVar2] + iVar5;
      }
    }
    DAT_200005ce = FUN_0800344e(iVar5,0x14);
    DAT_2000066c = 0xffffffff;
    DAT_20000670 = -1;
    local_10 = 0xffffffff;
    local_c = CONCAT13(local_c._3_1_,0xffffff);
    DAT_200005d2 = DAT_20000664;
    DAT_200005d0 = DAT_200005ce;
  }
  else {
    DAT_20000668 = uVar4;
    FUN_0800343a(uVar4,0x19);
    if (extraout_r1 < 0x10) {
      DAT_2000066c = 0;
      DAT_20000670 = 0;
      DAT_20000674 = 0;
      if (((DAT_20000654 < DAT_2000065c - DAT_20000660) && (DAT_20000650 < DAT_2000065c)) &&
         ((int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832) < 1)) {
        iVar5 = FUN_0800343a(DAT_200005d4 * 10,0x14);
        for (uVar4 = 0; uVar4 < 0x14; uVar4 = uVar4 + 1 & 0xffff) {
          if ((iVar5 + DAT_2000065c >> 1 < (uint)(&DAT_20002644)[uVar4]) && (DAT_20000650 < (uint)(&DAT_20002644)[uVar4])) {
            DAT_2000066c = DAT_2000066c | 1 << (uVar4 & 0xff);
          }
        }
      }
      DAT_20000648 = 0;
      DAT_2000064c = 0;
      DAT_200005ce = (undefined2)DAT_2000065c;
      DAT_200005d0 = (undefined2)DAT_20000660;
      DAT_200005d2 = DAT_20000664;
    }
    else {
      if (DAT_200005e0 == '\0') {
        local_10 = CONCAT22(CONCAT11(local_10._3_1_,(undefined1)DAT_2000066c),CONCAT11((char)(DAT_2000066c >> 8),(byte)local_10));
        for (bVar3 = 0; bVar3 < 4; bVar3 = bVar3 + 1) {
          if ((DAT_2000066c >> (uint)(byte)(bVar3 + 0x10) & 1) != 0) {
            local_10 = CONCAT31(local_10._1_3_,(byte)local_10 | (byte)(1 << (uint)(byte)(bVar3 * '\x02' + 1)));
          }
        }
      }
      else {
        local_10 = CONCAT13((char)((DAT_2000066c & 0xf8000) >> 0xf),
                            CONCAT12((char)((DAT_2000066c & 0x7c00) >> 10),CONCAT11((char)((DAT_2000066c & 0x3e0) >> 5),(undefined1)DAT_2000066c))) &
                   0xffffff1f;
      }
      DAT_20000648 = DAT_2000066c;
      DAT_20000658 = DAT_2000066c != 0;
      if (((!(bool)DAT_20000658) && (DAT_20000670 == 0)) || (FUN_0800343a(DAT_20000668,0x19), extraout_r1_00 < 0x14)) {
        DAT_200005ce = (undefined2)DAT_2000065c;
        DAT_200005d0 = (undefined2)DAT_20000660;
        DAT_200005d2 = DAT_20000664;
      }
    }
  }
  if ((DAT_20000668 & 3) == 0) {
    if (DAT_200005e0 == '\0') {
      FUN_0800b6c8();
      if ((((local_10 & 0xff) != (uint)DAT_200025db) || (local_10._1_1_ != DAT_200025dc)) || (local_10._2_1_ != DAT_200025dd)) {
        FUN_08003d1e(0,0x67,&local_10,3);
      }
    }
    else {
      FUN_0800b6c8(0);
      if (((((local_10 & 0xff) != (DAT_2000248d & 0x3f)) || (local_10._1_1_ != (DAT_20002495 & 0x3f))) || (local_10._2_1_ != (DAT_2000249d & 0x3f)))
         || (local_10._3_1_ != (DAT_200024a5 & 0x3f))) {
        DAT_2000244d = DAT_2000244d & 0xc0 | (byte)local_10 & 0x3f;
        DAT_20002455 = local_10._1_1_ & 0x3f | DAT_20002455 & 0xc0;
        DAT_2000245d = local_10._2_1_ & 0x3f | DAT_2000245d & 0xc0;
        DAT_20002465 = DAT_20002465 & 0xc0 | local_10._3_1_ & 0x3f;
        FUN_0800abb8(0);
        FUN_0800b6c8(0);
      }
    }
  }
  return;
}



/* ==== 0800abb8 FUN_0800abb8 ==== */

void FUN_0800abb8(int param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  undefined4 local_18;
  uint local_14;
  undefined4 uStack_10;
  
  uStack_10 = param_4;
  if (DAT_200005e0 == '\0') {
    local_18 = 0x528ff2c;
    local_14 = param_3 & 0xffff0000;
    FUN_08003d1e(0,0x55,&local_18,6);
    local_18 = 0x48000055;
    local_14._0_2_ = 0x28cd;
    FUN_08003d1e(0,0x6a,&local_18,6);
    local_18 = 0;
    local_14 = CONCAT22(local_14._2_2_,0x7f48);
    FUN_08003d1e(0,0x70,&local_18,6);
    local_18 = CONCAT22((short)((uint)local_18 >> 0x10),0xc000);
    FUN_08003d1e(0,0x76,&local_18,2);
  }
  else {
    local_18 = param_2;
    local_14 = param_3;
    FUN_0800da48(0,&DAT_2000244c,0x20);
    FUN_0800da48(1,&DAT_2000246c,0x20);
  }
  if (param_1 != 0) {
    DAT_200024dc = (undefined1)param_1;
  }
  return;
}



/* ==== 0800ac70 FUN_0800ac70 ==== */

void FUN_0800ac70(byte param_1)

{
  DAT_200005eb = param_1 | 0x80;
  return;
}



/* ==== 0800ac80 FUN_0800ac80 ==== */

void FUN_0800ac80(byte param_1)

{
  DAT_200005ec = param_1 | 0x80;
  return;
}



/* ==== 0800ac90 FUN_0800ac90 ==== */

void FUN_0800ac90(byte param_1)

{
  DAT_200005ed = param_1 | 0x80;
  return;
}



/* ==== 0800aca0 FUN_0800aca0 ==== */

void FUN_0800aca0(void)

{
  FUN_08003150(&DAT_2000244c,&DAT_20000608,0x40);
  return;
}



/* ==== 0800acb8 FUN_0800acb8 ==== */

undefined4 FUN_0800acb8(void)

{
  undefined4 uVar1;
  
  if (DAT_200005e0 == '\0') {
    if ((DAT_20002578 & 1) == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 1;
    }
  }
  else if (((byte)DAT_200023cc & 1) == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



/* ==== 0800acf4 FUN_0800acf4 ==== */

undefined4 FUN_0800acf4(void)

{
  undefined4 uVar1;
  
  if (DAT_200005e0 == '\0') {
    if ((DAT_20002578 & 3) >> 1 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 1;
    }
  }
  else if (((byte)DAT_200023cc & 3) >> 1 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



/* ==== 0800ad30 FUN_0800ad30 ==== */

undefined1 FUN_0800ad30(void)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if (DAT_200005e0 != '\0') {
    if (((byte)DAT_200023cc & 0x7f) >> 6 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 1;
    }
  }
  return uVar1;
}



/* ==== 0800ad58 FUN_0800ad58 ==== */

undefined4 FUN_0800ad58(void)

{
  undefined4 uVar1;
  
  if (DAT_200005e0 == '\0') {
    if ((DAT_20002574 & 7) >> 2 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 1;
    }
  }
  else if (((byte)DAT_200023cc & 7) >> 2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



/* ==== 0800ad94 FUN_0800ad94 ==== */

undefined4 FUN_0800ad94(void)

{
  undefined4 uVar1;
  
  if (((DAT_200024df == '\0') && (DAT_200024e0 == '\0')) && (DAT_200024e1 == '\0')) {
    DAT_200024e2 = DAT_200024e1;
  }
  if ((DAT_200024e3 < 10) || (DAT_200024e2 == '\x01')) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800adcc FUN_0800adcc ==== */

undefined4 FUN_0800adcc(void)

{
  undefined4 uVar1;
  
  if (DAT_200005e0 == '\0') {
    if ((DAT_20002574 & 1) == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 1;
    }
  }
  else if (((byte)DAT_200023cc & 0xf) >> 3 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



/* ==== 0800ae08 FUN_0800ae08 ==== */

bool FUN_0800ae08(undefined1 param_1)

{
  DAT_200005e2 = param_1;
  return DAT_200005cc == '\b';
}



/* ==== 0800ae28 FUN_0800ae28 ==== */

bool FUN_0800ae28(undefined1 param_1)

{
  DAT_200005e3 = param_1;
  return DAT_200005cc == '\x05';
}



/* ==== 0800ae48 FUN_0800ae48 ==== */

void FUN_0800ae48(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  byte bVar1;
  uint local_10;
  
  if (DAT_200005e0 == '\0') {
    if (param_1 == 0) {
      bVar1 = DAT_200025c5 & 0xfc | 0x10;
    }
    else {
      bVar1 = DAT_200025c5 & 0xfc | 0x13;
    }
    local_10 = (uint)bVar1;
    FUN_08003d1e(0,0x51,&local_10,1);
  }
  else {
    DAT_2000244c = DAT_2000244c & 0xfe | (byte)param_1 & 1;
    local_10 = param_4;
    FUN_0800da48(0,&DAT_2000244c,8);
  }
  return;
}



/* ==== 0800aeb4 FUN_0800aeb4 ==== */

void FUN_0800aeb4(void)

{
  uint in_r3;
  uint local_8;
  
  local_8 = (uint)DAT_200005e0;
  if (local_8 == 0) {
    FUN_08003d1e(0,0,&local_8,1);
  }
  else {
    local_8 = in_r3;
    FUN_0800fd68();
  }
  DAT_200024df = 0;
  DAT_200024e0 = 0;
  DAT_200024e1 = 0;
  DAT_200024e2 = 0;
  return;
}



/* ==== 0800aee8 FUN_0800aee8 ==== */

void FUN_0800aee8(void)

{
  undefined4 local_8;
  
  if (DAT_200005e0 == '\0') {
    local_8 = 7;
    FUN_08003d1e(0,0,&local_8,1);
  }
  return;
}



/* ==== 0800af10 FUN_0800af10 ==== */

void FUN_0800af10(void)

{
  DAT_200005e9 = 1;
  return;
}



/* ==== 0800af1c FUN_0800af1c ==== */

void FUN_0800af1c(void)

{
  uint uVar1;
  
  if (DAT_200005e0 == '\0') {
    for (uVar1 = 0x51; uVar1 < 0x6a; uVar1 = uVar1 + 1 & 0xffff) {
      (&DAT_20002574)[uVar1] = (&DAT_200024e4)[uVar1];
    }
    DAT_200025de = DAT_20002550;
    DAT_200025df = DAT_2000254f;
    DAT_200025e0 = DAT_2000254e;
    for (uVar1 = 0x6d; uVar1 < 0x70; uVar1 = uVar1 + 1 & 0xffff) {
      (&DAT_20002574)[uVar1] = (&DAT_200024e4)[uVar1];
    }
    for (uVar1 = 0; uVar1 < 2; uVar1 = uVar1 + 1 & 0xffff) {
      (&DAT_200025e4)[uVar1 * 2] = (&DAT_20002555)[uVar1 * 2];
      (&DAT_200025e5)[uVar1 * 2] = (&DAT_20002554)[uVar1 * 2];
    }
    for (uVar1 = 0x74; uVar1 < 0x90; uVar1 = uVar1 + 1 & 0xffff) {
      (&DAT_20002574)[uVar1] = (&DAT_200024e4)[uVar1];
    }
  }
  return;
}



/* ==== 0800afc0 FUN_0800afc0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800afc0(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 local_20;
  undefined4 local_1c;
  
  uVar1 = DAT_20002350;
  uVar6 = DAT_2000234c;
  if (DAT_200005e0 == '\0') {
    DAT_20002574 = DAT_200024e4;
    DAT_20002575 = DAT_200024e5;
    _DAT_20002576 = CONCAT11(DAT_200024e6,DAT_200024e7);
    DAT_20002578 = DAT_200024ea;
    DAT_20002579 = DAT_200024e9;
    DAT_2000257a = DAT_200024e8;
    iVar7 = (int)_DAT_20002576;
    DAT_200005dc = iVar7 * -5;
    if (DAT_200005e1 == '\0') {
      uVar6 = FUN_0800362e(-iVar7);
      uVar6 = FUN_08011b38(uVar6,0x409e6666);
      FUN_08011aac(uVar6,0xc2480000);
      DAT_200005d8 = FUN_0800359a();
    }
    else {
      DAT_200005d8 = iVar7 * -5;
    }
  }
  else {
    local_20._2_2_ = (ushort)((uint)DAT_2000234c >> 0x10);
    uVar4 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
    local_20._0_2_ = (undefined2)uVar6;
    local_20 = CONCAT22(uVar4,(undefined2)local_20);
    local_1c._0_2_ = (ushort)uVar1;
    iVar7 = FUN_0800344e((short)((ushort)local_1c >> 8 | (ushort)local_1c << 8) * 0x239b,1000);
    uVar4 = FUN_0800344e(iVar7,10);
    uVar2 = DAT_20002358;
    uVar6 = DAT_20002354;
    local_1c = CONCAT22((short)((uint)uVar1 >> 0x10),uVar4);
    DAT_200023cc = local_20;
    DAT_200023d0 = local_1c;
    DAT_200005dc = -iVar7;
    DAT_200005d8 = -iVar7;
    local_20._2_2_ = (ushort)((uint)DAT_20002354 >> 0x10);
    uVar4 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
    uVar3 = DAT_20002360;
    uVar1 = DAT_2000235c;
    local_20._0_2_ = (undefined2)uVar6;
    local_20 = CONCAT22(uVar4,(undefined2)local_20);
    DAT_200023d8 = uVar2;
    DAT_200023d4 = local_20;
    local_20._2_2_ = (ushort)((uint)DAT_2000235c >> 0x10);
    uVar4 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
    uVar2 = DAT_20002368;
    uVar6 = DAT_20002364;
    local_20._0_2_ = (undefined2)uVar1;
    local_20 = CONCAT22(uVar4,(undefined2)local_20);
    DAT_200023e0 = uVar3;
    DAT_200023dc = local_20;
    local_20._2_2_ = (ushort)((uint)DAT_20002364 >> 0x10);
    uVar5 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
    local_20._0_2_ = (undefined2)uVar6;
    local_20 = CONCAT22(uVar5,(undefined2)local_20);
    DAT_200023e8 = uVar2;
    DAT_200023e4 = local_20;
    DAT_200005d4 = (DAT_200023cc >> 0x10) + (DAT_200023d4 >> 0x10) + (DAT_200023dc >> 0x10) + (uint)uVar5;
  }
  return;
}



/* ==== 0800b19c FUN_0800b19c ==== */

void FUN_0800b19c(uint param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  byte bVar1;
  uint local_10;
  
  if (DAT_200005e0 == '\0') {
    if (param_1 == 0) {
      bVar1 = DAT_200025c5 & 0xf3 | 0x10;
    }
    else {
      bVar1 = DAT_200025c5 & 0xf3 | 0x1c;
    }
    local_10 = (uint)bVar1;
    FUN_08003d1e(0,0x51,&local_10,1);
  }
  else {
    DAT_2000244c = DAT_2000244c & 0xfd | (byte)((param_1 & 1) << 1);
    local_10 = param_4;
    FUN_0800da48(0,&DAT_2000244c,8);
  }
  return;
}



/* ==== 0800b20c FUN_0800b20c ==== */

void FUN_0800b20c(undefined2 *param_1)

{
  undefined4 local_c;
  
  local_c = CONCAT13((char)((DAT_20000648 & 0xffffff) >> 0x17),CONCAT12((char)((DAT_20000648 & 0x7fffff) >> 0xf),(short)DAT_20000648)) & 0xffff7fff;
  *param_1 = CONCAT11((undefined1)local_c,local_c._1_1_);
  param_1[1] = CONCAT11(local_c._2_1_,local_c._3_1_);
  param_1[2] = 0;
  return;
}



/* ==== 0800b270 FUN_0800b270 ==== */

void FUN_0800b270(uint param_1)

{
  undefined4 local_10;
  
  if (DAT_200005e0 == '\0') {
    local_10 = 0xe;
    FUN_08003d1e(param_1 & 1,1,&local_10);
  }
  return;
}



/* ==== 0800b29c FUN_0800b29c ==== */

undefined4 FUN_0800b29c(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 local_10;
  
  if (DAT_200005e0 == '\0') {
    local_10 = 0xf;
    uVar1 = FUN_08003d1e(param_1 & 1,1,&local_10);
  }
  else {
    local_10 = param_4;
    FUN_0800c1bc();
    FUN_0800fd90();
    uVar1 = 1;
  }
  return uVar1;
}



/* ==== 0800b2d0 FUN_0800b2d0 ==== */

void FUN_0800b2d0(void)

{
  FUN_08007fc4(3,4,1);
  FUN_08007fc4(3,3,1);
  DAT_200005e0 = FUN_08007fac(3,4);
  if (DAT_200005e0 == '\0') {
    FUN_08007fc4(0,4);
    FUN_08008194(0,4);
  }
  FUN_0800aca0();
  FUN_08007fc4(1,4);
  FUN_08007fc4(1,5);
  FUN_08008194(1,4);
  FUN_08008194(1,5);
  DAT_200024cd = 0x14;
  DAT_200024d0 = 100;
  DAT_200024cc = 0x3c;
  DAT_200024ce = 100;
  DAT_200024d2 = 100;
  DAT_200024d4 = 10;
  DAT_200024e3 = 0xfa;
  FUN_080033c4(0,&DAT_20001882);
  if (DAT_200005e0 == '\0') {
    FUN_08003bd0();
  }
  else {
    FUN_08006b34();
  }
  FUN_080065ac();
  DAT_200005cc = 0;
  return;
}



/* ==== 0800b384 FUN_0800b384 ==== */

void FUN_0800b384(uint param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  byte bVar1;
  uint local_10;
  
  if (DAT_200005e0 == '\0') {
    if (param_1 == 0) {
      bVar1 = DAT_200025c5 & 0xf0 | 0x10;
    }
    else {
      bVar1 = DAT_200025c5 & 0xf0 | 0x1f;
    }
    local_10 = (uint)bVar1;
    FUN_08003d1e(0,0x51,&local_10,1);
  }
  else {
    DAT_2000244c = DAT_2000244c & 0xfc | (byte)param_1 & 1 | (byte)((param_1 & 1) << 1);
    local_10 = param_4;
    FUN_0800da48(0,&DAT_2000244c,8);
  }
  return;
}



/* ==== 0800b404 FUN_0800b404 ==== */

void FUN_0800b404(void)

{
  undefined2 uVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined4 in_r3;
  
  if (DAT_200005e0 == '\0') {
    uVar2 = (uint)CONCAT11(DAT_20002584,DAT_20002583);
    iVar6 = (uint)CONCAT11(DAT_20002586,DAT_20002585) * 10000;
    uVar3 = FUN_0800344e(iVar6,uVar2 - CONCAT11(DAT_20002586,DAT_20002585),iVar6,in_r3,in_r3);
    uVar4 = FUN_0800ddcc(uVar3);
    uVar5 = (uVar4 + 0x111) * 10 & 0xffff;
    DAT_200017d3 = (undefined1)uVar5;
    DAT_200017d4 = (undefined1)(uVar5 >> 8);
    DAT_20001794 = (undefined1)(uVar4 & 0xffff);
    DAT_20001795 = (undefined1)((uVar4 & 0xffff) >> 8);
    uVar3 = FUN_0800344e((uint)CONCAT11(DAT_20002588,DAT_20002587) * 10000,uVar2 - CONCAT11(DAT_20002588,DAT_20002587));
    uVar4 = FUN_0800ddcc(uVar3);
    uVar5 = (uVar4 + 0x111) * 10 & 0xffff;
    DAT_200017d5 = (undefined1)uVar5;
    DAT_200017d6 = (undefined1)(uVar5 >> 8);
    DAT_20001796 = (undefined1)(uVar4 & 0xffff);
    DAT_20001797 = (undefined1)((uVar4 & 0xffff) >> 8);
    uVar3 = FUN_0800344e((uint)CONCAT11(DAT_2000258c,DAT_2000258b) * 10000,uVar2 - CONCAT11(DAT_2000258c,DAT_2000258b));
    uVar2 = FUN_0800ddcc(uVar3);
    uVar4 = (uVar2 + 0x111) * 10 & 0xffff;
    DAT_200017d7 = (undefined1)uVar4;
    DAT_200017d8 = (undefined1)(uVar4 >> 8);
    DAT_20001798 = (undefined1)(uVar2 & 0xffff);
    DAT_20001799 = (undefined1)((uVar2 & 0xffff) >> 8);
    uVar1 = FUN_0800344e(DAT_200005d8,10);
    DAT_200017e7 = (undefined1)uVar1;
    DAT_200017e8 = (undefined1)((ushort)uVar1 >> 8);
    uVar1 = FUN_0800343a(DAT_200005d4,10);
    DAT_200017e9 = (undefined1)uVar1;
    DAT_200017ea = (undefined1)((ushort)uVar1 >> 8);
    DAT_20001817 = (byte)(((DAT_20002578 & 3) >> 1) << 2) | (DAT_20002578 & 1) << 1 | DAT_20001817 & 0xf9;
  }
  else {
    for (uVar2 = 0; uVar2 < 4; uVar2 = uVar2 + 1 & 0xff) {
      uVar3 = FUN_0800343a(((int)(uint)(ushort)(&DAT_200023ac)[uVar2 * 4] >> 8 | ((ushort)(&DAT_200023ac)[uVar2 * 4] & 0x7f) << 8) * 0xe3,1000);
      uVar1 = FUN_0800dd88(uVar3);
      (&DAT_2000242c)[uVar2 * 4] = uVar1;
      *(short *)(&DAT_200017d3 + uVar2 * 2) = ((&DAT_2000242c)[uVar2 * 4] + 0x111) * 10;
      uVar1 = (&DAT_2000242c)[uVar2 * 4];
      (&DAT_20001794)[uVar2 * 2] = (char)uVar1;
      (&DAT_20001795)[uVar2 * 2] = (char)((ushort)uVar1 >> 8);
      uVar3 = FUN_0800343a(((int)(uint)(ushort)(&DAT_200023ae)[uVar2 * 4] >> 8 | ((ushort)(&DAT_200023ae)[uVar2 * 4] & 0x7f) << 8) * 0xe3,1000);
      uVar1 = FUN_0800dd88(uVar3);
      (&DAT_2000242e)[uVar2 * 4] = uVar1;
    }
    uVar2 = (uint)CONCAT11(DAT_200017d8,DAT_200017d7) + (uint)CONCAT11(DAT_200017da,DAT_200017d9);
    DAT_200017d3 = (undefined1)(uVar2 >> 1);
    DAT_200017d4 = (undefined1)(uVar2 >> 9);
    uVar2 = (uint)CONCAT11(DAT_200017d8,DAT_200017d7) + (uint)CONCAT11(DAT_200017da,DAT_200017d9);
    DAT_200017d5 = (undefined1)(uVar2 >> 1);
    uVar2 = uVar2 >> 9;
    DAT_200017d6 = (undefined1)uVar2;
    uVar1 = FUN_0800344e(DAT_200005d8,10,uVar2,DAT_200017da,in_r3);
    DAT_200017e7 = (undefined1)uVar1;
    DAT_200017e8 = (undefined1)((ushort)uVar1 >> 8);
    uVar1 = FUN_0800343a(DAT_200005d4,10);
    DAT_200017e9 = (undefined1)uVar1;
    DAT_200017ea = (undefined1)((ushort)uVar1 >> 8);
    DAT_20001817 = (byte)((((byte)DAT_200023cc & 3) >> 1) << 2) | ((byte)DAT_200023cc & 1) << 1 | DAT_20001817 & 0xf9;
  }
  return;
}



/* ==== 0800b6c8 FUN_0800b6c8 ==== */

void FUN_0800b6c8(void)

{
  int iVar1;
  
  if (DAT_200005e0 == '\0') {
    DAT_200005f0 = DAT_200005f0 + 1;
    iVar1 = FUN_08003bf0(0,0x67,&DAT_2000254b,3);
    if (iVar1 != 0) {
      DAT_200005f8 = DAT_200005f8 + 1;
      FUN_0800af1c(0);
      DAT_200024e3 = 0xfa;
    }
    DAT_20000600 = FUN_0800343a(DAT_200005f8 * 100,DAT_200005f0);
  }
  else {
    FUN_0800b8e8(0);
  }
  return;
}



/* ==== 0800b73c FUN_0800b73c ==== */

void FUN_0800b73c(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    if (DAT_200005e0 == '\0') {
      DAT_200005f0 = DAT_200005f0 + 1;
      iVar1 = FUN_08003bf0(0,0x1d,&DAT_20002501,0x34);
      if (iVar1 != 0) {
        DAT_200005f8 = DAT_200005f8 + 1;
        FUN_0800c02c(0);
        DAT_200024e3 = 0xfa;
      }
      DAT_20000600 = FUN_0800343a(DAT_200005f8 * 100,DAT_200005f0);
    }
    else {
      iVar1 = FUN_0800d968(3,&DAT_2000236c,0x20);
      if (iVar1 != 0) {
        DAT_200024e3 = 0xfa;
      }
    }
  }
  else if (param_1 == 1) {
    if (DAT_200005e0 == '\0') {
      DAT_200005f0 = DAT_200005f0 + 1;
      iVar1 = FUN_08003bf0(0,0x1d,&DAT_20002501,0x34);
      if (iVar1 != 0) {
        DAT_200005f8 = DAT_200005f8 + 1;
        FUN_0800c02c(0);
        DAT_200024e3 = 0xfa;
      }
      DAT_20000600 = FUN_0800343a(DAT_200005f8 * 100,DAT_200005f0);
    }
    else {
      iVar1 = FUN_0800d968(4,&DAT_2000238c,0x20);
      if (iVar1 != 0) {
        DAT_200024e3 = 0xfa;
      }
    }
  }
  return;
}



/* ==== 0800b838 FUN_0800b838 ==== */

void FUN_0800b838(void)

{
  int iVar1;
  
  if (DAT_200005e0 == '\0') {
    DAT_200005f0 = DAT_200005f0 + 1;
    iVar1 = FUN_08003bf0(0,0,&DAT_200024e4,7);
    if (iVar1 != 0) {
      DAT_200005f8 = DAT_200005f8 + 1;
      FUN_0800afc0(0);
      FUN_080065c8(DAT_200005dc,DAT_200005d4);
      DAT_200024e3 = 0xfa;
    }
    DAT_20000600 = FUN_0800343a(DAT_200005f8 * 100,DAT_200005f0);
  }
  else {
    iVar1 = FUN_0800d968(2,&DAT_2000234c,0x20);
    FUN_0800afc0(0);
    FUN_080065c8(DAT_200005dc,DAT_200005d4);
    if (iVar1 != 0) {
      DAT_200024e3 = 0xfa;
    }
  }
  return;
}



/* ==== 0800b8e8 FUN_0800b8e8 ==== */

void FUN_0800b8e8(int param_1)

{
  int iVar1;
  
  if (DAT_200005e0 == '\0') {
    DAT_200005f0 = DAT_200005f0 + 1;
    iVar1 = FUN_08003bf0(0,0x4d,&DAT_20002531,0x43);
    if (iVar1 != 0) {
      DAT_200005f8 = DAT_200005f8 + 1;
      FUN_0800af1c(0);
      DAT_200024e3 = 0xfa;
    }
    DAT_20000600 = FUN_0800343a(DAT_200005f8 * 100,DAT_200005f0);
  }
  else if (param_1 == 0) {
    iVar1 = FUN_0800d968(6,&DAT_2000248c,0x20);
    if (iVar1 != 0) {
      DAT_200024e3 = 0xfa;
    }
  }
  else {
    iVar1 = FUN_0800d968(7,&DAT_200024ac,0x20);
    if (iVar1 != 0) {
      DAT_200024e3 = 0xfa;
    }
  }
  return;
}



/* ==== 0800b98c FUN_0800b98c ==== */

int FUN_0800b98c(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = FUN_08003bf0(0,0x8f,&DAT_20002573,1);
    if (iVar1 == 0) {
      param_1 = 0;
    }
    else {
      DAT_200024e3 = 0xfa;
      param_1 = 1;
    }
  }
  return param_1;
}



/* ==== 0800b9bc FUN_0800b9bc ==== */

void FUN_0800b9bc(void)

{
  int iVar1;
  
  if (DAT_200005e0 == '\0') {
    DAT_200005f0 = DAT_200005f0 + 1;
    iVar1 = FUN_08003bf0(0,7,&DAT_200024eb,0x16);
    if (iVar1 != 0) {
      DAT_200005f8 = DAT_200005f8 + 1;
      DAT_200024e3 = 0xfa;
    }
    DAT_20000600 = FUN_0800343a(DAT_200005f8 * 100,DAT_200005f0);
  }
  else {
    iVar1 = FUN_0800d968(5,&DAT_200023ac,0x20);
    if (iVar1 != 0) {
      DAT_200024e3 = 0xfa;
    }
  }
  return;
}



/* ==== 0800ba3c FUN_0800ba3c ==== */

void FUN_0800ba3c(void)

{
  undefined4 local_8;
  
  if (DAT_200005e0 == '\0') {
    local_8 = 0xd;
    FUN_08003d1e(0,0,&local_8,1);
  }
  DAT_200024df = 0;
  DAT_200024e0 = 0;
  DAT_200024e1 = 0;
  DAT_200024e2 = 0;
  return;
}



/* ==== 0800ba74 FUN_0800ba74 ==== */

void FUN_0800ba74(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int extraout_r1;
  
                    /* WARNING: Switch is manually overridden */
  switch(DAT_200005cc) {
  case 0:
    FUN_08008194(1,4);
    if (DAT_200005e0 == '\0') {
      FUN_0800b98c();
      if (DAT_20002573 == '\x18') {
        DAT_200005e1 = 0;
      }
      else {
        DAT_200005e1 = 1;
      }
    }
    DAT_200005cc = 1;
    break;
  case 1:
    if (DAT_200005e0 == '\0') {
      FUN_0800b98c();
    }
    uVar2 = FUN_080033a2(&DAT_20001882);
    if (10 < uVar2) {
      DAT_200005cc = 2;
    }
    FUN_08007f98(1,4);
    break;
  default:
    FUN_08008194(1,4);
    DAT_200005e8 = '\x01';
    if (DAT_200005e0 == '\0') {
      FUN_0800b98c();
    }
    if (DAT_200005ea == '\0') {
      DAT_200005e9 = '\x01';
    }
    else {
      FUN_0800aee8();
    }
    DAT_200005ee = '\x01';
    DAT_200005cc = 4;
    break;
  case 4:
    FUN_0800b838();
    if (DAT_200005e7 != '\0') {
      FUN_0800ba3c();
      DAT_200005e7 = '\0';
    }
    if (DAT_200005e8 != '\0') {
      FUN_0800abb8(6);
      FUN_08009bcc(3,6);
      DAT_200005e8 = '\0';
      DAT_200005ee = '\x01';
      FUN_08009620();
    }
    if (DAT_200005e9 != '\0') {
      FUN_0800aeb4();
      DAT_200005e9 = '\0';
      FUN_08009620();
    }
    if (DAT_200005ed == 0) {
      if (DAT_200005eb == 0) {
        if (DAT_200005ec != 0) {
          FUN_0800b19c(DAT_200005ec & 1);
          DAT_200005ec = 0;
          DAT_200005ee = '\x01';
          FUN_08009620();
        }
      }
      else {
        FUN_0800ae48(DAT_200005eb & 1);
        DAT_200005eb = 0;
        DAT_200005ee = '\x01';
        FUN_08009620();
      }
    }
    else {
      FUN_0800b384(DAT_200005ed & 1);
      DAT_200005ed = 0;
      FUN_08009620();
    }
    if (DAT_200005ee == '\0') {
      uVar3 = FUN_080033a2(&DAT_20001882);
      FUN_0800343a(uVar3,5);
      if (extraout_r1 == 0) {
        FUN_0800b73c(0);
      }
      else if (extraout_r1 == 1) {
        FUN_0800b73c(1);
      }
      else if (extraout_r1 == 2) {
        FUN_0800b9bc(0);
      }
      else {
        FUN_0800c02c(0);
        DAT_200005ef = '\x01';
        if (DAT_200024dc == '\0') {
          FUN_0800a200();
        }
      }
    }
    else {
      FUN_0800b8e8(0);
      FUN_0800b8e8(1);
      DAT_200005ee = '\0';
      if (DAT_200024dc != '\0') {
        DAT_200024dc = DAT_200024dc + -1;
        iVar4 = func_0x0800a688();
        if (iVar4 == 0) {
          if (DAT_200024dc == '\0') {
            DAT_200024df = 1;
            DAT_200024e2 = 1;
          }
          else {
            FUN_0800abb8(0);
            DAT_200005ee = '\x01';
          }
        }
        else {
          DAT_200024df = 0;
          DAT_200024dc = '\0';
        }
      }
      if (DAT_200024dd != '\0') {
        DAT_200024dd = DAT_200024dd + -1;
        iVar4 = FUN_08009ffc();
        if (iVar4 == 0) {
          if (DAT_200024dd == '\0') {
            DAT_200024e0 = 1;
            DAT_200024e2 = 1;
          }
          else {
            FUN_08009bcc(1,0);
            DAT_200005ee = '\x01';
          }
        }
        else {
          DAT_200024e0 = 0;
          DAT_200024dd = '\0';
        }
      }
      if (DAT_200024de != '\0') {
        DAT_200024de = DAT_200024de + -1;
        iVar4 = FUN_0800a0cc();
        if (iVar4 == 0) {
          if (DAT_200024de == '\0') {
            DAT_200024e1 = 1;
            DAT_200024e2 = 1;
          }
          else {
            FUN_08009bcc(2,0);
            DAT_200005ee = '\x01';
          }
        }
        else {
          DAT_200024e1 = 0;
          DAT_200024de = '\0';
        }
      }
    }
    if ('\0' < DAT_200005e3) {
      DAT_200005cc = 5;
    }
    if ('\0' < DAT_200005e2) {
      FUN_08009b94(5,500,0x14,1000,200,900);
      DAT_200005cc = 5;
    }
    break;
  case 5:
    FUN_0800b8e8(0);
    if (DAT_200005e3 < '\x01') {
      DAT_200005cc = 2;
    }
    else {
      DAT_200005e3 = DAT_200005e3 + -1;
      FUN_0800a150();
      if (DAT_200005e0 == '\0') {
        FUN_0800b270();
      }
      DAT_200005e3 = '\0';
    }
    if ('\0' < DAT_200005e2) {
      FUN_0800a150();
      DAT_200005cc = 6;
    }
    break;
  case 6:
    FUN_0800b8e8(0);
    FUN_0800b8e8(1);
    if (DAT_200024dd != '\0') {
      DAT_200024dd = DAT_200024dd + -1;
      iVar4 = FUN_08009ffc();
      if (iVar4 == 0) {
        if (DAT_200024dd == '\0') {
          DAT_200024e0 = 1;
          DAT_200024e2 = 1;
        }
        else {
          FUN_08009bcc(1,0);
        }
      }
      else {
        DAT_200024e0 = 0;
        DAT_200024dd = '\0';
      }
    }
    if (DAT_200024dd == '\0') {
      DAT_200005cc = 7;
    }
    else if (DAT_200005e2 < '\x01') {
      DAT_200005cc = 2;
    }
    else {
      DAT_200005e2 = DAT_200005e2 + -1;
    }
    break;
  case 7:
    cVar1 = FUN_0800b29c();
    if (cVar1 == '\x01') {
      DAT_200005cc = 8;
    }
    else if (DAT_200005e2 < '\x01') {
      DAT_200005cc = 2;
    }
    else {
      DAT_200005e2 = DAT_200005e2 + -1;
    }
    break;
  case 8:
    FUN_08007f98(1,4,param_3,DAT_200005cc,param_3,param_4);
    if (DAT_200005e2 < '\x01') {
      DAT_200005cc = 2;
    }
    else {
      DAT_200005e2 = DAT_200005e2 + -1;
    }
    break;
  case 9:
  }
  if (DAT_200005ef != '\0') {
    FUN_0800b404();
    DAT_200005ef = '\0';
  }
  if (DAT_200024e3 != '\0') {
    DAT_200024e3 = DAT_200024e3 + -1;
  }
  iVar4 = FUN_080033a2(&DAT_20001882);
  FUN_080033c4(iVar4 + 1,&DAT_20001882);
  return;
}



/* ==== 0800bf14 FUN_0800bf14 ==== */

undefined4 FUN_0800bf14(void)

{
  DAT_200005ea = (byte)(((byte)DAT_200023cc & 0xf) >> 3);
  if (DAT_200005e0 == '\0') {
    DAT_200005ea = DAT_20002574 & 7;
    FUN_08007fc4(0,4);
    FUN_08007f98(0,4);
  }
  FUN_08007fc4(1,4,0);
  FUN_08007fc4(1,5,0);
  FUN_08007fc4(3,4);
  FUN_08007fc4(3,3,0);
  FUN_08007fc4(3,3);
  if (DAT_200005e0 != '\0') {
    FUN_08006b00();
  }
  FUN_080065a0();
  return 1;
}



/* ==== 0800bf9c FUN_0800bf9c ==== */

undefined4 FUN_0800bf9c(void)

{
  DAT_200005ea = (byte)(((byte)DAT_200023cc & 0xf) >> 3);
  if (DAT_200005e0 == '\0') {
    DAT_200005ea = DAT_20002574 & 7;
    FUN_08007fc4(0,4);
    FUN_08007f98(0,4);
  }
  else {
    FUN_08006534();
  }
  FUN_08007fc4(1,4,0);
  FUN_08007fc4(1,5,0);
  if (DAT_200005e0 != '\0') {
    FUN_08006b00();
  }
  FUN_08007fc4(3,4);
  FUN_08007fc4(3,3,0);
  FUN_08007fc4(3,3);
  FUN_080065a0();
  return 1;
}



/* ==== 0800c02c FUN_0800c02c ==== */

void FUN_0800c02c(undefined4 param_1,undefined4 param_2,uint param_3,undefined1 *param_4)

{
  undefined2 uVar1;
  uint uVar2;
  undefined1 *puVar3;
  int iVar4;
  
  if (DAT_200005e0 == '\0') {
    iVar4 = 0;
    puVar3 = param_4;
    for (uVar2 = 0; uVar2 < 0x23; uVar2 = uVar2 + 1 & 0xffff) {
      puVar3 = &DAT_20002574;
      (&DAT_2000257b)[uVar2 * 2] = (&DAT_200024ec)[uVar2 * 2];
      param_3 = (uint)(byte)(&DAT_200024eb)[uVar2 * 2];
      (&DAT_2000257c)[uVar2 * 2] = (&DAT_200024eb)[uVar2 * 2];
    }
    DAT_200025c1 = DAT_20002532;
    DAT_200025c2 = DAT_20002531;
    DAT_200025c3 = DAT_20002534;
    DAT_200025c4 = DAT_20002533;
    for (uVar2 = 0; uVar2 < 0x18; uVar2 = uVar2 + 1 & 0xffff) {
      param_3 = (uint)(byte)*(ushort *)(&DAT_20002591 + uVar2 * 2);
      iVar4 = (uint)*(ushort *)(&DAT_20002591 + uVar2 * 2) + iVar4;
    }
    DAT_200005d4 = FUN_0800344e(iVar4,10,param_3,puVar3,param_4);
  }
  else {
    for (uVar2 = 0; uVar2 < 0x18; uVar2 = uVar2 + 1 & 0xff) {
      uVar1 = FUN_0800343a(((int)(uint)*(ushort *)(&DAT_2000236c + (uint)(byte)(&DAT_0801204c)[uVar2] * 2) >> 8 |
                           (*(ushort *)(&DAT_2000236c + (uint)(byte)(&DAT_0801204c)[uVar2] * 2) & 0x7f) << 8) * 0xb7,1000);
      (&DAT_200023ec)[uVar2] = uVar1;
    }
  }
  return;
}



/* ==== 0800c118 FUN_0800c118 ==== */

void FUN_0800c118(void)

{
  FUN_08007fc4(3,4,1);
  DAT_200005e0 = FUN_08007fac(3,4);
  FUN_08007fc4(3,3,1);
  if (DAT_200005e0 == '\0') {
    FUN_08007fc4(0,4);
    FUN_08008194(0,4);
  }
  FUN_08007fc4(1,4);
  FUN_08008194(1,4);
  DAT_200024cd = 0x14;
  DAT_200024d0 = 100;
  DAT_200024cc = 0x3c;
  DAT_200024ce = 100;
  DAT_200024d2 = 100;
  DAT_200024d4 = 10;
  DAT_200024e3 = 0xfa;
  FUN_080033c4(0,&DAT_20001882);
  if (DAT_200005e0 == '\0') {
    FUN_08003bd0();
  }
  else {
    FUN_08006b34();
  }
  FUN_080065ac();
  FUN_0800ae08(0);
  DAT_200005cc = 3;
  return;
}



/* ==== 0800c1bc FUN_0800c1bc ==== */

void FUN_0800c1bc(void)

{
  DAT_2000248f = (DAT_2000248f & 0xcf) + 0x10;
  FUN_0800da48(0,&DAT_2000248c,8);
  return;
}



/* ==== 0800c1dc FUN_0800c1dc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800c1dc(void)

{
  undefined1 *puVar1;
  uint uVar2;
  
  if (_DAT_08020000 != -1) {
    puVar1 = &DAT_08020000;
    for (uVar2 = 0; uVar2 < 2; uVar2 = uVar2 + 1) {
      FUN_080118b2(puVar1);
      puVar1 = puVar1 + 0x200;
    }
  }
  return;
}



/* ==== 0800c20c FUN_0800c20c ==== */

void FUN_0800c20c(undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4,undefined1 param_5,undefined1 param_6)

{
  DAT_2000059c = param_1;
  DAT_2000059b = param_2;
  DAT_2000059a = param_3;
  DAT_20000598 = param_4;
  DAT_20000597 = param_5;
  DAT_20000596 = param_6;
  DAT_200005ad = 1;
  return;
}



/* ==== 0800c234 FUN_0800c234 ==== */

void FUN_0800c234(void)

{
  if (DAT_200005ad != '\0') {
    DAT_200005ad = '\0';
    FUN_0800f830();
    FUN_08004568(&DAT_2000059d);
  }
  FUN_08004514(&DAT_20001f98);
  FUN_0800f75c();
  return;
}



/* ==== 0800c268 FUN_0800c268 ==== */

void FUN_0800c268(int param_1)

{
  uint uVar1;
  
  DAT_20002104 = 1;
  DAT_20002105 = 0;
  DAT_20002106 = 100;
  DAT_20002107 = 0;
  DAT_20002108 = 200;
  DAT_20002109 = 0;
  DAT_2000210a = 0x2c;
  DAT_2000210b = 1;
  DAT_2000210c = 0xe8;
  DAT_2000210d = 3;
  DAT_2000210e = 0xf0;
  DAT_2000210f = 0x3c;
  DAT_20002110 = 10;
  DAT_20002111 = 0;
  DAT_20002112 = 0x14;
  DAT_20002113 = 0;
  DAT_20002114 = 0x1e;
  DAT_20002115 = 0;
  DAT_20002116 = 200;
  DAT_20002117 = 0;
  FUN_080033c4(0x1e240,&DAT_20002118);
  if (param_1 != 0) {
    for (uVar1 = 0; uVar1 < 0x14; uVar1 = uVar1 + 1 & 0xff) {
      (&DAT_200020ec)[uVar1] = s_KSC02AV0222D08____2000054c[uVar1];
    }
  }
  return;
}



/* ==== 0800c304 FUN_0800c304 ==== */

undefined4 FUN_0800c304(undefined2 *param_1,char *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  ushort uVar4;
  
  uVar4 = 0;
  if (*param_2 == '~') {
    uVar2 = FUN_0800dc2c(param_2 + 9);
    if ((~(((int)uVar2 >> 8 & 0xfU) + ((int)(uVar2 & 0xff) >> 4) + (uVar2 & 0xf)) + 1 & 0xf) == (int)uVar2 >> 0xc) {
      uVar2 = uVar2 & 0xfff;
      if (uVar2 + 0x12 < 0xfb) {
        for (uVar3 = 0; uVar3 < uVar2 + 0xc; uVar3 = uVar3 + 1 & 0xff) {
          uVar4 = (byte)param_2[uVar3 + 1] + uVar4;
        }
        uVar3 = FUN_0800dc2c(param_2 + uVar2 + 0xd);
        if (uVar3 == (ushort)(~uVar4 + 1)) {
          *param_1 = (short)uVar2;
          uVar1 = 1;
        }
        else {
          uVar1 = 0;
        }
      }
      else {
        uVar1 = 0;
      }
    }
    else {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c3bc FUN_0800c3bc ==== */

undefined4 FUN_0800c3bc(void)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 in_r3;
  
  if (DAT_20000658 == '\x01') {
    DAT_20001853 = 0;
    DAT_20001854 = 0;
    uVar2 = FUN_080033a2(&DAT_20001855);
    if (uVar2 < 0x54602) {
      iVar3 = FUN_080033a2(&DAT_20001855);
      FUN_080033c4(iVar3 + 1,&DAT_20001855);
    }
  }
  iVar3 = 1;
  if ((DAT_20001819 & 0x20) != 0) {
    iVar3 = 5;
  }
  uVar2 = (int)((uint)DAT_2000184e << 0x18) >> 0x10 | (uint)DAT_2000184d;
  iVar4 = ((uint)CONCAT11(DAT_2000209d,DAT_2000209c) + iVar3) * 0xf0 + 100;
  if (iVar4 < (int)uVar2) {
    DAT_2000184a = '\x01';
  }
  if (((((int)(((uint)CONCAT11(DAT_2000209d,DAT_2000209c) + iVar3) * 0xf0 + 100) <
         (int)((int)((uint)DAT_20001850 << 0x18) >> 0x10 | (uint)DAT_2000184f)) &&
       (DAT_2000184a = '\x01', (int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832) < 1)) && (-0x5dc < DAT_200005d8)) &&
     (DAT_200005d8 < 0x5dc)) {
    if (CONCAT11(DAT_20001852,DAT_20001851) < 0xf0) {
      DAT_20001851 = 0xf0;
      DAT_20001852 = 0;
    }
  }
  else if (((((int)((int)((uint)DAT_2000184c << 0x18) >> 0x10 | (uint)DAT_2000184b) < 1) && ((int)uVar2 <= iVar4)) ||
           ((0 < (int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832) ||
            ((uVar2 = FUN_08007fac(2,5,DAT_20001833,DAT_2000209c,in_r3), (uVar2 & 0x20) != 0 || (DAT_200005d8 < -499)))))) || (499 < DAT_200005d8)) {
    uVar2 = FUN_08007fac(0,3);
    if ((((((~(uVar2 >> 3) & 1) == 0) && (uVar2 = FUN_08007fac(2,10), (~(uVar2 >> 10) & 1) == 0)) && (DAT_20001886 < 0x65)) &&
        ((uVar2 = FUN_08007fac(2,5), (uVar2 & 0x20) == 0 && (-0x1f5 < DAT_200005d8)))) &&
       (((DAT_200005d8 < 0x1f5 &&
         ((CONCAT11(DAT_2000185f,DAT_2000185e) == 0 && ((int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832) < 1)))) &&
        ((DAT_20000658 == '\0' || (uVar2 = FUN_080033a2(&DAT_20001855), 0x545ff < uVar2)))))) {
      if ((0 < (int)((int)((uint)DAT_2000185a << 0x18) >> 0x10 | (uint)DAT_20001859)) &&
         ((int)((int)((uint)DAT_2000185a << 0x18) >> 0x10 | (uint)DAT_20001859) < 5)) {
        if (3 < (int)((int)((uint)DAT_2000185c << 0x18) >> 0x10 | (uint)DAT_2000185b)) {
          DAT_2000184a = '\x01';
        }
        if (CONCAT11(DAT_20001852,DAT_20001851) < 0xf0) {
          DAT_20001851 = 0xf0;
          DAT_20001852 = 0;
        }
      }
    }
    else {
      if (0 < (int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832)) {
        FUN_080033c4(0,&DAT_20001855);
      }
      DAT_20001859 = 0;
      DAT_2000185a = 0;
      DAT_2000185b = 0;
      DAT_2000185c = 0;
      DAT_20001851 = 0;
      DAT_20001852 = 0;
      DAT_20001866 = 1;
    }
  }
  else if (CONCAT11(DAT_20001852,DAT_20001851) < 0xf0) {
    DAT_20001851 = 0xf0;
    DAT_20001852 = 0;
  }
  if (CONCAT11(DAT_20001852,DAT_20001851) < 0xf2) {
    if (CONCAT11(DAT_20001852,DAT_20001851) == 0xf1) {
      FUN_0800d134(0x31);
    }
    uVar2 = CONCAT11(DAT_20001852,DAT_20001851) + 1 & 0xffff;
    DAT_20001851 = (undefined1)uVar2;
    DAT_20001852 = (undefined1)(uVar2 >> 8);
  }
  else {
    if (DAT_2000184a != '\0') {
      if ((DAT_20001838 == '\0') && (DAT_20001839 == '\0')) {
        DAT_20001888 = 0xc;
        DAT_20001889 = 0;
        iVar3 = FUN_0800ae08(0x14);
        sVar1 = CONCAT11(DAT_2000185a,DAT_20001859);
        if (iVar3 == 0) {
          uVar5 = 0;
        }
        else {
          uVar5 = 5;
          sVar1 = CONCAT11(DAT_2000185a,DAT_20001859);
        }
      }
      else {
        FUN_0800ac90(0);
        DAT_20001851 = 0xf0;
        DAT_20001852 = 0;
        uVar5 = 0;
        sVar1 = CONCAT11(DAT_2000185a,DAT_20001859);
      }
      goto LAB_0800c67c;
    }
    if (DAT_20001839 != '\0') {
      FUN_0800ac70(0);
      DAT_20001851 = 0xf0;
      DAT_20001852 = 0;
      uVar5 = 0;
      sVar1 = CONCAT11(DAT_2000185a,DAT_20001859);
      goto LAB_0800c67c;
    }
    iVar3 = FUN_0800ae28(0x14);
    if (iVar3 != 0) {
      uVar5 = 4;
      sVar1 = CONCAT11(DAT_2000185a,DAT_20001859);
      goto LAB_0800c67c;
    }
  }
  sVar1 = CONCAT11(DAT_2000185a,DAT_20001859);
  if ((int)((int)((uint)DAT_2000185a << 0x18) >> 0x10 | (uint)DAT_20001859) < 0x65) {
    if (0 < (int)((int)((uint)DAT_2000185a << 0x18) >> 0x10 | (uint)DAT_20001859)) {
      sVar1 = ((ushort)(((uint)DAT_2000185a << 0x18) >> 0x10) | (ushort)DAT_20001859) - 1;
    }
  }
  else {
    sVar1 = 100;
  }
  uVar5 = 0;
LAB_0800c67c:
  DAT_2000185a = (byte)((ushort)sVar1 >> 8);
  DAT_20001859 = (byte)sVar1;
  return uVar5;
}



/* ==== 0800c738 FUN_0800c738 ==== */

/* WARNING: Removing unreachable block (ram,0x0800c75c) */

undefined4 FUN_0800c738(void)

{
  undefined4 uVar1;
  
  if ((DAT_20001815 & 0xf5) == 0) {
    if (DAT_20001816 == '\0') {
      if ((DAT_20001823 & 0x30) == 0) {
        if ((DAT_20001824 & 0x7f) == 0) {
          uVar1 = 1;
        }
        else {
          uVar1 = 0;
        }
      }
      else {
        uVar1 = 0;
      }
    }
    else {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c788 FUN_0800c788 ==== */

undefined4 FUN_0800c788(void)

{
  undefined4 uVar1;
  
  if ((DAT_20001815 & 0xf5) == 0) {
    if (DAT_20001816 == '\0') {
      if ((DAT_20001819 & 0x10) == 0) {
        if ((DAT_20001823 & 0x35) == 0) {
          if ((DAT_20001824 & 0x7f) == 0) {
            uVar1 = 1;
          }
          else {
            uVar1 = 0;
          }
        }
        else {
          uVar1 = 0;
        }
      }
      else {
        uVar1 = 0;
      }
    }
    else {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c7e4 FUN_0800c7e4 ==== */

/* WARNING: Removing unreachable block (ram,0x0800c814) */
/* WARNING: Removing unreachable block (ram,0x0800c81c) */
/* WARNING: Removing unreachable block (ram,0x0800c80c) */

undefined4 FUN_0800c7e4(void)

{
  undefined4 uVar1;
  
  if ((DAT_20001815 & 0xe0) == 0) {
    if ((DAT_20001816 & 10) == 0) {
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c828 FUN_0800c828 ==== */

undefined4 FUN_0800c828(void)

{
  undefined4 uVar1;
  
  if ((DAT_20001815 & 0xea) == 0) {
    if ((DAT_20001816 & 0x7b) == 0) {
      if ((DAT_20001819 & 0x50) == 0) {
        if ((DAT_20001823 & 0x2a) == 0) {
          if ((DAT_20001824 & 0x7f) == 0) {
            uVar1 = 1;
          }
          else {
            uVar1 = 0;
          }
        }
        else {
          uVar1 = 0;
        }
      }
      else {
        uVar1 = 0;
      }
    }
    else {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c888 FUN_0800c888 ==== */

void FUN_0800c888(void)

{
  DAT_200020c8 = 0x1e;
  DAT_200020c9 = 0;
  DAT_200020ca = 0x18;
  DAT_200020cb = 4;
  DAT_200020cc = 0x16;
  DAT_200020cd = 0;
  DAT_200020ce = 0;
  DAT_200020cf = 0;
  DAT_200020d0 = 0x18;
  DAT_200020d1 = 5;
  DAT_200020d2 = 1;
  DAT_200020d3 = 1;
  DAT_200020d4 = 1;
  DAT_200020d5 = 1;
  DAT_200020d6 = 0;
  DAT_200020d7 = 0;
  DAT_200020d8 = 0;
  DAT_200020d9 = 0;
  DAT_200020da = 1;
  DAT_20002102 = 1;
  DAT_20002103 = 0;
  return;
}



/* ==== 0800c8d8 FUN_0800c8d8 ==== */

void FUN_0800c8d8(void)

{
  int iVar1;
  uint uVar2;
  
  DAT_20001838 = FUN_0800acf4();
  DAT_20001839 = FUN_0800acb8();
  if (DAT_20001838 == '\0') {
    if ((DAT_20001844 < 0xb) || (DAT_20001845 != 0)) {
      iVar1 = FUN_0800c828();
      if ((iVar1 == 1) && (DAT_20001845 == 0)) {
        if (DAT_20001840 == '\0') {
          FUN_0800ac80(1);
          DAT_20001840 = '\x06';
        }
        else {
          DAT_20001840 = DAT_20001840 + -1;
        }
      }
      else {
        DAT_20001840 = '\x06';
        if (((DAT_20001845 == 0) && (DAT_20001848 < 10)) && (0xef < DAT_20001849)) {
          if ((DAT_20001847 == '\x01') && (DAT_20001837 == '\0')) {
            FUN_08010aa8();
            FUN_0800af10();
            DAT_20001848 = DAT_20001848 + 1;
          }
          DAT_20001847 = DAT_20001837;
        }
        if ((DAT_20001837 != '\0') && (DAT_20001847 = '\x01', 200 < DAT_20001849)) {
          DAT_20001849 = 200;
        }
        if (DAT_20001849 < 0xf1) {
          DAT_20001849 = DAT_20001849 + 1;
        }
      }
    }
    else if (DAT_20001840 == '\0') {
      FUN_0800ac80(1);
      DAT_20001840 = '\x06';
    }
    else {
      DAT_20001840 = DAT_20001840 + -1;
    }
    DAT_20001841 = '\x06';
    if (CONCAT11(DAT_20001889,DAT_20001888) != 0) {
      if ((DAT_20001815 & 0x7f) >> 6 != 0) {
        DAT_20001888 = 0xc;
        DAT_20001889 = 0;
      }
      if (CONCAT11(DAT_20001889,DAT_20001888) < 0xc) {
        uVar2 = CONCAT11(DAT_20001889,DAT_20001888) + 2 & 0xffff;
        DAT_20001888 = (undefined1)uVar2;
        DAT_20001889 = (undefined1)(uVar2 >> 8);
      }
    }
  }
  else {
    if ((((int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832) < 1) && (10 < DAT_20001845)) && (DAT_20001844 == 0)) {
      if (DAT_20001841 == '\0') {
        FUN_0800ac80(0);
        DAT_20001841 = '\x06';
      }
      else {
        DAT_20001841 = DAT_20001841 + -1;
      }
    }
    else if ((((int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832) < 1) && (iVar1 = FUN_0800c7e4(), iVar1 == 0)) &&
            (DAT_20001844 == 0)) {
      if (DAT_20001841 == '\0') {
        FUN_0800ac80(0);
        DAT_20001841 = '\x06';
      }
      else {
        DAT_20001841 = DAT_20001841 + -1;
      }
    }
    else {
      DAT_20001841 = '\x06';
    }
    if ((CONCAT11(DAT_20001889,DAT_20001888) != 0) && ((DAT_20001815 & 0x7f) >> 6 == 0)) {
      if (CONCAT11(DAT_20001889,DAT_20001888) == 1) {
        FUN_08009b94(DAT_20002030,(uint)DAT_20002032 * 0x19,0x28,5000,CONCAT11(DAT_20002117,DAT_20002116),(uint)DAT_2000202e * 0x19);
      }
      uVar2 = CONCAT11(DAT_20001889,DAT_20001888) - 1 & 0xffff;
      DAT_20001888 = (undefined1)uVar2;
      DAT_20001889 = (undefined1)(uVar2 >> 8);
    }
    DAT_20001840 = '\x18';
    DAT_20001849 = 0;
  }
  if (DAT_20001839 != '\0') {
    if ((DAT_20001843 < 0xb) || (DAT_20001842 != 0)) {
      iVar1 = FUN_0800c738();
      if ((iVar1 == 0) && (DAT_20001842 == 0)) {
        if (DAT_2000183d == '\0') {
          FUN_0800ac70(0);
          FUN_0800d134(10);
          DAT_2000183d = '\x06';
        }
        else {
          DAT_2000183d = DAT_2000183d + -1;
        }
      }
      else {
        DAT_2000183d = '\x12';
        DAT_20001817 = (DAT_20001817 & 0xdf) + 0x20;
      }
    }
    else if (DAT_2000183d == '\0') {
      FUN_0800ac70(0);
      FUN_0800d134(10);
      DAT_2000183d = '\x06';
    }
    else {
      DAT_2000183d = DAT_2000183d + -1;
    }
    DAT_2000183c = '\0';
    DAT_2000183a = 1;
    goto LAB_0800cd82;
  }
  if ((DAT_2000183a == '\0') && (DAT_20001834 != 0)) {
    FUN_08010aa8();
    FUN_0800af10();
    DAT_20001844 = 1;
    DAT_20001845 = 1;
    DAT_20001842 = 1;
    DAT_20001843 = 1;
    DAT_2000183c = '\x06';
    DAT_20001848 = 0;
    DAT_2000184d = 0;
    DAT_2000184e = 0;
    FUN_0800ac80(1);
    FUN_0800b19c(DAT_200005ec & 1);
  }
  if ((DAT_2000183a == '\x01') && (DAT_20001834 == 0)) {
    DAT_20001823 = DAT_20001823 & 0xef;
  }
  DAT_2000183a = DAT_20001834;
  iVar1 = FUN_0800acf4();
  if (iVar1 != 0) {
    if ((DAT_20001842 < 0xb) || (DAT_20001843 != 0)) {
      iVar1 = FUN_0800c788();
      if (iVar1 != 0) {
        if ('\0' < DAT_20001846) {
          FUN_0800ac70(1);
          DAT_20001846 = '\0';
          FUN_0800d134(4);
          DAT_20001866 = 1;
          goto LAB_0800cd48;
        }
      }
      iVar1 = FUN_0800c788();
      if ((iVar1 != 0) && (DAT_2000183c == '\x05')) {
        FUN_0800ac70(1);
        FUN_0800d134(4);
        DAT_20001866 = 1;
      }
    }
    else {
      FUN_0800ac70(1);
      DAT_20001866 = 1;
    }
  }
LAB_0800cd48:
  DAT_20001817 = (DAT_20001834 & 1) << 5 | DAT_20001817 & 0xdf;
  DAT_2000183d = '\x18';
  if (DAT_2000183c != '\0') {
    DAT_2000183c = DAT_2000183c + -1;
  }
LAB_0800cd82:
  if (DAT_20001845 != 0) {
    DAT_20001845 = DAT_20001845 - 1;
  }
  if (DAT_20001844 != 0) {
    DAT_20001844 = DAT_20001844 - 1;
  }
  if (DAT_20001843 != 0) {
    DAT_20001843 = DAT_20001843 - 1;
  }
  if (DAT_20001842 != 0) {
    DAT_20001842 = DAT_20001842 - 1;
  }
  return;
}



/* ==== 0800cdf0 FUN_0800cdf0 ==== */

void FUN_0800cdf0(void)

{
  undefined4 local_10;
  
  local_10 = 0;
  if ((((DAT_08500bf1 != '\0') || (DAT_08500bf2 != '\0')) || (DAT_08500bf3 != '\0')) || (DAT_08500bf4 != '\0')) {
    FUN_08011992(&DAT_08500bf1,4,&local_10);
  }
  return;
}



/* ==== 0800ce24 FUN_0800ce24 ==== */

void FUN_0800ce24(void)

{
  undefined4 local_8;
  
  local_8 = 0xaaaaaaaa;
  FUN_08011992(&DAT_08500bf1,4,&local_8);
  DAT_20002ba1 = 1;
  return;
}



/* ==== 0800ce4c FUN_0800ce4c ==== */

void FUN_0800ce4c(void)

{
  DAT_20002020 = 0;
  DAT_20002022 = 0xe2;
  DAT_20002023 = 9;
  DAT_20002024 = 0x7e;
  DAT_20002025 = 9;
  DAT_20002026 = 0xb0;
  DAT_20002027 = 9;
  DAT_20002028 = 0x34;
  DAT_20002029 = 0xd;
  DAT_2000202a = 0x66;
  DAT_2000202b = 0xd;
  DAT_2000202c = 2;
  DAT_2000202d = 0xd;
  DAT_2000202e = 0x14;
  DAT_20002030 = 100;
  DAT_20002031 = 0;
  DAT_20002032 = 3;
  DAT_20002034 = 1;
  DAT_20002036 = 0x66;
  DAT_20002037 = 0xd;
  DAT_20002038 = 0x98;
  DAT_20002039 = 0xd;
  DAT_2000203a = 0x34;
  DAT_2000203b = 0xd;
  DAT_2000203c = 1;
  DAT_2000203e = 0xaa;
  DAT_2000203f = 10;
  DAT_20002040 = 0x78;
  DAT_20002041 = 10;
  DAT_20002042 = 0xaa;
  DAT_20002043 = 10;
  DAT_20002044 = 0x46;
  DAT_20002045 = 10;
  DAT_20002046 = 0xe2;
  DAT_20002047 = 9;
  DAT_20002048 = 0x46;
  DAT_20002049 = 10;
  DAT_2000204a = 1;
  DAT_2000204c = 2;
  DAT_2000204d = 0xd;
  DAT_2000204e = 0x34;
  DAT_2000204f = 0xd;
  DAT_20002050 = 0x9e;
  DAT_20002051 = 0xc;
  DAT_20002052 = 2;
  DAT_20002053 = 0xd;
  DAT_20002054 = 0x34;
  DAT_20002055 = 0xd;
  DAT_20002056 = 0x9e;
  DAT_20002057 = 0xc;
  DAT_20002058 = 1;
  DAT_2000205a = 0x23;
  DAT_2000205b = 0;
  DAT_2000205c = 0x28;
  DAT_2000205d = 0;
  DAT_2000205e = 0x14;
  DAT_20002060 = 1;
  DAT_20002062 = 6;
  DAT_20002063 = 0;
  DAT_20002064 = 7;
  DAT_20002065 = 0;
  DAT_20002066 = 0x1e;
  DAT_20002068 = 1;
  DAT_2000206a = 0xe0;
  DAT_2000206b = 0x15;
  DAT_2000206c = 0x88;
  DAT_2000206d = 0x13;
  DAT_2000206e = 0x23;
  DAT_2000206f = 0x16;
  DAT_20002070 = 0x50;
  DAT_20002072 = 1;
  DAT_20002074 = 0x20;
  DAT_20002075 = 0x21;
  DAT_20002076 = 0x34;
  DAT_20002077 = 0x21;
  DAT_20002078 = 0x40;
  DAT_20002079 = 0x1f;
  DAT_2000207a = 10;
  DAT_2000207c = 1;
  DAT_2000207e = 0xf0;
  DAT_2000207f = 10;
  DAT_20002080 = 0xc4;
  DAT_20002081 = 9;
  DAT_20002082 = 0xb8;
  DAT_20002083 = 0xb;
  DAT_20002084 = 0x50;
  DAT_20002086 = 1;
  DAT_20002088 = 0xb8;
  DAT_20002089 = 0x10;
  DAT_2000208a = 0xcc;
  DAT_2000208b = 0x10;
  DAT_2000208c = 0x68;
  DAT_2000208d = 0x10;
  DAT_2000208e = 0x50;
  DAT_20002090 = 0x10;
  DAT_20002091 = 0xe;
  if (DAT_200005e0 == '\0') {
    DAT_20002092 = 0x14;
  }
  else {
    DAT_20002092 = 0x1e;
  }
  DAT_20002093 = 0;
  DAT_20002094 = 0xf0;
  DAT_20002095 = 0x20;
  DAT_20002096 = 100;
  DAT_20002097 = 0;
  DAT_20002098 = 10;
  DAT_2000209a = 0xc4;
  DAT_2000209b = 9;
  DAT_2000209c = 1;
  DAT_2000209d = 0;
  return;
}



/* ==== 0800d0a0 FUN_0800d0a0 ==== */

void FUN_0800d0a0(void)

{
  int iVar1;
  int iVar2;
  
  DAT_20000572 = DAT_2000056a;
  iVar2 = ((uint)DAT_2000056b << 0xc | (uint)DAT_2000056c << 4 | (int)(uint)DAT_2000056d >> 4) * 1000;
  iVar1 = iVar2 >> 0x14;
  DAT_20000574 = (short)iVar1;
  DAT_20000576 = (short)((int)(((DAT_2000056d & 0xf) << 0x10 | (uint)DAT_2000056e << 8 | (uint)DAT_2000056f) * 2000) >> 0x14) + -500;
  DAT_20001829 = (char)DAT_20000576;
  DAT_2000182a = (char)((ushort)DAT_20000576 >> 8);
  DAT_2000182b = (char)iVar1;
  DAT_2000182c = (char)(iVar2 >> 0x1c);
  return;
}



/* ==== 0800d120 FUN_0800d120 ==== */

undefined1 FUN_0800d120(uint param_1,uint param_2)

{
  return (&DAT_080120aa)[param_2 ^ param_1];
}



/* ==== 0800d134 FUN_0800d134 ==== */

void FUN_0800d134(undefined1 param_1)

{
  DAT_20001f1f = param_1;
  return;
}



/* ==== 0800d140 FUN_0800d140 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d140(int param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined4 uVar3;
  uint uVar4;
  
  if (param_1 < 0xfe) {
    FUN_080033c4(0x1451090,&DAT_20001e5c);
    DAT_20001e64 = (char)param_1;
    uVar3 = FUN_080081c8();
    FUN_080033c4(uVar3,&DAT_20001e60);
    DAT_20001e65 = FUN_080033a2(&DAT_2000222c);
    uVar1 = FUN_0800344e(DAT_200005ce,10);
    DAT_20001e66 = (undefined1)uVar1;
    DAT_20001e67 = (undefined1)((ushort)uVar1 >> 8);
    uVar1 = FUN_0800344e(DAT_200005d0,10);
    DAT_20001e68 = (undefined1)uVar1;
    DAT_20001e69 = (undefined1)((ushort)uVar1 >> 8);
    DAT_20001e6a = DAT_20001871;
    uVar2 = FUN_0800343a(DAT_20000520 + -0x1441c,10);
    if (0xff < uVar2) {
      uVar2 = 0xff;
    }
    DAT_20001e6b = (undefined1)uVar2;
    DAT_20001e6e = FUN_0800fda4(_DAT_20001825);
    DAT_20001e6f = FUN_0800fda4(_DAT_20001827);
    DAT_20001e70 = FUN_0800fda4(_DAT_200017df);
    DAT_20001e71 = FUN_0800fda4(_DAT_200017e1);
    uVar1 = FUN_0800344e(DAT_200005d8,10);
    DAT_20001e72 = (undefined1)uVar1;
    DAT_20001e73 = (undefined1)((ushort)uVar1 >> 8);
    uVar1 = FUN_0800343a(DAT_200005d4,10);
    DAT_20001e74 = (undefined1)uVar1;
    DAT_20001e75 = (undefined1)((ushort)uVar1 >> 8);
    DAT_20001e76 = (undefined1)_DAT_200017eb;
    DAT_20001e77 = (undefined1)((ushort)_DAT_200017eb >> 8);
    DAT_20001e78 = (undefined1)_DAT_200017ee;
    DAT_20001e79 = (undefined1)((ushort)_DAT_200017ee >> 8);
    DAT_20001e7a = (undefined1)(undefined2)DAT_200002f0;
    DAT_20001e7b = (undefined1)((ushort)(undefined2)DAT_200002f0 >> 8);
    FUN_080032e0(&DAT_20001e7c,&DAT_20001815,5);
    DAT_20001e81 = DAT_20001823;
    DAT_20001e82 = DAT_20001824;
    _DAT_200017f0 = FUN_080033a2(&DAT_20002230);
    DAT_20001e83 = (undefined1)_DAT_200017f0;
    DAT_20001e84 = (undefined1)((ushort)_DAT_200017f0 >> 8);
    DAT_20001e85 = 0x18;
    DAT_20001e86 = 3;
    DAT_20001e87 = DAT_20001831;
    DAT_20001e88 = FUN_0800344e(_DAT_2000182b,10);
    if ((param_1 == 0xef) || (param_1 == 0xf0)) {
      DAT_20001e8a = (char)param_1;
    }
    else if (param_1 == 0x30) {
      DAT_20001e8a = 0x30;
      DAT_20001e8b = DAT_2000185d;
    }
    else if (param_1 == 0x31) {
      uVar3 = FUN_080033a2(&DAT_20001e60);
      FUN_080033c4(uVar3,&DAT_2000186d);
      DAT_20001e8a = 0x31;
      DAT_20001e8b = DAT_2000184a;
      DAT_20001e8c = DAT_20001872;
      DAT_20001e8d = DAT_20001867;
      DAT_20001e8e = DAT_20001868;
      if (DAT_2000184a == '\x01') {
        DAT_20001875 = DAT_20001875 + '\x01';
      }
      else {
        DAT_20001875 = '\0';
      }
    }
    else if (param_1 == 1) {
      DAT_20001e8a = 1;
      DAT_20001e8b = DAT_20001865;
    }
    else {
      DAT_20001e8a = 0;
      for (uVar4 = 0; uVar4 < 0xd; uVar4 = uVar4 + 1 & 0xff) {
        (&DAT_20001e8b)[uVar4] = 0;
      }
    }
    DAT_20001e8f = DAT_20000658;
  }
  return;
}



/* ==== 0800d410 FUN_0800d410 ==== */

undefined4 FUN_0800d410(int param_1)

{
  short extraout_r1;
  uint uVar1;
  
  if (param_1 < 500) {
    FUN_0800344e(((uint)DAT_20000678 - param_1) + 999,500);
    FUN_0800dba8(extraout_r1 * 0x40 + 0x40,&DAT_20001f58,0x40);
    for (uVar1 = 0; uVar1 < 0x40; uVar1 = uVar1 + 1 & 0xff) {
      if ((&DAT_20001f58)[uVar1] != '\0') {
        return 1;
      }
    }
  }
  else {
    FUN_0800339a(&DAT_20001f58,0x40);
  }
  return 0;
}



/* ==== 0800d470 FUN_0800d470 ==== */

void FUN_0800d470(void)

{
  uint uVar1;
  
  DAT_20001eeb = 0xff;
  for (uVar1 = 0; uVar1 < 8; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_20001c24)[uVar1 * 0x40] = 0xff;
  }
  return;
}



/* ==== 0800d498 FUN_0800d498 ==== */

void FUN_0800d498(void)

{
  DAT_2000057a = 0xa5;
  return;
}



/* ==== 0800d4a4 FUN_0800d4a4 ==== */

void FUN_0800d4a4(void)

{
  int iVar1;
  short extraout_r1;
  undefined2 extraout_r1_00;
  
  FUN_0800344e(DAT_20000678,500);
  DAT_20000588 = DAT_20000588 + 1;
  if (DAT_20001e9d == '\0') {
    if (DAT_20001f1f == '\0') {
      if (DAT_2000057a == -0x5b) {
        DAT_2000057a = '\0';
        DAT_20001e9e = -0x5b;
        DAT_20001e9d = '\x01';
      }
    }
    else {
      DAT_20001e9e = '0';
      FUN_0800d140(DAT_20001f1f);
      FUN_080032e0(&DAT_20001eab,&DAT_20001e5c,0x40);
      DAT_20001e9d = '\x01';
      DAT_20001f1f = '\0';
    }
  }
  else if (DAT_20001e9e == '0') {
    iVar1 = FUN_0800dbf8(extraout_r1 * 0x40 + 0x40,&DAT_20001eab,0x40);
    if (iVar1 == 0) {
      DAT_20001e9e = '\0';
      DAT_20001e9d = '\0';
    }
    else {
      FUN_0800344e(extraout_r1 + 1,500);
      DAT_20001e9e = '1';
      DAT_20000678 = extraout_r1_00;
    }
  }
  else if (DAT_20001e9e == '1') {
    FUN_0800dbf8(0,&DAT_20000678,2);
    DAT_20001e9e = '\0';
    DAT_20001e9d = '\0';
  }
  else if (DAT_20001e9e == -0x5b) {
    if (DAT_2000057c < 0x200) {
      FUN_0800339a(&DAT_20001eab,0x40);
      FUN_0800dbf8((DAT_2000057c & 0x3ff) << 6,&DAT_20001eab,0x40);
      DAT_2000057c = DAT_2000057c + 1;
    }
    else {
      DAT_2000057c = 0;
      DAT_20001e9e = '\0';
      DAT_20001e9d = '\0';
      DAT_20000678 = 0;
    }
  }
  return;
}



/* ==== 0800d5d8 FUN_0800d5d8 ==== */

int FUN_0800d5d8(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = 0;
  if ((param_1 < 0x7b2) || (0x833 < param_1)) {
    param_6 = 0;
  }
  else {
    for (uVar3 = 0x7b2; (int)uVar3 < param_1; uVar3 = uVar3 + 1 & 0xffff) {
      iVar1 = FUN_08007f5c(uVar3);
      if (iVar1 == 0) {
        iVar2 = iVar2 + 0x1e13380;
      }
      else {
        iVar2 = iVar2 + 0x1e28500;
      }
    }
    for (uVar3 = 0; uVar3 < (param_2 - 1U & 0xff); uVar3 = uVar3 + 1 & 0xffff) {
      iVar2 = (uint)(byte)(&DAT_08011cd8)[uVar3] * 0x15180 + iVar2;
      iVar1 = FUN_08007f5c(param_1);
      if ((iVar1 != 0) && (uVar3 == 1)) {
        iVar2 = iVar2 + 0x15180;
      }
    }
    param_6 = param_5 * 0x3c + param_4 * 0xe10 + (param_3 + -1) * 0x15180 + iVar2 + param_6;
  }
  return param_6;
}



/* ==== 0800d67c FUN_0800d67c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d67c(undefined1 *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  short sVar4;
  undefined1 extraout_var;
  undefined1 extraout_var_00;
  undefined4 uVar5;
  int iVar6;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_1c;
  undefined4 local_18;
  
  uVar5 = FUN_080033a2(&DAT_20001f5c);
  FUN_0800f958(&local_2c,uVar5);
  local_18 = local_28;
  uVar2 = local_18;
  local_1c = local_2c;
  uVar1 = local_1c;
  local_18._3_1_ = (undefined1)((uint)local_28 >> 0x18);
  DAT_20001ba4 = local_18._3_1_;
  local_18._2_1_ = (undefined1)((uint)local_28 >> 0x10);
  DAT_20001ba5 = local_18._2_1_;
  local_18._1_1_ = (undefined1)((uint)local_28 >> 8);
  DAT_20001ba6 = local_18._1_1_;
  local_1c._3_1_ = (undefined1)((uint)local_2c >> 0x18);
  DAT_20001ba7 = local_1c._3_1_;
  local_1c._2_1_ = (undefined1)((uint)local_2c >> 0x10);
  DAT_20001ba8 = local_1c._2_1_;
  local_1c._1_1_ = (undefined1)((uint)local_2c >> 8);
  DAT_20001ba9 = local_1c._1_1_;
  *param_1 = local_18._3_1_;
  param_1[1] = DAT_20001ba5;
  param_1[2] = DAT_20001ba6;
  param_1[3] = DAT_20001ba7;
  param_1[4] = DAT_20001ba8;
  param_1[5] = DAT_20001ba9;
  param_1[6] = DAT_20001f61;
  param_1[7] = (char)((ushort)_DAT_20001f62 >> 8);
  param_1[8] = DAT_20001f62;
  param_1[9] = (char)((ushort)_DAT_20001f64 >> 8);
  param_1[10] = DAT_20001f64;
  param_1[0xb] = DAT_20001f66;
  sVar4 = (DAT_20001f6a + 0x111) * 10;
  param_1[0xc] = (char)((ushort)sVar4 >> 8);
  param_1[0xd] = (char)sVar4;
  sVar4 = (DAT_20001f6b + 0x111) * 10;
  param_1[0xe] = (char)((ushort)sVar4 >> 8);
  param_1[0xf] = (char)sVar4;
  sVar4 = (DAT_20001f6c + 0x111) * 10;
  param_1[0x10] = (char)((ushort)sVar4 >> 8);
  param_1[0x11] = (char)sVar4;
  sVar4 = (DAT_20001f6d + 0x111) * 10;
  param_1[0x12] = (char)((ushort)sVar4 >> 8);
  param_1[0x13] = (char)sVar4;
  param_1[0x14] = DAT_20001f6f;
  param_1[0x15] = DAT_20001f6e;
  param_1[0x16] = (char)((ushort)_DAT_20001f70 >> 8);
  param_1[0x17] = DAT_20001f70;
  local_1c = uVar1;
  local_18 = uVar2;
  FUN_0800344e(_DAT_20001f72,10,DAT_20001f73,DAT_20001f72,uVar5);
  param_1[0x18] = extraout_var;
  uVar3 = FUN_0800344e(_DAT_20001f72,10);
  param_1[0x19] = uVar3;
  FUN_0800344e(_DAT_20001f76,10);
  param_1[0x1a] = extraout_var_00;
  uVar3 = FUN_0800344e(_DAT_20001f76,10);
  param_1[0x1b] = uVar3;
  param_1[0x1c] = DAT_20001f78;
  param_1[0x1d] = DAT_20001f79;
  param_1[0x1e] = DAT_20001f7c;
  param_1[0x1f] = DAT_20001f7d;
  param_1[0x20] = DAT_20001f7e;
  param_1[0x21] = DAT_20001f7a;
  param_1[0x22] = DAT_20001f80;
  param_1[0x23] = DAT_20001f7f;
  iVar6 = (uint)(DAT_20001f81 >> 4) * 10 + (DAT_20001f81 & 0xf) + (DAT_20001f82 & 0xf) * 100 +
          ((int)(uint)CONCAT11(DAT_20001f82,DAT_20001f81) >> 0xc) * 1000;
  param_1[0x24] = (char)((uint)iVar6 >> 8);
  param_1[0x25] = (char)iVar6;
  param_1[0x26] = DAT_20001f83;
  param_1[0x27] = DAT_20001f84;
  param_1[0x28] = DAT_20001f87;
  param_1[0x29] = DAT_20001f88;
  param_1[0x2a] = DAT_20001f89;
  param_1[0x2b] = DAT_20001f8a;
  param_1[0x2c] = DAT_20001f8b;
  param_1[0x2d] = DAT_20001f8c;
  param_1[0x2e] = DAT_20001f8d;
  param_1[0x2f] = DAT_20001f60;
  return;
}



/* ==== 0800d968 FUN_0800d968 ==== */

undefined4 FUN_0800d968(int param_1,int param_2,int param_3)

{
  undefined1 uVar1;
  undefined1 uVar2;
  uint uVar3;
  uint uVar4;
  undefined1 local_40 [6];
  undefined1 auStack_3a [26];
  int local_20;
  int iStack_1c;
  int iStack_18;
  
  local_20 = param_1;
  iStack_1c = param_2;
  iStack_18 = param_3;
  FUN_08007f98(1,6);
  FUN_0800fd7a(DAT_20000680);
  for (uVar4 = 0; uVar4 < 4; uVar4 = uVar4 + 1 & 0xff) {
    FUN_080084e0(*(undefined1 *)(local_20 * 4 + 0x8012082 + uVar4),(undefined1)DAT_20000680);
  }
  for (uVar4 = 0; (int)uVar4 < param_3; uVar4 = uVar4 + 1 & 0xff) {
    uVar2 = FUN_080084e0(0xff,(undefined1)DAT_20000680);
    local_40[uVar4] = uVar2;
  }
  FUN_0800fd7a(DAT_20000680);
  FUN_08008194(1,6);
  FUN_0800fd7a((DAT_20000680 & 0x7fff) << 1);
  uVar4 = 0;
  while( true ) {
    if ((int)(((uint)(param_3 >> 0x1f) >> 0x1d) + param_3) >> 3 <= (int)uVar4) {
      return 1;
    }
    uVar2 = auStack_3a[uVar4 * 8];
    uVar1 = auStack_3a[uVar4 * 8 + 1];
    uVar3 = FUN_0800db4c(local_40 + uVar4 * 8);
    if (CONCAT11(uVar2,uVar1) != uVar3) break;
    for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1 & 0xffff) {
      *(undefined1 *)(param_2 + uVar4 * 8 + uVar3) = local_40[uVar4 * 8 + uVar3];
    }
    uVar4 = uVar4 + 1 & 0xffff;
  }
  return 0;
}



/* ==== 0800da48 FUN_0800da48 ==== */

undefined4 FUN_0800da48(int param_1,undefined1 *param_2,int param_3)

{
  undefined2 uVar1;
  uint uVar2;
  uint uVar3;
  uint local_44;
  undefined1 local_40 [32];
  int local_20;
  undefined1 *puStack_1c;
  int iStack_18;
  
  local_20 = param_1;
  puStack_1c = param_2;
  iStack_18 = param_3;
  FUN_0800339e(local_40,0x20);
  local_44 = (((uint)(param_3 >> 0x1f) >> 0x1d) + param_3 & 0x7ff) >> 3;
  if (param_3 == 1) {
    local_40[0] = *param_2;
  }
  else {
    for (uVar3 = 0; (int)uVar3 < (int)(((uint)(param_3 >> 0x1f) >> 0x1d) + param_3) >> 3; uVar3 = uVar3 + 1 & 0xff) {
      local_44 = local_44 - 1 & 0xff;
      uVar1 = FUN_0800db4c(param_2 + uVar3 * 8);
      param_2[uVar3 * 8 + 6] = (char)((ushort)uVar1 >> 8);
      param_2[uVar3 * 8 + 7] = (char)uVar1;
      for (uVar2 = 0; uVar2 < 8; uVar2 = uVar2 + 1 & 0xff) {
        local_40[local_44 * 8 + uVar2] = param_2[uVar3 * 8 + uVar2];
      }
    }
  }
  FUN_08007f98(1,6);
  FUN_0800fd7a((DAT_20000680 & 0x7fff) << 1);
  for (uVar3 = 0; uVar3 < 4; uVar3 = uVar3 + 1 & 0xff) {
    FUN_080084e0(*(undefined1 *)(local_20 * 4 + 0x8012082 + uVar3),(undefined1)DAT_20000680);
    FUN_0800fd7a(DAT_20000680);
  }
  for (uVar3 = 0; (int)uVar3 < param_3; uVar3 = uVar3 + 1 & 0xff) {
    FUN_080084e0(local_40[uVar3],(undefined1)DAT_20000680);
    FUN_0800fd7a(DAT_20000680);
  }
  FUN_0800fd7a(DAT_20000680);
  FUN_08008194(1,6);
  FUN_0800fd7a((DAT_20000680 & 0x7fff) << 1);
  return 0;
}



/* ==== 0800db4c FUN_0800db4c ==== */

void FUN_0800db4c(int param_1)

{
  uint uVar1;
  byte bVar2;
  ushort uVar3;
  
  uVar3 = 0x20;
  for (uVar1 = 0; uVar1 < 6; uVar1 = uVar1 + 1 & 0xff) {
    uVar3 = uVar3 ^ (ushort)*(byte *)(param_1 + uVar1) << 8;
    for (bVar2 = 0; bVar2 < 8; bVar2 = bVar2 + 1) {
      if ((uVar3 & 0x8000) == 0) {
        uVar3 = uVar3 << 1;
      }
      else {
        uVar3 = uVar3 << 1 ^ 0x8b32;
      }
    }
  }
  return;
}



/* ==== 0800db90 FUN_0800db90 ==== */

void FUN_0800db90(void)

{
  return;
}



/* ==== 0800db94 FUN_0800db94 ==== */

void FUN_0800db94(void)

{
  FUN_08006eda(0,2,&DAT_20000678,6);
  return;
}



/* ==== 0800dba8 FUN_0800dba8 ==== */

undefined4 FUN_0800dba8(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (((param_1 < 0x7d41) && (-1 < param_1)) && (param_3 < 0x41)) {
    uVar1 = FUN_08006eda(param_1,2,param_2,param_3,param_4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800dbdc FUN_0800dbdc ==== */

void FUN_0800dbdc(void)

{
  return;
}



/* ==== 0800dbde FUN_0800dbde ==== */

void FUN_0800dbde(void)

{
  FUN_08007fc4(3,0xb,5);
  FUN_08007fc4(3,10,5);
  return;
}



/* ==== 0800dbf8 FUN_0800dbf8 ==== */

undefined4 FUN_0800dbf8(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (((param_1 < 0x7d41) && (-1 < param_1)) && (param_3 < 0x41)) {
    uVar1 = FUN_08006fa4(param_1,2,param_2,param_3,param_4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800dc2c FUN_0800dc2c ==== */

undefined2 FUN_0800dc2c(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  uVar1 = FUN_08008944(*param_1,param_1[1],param_3,param_4,param_4);
  uVar2 = FUN_08008944(param_1[2],param_1[3]);
  return CONCAT11(uVar1,uVar2);
}



/* ==== 0800dc5c FUN_0800dc5c ==== */

int FUN_0800dc5c(uint param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int extraout_r1;
  int extraout_r1_00;
  int local_20;
  
  local_20 = 0x1e;
  if (param_1 < 56000) {
    local_20 = FUN_0800344e(DAT_20000268,100);
  }
  else if (param_1 < 86000) {
    FUN_0800343a(param_1 - 56000,2000);
    iVar2 = FUN_0800343a(param_1 - 56000,2000);
    iVar3 = FUN_0800344e((&DAT_20000268)[iVar2],100);
    iVar2 = FUN_0800344e((&DAT_20000268)[iVar2 + 1],100);
    FUN_0800344e((2000 - extraout_r1) * iVar3 + extraout_r1 * iVar2,2000);
  }
  else {
    local_20 = FUN_0800344e(DAT_200002a4,100);
  }
  iVar2 = FUN_0800344e(local_20 * param_2,100);
  param_1 = param_1 - iVar2;
  if (param_1 < 56000) {
    sVar1 = FUN_0800344e(DAT_20000268,100);
    iVar2 = (int)sVar1;
  }
  else if (param_1 < 86000) {
    FUN_0800343a(param_1 - 56000,2000);
    iVar2 = FUN_0800343a(param_1 - 56000,2000);
    iVar3 = FUN_0800344e((&DAT_20000268)[iVar2],100);
    iVar2 = FUN_0800344e((&DAT_20000268)[iVar2 + 1],100);
    sVar1 = FUN_0800344e((2000 - extraout_r1_00) * iVar3 + extraout_r1_00 * iVar2,2000);
    iVar2 = (int)sVar1;
  }
  else {
    sVar1 = FUN_0800344e(DAT_200002a4,100);
    iVar2 = (int)sVar1;
  }
  return iVar2;
}



/* ==== 0800dd88 FUN_0800dd88 ==== */

int FUN_0800dd88(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = FUN_0800344e(param_1 * 10000,0xfff - param_1,param_1 * 10000,param_4,param_4);
  for (uVar2 = 0; (uVar2 < 0x92 && (uVar1 <= (uint)(&DAT_08011ce4)[uVar2])); uVar2 = uVar2 + 1 & 0xff) {
  }
  return uVar2 - 0x28;
}



/* ==== 0800ddcc FUN_0800ddcc ==== */

int FUN_0800ddcc(uint param_1)

{
  uint uVar1;
  
  for (uVar1 = 0; (uVar1 < 0x92 && (param_1 <= (uint)(&DAT_08011ce4)[uVar1])); uVar1 = uVar1 + 1 & 0xff) {
  }
  return uVar1 - 0x28;
}



/* ==== 0800ddf8 FUN_0800ddf8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800ddf8(void)

{
  undefined4 uVar1;
  
  if (_DAT_0803b000 == 0x145b5fad) {
    uVar1 = 1;
  }
  else {
    if (_DAT_0803b000 != -1) {
      FUN_0800de20();
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800de20 FUN_0800de20 ==== */

void FUN_0800de20(void)

{
  FUN_080118b2(&DAT_0803b000);
  return;
}



/* ==== 0800de30 FUN_0800de30 ==== */

void FUN_0800de30(void)

{
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  local_18 = 0x145b5fad;
  uStack_14 = 0xffffffff;
  uStack_10 = 0xffffffff;
  FUN_08011900(&DAT_0803b000,4,&local_18,(int)register0x00000054 + -0xc);
  return;
}



/* ==== 0800de54 FUN_0800de54 ==== */

void FUN_0800de54(void)

{
  DAT_200006ac = DAT_200006ac + 1;
  return;
}



/* ==== 0800de64 FUN_0800de64 ==== */

void FUN_0800de64(void)

{
  DAT_200006b0 = DAT_200006b0 + 1;
  return;
}



/* ==== 0800de74 FUN_0800de74 ==== */

void FUN_0800de74(void)

{
  DAT_200006b4 = DAT_200006b4 + 1;
  return;
}



/* ==== 0800de84 FUN_0800de84 ==== */

void FUN_0800de84(void)

{
  DAT_200006b8 = DAT_200006b8 + 1;
  return;
}



/* ==== 0800de94 FUN_0800de94 ==== */

void FUN_0800de94(void)

{
  DAT_200006bc = DAT_200006bc + 1;
  return;
}



/* ==== 0800dea4 FUN_0800dea4 ==== */

void FUN_0800dea4(void)

{
  DAT_200006c0 = DAT_200006c0 + 1;
  return;
}



/* ==== 0800deb4 FUN_0800deb4 ==== */

void FUN_0800deb4(void)

{
  DAT_200006c4 = DAT_200006c4 + 1;
  return;
}



/* ==== 0800dec4 FUN_0800dec4 ==== */

void FUN_0800dec4(void)

{
  DAT_200006c8 = DAT_200006c8 + 1;
  return;
}



/* ==== 0800ded4 vec1_0800ded4 ==== */

void vec1_0800ded4(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080075b8(1);
  cVar2 = FUN_080075b8(0x21);
  if (cVar1 != '\0') {
    FUN_08007114(1);
    FUN_0800de54();
  }
  if (cVar2 != '\0') {
    FUN_08007114(0x21);
    FUN_0800de94();
  }
  return;
}



/* ==== 0800df0c vec2_0800df0c ==== */

void vec2_0800df0c(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080075b8(2);
  cVar2 = FUN_080075b8(0x22);
  if (cVar1 != '\0') {
    FUN_08007114(2);
    FUN_0800de64();
  }
  if (cVar2 != '\0') {
    FUN_08007114(0x22);
    FUN_0800dea4();
  }
  return;
}



/* ==== 0800df44 vec3_0800df44 ==== */

void vec3_0800df44(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080075b8(3);
  cVar2 = FUN_080075b8(0x23);
  if (cVar1 != '\0') {
    FUN_08007114(3);
    FUN_0800de74();
  }
  if (cVar2 != '\0') {
    FUN_08007114(0x23);
    FUN_0800deb4();
  }
  return;
}



/* ==== 0800df7c vec4_0800df7c ==== */

void vec4_0800df7c(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080075b8(4);
  cVar2 = FUN_080075b8(0x24);
  if (cVar1 != '\0') {
    FUN_08007114(4);
    FUN_0800de84();
  }
  if (cVar2 != '\0') {
    FUN_08007114(0x24);
    FUN_0800dec4();
  }
  return;
}



/* ==== 0800dfb4 FUN_0800dfb4 ==== */

void FUN_0800dfb4(void)

{
  FUN_08007fc4(0,3);
  return;
}



/* ==== 0800dfc2 FUN_0800dfc2 ==== */

void FUN_0800dfc2(void)

{
  FUN_08006e2e(1);
  return;
}



/* ==== 0800dfcc FUN_0800dfcc ==== */

void FUN_0800dfcc(void)

{
  FUN_08006e2e(0);
  return;
}



/* ==== 0800dfd6 FUN_0800dfd6 ==== */

uint FUN_0800dfd6(uint param_1)

{
  return (~((param_1 & 0xf) + ((param_1 & 0xff) >> 4) + ((param_1 & 0xfff) >> 8)) + 1 & 0xff) * 0x1000 + (param_1 & 0xfff) & 0xffff;
}



/* ==== 0800e00c FUN_0800e00c ==== */

void FUN_0800e00c(void)

{
  int iVar1;
  
  iVar1 = FUN_0800f288(&DAT_200008b4,"thread_entry1",&LAB_0800fdcc_1,1,&DAT_2000092c,0x400,6,10);
  if (iVar1 == 0) {
    FUN_0800f340(&DAT_200008b4);
  }
  iVar1 = FUN_0800f288(&DAT_20000d2c,"thread_entry2",&LAB_0800fde4_1,2,&DAT_20000da4,0x400,5,10);
  if (iVar1 == 0) {
    FUN_0800f340(&DAT_20000d2c);
  }
  iVar1 = FUN_0800f288(&DAT_200011a4,"thread_entry3",&LAB_0800fe48_1,3,&DAT_2000121c,0x100,5,10);
  if (iVar1 == 0) {
    FUN_0800f340(&DAT_200011a4);
  }
  iVar1 = FUN_0800f288(&DAT_2000131c,"thread_entry4",&LAB_0800fe5e_1,3,&DAT_20001394,0x400,5,10);
  if (iVar1 == 0) {
    FUN_0800f340(&DAT_2000131c);
  }
  DAT_20002ba0 = 0;
  FUN_0800f24c(0x800e17d);
  FUN_0800e438();
  FUN_08008194(2,9);
  FUN_080042ec();
  FUN_080041e0();
  FUN_0800f6d4();
  FUN_0800b2d0();
  FUN_080098b4();
  FUN_0800dfb4();
  FUN_08004a3c();
  FUN_08008194(2,8);
  do {
    FUN_0800f106(0xfa);
    FUN_080045d4();
    FUN_0800ba74();
  } while( true );
}



/* ==== 0800e17c FUN_0800e17c ==== */

void FUN_0800e17c(void)

{
  if (DAT_20000200 == '\0') {
    FUN_0800c1dc();
    DAT_20000200 = '\x01';
  }
  if (DAT_20002ba1 == '\x01') {
    FUN_080033c4(0,&DAT_2000221c);
    FUN_0800e314();
    DataSynchronizationBarrier(0xf);
    DAT_e000ed0c = 0x5fa0004;
    DataSynchronizationBarrier(0xf);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (DAT_20000540 == '\x01') {
    FUN_0800e52c();
    DAT_20000540 = '\0';
  }
  if (DAT_20001862 != '\0') {
    FUN_08009958();
    DAT_20001862 = '\0';
  }
  FUN_08009620();
  return;
}



/* ==== 0800e230 FUN_0800e230 ==== */

void FUN_0800e230(void)

{
  FUN_0800ec8c();
  FUN_0800e00c();
  return;
}



/* ==== 0800e240 FUN_0800e240 ==== */

bool FUN_0800e240(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  longlong lVar7;
  
  uVar3 = 0;
  iVar4 = 0;
  iVar5 = *(int *)(&DAT_200005b8 + param_1 * 4);
  for (uVar2 = 0; uVar2 < 0x80; uVar2 = uVar2 + 1 & 0xffff) {
    uVar1 = FUN_080033a2(uVar2 * 4 + iVar5);
    bVar6 = CARRY4(uVar1,uVar3);
    uVar3 = uVar1 + uVar3;
    iVar4 = iVar4 + (uint)bVar6;
  }
  lVar7 = FUN_080033d4(iVar5 + 0x200);
  return lVar7 == CONCAT44(iVar4,uVar3);
}



/* ==== 0800e288 FUN_0800e288 ==== */

void FUN_0800e288(undefined4 param_1)

{
  FUN_080033c4(0x20220430,&DAT_2000221c);
  FUN_0800ce4c();
  FUN_0800c888();
  FUN_0800c268(param_1);
  return;
}



/* ==== 0800e2ac FUN_0800e2ac ==== */

undefined4 FUN_0800e2ac(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800e240(0);
  if (iVar1 == 0) {
    iVar1 = FUN_0800e240(1);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      func_0x0800e2dc(1);
      uVar2 = 2;
    }
  }
  else {
    func_0x0800e2dc(0);
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 0800e314 FUN_0800e314 ==== */

undefined4 FUN_0800e314(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_08006b7a(0x850023c,&DAT_20001890,0x14);
  iVar1 = FUN_0800e240(1);
  if (iVar1 == 0) {
    FUN_0800e3ac(1);
    iVar1 = FUN_0800e240(1);
    if (iVar1 == 0) {
      iVar1 = FUN_0800e240(0);
      if (iVar1 == 0) {
        FUN_0800e3ac(0);
        iVar1 = FUN_0800e240(0);
        if (iVar1 == 0) {
          uVar2 = 0;
        }
        else {
          uVar2 = 1;
        }
      }
      else {
        uVar2 = 0;
      }
    }
    else {
      FUN_0800e3ac(0);
      iVar1 = FUN_0800e240(0);
      if (iVar1 == 0) {
        uVar2 = 2;
      }
      else {
        uVar2 = 3;
      }
    }
  }
  else {
    FUN_0800e3ac(0);
    iVar1 = FUN_0800e240(0);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      FUN_0800e3ac(1);
      iVar1 = FUN_0800e240(1);
      if (iVar1 == 0) {
        uVar2 = 1;
      }
      else {
        uVar2 = 3;
      }
    }
  }
  return uVar2;
}



/* ==== 0800e3ac FUN_0800e3ac ==== */

longlong FUN_0800e3ac(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  uint local_20;
  
  DAT_200005b4 = FUN_080118b2(*(undefined4 *)(&DAT_200005b8 + param_1 * 4));
  DAT_200005b4 = FUN_080118b2(*(int *)(&DAT_200005b8 + param_1 * 4) + 0x200);
  FUN_0800340e(0,0,&DAT_20002220);
  local_20 = param_2;
  for (uVar2 = 0; uVar2 < 0x80; uVar2 = uVar2 + 1 & 0xffff) {
    lVar3 = FUN_080033d4(&DAT_20002220);
    uVar1 = FUN_080033a2(&DAT_20002020 + uVar2 * 4);
    local_20 = (uint)(lVar3 + (ulonglong)uVar1);
    FUN_0800340e(local_20,(int)(lVar3 + (ulonglong)uVar1 >> 0x20),&DAT_20002220);
  }
  DAT_200005b4 = FUN_08011900(*(undefined4 *)(&DAT_200005b8 + param_1 * 4),0x20c,&DAT_20002020);
  return (ulonglong)local_20 << 0x20;
}



/* ==== 0800e438 FUN_0800e438 ==== */

void FUN_0800e438(void)

{
  FUN_08007fc4(2,6,4);
  FUN_08007fc4(2,8,4);
  FUN_08007fc4(2,9,4);
  FUN_08007fc4(2,7,0);
  FUN_08007fc4(2,5,0);
  FUN_08007fc4(2,10,0);
  return;
}



/* ==== 0800e478 FUN_0800e478 ==== */

void FUN_0800e478(void)

{
  FUN_08007f98(2,6);
  FUN_08007f98(2,8);
  FUN_08007f98(2,9);
  FUN_08006d9c(1);
  FUN_08006e04(1);
  FUN_08006dc6(1);
  DAT_200006c4 = 0;
  if (DAT_2000184a == '\0') {
    DAT_20001859 = 0;
    DAT_2000185a = 0;
    FUN_08008254(1);
    FUN_080083a4();
    FUN_08008300(3);
    DAT_20000541 = 0;
    DAT_20000542 = 0;
    DAT_20000543 = 0;
    DAT_20000544 = 1;
    DAT_20000545 = 1;
    DAT_20000546 = 1;
    DAT_20000547 = 1;
    FUN_0800834c(&DAT_20000541);
  }
  DAT_2000185d = 0;
  FUN_080033c4(0x54600,&DAT_20001855);
  return;
}



/* ==== 0800e50c FUN_0800e50c ==== */

void FUN_0800e50c(void)

{
  FUN_08008194(2,6);
  FUN_08006d9c(0);
  FUN_08006e04(0);
  FUN_080082d4();
  FUN_08008400();
  return;
}



/* ==== 0800e52c FUN_0800e52c ==== */

void FUN_0800e52c(undefined4 param_1,uint param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  int extraout_r1;
  short sVar3;
  short sVar4;
  bool bVar5;
  undefined4 local_20;
  uint local_1c;
  uint local_18;
  
  uVar2 = DAT_e000e010;
  DAT_e000e010 = uVar2 & 0xfffc;
  local_20 = param_2;
  local_1c = param_3;
  local_18 = param_4;
  if (DAT_2000184a == '\0') {
    iVar1 = FUN_0800bf9c();
    if (iVar1 == 0) {
      uVar2 = DAT_e000e010;
      DAT_e000e010 = uVar2 | 3;
      return;
    }
  }
  else {
    iVar1 = FUN_0800bf14();
    if (iVar1 == 0) {
      uVar2 = DAT_e000e010;
      DAT_e000e010 = uVar2 | 3;
      return;
    }
  }
  switchD_08004c86::caseD_17();
  FUN_08004264();
  FUN_0800db90();
  FUN_08009b64();
  FUN_0800f818();
  FUN_0800e478();
  FUN_0800dfc2();
  sVar4 = 0;
  while( true ) {
    local_18 = (uint)DAT_200007f0;
    uVar2 = DAT_e000ed10;
    DAT_e000ed10 = uVar2 | 4;
    WaitForInterrupt();
    FUN_08009620();
    sVar3 = CONCAT11(DAT_2000185a,DAT_20001859);
    if (DAT_2000184a == '\0') {
      FUN_080081f0(&local_20);
      sVar3 = CONCAT11(DAT_2000185a,DAT_20001859);
      if (0x32 < ((((int)(uint)local_20._1_1_ >> 4) * 10 + (local_20._1_1_ & 0xf)) * 0x3c + ((int)(local_20 & 0xff) >> 4) * 10 + (local_20 & 0xf) &
                 0xffff)) {
        FUN_0800834c(&DAT_20000541);
        sVar3 = ((ushort)(((uint)DAT_2000185a << 0x18) >> 0x10) | (ushort)DAT_20001859) + 1;
        if (0x474 < (int)((int)((uint)DAT_2000185a << 0x18) >> 0x10 | (uint)DAT_20001859)) {
          sVar4 = ((ushort)(((uint)DAT_2000185c << 0x18) >> 0x10) | (ushort)DAT_2000185b) + 1;
          goto code_r0x0800e7e4;
        }
      }
    }
    else if ((DAT_20001875 < 6) &&
            (sVar3 = ((ushort)(((uint)DAT_2000185a << 0x18) >> 0x10) | (ushort)DAT_20001859) + 1,
            0x474 < (int)((int)((uint)DAT_2000185a << 0x18) >> 0x10 | (uint)DAT_20001859))) {
      sVar4 = ((ushort)(((uint)DAT_2000185c << 0x18) >> 0x10) | (ushort)DAT_2000185b) + 1;
      goto code_r0x0800e7e4;
    }
    DAT_2000185a = (byte)((ushort)sVar3 >> 8);
    DAT_20001859 = (byte)sVar3;
    sVar3 = 2000;
    do {
      bVar5 = sVar3 != 0;
      sVar3 = sVar3 + -1;
    } while (bVar5);
    uVar2 = FUN_08007fac(0,3);
    if (((((~(uVar2 >> 3) & 1) != 0) || (uVar2 = FUN_08007fac(2,5), (uVar2 & 0x20) != 0)) || (uVar2 = FUN_08007fac(2,10), (~(uVar2 >> 10) & 1) != 0))
       || (5 < DAT_200006c4)) break;
    sVar3 = sVar4 + 1;
    FUN_0800344e(sVar4,1);
    sVar4 = sVar3;
    if (extraout_r1 == 0) {
      FUN_08008194(2,9);
      local_1c = 2000;
      do {
        uVar2 = local_1c - 1 & 0xffff;
        bVar5 = local_1c != 0;
        local_1c = uVar2;
      } while (bVar5);
      FUN_08007f98(2,9);
    }
  }
  uVar2 = FUN_08007fac(2,5);
  if ((uVar2 & 0x20) != 0) {
    DAT_20001846 = 0x14;
    DAT_2000185d = DAT_2000185d | 1;
  }
  uVar2 = FUN_08007fac(2,10);
  if ((~(uVar2 >> 10) & 1) != 0) {
    DAT_2000185d = DAT_2000185d | 2;
  }
  uVar2 = FUN_08007fac(0,3);
  if ((~(uVar2 >> 3) & 1) != 0) {
    DAT_2000185d = DAT_2000185d | 8;
  }
  uVar2 = FUN_08007fac(7,2);
  if ((uVar2 & 4) != 0) {
    DAT_2000185d = DAT_2000185d | 4;
  }
  if (5 < DAT_200006c4) {
    DAT_2000185d = DAT_2000185d | 0x80;
  }
  sVar3 = 0;
  sVar4 = 0;
code_r0x0800e7e4:
  DAT_2000185a = (byte)((ushort)sVar3 >> 8);
  DAT_20001859 = (byte)sVar3;
  DAT_2000185c = (byte)((ushort)sVar4 >> 8);
  DAT_2000185b = (byte)sVar4;
  FUN_080042f4();
  FUN_08009b8c();
  if (DAT_200005e0 != '\0') {
    FUN_080116d4();
  }
  FUN_0800426c();
  FUN_0800dbde();
  FUN_0800f820();
  FUN_0800c118();
  FUN_0800dfcc();
  FUN_08004ad4();
  FUN_0800e50c();
  uVar2 = DAT_e000e010;
  DAT_e000e010 = uVar2 | 3;
  FUN_0800ac80(1);
  return;
}



/* ==== 0800e850 FUN_0800e850 ==== */

void FUN_0800e850(void)

{
  short sVar1;
  ushort extraout_r1;
  uint uVar2;
  uint extraout_r1_00;
  int extraout_r1_01;
  uint extraout_r1_02;
  
  if (CONCAT11(DAT_2000185f,DAT_2000185e) == 0) {
    if ((DAT_2000188c == '\x04') || (DAT_2000188c == '\x04')) {
      FUN_08007f98(2,8);
    }
    else if (DAT_20001838 == '\0') {
      if ((DAT_20000548 & 0xf) < 0xf) {
        FUN_08007f98(2,8);
      }
      else {
        FUN_08008194(2,8);
      }
    }
    else if ((int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832) < 1) {
      FUN_0800343a(DAT_20000548,0x14);
      if (extraout_r1_00 < 9) {
        FUN_08007f98(2,8);
      }
      else {
        FUN_08008194(2,8);
      }
    }
    else if ((DAT_20000548 & 0xf) == 0) {
      FUN_08007f98(2,8);
    }
    else {
      FUN_08008194(2,8);
    }
  }
  else {
    FUN_080081a8(2,8);
    uVar2 = CONCAT11(DAT_2000185f,DAT_2000185e) - 1 & 0xffff;
    DAT_2000185e = (undefined1)uVar2;
    DAT_2000185f = (undefined1)(uVar2 >> 8);
  }
  sVar1 = FUN_08010cac();
  DAT_20001860 = (undefined1)sVar1;
  DAT_20001861 = (undefined1)((ushort)sVar1 >> 8);
  if (CONCAT11(DAT_2000185f,DAT_2000185e) == 0) {
    if ((DAT_2000188c == '\x04') || (DAT_2000188c == '\x04')) {
      FUN_08007f98(2,9);
    }
    else if (sVar1 == 0) {
      if (DAT_20001839 == '\x01') {
        FUN_08008194(2,9);
      }
      else {
        FUN_08007f98(2,9);
      }
    }
    else {
      FUN_0800343a(DAT_20000548,0x28);
      FUN_0800344e(CONCAT11(DAT_20001861,DAT_20001860),10);
      if ((int)extraout_r1_02 < 10) {
        if (CONCAT11(DAT_20001861,DAT_20001860) < 10) {
          FUN_08007f98(2,9);
        }
        else {
          FUN_08008194(2,9);
        }
      }
      else if ((int)extraout_r1_02 < (int)((uint)extraout_r1 * 2 + 10)) {
        if ((extraout_r1_02 & 1) == 0) {
          FUN_08007f98(2,9);
        }
        else {
          FUN_08008194(2,9);
        }
      }
      else {
        FUN_08007f98(2,9);
      }
    }
  }
  else {
    FUN_0800343a(DAT_20000548,6);
    if (extraout_r1_01 == 0) {
      FUN_08007f98(2,9);
    }
  }
  DAT_20000548 = DAT_20000548 + 1;
  return;
}



/* ==== 0800ea24 FUN_0800ea24 ==== */

bool FUN_0800ea24(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  longlong lVar7;
  
  uVar3 = 0;
  iVar4 = 0;
  iVar5 = *(int *)(&DAT_200005c4 + param_1 * 4);
  for (uVar2 = 0; uVar2 < 0x45; uVar2 = uVar2 + 1 & 0xffff) {
    uVar1 = FUN_080033a2(uVar2 * 4 + iVar5);
    bVar6 = CARRY4(uVar1,uVar3);
    uVar3 = uVar1 + uVar3;
    iVar4 = iVar4 + (uint)bVar6;
  }
  lVar7 = FUN_080033d4(iVar5 + 0x114);
  return lVar7 == CONCAT44(iVar4,uVar3);
}



/* ==== 0800ea6c FUN_0800ea6c ==== */

void FUN_0800ea6c(void)

{
  FUN_080033c4(0x20220430,&DAT_2000233c);
  FUN_080033c4(0x1441c,&DAT_2000223c);
  return;
}



/* ==== 0800ea90 FUN_0800ea90 ==== */

undefined4 FUN_0800ea90(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800ea24(0);
  if (iVar1 == 0) {
    iVar1 = FUN_0800ea24(1);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      func_0x0800eb6c(1);
      uVar2 = 2;
    }
  }
  else {
    func_0x0800eb6c(0);
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 0800eac0 FUN_0800eac0 ==== */

undefined4 FUN_0800eac0(void)

{
  int iVar1;
  undefined4 uVar2;
  
  if (CONCAT11(DAT_20002105,DAT_20002104) == 0) {
    FUN_08006b98(&DAT_0850020a,0,2);
    FUN_08008420();
  }
  iVar1 = FUN_0800ea24(1);
  if (iVar1 == 0) {
    FUN_0800eba4(1);
    iVar1 = FUN_0800ea24(1);
    if (iVar1 == 0) {
      iVar1 = FUN_0800ea24(0);
      if (iVar1 == 0) {
        FUN_0800eba4(0);
        iVar1 = FUN_0800ea24(0);
        if (iVar1 == 0) {
          uVar2 = 0;
        }
        else {
          uVar2 = 1;
        }
      }
      else {
        uVar2 = 0;
      }
    }
    else {
      FUN_0800eba4(0);
      iVar1 = FUN_0800ea24(0);
      if (iVar1 == 0) {
        uVar2 = 2;
      }
      else {
        uVar2 = 3;
      }
    }
  }
  else {
    FUN_0800eba4(0);
    iVar1 = FUN_0800ea24(0);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      FUN_0800eba4(1);
      iVar1 = FUN_0800ea24(1);
      if (iVar1 == 0) {
        uVar2 = 1;
      }
      else {
        uVar2 = 3;
      }
    }
  }
  return uVar2;
}



/* ==== 0800eba4 FUN_0800eba4 ==== */

longlong FUN_0800eba4(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  uint local_20;
  
  DAT_200005c0 = FUN_080118b2(*(undefined4 *)(&DAT_200005c4 + param_1 * 4));
  DAT_200005c0 = FUN_080118b2(*(int *)(&DAT_200005c4 + param_1 * 4) + 0x200);
  FUN_0800340e(0,0,&DAT_20002340);
  local_20 = param_2;
  for (uVar2 = 0; uVar2 < 0x45; uVar2 = uVar2 + 1 & 0xffff) {
    lVar3 = FUN_080033d4(&DAT_20002340);
    uVar1 = FUN_080033a2(&DAT_2000222c + uVar2 * 4);
    local_20 = (uint)(lVar3 + (ulonglong)uVar1);
    FUN_0800340e(local_20,(int)(lVar3 + (ulonglong)uVar1 >> 0x20),&DAT_20002340);
  }
  DAT_200005c0 = FUN_08011900(*(undefined4 *)(&DAT_200005c4 + param_1 * 4),0x120,&DAT_2000222c);
  return (ulonglong)local_20 << 0x20;
}



/* ==== 0800ec30 FUN_0800ec30 ==== */

undefined8 FUN_0800ec30(void)

{
  undefined *puVar1;
  undefined4 uVar2;
  
  puVar1 = &DAT_20002fa8;
  uVar2 = 0x800;
  FUN_0800f288(&DAT_200037a8,&DAT_0800ec68,0x800e231,0,&DAT_20002fa8,0x800,2,0x14);
  FUN_0800f340(&DAT_200037a8);
  return CONCAT44(uVar2,puVar1);
}



/* ==== 0800ec70 FUN_0800ec70 ==== */

void FUN_0800ec70(void)

{
  undefined4 *puVar1;
  
  for (puVar1 = &DAT_080122f0; puVar1 < &DAT_080122f4; puVar1 = puVar1 + 1) {
    (*(code *)*puVar1)();
  }
  return;
}



/* ==== 0800ec8c FUN_0800ec8c ==== */

void FUN_0800ec8c(void)

{
  undefined4 *puVar1;
  
  for (puVar1 = &DAT_080122f4; puVar1 < &DAT_080122f8; puVar1 = puVar1 + 1) {
    (*(code *)*puVar1)();
  }
  return;
}



/* ==== 0800ed04 FUN_0800ed04 ==== */

void FUN_0800ed04(void)

{
  FUN_08008798();
  FUN_0800343a(DAT_20000858,1000);
  FUN_0800962c();
  FUN_0800ec70();
  return;
}



/* ==== 0800ed28 FUN_0800ed28 ==== */

void FUN_0800ed28(void)

{
  FUN_0800de30(0);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800ed34 FUN_0800ed34 ==== */

void FUN_0800ed34(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = param_3 + 4U & 0xfffffff8;
  for (uVar2 = 0; uVar2 < 0x10; uVar2 = uVar2 + 1) {
    *(undefined4 *)((uVar1 - 0x40) + uVar2 * 4) = 0xdeadbeef;
  }
  *(undefined4 *)(uVar1 - 0x20) = param_2;
  *(undefined4 *)(uVar1 - 0x1c) = 0;
  *(undefined4 *)(uVar1 - 0x18) = 0;
  *(undefined4 *)(uVar1 - 0x14) = 0;
  *(undefined4 *)(uVar1 - 0x10) = 0;
  *(undefined4 *)(uVar1 - 0xc) = param_4;
  *(undefined4 *)(uVar1 - 8) = param_1;
  *(undefined4 *)(uVar1 - 4) = 0x1000000;
  return;
}



/* ==== 0800ed74 FUN_0800ed74 ==== */

void FUN_0800ed74(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  DAT_2000086c = DAT_2000086c + '\x01';
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800ed94 FUN_0800ed94 ==== */

void FUN_0800ed94(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  DAT_2000086c = DAT_2000086c + -1;
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800edb4 FUN_0800edb4 ==== */

void FUN_0800edb4(int param_1)

{
  *(int *)(param_1 + 4) = param_1;
  *(int *)param_1 = param_1;
  return;
}



/* ==== 0800edba FUN_0800edba ==== */

void FUN_0800edba(int param_1)

{
  *(int *)(param_1 + 4) = param_1;
  *(int *)param_1 = param_1;
  return;
}



/* ==== 0800edc0 FUN_0800edc0 ==== */

void FUN_0800edc0(int *param_1,int *param_2)

{
  *(int **)(*param_1 + 4) = param_2;
  *param_2 = *param_1;
  *param_1 = (int)param_2;
  param_2[1] = (int)param_1;
  return;
}



/* ==== 0800edce FUN_0800edce ==== */

void FUN_0800edce(int *param_1,int *param_2)

{
  *(int **)(*param_1 + 4) = param_2;
  *param_2 = *param_1;
  *param_1 = (int)param_2;
  param_2[1] = (int)param_1;
  return;
}



/* ==== 0800eddc FUN_0800eddc ==== */

bool FUN_0800eddc(int *param_1)

{
  return (int *)*param_1 == param_1;
}



/* ==== 0800edec FUN_0800edec ==== */

void FUN_0800edec(int *param_1)

{
  *(int *)(*param_1 + 4) = param_1[1];
  *(int *)param_1[1] = *param_1;
  param_1[1] = (int)param_1;
  *param_1 = (int)param_1;
  return;
}



/* ==== 0800edfe FUN_0800edfe ==== */

void FUN_0800edfe(undefined4 *param_1,undefined1 param_2,uint param_3)

{
  undefined4 uVar1;
  
  if ((3 < param_3) && (((uint)param_1 & 3) == 0)) {
    uVar1 = CONCAT22(CONCAT11(param_2,param_2),CONCAT11(param_2,param_2));
    for (; 0xf < param_3; param_3 = param_3 - 0x10) {
      *param_1 = uVar1;
      param_1[1] = uVar1;
      param_1[2] = uVar1;
      param_1[3] = uVar1;
      param_1 = param_1 + 4;
    }
    for (; 3 < param_3; param_3 = param_3 - 4) {
      *param_1 = uVar1;
      param_1 = param_1 + 1;
    }
  }
  while (param_3 != 0) {
    *(undefined1 *)param_1 = param_2;
    param_1 = (undefined4 *)((int)param_1 + 1);
    param_3 = param_3 - 1;
  }
  return;
}



/* ==== 0800ee4a FUN_0800ee4a ==== */

void FUN_0800ee4a(int param_1)

{
  undefined4 uVar1;
  int *piVar2;
  
  *(undefined1 *)(param_1 + 8) = 0;
  uVar1 = FUN_08003208();
  piVar2 = (int *)(param_1 + 0xc);
  *(undefined4 *)(*piVar2 + 4) = *(undefined4 *)(param_1 + 0x10);
  **(int **)(param_1 + 0x10) = *piVar2;
  *(int **)(param_1 + 0x10) = piVar2;
  *piVar2 = (int)piVar2;
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800ee78 FUN_0800ee78 ==== */

undefined1 * FUN_0800ee78(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  while( true ) {
    if (1 < iVar1) {
      return (undefined1 *)0x0;
    }
    if ((byte)(&DAT_20000870)[iVar1 * 0x10] == param_1) break;
    iVar1 = iVar1 + 1;
  }
  return &DAT_20000870 + iVar1 * 0x10;
}



/* ==== 0800ee9c FUN_0800ee9c ==== */

void FUN_0800ee9c(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int *piVar4;
  
  iVar1 = FUN_0800ee78(param_2);
  *(byte *)(param_1 + 8) = (byte)param_2 | 0x80;
  FUN_0800f032(param_1,param_3,8);
  uVar2 = FUN_08003208();
  piVar4 = (int *)(iVar1 + 4);
  piVar3 = (int *)(param_1 + 0xc);
  *(int **)(*piVar4 + 4) = piVar3;
  *piVar3 = *piVar4;
  *piVar4 = (int)piVar3;
  *(int **)(param_1 + 0x10) = piVar4;
  FUN_08003210(uVar2);
  return;
}



/* ==== 0800eede FUN_0800eede ==== */

bool FUN_0800eede(int param_1)

{
  return (*(byte *)(param_1 + 8) & 0x80) != 0;
}



/* ==== 0800eef4 FUN_0800eef4 ==== */

void FUN_0800eef4(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = FUN_08003208();
  if (DAT_20000890 == 0) {
    iVar2 = FUN_080096f4(DAT_2000089c);
    iVar3 = *(int *)(&DAT_200039a8 + (iVar2 + -1) * 8);
    iVar4 = iVar3 + -0x14;
    if (iVar4 == DAT_20000894) {
      FUN_08003210(uVar1);
    }
    else {
      DAT_20000898 = (undefined1)(iVar2 + -1);
      if (DAT_2000086c == '\0') {
        iVar2 = DAT_20000894 + 0x1c;
        DAT_20000894 = iVar4;
        FUN_08003216(iVar2,iVar3 + 8);
        FUN_08003210(uVar1);
      }
      else {
        iVar2 = DAT_20000894 + 0x1c;
        DAT_20000894 = iVar4;
        FUN_08003216(iVar2,iVar3 + 8);
        FUN_08003210(uVar1);
      }
    }
  }
  else {
    FUN_08003210(uVar1);
  }
  return;
}



/* ==== 0800ef84 FUN_0800ef84 ==== */

void FUN_0800ef84(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  
  uVar1 = FUN_08003208();
  *(byte *)(param_1 + 0x34) = *(byte *)(param_1 + 0x34) & 0xf0 | 1;
  iVar3 = (uint)*(byte *)(param_1 + 0x35) * 8;
  puVar2 = (undefined4 *)(param_1 + 0x14);
  **(undefined4 **)(&DAT_200039ac + iVar3) = puVar2;
  *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(&DAT_200039ac + iVar3);
  *(undefined4 **)(&DAT_200039ac + iVar3) = puVar2;
  *puVar2 = &DAT_200039a8 + iVar3;
  DAT_2000089c = *(uint *)(param_1 + 0x38) | DAT_2000089c;
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800efd8 FUN_0800efd8 ==== */

void FUN_0800efd8(int param_1)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = FUN_08003208();
  piVar2 = (int *)(param_1 + 0x14);
  *(undefined4 *)(*piVar2 + 4) = *(undefined4 *)(param_1 + 0x18);
  **(int **)(param_1 + 0x18) = *piVar2;
  *(int **)(param_1 + 0x18) = piVar2;
  *piVar2 = (int)piVar2;
  if (*(undefined4 **)(&DAT_200039a8 + (uint)*(byte *)(param_1 + 0x35) * 8) == (undefined4 *)(&DAT_200039a8 + (uint)*(byte *)(param_1 + 0x35) * 8)) {
    DAT_2000089c = DAT_2000089c & ~*(uint *)(param_1 + 0x38);
  }
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800f030 FUN_0800f030 ==== */

void FUN_0800f030(void)

{
  return;
}



/* ==== 0800f032 FUN_0800f032 ==== */

char * FUN_0800f032(char *param_1,char *param_2,int param_3)

{
  char cVar1;
  char *pcVar2;
  
  if (param_3 != 0) {
    pcVar2 = param_1;
    do {
      cVar1 = *param_2;
      *pcVar2 = cVar1;
      param_2 = param_2 + 1;
      pcVar2 = pcVar2 + 1;
      if (cVar1 == '\0') {
        while (param_3 = param_3 + -1, param_3 != 0) {
          *pcVar2 = '\0';
          pcVar2 = pcVar2 + 1;
        }
        return param_1;
      }
      param_3 = param_3 + -1;
    } while (param_3 != 0);
  }
  return param_1;
}



/* ==== 0800f06c FUN_0800f06c ==== */

void FUN_0800f06c(void)

{
  int iVar1;
  
  DAT_20000890 = 0;
  for (iVar1 = 0; iVar1 < 8; iVar1 = iVar1 + 1) {
    FUN_0800edb4(&DAT_200039a8 + iVar1 * 8);
  }
  DAT_20000898 = 7;
  DAT_20000894 = 0;
  DAT_2000089c = 0;
  FUN_0800edb4(&DAT_200008a0);
  return;
}



/* ==== 0800f0b8 FUN_0800f0b8 ==== */

void FUN_0800f0b8(void)

{
  int iVar1;
  
  iVar1 = FUN_080096f4(DAT_2000089c);
  DAT_20000894 = *(int *)(&DAT_200039a8 + (iVar1 + -1) * 8) + -0x14;
  FUN_08003286(*(int *)(&DAT_200039a8 + (iVar1 + -1) * 8) + 8);
  return;
}



/* ==== 0800f0e8 FUN_0800f0e8 ==== */

void FUN_0800f0e8(void)

{
  bool bVar1;
  
  bVar1 = false;
  while (!bVar1) {
    FUN_0800edba(&DAT_200008a8);
    bVar1 = true;
  }
  return;
}



/* ==== 0800f104 FUN_0800f104 ==== */

void FUN_0800f104(void)

{
  return;
}



/* ==== 0800f106 FUN_0800f106 ==== */

void FUN_0800f106(undefined4 param_1)

{
  FUN_0800f2fc(param_1);
  return;
}



/* ==== 0800f210 FUN_0800f210 ==== */

undefined8 FUN_0800f210(void)

{
  undefined *puVar1;
  undefined4 uVar2;
  
  puVar1 = &DAT_20003898;
  uVar2 = 0x100;
  FUN_0800f288(&DAT_20003820,"tidle",&DAT_0800f16d,0,&DAT_20003898,0x100,7,0x20);
  FUN_0800f340(&DAT_20003820);
  return CONCAT44(uVar2,puVar1);
}



/* ==== 0800f24c FUN_0800f24c ==== */

undefined4 FUN_0800f24c(undefined4 param_1)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  uVar3 = 0xfffffffd;
  uVar1 = FUN_08003208();
  uVar2 = 0;
  do {
    if (3 < uVar2) {
code_r0x0800f278:
      FUN_08003210(uVar1);
      return uVar3;
    }
    if ((&DAT_20003998)[uVar2] == 0) {
      (&DAT_20003998)[uVar2] = param_1;
      uVar3 = 0;
      goto code_r0x0800f278;
    }
    uVar2 = uVar2 + 1;
  } while( true );
}



/* ==== 0800f288 FUN_0800f288 ==== */

void FUN_0800f288(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6,undefined4 param_7
                 ,undefined4 param_8)

{
  FUN_0800ee9c(param_1,0,param_2);
  FUN_08009764(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8);
  return;
}



/* ==== 0800f2b4 FUN_0800f2b4 ==== */

undefined4 FUN_0800f2b4(int param_1)

{
  undefined4 uVar1;
  
  if ((*(byte *)(param_1 + 0x34) & 0xf) == 2) {
    uVar1 = FUN_08003208();
    FUN_0800edec(param_1 + 0x14);
    FUN_0800f680(param_1 + 0x44);
    FUN_08003210(uVar1);
    FUN_0800ef84(param_1);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}



/* ==== 0800f2f0 FUN_0800f2f0 ==== */

undefined4 FUN_0800f2f0(void)

{
  return DAT_20000894;
}



/* ==== 0800f2fc FUN_0800f2fc ==== */

undefined4 FUN_0800f2fc(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uStack_10;
  
  uStack_10 = param_1;
  uVar2 = FUN_08003208();
  iVar1 = DAT_20000894;
  FUN_0800f370(DAT_20000894);
  FUN_0800f4f4(iVar1 + 0x44,0,&uStack_10);
  FUN_0800f578(iVar1 + 0x44);
  FUN_08003210(uVar2);
  FUN_0800eef4();
  if (*(int *)(iVar1 + 0x30) == -2) {
    *(undefined4 *)(iVar1 + 0x30) = 0;
  }
  return 0;
}



/* ==== 0800f340 FUN_0800f340 ==== */

undefined4 FUN_0800f340(int param_1)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 0x35) = *(undefined1 *)(param_1 + 0x36);
  *(int *)(param_1 + 0x38) = 1 << *(sbyte *)(param_1 + 0x35);
  *(undefined1 *)(param_1 + 0x34) = 2;
  FUN_0800f2b4(param_1);
  iVar1 = FUN_0800f2f0();
  if (iVar1 != 0) {
    FUN_0800eef4();
  }
  return 0;
}



/* ==== 0800f370 FUN_0800f370 ==== */

undefined4 FUN_0800f370(int param_1)

{
  undefined4 uVar1;
  
  if ((*(byte *)(param_1 + 0x34) & 0xf) == 1) {
    uVar1 = FUN_08003208();
    *(byte *)(param_1 + 0x34) = *(byte *)(param_1 + 0x34) & 0xf0 | 2;
    FUN_0800efd8(param_1);
    FUN_0800f680(param_1 + 0x44);
    FUN_08003210(uVar1);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}



/* ==== 0800f3b4 FUN_0800f3b4 ==== */

void FUN_0800f3b4(int param_1)

{
  *(undefined4 *)(param_1 + 0x30) = 0xfffffffe;
  FUN_0800edec(param_1 + 0x14);
  FUN_0800ef84(param_1);
  FUN_0800eef4();
  return;
}



/* ==== 0800f3d4 FUN_0800f3d4 ==== */

undefined4 FUN_0800f3d4(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  
  uVar2 = FUN_08003208();
  iVar1 = DAT_20000894;
  if (((*(byte *)(DAT_20000894 + 0x34) & 0xf) == 1) && (*(int *)(DAT_20000894 + 0x14) != *(int *)(DAT_20000894 + 0x18))) {
    FUN_0800edec(DAT_20000894 + 0x14);
    iVar4 = (uint)*(byte *)(iVar1 + 0x35) * 8;
    puVar3 = (undefined4 *)(iVar1 + 0x14);
    **(undefined4 **)(&DAT_200039ac + iVar4) = puVar3;
    *(undefined4 *)(iVar1 + 0x18) = *(undefined4 *)(&DAT_200039ac + iVar4);
    *(undefined4 **)(&DAT_200039ac + iVar4) = puVar3;
    *puVar3 = &DAT_200039a8 + iVar4;
    FUN_08003210(uVar2);
    FUN_0800eef4();
  }
  else {
    FUN_08003210(uVar2);
  }
  return 0;
}



/* ==== 0800f438 FUN_0800f438 ==== */

undefined4 FUN_0800f438(void)

{
  return DAT_20000868;
}



/* ==== 0800f444 FUN_0800f444 ==== */

void FUN_0800f444(void)

{
  int iVar1;
  
  DAT_20000868 = DAT_20000868 + 1;
  iVar1 = FUN_0800f2f0();
  *(int *)(iVar1 + 0x40) = *(int *)(iVar1 + 0x40) + -1;
  if (*(int *)(iVar1 + 0x40) == 0) {
    *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar1 + 0x3c);
    FUN_0800f3d4();
  }
  FUN_0800f474();
  return;
}



/* ==== 0800f474 FUN_0800f474 ==== */

void FUN_0800f474(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar2 = FUN_0800f438();
  uVar3 = FUN_08003208();
  while ((iVar4 = FUN_0800eddc(&DAT_200008a8), iVar1 = DAT_200008a8, iVar4 == 0 &&
         (iVar4 = DAT_200008a8 + -0x14, (uint)(iVar2 - *(int *)(DAT_200008a8 + 0x14)) < 0x7fffffff))) {
    FUN_08009828(iVar4);
    (**(code **)(iVar1 + 8))(*(undefined4 *)(iVar1 + 0xc));
    iVar2 = FUN_0800f438();
    if (((*(byte *)(iVar1 + -0xb) & 2) == 0) || ((*(byte *)(iVar1 + -0xb) & 1) == 0)) {
      *(byte *)(iVar1 + -0xb) = *(byte *)(iVar1 + -0xb) & 0xfe;
    }
    else {
      *(byte *)(iVar1 + -0xb) = *(byte *)(iVar1 + -0xb) & 0xfe;
      FUN_0800f578(iVar4);
    }
  }
  FUN_08003210(uVar3);
  return;
}



/* ==== 0800f4f4 FUN_0800f4f4 ==== */

undefined4 FUN_0800f4f4(int param_1,int param_2,undefined4 *param_3)

{
  if (param_2 == 0) {
    *(undefined4 *)(param_1 + 0x24) = *param_3;
  }
  else if (param_2 == 1) {
    *param_3 = *(undefined4 *)(param_1 + 0x24);
  }
  else if (param_2 == 2) {
    *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfd;
  }
  else if (param_2 == 3) {
    *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) | 2;
  }
  return 0;
}



/* ==== 0800f530 FUN_0800f530 ==== */

undefined4 FUN_0800f530(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  FUN_08009828(param_1);
  FUN_08003210(uVar1);
  FUN_0800ee4a(param_1);
  return 0;
}



/* ==== 0800f550 FUN_0800f550 ==== */

void FUN_0800f550(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6)

{
  FUN_0800ee9c(param_1,9,param_2,param_4,param_4);
  FUN_080097ec(param_1,param_3,param_4,param_5,param_6);
  return;
}



/* ==== 0800f578 FUN_0800f578 ==== */

/* WARNING: Removing unreachable block (ram,0x0800f5fe) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

longlong FUN_0800f578(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int *local_20 [3];
  
  local_20[0] = param_2;
  local_20[1] = (int *)param_3;
  local_20[2] = (int *)param_4;
  local_20[1] = (int *)FUN_08003208();
  FUN_08009828(param_1);
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
  FUN_08003210(local_20[1]);
  iVar2 = FUN_0800f438();
  *(int *)(param_1 + 0x28) = iVar2 + *(int *)(param_1 + 0x24);
  local_20[1] = (int *)FUN_08003208();
  local_20[0] = &DAT_200008a8;
  bVar1 = false;
  while (!bVar1) {
    while ((local_20[0] != DAT_200008ac &&
           ((*(int *)(*local_20[0] + 0x14) == *(int *)(param_1 + 0x28) ||
            (0x7ffffffe < (uint)(*(int *)(*local_20[0] + 0x14) - *(int *)(param_1 + 0x28))))))) {
      local_20[0] = (int *)*local_20[0];
    }
    bVar1 = true;
  }
  uVar3 = DAT_200008b0 + 1;
  DAT_200008b0 = uVar3;
  FUN_0800edce(local_20[0],param_1 + 0x14);
  uVar4 = 2;
  for (; (uVar4 < 2 && ((uVar3 & 3) == 0)); uVar3 = uVar3 >> 2) {
    FUN_0800edce(local_20[1 - uVar4],(1 - uVar4) * 8 + param_1 + 0x14);
    uVar4 = uVar4 + 1;
  }
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) | 1;
  FUN_08003210(local_20[1]);
  return ZEXT48(local_20[0]) << 0x20;
}



/* ==== 0800f680 FUN_0800f680 ==== */

int FUN_0800f680(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((*(byte *)(param_1 + 9) & 1) == 0) {
    iVar1 = (*(byte *)(param_1 + 9) & 1) - 1;
  }
  else {
    uVar2 = FUN_08003208();
    FUN_08009828(param_1);
    FUN_08003210(uVar2);
    *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
    iVar1 = 0;
  }
  return iVar1;
}



/* ==== 0800f6b0 FUN_0800f6b0 ==== */

void FUN_0800f6b0(void)

{
  return;
}



/* ==== 0800f6b4 FUN_0800f6b4 ==== */

void FUN_0800f6b4(void)

{
  DAT_200006d4 = DAT_200006d4 + 1;
  return;
}



/* ==== 0800f6c4 FUN_0800f6c4 ==== */

void FUN_0800f6c4(void)

{
  DAT_200006d8 = DAT_200006d8 + 1;
  return;
}



/* ==== 0800f6d4 FUN_0800f6d4 ==== */

void FUN_0800f6d4(void)

{
  FUN_0800449c();
  FUN_080044b4(0xf0,0x20);
  return;
}



/* ==== 0800f6e4 vec23_0800f6e4 ==== */

void vec23_0800f6e4(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080075fc(0x17);
  cVar2 = FUN_080075fc(0x37);
  if (cVar1 != '\0') {
    if ((DAT_40044f5e & 0x10) != 0) {
      DAT_40044f5e = DAT_40044f5e & 0xef;
      FUN_0800719c(0x17);
      FUN_0800f6b0();
    }
    if ((DAT_40044f5e & 8) != 0) {
      DAT_40044f5e = DAT_40044f5e & 0xf7;
      FUN_0800719c(0x17);
      FUN_0800f6b4();
    }
  }
  if (cVar2 != '\0') {
    FUN_0800719c(0x37);
    FUN_0800f6c4();
  }
  return;
}



/* ==== 0800f75c FUN_0800f75c ==== */

void FUN_0800f75c(void)

{
  DAT_2000058d = DAT_20001f98;
  DAT_2000058e = (char)((int)(uint)DAT_20001f99 >> 4) * '\n' + (DAT_20001f99 & 0xf);
  DAT_2000058f = (char)((int)(uint)DAT_20001f9a >> 4) * '\n' + (DAT_20001f9a & 0xf);
  DAT_20000590 = (char)((int)(uint)DAT_20001f9b >> 4) * '\n' + (DAT_20001f9b & 0xf);
  DAT_20000591 = (char)((int)(uint)DAT_20001f9c >> 4) * '\n' + (DAT_20001f9c & 0xf);
  DAT_20000592 = (char)((int)(uint)DAT_20001f9d >> 4) * '\n' + (DAT_20001f9d & 0xf);
  DAT_20000593 = (char)((int)(uint)DAT_20001f9e >> 4) * '\n' + (DAT_20001f9e & 0xf);
  DAT_20000594 = (char)((int)(uint)DAT_20001f9f >> 4) * '\n' + (DAT_20001f9f & 0xf);
  return;
}



/* ==== 0800f818 FUN_0800f818 ==== */

void FUN_0800f818(void)

{
  FUN_08004474();
  return;
}



/* ==== 0800f820 FUN_0800f820 ==== */

void FUN_0800f820(void)

{
  FUN_0800449c();
  FUN_080044b4(0xf0,0x20);
  return;
}



/* ==== 0800f830 FUN_0800f830 ==== */

void FUN_0800f830(void)

{
  char cVar1;
  byte extraout_r1;
  byte extraout_r1_00;
  byte extraout_r1_01;
  byte extraout_r1_02;
  byte extraout_r1_03;
  byte extraout_r1_04;
  byte extraout_r1_05;
  
  FUN_0800344e(DAT_20000596,10);
  cVar1 = FUN_0800344e((uint)DAT_20000596 - (uint)extraout_r1,10);
  DAT_2000059d = cVar1 * '\x10' + extraout_r1;
  FUN_0800344e(DAT_20000597,10);
  cVar1 = FUN_0800344e((uint)DAT_20000597 - (uint)extraout_r1_00,10);
  DAT_2000059e = cVar1 * '\x10' + extraout_r1_00;
  FUN_0800344e(DAT_20000598,10);
  cVar1 = FUN_0800344e((uint)DAT_20000598 - (uint)extraout_r1_01,10);
  DAT_2000059f = cVar1 * '\x10' + extraout_r1_01;
  FUN_0800344e(DAT_20000599,10);
  cVar1 = FUN_0800344e((uint)DAT_20000599 - (uint)extraout_r1_02,10);
  DAT_200005a0 = cVar1 * '\x10' + extraout_r1_02;
  FUN_0800344e(DAT_2000059a,10);
  cVar1 = FUN_0800344e((uint)DAT_2000059a - (uint)extraout_r1_03,10);
  DAT_200005a1 = cVar1 * '\x10' + extraout_r1_03;
  FUN_0800344e(DAT_2000059b,10);
  cVar1 = FUN_0800344e((uint)DAT_2000059b - (uint)extraout_r1_04,10);
  DAT_200005a2 = cVar1 * '\x10' + extraout_r1_04;
  FUN_0800344e(DAT_2000059c,10);
  cVar1 = FUN_0800344e((uint)DAT_2000059c - (uint)extraout_r1_05,10);
  DAT_200005a3 = cVar1 * '\x10' + extraout_r1_05;
  return;
}



/* ==== 0800f91c FUN_0800f91c ==== */

undefined4 FUN_0800f91c(void)

{
  return 0;
}



/* ==== 0800f920 FUN_0800f920 ==== */

undefined4 FUN_0800f920(void)

{
  return 0;
}



/* ==== 0800f92c FUN_0800f92c ==== */

undefined4 FUN_0800f92c(void)

{
  FUN_08003208();
  FUN_0800ed04();
  FUN_0800f030();
  FUN_0800f0e8();
  FUN_0800f06c();
  FUN_0800ec30();
  FUN_0800f104();
  FUN_0800f210();
  FUN_0800f0b8();
  return 0;
}



/* ==== 0800f958 FUN_0800f958 ==== */

void FUN_0800f958(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  short sVar2;
  uint uVar3;
  int iVar4;
  undefined1 extraout_r1;
  undefined4 extraout_r1_00;
  undefined4 extraout_r1_01;
  undefined4 extraout_r1_02;
  uint uVar5;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  uStack_1c = param_3;
  uStack_18 = param_4;
  uVar3 = FUN_0800343a(param_2,0x15180,param_3,param_4,param_2);
  sVar2 = 0x7b2;
  while (0x16c < uVar3) {
    iVar4 = FUN_08007f5c(sVar2);
    if (iVar4 == 0) {
      uVar3 = uVar3 - 0x16d;
    }
    else {
      if (uVar3 < 0x16e) {
        sVar2 = sVar2 + 1;
        break;
      }
      uVar3 = uVar3 - 0x16e;
    }
    sVar2 = sVar2 + 1;
  }
  uStack_18 = CONCAT13((char)sVar2 + '0',(undefined3)uStack_18);
  uVar5 = 0;
  while (0x1b < uVar3) {
    iVar4 = FUN_08007f5c((uStack_18 >> 0x18) + 2000);
    if ((iVar4 == 0) || (uVar5 != 1)) {
      if (uVar3 < (byte)(&DAT_08011cd8)[uVar5]) break;
      uVar3 = uVar3 - (byte)(&DAT_08011cd8)[uVar5];
    }
    else {
      if (uVar3 < 0x1d) break;
      uVar3 = uVar3 - 0x1d;
    }
    uVar5 = uVar5 + 1 & 0xffff;
  }
  uStack_18 = CONCAT22(CONCAT11(uStack_18._3_1_,(char)uVar5 + '\x01'),CONCAT11((char)uVar3 + '\x01',(undefined1)uStack_18));
  FUN_0800343a(param_2,0x15180);
  uVar1 = FUN_0800343a(extraout_r1_00,0xe10);
  uStack_1c = CONCAT13(uVar1,(undefined3)uStack_1c);
  FUN_0800343a(extraout_r1_00,0xe10);
  uVar1 = FUN_0800343a(extraout_r1_01,0x3c);
  uStack_1c._0_3_ = CONCAT12(uVar1,(undefined2)uStack_1c);
  FUN_0800343a(extraout_r1_00,0xe10);
  FUN_0800343a(extraout_r1_02,0x3c);
  uStack_1c._0_2_ = CONCAT11(extraout_r1,(undefined1)uStack_1c);
  FUN_080032e0(param_1,&uStack_1c,8);
  return;
}



/* ==== 0800fa5c FUN_0800fa5c ==== */

void FUN_0800fa5c(uint param_1)

{
  if (param_1 < 0x1441c) {
    param_1 = 0x1441c;
  }
  if (0x15950 < param_1) {
    FUN_0800e288(0);
    FUN_08009b94(DAT_20002030,(uint)DAT_20002032 * 0x19,0x28,5000,CONCAT11(DAT_20002117,DAT_20002116),(uint)DAT_2000202e * 0x19);
    FUN_0800a1cc((uint)CONCAT11(DAT_20002091,DAT_20002090) * 10,(uint)CONCAT11(DAT_20002093,DAT_20002092) * 10);
    DAT_2000188a = 1;
    FUN_0800ea6c();
    param_1 = 0x1441c;
    DAT_2000188b = 1;
  }
  DAT_20000520 = param_1;
  return;
}



/* ==== 0800fb04 FUN_0800fb04 ==== */

uint FUN_0800fb04(uint param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  if (40000 < param_1) {
    param_1 = 40000;
  }
  if (10 < param_2) {
    if (param_2 < 0x6f) {
      iVar1 = FUN_0800343a((param_2 * param_2 + -10) * -2 + 0x989298,100,0x989298,param_4,param_4);
    }
    else if (param_2 < 0x259) {
      iVar1 = FUN_0800343a((param_2 * param_2 + -10) * -5 + 0x989298,100,0x989298,param_4,param_4);
    }
    else {
      iVar1 = 82000;
    }
    param_1 = FUN_0800343a(iVar1 * param_1,100000);
    DAT_20000524 = FUN_0800343a(iVar1,1000);
  }
  return param_1;
}



/* ==== 0800fb8c FUN_0800fb8c ==== */

undefined8 FUN_0800fb8c(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int extraout_r1;
  int iVar3;
  int iVar4;
  
  if (param_1 < 60000) {
    param_1 = 60000;
  }
  if (DAT_20000520 + 200U < param_1) {
    param_1 = DAT_20000520 + 200;
  }
  FUN_0800343a(param_1,300,param_3,param_4,param_2,param_3,param_4);
  iVar3 = param_1 - extraout_r1;
  iVar1 = FUN_0800343a(iVar3 + -0xcddc,300);
  iVar4 = DAT_2000039c;
  iVar2 = FUN_0800343a(extraout_r1 * (*(int *)(&DAT_2000033c + (iVar1 + 1) * 4) - *(int *)(&DAT_2000033c + iVar1 * 4)),300);
  return CONCAT44(iVar3,((iVar2 + *(int *)(&DAT_2000033c + iVar1 * 4)) - iVar4) * 0x73a);
}



/* ==== 0800fc18 FUN_0800fc18 ==== */

void FUN_0800fc18(void)

{
  return;
}



/* ==== 0800fc1c FUN_0800fc1c ==== */

void FUN_0800fc1c(void)

{
  DAT_200007ac = 0;
  return;
}



/* ==== 0800fc28 FUN_0800fc28 ==== */

void FUN_0800fc28(void)

{
  DAT_200007b4 = 0;
  return;
}



/* ==== 0800fc34 vec14_0800fc34 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec14_0800fc34(void)

{
  char local_c;
  
  local_c = (char)(_DAT_40041402 & 1);
  _DAT_40041406 = _DAT_40041402 & 1;
  if (local_c == '\x01') {
    FUN_0800fc18(_DAT_40041402 & 1);
  }
  else if ((DAT_200007ba == 0) && (DAT_200007b2 < 2)) {
    if (DAT_200007b2 == 1) {
      do {
      } while ((_DAT_40041402 & 0x20) == 0);
      if (DAT_200007ac != (undefined1 *)0x0) {
        *DAT_200007ac = DAT_40041512;
        DAT_200007b2 = DAT_200007b2 - 1;
      }
      FUN_0800fc1c();
    }
    if (DAT_200007b4 != (undefined1 *)0x0) {
      if (((_DAT_4004140a & 0x4000) == 0) || ((_DAT_4004140e & 0x4000) == 0)) {
        do {
        } while ((_DAT_40041402 & 0x40) != 0);
      }
      FUN_0800fc28();
    }
  }
  else {
    if (DAT_200007ac != (undefined1 *)0x0) {
      *DAT_200007ac = DAT_40041512;
      DAT_200007ac = DAT_200007ac + 1;
      DAT_200007b2 = DAT_200007b2 - 1;
    }
    if (DAT_200007b4 == (undefined1 *)0x0) {
      if ((_DAT_4004140a & 0x4000) == 0) {
        DAT_40041512 = 0xff;
      }
    }
    else {
      DAT_40041512 = *DAT_200007b4;
      DAT_200007b4 = DAT_200007b4 + 1;
      DAT_200007ba = DAT_200007ba + -1;
    }
  }
  FUN_08007224(0xe);
  return;
}



/* ==== 0800fd68 FUN_0800fd68 ==== */

void FUN_0800fd68(void)

{
  undefined4 local_8;
  
  local_8 = 0xff;
  FUN_0800da48(8,&local_8,1);
  return;
}



/* ==== 0800fd7a FUN_0800fd7a ==== */

void FUN_0800fd7a(short param_1)

{
  short sVar1;
  bool bVar2;
  
  sVar1 = param_1 * 10;
  do {
    bVar2 = sVar1 != 0;
    sVar1 = sVar1 + -1;
  } while (bVar2);
  return;
}



/* ==== 0800fd90 FUN_0800fd90 ==== */

void FUN_0800fd90(void)

{
  undefined4 local_8;
  
  local_8 = 0xff;
  FUN_0800da48(8,&local_8,1);
  return;
}



/* ==== 0800fda4 FUN_0800fda4 ==== */

int FUN_0800fda4(int param_1)

{
  short sVar1;
  
  sVar1 = FUN_0800344e(param_1 + -0xaaa,10);
  if (0x7f < sVar1) {
    sVar1 = 0x7f;
  }
  if (sVar1 < -0x7e) {
    sVar1 = -0x7e;
  }
  return (int)(char)sVar1;
}



/* ==== 0800fe78 vec8_0800fe78 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 vec8_0800fe78(void)

{
  FUN_08007224(8);
  _DAT_40041006 = _DAT_40041002 & 7;
  (&DAT_20002ba2)[DAT_200007f0 & 0x1ff] = DAT_40041112;
  DAT_200007f0 = DAT_200007f0 + 1;
  return DAT_200006e8;
}



/* ==== 0800fed0 vec7_0800fed0 ==== */

void vec7_0800fed0(void)

{
  FUN_08007224(7);
  return;
}



/* ==== 0800fedc vec11_0800fedc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 vec11_0800fedc(void)

{
  FUN_08007224(0xb);
  _DAT_40041206 = _DAT_40041202 & 7;
  (&DAT_20002da2)[DAT_200007f2 & 0x1ff] = DAT_40041312;
  DAT_200007f2 = DAT_200007f2 + 1;
  return DAT_20000740;
}



/* ==== 0800ff34 vec10_0800ff34 ==== */

/* WARNING: Removing unreachable block (ram,0x0800ff54) */
/* WARNING: Removing unreachable block (ram,0x0800ff58) */
/* WARNING: Removing unreachable block (ram,0x0800ff70) */

void vec10_0800ff34(void)

{
  char cVar1;
  
  cVar1 = DAT_40006028;
  if (cVar1 != '\0') {
    FUN_08007224(10);
  }
  return;
}



/* ==== 0800ff88 FUN_0800ff88 ==== */

void FUN_0800ff88(void)

{
  FUN_08008d7c();
  FUN_08008b60();
  return;
}



/* ==== 0800ff94 FUN_0800ff94 ==== */

void FUN_0800ff94(void)

{
  FUN_08009600(0x1c200);
  FUN_080095dc(0x2580);
  return;
}



/* ==== 0800ffa8 FUN_0800ffa8 ==== */

void FUN_0800ffa8(void)

{
  ushort uVar1;
  
  uVar1 = FUN_0800343a(DAT_200005d4,10);
  if (DAT_20002072 == '\0') {
    DAT_20001815 = DAT_20001815 & 0xfb;
    DAT_20001823 = DAT_20001823 & 0xfb;
  }
  else if (CONCAT11(DAT_20002077,DAT_20002076) < uVar1) {
    if (DAT_20001bee < DAT_2000207a) {
      DAT_20001bee = DAT_20001bee + 2;
    }
    else {
      DAT_20001815 = (DAT_20001815 & 0xfb) + 4;
    }
    if (DAT_20001bec < DAT_2000207a) {
      DAT_20001bec = DAT_20001bec + 2;
    }
    else {
      DAT_20001823 = (DAT_20001823 & 0xfb) + 4;
    }
  }
  else if (CONCAT11(DAT_20002075,DAT_20002074) < uVar1) {
    if (DAT_20001bec < DAT_2000207a) {
      DAT_20001bec = DAT_20001bec + 2;
    }
    else {
      DAT_20001823 = (DAT_20001823 & 0xfb) + 4;
    }
  }
  else if (uVar1 <= CONCAT11(DAT_20002079,DAT_20002078)) {
    DAT_20001bee = 0;
    DAT_20001bec = 0;
    DAT_20001815 = DAT_20001815 & 0xfb;
    DAT_20001823 = DAT_20001823 & 0xfb;
  }
  if ((DAT_20002068 == '\0') || (9 < DAT_20001c08)) {
    DAT_20001815 = DAT_20001815 & 0xf7;
    DAT_20001823 = DAT_20001823 & 0xf7;
  }
  else if (uVar1 < CONCAT11(DAT_2000206d,DAT_2000206c)) {
    if (DAT_20001bf2 < DAT_20002070) {
      DAT_20001bf2 = DAT_20001bf2 + 2;
    }
    else {
      DAT_20001815 = (DAT_20001815 & 0xf7) + 8;
    }
    if (DAT_20001bf0 < DAT_20002070) {
      DAT_20001bf0 = DAT_20001bf0 + 2;
    }
    else {
      DAT_20001823 = (DAT_20001823 & 0xf7) + 8;
    }
  }
  else if (uVar1 < CONCAT11(DAT_2000206b,DAT_2000206a)) {
    if (DAT_20001bf0 < DAT_20002070) {
      DAT_20001bf0 = DAT_20001bf0 + 2;
    }
    else {
      DAT_20001823 = (DAT_20001823 & 0xf7) + 8;
    }
  }
  else if (CONCAT11(DAT_2000206f,DAT_2000206e) <= uVar1) {
    DAT_20001bf2 = 0;
    DAT_20001bf0 = 0;
    DAT_20001815 = DAT_20001815 & 0xf7;
    DAT_20001823 = DAT_20001823 & 0xf7;
  }
  return;
}



/* ==== 080101b8 FUN_080101b8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_080101b8(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0;
  uVar3 = 0xffff;
  if (DAT_200005e0 == '\0') {
    for (uVar1 = 0; uVar1 < 3; uVar1 = uVar1 + 1 & 0xff) {
      if (uVar2 < *(ushort *)(&DAT_200017d3 + uVar1 * 2)) {
        uVar2 = (uint)*(ushort *)(&DAT_200017d3 + uVar1 * 2);
      }
      if (*(ushort *)(&DAT_200017d3 + uVar1 * 2) < uVar3) {
        uVar3 = (uint)*(ushort *)(&DAT_200017d3 + uVar1 * 2);
      }
    }
  }
  else {
    for (uVar1 = 0; uVar1 < 4; uVar1 = uVar1 + 1 & 0xff) {
      if (uVar2 < *(ushort *)(&DAT_200017d3 + uVar1 * 2)) {
        uVar2 = (uint)*(ushort *)(&DAT_200017d3 + uVar1 * 2);
      }
      if (*(ushort *)(&DAT_200017d3 + uVar1 * 2) < uVar3) {
        uVar3 = (uint)*(ushort *)(&DAT_200017d3 + uVar1 * 2);
      }
    }
  }
  DAT_20001825 = (char)uVar2;
  DAT_20001826 = (char)(uVar2 >> 8);
  DAT_20001827 = (char)uVar3;
  DAT_20001828 = (char)(uVar3 >> 8);
  if ((DAT_20001c08 < 0xb) || (0 < (int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832))) {
    if (DAT_2000204a == '\0') {
      DAT_20001816 = DAT_20001816 & 0xfd;
      DAT_20001824 = DAT_20001824 & 0xfd;
      DAT_20001c10 = 0;
    }
    else if (CONCAT11(DAT_20002055,DAT_20002054) < uVar2) {
      if (DAT_20001c10 < 0x31) {
        if (DAT_20001c10 < 0x19) {
          DAT_20001c10 = DAT_20001c10 + 1;
        }
        else {
          DAT_20001c10 = DAT_20001c10 + 1;
          DAT_20001824 = (DAT_20001824 & 0xfd) + 2;
        }
      }
      else {
        DAT_20001816 = (DAT_20001816 & 0xfd) + 2;
        DAT_20001824 = (DAT_20001824 & 0xfd) + 2;
      }
    }
    else if (CONCAT11(DAT_20002053,DAT_20002052) < uVar2) {
      if (DAT_20001c10 < 0x1a) {
        if (DAT_20001c10 < 0x19) {
          DAT_20001c10 = DAT_20001c10 + 1;
        }
        else {
          DAT_20001824 = (DAT_20001824 & 0xfd) + 2;
        }
      }
      else {
        DAT_20001c10 = DAT_20001c10 - 1;
        DAT_20001824 = (DAT_20001824 & 0xfd) + 2;
      }
    }
    else if (uVar2 <= CONCAT11(DAT_20002057,DAT_20002056)) {
      DAT_20001816 = DAT_20001816 & 0xfd;
      DAT_20001824 = DAT_20001824 & 0xfd;
      DAT_20001c10 = 0;
    }
    if (DAT_2000203c == '\0') {
      DAT_20001816 = DAT_20001816 & 0xf7;
      DAT_20001824 = DAT_20001824 & 0xf7;
      DAT_20001c0e = 0;
    }
    else if (uVar3 < _DAT_20002046) {
      if (DAT_20001c0e < 0x31) {
        if (DAT_20001c0e < 0x19) {
          DAT_20001c0e = DAT_20001c0e + 1;
        }
        else {
          DAT_20001c0e = DAT_20001c0e + 1;
          DAT_20001824 = (DAT_20001824 & 0xf7) + 8;
        }
      }
      else {
        DAT_20001816 = (DAT_20001816 & 0xf7) + 8;
        DAT_20001824 = (DAT_20001824 & 0xf7) + 8;
      }
    }
    else if (uVar3 < _DAT_20002044) {
      if (DAT_20001c0e < 0x1a) {
        if (DAT_20001c0e < 0x19) {
          DAT_20001c0e = DAT_20001c0e + 1;
        }
        else {
          DAT_20001824 = (DAT_20001824 & 0xf7) + 8;
        }
      }
      else {
        DAT_20001c0e = DAT_20001c0e - 1;
      }
    }
    else if (_DAT_20002048 <= uVar3) {
      DAT_20001816 = DAT_20001816 & 0xf7;
      DAT_20001824 = DAT_20001824 & 0xf7;
      DAT_20001c0e = 0;
    }
  }
  else {
    if (DAT_2000204a == '\0') {
      DAT_20001816 = DAT_20001816 & 0xfe;
      DAT_20001824 = DAT_20001824 & 0xfe;
      DAT_20001c0c = 0;
    }
    else if (CONCAT11(DAT_2000204f,DAT_2000204e) < uVar2) {
      if (DAT_20001c0c < 0x31) {
        if (DAT_20001c0c < 0x19) {
          DAT_20001c0c = DAT_20001c0c + 1;
        }
        else {
          DAT_20001c0c = DAT_20001c0c + 1;
          DAT_20001824 = (DAT_20001824 & 0xfe) + 1;
        }
      }
      else {
        DAT_20001816 = (DAT_20001816 & 0xfe) + 1;
        DAT_20001824 = (DAT_20001824 & 0xfe) + 1;
      }
    }
    else if (CONCAT11(DAT_2000204d,DAT_2000204c) < uVar2) {
      if (DAT_20001c0c < 0x1a) {
        if (DAT_20001c0c < 0x19) {
          DAT_20001c0c = DAT_20001c0c + 1;
        }
        else {
          DAT_20001824 = (DAT_20001824 & 0xfe) + 1;
        }
      }
      else {
        DAT_20001c0c = DAT_20001c0c - 1;
        DAT_20001824 = (DAT_20001824 & 0xfe) + 1;
      }
    }
    else if (uVar2 <= CONCAT11(DAT_20002051,DAT_20002050)) {
      DAT_20001816 = DAT_20001816 & 0xfe;
      DAT_20001824 = DAT_20001824 & 0xfe;
      DAT_20001c0c = 0;
    }
    if (DAT_2000203c == '\0') {
      DAT_20001816 = DAT_20001816 & 0xfb;
      DAT_20001824 = DAT_20001824 & 0xfb;
      DAT_20001c0a = 0;
    }
    else if (uVar3 < _DAT_20002040) {
      if (DAT_20001c0a < 0x31) {
        if (DAT_20001c0a < 0x19) {
          DAT_20001c0a = DAT_20001c0a + 1;
        }
        else {
          DAT_20001c0a = DAT_20001c0a + 1;
          DAT_20001824 = (DAT_20001824 & 0xfb) + 4;
        }
      }
      else {
        DAT_20001816 = (DAT_20001816 & 0xfb) + 4;
        DAT_20001824 = (DAT_20001824 & 0xfb) + 4;
      }
    }
    else if (uVar3 < _DAT_2000203e) {
      if (DAT_20001c0a < 0x1a) {
        if (DAT_20001c0a < 0x19) {
          DAT_20001c0a = DAT_20001c0a + 1;
        }
        else {
          DAT_20001824 = (DAT_20001824 & 0xfb) + 4;
        }
      }
      else {
        DAT_20001c0a = DAT_20001c0a - 1;
        DAT_20001824 = (DAT_20001824 & 0xfb) + 4;
      }
    }
    else if (_DAT_20002042 <= uVar3) {
      DAT_20001816 = DAT_20001816 & 0xfb;
      DAT_20001824 = DAT_20001824 & 0xfb;
      DAT_20001c0a = 0;
    }
  }
  return 0;
}



/* ==== 08010770 FUN_08010770 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08010770(void)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  
  if (DAT_20002086 == '\0') {
    DAT_20001815 = DAT_20001815 & 0xfe;
    DAT_20001823 = DAT_20001823 & 0xfe;
  }
  else {
    uVar1 = FUN_0800344e(DAT_200005ce,10);
    if (CONCAT11(DAT_2000208b,DAT_2000208a) < uVar1) {
      if (DAT_20001be6 < DAT_2000208e) {
        DAT_20001be6 = DAT_20001be6 + 2;
      }
      else {
        DAT_20001815 = (DAT_20001815 & 0xfe) + 1;
      }
      if (DAT_20001be4 < DAT_2000208e) {
        DAT_20001be4 = DAT_20001be4 + 2;
      }
      else {
        DAT_20001823 = (DAT_20001823 & 0xfe) + 1;
      }
    }
    else if (CONCAT11(DAT_20002089,DAT_20002088) < uVar1) {
      if (DAT_20001be4 < DAT_2000208e) {
        DAT_20001be4 = DAT_20001be4 + 2;
      }
      else {
        DAT_20001823 = (DAT_20001823 & 0xfe) + 1;
      }
    }
    else if (uVar1 <= CONCAT11(DAT_2000208d,DAT_2000208c)) {
      DAT_20001be6 = 0;
      DAT_20001be4 = 0;
      DAT_20001815 = DAT_20001815 & 0xfe;
      DAT_20001823 = DAT_20001823 & 0xfe;
    }
  }
  if ((DAT_2000207c == '\0') || (9 < DAT_20001c08)) {
    DAT_20001815 = DAT_20001815 & 0xfd;
    DAT_20001823 = DAT_20001823 & 0xfd;
  }
  else {
    uVar1 = FUN_0800344e(DAT_200005d0,10);
    if (uVar1 < _DAT_20002080) {
      if (DAT_20001bea < DAT_20002084) {
        DAT_20001bea = DAT_20001bea + 2;
      }
      else {
        DAT_20001815 = (DAT_20001815 & 0xfd) + 2;
      }
      if (DAT_20001be8 < DAT_20002084) {
        DAT_20001be8 = DAT_20001be8 + 2;
      }
      else {
        DAT_20001823 = (DAT_20001823 & 0xfd) + 2;
      }
    }
    else if (uVar1 < _DAT_2000207e) {
      if (DAT_20001be8 < DAT_20002084) {
        DAT_20001be8 = DAT_20001be8 + 2;
      }
      else {
        DAT_20001823 = (DAT_20001823 & 0xfd) + 2;
      }
    }
    else if (_DAT_20002082 <= uVar1) {
      DAT_20001bea = 0;
      DAT_20001be8 = 0;
      DAT_20001815 = DAT_20001815 & 0xfd;
      DAT_20001823 = DAT_20001823 & 0xfd;
    }
  }
  if (DAT_200005d0 + 5000 < (uint)DAT_200005ce) {
    if (DAT_20001bfa < 100) {
      DAT_20001bfa = DAT_20001bfa + 1;
    }
    else {
      DAT_20001823 = (DAT_20001823 & 0xbf) + 0x40;
    }
  }
  else if ((uint)DAT_200005ce < DAT_200005d0 + 0x9c4) {
    if (DAT_20001bfa == 0) {
      DAT_20001823 = DAT_20001823 & 0xbf;
    }
    else {
      DAT_20001bfa = DAT_20001bfa - 1;
    }
  }
  if ((DAT_20001823 & 1) == 0) {
    if ((DAT_20001823 & 3) >> 1 == 0) {
      for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
        (&DAT_200017f6)[uVar3] = 0;
      }
    }
    else {
      for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
        uVar2 = FUN_0800343a((&DAT_20002644)[uVar3],10);
        if (uVar2 < _DAT_2000207e) {
          (&DAT_200017f6)[uVar3] = 1;
        }
        else {
          (&DAT_200017f6)[uVar3] = 0;
        }
      }
    }
  }
  else {
    for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
      uVar2 = FUN_0800343a((&DAT_20002644)[uVar3],10);
      if (CONCAT11(DAT_20002089,DAT_20002088) < uVar2) {
        (&DAT_200017f6)[uVar3] = 2;
      }
      else {
        (&DAT_200017f6)[uVar3] = 0;
      }
    }
  }
  return;
}



/* ==== 08010aa8 FUN_08010aa8 ==== */

void FUN_08010aa8(void)

{
  DAT_20001815 = 0;
  DAT_20001816 = 0;
  DAT_20001819 = 0;
  DAT_20001823 = 0;
  DAT_20001824 = 0;
  DAT_20001bea = 0;
  DAT_20001be8 = 0;
  DAT_20001bf2 = 0;
  DAT_20001bf0 = 0;
  DAT_20001bfc = 0;
  return;
}



/* ==== 08010ad4 FUN_08010ad4 ==== */

void FUN_08010ad4(void)

{
  DAT_20001815 = DAT_20001815 & 0xc0;
  DAT_20001816 = 0;
  DAT_20001819 = 0;
  DAT_20001823 = 0;
  DAT_20001824 = 0;
  DAT_20001bea = 0;
  DAT_20001be8 = 0;
  DAT_20001bf2 = 0;
  DAT_20001bf0 = 0;
  DAT_20001bfc = 0;
  return;
}



/* ==== 08010b08 FUN_08010b08 ==== */

void FUN_08010b08(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = (uint)CONCAT11(DAT_20002095,DAT_20002094) * 10;
  if (uVar1 < 0x1473c) {
    uVar1 = 0x1473c;
  }
  uVar2 = FUN_080033a2(&DAT_2000223c);
  if (uVar1 - 800 < uVar2) {
    FUN_080033c4(uVar1 - 800,&DAT_2000223c);
  }
  uVar2 = FUN_080033a2(&DAT_2000223c);
  if (uVar2 < 0x1441c) {
    FUN_080033c4(0x1441c,&DAT_2000223c);
  }
  if ((DAT_200005d8 < 1) || (499 < DAT_200005d8)) {
    DAT_20001bf6 = 0;
  }
  else if ((DAT_20000520 + 800 < DAT_20000304) && (DAT_20000520 < uVar1 - 800)) {
    if (DAT_20001bf6 < 100) {
      DAT_20001bf6 = DAT_20001bf6 + 1;
    }
    else {
      DAT_20000520 = DAT_20000520 + 1;
      iVar3 = FUN_080033a2(&DAT_2000223c);
      if (iVar3 + 100U < DAT_20000520) {
        FUN_080033c4(DAT_20000520,&DAT_2000223c);
        DAT_2000188b = 1;
      }
    }
  }
  else {
    DAT_20001bf6 = 0;
  }
  if ((DAT_20000304 < uVar1) || (DAT_200002d0 < 999)) {
    DAT_20001bf4 = 0;
    DAT_20001816 = DAT_20001816 & 0x7f;
  }
  else if (DAT_20001bf4 < 600) {
    DAT_20001bf4 = DAT_20001bf4 + 2;
  }
  else {
    DAT_20001816 = (DAT_20001816 & 0x7f) + 0x80;
  }
  if ((DAT_200002d0 < 100) && (DAT_20001c08 < 10)) {
    if (DAT_20001bf8 < 600) {
      DAT_20001bf8 = DAT_20001bf8 + 2;
    }
    else {
      DAT_20001824 = (DAT_20001824 & 0x7f) + 0x80;
    }
  }
  else {
    DAT_20001bf8 = 0;
    DAT_20001824 = DAT_20001824 & 0x7f;
  }
  return;
}



/* ==== 08010cac FUN_08010cac ==== */

undefined4 FUN_08010cac(void)

{
  undefined4 uVar1;
  
  if ((DAT_20001815 & 0xf0) == 0) {
    if ((DAT_20001823 & 0x30) == 0) {
      if ((DAT_20001815 & 5) == 0) {
        if ((DAT_20001823 & 5) == 0) {
          if ((DAT_20001815 & 10) == 0) {
            if ((DAT_20001823 & 10) == 0) {
              if ((DAT_20001816 & 0x33) == 0) {
                if ((DAT_20001824 & 0x53) == 0) {
                  if ((DAT_20001816 & 0x4c) == 0) {
                    if ((DAT_20001824 & 0x2c) == 0) {
                      if ((DAT_20001819 & 0x20) == 0) {
                        DAT_20001c00 = ((uint)DAT_20001815 << 8 | DAT_20001816 & 0x7f) << 8 | (uint)DAT_20001819;
                        uVar1 = 0;
                      }
                      else {
                        uVar1 = 6;
                      }
                    }
                    else {
                      uVar1 = 5;
                    }
                  }
                  else {
                    uVar1 = 5;
                  }
                }
                else {
                  uVar1 = 4;
                }
              }
              else {
                uVar1 = 4;
              }
            }
            else {
              uVar1 = 3;
            }
          }
          else {
            uVar1 = 3;
          }
        }
        else {
          uVar1 = 2;
        }
      }
      else {
        uVar1 = 2;
      }
    }
    else {
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



/* ==== 08010d94 FUN_08010d94 ==== */

undefined4 FUN_08010d94(void)

{
  ushort uVar1;
  
  uVar1 = CONCAT11(DAT_200017e0,DAT_200017df);
  if (DAT_20002034 == '\0') {
    DAT_20001816 = DAT_20001816 & 0xef;
    DAT_20001824 = DAT_20001824 & 0xbf;
    DAT_20001c12 = 0;
  }
  else if (CONCAT11(DAT_20002039,DAT_20002038) < uVar1) {
    if (DAT_20001c12 < 0x31) {
      if (DAT_20001c12 < 0x19) {
        DAT_20001c12 = DAT_20001c12 + 1;
      }
      else {
        DAT_20001c12 = DAT_20001c12 + 1;
        DAT_20001824 = (DAT_20001824 & 0xbf) + 0x40;
      }
    }
    else {
      DAT_20001816 = (DAT_20001816 & 0xef) + 0x10;
      DAT_20001824 = (DAT_20001824 & 0xbf) + 0x40;
    }
  }
  else if (CONCAT11(DAT_20002037,DAT_20002036) < uVar1) {
    if (DAT_20001c12 < 0x1a) {
      if (DAT_20001c12 < 0x19) {
        DAT_20001c12 = DAT_20001c12 + 1;
      }
      else {
        DAT_20001824 = (DAT_20001824 & 0xbf) + 0x40;
      }
    }
    else {
      DAT_20001c12 = DAT_20001c12 - 1;
      DAT_20001824 = (DAT_20001824 & 0xbf) + 0x40;
    }
  }
  else if (uVar1 <= CONCAT11(DAT_2000203b,DAT_2000203a)) {
    DAT_20001816 = DAT_20001816 & 0xef;
    DAT_20001824 = DAT_20001824 & 0xbf;
    DAT_20001c12 = 0;
  }
  return 0;
}



/* ==== 08010ee8 FUN_08010ee8 ==== */

undefined4 FUN_08010ee8(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = FUN_0800adcc();
  if (iVar2 == 0) {
    DAT_20001815 = DAT_20001815 & 0x7f;
  }
  else {
    DAT_20001815 = (DAT_20001815 & 0x7f) + 0x80;
  }
  iVar2 = FUN_0800ad58();
  if (iVar2 == 0) {
    DAT_20001815 = DAT_20001815 & 0xbf;
  }
  else {
    DAT_20001815 = (DAT_20001815 & 0xbf) + 0x40;
  }
  iVar2 = FUN_0800ad30();
  DAT_20000561 = iVar2 != 0;
  if (DAT_20002058 == '\0') {
    DAT_20001815 = DAT_20001815 & 0xdf;
    DAT_20001823 = DAT_20001823 & 0xdf;
  }
  else {
    sVar1 = FUN_0800344e(-DAT_200005d8,10);
    iVar2 = (int)sVar1;
    if ((int)((uint)CONCAT11(DAT_2000205d,DAT_2000205c) * 100) < iVar2) {
      if (DAT_20001bda < DAT_2000205e) {
        DAT_20001bda = DAT_20001bda + 2;
      }
      else {
        DAT_20001815 = (DAT_20001815 & 0xdf) + 0x20;
      }
      if (DAT_20001bd8 < DAT_2000205e) {
        DAT_20001bd8 = DAT_20001bd8 + 2;
      }
      else {
        DAT_20001823 = (DAT_20001823 & 0xdf) + 0x20;
      }
      DAT_20001bdc = 0;
    }
    else if ((int)((uint)CONCAT11(DAT_2000205b,DAT_2000205a) * 100) < iVar2) {
      if (DAT_20001bd8 < DAT_2000205e) {
        DAT_20001bd8 = DAT_20001bd8 + 2;
      }
      else {
        DAT_20001823 = (DAT_20001823 & 0xdf) + 0x20;
      }
      DAT_20001bdc = 0;
    }
    else if (iVar2 < 100) {
      DAT_20001bda = 0;
      DAT_20001bd8 = 0;
      if (DAT_20001bdc < 100) {
        DAT_20001bdc = DAT_20001bdc + 1;
      }
      else {
        DAT_20001823 = DAT_20001823 & 0xdf;
      }
    }
  }
  if (DAT_20002060 == '\0') {
    DAT_20000560 = '\0';
    DAT_20001823 = DAT_20001823 & 0xef;
  }
  else {
    sVar1 = FUN_0800344e(DAT_200005d8,10);
    iVar2 = (int)sVar1;
    if (0 < (int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832)) {
      iVar2 = 0;
    }
    if ((int)((uint)CONCAT11(DAT_20002065,DAT_20002064) * 100) < iVar2) {
      if (DAT_20001be2 < DAT_20002066) {
        DAT_20001be2 = DAT_20001be2 + 2;
      }
      else {
        DAT_20000560 = '\x01';
      }
      if (DAT_20001be0 < DAT_20002066) {
        DAT_20001be0 = DAT_20001be0 + 2;
      }
      else {
        DAT_20001823 = (DAT_20001823 & 0xef) + 0x10;
      }
    }
    else if ((int)((uint)CONCAT11(DAT_20002063,DAT_20002062) * 100) < iVar2) {
      if (DAT_20001be0 < DAT_20002066) {
        DAT_20001be0 = DAT_20001be0 + 2;
      }
      else {
        DAT_20001823 = (DAT_20001823 & 0xef) + 0x10;
      }
    }
    else if (iVar2 < 100) {
      DAT_20001be2 = 0;
      DAT_20001be0 = 0;
      DAT_20000560 = '\0';
    }
  }
  if ((DAT_20000560 == '\0') && (DAT_20000561 == '\0')) {
    DAT_20001815 = DAT_20001815 & 0xef;
  }
  else {
    DAT_20001815 = (DAT_20001815 & 0xef) + 0x10;
  }
  return 0;
}



/* ==== 08011194 FUN_08011194 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_08011194(void)

{
  int iVar1;
  
  if (CONCAT11(DAT_2000182c,DAT_2000182b) < 0x3d4) {
    if (CONCAT11(DAT_2000182c,DAT_2000182b) < 0x3ca) {
      if (DAT_20001bfc == 0) {
        DAT_20001823 = DAT_20001823 & 0x7f;
      }
      else {
        DAT_20001bfc = DAT_20001bfc - 1;
      }
    }
  }
  else if (DAT_20001bfc < 0x960) {
    DAT_20001bfc = DAT_20001bfc + 1;
  }
  else {
    DAT_20001823 = (DAT_20001823 & 0x7f) + 0x80;
  }
  iVar1 = FUN_0800ad94();
  if (iVar1 == 0) {
    DAT_20001819 = DAT_20001819 & 0xdf;
  }
  else {
    DAT_20001819 = (DAT_20001819 & 0xdf) + 0x20;
  }
  if (DAT_200005e0 == '\0') {
    if (((DAT_20001838 == '\x01') && (CONCAT11(DAT_20001830,DAT_2000182f) < 800)) ||
       ((DAT_20001838 == '\0' && (600 < CONCAT11(DAT_20001830,DAT_2000182f))))) {
      if (DAT_20001c06 < 100) {
        DAT_20001c06 = DAT_20001c06 + 1;
      }
      else {
        DAT_20001819 = (DAT_20001819 & 0xfd) + 2;
      }
    }
    else if (DAT_20001c06 == 0) {
      DAT_20001819 = DAT_20001819 & 0xfd;
    }
    else {
      DAT_20001c06 = DAT_20001c06 - 1;
    }
    if (((DAT_20001839 == '\x01') && (_DAT_2000182d < 800)) || ((DAT_20001839 == '\0' && (600 < _DAT_2000182d)))) {
      if (DAT_20001c04 < 100) {
        DAT_20001c04 = DAT_20001c04 + 1;
      }
      else {
        DAT_20001819 = (DAT_20001819 & 0xfe) + 1;
      }
    }
    else if (DAT_20001c04 == 0) {
      DAT_20001819 = DAT_20001819 & 0xfe;
    }
    else {
      DAT_20001c04 = DAT_20001c04 - 1;
    }
  }
  return 0;
}



/* ==== 08011368 FUN_08011368 ==== */

undefined4 FUN_08011368(void)

{
  ushort uVar1;
  
  uVar1 = CONCAT11(DAT_200017e2,DAT_200017e1);
  if (DAT_20002020 == '\0') {
    DAT_20001c16 = 0;
    DAT_20001824 = DAT_20001824 & 0xcf;
    DAT_20001816 = DAT_20001816 & 0x9f;
    DAT_20001c14 = 0;
  }
  else if (CONCAT11(DAT_2000202b,DAT_2000202a) < uVar1) {
    if (DAT_20001c16 < 0x31) {
      if (DAT_20001c16 < 0x19) {
        DAT_20001c16 = DAT_20001c16 + 1;
      }
      else {
        DAT_20001c16 = DAT_20001c16 + 1;
        DAT_20001824 = (DAT_20001824 & 0xef) + 0x10;
      }
    }
    else {
      DAT_20001816 = (DAT_20001816 & 0xdf) + 0x20;
      DAT_20001824 = (DAT_20001824 & 0xef) + 0x10;
    }
    DAT_20001c14 = 0;
    DAT_20001816 = DAT_20001816 & 0xbf;
    DAT_20001824 = DAT_20001824 & 0xdf;
  }
  else if (CONCAT11(DAT_20002029,DAT_20002028) < uVar1) {
    if (DAT_20001c16 < 0x1a) {
      if (DAT_20001c16 < 0x19) {
        DAT_20001c16 = DAT_20001c16 + 1;
      }
      else {
        DAT_20001824 = (DAT_20001824 & 0xef) + 0x10;
      }
    }
    else {
      DAT_20001c16 = DAT_20001c16 - 1;
      DAT_20001824 = (DAT_20001824 & 0xef) + 0x10;
    }
    DAT_20001c14 = 0;
    DAT_20001816 = DAT_20001816 & 0xbf;
    DAT_20001824 = DAT_20001824 & 0xdf;
  }
  else if (CONCAT11(DAT_2000202d,DAT_2000202c) < uVar1) {
    DAT_20001c14 = 0;
    DAT_20001816 = DAT_20001816 & 0xbf;
    DAT_20001824 = DAT_20001824 & 0xdf;
  }
  else if (CONCAT11(DAT_20002027,DAT_20002026) < uVar1) {
    DAT_20001c16 = 0;
    DAT_20001c14 = 0;
    DAT_20001816 = DAT_20001816 & 0x9f;
    DAT_20001824 = DAT_20001824 & 0xcf;
  }
  else if (CONCAT11(DAT_20002023,DAT_20002022) < uVar1) {
    DAT_20001c16 = 0;
    DAT_20001816 = DAT_20001816 & 0xdf;
    DAT_20001824 = DAT_20001824 & 0xef;
  }
  else if (CONCAT11(DAT_20002025,DAT_20002024) < uVar1) {
    DAT_20001816 = DAT_20001816 & 0xdf;
    DAT_20001c16 = 0;
    if (DAT_20001c14 < 0x1a) {
      if (DAT_20001c14 < 0x19) {
        DAT_20001c14 = DAT_20001c14 + 1;
        DAT_20001824 = DAT_20001824 & 0xef;
      }
      else {
        DAT_20001824 = (DAT_20001824 & 0xcf) + 0x20;
      }
    }
    else {
      DAT_20001c14 = DAT_20001c14 - 1;
      DAT_20001824 = (DAT_20001824 & 0xcf) + 0x20;
    }
  }
  else {
    DAT_20001c16 = 0;
    if (DAT_20001c14 < 0x31) {
      if (DAT_20001c14 < 0x19) {
        DAT_20001c14 = DAT_20001c14 + 1;
        DAT_20001816 = DAT_20001816 & 0xdf;
        DAT_20001824 = DAT_20001824 & 0xef;
      }
      else {
        DAT_20001c14 = DAT_20001c14 + 1;
        DAT_20001816 = DAT_20001816 & 0xdf;
        DAT_20001824 = (DAT_20001824 & 0xcf) + 0x20;
      }
    }
    else {
      DAT_20001816 = (DAT_20001816 & 0x9f) + 0x40;
      DAT_20001824 = (DAT_20001824 & 0xcf) + 0x20;
    }
  }
  return 0;
}



/* ==== 080116d4 FUN_080116d4 ==== */

void FUN_080116d4(void)

{
  DAT_20001c18 = FUN_08009884();
  DAT_20001c1a = 0x32 < DAT_20001c18;
  return;
}



/* ==== 080116fc FUN_080116fc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_080116fc(void)

{
  uint uVar1;
  int extraout_r1;
  int extraout_r1_00;
  
  FUN_08010ee8();
  uVar1 = FUN_080033a2(&DAT_2000187a);
  if (0x1e < uVar1) {
    FUN_08010770();
  }
  FUN_0800ffa8();
  FUN_08010b08();
  FUN_080101b8();
  FUN_08010d94();
  FUN_08011368();
  FUN_08011194();
  if ((DAT_200005d8 < 0xc9) || (DAT_20001839 == '\0')) {
    if (DAT_20001c08 != 0) {
      DAT_20001c08 = DAT_20001c08 - 1;
    }
  }
  else if (DAT_20001c08 < 0x14) {
    DAT_20001c08 = DAT_20001c08 + 1;
  }
  if (_DAT_20001860 == 0) {
    DAT_20000562 = 0;
  }
  else {
    DAT_20000562 = DAT_20000562 + 1;
    if (DAT_20000562 < 1000) {
      FUN_0800344e(DAT_20000562,0xfa);
      if (extraout_r1 == 0x32) {
        FUN_0800d134(0x50);
      }
    }
    else {
      FUN_0800344e(DAT_20000562,2000);
      if (extraout_r1_00 == 100) {
        FUN_0800d134(0x50);
      }
    }
    if (DAT_20001c00 != DAT_20000564) {
      DAT_20000562 = 0x14;
    }
  }
  DAT_20000564 = DAT_20001c00;
  if (DAT_200005e0 == '\0') {
    DAT_20001c1a = 0;
  }
  else if (DAT_20001831 < 0x65) {
    if (DAT_20001831 < 0x50) {
      if (DAT_20001c1b < 0x32) {
        DAT_20001c1b = DAT_20001c1b + 1;
      }
      else {
        DAT_20001819 = (DAT_20001819 & 0xf7) + 8;
        DAT_20001c1a = 1;
      }
    }
  }
  else if (DAT_20001c1b != 0) {
    DAT_20001c1b = DAT_20001c1b - 1;
  }
  return 0;
}



/* ==== 08011868 vec-14_08011868 ==== */

void vec_14_08011868(void)

{
  DAT_20000854 = DAT_20000854 + 1;
  return;
}



/* ==== 080118b2 FUN_080118b2 ==== */

bool FUN_080118b2(undefined4 *param_1)

{
  uint uVar1;
  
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
  uVar1 = DAT_40020000;
  return (uVar1 & 4) != 0;
}



/* ==== 08011900 FUN_08011900 ==== */

void FUN_08011900(undefined1 *param_1,uint param_2,undefined1 *param_3)

{
  uint uVar1;
  uint uVar2;
  
  DAT_40020020 = 0xf1;
  for (uVar2 = 0; uVar2 < param_2; uVar2 = uVar2 + 1) {
    DAT_40020004 = 0xaa;
    DAT_40020008 = 0x55;
    *param_1 = *param_3;
    param_3 = param_3 + 1;
    param_1 = param_1 + 1;
    do {
      uVar1 = DAT_40020000;
    } while ((uVar1 & 1) == 0);
    uVar1 = DAT_40020000;
    DAT_40020000 = uVar1 | 1;
  }
  DAT_40020020 = 0;
  return;
}



/* ==== 08011950 vec31_08011950 ==== */

/* WARNING: Removing unreachable block (ram,0x08011972) */
/* WARNING: Removing unreachable block (ram,0x08011976) */

void vec31_08011950(void)

{
  DAT_4000607c = 0;
  return;
}



/* ==== 08011992 FUN_08011992 ==== */

undefined4 FUN_08011992(byte *param_1,uint param_2,undefined1 *param_3)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  undefined1 *local_238;
  byte *local_234;
  undefined1 local_228 [512];
  uint local_28;
  undefined4 local_24;
  byte *pbStack_20;
  uint uStack_1c;
  undefined1 *local_18;
  
  local_24 = 0;
  bVar1 = true;
  if (param_2 < 0x201) {
    local_234 = param_1;
    for (uVar2 = 0; uVar2 < param_2; uVar2 = uVar2 + 1 & 0xffff) {
      local_28 = (uint)*local_234;
      local_234 = local_234 + 1;
      if (local_28 != 0xff) {
        bVar1 = false;
      }
    }
    pbStack_20 = param_1;
    uStack_1c = param_2;
    local_18 = param_3;
    if (bVar1) {
      FUN_08011900(param_1,param_2,param_3);
    }
    else {
      uVar2 = (uint)param_1 >> 9;
      bVar1 = param_1 + param_2 <= (byte *)((uVar2 + 1) * 0x200);
      local_238 = (undefined1 *)((uint)param_1 & 0xfffffe00);
      if (bVar1) {
        for (uVar3 = 0; uVar3 < 0x200; uVar3 = uVar3 + 1 & 0xffff) {
          local_228[uVar3] = *local_238;
          local_238 = local_238 + 1;
        }
      }
      else {
        for (uVar3 = 0; uVar3 < 0x400; uVar3 = uVar3 + 1 & 0xffff) {
          local_228[uVar3] = *local_238;
          local_238 = local_238 + 1;
        }
      }
      for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1 & 0xffff) {
        local_228[((uint)param_1 & 0x1ff) + uVar3] = *local_18;
        local_18 = local_18 + 1;
      }
      if (bVar1) {
        FUN_080118b2(uVar2 << 9);
        FUN_08011900(uVar2 << 9,0x200,local_228);
      }
      else {
        FUN_080118b2(uVar2 << 9);
        FUN_080118b2((uVar2 + 1) * 0x200);
        FUN_08011900(uVar2 << 9,0x400,local_228);
      }
    }
  }
  else {
    local_24 = 0x80;
  }
  return local_24;
}



/* ==== 08011aac FUN_08011aac ==== */

uint FUN_08011aac(uint param_1,uint param_2)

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
    FUN_08011bf4(param_1,param_2 ^ 0x80000000);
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
    if (!CARRY4(uVar1,uVar4)) goto LAB_08011ade;
  }
  uVar6 = uVar6 >> 1 | (uVar6 | 1) << 0x1f;
  uVar2 = uVar2 + 1;
  unaff_r6 = unaff_r6 + 1;
LAB_08011ade:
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



/* ==== 08011b38 FUN_08011b38 ==== */

int FUN_08011b38(uint param_1,uint param_2)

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
LAB_08011bbc:
    if ((uVar2 != 0xff) && (uVar4 != 0xff)) {
      return iVar6 * -0x80000000;
    }
  }
  else {
    uVar4 = (param_2 & 0x7fffffff) >> 0x17;
    if (uVar4 == 0) goto LAB_08011bbc;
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
      goto LAB_08011bb0;
    }
  }
  if (((0xff000000 < param_1 * 2) || (0xff000000 < param_2 * 2)) || (uVar2 + uVar4 == 0xff)) {
    return 0x7fc00000;
  }
LAB_08011bb0:
  return (iVar6 * 0x100 | 0xffU) << 0x17;
}



/* ==== 08011bf4 FUN_08011bf4 ==== */

uint FUN_08011bf4(uint param_1,uint param_2)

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
LAB_08011c28:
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
    if (uVar3 != 1) goto LAB_08011c28;
  }
  return (uVar6 + 0xc0 >> 8) << 0x1f;
}


