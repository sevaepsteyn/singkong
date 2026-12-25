/* Automatic Ghidra output, not original source. Types, names and control flow may be wrong. */

/* ==== 080030d0 FUN_080030d0 ==== */

/* WARNING: Removing unreachable block (ram,0x080030e8) */
/* WARNING: Removing unreachable block (ram,0x080030fa) */

void FUN_080030d0(void)

{
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x80035fe)(&DAT_080106b0,&DAT_20000200,0x54c);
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
  
  uVar1 = FUN_0800359a();
  FUN_08003128(uVar1,extraout_r2);
  FUN_08003654();
  uVar9 = FUN_080035d8();
  FUN_0800312c();
  uVar9 = FUN_080035f0((int)uVar9,(int)((ulonglong)uVar9 >> 0x20));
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
  uVar9 = FUN_080035f0(param_1,param_2);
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
  FUN_08008234();
  FUN_080030d0();
  FUN_08003130();
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x80035fe)(&DAT_080106b0,&DAT_20000200,0x54c);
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
  return 0x20003c9020003790;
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
  if (DAT_200006fc != 1) {
    DAT_200006fc = 1;
    DAT_200006f4 = param_1;
  }
  DAT_200006f8 = param_2;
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
  if (DAT_200006fc != 0) {
    DAT_200006fc = 0;
    if (DAT_200006f4 != (int *)0x0) {
      iVar2 = getProcessStackPointer();
      *DAT_200006f4 = iVar2 + -0x20;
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
      setProcessStackPointer(*DAT_200006f8 + 0x20);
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
  
  DAT_200006f8 = param_1;
  DAT_200006f4 = 0;
  DAT_200006fc = 1;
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
  FUN_0800d698(uVar1);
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

void FUN_0800359a(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 unaff_lr;
  uint *puVar3;
  
  uVar1 = FUN_080035e8();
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



/* ==== 080035d8 FUN_080035d8 ==== */

void FUN_080035d8(undefined4 param_1)

{
  FUN_08003142(param_1);
  return;
}



/* ==== 080035e8 FUN_080035e8 ==== */

undefined * FUN_080035e8(void)

{
  return &DAT_20003730;
}



/* ==== 080035f0 FUN_080035f0 ==== */

void FUN_080035f0(void)

{
  software_bkpt(0xab);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08003654 FUN_08003654 ==== */

undefined4 FUN_08003654(void)

{
  FUN_08003208();
  FUN_0800e29c();
  return 0;
}



/* ==== 08003664 FUN_08003664 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 FUN_08003664(undefined1 param_1,uint param_2,ushort *param_3)

{
  undefined2 uVar1;
  int iVar2;
  uint uVar3;
  int local_18;
  
  local_18 = 0;
  FUN_08006fb0(0x16);
  DAT_40045002 = 8;
  DAT_40045006 = 0;
  DAT_40045000 = DAT_40045000 & 0xfe | 1;
  DAT_40045008 = param_1;
  for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1) {
    DAT_40045000 = DAT_40045000 | 0x80;
    do {
      iVar2 = FUN_080071b0(0x16);
    } while (iVar2 == 0);
    FUN_08006a90(0x16);
    *param_3 = _DAT_4004500e;
    param_3 = param_3 + 1;
    local_18 = (uint)_DAT_4004500e + local_18;
  }
  uVar1 = FUN_0800343a(local_18,param_2);
  return uVar1;
}



/* ==== 080036e4 FUN_080036e4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080036e4(void)

{
  byte bVar1;
  
  FUN_08006fb0(0x16);
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 | 1;
  DAT_40045000 = 0;
  FUN_08006a90(0x16);
  FUN_080091e0(0x16);
  _DAT_40040050 = _DAT_40040050 | 7;
  DAT_40045002 = 0;
  DAT_40045004 = 0;
  DAT_40045006 = 0;
  DAT_4004500b = 0xff;
  DAT_4004500a = 0;
  DAT_40045000 = 0x29;
  return;
}



/* ==== 08003770 FUN_08003770 ==== */

void FUN_08003770(void)

{
  DAT_40045000 = DAT_40045000 & 0xfe;
  return;
}



/* ==== 08003784 FUN_08003784 ==== */

void FUN_08003784(void)

{
  DAT_40045000 = DAT_40045000 & 0x7f;
  FUN_08006fb0(0x16);
  FUN_08006a90(0x16);
  FUN_080091e0(0x16);
  return;
}



/* ==== 080037ac FUN_080037ac ==== */

void FUN_080037ac(void)

{
  FUN_08007c18(3,7);
  FUN_08007c18(3,8);
  FUN_080037dc();
  FUN_08007e14(3,7);
  FUN_080037dc();
  FUN_08007c18(3,7);
  FUN_080037dc();
  return;
}



/* ==== 080037dc FUN_080037dc ==== */

void FUN_080037dc(void)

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



/* ==== 080037f4 FUN_080037f4 ==== */

void FUN_080037f4(void)

{
  FUN_08007c18(3,7);
  FUN_08007e14(3,8);
  FUN_080037dc();
  FUN_08007e14(3,7);
  FUN_080037dc();
  FUN_08007c18(3,7);
  FUN_080037dc();
  return;
}



/* ==== 08003824 FUN_08003824 ==== */

uint FUN_08003824(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_08007e14(3,8);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007c18(3,7);
    FUN_080037dc();
    FUN_08007e14(3,7);
    FUN_080037dc();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_08007c2c(3,8);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08007c18(3,7);
  return unaff_r4;
}



/* ==== 08003872 FUN_08003872 ==== */

void FUN_08003872(uint param_1)

{
  byte bVar1;
  
  FUN_08007c18(3,7);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007c18(3,8);
    }
    else {
      FUN_08007e14(3,8);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_080037dc();
    FUN_08007e14(3,7);
    FUN_080037dc();
    FUN_08007c18(3,7);
    FUN_080037dc();
  }
  FUN_08007c18(3,7);
  return;
}



/* ==== 080038d0 FUN_080038d0 ==== */

undefined4 FUN_080038d0(void)

{
  FUN_08007e14(3,8);
  FUN_08007e14(3,7);
  FUN_080037dc();
  FUN_08007c18(3,8);
  FUN_080037dc();
  FUN_08007c18(3,8);
  FUN_080037dc();
  return 1;
}



/* ==== 08003902 FUN_08003902 ==== */

void FUN_08003902(void)

{
  FUN_08007c18(3,7);
  FUN_08007c18(3,8);
  FUN_080037dc();
  FUN_08007e14(3,7);
  FUN_080037dc();
  FUN_08007e14(3,8);
  FUN_080037dc();
  return;
}



/* ==== 08003932 FUN_08003932 ==== */

undefined4 FUN_08003932(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_08007e14(3,8);
  FUN_080037dc();
  FUN_08007e14(3,7);
  FUN_080037dc();
  do {
    iVar1 = FUN_08007c2c(3,8);
    if (iVar1 == 0) {
      FUN_08007c18(3,7);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_08003902();
  return 0;
}



/* ==== 08003976 FUN_08003976 ==== */

void FUN_08003976(void)

{
  FUN_08007c44(3,9,5);
  FUN_08007c18(3,9);
  FUN_08007c44(3,7,5);
  FUN_08007c18(3,7);
  FUN_08007c44(3,8,5);
  FUN_08007c18(3,8);
  return;
}



/* ==== 080039b0 FUN_080039b0 ==== */

void FUN_080039b0(void)

{
  FUN_08007c44(3,9,4);
  FUN_08007c44(3,7,5);
  FUN_08007c44(3,8,5);
  FUN_08007e14(3,9);
  FUN_08007e14(3,8);
  FUN_08007e14(3,7);
  return;
}



/* ==== 080039ea FUN_080039ea ==== */

undefined4 FUN_080039ea(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_080038d0();
  if (iVar1 == 0) {
    FUN_08003902();
    uVar2 = 0;
  }
  else {
    FUN_08003872(0x70);
    iVar1 = FUN_08003932();
    if (iVar1 == 0) {
      FUN_08003902();
      uVar2 = 0;
    }
    else {
      FUN_08003872(0xbe);
      iVar1 = FUN_08003932();
      if (iVar1 == 0) {
        FUN_08003902();
        uVar2 = 0;
      }
      else {
        FUN_08003872(8);
        iVar1 = FUN_08003932();
        if (iVar1 == 0) {
          FUN_08003902();
          uVar2 = 0;
        }
        else {
          FUN_08003872(0);
          iVar1 = FUN_08003932();
          if (iVar1 == 0) {
            FUN_08003902();
            uVar2 = 0;
          }
          else {
            FUN_08003902();
            uVar2 = 1;
          }
        }
      }
    }
  }
  return uVar2;
}



/* ==== 08003a5c FUN_08003a5c ==== */

undefined4 FUN_08003a5c(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_080038d0();
  if (iVar2 == 0) {
    FUN_08003902();
    uVar3 = 0;
  }
  else {
    FUN_08003872(0x71);
    iVar2 = FUN_08003932();
    if (iVar2 == 0) {
      FUN_08003902();
      uVar3 = 0;
    }
    else {
      for (uVar4 = 0; uVar4 < 6; uVar4 = uVar4 + 1 & 0xff) {
        uVar1 = FUN_08003824();
        *(undefined1 *)(param_1 + uVar4) = uVar1;
        if (uVar4 + 1 < 6) {
          FUN_080037ac();
        }
        else {
          FUN_080037f4();
        }
      }
      FUN_08003902();
      uVar3 = 1;
    }
  }
  return uVar3;
}



/* ==== 08003ab0 FUN_08003ab0 ==== */

short FUN_08003ab0(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = FUN_080038d0();
  if (iVar2 == 0) {
    FUN_08003902();
    sVar1 = 0;
  }
  else {
    FUN_08003872(0x71);
    iVar2 = FUN_08003932();
    if (iVar2 == 0) {
      FUN_08003902();
      sVar1 = 0;
    }
    else {
      sVar1 = FUN_08003824();
      FUN_080037f4();
      FUN_08003902();
      sVar1 = sVar1 * 0x100 + 1;
    }
  }
  return sVar1;
}



/* ==== 08003aee FUN_08003aee ==== */

undefined4 FUN_08003aee(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_080038d0();
  if (iVar1 == 0) {
    FUN_08003902();
    uVar2 = 0;
  }
  else {
    FUN_08003872(0x70);
    iVar1 = FUN_08003932();
    if (iVar1 == 0) {
      FUN_08003902();
      uVar2 = 0;
    }
    else {
      FUN_08003872(0xba);
      FUN_08003932();
      FUN_08003902();
      uVar2 = 1;
    }
  }
  return uVar2;
}



/* ==== 08003b28 FUN_08003b28 ==== */

undefined4 FUN_08003b28(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_080038d0();
  if (iVar1 == 0) {
    FUN_08003902();
    uVar2 = 0;
  }
  else {
    FUN_08003872(0x70);
    iVar1 = FUN_08003932();
    if (iVar1 == 0) {
      FUN_08003902();
      uVar2 = 0;
    }
    else {
      FUN_08003872(0xac);
      iVar1 = FUN_08003932();
      if (iVar1 == 0) {
        FUN_08003902();
        uVar2 = 0;
      }
      else {
        FUN_08003872(0x33);
        iVar1 = FUN_08003932();
        if (iVar1 == 0) {
          FUN_08003902();
          uVar2 = 0;
        }
        else {
          FUN_08003872(0);
          iVar1 = FUN_08003932();
          if (iVar1 == 0) {
            FUN_08003902();
            uVar2 = 0;
          }
          else {
            FUN_08003902();
            uVar2 = 1;
          }
        }
      }
    }
  }
  return uVar2;
}



/* ==== 08003b9a FUN_08003b9a ==== */

void FUN_08003b9a(void)

{
  FUN_080039b0();
  return;
}



/* ==== 08003ba4 FUN_08003ba4 ==== */

void FUN_08003ba4(void)

{
  uint uVar1;
  
  if (DAT_2000041c == '\0') {
    FUN_08003aee();
    DAT_2000041c = '\x01';
  }
  else if (DAT_2000041c == '\x01') {
    uVar1 = FUN_08003ab0();
    if ((uVar1 & 1) != 0) {
      if ((uVar1 & 0x800) == 0) {
        FUN_080039ea();
      }
      else {
        FUN_08003b28();
        DAT_2000041c = '\x03';
      }
    }
  }
  else if (DAT_2000041c == '\x02') {
    FUN_08003b28();
    DAT_2000041c = '\x03';
  }
  else if (DAT_2000041c == '\x03') {
    FUN_08003a5c(&DAT_2000041e);
    FUN_0800bb40();
    DAT_2000041c = '\0';
  }
  return;
}



/* ==== 08003c20 FUN_08003c20 ==== */

void FUN_08003c20(void)

{
  FUN_08003976();
  return;
}



/* ==== 08003c28 FUN_08003c28 ==== */

void FUN_08003c28(void)

{
  FUN_080039b0();
  return;
}



/* ==== 08003c30 FUN_08003c30 ==== */

void FUN_08003c30(void)

{
  FUN_08007c18(3,0xb);
  FUN_08007c18(3,10);
  FUN_08003c60();
  FUN_08007e14(3,0xb);
  FUN_08003c60();
  FUN_08007c18(3,0xb);
  FUN_08003c60();
  return;
}



/* ==== 08003c60 FUN_08003c60 ==== */

void FUN_08003c60(void)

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



/* ==== 08003c78 FUN_08003c78 ==== */

void FUN_08003c78(void)

{
  FUN_08007c18(3,0xb);
  FUN_08007e14(3,10);
  FUN_08003c60();
  FUN_08007e14(3,0xb);
  FUN_08003c60();
  FUN_08007c18(3,0xb);
  FUN_08003c60();
  return;
}



/* ==== 08003ca8 FUN_08003ca8 ==== */

uint FUN_08003ca8(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_08007e14(3,10);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007c18(3,0xb);
    FUN_08003c60();
    FUN_08007e14(3,0xb);
    FUN_08003c60();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_08007c2c(3,10);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08007c18(3,0xb);
  return unaff_r4;
}



/* ==== 08003cf6 FUN_08003cf6 ==== */

void FUN_08003cf6(uint param_1)

{
  byte bVar1;
  
  FUN_08007c18(3,0xb);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007c18(3,10);
    }
    else {
      FUN_08007e14(3,10);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08003c60();
    FUN_08007e14(3,0xb);
    FUN_08003c60();
    FUN_08007c18(3,0xb);
    FUN_08003c60();
  }
  FUN_08007c18(3,0xb);
  return;
}



/* ==== 08003d54 FUN_08003d54 ==== */

undefined4 FUN_08003d54(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_08007e14(3,10);
  FUN_08007e14(3,0xb);
  FUN_08003c60();
  iVar1 = FUN_08007c2c(3,10);
  uVar2 = 0;
  if (iVar1 != 0) {
    FUN_08007c18(3,10);
    FUN_08003c60();
    iVar1 = FUN_08007c2c(3,10);
    if (iVar1 == 0) {
      FUN_08007c18(3,10);
      FUN_08003c60();
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* ==== 08003da4 FUN_08003da4 ==== */

void FUN_08003da4(void)

{
  FUN_08007c18(3,0xb);
  FUN_08007c18(3,10);
  FUN_08003c60();
  FUN_08007e14(3,0xb);
  FUN_08003c60();
  FUN_08007e14(3,10);
  FUN_08003c60();
  return;
}



/* ==== 08003dd4 FUN_08003dd4 ==== */

undefined4 FUN_08003dd4(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_08007e14(3,10);
  FUN_08003c60();
  FUN_08007e14(3,0xb);
  FUN_08003c60();
  do {
    iVar1 = FUN_08007c2c(3,10);
    if (iVar1 == 0) {
      FUN_08007c18(3,0xb);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_08003da4();
  return 0;
}



/* ==== 08003e18 FUN_08003e18 ==== */

void FUN_08003e18(void)

{
  FUN_08007c44(3,0xb,5);
  FUN_08007c18(3,0xb);
  FUN_08007c44(3,10,5);
  FUN_08007c18(3,10);
  return;
}



/* ==== 08003e40 FUN_08003e40 ==== */

void FUN_08003e40(void)

{
  FUN_08007c44(3,0xb,5);
  FUN_08007c44(3,10,5);
  return;
}



/* ==== 08003e58 FUN_08003e58 ==== */

undefined4 FUN_08003e58(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08003d54();
  if (iVar1 == 0) {
    FUN_08003da4();
    uVar2 = 0;
  }
  else {
    FUN_08003cf6(100);
    iVar1 = FUN_08003dd4();
    if (iVar1 == 0) {
      FUN_08003da4();
      uVar2 = 0;
    }
    else {
      FUN_08003cf6(param_1);
      iVar1 = FUN_08003dd4();
      if (iVar1 == 0) {
        FUN_08003da4();
        uVar2 = 0;
      }
      else {
        FUN_08003cf6(param_2);
        iVar1 = FUN_08003dd4();
        if (iVar1 == 0) {
          FUN_08003da4();
          uVar2 = 0;
        }
        else {
          FUN_08003da4();
          uVar2 = 1;
        }
      }
    }
  }
  return uVar2;
}



/* ==== 08003eb8 FUN_08003eb8 ==== */

undefined4 FUN_08003eb8(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_08003d54();
  if (iVar2 == 0) {
    FUN_08003da4();
    uVar3 = 0;
  }
  else {
    FUN_08003cf6(0x65);
    iVar2 = FUN_08003dd4();
    if (iVar2 == 0) {
      FUN_08003da4();
      uVar3 = 0;
    }
    else {
      for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1 & 0xff) {
        uVar1 = FUN_08003ca8();
        *(undefined1 *)(param_1 + uVar4) = uVar1;
        if (uVar4 + 1 < 8) {
          FUN_08003c30();
        }
        else {
          FUN_08003c78();
        }
      }
      FUN_08003da4();
      uVar3 = 1;
    }
  }
  return uVar3;
}



/* ==== 08003f0c FUN_08003f0c ==== */

undefined4 FUN_08003f0c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = FUN_08003d54();
  if (iVar1 == 0) {
    FUN_08003da4();
    uVar2 = 0;
  }
  else {
    FUN_08003cf6(100);
    iVar1 = FUN_08003dd4();
    if (iVar1 == 0) {
      FUN_08003da4();
      uVar2 = 0;
    }
    else {
      FUN_08003cf6(0);
      iVar1 = FUN_08003dd4();
      if (iVar1 == 0) {
        FUN_08003da4();
        uVar2 = 0;
      }
      else {
        for (uVar3 = 0; uVar3 < 7; uVar3 = uVar3 + 1 & 0xff) {
          FUN_08003cf6(*(undefined1 *)(param_1 + uVar3));
          iVar1 = FUN_08003dd4();
          if (iVar1 == 0) {
            FUN_08003da4();
            return 0;
          }
        }
        FUN_08003da4();
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}



/* ==== 08003f78 FUN_08003f78 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08003f78(void)

{
  int iVar1;
  
  DAT_2000170f = 0;
  DAT_200016ce = 1;
  DAT_200016d0 = 0;
  DAT_200016d1 = 0;
  DAT_200016d4 = 0x30;
  DAT_200016d5 = 0x30;
  FUN_08007fe4();
                    /* WARNING: Switch is manually overridden */
  switch((uint)*(byte *)(DAT_2000171d + 0x8003f65) * 2) {
  case 0x18:
    _DAT_2000168a = 2000;
    break;
  case 0x28:
    _DAT_2000168a = 0x9c4;
    break;
  case 0x36:
    _DAT_2000168a = 0xa28;
    break;
  case 0x46:
    _DAT_2000168a = 0xa8c;
    break;
  case 0x56:
    _DAT_2000168a = 0xb54;
    break;
  case 100:
    _DAT_2000168a = 3000;
    break;
  case 0x74:
    _DAT_2000168a = 0xbea;
    break;
  case 0x84:
    _DAT_2000168a = 0xc80;
    break;
  case 0x94:
    _DAT_2000168a = 0xdac;
    break;
  case 0xa2:
    _DAT_2000168a = 4000;
    break;
  case 0xb2:
    _DAT_2000168a = 0x1068;
    break;
  case 0xc0:
    _DAT_2000168a = 5000;
    break;
  case 0xce:
    _DAT_2000168a = 5000;
  }
  _DAT_2000168a = (DAT_2000171f - 0x30) * _DAT_2000168a;
  DAT_200016c6 = 0;
  DAT_200016c7 = 0;
  DAT_200016de = 0;
  DAT_200016e3 = 0;
  DAT_200016e4 = 0;
  DAT_200016df = 0;
  DAT_200016e0 = 0;
  FUN_080033c4(0,&DAT_20001703);
  FUN_0800f308();
  DAT_200016f0 = 0;
  DAT_20001715 = 0;
  iVar1 = FUN_0800c85c();
  if (iVar1 != 0) {
    DAT_200016f1 = 1;
    FUN_0800c884();
  }
  DAT_20001711 = 0;
  DAT_20001712 = 0;
  DAT_20001716 = 1;
  func_0x0800b8ac();
  return;
}



/* ==== 08004118 FUN_08004118 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08004118(void)

{
  DAT_2000170f = 0;
  DAT_200016ce = 1;
  DAT_200016d0 = 0;
  DAT_200016d1 = 0;
  DAT_200016d4 = 0x30;
  DAT_200016d5 = 0x30;
  FUN_08007fe4();
                    /* WARNING: Switch is manually overridden */
  switch((uint)*(byte *)((int)&DAT_08004104 + DAT_2000171d + 1) * 2) {
  case 0x18:
    _DAT_2000168a = 2000;
    break;
  case 0x28:
    _DAT_2000168a = 0x9c4;
    break;
  case 0x36:
    _DAT_2000168a = 0xa28;
    break;
  case 0x46:
    _DAT_2000168a = 0xa8c;
    break;
  case 0x56:
    _DAT_2000168a = 0xb54;
    break;
  case 100:
    _DAT_2000168a = 3000;
    break;
  case 0x74:
    _DAT_2000168a = 0xbea;
    break;
  case 0x84:
    _DAT_2000168a = 0xc80;
    break;
  case 0x94:
    _DAT_2000168a = 0xdac;
    break;
  case 0xa2:
    _DAT_2000168a = 4000;
    break;
  case 0xb2:
    _DAT_2000168a = 0x1068;
    break;
  case 0xc0:
    _DAT_2000168a = 5000;
    break;
  case 0xce:
    _DAT_2000168a = 5000;
  }
  _DAT_2000168a = (DAT_2000171f - 0x30) * _DAT_2000168a;
  DAT_200016c6 = 0;
  DAT_200016c7 = 0;
  DAT_200016de = 0;
  DAT_200016e3 = 0;
  DAT_200016e4 = 0;
  DAT_200016df = 0;
  DAT_200016e0 = 0;
  FUN_080033c4(0,&DAT_20001703);
  DAT_200016e1 = 0;
  DAT_200016e2 = 0;
  FUN_0800f334();
  DAT_200016f0 = 1;
  DAT_20001715 = 0;
  return;
}



/* ==== 0800429c FUN_0800429c ==== */

undefined8 FUN_0800429c(int param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  if ((int)param_2 < 2) {
    uVar1 = 0;
  }
  else {
    DAT_200026e0 = 0xa5;
    for (uVar2 = 0; (int)uVar2 < (int)param_2; uVar2 = uVar2 + 1 & 0xffff) {
      (&DAT_200026e1)[uVar2] = *(undefined1 *)(param_1 + uVar2);
    }
    param_2 = param_2 + 1 & 0xffff;
    DAT_2000052c = DAT_2000052c + 1;
    FUN_080048d8(0xb,9,0,0,param_2,&DAT_200026e0,&DAT_40041110);
    uVar1 = FUN_080049ec(0xb);
  }
  return CONCAT44(param_2,uVar1);
}



/* ==== 080042fc FUN_080042fc ==== */

void FUN_080042fc(void)

{
  return;
}



/* ==== 080042fe FUN_080042fe ==== */

void FUN_080042fe(void)

{
  return;
}



/* ==== 08004304 FUN_08004304 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08004304(void)

{
  short sVar1;
  short sVar2;
  byte bVar3;
  undefined2 uVar4;
  int iVar5;
  uint uVar6;
  undefined4 uVar7;
  
  DAT_200016ee = 1;
  iVar5 = FUN_080033a2(&DAT_20001703);
  FUN_080033c4(iVar5 + 1,&DAT_20001703);
  uVar6 = FUN_080033a2(&DAT_20001703);
  if ((uVar6 & 3) == 0) {
    iVar5 = FUN_080033a2(&DAT_2000209c);
    FUN_080033c4(iVar5 + 1,&DAT_2000209c);
  }
  if (DAT_2000170f != '\0') {
    DAT_2000170f = DAT_2000170f + -1;
  }
                    /* WARNING: Switch is manually overridden */
  switch(DAT_20001715) {
  case 0:
    FUN_08007e14(2,6);
  case 1:
    iVar5 = FUN_0800cd48();
    if (iVar5 == 0) {
      FUN_0800cd28();
      DAT_20001713 = '\x01';
    }
    else {
      iVar5 = FUN_080033a2(&DAT_20002084);
      if (iVar5 != 0x20220430) {
        FUN_0800cd28();
        DAT_20001713 = '\x01';
      }
    }
    if (CONCAT11(DAT_20001712,DAT_20001711) == 0) {
      FUN_080095dc(DAT_20001e98,(uint)DAT_20001e9a * 0x19,(DAT_20001ecc & 0x7f) << 1,(uint)DAT_20001ece * 100);
    }
    else {
      FUN_080095dc(5,500,0x14);
    }
    FUN_08009808(CONCAT11(DAT_20001f7f,DAT_20001f7e),(uint)DAT_20001e96 * 0x19);
    FUN_080099a4((uint)CONCAT11(DAT_20001ef9,DAT_20001ef8) * 10,(uint)CONCAT11(DAT_20001efb,DAT_20001efa) * 10);
    DAT_20001f31 = 0;
    iVar5 = FUN_0800d428();
    if (iVar5 == 0) {
      FUN_0800d404();
      DAT_20001714 = '\x01';
    }
    if (DAT_20001716 != '\0') {
      DAT_20001716 = '\0';
      iVar5 = FUN_080033a2(&DAT_20002094);
      FUN_080033c4(iVar5 + 1,&DAT_20002094);
      DAT_20001714 = '\x01';
    }
    FUN_080033a2(&DAT_200020a4);
    FUN_0800e3cc();
    uVar7 = FUN_080033a2(&DAT_20002098);
    uVar4 = FUN_0800e3e4(_DAT_2000168a,uVar7);
    DAT_20001686 = (undefined1)uVar4;
    DAT_20001687 = (undefined1)((ushort)uVar4 >> 8);
    if (DAT_20001a9a != '\0') {
      DAT_200016b1 = (DAT_200016b1 & 0xf7) + 8;
    }
    DAT_20001715 = 2;
  case 9:
    break;
  case 2:
    uVar6 = FUN_080033a2(&DAT_20001703);
    if (0x14 < uVar6) {
      if (DAT_200016f0 == '\0') {
        FUN_0800bbc4(1);
      }
      else {
        FUN_0800bbc4(0x30);
      }
      DAT_20001715 = 3;
    }
  case 3:
    uVar6 = FUN_080033a2(&DAT_20001703);
    if (10 < uVar6) {
      FUN_0800fdf4();
    }
    FUN_0800b2d4();
    iVar5 = FUN_0800ae98();
    if ((iVar5 == 4) || (iVar5 == 5)) {
      FUN_080080c0();
      DAT_200003d4 = '\x01';
      DAT_20001715 = (undefined1)iVar5;
    }
    break;
  case 4:
    if (DAT_200003d4 == '\0') {
      DAT_20001715 = 3;
    }
    break;
  case 5:
    if (DAT_200003d4 == '\0') {
      DAT_20001715 = 3;
    }
    break;
  case 6:
    break;
  case 7:
    break;
  case 8:
  }
  uVar6 = FUN_08007c2c(0,3);
  DAT_200016ca = ~(byte)(uVar6 >> 3) & 1;
  uVar6 = FUN_08007c2c(2,5);
  DAT_200016c8 = (undefined1)((uVar6 & 0x20) >> 5);
  uVar6 = FUN_08007c2c(2,10);
  DAT_200016c9 = ~(byte)(uVar6 >> 10) & 1;
  uVar6 = FUN_08007c2c(2,7);
  sVar2 = CONCAT11(DAT_200016e0,DAT_200016df);
  sVar1 = CONCAT11(DAT_200016c7,DAT_200016c6);
  bVar3 = ~(byte)(uVar6 >> 7);
  DAT_200016cb = bVar3 & 1;
  DAT_200016af = bVar3 << 7 | DAT_200016af & 0x7f;
  if (0 < (int)((int)((uint)DAT_200016c7 << 0x18) >> 0x10 | (uint)DAT_200016c6)) {
    sVar1 = ((ushort)(((uint)DAT_200016c7 << 0x18) >> 0x10) | (ushort)DAT_200016c6) - 1;
    DAT_200016f2 = 1;
  }
  DAT_200016c7 = (byte)((ushort)sVar1 >> 8);
  DAT_200016c6 = (byte)sVar1;
  if (0 < (int)((int)((uint)DAT_200016e0 << 0x18) >> 0x10 | (uint)DAT_200016df)) {
    sVar2 = ((ushort)(((uint)DAT_200016e0 << 0x18) >> 0x10) | (ushort)DAT_200016df) - 1;
  }
  DAT_200016e0 = (byte)((ushort)sVar2 >> 8);
  DAT_200016df = (byte)sVar2;
  if ('\0' < DAT_200016da) {
    DAT_200016da = DAT_200016da + -1;
  }
  iVar5 = FUN_0800344e(DAT_20000470,10);
  if (iVar5 < (int)(uint)CONCAT11(DAT_20001f03,DAT_20001f02)) {
    sVar1 = ((ushort)(((uint)DAT_200016e2 << 0x18) >> 0x10) | (ushort)DAT_200016e1) + 1;
  }
  else {
    sVar1 = 0;
  }
  DAT_200016e2 = (byte)((ushort)sVar1 >> 8);
  DAT_200016e1 = (byte)sVar1;
  if (DAT_20001713 != '\0') {
    FUN_0800cdb0();
    sVar1 = CONCAT11(DAT_200016e2,DAT_200016e1);
    DAT_20001713 = '\0';
  }
  DAT_200016e2 = (byte)((ushort)sVar1 >> 8);
  DAT_200016e1 = (byte)sVar1;
  if (DAT_20001714 != '\0') {
    FUN_0800d456();
    sVar1 = CONCAT11(DAT_200016e2,DAT_200016e1);
    DAT_20001714 = '\0';
  }
  DAT_200016e2 = (byte)((ushort)sVar1 >> 8);
  DAT_200016e1 = (byte)sVar1;
  return;
}



/* ==== 080047c4 FUN_080047c4 ==== */

undefined4 FUN_080047c4(void)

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
    switch((uint)(&switchD_080047e2::switchdataD_08004706)[uVar3] * 2) {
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



/* ==== 08004878 caseD_17 ==== */

void switchD_080047e2::caseD_17(void)

{
  FUN_0800e85c();
  return;
}



/* ==== 08004880 FUN_08004880 ==== */

void FUN_08004880(void)

{
  FUN_0800e850();
  FUN_08007c44(2,3,5);
  FUN_08007c18(2,3);
  FUN_08007c44(2,4,5);
  FUN_08007c18(2,4);
  FUN_08007c44(1,0,5);
  FUN_08007c18(1,0);
  FUN_08007c44(7,2,5);
  FUN_08007c18(7,2);
  return;
}



/* ==== 080048d0 FUN_080048d0 ==== */

void FUN_080048d0(void)

{
  FUN_0800e85c();
  return;
}



/* ==== 080048d8 FUN_080048d8 ==== */

void FUN_080048d8(int param_1,int param_2,ushort param_3,short param_4,undefined2 param_5,uint param_6,uint param_7)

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



/* ==== 080049ec FUN_080049ec ==== */

void FUN_080049ec(int param_1)

{
  DAT_4000500c = 0xf1;
  (&DAT_40005010)[(int)(((uint)(param_1 >> 0x1f) >> 0x1d) + param_1) >> 3] =
       (char)(1 << (param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1d) + param_1) >> 3) * -8 & 0xffU));
  DAT_4000500c = 0;
  return;
}



/* ==== 08004a24 FUN_08004a24 ==== */

void FUN_08004a24(undefined4 param_1)

{
  undefined1 uVar1;
  undefined1 extraout_var;
  undefined1 extraout_var_00;
  undefined1 extraout_var_01;
  undefined2 uVar2;
  undefined1 extraout_var_02;
  uint uVar3;
  uint uVar4;
  
  DAT_2000192b = 0;
  DAT_2000192c = 0;
  DAT_2000192d = 0x14;
  uVar3 = 3;
  for (uVar4 = 0; uVar4 < 0x14; uVar4 = uVar4 + 1 & 0xff) {
    FUN_0800343a((&DAT_20002390)[uVar4],10);
    (&DAT_2000192b)[uVar3] = extraout_var;
    uVar1 = FUN_0800343a((&DAT_20002390)[uVar4],10);
    (&DAT_2000192c)[uVar3] = uVar1;
    uVar3 = uVar3 + 2 & 0xffff;
  }
  (&DAT_2000192b)[uVar3] = 8;
  uVar3 = uVar3 + 1;
  for (uVar4 = 0; uVar3 = uVar3 & 0xffff, uVar4 < 8; uVar4 = uVar4 + 1 & 0xff) {
    (&DAT_2000192b)[uVar3] = (char)((ushort)*(undefined2 *)(&DAT_2000166b + uVar4 * 2) >> 8);
    (&DAT_2000192c)[uVar3] = (&DAT_2000166b)[uVar4 * 2];
    uVar3 = uVar3 + 2;
  }
  (&DAT_2000192b)[uVar3] = DAT_20001680;
  (&DAT_2000192c)[uVar3] = DAT_2000167f;
  uVar3 = uVar3 + 2 & 0xffff;
  (&DAT_2000192b)[uVar3] = DAT_20001682;
  (&DAT_2000192c)[uVar3] = DAT_20001681;
  uVar3 = uVar3 + 2 & 0xffff;
  FUN_0800344e(CONCAT11(DAT_20001684,DAT_20001683),10);
  (&DAT_2000192b)[uVar3] = extraout_var_00;
  uVar1 = FUN_0800344e(CONCAT11(DAT_20001684,DAT_20001683),10);
  (&DAT_2000192c)[uVar3] = uVar1;
  uVar3 = uVar3 + 2 & 0xffff;
  (&DAT_2000192b)[uVar3] = 0;
  uVar3 = uVar3 + 1 & 0xffff;
  FUN_0800344e(CONCAT11(DAT_20001687,DAT_20001686),10);
  (&DAT_2000192b)[uVar3] = extraout_var_01;
  uVar1 = FUN_0800344e(CONCAT11(DAT_20001687,DAT_20001686),10);
  (&DAT_2000192c)[uVar3] = uVar1;
  uVar3 = uVar3 + 2 & 0xffff;
  uVar2 = FUN_080033a2(&DAT_20002098);
  DAT_20001688 = (undefined1)uVar2;
  DAT_20001689 = (undefined1)((ushort)uVar2 >> 8);
  (&DAT_2000192b)[uVar3] = DAT_20001689;
  (&DAT_2000192c)[uVar3] = DAT_20001688;
  uVar3 = uVar3 + 2 & 0xffff;
  FUN_0800344e(DAT_20000308,10);
  (&DAT_2000192b)[uVar3] = extraout_var_02;
  uVar1 = FUN_0800344e(DAT_20000308,10);
  (&DAT_2000192c)[uVar3] = uVar1;
  FUN_08005f60(param_1,0x42,&DAT_2000192b,uVar3 + 2 & 0xffff);
  return;
}



/* ==== 08004c10 FUN_08004c10 ==== */

void FUN_08004c10(undefined4 param_1)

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
  FUN_08005f60(param_1,0xc1,&local_20,0x14);
  return;
}



/* ==== 08004c54 FUN_08004c54 ==== */

void FUN_08004c54(undefined4 param_1)

{
  undefined1 auStack_1c [20];
  
  FUN_08003150(auStack_1c,"KSS16pA-3029-1.18",0x14);
  FUN_08005f60(param_1,0xc1,auStack_1c,0x14);
  return;
}



/* ==== 08004c78 FUN_08004c78 ==== */

void FUN_08004c78(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  undefined4 local_18;
  undefined4 local_14;
  
  DAT_2000192b = 0;
  DAT_2000192c = 0;
  DAT_2000192d = 0x14;
  uVar2 = 3;
  for (uVar1 = 0; uVar1 < 0x14; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_2000192b)[uVar2] = (&DAT_2000168e)[uVar1];
    uVar2 = uVar2 + 1 & 0xffff;
  }
  (&DAT_2000192b)[uVar2] = 8;
  for (uVar1 = 0; uVar2 = uVar2 + 1 & 0xffff, uVar1 < 8; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_2000192b)[uVar2] = (&DAT_200016a2)[uVar1];
  }
  (&DAT_2000192b)[uVar2] = DAT_200016aa;
  uVar1 = uVar2 + 1 & 0xffff;
  (&DAT_2000192b)[uVar1] = DAT_200016ab;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_2000192b)[uVar1] = DAT_200016ac;
  for (uVar2 = 0; uVar1 = uVar1 + 1 & 0xffff, uVar2 < 5; uVar2 = uVar2 + 1 & 0xff) {
    (&DAT_2000192b)[uVar1] = (&DAT_200016ad)[uVar2];
  }
  local_18 = param_3;
  local_14 = param_4;
  FUN_0800a434(&local_18);
  DAT_200016b3 = (undefined1)local_18;
  DAT_200016b4 = (undefined1)((uint)local_18 >> 8);
  DAT_200016b5 = (undefined1)((uint)local_18 >> 0x10);
  DAT_200016b6 = (undefined1)((uint)local_18 >> 0x18);
  DAT_200016b7 = (undefined1)local_14;
  DAT_200016b8 = (undefined1)((uint)local_14 >> 8);
  (&DAT_2000192b)[uVar1] = DAT_200016b3;
  (&DAT_2000192c)[uVar1] = DAT_200016b4;
  uVar1 = uVar1 + 2;
  for (uVar2 = 0; uVar1 = uVar1 & 0xffff, uVar2 < 2; uVar2 = uVar2 + 1 & 0xff) {
    (&DAT_2000192b)[uVar1] = (&DAT_200016bb)[uVar2];
    uVar1 = uVar1 + 1;
  }
  (&DAT_2000192b)[uVar1] = 1;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_2000192b)[uVar1] = 0x14;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_2000192b)[uVar1] = 0;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_2000192b)[uVar1] = DAT_200016b5;
  (&DAT_2000192c)[uVar1] = DAT_200016b6;
  FUN_08005f60(param_1,0x44,&DAT_2000192b,uVar1 + 2 & 0xffff);
  return;
}



/* ==== 08004dd0 FUN_08004dd0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08004dd0(int param_1,undefined1 *param_2,undefined1 *param_3)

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
  
  uVar6 = DAT_20001f7e;
  uVar5 = DAT_20001f73;
  uVar4 = DAT_20001f72;
  uVar3 = DAT_20001f71;
  uVar2 = DAT_20001f70;
  uVar1 = DAT_20001f6e;
  if (param_1 == 0xab) {
    DAT_20001f7c = param_2[1];
    DAT_20001f7d = *param_2;
    DAT_20001713 = 1;
    param_1 = 0;
    *param_3 = 0;
  }
  else if (param_1 < 0xac) {
    if (param_1 == 0xa6) {
      *param_3 = DAT_20001f6f;
      param_3[1] = uVar1;
      param_3[2] = uVar3;
      param_3[3] = uVar2;
      param_3[4] = uVar5;
      param_3[5] = uVar4;
      param_1 = 6;
    }
    else if (param_1 < 0xa7) {
      if (param_1 == 0x31) {
        uVar8 = FUN_080033a2(&DAT_200020a0);
        FUN_080033c4(uVar8,&DAT_20001f80);
        iVar9 = FUN_080033a2(&DAT_20001f80);
        iVar10 = FUN_0800343a(DAT_20000300,0x168);
        iVar9 = iVar9 + iVar10;
        *param_3 = DAT_200016c5;
        param_3[1] = (char)((uint)iVar9 >> 0x18);
        param_3[2] = (char)((uint)iVar9 >> 0x10);
        param_3[3] = (char)((uint)iVar9 >> 8);
        param_3[4] = (char)iVar9;
        param_1 = 5;
      }
      else if (param_1 == 0x33) {
        FUN_080033c4(CONCAT13(param_2[4],CONCAT12(param_2[5],CONCAT11(param_2[6],param_2[7]))),&DAT_20001f80);
        uVar8 = FUN_080033a2(&DAT_20001f80);
        FUN_080033c4(uVar8,&DAT_200020a0);
        DAT_20000300 = 0;
        DAT_20001714 = 1;
        param_1 = 0;
        *param_3 = 0;
      }
    }
    else if (param_1 == 0xa7) {
      DAT_20001f6e = param_2[1];
      DAT_20001f6f = *param_2;
      DAT_20001f70 = param_2[3];
      DAT_20001f71 = param_2[2];
      DAT_20001f72 = param_2[5];
      DAT_20001f73 = param_2[4];
      DAT_20001713 = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xa9) {
      DAT_20001f74 = param_2[1];
      DAT_20001f75 = *param_2;
      DAT_20001713 = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xaa) {
      DAT_20001f7a = param_2[1];
      DAT_20001f7b = *param_2;
      DAT_20001713 = 1;
      param_1 = 0;
      *param_3 = 0;
    }
  }
  else if (param_1 == 0xbd) {
    FUN_080033c4(CONCAT11(*param_2,param_2[1]),&DAT_20002098);
    uVar7 = FUN_080033a2(&DAT_20002098);
    DAT_20001f6c = (undefined1)uVar7;
    DAT_20001f6d = (undefined1)((ushort)uVar7 >> 8);
    uVar8 = FUN_080033a2(&DAT_20002098);
    uVar7 = FUN_0800e3e4(_DAT_2000168a,uVar8);
    DAT_20001686 = (undefined1)uVar7;
    DAT_20001687 = (undefined1)((ushort)uVar7 >> 8);
    DAT_20001714 = 1;
    param_1 = 0;
    *param_3 = 0;
  }
  else if (param_1 < 0xbe) {
    if (param_1 == 0xac) {
      DAT_20001f78 = param_2[1];
      DAT_20001f79 = *param_2;
      DAT_20001713 = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xad) {
      DAT_20001f76 = param_2[1];
      DAT_20001f77 = *param_2;
      DAT_20001713 = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xb4) {
      DAT_20001713 = 1;
      param_1 = 0;
      *param_3 = 0;
    }
  }
  else if (param_1 == 0xc4) {
    DAT_20001f7e = param_2[1];
    DAT_20001f7f = *param_2;
    DAT_20001713 = 1;
    FUN_08009808(CONCAT11(DAT_20001f7f,DAT_20001f7e),(uint)DAT_20001e96 * 0x19);
    param_1 = 0;
    *param_3 = 0;
  }
  else if (param_1 == 0xc5) {
    *param_3 = DAT_20001f7f;
    param_3[1] = uVar6;
    param_1 = 2;
  }
  return param_1;
}



/* ==== 0800509c FUN_0800509c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_0800509c(undefined1 *param_1,byte *param_2,byte *param_3)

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
  
  bVar6 = DAT_20001f37;
  bVar5 = DAT_20001f36;
  bVar4 = DAT_20001f35;
  bVar3 = DAT_20001f34;
  bVar2 = DAT_20001f33;
  if (param_1 == (undefined1 *)0xb7) {
    DAT_20001f30 = *param_2;
    DAT_20001f31 = 0;
    DAT_20001713 = 1;
    param_1 = (undefined1 *)0x0;
    goto LAB_08005106;
  }
  if ((int)param_1 < 0xb8) {
    if (param_1 == (undefined1 *)0xa1) {
      iVar8 = FUN_0800bebc(CONCAT11(*param_2,param_2[1]) & 0xfff);
      if (iVar8 == 0) {
        param_1 = (undefined1 *)0x30;
      }
      else {
        FUN_0800c128(param_3);
        param_1 = (undefined1 *)0x30;
      }
      goto LAB_08005106;
    }
    if ((int)param_1 < 0xa2) {
      if (param_1 == (undefined1 *)0x32) {
        param_1 = (undefined1 *)(uint)*param_2;
        if (param_1 != (undefined1 *)0x30) {
          if (*param_2 == 0x31) {
            FUN_0800a2b8();
            FUN_0800f308();
            param_1 = &DAT_200016ce;
            DAT_200016dc = 0;
          }
          else {
            param_1 = (undefined1 *)(uint)*param_2;
            if (param_1 == (undefined1 *)0x20) {
              param_1 = (undefined1 *)(uint)param_2[1];
            }
          }
        }
        goto LAB_08005106;
      }
      if (param_1 == (undefined1 *)0x35) goto LAB_08005106;
      if (param_1 == (undefined1 *)0x9e) {
        *param_3 = DAT_20001f6b;
        param_3[1] = DAT_20001f6a;
        param_1 = (undefined1 *)0x2;
        goto LAB_08005106;
      }
      bVar12 = param_1 == (undefined1 *)0x9f;
    }
    else {
      if (param_1 == (undefined1 *)0xb1) {
        *param_3 = DAT_20000434;
        param_3[1] = DAT_20000433;
        param_3[2] = DAT_20000432;
        param_3[3] = DAT_20000430;
        param_3[4] = DAT_2000042f;
        param_3[5] = DAT_2000042e;
        param_1 = (undefined1 *)0x6;
        goto LAB_08005106;
      }
      if (param_1 == (undefined1 *)0xb2) {
        pbVar11 = (byte *)(uint)param_2[4];
        FUN_0800acf0(*param_2,param_2[1],param_2[2],param_2[3],pbVar11,param_2[5],0);
        param_1 = (undefined1 *)0x0;
        param_2 = pbVar11;
        goto LAB_08005106;
      }
      bVar12 = false;
      if (param_1 == (undefined1 *)0xb3) {
        FUN_0800bf44();
        param_1 = (undefined1 *)0x0;
        goto LAB_08005106;
      }
    }
    if (bVar12) {
      DAT_20001f6b = *param_2;
      DAT_20001f6a = param_2[1];
      DAT_20001713 = 1;
      param_1 = (undefined1 *)0x0;
      goto LAB_08005106;
    }
override_jmp_080050da_case_5:
  }
  else {
                    /* WARNING: Switch is manually overridden */
    pbVar11 = param_1 + 0x8005026;
    param_1 = param_1 + -0xb8;
    switch((uint)*pbVar11 * 2) {
    case 0x50:
      *param_3 = DAT_20001f30;
      param_1 = (undefined1 *)0x1;
      break;
    case 0x62:
      DAT_20001f32 = *param_2;
      DAT_20001f33 = param_2[1];
      DAT_20001f34 = param_2[2];
      DAT_20001f35 = param_2[3];
      DAT_20001f36 = param_2[4];
      DAT_20001f37 = param_2[5];
      DAT_20001713 = 1;
      param_1 = (undefined1 *)0x0;
      break;
    case 0x88:
      param_2 = (byte *)(uint)DAT_20001f37;
      *param_3 = DAT_20001f32;
      param_3[1] = bVar2;
      param_3[2] = bVar3;
      param_3[3] = bVar4;
      param_3[4] = bVar5;
      param_3[5] = bVar6;
      param_1 = (undefined1 *)0x6;
      break;
    case 0xb4:
      DAT_20001f38 = *param_2;
      DAT_20001f39 = param_2[1];
      DAT_20001f3a = param_2[2];
      DAT_20001f3b = param_2[3];
      DAT_20001f3c = param_2[4];
      DAT_20001f3d = param_2[5];
      DAT_20001713 = 1;
      param_1 = (undefined1 *)0x0;
      break;
    case 0xe0:
      goto override_jmp_080050da_case_5;
    case 0xe6:
      param_2 = (byte *)(uint)DAT_20001f37;
      *param_3 = DAT_20001f32;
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
        DAT_20001f3f = param_2[1];
        DAT_20001f3e = param_2[2];
        DAT_20001f40 = param_2[3];
        DAT_20001f41 = param_2[4];
        DAT_20001f42 = param_2[5];
        *param_3 = 1;
        param_3[1] = DAT_20001f3f;
        param_3[2] = DAT_20001f3e;
        param_3[3] = DAT_20001f40;
        param_3[4] = DAT_20001f41;
        param_3[5] = DAT_20001f42;
        FUN_080033c4(DAT_20001f42,&DAT_2000209c);
        uVar10 = (uint)DAT_20001f41;
        iVar8 = FUN_080033a2(&DAT_2000209c);
        FUN_080033c4(iVar8 + uVar10 * 0x3c,&DAT_2000209c);
        uVar10 = (uint)DAT_20001f40;
        iVar8 = FUN_080033a2(&DAT_2000209c);
        FUN_080033c4(iVar8 + uVar10 * 0xe10,&DAT_2000209c);
        uVar1 = CONCAT11(DAT_20001f3f,DAT_20001f3e);
        iVar8 = FUN_080033a2(&DAT_2000209c);
        FUN_080033c4(iVar8 + (uint)uVar1 * 0x15180,&DAT_2000209c);
        DAT_20001714 = 1;
        param_1 = (undefined1 *)0x6;
      }
      break;
    case 0x1f8:
      pbVar11 = param_2;
      uVar9 = FUN_080033a2(&DAT_2000209c);
      FUN_0800343a(uVar9,0x3c);
      DAT_20001f42 = extraout_r1;
      uVar9 = FUN_0800343a(uVar9,0x3c);
      FUN_0800343a(uVar9,0x3c);
      DAT_20001f41 = extraout_r1_00;
      uVar9 = FUN_0800343a(uVar9,0x3c);
      FUN_0800343a(uVar9,0x18);
      DAT_20001f40 = extraout_r1_01;
      uVar10 = FUN_0800343a(uVar9,0x18);
      DAT_20001f3e = (byte)(uVar10 & 0xffff);
      DAT_20001f3f = (byte)((uVar10 & 0xffff) >> 8);
      param_3[1] = DAT_20001f3f;
      param_3[2] = DAT_20001f3e;
      param_3[3] = DAT_20001f40;
      param_3[4] = DAT_20001f41;
      param_3[5] = DAT_20001f42;
      param_3[6] = (byte)((ushort)_DAT_200016c3 >> 8);
      param_3[7] = DAT_200016c3;
      param_3[8] = (byte)((ushort)_DAT_200016c1 >> 8);
      param_3[9] = DAT_200016c1;
      if (_DAT_200016fd < 0x961) {
        cVar7 = FUN_0800344e(_DAT_200016fd,10);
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
LAB_08005106:
  return CONCAT44(param_2,param_1);
}



/* ==== 080054c4 FUN_080054c4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_080054c4(int param_1,byte *param_2,byte *param_3)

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
  undefined2 uVar45;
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
  
  bVar90 = DAT_20001f05;
  bVar89 = DAT_20001f04;
  bVar88 = DAT_20001f00;
  bVar87 = DAT_20001eff;
  bVar86 = DAT_20001efe;
  bVar85 = DAT_20001efc;
  bVar84 = DAT_20001efb;
  bVar83 = DAT_20001efa;
  bVar82 = DAT_20001ef8;
  bVar81 = DAT_20001ef6;
  bVar80 = DAT_20001ef5;
  bVar79 = DAT_20001ef4;
  bVar78 = DAT_20001ef3;
  bVar77 = DAT_20001ef2;
  bVar76 = DAT_20001ef1;
  bVar75 = DAT_20001ef0;
  bVar74 = DAT_20001eec;
  bVar73 = DAT_20001eeb;
  bVar72 = DAT_20001eea;
  bVar71 = DAT_20001ee9;
  bVar70 = DAT_20001ee8;
  bVar69 = DAT_20001ee7;
  bVar68 = DAT_20001ee6;
  bVar67 = DAT_20001ee2;
  bVar66 = DAT_20001ee1;
  bVar65 = DAT_20001ee0;
  bVar64 = DAT_20001edf;
  bVar63 = DAT_20001ede;
  bVar62 = DAT_20001edd;
  bVar61 = DAT_20001edc;
  bVar60 = DAT_20001ed8;
  bVar59 = DAT_20001ed7;
  bVar58 = DAT_20001ed6;
  bVar57 = DAT_20001ed5;
  bVar56 = DAT_20001ed4;
  bVar55 = DAT_20001ed3;
  bVar54 = DAT_20001ed2;
  bVar53 = DAT_20001ece;
  bVar52 = DAT_20001ecd;
  bVar51 = DAT_20001ecc;
  bVar50 = DAT_20001ecb;
  bVar49 = DAT_20001eca;
  bVar48 = DAT_20001ec6;
  bVar47 = DAT_20001ec5;
  bVar46 = DAT_20001ec4;
  uVar45 = _DAT_20001ec2;
  bVar44 = DAT_20001ebf;
  bVar43 = DAT_20001ebe;
  bVar42 = DAT_20001ebd;
  bVar41 = DAT_20001ebc;
  bVar40 = DAT_20001ebb;
  bVar39 = DAT_20001eba;
  bVar38 = DAT_20001eb9;
  bVar37 = DAT_20001eb8;
  bVar36 = DAT_20001eb7;
  bVar35 = DAT_20001eb6;
  bVar34 = DAT_20001eb5;
  bVar33 = DAT_20001eb4;
  bVar32 = DAT_20001eb1;
  bVar31 = DAT_20001eb0;
  bVar30 = DAT_20001eaf;
  bVar29 = DAT_20001eae;
  bVar28 = DAT_20001ead;
  bVar27 = DAT_20001eac;
  bVar26 = DAT_20001eab;
  bVar25 = DAT_20001eaa;
  bVar24 = DAT_20001ea9;
  bVar23 = DAT_20001ea8;
  bVar22 = DAT_20001ea7;
  bVar21 = DAT_20001ea6;
  bVar20 = DAT_20001ea3;
  bVar19 = DAT_20001ea2;
  bVar18 = DAT_20001ea1;
  bVar17 = DAT_20001ea0;
  bVar16 = DAT_20001e9f;
  bVar15 = DAT_20001e9e;
  bVar14 = DAT_20001e9a;
  bVar13 = DAT_20001e98;
  bVar12 = DAT_20001e95;
  bVar11 = DAT_20001e94;
  bVar10 = DAT_20001e93;
  bVar9 = DAT_20001e92;
  bVar8 = DAT_20001e91;
  bVar7 = DAT_20001e90;
  bVar6 = DAT_20001e8f;
  bVar5 = DAT_20001e8e;
  bVar4 = DAT_20001e8d;
  bVar3 = DAT_20001e8c;
  bVar2 = DAT_20001e8b;
  bVar1 = DAT_20001e8a;
  if (param_1 == 0xd8) {
    DAT_20001ec8 = *param_2;
    DAT_20001eca = param_2[2];
    DAT_20001ecb = param_2[1];
    DAT_20001ecc = param_2[4];
    DAT_20001ecd = param_2[3];
    DAT_20001ece = param_2[5];
    DAT_20001713 = 1;
    FUN_080095dc(DAT_20001e98,(uint)DAT_20001e9a * 0x19,(DAT_20001ecc & 0x7f) << 1,(uint)DAT_20001ece * 100);
    return (undefined *)0x0;
  }
  if (param_1 < 0xd9) {
    if (param_1 == 0xd0) {
      DAT_20001713 = 1;
      DAT_20001eee = *param_2;
      DAT_20001ef0 = param_2[2];
      DAT_20001ef1 = param_2[1];
      DAT_20001ef2 = param_2[4];
      DAT_20001ef3 = param_2[3];
      DAT_20001ef4 = param_2[6];
      DAT_20001ef5 = param_2[5];
      DAT_20001ef6 = param_2[7];
      return (undefined *)0x0;
    }
    if (param_1 < 0xd1) {
      if (param_1 == 0xae) {
        DAT_20001713 = 1;
        DAT_20001efc = param_2[1];
        DAT_20001efd = *param_2;
        DAT_20001efe = param_2[3];
        DAT_20001eff = param_2[2];
        DAT_20001f00 = param_2[4];
        return (undefined *)0x0;
      }
      if (param_1 < 0xaf) {
        if (param_1 == 0xa0) {
          bVar1 = DAT_20001f02;
          *param_3 = DAT_20001f03;
          param_3[1] = bVar1;
          param_3[2] = bVar90;
          param_3[3] = bVar89;
          return &Reset;
        }
        if (param_1 == 0xa4) {
          FUN_0800cd28();
          FUN_080095dc(DAT_20001e98,(uint)DAT_20001e9a * 0x19,(DAT_20001ecc & 0x7f) << 1,(uint)DAT_20001ece * 100);
          FUN_08009808(CONCAT11(DAT_20001f7f,DAT_20001f7e),(uint)DAT_20001e96 * 0x19);
          FUN_080099a4((uint)CONCAT11(DAT_20001ef9,DAT_20001ef8) * 10,(uint)CONCAT11(DAT_20001efb,DAT_20001efa) * 10);
          DAT_20001713 = 1;
          FUN_0800d404();
          FUN_0800e3cc(0x1441c);
          DAT_20001714 = 1;
          return &DAT_2000170c;
        }
        bVar91 = param_1 == 0xa8;
      }
      else {
        if (param_1 == 0xaf) {
          *param_3 = DAT_20001efd;
          param_3[1] = bVar85;
          param_3[2] = bVar87;
          param_3[3] = bVar86;
          param_3[4] = bVar88;
          return (undefined *)0x5;
        }
        if (param_1 == 0xb5) {
          DAT_20001ef8 = param_2[1];
          DAT_20001ef9 = *param_2;
          DAT_20001efa = param_2[3];
          DAT_20001efb = param_2[2];
          FUN_080099a4((uint)CONCAT11(DAT_20001ef9,DAT_20001ef8) * 10,(uint)CONCAT11(DAT_20001efb,DAT_20001efa) * 10);
          DAT_20001713 = 1;
          return (undefined *)0x0;
        }
        bVar91 = false;
        if (param_1 == 0xb6) {
          *param_3 = DAT_20001ef9;
          param_3[1] = bVar82;
          param_3[2] = bVar84;
          param_3[3] = bVar83;
          return &Reset;
        }
      }
      if (bVar91) {
        _DAT_20001f02 = CONCAT11(*param_2,param_2[1]);
        if (0xed8 < _DAT_20001f02) {
          _DAT_20001f02 = 0xed8;
        }
        DAT_20001713 = 1;
        DAT_20001f04 = param_2[3];
        DAT_20001f05 = param_2[2];
        return (undefined *)0x0;
      }
    }
    else {
      switch(param_1) {
      case 0xd1:
        *param_3 = DAT_20001eee;
        param_3[1] = bVar76;
        param_3[2] = bVar75;
        param_3[3] = bVar78;
        param_3[4] = bVar77;
        param_3[5] = bVar80;
        param_3[6] = bVar79;
        param_3[7] = bVar81;
        return (undefined *)0x8;
      case 0xd2:
        DAT_20001713 = 1;
        DAT_20001ee4 = *param_2;
        DAT_20001ee6 = param_2[2];
        DAT_20001ee7 = param_2[1];
        DAT_20001ee8 = param_2[4];
        DAT_20001ee9 = param_2[3];
        DAT_20001eea = param_2[6];
        DAT_20001eeb = param_2[5];
        DAT_20001eec = param_2[7];
        return (undefined *)0x0;
      case 0xd3:
        *param_3 = DAT_20001ee4;
        param_3[1] = bVar69;
        param_3[2] = bVar68;
        param_3[3] = bVar71;
        param_3[4] = bVar70;
        param_3[5] = bVar73;
        param_3[6] = bVar72;
        param_3[7] = bVar74;
        return (undefined *)0x8;
      case 0xd4:
        DAT_20001713 = 1;
        DAT_20001eda = *param_2;
        DAT_20001edc = param_2[2];
        DAT_20001edd = param_2[1];
        DAT_20001ede = param_2[4];
        DAT_20001edf = param_2[3];
        DAT_20001ee0 = param_2[6];
        DAT_20001ee1 = param_2[5];
        DAT_20001ee2 = param_2[7];
        return (undefined *)0x0;
      case 0xd5:
        *param_3 = DAT_20001eda;
        param_3[1] = bVar62;
        param_3[2] = bVar61;
        param_3[3] = bVar64;
        param_3[4] = bVar63;
        param_3[5] = bVar66;
        param_3[6] = bVar65;
        param_3[7] = bVar67;
        return (undefined *)0x8;
      case 0xd6:
        DAT_20001713 = 1;
        DAT_20001ed0 = *param_2;
        DAT_20001ed2 = param_2[2];
        DAT_20001ed3 = param_2[1];
        DAT_20001ed4 = param_2[4];
        DAT_20001ed5 = param_2[3];
        DAT_20001ed6 = param_2[6];
        DAT_20001ed7 = param_2[5];
        DAT_20001ed8 = param_2[7];
        return (undefined *)0x0;
      case 0xd7:
        *param_3 = DAT_20001ed0;
        param_3[1] = bVar55;
        param_3[2] = bVar54;
        param_3[3] = bVar57;
        param_3[4] = bVar56;
        param_3[5] = bVar59;
        param_3[6] = bVar58;
        param_3[7] = bVar60;
        return (undefined *)0x8;
      }
    }
  }
  else {
                    /* WARNING: Switch is manually overridden */
    switch((uint)*(byte *)(param_1 + 0x8005449) * 2) {
    case 0x12:
      DAT_20001713 = 1;
      DAT_20001e88 = *param_2;
      DAT_20001e8a = param_2[2];
      DAT_20001e8b = param_2[1];
      DAT_20001e8c = param_2[4];
      DAT_20001e8d = param_2[3];
      DAT_20001e8e = param_2[6];
      DAT_20001e8f = param_2[5];
      DAT_20001e90 = param_2[8];
      DAT_20001e91 = param_2[7];
      DAT_20001e92 = param_2[10];
      DAT_20001e93 = param_2[9];
      DAT_20001e94 = param_2[0xc];
      DAT_20001e95 = param_2[0xb];
      return (undefined *)0x0;
    case 0x84:
      *param_3 = DAT_20001e88;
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
      return (undefined *)0xd;
    case 0x118:
      DAT_20001e96 = *param_2;
      DAT_20001713 = 1;
      FUN_08009808(CONCAT11(DAT_20001f7f,DAT_20001f7e),(uint)DAT_20001e96 * 0x19);
      return (undefined *)0x0;
    case 0x144:
      *param_3 = DAT_20001e96;
      return (undefined *)0x1;
    case 0x14e:
      DAT_20001e98 = param_2[1];
      DAT_20001e99 = *param_2;
      DAT_20001e9a = param_2[2];
      DAT_20001713 = 1;
      FUN_080095dc(DAT_20001e98,(uint)DAT_20001e9a * 0x19,(DAT_20001ecc & 0x7f) << 1,(uint)DAT_20001ece * 100);
      return (undefined *)0x0;
    case 0x1a6:
      *param_3 = DAT_20001e99;
      param_3[1] = bVar13;
      param_3[2] = bVar14;
      return (undefined *)0x3;
    case 0x1c2:
      DAT_20001713 = 1;
      DAT_20001e9c = *param_2;
      DAT_20001e9e = param_2[2];
      DAT_20001e9f = param_2[1];
      DAT_20001ea0 = param_2[4];
      DAT_20001ea1 = param_2[3];
      DAT_20001ea2 = param_2[6];
      DAT_20001ea3 = param_2[5];
      return (undefined *)0x0;
    case 0x1ee:
      *param_3 = DAT_20001e9c;
      param_3[1] = bVar16;
      param_3[2] = bVar15;
      param_3[3] = bVar18;
      param_3[4] = bVar17;
      param_3[5] = bVar20;
      param_3[6] = bVar19;
      return (undefined *)0x7;
    case 0x1f0:
      *param_3 = DAT_20001ea4;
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
      return (undefined *)0xd;
    case 0x1f2:
      DAT_20001713 = 1;
      DAT_20001ea4 = *param_2;
      DAT_20001ea6 = param_2[2];
      DAT_20001ea7 = param_2[1];
      DAT_20001ea8 = param_2[4];
      DAT_20001ea9 = param_2[3];
      DAT_20001eaa = param_2[6];
      DAT_20001eab = param_2[5];
      DAT_20001eac = param_2[8];
      DAT_20001ead = param_2[7];
      DAT_20001eae = param_2[10];
      DAT_20001eaf = param_2[9];
      DAT_20001eb0 = param_2[0xc];
      DAT_20001eb1 = param_2[0xb];
      return (undefined *)0x0;
    case 500:
      *param_3 = DAT_20001eb2;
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
      return (undefined *)0xd;
    case 0x1f6:
      DAT_20001713 = 1;
      DAT_20001eb2 = *param_2;
      DAT_20001eb4 = param_2[2];
      DAT_20001eb5 = param_2[1];
      DAT_20001eb6 = param_2[4];
      DAT_20001eb7 = param_2[3];
      DAT_20001eb8 = param_2[6];
      DAT_20001eb9 = param_2[5];
      DAT_20001eba = param_2[8];
      DAT_20001ebb = param_2[7];
      DAT_20001ebc = param_2[10];
      DAT_20001ebd = param_2[9];
      DAT_20001ebe = param_2[0xc];
      DAT_20001ebf = param_2[0xb];
      return (undefined *)0x0;
    case 0x1f8:
      *param_3 = DAT_20001ec0;
      param_3[1] = (byte)((ushort)uVar45 >> 8);
      param_3[2] = (byte)uVar45;
      param_3[3] = bVar47;
      param_3[4] = bVar46;
      param_3[5] = bVar48;
      return (undefined *)0x6;
    case 0x1fa:
      _DAT_20001ec2 = CONCAT11(param_2[1],param_2[2]);
      DAT_20001713 = 1;
      DAT_20001ec0 = *param_2;
      DAT_20001ec4 = param_2[4];
      DAT_20001ec5 = param_2[3];
      DAT_20001ec6 = param_2[5];
      return (undefined *)0x0;
    case 0x1fc:
      *param_3 = DAT_20001ec8;
      param_3[1] = bVar50;
      param_3[2] = bVar49;
      param_3[3] = bVar52;
      param_3[4] = bVar51;
      param_3[5] = bVar53;
      return (undefined *)0x6;
    }
  }
  return (undefined *)0x0;
}



/* ==== 08005f60 FUN_08005f60 ==== */

void FUN_08005f60(int param_1,undefined4 param_2,int param_3,uint param_4)

{
  undefined4 uVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = (param_4 & 0xff) * 2;
  uVar1 = FUN_0800ca76(iVar3);
  DAT_2000172b = 0x7e;
  DAT_2000172c = 0x32;
  DAT_2000172d = 0x35;
  FUN_08006878(param_1 + 1U & 0xff,&DAT_2000172e);
  DAT_20001730 = 0x34;
  DAT_20001731 = 0x36;
  FUN_08006878(param_2,&DAT_20001732);
  FUN_08006838(uVar1,&DAT_20001734);
  for (uVar4 = 0; (int)uVar4 < (int)param_4; uVar4 = uVar4 + 1 & 0xffff) {
    FUN_08006878(*(undefined1 *)(param_3 + uVar4),&DAT_20001738 + uVar4 * 2);
  }
  uVar2 = 0;
  for (uVar4 = 0; uVar4 < iVar3 + 0xcU; uVar4 = uVar4 + 1 & 0xffff) {
    uVar2 = (byte)(&DAT_2000172c)[uVar4] + uVar2;
  }
  FUN_08006838(~uVar2 + 1,&DAT_20001738 + iVar3);
  (&DAT_2000173c)[iVar3] = 0xd;
  if (param_1 == 1) {
    func_0x0800470c(&DAT_2000172b,iVar3 + 0x12);
  }
  else {
    func_0x0800476c(&DAT_2000172b,iVar3 + 0x12);
  }
  return;
}



/* ==== 08006038 FUN_08006038 ==== */

void FUN_08006038(void)

{
  FUN_080082c8(1);
  return;
}



/* ==== 08006044 FUN_08006044 ==== */

void FUN_08006044(void)

{
  DAT_200002e4 = 2000;
  FUN_080082d8(1,60000);
  return;
}



/* ==== 08006060 FUN_08006060 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08006060(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  
  DAT_200003cc = FUN_08006524();
  iVar1 = FUN_0800344e(param_1 * DAT_200003cc,0xec4);
  DAT_20000304 = DAT_20000304 + iVar1;
  if (param_1 < -300) {
    iVar2 = FUN_0800344e(-param_1,10);
    iVar3 = FUN_0800343a(param_2,1000);
    iVar2 = FUN_0800343a(iVar3 * iVar2 * 9,0x26);
    DAT_20000300 = iVar2 + DAT_20000300;
  }
  else if ((param_1 < 300) && (360000 < DAT_20000300)) {
    iVar2 = FUN_080033a2(&DAT_200020a0);
    iVar3 = FUN_0800343a(DAT_20000300,0x168);
    FUN_080033c4(iVar2 + iVar3,&DAT_200020a0);
    DAT_20000300 = 0;
    DAT_20001714 = 1;
  }
  DAT_20000214 = DAT_20000214 + 1;
  DAT_2000020c = DAT_2000020c + param_1;
  DAT_20000210 = DAT_20000210 + param_2;
  if (0x1f < DAT_20000214) {
    DAT_20000214 = 0;
    DAT_2000020c = 0;
    DAT_20000210 = 0;
  }
  iVar2 = FUN_0800c6ec(param_2,param_1);
  iVar2 = FUN_0800344e(param_1 * iVar2,100);
  DAT_20000308 = param_2 - iVar2;
  if (param_1 < 0x3e9) {
    if (param_1 < -1000) {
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
    if (DAT_200002e4 < 0x65) {
      if (DAT_200002e4 < 0x1f) {
        if ((DAT_200002e4 < 0xf) && (DAT_20000214 == 0)) {
          DAT_200002e4 = DAT_200002e4 + 1;
        }
      }
      else {
        DAT_200002e4 = DAT_200002e4 + 10;
      }
    }
    else {
      DAT_200002e4 = DAT_200002e4 + -100;
    }
  }
  else if ((int)DAT_20000308 < 60000) {
    if (((iVar2 == 1) && (0 < DAT_200002e8)) || ((iVar2 == 2 && (DAT_200002e8 < 0)))) {
      if (DAT_200002e4 < 100) {
        DAT_200002e4 = DAT_200002e4 + 1;
      }
    }
    else if (DAT_200002e4 < 10) {
      DAT_200002e4 = DAT_200002e4 + 1;
    }
  }
  else if (DAT_200003c0 < DAT_20000308) {
    if (((iVar2 == 1) && ((int)DAT_200002f0 < DAT_200002e8)) || ((iVar2 == 2 && (DAT_200002e8 < (int)DAT_200002f0)))) {
      if (DAT_200002e4 < 100) {
        DAT_200002e4 = DAT_200002e4 + 1;
      }
    }
    else if (DAT_200002e4 < 10) {
      DAT_200002e4 = DAT_200002e4 + 1;
    }
  }
  else if (DAT_200002e4 < 0x65) {
    if (DAT_200002e4 < 0x15) {
      if (DAT_200002e4 < 6) {
        if (1 < DAT_200002e4) {
          DAT_200002e4 = DAT_200002e4 + -1;
        }
      }
      else {
        DAT_200002e4 = DAT_200002e4 + -5;
      }
    }
    else {
      DAT_200002e4 = 0x14;
    }
  }
  else {
    DAT_200002e4 = DAT_200002e4 + -100;
  }
  DAT_200002d8 = FUN_0800e458(DAT_200003c0);
  DAT_200002dc = FUN_0800e458(DAT_20000308);
  iVar2 = FUN_0800344e(DAT_200002e0,200);
  iVar6 = 2000 - DAT_200002e4;
  iVar3 = FUN_0800344e(DAT_200002dc,200);
  iVar2 = FUN_0800344e(iVar6 * iVar2 + DAT_200002e4 * iVar3,10);
  DAT_200002e0 = iVar2 + iVar1;
  uVar4 = FUN_0800344e(DAT_200002d8,100);
  iVar2 = FUN_0800344e(DAT_200002e0,100);
  DAT_200002d4 = FUN_0800344e(iVar2 * 1000,uVar4);
  DAT_200002f4 = FUN_0800344e(DAT_200002e0,0x4ce);
  DAT_200002f0 = (uint)_DAT_20001686;
  uVar4 = FUN_0800344e(DAT_200002d8,1000);
  iVar2 = FUN_0800344e(DAT_200002e0,100);
  iVar3 = FUN_0800344e(DAT_200002f0,10);
  DAT_200002e8 = FUN_0800344e(iVar3 * iVar2,uVar4);
  uVar4 = FUN_0800344e(DAT_200002d8,1000);
  iVar2 = FUN_0800344e(DAT_200002dc,100);
  iVar3 = FUN_0800344e(DAT_200002f0,10);
  DAT_200002ec = FUN_0800344e(iVar3 * iVar2,uVar4);
  uVar4 = FUN_0800344e(DAT_200002d8,1000);
  iVar2 = FUN_0800344e(DAT_200002f8,100);
  iVar3 = FUN_0800344e(DAT_200002f0,10);
  DAT_200002fc = FUN_0800344e(iVar3 * iVar2,uVar4);
  if ((int)DAT_200002f0 < DAT_200002e8) {
    DAT_20001683 = (undefined1)DAT_200002f0;
    DAT_20001684 = (undefined1)(DAT_200002f0 >> 8);
  }
  else if (DAT_200002e8 < 0) {
    DAT_20001683 = 0;
    DAT_20001684 = 0;
  }
  else {
    DAT_20001683 = (undefined1)DAT_200002e8;
    DAT_20001684 = (undefined1)((uint)DAT_200002e8 >> 8);
  }
  if (((int)((int)((uint)DAT_200016c7 << 0x18) >> 0x10 | (uint)DAT_200016c6) < 1) && (10 < DAT_20001a88)) {
    DAT_200002f8 = DAT_200002f8 + iVar1;
    iVar1 = FUN_0800344e(DAT_200002d8 * 9,10);
    if (iVar1 < DAT_200002f8) {
      DAT_200002f8 = 0;
      uVar5 = FUN_080033a2(&DAT_20002098);
      if (uVar5 < 0x60000) {
        iVar1 = FUN_080033a2(&DAT_20002098);
        FUN_080033c4(iVar1 + 1,&DAT_20002098);
      }
      uVar4 = FUN_080033a2(&DAT_20002098);
      _DAT_20001686 = FUN_0800e3e4(CONCAT11(DAT_2000168b,DAT_2000168a),uVar4);
      DAT_20001714 = 1;
    }
  }
  return;
}



/* ==== 08006524 FUN_08006524 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08006524(void)

{
  short sVar1;
  
  sVar1 = -_DAT_40042180 - DAT_200003d0;
  DAT_200003d0 = -_DAT_40042180;
  return (int)sVar1;
}



/* ==== 08006544 FUN_08006544 ==== */

void FUN_08006544(void)

{
  FUN_08007c44(1,6,4);
  FUN_08007c44(2,0,4);
  FUN_08007c44(2,1,4);
  FUN_08007c44(2,2,1);
  return;
}



/* ==== 08006570 FUN_08006570 ==== */

void FUN_08006570(undefined1 *param_1,undefined1 *param_2,uint param_3)

{
  while (param_3 != 0) {
    *param_2 = *param_1;
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
    param_3 = param_3 - 1 & 0xff;
  }
  return;
}



/* ==== 0800658a FUN_0800658a ==== */

bool FUN_0800658a(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = FUN_08010036(param_1,param_3,param_2);
  return iVar1 == 0;
}



/* ==== 080065a8 FUN_080065a8 ==== */

void FUN_080065a8(void)

{
  FUN_08007c18(3,0xb);
  FUN_08007c18(3,10);
  FUN_080065d8();
  FUN_08007e14(3,0xb);
  FUN_080065d8();
  FUN_08007c18(3,0xb);
  FUN_080065d8();
  return;
}



/* ==== 080065d8 FUN_080065d8 ==== */

void FUN_080065d8(void)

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



/* ==== 080065f0 FUN_080065f0 ==== */

void FUN_080065f0(void)

{
  FUN_08007c18(3,0xb);
  FUN_08007e14(3,10);
  FUN_080065d8();
  FUN_08007e14(3,0xb);
  FUN_080065d8();
  FUN_08007c18(3,0xb);
  FUN_080065d8();
  return;
}



/* ==== 08006620 FUN_08006620 ==== */

uint FUN_08006620(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_08007e14(3,10);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007c18(3,0xb);
    FUN_080065d8();
    FUN_08007e14(3,0xb);
    FUN_080065d8();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_08007c2c(3,10);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08007c18(3,0xb);
  return unaff_r4;
}



/* ==== 0800666e FUN_0800666e ==== */

void FUN_0800666e(uint param_1)

{
  byte bVar1;
  
  FUN_08007c18(3,0xb);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007c18(3,10);
    }
    else {
      FUN_08007e14(3,10);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_080065d8();
    FUN_08007e14(3,0xb);
    FUN_080065d8();
    FUN_08007c18(3,0xb);
    FUN_080065d8();
  }
  FUN_08007c18(3,0xb);
  return;
}



/* ==== 080066cc FUN_080066cc ==== */

undefined4 FUN_080066cc(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_08007e14(3,10);
  FUN_08007e14(3,0xb);
  FUN_080065d8();
  iVar1 = FUN_08007c2c(3,10);
  uVar2 = 0;
  if (iVar1 != 0) {
    FUN_08007c18(3,10);
    FUN_080065d8();
    iVar1 = FUN_08007c2c(3,10);
    if (iVar1 == 0) {
      FUN_08007c18(3,10);
      FUN_080065d8();
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* ==== 0800671c FUN_0800671c ==== */

void FUN_0800671c(void)

{
  FUN_08007c18(3,0xb);
  FUN_08007c18(3,10);
  FUN_080065d8();
  FUN_08007e14(3,0xb);
  FUN_080065d8();
  FUN_08007e14(3,10);
  FUN_080065d8();
  return;
}



/* ==== 0800674c FUN_0800674c ==== */

undefined4 FUN_0800674c(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_08007e14(3,10);
  FUN_080065d8();
  FUN_08007e14(3,0xb);
  FUN_080065d8();
  do {
    iVar1 = FUN_08007c2c(3,10);
    if (iVar1 == 0) {
      FUN_08007c18(3,0xb);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_0800671c();
  return 0;
}



/* ==== 08006790 FUN_08006790 ==== */

void FUN_08006790(int param_1)

{
  if (param_1 == 0) {
    FUN_08007766(1);
  }
  else if (param_1 == 1) {
    FUN_08007304(1,2);
    FUN_080076c0(1);
  }
  return;
}



/* ==== 080067ba FUN_080067ba ==== */

void FUN_080067ba(int param_1)

{
  if (param_1 == 0) {
    FUN_08007766(0x40);
  }
  else if (param_1 == 1) {
    FUN_08007304(0x40,1);
    FUN_080076c0(0x40);
  }
  return;
}



/* ==== 080067e4 FUN_080067e4 ==== */

void FUN_080067e4(int param_1)

{
  if (param_1 == 0) {
    FUN_08007766(2);
  }
  else if (param_1 == 1) {
    FUN_08007304(2,1);
    FUN_080076c0(2);
  }
  return;
}



/* ==== 0800680e FUN_0800680e ==== */

void FUN_0800680e(int param_1)

{
  if (param_1 == 0) {
    FUN_08007766(4);
  }
  else if (param_1 == 1) {
    FUN_08007304(4,1);
    FUN_080076c0(4);
  }
  return;
}



/* ==== 08006838 FUN_08006838 ==== */

void FUN_08006838(uint param_1,int param_2)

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



/* ==== 08006878 FUN_08006878 ==== */

void FUN_08006878(uint param_1,char *param_2)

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



/* ==== 080068ba FUN_080068ba ==== */

undefined4 FUN_080068ba(uint param_1,int param_2,int param_3,int param_4)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_080066cc();
  if (iVar2 == 0) {
    FUN_0800671c();
    uVar3 = 0;
  }
  else {
    FUN_0800666e(0xa0);
    iVar2 = FUN_0800674c();
    if (iVar2 == 0) {
      FUN_0800671c();
      uVar3 = 0;
    }
    else {
      if (param_2 == 1) {
        FUN_0800666e(param_1 & 0xff);
        iVar2 = FUN_0800674c();
        if (iVar2 == 0) {
          FUN_0800671c();
          return 0;
        }
      }
      else {
        FUN_0800666e((int)param_1 >> 8);
        iVar2 = FUN_0800674c();
        if (iVar2 == 0) {
          FUN_0800671c();
          return 0;
        }
        FUN_0800666e(param_1 & 0xff);
        iVar2 = FUN_0800674c();
        if (iVar2 == 0) {
          FUN_0800671c();
          return 0;
        }
      }
      iVar2 = FUN_080066cc();
      if (iVar2 == 0) {
        FUN_0800671c();
        uVar3 = 0;
      }
      else {
        FUN_0800666e(0xa1);
        iVar2 = FUN_0800674c();
        if (iVar2 == 0) {
          FUN_0800671c();
          uVar3 = 0;
        }
        else {
          for (uVar4 = 0; (int)uVar4 < param_4; uVar4 = uVar4 + 1 & 0xff) {
            uVar1 = FUN_08006620();
            *(undefined1 *)(param_3 + uVar4) = uVar1;
            if ((int)(uVar4 + 1) < param_4) {
              FUN_080065a8();
            }
            else {
              FUN_080065f0();
            }
          }
          FUN_0800671c();
          uVar3 = 1;
        }
      }
    }
  }
  return uVar3;
}



/* ==== 08006984 FUN_08006984 ==== */

undefined4 FUN_08006984(uint param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = FUN_080066cc();
  if (iVar1 == 0) {
    FUN_0800671c();
    uVar2 = 0;
  }
  else {
    FUN_0800666e(0xa0);
    iVar1 = FUN_0800674c();
    if (iVar1 == 0) {
      FUN_0800671c();
      uVar2 = 0;
    }
    else {
      if (param_2 == 1) {
        FUN_0800666e(param_1 & 0xff);
        iVar1 = FUN_0800674c();
        if (iVar1 == 0) {
          FUN_0800671c();
          return 0;
        }
      }
      else {
        FUN_0800666e((int)param_1 >> 8);
        iVar1 = FUN_0800674c();
        if (iVar1 == 0) {
          FUN_0800671c();
          return 0;
        }
        FUN_0800666e(param_1 & 0xff);
        iVar1 = FUN_0800674c();
        if (iVar1 == 0) {
          FUN_0800671c();
          return 0;
        }
      }
      for (uVar3 = 0; (int)uVar3 < param_4; uVar3 = uVar3 + 1 & 0xff) {
        FUN_0800666e(*(undefined1 *)(param_3 + uVar3));
        iVar1 = FUN_0800674c();
        if (iVar1 == 0) {
          FUN_0800671c();
          return 0;
        }
      }
      FUN_0800671c();
      uVar2 = 1;
    }
  }
  return uVar2;
}



/* ==== 08006a28 FUN_08006a28 ==== */

void FUN_08006a28(uint param_1)

{
  if ((int)param_1 < 0x20) {
    DAT_200003e0 = DAT_200003e0 | 1 << (param_1 & 0xff);
    (&DAT_40006000)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if ((int)param_1 < 0x40) {
    DAT_200003e4 = DAT_200003e4 | 1 << (param_1 - 0x20 & 0xff);
    (&DAT_40006001)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006a90 FUN_08006a90 ==== */

void FUN_08006a90(uint param_1)

{
  if ((int)param_1 < 0x20) {
    DAT_200003e0 = DAT_200003e0 | 1 << (param_1 & 0xff);
    (&DAT_40006000)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if ((int)param_1 < 0x40) {
    DAT_200003e4 = DAT_200003e4 | 1 << (param_1 - 0x20 & 0xff);
    (&DAT_40006001)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006af8 FUN_08006af8 ==== */

void FUN_08006af8(uint param_1)

{
  if ((int)param_1 < 0x20) {
    DAT_200003e0 = DAT_200003e0 | 1 << (param_1 & 0xff);
    (&DAT_40006000)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if ((int)param_1 < 0x40) {
    DAT_200003e4 = DAT_200003e4 | 1 << (param_1 - 0x20 & 0xff);
    (&DAT_40006001)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006b60 FUN_08006b60 ==== */

void FUN_08006b60(uint param_1)

{
  if ((int)param_1 < 0x20) {
    DAT_200003e0 = DAT_200003e0 | 1 << (param_1 & 0xff);
    (&DAT_40006000)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if ((int)param_1 < 0x40) {
    DAT_200003e4 = DAT_200003e4 | 1 << (param_1 - 0x20 & 0xff);
    (&DAT_40006001)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006bc8 FUN_08006bc8 ==== */

void FUN_08006bc8(uint param_1)

{
  if ((int)param_1 < 0x20) {
    DAT_200003e0 = DAT_200003e0 | 1 << (param_1 & 0xff);
    (&DAT_40006000)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if ((int)param_1 < 0x40) {
    DAT_200003e4 = DAT_200003e4 | 1 << (param_1 - 0x20 & 0xff);
    (&DAT_40006001)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006c30 FUN_08006c30 ==== */

void FUN_08006c30(uint param_1)

{
  if ((int)param_1 < 0x20) {
    DAT_200003e0 = DAT_200003e0 | 1 << (param_1 & 0xff);
    (&DAT_40006000)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if ((int)param_1 < 0x40) {
    DAT_200003e4 = DAT_200003e4 | 1 << (param_1 - 0x20 & 0xff);
    (&DAT_40006001)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006c98 FUN_08006c98 ==== */

void FUN_08006c98(uint param_1)

{
  if ((int)param_1 < 0x20) {
    DAT_200003e0 = DAT_200003e0 | 1 << (param_1 & 0xff);
    (&DAT_40006000)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if ((int)param_1 < 0x40) {
    DAT_200003e4 = DAT_200003e4 | 1 << (param_1 - 0x20 & 0xff);
    (&DAT_40006001)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006d00 FUN_08006d00 ==== */

void FUN_08006d00(uint param_1)

{
  if ((int)param_1 < 0x20) {
    DAT_200003e0 = DAT_200003e0 | 1 << (param_1 & 0xff);
    (&DAT_40006000)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if ((int)param_1 < 0x40) {
    DAT_200003e4 = DAT_200003e4 | 1 << (param_1 - 0x20 & 0xff);
    (&DAT_40006001)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006d68 FUN_08006d68 ==== */

void FUN_08006d68(uint param_1)

{
  if ((int)param_1 < 0x20) {
    DAT_200003e0 = DAT_200003e0 | 1 << (param_1 & 0xff);
    (&DAT_40006000)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if ((int)param_1 < 0x40) {
    DAT_200003e4 = DAT_200003e4 | 1 << (param_1 - 0x20 & 0xff);
    (&DAT_40006001)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006dd0 FUN_08006dd0 ==== */

void FUN_08006dd0(uint param_1)

{
  if ((int)param_1 < 0x20) {
    DAT_200003e0 = DAT_200003e0 | 1 << (param_1 & 0xff);
    (&DAT_40006000)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if ((int)param_1 < 0x40) {
    DAT_200003e4 = DAT_200003e4 | 1 << (param_1 - 0x20 & 0xff);
    (&DAT_40006001)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006e38 FUN_08006e38 ==== */

void FUN_08006e38(uint param_1)

{
  if ((int)param_1 < 0x20) {
    DAT_200003e0 = DAT_200003e0 | 1 << (param_1 & 0xff);
    (&DAT_40006000)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if ((int)param_1 < 0x40) {
    DAT_200003e4 = DAT_200003e4 | 1 << (param_1 - 0x20 & 0xff);
    (&DAT_40006001)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006ea0 FUN_08006ea0 ==== */

void FUN_08006ea0(uint param_1)

{
  if ((int)param_1 < 0x20) {
    DAT_200003e0 = DAT_200003e0 | 1 << (param_1 & 0xff);
    (&DAT_40006000)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if ((int)param_1 < 0x40) {
    DAT_200003e4 = DAT_200003e4 | 1 << (param_1 - 0x20 & 0xff);
    (&DAT_40006001)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006f08 FUN_08006f08 ==== */

void FUN_08006f08(uint param_1)

{
  if ((int)param_1 < 0x20) {
    DAT_200003e0 = DAT_200003e0 | 1 << (param_1 & 0xff);
    (&DAT_40006000)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if ((int)param_1 < 0x40) {
    DAT_200003e4 = DAT_200003e4 | 1 << (param_1 - 0x20 & 0xff);
    (&DAT_40006001)[(param_1 + ((int)(((uint)((int)param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006f70 FUN_08006f70 ==== */

void FUN_08006f70(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08006fb0 FUN_08006fb0 ==== */

void FUN_08006fb0(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08006ff0 FUN_08006ff0 ==== */

void FUN_08006ff0(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08007030 FUN_08007030 ==== */

void FUN_08007030(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08007070 FUN_08007070 ==== */

void FUN_08007070(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 080070b0 FUN_080070b0 ==== */

void FUN_080070b0(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080070f0 FUN_080070f0 ==== */

void FUN_080070f0(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08007130 FUN_08007130 ==== */

void FUN_08007130(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08007170 FUN_08007170 ==== */

void FUN_08007170(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080071b0 FUN_080071b0 ==== */

undefined1 FUN_080071b0(int param_1)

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



/* ==== 080071f4 FUN_080071f4 ==== */

undefined1 FUN_080071f4(int param_1)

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



/* ==== 08007238 FUN_08007238 ==== */

undefined1 FUN_08007238(int param_1)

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



/* ==== 0800727c FUN_0800727c ==== */

undefined1 FUN_0800727c(int param_1)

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



/* ==== 080072c0 FUN_080072c0 ==== */

undefined1 FUN_080072c0(int param_1)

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



/* ==== 08007304 FUN_08007304 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007304(uint param_1,uint param_2)

{
  byte bVar1;
  
  if ((param_1 & 1) != 0) {
    DAT_400409e0 = 5;
    _DAT_40040014 = _DAT_40040014 | 0x20;
    _DAT_40040054 = _DAT_40040054 & 0xffdf;
    FUN_08006ff0(1);
    FUN_08006bc8(1);
    DAT_40045b39 = DAT_40045b39 & 0xfe | (byte)param_2 & 1;
    DAT_40045b38 = DAT_40045b38 & 0xfe | (byte)((param_2 & 2) >> 1);
  }
  if ((param_1 & 2) != 0) {
    DAT_400409e1 = 6;
    _DAT_40040014 = _DAT_40040014 | 0x400;
    _DAT_40040054 = _DAT_40040054 & 0xfbff;
    FUN_08006ff0(2);
    FUN_08006bc8(2);
    DAT_40045b39 = DAT_40045b39 & 0xfd | (byte)((param_2 & 1) << 1);
    DAT_40045b38 = DAT_40045b38 & 0xfd | (byte)param_2 & 2;
  }
  if ((param_1 & 4) != 0) {
    DAT_400409e2 = 3;
    _DAT_40040010 = _DAT_40040010 | 8;
    _DAT_40040050 = _DAT_40040050 & 0xfff7;
    FUN_08006ff0(3);
    FUN_08006bc8(3);
    DAT_40045b39 = DAT_40045b39 & 0xfb | (byte)((param_2 & 1) << 2);
    DAT_40045b38 = DAT_40045b38 & 0xfb | (byte)(((param_2 & 2) >> 1) << 2);
  }
  if ((param_1 & 8) != 0) {
    DAT_400409e3 = 0;
    _DAT_40040010 = _DAT_40040010 | 0x10;
    _DAT_40040050 = _DAT_40040050 & 0xffef;
    FUN_08006ff0(4);
    FUN_08006bc8(4);
    DAT_40045b39 = DAT_40045b39 & 0xf7 | (byte)((param_2 & 1) << 3);
    DAT_40045b38 = DAT_40045b38 & 0xf7 | (byte)(((param_2 & 2) >> 1) << 3);
  }
  if ((param_1 & 0x10) != 0) {
    DAT_400409e4 = 1;
    _DAT_40040016 = _DAT_40040016 | 2;
    _DAT_40040056 = _DAT_40040056 & 0xfffd;
    FUN_08006ff0(0x21);
    FUN_08006bc8(0x21);
    DAT_40045b39 = DAT_40045b39 & 0xef | (byte)((param_2 & 1) << 4);
    DAT_40045b38 = DAT_40045b38 & 0xef | (byte)(((param_2 & 2) >> 1) << 4);
  }
  if ((param_1 & 0x20) != 0) {
    DAT_400409e5 = 4;
    _DAT_40040016 = _DAT_40040016 | 0x100;
    _DAT_40040056 = _DAT_40040056 & 0xfeff;
    FUN_08006ff0(0x22);
    FUN_08006bc8(0x22);
    DAT_40045b39 = DAT_40045b39 & 0xdf | (byte)((param_2 & 1) << 5);
    DAT_40045b38 = DAT_40045b38 & 0xdf | (byte)(((param_2 & 2) >> 1) << 5);
  }
  if ((param_1 & 0x40) != 0) {
    DAT_400409e6 = 0;
    _DAT_40040012 = _DAT_40040012 | 1;
    _DAT_40040052 = _DAT_40040052 & 0xfffe;
    FUN_08006ff0(0x23);
    FUN_08006bc8(0x23);
    DAT_40045b39 = DAT_40045b39 & 0xbf | (byte)((param_2 & 1) << 6);
    DAT_40045b38 = DAT_40045b38 & 0xbf | (byte)(((param_2 & 2) >> 1) << 6);
  }
  if ((param_1 & 0x80) != 0) {
    DAT_400409e7 = 2;
    _DAT_40040012 = _DAT_40040012 | 0x20;
    _DAT_40040052 = _DAT_40040052 & 0xffdf;
    FUN_08006ff0(0x24);
    FUN_08006bc8(0x24);
    DAT_40045b39 = DAT_40045b39 & 0x7f | (byte)((param_2 & 1) << 7);
    DAT_40045b38 = DAT_40045b38 & 0x7f | (byte)(((param_2 & 2) >> 1) << 7);
  }
  for (bVar1 = 0; bVar1 < 2; bVar1 = bVar1 + 1) {
  }
  return;
}



/* ==== 080076c0 FUN_080076c0 ==== */

void FUN_080076c0(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_08006bc8(1);
    FUN_080070f0(1);
  }
  if ((param_1 & 2) != 0) {
    FUN_08006bc8(2);
    FUN_080070f0(2);
  }
  if ((param_1 & 4) != 0) {
    FUN_08006bc8(3);
    FUN_080070f0(3);
  }
  if ((param_1 & 8) != 0) {
    FUN_08006bc8(4);
    FUN_080070f0(4);
  }
  if ((param_1 & 0x10) != 0) {
    FUN_08006bc8(0x21);
    FUN_080070f0(0x21);
  }
  if ((param_1 & 0x20) != 0) {
    FUN_08006bc8(0x22);
    FUN_080070f0(0x22);
  }
  if ((param_1 & 0x40) != 0) {
    FUN_08006bc8(0x23);
    FUN_080070f0(0x23);
  }
  if ((param_1 & 0x80) != 0) {
    FUN_08006bc8(0x24);
    FUN_080070f0(0x24);
  }
  return;
}



/* ==== 08007766 FUN_08007766 ==== */

void FUN_08007766(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_08006ff0(1);
    FUN_08006bc8(1);
  }
  if ((param_1 & 2) != 0) {
    FUN_08006ff0(2);
    FUN_08006bc8(2);
  }
  if ((param_1 & 4) != 0) {
    FUN_08006ff0(3);
    FUN_08006bc8(3);
  }
  if ((param_1 & 8) != 0) {
    FUN_08006ff0(4);
    FUN_08006bc8(4);
  }
  if ((param_1 & 0x10) != 0) {
    FUN_08006ff0(0x21);
    FUN_08006bc8(0x21);
  }
  if ((param_1 & 0x20) != 0) {
    FUN_08006ff0(1);
    FUN_08006bc8(0x22);
  }
  if ((param_1 & 0x40) != 0) {
    FUN_08006ff0(0x23);
    FUN_08006bc8(0x23);
  }
  if ((param_1 & 0x80) != 0) {
    FUN_08006ff0(0x24);
    FUN_08006bc8(0x24);
  }
  return;
}



/* ==== 0800780c vec13_0800780c ==== */

void vec13_0800780c(void)

{
  FUN_08006dd0(0xd);
  return;
}



/* ==== 08007818 vec18_08007818 ==== */

void vec18_08007818(void)

{
  FUN_08006e38(0x12);
  if (DAT_2000069c == 0) {
    FUN_080082a8(1);
  }
  else {
    DAT_2000069c = DAT_2000069c + -1;
  }
  return;
}



/* ==== 08007840 vec19_08007840 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec19_08007840(void)

{
  FUN_08006e38(0x13);
  DAT_200006a0 = DAT_200006a0 + 1;
  if ((_DAT_40041da2 & 1) == 0) {
    DAT_20000690 = _DAT_40041f1a + 1;
  }
  else {
    DAT_20000690 = _DAT_40041f1a + 0x10001;
  }
  return;
}



/* ==== 0800788c vec20_0800788c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec20_0800788c(void)

{
  FUN_08006e38(0x14);
  DAT_200006a4 = DAT_200006a4 + 1;
  if ((_DAT_40041da4 & 1) == 0) {
    DAT_20000694 = _DAT_40041f64 + 1;
  }
  else {
    DAT_20000694 = _DAT_40041f64 + 0x10001;
  }
  return;
}



/* ==== 080078d8 vec21_080078d8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec21_080078d8(void)

{
  FUN_08006e38(0x15);
  DAT_200006a8 = DAT_200006a8 + 1;
  if ((_DAT_40041da6 & 1) == 0) {
    DAT_20000698 = _DAT_40041f66 + 1;
  }
  else {
    DAT_20000698 = _DAT_40041f66 + 0x10001;
  }
  return;
}



/* ==== 08007924 vec27_08007924 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec27_08007924(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080072c0(0x1b);
  cVar2 = FUN_080072c0(0x3b);
  if (cVar1 != '\0') {
    FUN_08006f08(0x1b);
    DAT_200006cc = DAT_200006cc + 1;
    if ((_DAT_400421a0 & 1) == 0) {
      DAT_200006ac = _DAT_40042318 + 1;
    }
    else {
      DAT_200006ac = _DAT_40042318 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_08006f08(0x3b);
    DAT_200006dc = DAT_200006dc + 1;
    if ((_DAT_400421a8 & 1) == 0) {
      DAT_200006bc = _DAT_40042368 + 1;
    }
    else {
      DAT_200006bc = _DAT_40042368 + 0x10001;
    }
  }
  return;
}



/* ==== 080079d4 vec28_080079d4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec28_080079d4(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080072c0(0x1b);
  cVar2 = FUN_080072c0(0x3b);
  if (cVar1 != '\0') {
    FUN_08006f08(0x1c);
    DAT_200006d0 = DAT_200006d0 + 1;
    if ((_DAT_400421a2 & 1) == 0) {
      DAT_200006b0 = _DAT_4004231a + 1;
    }
    else {
      DAT_200006b0 = _DAT_4004231a + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_08006f08(0x3c);
    DAT_200006e0 = DAT_200006e0 + 1;
    if ((_DAT_400421aa & 1) == 0) {
      DAT_200006c0 = _DAT_4004236a + 1;
    }
    else {
      DAT_200006c0 = _DAT_4004236a + 0x10001;
    }
  }
  return;
}



/* ==== 08007a84 vec29_08007a84 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec29_08007a84(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080072c0(0x1b);
  cVar2 = FUN_080072c0(0x3b);
  if (cVar1 != '\0') {
    FUN_08006f08(0x1d);
    DAT_200006d4 = DAT_200006d4 + 1;
    if ((_DAT_400421a4 & 1) == 0) {
      DAT_200006b4 = _DAT_40042364 + 1;
    }
    else {
      DAT_200006b4 = _DAT_40042364 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_08006f08(0x3d);
    DAT_200006e4 = DAT_200006e4 + 1;
    if ((_DAT_400421ac & 1) == 0) {
      DAT_200006c4 = _DAT_4004236c + 1;
    }
    else {
      DAT_200006c4 = _DAT_4004236c + 0x10001;
    }
  }
  return;
}



/* ==== 08007b30 vec30_08007b30 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec30_08007b30(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080072c0(0x1b);
  cVar2 = FUN_080072c0(0x3b);
  if (cVar1 != '\0') {
    FUN_08006f08(0x1e);
    DAT_200006d8 = DAT_200006d8 + 1;
    if ((_DAT_400421a6 & 1) == 0) {
      DAT_200006b8 = _DAT_40042366 + 1;
    }
    else {
      DAT_200006b8 = _DAT_40042366 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_08006f08(0x3e);
    DAT_200006e8 = DAT_200006e8 + 1;
    if ((_DAT_400421ae & 1) == 0) {
      DAT_200006c8 = _DAT_4004236e + 1;
    }
    else {
      DAT_200006c8 = _DAT_4004236e + 0x10001;
    }
  }
  return;
}



/* ==== 08007bdc FUN_08007bdc ==== */

undefined4 FUN_08007bdc(int param_1)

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



/* ==== 08007c18 FUN_08007c18 ==== */

void FUN_08007c18(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040070) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 08007c2c FUN_08007c2c ==== */

uint FUN_08007c2c(int param_1,uint param_2)

{
  return (uint)*(ushort *)(param_1 * 2 + 0x40040080) & 1 << (param_2 & 0xff) & 0xffffU;
}



/* ==== 08007c44 FUN_08007c44 ==== */

void FUN_08007c44(int param_1,uint param_2,undefined4 param_3)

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



/* ==== 08007e14 FUN_08007e14 ==== */

void FUN_08007e14(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040060) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 08007e28 FUN_08007e28 ==== */

void FUN_08007e28(int param_1,uint param_2)

{
  *(ushort *)(param_1 * 2 + 0x40040000) = *(ushort *)(param_1 * 2 + 0x40040000) ^ (ushort)(1 << (param_2 & 0xff));
  return;
}



/* ==== 08007e48 FUN_08007e48 ==== */

void FUN_08007e48(void)

{
  FUN_0800c084(DAT_20000434 + 2000,DAT_20000433,DAT_20000432,DAT_20000430,DAT_2000042f,DAT_2000042e);
  return;
}



/* ==== 08007e70 FUN_08007e70 ==== */

void FUN_08007e70(int param_1)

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



/* ==== 08007ef0 FUN_08007ef0 ==== */

void FUN_08007ef0(void)

{
  DAT_40044f5d = DAT_40044f5d & 0xf8;
  DAT_40044f5e = DAT_40044f5e & 0xf7;
  FUN_08006c98(0x17);
  FUN_080091f8(0x17);
  return;
}



/* ==== 08007f1c FUN_08007f1c ==== */

undefined4 FUN_08007f1c(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((param_1 < 1) || (6 < param_1)) {
    uVar1 = 0x81;
  }
  else {
    FUN_08007030(0x17);
    DAT_40044f5d = DAT_40044f5d & 0xf8 | (byte)param_1;
    DAT_40044f5e = DAT_40044f5e & 0xf7;
    FUN_08006c98(0x17);
    FUN_080091f8(0x17);
    FUN_08007130(0x17);
  }
  return uVar1;
}



/* ==== 08007f68 FUN_08007f68 ==== */

void FUN_08007f68(void)

{
  byte bVar1;
  
  FUN_08006c98(0x17);
  FUN_080091f8(0x17);
  FUN_08007130(0x17);
  bVar1 = DAT_40044f5e;
  DAT_40044f5d = DAT_40044f5d | 0x80;
  do {
  } while ((DAT_40044f5e & 2) == 0);
  DAT_40044f5e = DAT_40044f5e & 0xfe;
  do {
  } while ((bVar1 & 2) != 0);
  return;
}



/* ==== 08007fc4 FUN_08007fc4 ==== */

void FUN_08007fc4(void)

{
  DAT_40044f5d = 0;
  FUN_08007030(0x17);
  FUN_08006c98(0x17);
  FUN_080091f8(0x17);
  return;
}



/* ==== 08007fe4 FUN_08007fe4 ==== */

void FUN_08007fe4(void)

{
  FUN_08006570(0x850023c,&DAT_20001717,0x14);
  if ((((DAT_20001717 != 'K') || (DAT_20001718 != 'S')) || (DAT_20001719 != 'C')) &&
     (((FUN_08006570(0x850023c,&DAT_20001717,0x14), DAT_20001717 != 'K' || (DAT_20001718 != 'S')) || (DAT_20001719 != 'C')))) {
    FUN_080032e0(&DAT_20001717,"KSC02AV0222408***",0x14);
  }
  return;
}



/* ==== 08008058 FUN_08008058 ==== */

uint FUN_08008058(uint param_1,undefined4 param_2)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007c18(2,0);
    if ((param_1 & 0x80) == 0) {
      FUN_08007c18(2,1);
    }
    else {
      FUN_08007e14(2,1);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_0800e64a(param_2);
    FUN_08007e14(2,0);
    uVar3 = (uVar3 & 0x7f) * 2;
    iVar2 = FUN_08007c2c(2);
    if (iVar2 != 0) {
      uVar3 = uVar3 + 1;
    }
    FUN_0800e64a(param_2);
  }
  return uVar3;
}



/* ==== 080080c0 FUN_080080c0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080080c0(void)

{
  ushort uVar1;
  undefined2 uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  undefined4 in_r3;
  
  if ((DAT_200016f2 == '\x01') || (CONCAT11(DAT_200016f4,DAT_200016f3) == 0)) {
    if ((uint)((int)(uint)_DAT_2000168a >> 2) < (uint)_DAT_20001683) {
      iVar3 = FUN_0800344e((uint)_DAT_2000168a * 9,10,(uint)_DAT_2000168a * 8,DAT_2000168a,in_r3);
      if ((int)(uint)_DAT_20001683 < iVar3) {
        DAT_200016f3 = (undefined1)_DAT_20001683;
        DAT_200016f4 = (undefined1)(_DAT_20001683 >> 8);
        uVar4 = FUN_080033a2(&DAT_200016f9);
        FUN_080033c4(uVar4,&DAT_200016f5);
      }
    }
    DAT_200016fd = 0;
    DAT_200016fe = 0;
    DAT_200016f2 = '\0';
  }
  else {
    iVar3 = FUN_0800344e(_DAT_2000168a,1000,DAT_2000168b,DAT_2000168a,in_r3);
    if ((int)(iVar3 + (uint)_DAT_20001683) < (int)(uint)CONCAT11(DAT_200016f4,DAT_200016f3)) {
      uVar5 = FUN_080033a2(&DAT_200016f9);
      iVar3 = FUN_080033a2(&DAT_200016f5);
      if (iVar3 + 0xa8c0U < uVar5) {
        uVar1 = CONCAT11(DAT_200016f4,DAT_200016f3);
        uVar5 = (uint)_DAT_20001683;
        iVar3 = FUN_080033a2(&DAT_200016f9);
        iVar6 = FUN_080033a2(&DAT_200016f5);
        uVar4 = FUN_0800343a(iVar3 - iVar6,100);
        uVar2 = FUN_0800343a((uVar1 - uVar5) * 0x17a0,uVar4);
        DAT_200016fd = (undefined1)uVar2;
        DAT_200016fe = (undefined1)((ushort)uVar2 >> 8);
      }
    }
  }
  return;
}



/* ==== 08008214 vec-1_08008214 ==== */

void vec_1_08008214(void)

{
  FUN_0800d6e4();
  FUN_0800ddb4();
  FUN_0800d704();
  return;
}



/* ==== 08008224 FUN_08008224 ==== */

void FUN_08008224(void)

{
  DAT_200006f0 = FUN_080047c4();
  return;
}



/* ==== 08008234 FUN_08008234 ==== */

void FUN_08008234(void)

{
  DAT_200006f0 = FUN_080047c4();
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



/* ==== 080082a8 FUN_080082a8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080082a8(ushort param_1)

{
  _DAT_40041db4 = _DAT_40041db4 | param_1;
  return;
}



/* ==== 080082b8 FUN_080082b8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080082b8(ushort param_1)

{
  _DAT_400421b2 = _DAT_400421b2 | param_1;
  return;
}



/* ==== 080082c8 FUN_080082c8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080082c8(ushort param_1)

{
  _DAT_400421b4 = _DAT_400421b4 | param_1;
  return;
}



/* ==== 080082d8 FUN_080082d8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080082d8(int param_1,short param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 2;
  _DAT_400421b6 = 0xf0;
  FUN_080082c8(param_1);
  if (param_1 == 1) {
    FUN_08006ea0(0x1b);
    FUN_08009228(0x1b);
    _DAT_40042190 = 0x8000;
    _DAT_40042318 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffe;
  }
  else if (param_1 == 2) {
    FUN_08006ea0(0x1c);
    FUN_08009228(0x1c);
    _DAT_40042192 = 0x8000;
    _DAT_4004231a = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffd;
  }
  else if (param_1 == 4) {
    FUN_08006ea0(0x1d);
    FUN_08009228(0x1d);
    _DAT_40042194 = 0x8000;
    _DAT_40042364 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffb;
  }
  else if (param_1 == 8) {
    FUN_08006ea0(0x1e);
    FUN_08009228(0x1e);
    _DAT_40042196 = 0x8000;
    _DAT_40042366 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfff7;
  }
  FUN_080082b8(param_1);
  return;
}



/* ==== 080083cc FUN_080083cc ==== */

uint FUN_080083cc(int param_1,int param_2)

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



/* ==== 08008440 FUN_08008440 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08008440(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_18;
  
  local_18 = param_4;
  iVar1 = FUN_08008840(param_1,param_2,&local_18);
  if (iVar1 == 0) {
    _DAT_40041014 = 3;
    _DAT_40041016 = _DAT_40041016 & 0xfff0 | (ushort)(byte)local_18;
    _DAT_40041110 = (ushort)local_18._1_1_ << 9;
    _DAT_40041112 = (ushort)local_18._1_1_ << 9;
    _DAT_40041012 = _DAT_40041012 | 3;
  }
  return iVar1;
}



/* ==== 080084a4 FUN_080084a4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_080084a4(undefined4 param_1,undefined4 param_2)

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
  uVar2 = FUN_08008440(param_1,param_2);
  return uVar2;
}



/* ==== 080085c0 FUN_080085c0 ==== */

void FUN_080085c0(void)

{
  FUN_08006a28(7);
  FUN_08006a28(8);
  FUN_080091c8(7);
  FUN_080091c8(8);
  FUN_080070b0(7);
  FUN_080070b0(8);
  return;
}



/* ==== 080085e8 FUN_080085e8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080085e8(void)

{
  FUN_08006f70(7);
  FUN_08006f70(7);
  _DAT_40041014 = _DAT_40041014 | 3;
  _DAT_4004101a = _DAT_4004101a & 0xfffe;
  FUN_08006a28(7);
  FUN_08006a28(7);
  return;
}



/* ==== 08008624 FUN_08008624 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08008624(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_18;
  
  local_18 = param_4;
  iVar1 = FUN_08008840(param_1,param_2,&local_18);
  if (iVar1 == 0) {
    _DAT_40041214 = 3;
    _DAT_40041216 = (ushort)(byte)local_18;
    _DAT_40041310 = (ushort)local_18._1_1_ << 9;
    _DAT_40041312 = (ushort)local_18._1_1_ << 9;
    _DAT_40041212 = _DAT_40041212 | 3;
  }
  return iVar1;
}



/* ==== 08008674 FUN_08008674 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_08008674(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  undefined4 uVar2;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 8;
  _DAT_40041214 = _DAT_40041214 | 3;
  FUN_08007070(10);
  FUN_08007070(0xb);
  FUN_08007070(0xc);
  FUN_08006d68(10);
  FUN_08006d68(0xb);
  FUN_08006d68(0xc);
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
  uVar2 = FUN_08008624(param_1,param_2);
  FUN_080087b4();
  return uVar2;
}



/* ==== 080087b4 FUN_080087b4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080087b4(void)

{
  _DAT_40041218 = _DAT_40041218 | 1;
  _DAT_4004121a = _DAT_4004121a | 1;
  _DAT_40041212 = _DAT_40041212 | 3;
  FUN_08006d68(10);
  FUN_08006d68(0xb);
  FUN_08009210(10);
  FUN_08009210(0xb);
  FUN_08007170(10);
  FUN_08007170(0xb);
  return;
}



/* ==== 08008804 FUN_08008804 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008804(void)

{
  FUN_08007070(10);
  FUN_08007070(0xb);
  _DAT_40041214 = _DAT_40041214 | 3;
  _DAT_4004121a = _DAT_4004121a & 0xfffe;
  FUN_08006d68(10);
  FUN_08006d68(0xb);
  return;
}



/* ==== 08008840 FUN_08008840 ==== */

undefined4 FUN_08008840(undefined4 param_1,undefined4 param_2,undefined1 *param_3)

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
    uVar1 = FUN_0800343a(param_1,(&DAT_0801053e)[uVar4]);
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



/* ==== 080088b8 FUN_080088b8 ==== */

void FUN_080088b8(void)

{
  if (DAT_20000684 != 0) {
    if (DAT_2000052e < DAT_20000684) {
      DAT_2000052e = DAT_20000684;
    }
    if (DAT_20000684 + 4 < (uint)DAT_2000052e) {
      DAT_2000052a = DAT_2000052a + 1;
      FUN_08009030(&DAT_200028ee,DAT_20000684);
      DAT_2000052e = 0;
      DAT_20000684 = 0;
    }
    else {
      DAT_2000052e = DAT_2000052e + 1;
    }
  }
  return;
}



/* ==== 08008920 FUN_08008920 ==== */

void FUN_08008920(void)

{
  if (DAT_20000688 != 0) {
    if (DAT_20000520 < DAT_20000688) {
      DAT_20000520 = DAT_20000688;
    }
    if (DAT_20000688 + 4 < (uint)DAT_20000520) {
      DAT_20000524 = DAT_20000524 + 1;
      FUN_080090a0(&DAT_20002aee,DAT_20000688);
      DAT_20000520 = 0;
      DAT_20000688 = 0;
    }
    else {
      DAT_20000520 = DAT_20000520 + 1;
    }
  }
  return;
}



/* ==== 08008988 FUN_08008988 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008988(int param_1,char *param_2,int param_3)

{
  undefined1 uVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int extraout_r1;
  uint uVar5;
  bool bVar6;
  undefined1 auStack_a4 [64];
  char local_64 [64];
  ushort local_24 [2];
  int iStack_20;
  char *pcStack_1c;
  int local_18;
  
  iStack_20 = param_1;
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
  FUN_080083cc(param_2[1],param_2[2]);
  uVar1 = FUN_080083cc(param_2[3],param_2[4]);
  FUN_080083cc(param_2[5],param_2[6]);
  iVar3 = FUN_080083cc(param_2[7],param_2[8]);
  iVar4 = FUN_0800ade0(local_24,param_2);
  if (iVar4 == 0) {
    return;
  }
  DAT_20000204 = DAT_20000204 + '\x01';
  DAT_20000201 = (undefined1)iVar3;
  DAT_20000202 = (undefined1)param_1;
  DAT_2000170f = 200;
  DAT_20000203 = uVar1;
  for (uVar5 = 0; (int)uVar5 < (int)((uint)local_24[0] + ((int)(uint)local_24[0] >> 6) * -0x40); uVar5 = uVar5 + 1 & 0xffff) {
    cVar2 = FUN_080083cc(param_2[uVar5 * 2 + 0xd],param_2[uVar5 * 2 + 0xe]);
    local_64[uVar5] = cVar2;
  }
  if (iVar3 == 0xb9) goto LAB_08008fac;
  if (iVar3 < 0xba) {
    if (iVar3 == 0xa4) goto LAB_08008f60;
    if (iVar3 < 0xa5) {
      if (iVar3 == 0x99) {
        FUN_08005f60(param_1,0x99,auStack_a4,0);
        return;
      }
      if (iVar3 < 0x9a) {
        if (iVar3 == 0x3d) {
          FUN_0800b8e0();
          return;
        }
        if (iVar3 < 0x3e) {
          if (iVar3 == 0x31) goto LAB_08008ff4;
          if (iVar3 == 0x32) goto LAB_08008fac;
          if (iVar3 == 0x33) goto LAB_08008ff4;
          bVar6 = iVar3 == 0x35;
        }
        else {
          if (iVar3 == 0x42) {
            if ((DAT_200016ef == 0) || (iVar3 = FUN_0800bbc0(), iVar3 != 1)) {
              FUN_08004a24(param_1);
              return;
            }
            return;
          }
          if (iVar3 == 0x44) {
            if (DAT_200016ef != 0) {
              DAT_200016ef = DAT_200016ef - 1;
              FUN_0800344e(DAT_200016ef,10);
              if (extraout_r1 != 2) {
                iVar3 = FUN_0800bbc0();
                if (iVar3 != 0) {
                  if (DAT_200016ef < 0x14) {
                    DAT_200016ef = 200;
                    return;
                  }
                  return;
                }
                if (10 < DAT_200016ef) {
                  DAT_200016ef = 10;
                }
              }
            }
            if (local_64[1] == '\x01') {
              DAT_200016c6 = 0;
              DAT_200016c7 = 0;
            }
            else {
              DAT_200016c6 = 0xe8;
              DAT_200016c7 = 3;
            }
            FUN_08004c78(param_1);
            return;
          }
          if (iVar3 == 0x8c) goto LAB_08008ff4;
          bVar6 = false;
          if (iVar3 == 0x93) {
            return;
          }
        }
        if (!bVar6) {
          return;
        }
      }
      else {
                    /* WARNING: Switch is manually overridden */
        switch((uint)*(byte *)(iVar3 + 0x80089e2) * 2) {
        case 0xb2:
          goto LAB_080089a6;
        case 0x1bc:
          break;
        case 0x1be:
          goto LAB_08008f60;
        case 0x1c0:
          break;
        case 0x1c2:
          break;
        case 0x1c4:
          if (local_64[0] != '\0') {
            DAT_200016de = 0;
            DAT_200016df = 10;
            DAT_200016e0 = 0;
          }
          FUN_08005f60(param_1,0x9d,auStack_a4,0);
          return;
        case 0x1c6:
          if (local_64[0] != '\0') {
            DAT_200016de = 1;
            DAT_200016df = 10;
            DAT_200016e0 = 0;
          }
          FUN_08005f60(param_1,0x9c,auStack_a4,0);
          return;
        case 0x1c8:
          if (local_64[0] == '\0') {
            DAT_200016d8 = 0x78;
            DAT_200016d9 = 1;
            FUN_0800a164(1);
          }
          else {
            DAT_200016d9 = 0x78;
            DAT_200016d8 = 1;
            FUN_0800a164(0);
          }
          FUN_08005f60(param_1,0x9b,auStack_a4,0);
          return;
        case 0x1ca:
          if (local_64[0] == '\0') {
            DAT_200016d6 = 0x78;
            DAT_200016d7 = 1;
            FUN_0800a154(1);
          }
          else {
            DAT_200016d7 = 0x78;
            DAT_200016d6 = 1;
            FUN_0800a154(0);
          }
          FUN_08005f60(param_1,0x9a,auStack_a4,0);
          return;
        }
      }
      goto LAB_08008fac;
    }
                    /* WARNING: Switch is manually overridden */
    switch((uint)*(byte *)(iVar3 + 0x80089ea) * 2) {
    case 0x9e:
LAB_080089a6:
      return;
    case 0x1b8:
      goto LAB_08008fac;
    case 0x1ba:
      goto LAB_08008fac;
    case 0x1bc:
      goto LAB_08008f60;
    case 0x1be:
      goto LAB_08008f60;
    case 0x1c0:
      break;
    case 0x1c2:
      goto LAB_08008fac;
    case 0x1c4:
      goto LAB_08008fac;
    case 0x1c6:
      goto LAB_08008fac;
    case 0x1c8:
      goto LAB_08008f60;
    case 0x1ca:
      goto LAB_08008f60;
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
      goto LAB_08008f60;
    case 0x1d8:
      break;
    case 0x1da:
    }
LAB_08008ff4:
    iVar3 = FUN_08004dd0(iVar3,local_64,auStack_a4,local_24[0]);
    FUN_08005f60(param_1,0,auStack_a4,iVar3 + ((int)(((uint)(iVar3 >> 0x1f) >> 0x1a) + iVar3) >> 6) * -0x40 & 0xff);
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((uint)*(byte *)(iVar3 + 0x80089f6) * 2) {
  case 0x48:
    if ((((local_64[0] == 'U') && (local_64[1] == 'I')) && (local_64[2] == 'D')) && (local_64[3] == '?')) {
      FUN_08004c10(param_1);
    }
    else {
      FUN_08004c54(param_1);
    }
    if (param_1 == 0) {
      return;
    }
    DAT_200016f2 = 1;
    return;
  case 0x7e:
    goto LAB_080089a6;
  case 0x9a:
    for (uVar5 = 0; uVar5 < 0x14; uVar5 = uVar5 + 1 & 0xff) {
      auStack_a4[uVar5] = (&DAT_20001717)[uVar5];
    }
    FUN_08005f60(param_1,0xc2,auStack_a4,0x14);
    return;
  case 0x15c:
    for (uVar5 = 0; uVar5 < 0x14; uVar5 = uVar5 + 1 & 0xffff) {
      cVar2 = local_64[uVar5];
      (&DAT_20001f54)[uVar5] = cVar2;
      (&DAT_20001717)[uVar5] = cVar2;
    }
    if (DAT_20001717 != 'K') {
      return;
    }
    if (DAT_20001718 != 'S') {
      return;
    }
    if (DAT_20001719 != 'C') {
      return;
    }
    DAT_20001713 = 1;
    FUN_08005f60(param_1,0xc3,auStack_a4,0);
                    /* WARNING: Switch is manually overridden */
    switch((uint)*(byte *)(DAT_2000171d + 0x8008c99) * 2) {
    case 0x18:
      _DAT_2000168a = 2000;
      break;
    case 0x28:
      _DAT_2000168a = 0x9c4;
      break;
    case 0x38:
      _DAT_2000168a = 0xa28;
      break;
    case 0x48:
      _DAT_2000168a = 0xa8c;
      break;
    case 0x58:
      _DAT_2000168a = 0xb54;
      break;
    case 0x66:
      _DAT_2000168a = 3000;
      break;
    case 0x76:
      _DAT_2000168a = 0xbea;
      break;
    case 0x86:
      _DAT_2000168a = 0xc80;
      break;
    case 0x96:
      _DAT_2000168a = 0xdac;
      break;
    case 0xa4:
      _DAT_2000168a = 4000;
      break;
    case 0xb4:
      _DAT_2000168a = 0x1068;
      break;
    case 0xc2:
      _DAT_2000168a = 5000;
      break;
    case 0xd0:
      _DAT_2000168a = 5000;
    }
    _DAT_2000168a = (DAT_2000171f - 0x30) * _DAT_2000168a;
    return;
  case 0x1bc:
    if (local_64[0] == -0x20) {
      FUN_0800a2b8();
      FUN_0800f308();
      DAT_200016dc = 0;
      DAT_200016f2 = 1;
      FUN_08005f60(param_1,0xff,auStack_a4,0);
      return;
    }
    if (local_64[0] == 'P') {
      FUN_0800b8e0();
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
    goto LAB_08008ff4;
  case 0x1f0:
    goto LAB_08008ff4;
  case 0x1f2:
    goto LAB_08008fac;
  case 500:
    goto LAB_08008fac;
  case 0x1f6:
    goto LAB_08008ff4;
  case 0x1f8:
    goto LAB_08008fac;
  case 0x1fa:
    goto LAB_08008fac;
  case 0x1fc:
LAB_08008fac:
    iVar3 = FUN_0800509c(iVar3,local_64,auStack_a4,local_24[0]);
    FUN_08005f60(param_1,0,auStack_a4,iVar3 + ((int)(((uint)(iVar3 >> 0x1f) >> 0x1a) + iVar3) >> 6) * -0x40 & 0xff);
    return;
  }
LAB_08008f60:
  iVar3 = FUN_080054c4(iVar3,local_64,auStack_a4,local_24[0]);
  FUN_08005f60(param_1,0,auStack_a4,iVar3 + ((int)(((uint)(iVar3 >> 0x1f) >> 0x1a) + iVar3) >> 6) * -0x40 & 0xff);
  return;
}



/* ==== 08009030 FUN_08009030 ==== */

int FUN_08009030(char *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (param_2 < 2) {
    iVar1 = 0;
  }
  else if (param_1[1] == '~') {
    iVar2 = FUN_080083cc(param_1[2],param_1[3],param_3,param_4,param_4);
    iVar3 = FUN_080083cc(param_1[4],param_1[5]);
    iVar4 = FUN_080083cc(param_1[6],param_1[7]);
    iVar1 = iVar4;
    if (((iVar2 == 0x25) && (iVar1 = iVar3, iVar3 == 2)) && (iVar4 == 0x46)) {
      if (*param_1 == -0x5b) {
        FUN_08008988(1,param_1 + 1,param_2 - 1U & 0xffff);
      }
      else if (*param_1 == -0x56) {
        func_0x0800476c(param_1 + 1,param_2 - 1U & 0xffff);
      }
      iVar1 = 0;
    }
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}



/* ==== 080090a0 FUN_080090a0 ==== */

undefined4 FUN_080090a0(char *param_1,int param_2)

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
    iVar2 = FUN_080083cc(param_1[1],param_1[2]);
    local_18 = FUN_080083cc(param_1[3],param_1[4]);
    iVar3 = FUN_080083cc(param_1[5],param_1[6]);
    if (((iVar2 == 0x25) && (local_18 == 2)) && (iVar3 == 0x46)) {
      FUN_0800429c(param_1,param_2);
      uVar1 = 0;
    }
    else {
      uVar1 = FUN_08008988(0,param_1,param_2);
    }
  }
  else {
    if (((*param_1 == -0x56) && (param_1[1] == 'U')) && (param_1[2] == 'a')) {
      local_21 = 0x30;
      FUN_08005f60(0,0x3d,auStack_30,0x10);
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 08009128 FUN_08009128 ==== */

void FUN_08009128(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_080084a4(DAT_200006f0,param_1);
  FUN_080085c0();
  if (iVar1 != 0x80) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800914c FUN_0800914c ==== */

void FUN_0800914c(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_08008674(DAT_200006f0,param_1);
  if (iVar1 != 0x80) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800916c FUN_0800916c ==== */

void FUN_0800916c(void)

{
  DAT_40021001 = 0xac;
  return;
}



/* ==== 08009178 FUN_08009178 ==== */

bool FUN_08009178(int param_1)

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



/* ==== 080091c8 FUN_080091c8 ==== */

void FUN_080091c8(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 080091e0 FUN_080091e0 ==== */

void FUN_080091e0(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 080091f8 FUN_080091f8 ==== */

void FUN_080091f8(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08009210 FUN_08009210 ==== */

void FUN_08009210(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08009228 FUN_08009228 ==== */

void FUN_08009228(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08009240 FUN_08009240 ==== */

int FUN_08009240(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_1 != 0) {
    if ((param_1 & 0xff) == 0) {
      if ((param_1 & 0xff00) == 0) {
        if ((param_1 & 0xff0000) == 0) {
          iVar1 = (byte)(&DAT_0801055e)[param_1 >> 0x18] + 0x19;
        }
        else {
          iVar1 = (byte)(&DAT_0801055e)[(int)(param_1 & 0xff0000) >> 0x10] + 0x11;
        }
      }
      else {
        iVar1 = (byte)(&DAT_0801055e)[(int)(param_1 & 0xff00) >> 8] + 9;
      }
    }
    else {
      iVar1 = (byte)(&DAT_0801055e)[param_1 & 0xff] + 1;
    }
  }
  return iVar1;
}



/* ==== 080092b0 FUN_080092b0 ==== */

longlong FUN_080092b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6,undefined1 param_7,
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
  FUN_0800d76e(*(undefined4 *)(param_1 + 0x28),0x23,*(undefined4 *)(param_1 + 0x2c),param_4,param_2,param_3,param_4);
  uVar2 = FUN_0800d6a4(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24),*(int *)(param_1 + 0x28) + *(int *)(param_1 + 0x2c) + -4,
                       &LAB_0800da84_1,*(undefined4 *)(param_1 + 0x20));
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
  FUN_0800dec0(param_1 + 0x44,param_1,0x800dd25,param_1,0,0);
  return (ulonglong)uVar3 << 0x20;
}



/* ==== 08009338 FUN_08009338 ==== */

void FUN_08009338(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 9) = param_5;
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
  *(undefined4 *)(param_1 + 0x1c) = param_2;
  *(undefined4 *)(param_1 + 0x20) = param_3;
  *(undefined4 *)(param_1 + 0x28) = 0;
  *(undefined4 *)(param_1 + 0x24) = param_4;
  for (iVar1 = 0; iVar1 < 1; iVar1 = iVar1 + 1) {
    FUN_0800d72a(iVar1 * 8 + param_1 + 0x14);
  }
  return;
}



/* ==== 08009374 FUN_08009374 ==== */

void FUN_08009374(int param_1)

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



/* ==== 080093a4 FUN_080093a4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_080093a4(short param_1)

{
  short sVar1;
  
  sVar1 = FUN_0800344e((short)(_DAT_08500c6c - param_1) * 0x3c,(int)_DAT_08500c6c - (int)_DAT_08500c68);
  return (int)(short)(sVar1 + 0x19);
}



/* ==== 080093d0 FUN_080093d0 ==== */

undefined2 FUN_080093d0(void)

{
  undefined2 uVar1;
  
  DAT_20001e78 = FUN_08003664(0,10,&DAT_20001e28);
  uVar1 = FUN_0800343a(DAT_20001e78 * 0x3d,0x66d);
  return uVar1;
}



/* ==== 08009400 FUN_08009400 ==== */

void FUN_08009400(void)

{
  FUN_080036e4();
  return;
}



/* ==== 08009408 vec22_08009408 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec22_08009408(void)

{
  FUN_08006af8(0x16);
  *DAT_20000530 = DAT_4004500f;
  DAT_20000530 = DAT_20000530 + 1;
  *DAT_20000534 = _DAT_4004500e;
  DAT_20000534 = DAT_20000534 + 1;
  DAT_20000538 = DAT_20000538 + 1;
  DAT_2000053c = FUN_080093a4((int)_DAT_4004500e);
  return;
}



/* ==== 08009468 FUN_08009468 ==== */

void FUN_08009468(void)

{
  short sVar1;
  short sVar2;
  
  DAT_20001e78 = FUN_08003664(0,10,&DAT_20001e28);
  DAT_20001e7c = FUN_08003664(1,10,&DAT_20001e3c);
  DAT_20001e80 = FUN_08003664(2,10,&DAT_20001e50);
  DAT_20001e84 = FUN_08003664(0x81,10,&DAT_20001e64);
  DAT_2000044e = FUN_0800343a(DAT_20001e78 * 0x17d2,DAT_20001e84);
  sVar1 = FUN_0800c818(DAT_20001e7c);
  DAT_20000450 = sVar1 + -4;
  sVar1 = FUN_0800c818(DAT_20001e80);
  DAT_20000452 = sVar1 + -5;
  sVar2 = (DAT_20000450 + 0x111) * 10;
  DAT_20001677 = (undefined1)sVar2;
  DAT_20001678 = (undefined1)((ushort)sVar2 >> 8);
  sVar1 = (sVar1 + 0x10c) * 10;
  DAT_20001679 = (undefined1)sVar1;
  DAT_2000167a = (undefined1)((ushort)sVar1 >> 8);
  DAT_20001638 = (undefined1)DAT_20000450;
  DAT_20001639 = (undefined1)((ushort)DAT_20000450 >> 8);
  DAT_2000163a = (undefined1)DAT_20000452;
  DAT_2000163b = (undefined1)((ushort)DAT_20000452 >> 8);
  DAT_200016c5 = FUN_0800344e(DAT_2000044e,100);
  return;
}



/* ==== 08009558 FUN_08009558 ==== */

void FUN_08009558(void)

{
  byte bVar1;
  
  FUN_08003784();
  FUN_08003770();
  DAT_40045000 = 0;
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 & 0xfe;
  return;
}



/* ==== 08009580 FUN_08009580 ==== */

void FUN_08009580(void)

{
  FUN_080036e4();
  return;
}



/* ==== 08009588 FUN_08009588 ==== */

bool FUN_08009588(void)

{
  return (DAT_20002314 & 0x7f) >> 4 == (uint)DAT_20002381 &&
         ((DAT_20002315 & 0x7f) >> 4 == (uint)DAT_20002380 && ((DAT_20002314 & 0xf) == DAT_2000237f && (DAT_20002315 & 0xf) == DAT_2000237e));
}



/* ==== 080095dc FUN_080095dc ==== */

void FUN_080095dc(undefined1 param_1,undefined2 param_2,undefined1 param_3,undefined2 param_4)

{
  DAT_20002374 = param_1;
  DAT_20002375 = param_3;
  DAT_20002376 = param_2;
  DAT_20002378 = param_4;
  FUN_08009608(6);
  DAT_2000048b = 1;
  return;
}



/* ==== 08009608 FUN_08009608 ==== */

/* WARNING: Removing unreachable block (ram,0x080096f4) */
/* WARNING: Removing unreachable block (ram,0x08009646) */
/* WARNING: Removing unreachable block (ram,0x0800964a) */
/* WARNING: Removing unreachable block (ram,0x0800964c) */
/* WARNING: Removing unreachable block (ram,0x08009650) */
/* WARNING: Removing unreachable block (ram,0x08009652) */

undefined4 FUN_08009608(int param_1)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  ushort uVar5;
  ushort local_2c [10];
  uint local_18;
  
  local_18 = 4;
  FUN_08003150(local_2c,&DAT_080104f8,0x14);
  uVar5 = DAT_20002376;
  uVar3 = (uint)DAT_20002374;
  uVar4 = (uint)DAT_20002375;
  local_18 = (uint)DAT_20002378;
  DAT_200022d4 = (DAT_200022d4 & 0x7f) + 0x80;
  if (0x5a < uVar3) {
    uVar3 = 0x5a;
  }
  if (0x5a < uVar4) {
    uVar4 = 0x5a;
  }
  bVar2 = FUN_0800344e(uVar3 * 10 + -0x2c,0x39);
  DAT_200022d5 = bVar2 & 0xf | DAT_200022d5 & 0xf0;
  bVar2 = FUN_0800344e(uVar4 * 10 + -0x2c,0x39);
  if (0x1400 < uVar5) {
    uVar5 = 0x1400;
  }
  if (0x1400 < (int)local_18) {
    local_18 = 0x1400;
  }
  for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1 & 0xff) {
    if ((local_2c[uVar3] <= uVar5) && (uVar5 <= local_2c[uVar3 + 1])) {
      DAT_200022d5 = DAT_200022d5 & 0x8f | (byte)((uVar3 & 7) << 4);
      break;
    }
  }
  uVar3 = 0;
  do {
    bVar1 = bVar2 & 0xf | DAT_200022d4 & 0xf0;
    if (7 < uVar3) {
code_r0x08009788:
      DAT_200022d4 = bVar1;
      DAT_2000237e = DAT_200022d5 & 0xf;
      DAT_2000237f = DAT_200022d4 & 0xf;
      DAT_20002380 = (undefined1)((DAT_200022d5 & 0x7f) >> 4);
      DAT_20002381 = (undefined1)((DAT_200022d4 & 0x7f) >> 4);
      if (param_1 != 0) {
        DAT_20002385 = (undefined1)param_1;
      }
      FUN_0800c4f4(1,&DAT_200022d4,8);
      return 1;
    }
    if (((int)(uint)local_2c[uVar3] <= (int)local_18) && ((int)local_18 <= (int)(uint)local_2c[uVar3 + 1])) {
      bVar1 = bVar2 & 0xf | DAT_200022d4 & 0x80 | (byte)((uVar3 & 7) << 4);
      goto code_r0x08009788;
    }
    uVar3 = uVar3 + 1 & 0xff;
  } while( true );
}



/* ==== 080097d8 FUN_080097d8 ==== */

bool FUN_080097d8(void)

{
  return (DAT_20002316 & 0x3f) >> 4 == (uint)DAT_20002383 && (DAT_20002316 & 0xf) == DAT_20002382;
}



/* ==== 08009808 FUN_08009808 ==== */

void FUN_08009808(undefined2 param_1,undefined2 param_2)

{
  DAT_2000237a = param_1;
  DAT_2000237c = param_2;
  FUN_0800982c(6);
  DAT_2000048b = 1;
  return;
}



/* ==== 0800982c FUN_0800982c ==== */

/* WARNING: Removing unreachable block (ram,0x080098c2) */
/* WARNING: Removing unreachable block (ram,0x08009864) */
/* WARNING: Removing unreachable block (ram,0x08009868) */
/* WARNING: Removing unreachable block (ram,0x0800986a) */

undefined8 FUN_0800982c(int param_1)

{
  byte bVar1;
  uint uVar2;
  ushort uVar3;
  undefined4 local_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  local_20 = 0x1c20000;
  uStack_1c = 0x4e202bc;
  uStack_18 = 0x10640;
  uVar2 = (uint)DAT_2000237a;
  uVar3 = DAT_2000237c;
  if (0x640 < DAT_2000237c) {
    uVar3 = 0x640;
  }
  DAT_200022d4 = (DAT_200022d4 & 0x7f) + 0x80;
  if (0xbe < uVar2) {
    uVar2 = 0xbe;
  }
  bVar1 = FUN_0800344e(uVar2 * 10 + -0xbc,0x72,10,(int)register0x00000054 + -0x14);
  DAT_200022d6 = bVar1 & 0xf | DAT_200022d6 & 0xf0;
  for (uVar2 = 0; uVar2 < 4; uVar2 = uVar2 + 1 & 0xff) {
    if ((*(ushort *)((int)&local_20 + uVar2 * 2) <= uVar3) && (uVar3 <= *(ushort *)((int)&local_20 + (uVar2 + 1) * 2))) {
      DAT_200022d6 = DAT_200022d6 & 0xcf | (byte)((uVar2 & 3) << 4);
    }
  }
  DAT_20002382 = DAT_200022d6 & 0xf;
  DAT_20002383 = (undefined1)((DAT_200022d6 & 0x3f) >> 4);
  if (param_1 != 0) {
    DAT_20002386 = (undefined1)param_1;
  }
  FUN_0800c4f4(1,&DAT_200022d4,8);
  return CONCAT44(local_20,1);
}



/* ==== 08009934 FUN_08009934 ==== */

void FUN_08009934(void)

{
  if (((((DAT_200022f5 & 0x3f) != 0) || ((DAT_200022fd & 0x3f) != 0)) || ((DAT_20002305 & 0x3f) != 0)) || ((DAT_2000230d & 0x3f) != 0)) {
    DAT_200022b5 = DAT_200022b5 & 0xc0;
    DAT_200022bd = DAT_200022bd & 0xc0;
    DAT_200022c5 = DAT_200022c5 & 0xc0;
    DAT_200022cd = DAT_200022cd & 0xc0;
    FUN_0800c4f4(0,&DAT_200022b4,0x20);
  }
  return;
}



/* ==== 080099a4 FUN_080099a4 ==== */

void FUN_080099a4(uint param_1,uint param_2)

{
  DAT_200004f0 = param_1;
  if (param_1 < 35000) {
    DAT_200004f0 = 35000;
  }
  DAT_200004f4 = param_2;
  if (param_2 < 0x32) {
    DAT_200004f4 = 0x32;
  }
  return;
}



/* ==== 080099d8 FUN_080099d8 ==== */

void FUN_080099d8(void)

{
  undefined4 uVar1;
  uint uVar2;
  uint extraout_r1;
  uint extraout_r1_00;
  uint uVar3;
  int iVar4;
  undefined4 local_10;
  
  local_10 = 0;
  for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
    uVar1 = FUN_0800343a((&DAT_20002390)[uVar3] * 4 + (uint)(ushort)(&DAT_20002254)[uVar3] * 10,5);
    (&DAT_20002390)[uVar3] = uVar1;
  }
  DAT_200004f8 = 0;
  DAT_200004fc = 50000;
  for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
    if (DAT_200004f8 < (uint)(&DAT_20002390)[uVar3]) {
      DAT_200004f8 = (&DAT_20002390)[uVar3];
      DAT_20000500 = (undefined1)uVar3;
    }
    if ((uint)(&DAT_20002390)[uVar3] < DAT_200004fc) {
      DAT_200004fc = (&DAT_20002390)[uVar3];
    }
  }
  uVar3 = DAT_20000504 + 1;
  if (DAT_20000504 < 2) {
    iVar4 = 0;
    DAT_20000504 = uVar3;
    for (uVar2 = 0; uVar2 < 0x14; uVar2 = uVar2 + 1 & 0xff) {
      (&DAT_20002390)[uVar2] = (uint)(ushort)(&DAT_20002254)[uVar2];
      iVar4 = (&DAT_20002390)[uVar2] + iVar4;
    }
    DAT_2000046e = FUN_0800344e(iVar4,0x14);
    DAT_20000508 = 0xffffffff;
    DAT_2000050c = -1;
    local_10 = 0xffffffff;
    DAT_20000472 = DAT_20000500;
    DAT_20000470 = DAT_2000046e;
  }
  else {
    DAT_20000504 = uVar3;
    FUN_0800343a(uVar3,0x19);
    if (extraout_r1 < 0x10) {
      DAT_20000508 = 0;
      DAT_2000050c = 0;
      DAT_20000510 = 0;
      if (((DAT_200004f4 < DAT_200004f8 - DAT_200004fc) && (DAT_200004f0 < DAT_200004f8)) &&
         ((int)((int)((uint)DAT_200016c7 << 0x18) >> 0x10 | (uint)DAT_200016c6) < 1)) {
        iVar4 = FUN_0800343a(DAT_20000474 * 10,0x14);
        for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xffff) {
          if ((iVar4 + DAT_200004f8 >> 1 < (uint)(&DAT_20002390)[uVar3]) && (DAT_200004f0 < (uint)(&DAT_20002390)[uVar3])) {
            DAT_20000508 = DAT_20000508 | 1 << (uVar3 & 0xff);
          }
        }
      }
      DAT_200004e8 = 0;
      DAT_200004ec = 0;
      DAT_2000046e = (undefined2)DAT_200004f8;
      DAT_20000470 = (undefined2)DAT_200004fc;
      DAT_20000472 = DAT_20000500;
    }
    else {
      local_10 = CONCAT13((char)((DAT_20000508 & 0xf8000) >> 0xf),
                          CONCAT12((char)((DAT_20000508 & 0x7c00) >> 10),CONCAT11((char)((DAT_20000508 & 0x3e0) >> 5),(undefined1)DAT_20000508))) &
                 0xffffff1f;
      DAT_200004e8 = DAT_20000508;
      if (((DAT_20000508 == 0) && (DAT_2000050c == 0)) || (FUN_0800343a(DAT_20000504,0x19), extraout_r1_00 < 0x14)) {
        DAT_2000046e = (undefined2)DAT_200004f8;
        DAT_20000470 = (undefined2)DAT_200004fc;
        DAT_20000472 = DAT_20000500;
      }
    }
  }
  if (((DAT_20000504 & 3) == 0) &&
     ((((FUN_0800a638(), (local_10 & 0xff) != (DAT_200022f5 & 0x3f) || (local_10._1_1_ != (DAT_200022fd & 0x3f))) ||
       (local_10._2_1_ != (DAT_20002305 & 0x3f))) || (local_10._3_1_ != (DAT_2000230d & 0x3f))))) {
    DAT_200022b5 = DAT_200022b5 & 0xc0 | (byte)local_10 & 0x3f;
    DAT_200022bd = local_10._1_1_ & 0x3f | DAT_200022bd & 0xc0;
    DAT_200022c5 = local_10._2_1_ & 0x3f | DAT_200022c5 & 0xc0;
    DAT_200022cd = DAT_200022cd & 0xc0 | local_10._3_1_ & 0x3f;
    FUN_0800a128(0);
  }
  return;
}



/* ==== 0800a128 FUN_0800a128 ==== */

void FUN_0800a128(int param_1)

{
  FUN_0800c4f4(0,&DAT_200022b4,0x20);
  FUN_0800c4f4(1,&DAT_200022d4,0x20);
  if (param_1 != 0) {
    DAT_20002384 = (undefined1)param_1;
  }
  return;
}



/* ==== 0800a154 FUN_0800a154 ==== */

void FUN_0800a154(byte param_1)

{
  DAT_20000489 = param_1 | 0x80;
  return;
}



/* ==== 0800a164 FUN_0800a164 ==== */

void FUN_0800a164(byte param_1)

{
  DAT_2000048a = param_1 | 0x80;
  return;
}



/* ==== 0800a174 FUN_0800a174 ==== */

void FUN_0800a174(void)

{
  FUN_08003150(&DAT_200022b4,&DAT_200004a8,0x40);
  return;
}



/* ==== 0800a18c FUN_0800a18c ==== */

bool FUN_0800a18c(void)

{
  return ((byte)DAT_20002234 & 1) != 0;
}



/* ==== 0800a1a4 FUN_0800a1a4 ==== */

bool FUN_0800a1a4(void)

{
  return ((byte)DAT_20002234 & 3) >> 1 != 0;
}



/* ==== 0800a1bc FUN_0800a1bc ==== */

undefined4 FUN_0800a1bc(void)

{
  undefined4 uVar1;
  
  if ((((byte)DAT_20002234 & 0x7f) >> 6 == 0) && (((byte)DAT_20002234 & 7) >> 2 == 0)) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



/* ==== 0800a1e0 FUN_0800a1e0 ==== */

undefined4 FUN_0800a1e0(void)

{
  undefined4 uVar1;
  
  if (((DAT_20002387 == '\0') && (DAT_20002388 == '\0')) && (DAT_20002389 == '\0')) {
    DAT_2000238a = DAT_20002389;
  }
  if (((DAT_2000238b < 10) || (DAT_2000238c < 10)) || (DAT_2000238a == '\x01')) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800a220 FUN_0800a220 ==== */

bool FUN_0800a220(void)

{
  return ((byte)DAT_20002234 & 0xf) >> 3 != 0;
}



/* ==== 0800a238 FUN_0800a238 ==== */

bool FUN_0800a238(undefined1 param_1)

{
  DAT_20000480 = param_1;
  return DAT_2000046c == '\b';
}



/* ==== 0800a258 FUN_0800a258 ==== */

bool FUN_0800a258(undefined1 param_1)

{
  DAT_20000481 = param_1;
  return DAT_2000046c == '\x05';
}



/* ==== 0800a278 FUN_0800a278 ==== */

void FUN_0800a278(byte param_1)

{
  DAT_200022b4 = DAT_200022b4 & 0xfe | param_1 & 1;
  FUN_0800c4f4(0,&DAT_200022b4,8);
  return;
}



/* ==== 0800a29c FUN_0800a29c ==== */

void FUN_0800a29c(void)

{
  FUN_0800e638();
  DAT_20002387 = 0;
  DAT_20002388 = 1;
  DAT_20002389 = 0;
  DAT_2000238a = 0;
  return;
}



/* ==== 0800a2b8 FUN_0800a2b8 ==== */

void FUN_0800a2b8(void)

{
  DAT_20000487 = 1;
  return;
}



/* ==== 0800a2c4 FUN_0800a2c4 ==== */

void FUN_0800a2c4(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  int iVar7;
  undefined4 local_20;
  undefined4 local_1c;
  
  uVar2 = DAT_200021b8;
  uVar1 = DAT_200021b4;
  local_20._2_2_ = (ushort)((uint)DAT_200021b4 >> 0x10);
  uVar5 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
  local_20._0_2_ = (undefined2)uVar1;
  local_20 = CONCAT22(uVar5,(undefined2)local_20);
  local_1c._0_2_ = (ushort)uVar2;
  iVar7 = FUN_0800344e((short)((ushort)local_1c >> 8 | (ushort)local_1c << 8) * 0x239b,1000);
  uVar5 = FUN_0800344e(iVar7,10);
  uVar3 = DAT_200021c0;
  uVar1 = DAT_200021bc;
  local_1c = CONCAT22((short)((uint)uVar2 >> 0x10),uVar5);
  DAT_20002234 = local_20;
  DAT_20002238 = local_1c;
  DAT_2000047c = -iVar7;
  DAT_20000478 = -iVar7;
  local_20._2_2_ = (ushort)((uint)DAT_200021bc >> 0x10);
  uVar5 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
  uVar4 = DAT_200021c8;
  uVar2 = DAT_200021c4;
  local_20._0_2_ = (undefined2)uVar1;
  local_20 = CONCAT22(uVar5,(undefined2)local_20);
  DAT_20002240 = uVar3;
  DAT_2000223c = local_20;
  local_20._2_2_ = (ushort)((uint)DAT_200021c4 >> 0x10);
  uVar5 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
  uVar3 = DAT_200021d0;
  uVar1 = DAT_200021cc;
  local_20._0_2_ = (undefined2)uVar2;
  local_20 = CONCAT22(uVar5,(undefined2)local_20);
  DAT_20002248 = uVar4;
  DAT_20002244 = local_20;
  local_20._2_2_ = (ushort)((uint)DAT_200021cc >> 0x10);
  uVar6 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
  local_20._0_2_ = (undefined2)uVar1;
  local_20 = CONCAT22(uVar6,(undefined2)local_20);
  DAT_20002250 = uVar3;
  DAT_2000224c = local_20;
  DAT_20000474 = (DAT_20002234 >> 0x10) + (DAT_2000223c >> 0x10) + (DAT_20002244 >> 0x10) + (uint)uVar6;
  return;
}



/* ==== 0800a40c FUN_0800a40c ==== */

void FUN_0800a40c(byte param_1)

{
  DAT_200022b4 = DAT_200022b4 & 0xfd | (param_1 & 1) << 1;
  FUN_0800c4f4(0,&DAT_200022b4,8);
  return;
}



/* ==== 0800a434 FUN_0800a434 ==== */

void FUN_0800a434(undefined2 *param_1)

{
  uint uVar1;
  uint uVar2;
  undefined2 local_c;
  
  local_c = (ushort)CONCAT31((int3)DAT_200004e8,(char)(DAT_200004e8 >> 8)) & 0xff7f;
  uVar1 = DAT_200004e8 & 0x7fffff;
  uVar2 = DAT_200004e8 & 0xffffff;
  *param_1 = CONCAT11((undefined1)local_c,local_c._1_1_);
  param_1[1] = CONCAT11((char)(uVar2 >> 0x17),(char)(uVar1 >> 0xf));
  param_1[2] = 0;
  return;
}



/* ==== 0800a498 FUN_0800a498 ==== */

undefined4 FUN_0800a498(void)

{
  FUN_0800e660();
  return 0;
}



/* ==== 0800a4a4 FUN_0800a4a4 ==== */

void FUN_0800a4a4(void)

{
  FUN_0800a174();
  FUN_08007c44(1,4);
  FUN_08007c44(1,5);
  FUN_08007e14(1,4);
  FUN_08007e14(1,5);
  DAT_20002375 = 0x14;
  DAT_20002378 = 100;
  DAT_20002374 = 0x3c;
  DAT_20002376 = 100;
  DAT_2000237a = 100;
  DAT_2000237c = 10;
  DAT_2000238b = 0xfa;
  DAT_2000238c = 0xfa;
  FUN_080033c4(0,&DAT_2000170b);
  FUN_08006544();
  FUN_08006044();
  DAT_2000046c = 0;
  return;
}



/* ==== 0800a514 FUN_0800a514 ==== */

void FUN_0800a514(void)

{
  undefined2 uVar1;
  undefined4 uVar2;
  uint uVar3;
  
  for (uVar3 = 0; uVar3 < 4; uVar3 = uVar3 + 1 & 0xff) {
    uVar2 = FUN_0800343a(((int)(uint)(ushort)(&DAT_20002214)[uVar3 * 4] >> 8 | ((ushort)(&DAT_20002214)[uVar3 * 4] & 0x7f) << 8) * 0xe3,1000);
    uVar1 = FUN_0800c818(uVar2);
    (&DAT_20002294)[uVar3 * 4] = uVar1;
    *(short *)(&DAT_2000166b + uVar3 * 2) = ((&DAT_20002294)[uVar3 * 4] + 0x111) * 10;
    uVar1 = (&DAT_20002294)[uVar3 * 4];
    (&DAT_2000162c)[uVar3 * 2] = (char)uVar1;
    (&DAT_2000162d)[uVar3 * 2] = (char)((ushort)uVar1 >> 8);
    uVar2 = FUN_0800343a(((int)(uint)(ushort)(&DAT_20002216)[uVar3 * 4] >> 8 | ((ushort)(&DAT_20002216)[uVar3 * 4] & 0x7f) << 8) * 0xe3,1000);
    uVar1 = FUN_0800c818(uVar2);
    (&DAT_20002296)[uVar3 * 4] = uVar1;
  }
  uVar1 = FUN_0800344e(DAT_20000478,10);
  DAT_2000167f = (undefined1)uVar1;
  DAT_20001680 = (undefined1)((ushort)uVar1 >> 8);
  uVar1 = FUN_0800343a(DAT_20000474,10);
  DAT_20001681 = (char)uVar1;
  DAT_20001682 = (char)((ushort)uVar1 >> 8);
  DAT_200016af = (byte)((((byte)DAT_20002234 & 3) >> 1) << 2) | ((byte)DAT_20002234 & 1) << 1 | DAT_200016af & 0xf9;
  return;
}



/* ==== 0800a638 FUN_0800a638 ==== */

void FUN_0800a638(void)

{
  FUN_0800a6dc(0);
  return;
}



/* ==== 0800a644 FUN_0800a644 ==== */

void FUN_0800a644(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = FUN_0800c414(3,&DAT_200021d4,0x20);
    if (iVar1 != 0) {
      DAT_2000238b = 0xfa;
      DAT_2000238c = 0xfa;
    }
  }
  else if ((param_1 == 1) && (iVar1 = FUN_0800c414(4,&DAT_200021f4,0x20), iVar1 != 0)) {
    DAT_2000238b = 0xfa;
    DAT_2000238c = 0xfa;
  }
  return;
}



/* ==== 0800a698 FUN_0800a698 ==== */

void FUN_0800a698(void)

{
  int iVar1;
  
  iVar1 = FUN_0800c414(2,&DAT_200021b4,0x20);
  FUN_0800a2c4(0);
  FUN_08006060(DAT_2000047c,DAT_20000474);
  if (iVar1 != 0) {
    DAT_2000238b = 0xfa;
    DAT_2000238c = 0xfa;
  }
  return;
}



/* ==== 0800a6dc FUN_0800a6dc ==== */

void FUN_0800a6dc(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = FUN_0800c414(6,&DAT_200022f4,0x20);
    if (iVar1 != 0) {
      DAT_2000238b = 0xfa;
      DAT_2000238c = 0xfa;
    }
  }
  else {
    iVar1 = FUN_0800c414(7,&DAT_20002314,0x20);
    if (iVar1 != 0) {
      DAT_2000238b = 0xfa;
      DAT_2000238c = 0xfa;
    }
  }
  return;
}



/* ==== 0800a728 FUN_0800a728 ==== */

void FUN_0800a728(void)

{
  int iVar1;
  
  iVar1 = FUN_0800c414(5,&DAT_20002214,0x20);
  if (iVar1 != 0) {
    DAT_2000238b = 0xfa;
    DAT_2000238c = 0xfa;
  }
  return;
}



/* ==== 0800a750 FUN_0800a750 ==== */

void FUN_0800a750(void)

{
  DAT_20002387 = 0;
  DAT_20002388 = 1;
  DAT_20002389 = 0;
  DAT_2000238a = 0;
  return;
}



/* ==== 0800a768 FUN_0800a768 ==== */

void FUN_0800a768(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int extraout_r1;
  
                    /* WARNING: Switch is manually overridden */
  switch(DAT_2000046c) {
  case 0:
    FUN_08007e14(1,4,param_3,DAT_2000046c,param_4);
    DAT_2000046c = 1;
    break;
  case 1:
    FUN_08007c18(1,4);
    uVar2 = FUN_080033a2(&DAT_2000170b);
    if (10 < uVar2) {
      DAT_2000046c = 2;
    }
    break;
  default:
    FUN_08007e14(1,4,param_3,DAT_2000046c,param_4);
    DAT_20000486 = '\x01';
    if (DAT_20000488 == '\0') {
      DAT_20000487 = '\x01';
    }
    else {
      FUN_080042fe();
    }
    DAT_2000048b = '\x01';
    DAT_2000046c = 4;
    break;
  case 4:
    FUN_0800a698();
    if (DAT_20000485 != '\0') {
      FUN_0800a750();
      DAT_20000485 = '\0';
    }
    if (DAT_20000486 != '\0') {
      FUN_0800a128(6);
      FUN_08009608(6);
      FUN_0800982c(6);
      DAT_20000486 = '\0';
      DAT_2000048b = '\x01';
      FUN_0800916c();
    }
    if (DAT_20000487 != '\0') {
      FUN_0800a29c();
      DAT_20000487 = '\0';
      FUN_0800916c();
    }
    if (DAT_20000489 == 0) {
      if (DAT_2000048a != 0) {
        FUN_0800a40c(DAT_2000048a & 1);
        DAT_2000048a = 0;
        FUN_0800916c();
      }
    }
    else {
      FUN_0800a278(DAT_20000489 & 1);
      DAT_20000489 = 0;
      FUN_0800916c();
    }
    if (DAT_2000048b == '\0') {
      uVar3 = FUN_080033a2(&DAT_2000170b);
      FUN_0800343a(uVar3,5);
      if (extraout_r1 == 0) {
        FUN_0800a644(0);
      }
      else if (extraout_r1 == 1) {
        FUN_0800a644(1);
      }
      else if (extraout_r1 == 2) {
        FUN_0800a728(0);
      }
      else {
        FUN_0800ac00(0);
        DAT_2000048c = '\x01';
        if (DAT_20002384 == '\0') {
          FUN_080099d8();
        }
      }
    }
    else {
      FUN_0800a6dc(0);
      FUN_0800a6dc(1);
      DAT_2000048b = '\0';
      if (DAT_20002384 != '\0') {
        DAT_20002384 = DAT_20002384 + -1;
        iVar4 = func_0x08009cf4();
        if (iVar4 == 0) {
          if (DAT_20002384 == '\0') {
            DAT_20002387 = 1;
            DAT_2000238a = 1;
          }
          else {
            FUN_0800a128(0);
            DAT_2000048b = '\x01';
          }
        }
        else {
          DAT_20002387 = 0;
          DAT_20002384 = '\0';
        }
      }
      if (DAT_20002385 != '\0') {
        DAT_20002385 = DAT_20002385 + -1;
        iVar4 = FUN_08009588();
        if (iVar4 == 0) {
          if (DAT_20002385 == '\0') {
            DAT_20002388 = 1;
            DAT_2000238a = 1;
          }
          else {
            FUN_08009608(0);
            DAT_2000048b = '\x01';
          }
        }
        else {
          DAT_20002388 = 0;
          DAT_20002385 = '\0';
        }
      }
      if (DAT_20002386 != '\0') {
        DAT_20002386 = DAT_20002386 + -1;
        iVar4 = FUN_080097d8();
        if (iVar4 == 0) {
          if (DAT_20002386 == '\0') {
            DAT_20002389 = 1;
            DAT_2000238a = 1;
          }
          else {
            FUN_0800982c(0);
            DAT_2000048b = '\x01';
          }
        }
        else {
          DAT_20002389 = 0;
          DAT_20002386 = '\0';
        }
      }
    }
    if ('\0' < DAT_20000481) {
      DAT_2000046c = 5;
    }
    if ('\0' < DAT_20000480) {
      FUN_080095dc(5,500,0x14);
      DAT_2000046c = 5;
    }
    break;
  case 5:
    FUN_0800a6dc(0);
    if (DAT_20000481 < '\x01') {
      DAT_2000046c = 2;
    }
    else {
      DAT_20000481 = DAT_20000481 + -1;
      FUN_08009934();
      DAT_20000481 = '\0';
    }
    if ('\0' < DAT_20000480) {
      FUN_08009934();
      DAT_2000046c = 6;
    }
    break;
  case 6:
    FUN_0800a6dc(0);
    FUN_0800a6dc(1);
    if (DAT_20002385 != '\0') {
      DAT_20002385 = DAT_20002385 + -1;
      iVar4 = FUN_08009588();
      if (iVar4 == 0) {
        if (DAT_20002385 == '\0') {
          DAT_20002388 = 1;
          DAT_2000238a = 1;
        }
        else {
          FUN_08009608(0);
        }
      }
      else {
        DAT_20002388 = 0;
        DAT_20002385 = '\0';
      }
    }
    if (DAT_20002385 == '\0') {
      DAT_2000046c = 7;
    }
    else if (DAT_20000480 < '\x01') {
      DAT_2000046c = 2;
    }
    else {
      DAT_20000480 = DAT_20000480 + -1;
    }
    break;
  case 7:
    cVar1 = FUN_0800a498();
    if (cVar1 == '\0') {
      DAT_2000046c = 8;
    }
    else if (DAT_20000480 < '\x01') {
      DAT_2000046c = 2;
    }
    else {
      DAT_20000480 = DAT_20000480 + -1;
    }
    break;
  case 8:
    FUN_0800a698();
    FUN_08007c18(1,4);
    if (DAT_20000480 < '\x01') {
      DAT_2000046c = 2;
    }
    else {
      DAT_20000480 = DAT_20000480 + -1;
    }
    break;
  case 9:
  }
  if (DAT_2000048c != '\0') {
    FUN_0800a514();
    DAT_2000048c = '\0';
  }
  if (DAT_2000238b != '\0') {
    DAT_2000238b = DAT_2000238b + -1;
  }
  if (DAT_2000238c != '\0') {
    DAT_2000238c = DAT_2000238c + -1;
  }
  iVar4 = FUN_080033a2(&DAT_2000170b);
  FUN_080033c4(iVar4 + 1,&DAT_2000170b);
  return;
}



/* ==== 0800ab80 FUN_0800ab80 ==== */

undefined4 FUN_0800ab80(void)

{
  DAT_20000488 = (undefined1)(((byte)DAT_20002234 & 0xf) >> 3);
  FUN_08007c44(1,4,5);
  FUN_08007c44(1,5);
  FUN_08007c18(1,4);
  FUN_080042fc();
  FUN_08006038();
  return 1;
}



/* ==== 0800abc0 FUN_0800abc0 ==== */

undefined4 FUN_0800abc0(void)

{
  DAT_20000488 = (undefined1)(((byte)DAT_20002234 & 0xf) >> 3);
  FUN_08007c44(1,4,5);
  FUN_08007c44(1,5);
  FUN_08007c18(1,4);
  FUN_080042fc();
  FUN_08006038();
  return 1;
}



/* ==== 0800ac00 FUN_0800ac00 ==== */

void FUN_0800ac00(void)

{
  undefined2 uVar1;
  uint uVar2;
  
  for (uVar2 = 0; uVar2 < 0x18; uVar2 = uVar2 + 1 & 0xff) {
    uVar1 = FUN_0800343a(((int)(uint)*(ushort *)(&DAT_200021d4 + (uint)(byte)(&DAT_080104e0)[uVar2] * 2) >> 8 |
                         (*(ushort *)(&DAT_200021d4 + (uint)(byte)(&DAT_080104e0)[uVar2] * 2) & 0x7f) << 8) * 0xb7,1000);
    (&DAT_20002254)[uVar2] = uVar1;
  }
  return;
}



/* ==== 0800ac4c FUN_0800ac4c ==== */

void FUN_0800ac4c(void)

{
  FUN_08007c44(1,4);
  FUN_08007c44(1,5);
  FUN_08007e14(1,4);
  FUN_08007e14(1,5);
  DAT_20002375 = 0x14;
  DAT_20002378 = 100;
  DAT_20002374 = 0x3c;
  DAT_20002376 = 100;
  DAT_2000237a = 100;
  DAT_2000237c = 10;
  DAT_2000238b = 0xfa;
  DAT_2000238c = 0xfa;
  FUN_080033c4(0,&DAT_2000170b);
  FUN_08006544();
  FUN_08006044();
  FUN_0800a238(0);
  DAT_2000046c = 3;
  return;
}



/* ==== 0800acc0 FUN_0800acc0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800acc0(void)

{
  undefined1 *puVar1;
  uint uVar2;
  
  if (_DAT_08020000 != -1) {
    puVar1 = &DAT_08020000;
    for (uVar2 = 0; uVar2 < 2; uVar2 = uVar2 + 1) {
      FUN_0800ff8e(puVar1);
      puVar1 = puVar1 + 0x200;
    }
  }
  return;
}



/* ==== 0800acf0 FUN_0800acf0 ==== */

void FUN_0800acf0(undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4,undefined1 param_5,undefined1 param_6)

{
  DAT_2000043c = param_1;
  DAT_2000043b = param_2;
  DAT_2000043a = param_3;
  DAT_20000438 = param_4;
  DAT_20000437 = param_5;
  DAT_20000436 = param_6;
  DAT_2000044d = 1;
  return;
}



/* ==== 0800ad18 FUN_0800ad18 ==== */

void FUN_0800ad18(void)

{
  if (DAT_2000044d != '\0') {
    DAT_2000044d = '\0';
    FUN_0800e1a0();
    FUN_08003f0c(&DAT_2000043d);
  }
  FUN_08003eb8(&DAT_20001e18);
  FUN_0800e0cc();
  return;
}



/* ==== 0800ad4c FUN_0800ad4c ==== */

void FUN_0800ad4c(void)

{
  uint uVar1;
  
  DAT_20001f6c = 1;
  DAT_20001f6d = 0;
  DAT_20001f6e = 100;
  DAT_20001f6f = 0;
  DAT_20001f70 = 200;
  DAT_20001f71 = 0;
  DAT_20001f72 = 0x2c;
  DAT_20001f73 = 1;
  DAT_20001f74 = 0xe8;
  DAT_20001f75 = 3;
  DAT_20001f76 = 0xf0;
  DAT_20001f77 = 0x3c;
  DAT_20001f78 = 10;
  DAT_20001f79 = 0;
  DAT_20001f7a = 0x14;
  DAT_20001f7b = 0;
  DAT_20001f7c = 0x1e;
  DAT_20001f7d = 0;
  DAT_20001f7e = 200;
  DAT_20001f7f = 0;
  FUN_080033c4(0x1e240,&DAT_20001f80);
  for (uVar1 = 0; uVar1 < 0x14; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_20001f54)[uVar1] = s_KSC02AV0222408____200003ec[uVar1];
  }
  return;
}



/* ==== 0800ade0 FUN_0800ade0 ==== */

undefined4 FUN_0800ade0(undefined2 *param_1,char *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  ushort uVar4;
  
  uVar4 = 0;
  if (*param_2 == '~') {
    uVar2 = FUN_0800c6bc(param_2 + 9);
    if ((~(((int)uVar2 >> 8 & 0xfU) + ((int)(uVar2 & 0xff) >> 4) + (uVar2 & 0xf)) + 1 & 0xf) == (int)uVar2 >> 0xc) {
      uVar2 = uVar2 & 0xfff;
      if (uVar2 + 0x12 < 0xfb) {
        for (uVar3 = 0; uVar3 < uVar2 + 0xc; uVar3 = uVar3 + 1 & 0xff) {
          uVar4 = (byte)param_2[uVar3 + 1] + uVar4;
        }
        uVar3 = FUN_0800c6bc(param_2 + uVar2 + 0xd);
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



/* ==== 0800ae98 FUN_0800ae98 ==== */

undefined4 FUN_0800ae98(void)

{
  short sVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 1;
  if ((DAT_200016b1 & 0x20) != 0) {
    iVar4 = 5;
  }
  uVar3 = (int)((uint)DAT_200016e2 << 0x18) >> 0x10 | (uint)DAT_200016e1;
  iVar4 = ((uint)CONCAT11(DAT_20001f05,DAT_20001f04) + iVar4) * 0xf0 + 100;
  if (iVar4 < (int)uVar3) {
    DAT_200016de = '\x01';
  }
  if ((((((int)((int)((uint)DAT_200016e0 << 0x18) >> 0x10 | (uint)DAT_200016df) < 1) && ((int)uVar3 <= iVar4)) ||
       (0 < (int)((int)((uint)DAT_200016c7 << 0x18) >> 0x10 | (uint)DAT_200016c6))) ||
      ((uVar3 = FUN_08007c2c(2,5), (uVar3 & 0x20) != 0 || (DAT_20000478 < -499)))) || (499 < DAT_20000478)) {
    uVar3 = FUN_08007c2c(0,3);
    if (((((~(uVar3 >> 3) & 1) == 0) && (uVar3 = FUN_08007c2c(2,10), (~(uVar3 >> 10) & 1) == 0)) &&
        ((DAT_2000170f < 0x65 && (((uVar3 = FUN_08007c2c(2,5), (uVar3 & 0x20) == 0 && (-0x1f5 < DAT_20000478)) && (DAT_20000478 < 0x1f5)))))) &&
       ((CONCAT11(DAT_200016eb,DAT_200016ea) == 0 && ((int)((int)((uint)DAT_200016c7 << 0x18) >> 0x10 | (uint)DAT_200016c6) < 1)))) {
      if ((0 < (int)((int)((uint)DAT_200016e6 << 0x18) >> 0x10 | (uint)DAT_200016e5)) &&
         ((int)((int)((uint)DAT_200016e6 << 0x18) >> 0x10 | (uint)DAT_200016e5) < 5)) {
        if (3 < (int)((int)((uint)DAT_200016e8 << 0x18) >> 0x10 | (uint)DAT_200016e7)) {
          DAT_200016de = '\x01';
        }
        if (CONCAT11(DAT_200016e4,DAT_200016e3) < 0xf0) {
          DAT_200016e3 = 0xf0;
          DAT_200016e4 = 0;
        }
      }
    }
    else {
      DAT_200016e5 = 0;
      DAT_200016e6 = 0;
      DAT_200016e7 = 0;
      DAT_200016e8 = 0;
      DAT_200016e3 = 0;
      DAT_200016e4 = 0;
    }
  }
  else if (CONCAT11(DAT_200016e4,DAT_200016e3) < 0xf0) {
    DAT_200016e3 = 0xf0;
    DAT_200016e4 = 0;
  }
  if (CONCAT11(DAT_200016e4,DAT_200016e3) < 0xf2) {
    if (CONCAT11(DAT_200016e4,DAT_200016e3) == 0xf1) {
      FUN_0800bbc4(0x31);
    }
    uVar3 = CONCAT11(DAT_200016e4,DAT_200016e3) + 1 & 0xffff;
    DAT_200016e3 = (undefined1)uVar3;
    DAT_200016e4 = (undefined1)(uVar3 >> 8);
  }
  else {
    if (DAT_200016de != '\0') {
      if (DAT_200016cc == '\0') {
        DAT_20001711 = 100;
        DAT_20001712 = 0;
        iVar4 = FUN_0800a238(0x14);
        sVar1 = CONCAT11(DAT_200016e6,DAT_200016e5);
        if (iVar4 == 0) {
          uVar2 = 0;
        }
        else {
          uVar2 = 5;
          sVar1 = CONCAT11(DAT_200016e6,DAT_200016e5);
        }
      }
      else {
        FUN_0800a164(0);
        DAT_200016e3 = 0xf0;
        DAT_200016e4 = 0;
        uVar2 = 0;
        sVar1 = CONCAT11(DAT_200016e6,DAT_200016e5);
      }
      goto LAB_0800b084;
    }
    iVar4 = FUN_0800a258(0x14);
    if (iVar4 != 0) {
      uVar2 = 4;
      sVar1 = CONCAT11(DAT_200016e6,DAT_200016e5);
      goto LAB_0800b084;
    }
  }
  sVar1 = CONCAT11(DAT_200016e6,DAT_200016e5);
  if ((int)((int)((uint)DAT_200016e6 << 0x18) >> 0x10 | (uint)DAT_200016e5) < 0x65) {
    if (0 < (int)((int)((uint)DAT_200016e6 << 0x18) >> 0x10 | (uint)DAT_200016e5)) {
      sVar1 = ((ushort)(((uint)DAT_200016e6 << 0x18) >> 0x10) | (ushort)DAT_200016e5) - 1;
    }
  }
  else {
    sVar1 = 100;
  }
  uVar2 = 0;
LAB_0800b084:
  DAT_200016e6 = (byte)((ushort)sVar1 >> 8);
  DAT_200016e5 = (byte)sVar1;
  return uVar2;
}



/* ==== 0800b128 FUN_0800b128 ==== */

undefined4 FUN_0800b128(void)

{
  undefined4 uVar1;
  
  if ((DAT_200016ad & 0xf5) == 0) {
    if (DAT_200016ae == '\0') {
      if ((DAT_200016b1 & 0x33) == 0) {
        if ((DAT_200016bb & 0x30) == 0) {
          if ((DAT_200016bc & 0x7f) == 0) {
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



/* ==== 0800b184 FUN_0800b184 ==== */

undefined4 FUN_0800b184(void)

{
  undefined4 uVar1;
  
  if ((DAT_200016ad & 0xf5) == 0) {
    if (DAT_200016ae == '\0') {
      if ((DAT_200016b1 & 0x33) == 0) {
        if ((DAT_200016bb & 0x35) == 0) {
          if ((DAT_200016bc & 0x7f) == 0) {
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



/* ==== 0800b1e0 FUN_0800b1e0 ==== */

/* WARNING: Removing unreachable block (ram,0x0800b210) */
/* WARNING: Removing unreachable block (ram,0x0800b218) */
/* WARNING: Removing unreachable block (ram,0x0800b208) */

undefined4 FUN_0800b1e0(void)

{
  undefined4 uVar1;
  
  if ((DAT_200016ad & 0xe0) == 0) {
    if ((DAT_200016ae & 10) == 0) {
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



/* ==== 0800b224 FUN_0800b224 ==== */

undefined4 FUN_0800b224(void)

{
  undefined4 uVar1;
  
  if ((DAT_200016ad & 0xea) == 0) {
    if ((DAT_200016ae & 0x7b) == 0) {
      if ((DAT_200016b1 & 0x73) == 0) {
        if ((DAT_200016bb & 0x2a) == 0) {
          if ((DAT_200016bc & 0x7f) == 0) {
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



/* ==== 0800b284 FUN_0800b284 ==== */

void FUN_0800b284(void)

{
  DAT_20001f30 = 0x1e;
  DAT_20001f31 = 0;
  DAT_20001f32 = 0x18;
  DAT_20001f33 = 4;
  DAT_20001f34 = 0x16;
  DAT_20001f35 = 0;
  DAT_20001f36 = 0;
  DAT_20001f37 = 0;
  DAT_20001f38 = 0x18;
  DAT_20001f39 = 5;
  DAT_20001f3a = 1;
  DAT_20001f3b = 1;
  DAT_20001f3c = 1;
  DAT_20001f3d = 1;
  DAT_20001f3e = 0;
  DAT_20001f3f = 0;
  DAT_20001f40 = 0;
  DAT_20001f41 = 0;
  DAT_20001f42 = 1;
  DAT_20001f6a = 1;
  DAT_20001f6b = 0;
  return;
}



/* ==== 0800b2d4 FUN_0800b2d4 ==== */

void FUN_0800b2d4(void)

{
  int iVar1;
  uint uVar2;
  
  DAT_200016cc = FUN_0800a1a4();
  DAT_200016cd = FUN_0800a18c();
  if (DAT_200016cc == '\0') {
    if ((DAT_200016d8 < 0xb) || (DAT_200016d9 != 0)) {
      iVar1 = FUN_0800b224();
      if ((iVar1 == 1) && (DAT_200016d9 == 0)) {
        if (DAT_200016d4 == '\0') {
          FUN_0800a164(1);
          DAT_200016d4 = '\x06';
        }
        else {
          DAT_200016d4 = DAT_200016d4 + -1;
        }
      }
      else {
        DAT_200016d4 = '\x06';
        if (((DAT_200016d9 == 0) && (DAT_200016dc < 10)) && (0xef < DAT_200016dd)) {
          if ((DAT_200016db == '\x01') && (DAT_200016cb == '\0')) {
            FUN_0800f308();
            FUN_0800a2b8();
            DAT_200016dc = DAT_200016dc + 1;
          }
          DAT_200016db = DAT_200016cb;
        }
        if ((DAT_200016cb != '\0') && (DAT_200016db = '\x01', 200 < DAT_200016dd)) {
          DAT_200016dd = 200;
        }
        if (DAT_200016dd < 0xf1) {
          DAT_200016dd = DAT_200016dd + 1;
        }
      }
    }
    else if (DAT_200016d4 == '\0') {
      FUN_0800a164(1);
      DAT_200016d4 = '\x06';
    }
    else {
      DAT_200016d4 = DAT_200016d4 + -1;
    }
    DAT_200016d5 = '\x06';
    if (CONCAT11(DAT_20001712,DAT_20001711) != 0) {
      if ((DAT_200016ad & 0x7f) >> 6 != 0) {
        DAT_20001711 = 100;
        DAT_20001712 = 0;
      }
      if (CONCAT11(DAT_20001712,DAT_20001711) < 100) {
        uVar2 = CONCAT11(DAT_20001712,DAT_20001711) + 2 & 0xffff;
        DAT_20001711 = (undefined1)uVar2;
        DAT_20001712 = (undefined1)(uVar2 >> 8);
      }
    }
  }
  else {
    if ((((int)((int)((uint)DAT_200016c7 << 0x18) >> 0x10 | (uint)DAT_200016c6) < 1) && (10 < DAT_200016d9)) && (DAT_200016d8 == 0)) {
      if (DAT_200016d5 == '\0') {
        FUN_0800a164(0);
        DAT_200016d5 = '\x06';
      }
      else {
        DAT_200016d5 = DAT_200016d5 + -1;
      }
    }
    else if ((((int)((int)((uint)DAT_200016c7 << 0x18) >> 0x10 | (uint)DAT_200016c6) < 1) && (iVar1 = FUN_0800b1e0(), iVar1 == 0)) &&
            (DAT_200016d8 == 0)) {
      if (DAT_200016d5 == '\0') {
        FUN_0800a164(0);
        DAT_200016d5 = '\x06';
      }
      else {
        DAT_200016d5 = DAT_200016d5 + -1;
      }
    }
    else {
      DAT_200016d5 = '\x06';
    }
    if ((CONCAT11(DAT_20001712,DAT_20001711) != 0) && ((DAT_200016ad & 0x7f) >> 6 == 0)) {
      if (CONCAT11(DAT_20001712,DAT_20001711) == 1) {
        FUN_080095dc(DAT_20001e98,(uint)DAT_20001e9a * 0x19,(DAT_20001ecc & 0x7f) << 1,(uint)DAT_20001ece * 100);
      }
      uVar2 = CONCAT11(DAT_20001712,DAT_20001711) - 1 & 0xffff;
      DAT_20001711 = (undefined1)uVar2;
      DAT_20001712 = (undefined1)(uVar2 >> 8);
    }
    DAT_200016d4 = '\x18';
    DAT_200016dd = 0;
  }
  if (DAT_200016cd != '\0') {
    if ((DAT_200016d7 < 0xb) || (DAT_200016d6 != 0)) {
      iVar1 = FUN_0800b128();
      if (((iVar1 == 0) || (0x17 < CONCAT11(DAT_200016d3,DAT_200016d2))) && (DAT_200016d6 == 0)) {
        if (DAT_200016d1 == '\0') {
          FUN_0800a154(0);
          FUN_0800bbc4(10);
          DAT_200016d1 = '\x06';
        }
        else {
          DAT_200016d1 = DAT_200016d1 + -1;
        }
      }
      else {
        DAT_200016d1 = '\x12';
        DAT_200016af = (DAT_200016af & 0xdf) + 0x20;
      }
    }
    else if (DAT_200016d1 == '\0') {
      FUN_0800a154(0);
      FUN_0800bbc4(10);
      DAT_200016d1 = '\x06';
    }
    else {
      DAT_200016d1 = DAT_200016d1 + -1;
    }
    if (DAT_20000478 < 100) {
      if (CONCAT11(DAT_200016d3,DAT_200016d2) < 0x54) {
        uVar2 = CONCAT11(DAT_200016d3,DAT_200016d2) + 0x3c & 0xffff;
        DAT_200016d2 = (undefined1)uVar2;
        DAT_200016d3 = (undefined1)(uVar2 >> 8);
      }
    }
    else if (DAT_20000478 < 200) {
      if (CONCAT11(DAT_200016d3,DAT_200016d2) < 0x22) {
        uVar2 = CONCAT11(DAT_200016d3,DAT_200016d2) + 10 & 0xffff;
        DAT_200016d2 = (undefined1)uVar2;
        DAT_200016d3 = (undefined1)(uVar2 >> 8);
      }
    }
    else if (DAT_20000478 < 300) {
      if (CONCAT11(DAT_200016d3,DAT_200016d2) < 0x18) {
        uVar2 = CONCAT11(DAT_200016d3,DAT_200016d2) + 1 & 0xffff;
        DAT_200016d2 = (undefined1)uVar2;
        DAT_200016d3 = (undefined1)(uVar2 >> 8);
      }
    }
    else if (CONCAT11(DAT_200016d3,DAT_200016d2) < 0x19) {
      if (5 < CONCAT11(DAT_200016d3,DAT_200016d2)) {
        uVar2 = CONCAT11(DAT_200016d3,DAT_200016d2) - 3 & 0xffff;
        DAT_200016d2 = (undefined1)uVar2;
        DAT_200016d3 = (undefined1)(uVar2 >> 8);
      }
    }
    else {
      DAT_200016d2 = 0x18;
      DAT_200016d3 = 0;
    }
    DAT_200016d0 = '\0';
    DAT_200016ce = 1;
    goto LAB_0800b850;
  }
  if ((DAT_200016ce == '\0') && (DAT_200016c8 != 0)) {
    FUN_0800f308();
    FUN_0800a2b8();
    DAT_200016d8 = 1;
    DAT_200016d9 = 1;
    DAT_200016d6 = 1;
    DAT_200016d7 = 1;
    DAT_200016d0 = '\x06';
    DAT_200016dc = 0;
    DAT_200016e1 = 0;
    DAT_200016e2 = 0;
  }
  if ((DAT_200016ce == '\x01') && (DAT_200016c8 == 0)) {
    DAT_200016bb = DAT_200016bb & 0xef;
  }
  DAT_200016ce = DAT_200016c8;
  if ((DAT_200016d6 < 0xb) || (DAT_200016d7 != 0)) {
    iVar1 = FUN_0800b184();
    if (iVar1 != 0) {
      if ('\0' < DAT_200016da) {
        FUN_0800a154(1);
        DAT_200016da = '\0';
        FUN_0800bbc4(4);
        DAT_200016f2 = 1;
        goto LAB_0800b81a;
      }
    }
    iVar1 = FUN_0800b184();
    if ((iVar1 != 0) && (DAT_200016d0 == '\x05')) {
      FUN_0800a154(1);
      FUN_0800bbc4(4);
      DAT_200016f2 = 1;
    }
  }
  else {
    FUN_0800a154(1);
    DAT_200016f2 = 1;
  }
LAB_0800b81a:
  DAT_200016af = (DAT_200016c8 & 1) << 5 | DAT_200016af & 0xdf;
  DAT_200016d1 = '\x18';
  if (DAT_200016d0 != '\0') {
    DAT_200016d0 = DAT_200016d0 + -1;
  }
LAB_0800b850:
  if (DAT_200016d9 != 0) {
    DAT_200016d9 = DAT_200016d9 - 1;
  }
  if (DAT_200016d8 != 0) {
    DAT_200016d8 = DAT_200016d8 - 1;
  }
  if (DAT_200016d7 != 0) {
    DAT_200016d7 = DAT_200016d7 - 1;
  }
  if (DAT_200016d6 != 0) {
    DAT_200016d6 = DAT_200016d6 - 1;
  }
  return;
}



/* ==== 0800b8e0 FUN_0800b8e0 ==== */

void FUN_0800b8e0(void)

{
  undefined4 local_8;
  
  local_8 = 0xaaaaaaaa;
  FUN_08010036(0x8500bf1,4,&local_8);
  DAT_200028ed = 1;
  return;
}



/* ==== 0800b908 FUN_0800b908 ==== */

void FUN_0800b908(void)

{
  DAT_20001e88 = 0;
  DAT_20001e8a = 0x46;
  DAT_20001e8b = 10;
  DAT_20001e8c = 0xe2;
  DAT_20001e8d = 9;
  DAT_20001e8e = 0x78;
  DAT_20001e8f = 10;
  DAT_20001e90 = 0x9e;
  DAT_20001e91 = 0xc;
  DAT_20001e92 = 2;
  DAT_20001e93 = 0xd;
  DAT_20001e94 = 0xd6;
  DAT_20001e95 = 0xb;
  DAT_20001e96 = 0x14;
  DAT_20001e98 = 100;
  DAT_20001e99 = 0;
  DAT_20001e9a = 1;
  DAT_20001e9c = 1;
  DAT_20001e9e = 0xde;
  DAT_20001e9f = 0xd;
  DAT_20001ea0 = 0xfc;
  DAT_20001ea1 = 0xd;
  DAT_20001ea2 = 0x34;
  DAT_20001ea3 = 0xd;
  DAT_20001ea4 = 1;
  DAT_20001ea6 = 200;
  DAT_20001ea7 = 10;
  DAT_20001ea8 = 0xa0;
  DAT_20001ea9 = 10;
  DAT_20001eaa = 0xaa;
  DAT_20001eab = 10;
  DAT_20001eac = 0x46;
  DAT_20001ead = 10;
  DAT_20001eae = 0xe2;
  DAT_20001eaf = 9;
  DAT_20001eb0 = 0x46;
  DAT_20001eb1 = 10;
  DAT_20001eb2 = 1;
  DAT_20001eb4 = 2;
  DAT_20001eb5 = 0xd;
  DAT_20001eb6 = 0x34;
  DAT_20001eb7 = 0xd;
  DAT_20001eb8 = 0x9e;
  DAT_20001eb9 = 0xc;
  DAT_20001eba = 0xd0;
  DAT_20001ebb = 0xc;
  DAT_20001ebc = 2;
  DAT_20001ebd = 0xd;
  DAT_20001ebe = 0x9e;
  DAT_20001ebf = 0xc;
  DAT_20001ec0 = 1;
  DAT_20001ec2 = 0x2d;
  DAT_20001ec3 = 0;
  DAT_20001ec4 = 0x37;
  DAT_20001ec5 = 0;
  DAT_20001ec6 = 0x14;
  DAT_20001ec8 = 1;
  DAT_20001eca = 0xb;
  DAT_20001ecb = 0;
  DAT_20001ecc = 0xc;
  DAT_20001ecd = 0;
  DAT_20001ece = 10;
  DAT_20001ed0 = 1;
  DAT_20001ed2 = 0xc2;
  DAT_20001ed3 = 0x19;
  DAT_20001ed4 = 0x70;
  DAT_20001ed5 = 0x17;
  DAT_20001ed6 = 100;
  DAT_20001ed7 = 0x1a;
  DAT_20001ed8 = 0x50;
  DAT_20001eda = 1;
  DAT_20001edc = 0x20;
  DAT_20001edd = 0x21;
  DAT_20001ede = 0x34;
  DAT_20001edf = 0x21;
  DAT_20001ee0 = 0x40;
  DAT_20001ee1 = 0x1f;
  DAT_20001ee2 = 10;
  DAT_20001ee4 = 1;
  DAT_20001ee6 = 0xf0;
  DAT_20001ee7 = 10;
  DAT_20001ee8 = 0xc4;
  DAT_20001ee9 = 9;
  DAT_20001eea = 0xb8;
  DAT_20001eeb = 0xb;
  DAT_20001eec = 0x50;
  DAT_20001eee = 1;
  DAT_20001ef0 = 0x90;
  DAT_20001ef1 = 0x10;
  DAT_20001ef2 = 0x9a;
  DAT_20001ef3 = 0x10;
  DAT_20001ef4 = 0x36;
  DAT_20001ef5 = 0x10;
  DAT_20001ef6 = 0x50;
  DAT_20001ef8 = 0xd8;
  DAT_20001ef9 = 0xe;
  DAT_20001efa = 0x32;
  DAT_20001efb = 0;
  DAT_20001efc = 0xf0;
  DAT_20001efd = 0x20;
  DAT_20001efe = 100;
  DAT_20001eff = 0;
  DAT_20001f00 = 10;
  DAT_20001f02 = 0xc4;
  DAT_20001f03 = 9;
  DAT_20001f04 = 1;
  DAT_20001f05 = 0;
  return;
}



/* ==== 0800bb40 FUN_0800bb40 ==== */

void FUN_0800bb40(void)

{
  int iVar1;
  int iVar2;
  
  DAT_20000426 = DAT_2000041e;
  iVar2 = ((uint)DAT_2000041f << 0xc | (uint)DAT_20000420 << 4 | (int)(uint)DAT_20000421 >> 4) * 1000;
  iVar1 = iVar2 >> 0x14;
  DAT_20000428 = (short)iVar1;
  DAT_2000042a = (short)((int)(((DAT_20000421 & 0xf) << 0x10 | (uint)DAT_20000422 << 8 | (uint)DAT_20000423) * 2000) >> 0x14) + -500;
  DAT_200016c1 = (char)DAT_2000042a;
  DAT_200016c2 = (char)((ushort)DAT_2000042a >> 8);
  DAT_200016c3 = (char)iVar1;
  DAT_200016c4 = (char)(iVar2 >> 0x1c);
  return;
}



/* ==== 0800bbc0 FUN_0800bbc0 ==== */

undefined4 FUN_0800bbc0(void)

{
  return 0;
}



/* ==== 0800bbc4 FUN_0800bbc4 ==== */

void FUN_0800bbc4(undefined1 param_1)

{
  DAT_20001d9f = param_1;
  return;
}



/* ==== 0800bbd0 FUN_0800bbd0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800bbd0(int param_1)

{
  undefined1 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined4 uVar4;
  uint uVar5;
  
  uVar1 = DAT_20001d0a;
  if (param_1 < 0xfe) {
    FUN_080033c4(0x1451090,&DAT_20001cdc);
    uVar1 = (undefined1)param_1;
    DAT_20001ce4 = uVar1;
    uVar4 = FUN_08007e48();
    FUN_080033c4(uVar4,&DAT_20001ce0);
    DAT_20001ce5 = FUN_080033a2(&DAT_20002094);
    uVar2 = FUN_0800344e(DAT_2000046e,10);
    DAT_20001ce6 = (undefined1)uVar2;
    DAT_20001ce7 = (undefined1)((ushort)uVar2 >> 8);
    uVar2 = FUN_0800344e(DAT_20000470,10);
    DAT_20001ce8 = (undefined1)uVar2;
    DAT_20001ce9 = (undefined1)((ushort)uVar2 >> 8);
    DAT_20001cea = DAT_200016fd;
    uVar3 = FUN_0800343a(DAT_200003c0 + -0x1441c,10);
    if (0xff < uVar3) {
      uVar3 = 0xff;
    }
    DAT_20001ceb = (undefined1)uVar3;
    DAT_20001cee = FUN_0800e674(_DAT_200016bd);
    DAT_20001cef = FUN_0800e674(_DAT_200016bf);
    DAT_20001cf0 = FUN_0800e674(_DAT_20001677);
    DAT_20001cf1 = FUN_0800e674(_DAT_20001679);
    uVar2 = FUN_0800344e(DAT_20000478,10);
    DAT_20001cf2 = (undefined1)uVar2;
    DAT_20001cf3 = (undefined1)((ushort)uVar2 >> 8);
    uVar2 = FUN_0800343a(DAT_20000474,10);
    DAT_20001cf4 = (undefined1)uVar2;
    DAT_20001cf5 = (undefined1)((ushort)uVar2 >> 8);
    DAT_20001cf6 = (undefined1)_DAT_20001683;
    DAT_20001cf7 = (undefined1)((ushort)_DAT_20001683 >> 8);
    DAT_20001cf8 = (undefined1)_DAT_20001686;
    DAT_20001cf9 = (undefined1)((ushort)_DAT_20001686 >> 8);
    DAT_20001cfa = (undefined1)(undefined2)DAT_200002f4;
    DAT_20001cfb = (undefined1)((ushort)(undefined2)DAT_200002f4 >> 8);
    FUN_080032e0(&DAT_20001cfc,&DAT_200016ad,5);
    DAT_20001d01 = DAT_200016bb;
    DAT_20001d02 = DAT_200016bc;
    _DAT_20001688 = FUN_080033a2(&DAT_20002098);
    DAT_20001d03 = (undefined1)_DAT_20001688;
    DAT_20001d04 = (undefined1)((ushort)_DAT_20001688 >> 8);
    DAT_20001d05 = 0x18;
    DAT_20001d06 = 1;
    DAT_20001d07 = DAT_200016c5;
    DAT_20001d08 = FUN_0800344e(_DAT_200016c3,10);
    if ((param_1 != 0xef) && (param_1 != 0xf0)) {
      if (param_1 == 0x30) {
        DAT_20001d0a = 0x30;
        DAT_20001d0b = DAT_200016e9;
        DAT_20001d0c = DAT_20000686;
        DAT_20001d0d = (undefined1)DAT_200003e4;
        DAT_20001d0e = (undefined1)((uint)DAT_200003e4 >> 8);
        DAT_20001d0f = (undefined1)((uint)DAT_200003e4 >> 0x10);
        DAT_20001d10 = (undefined1)((uint)DAT_200003e4 >> 0x18);
        DAT_20001d11 = (undefined1)DAT_200003e0;
        uVar1 = DAT_20001d0a;
      }
      else if (param_1 == 0x31) {
        uVar4 = FUN_080033a2(&DAT_20001ce0);
        FUN_080033c4(uVar4,&DAT_200016f9);
        DAT_20001d0a = 0x31;
        DAT_20001d0b = DAT_200016de;
        DAT_20001d0c = DAT_200016fe;
        DAT_20001d0d = DAT_200016f3;
        DAT_20001d0e = DAT_200016f4;
        uVar1 = DAT_20001d0a;
      }
      else if (param_1 == 1) {
        DAT_20001d0a = 1;
        DAT_20001d0b = DAT_200016f1;
        uVar1 = DAT_20001d0a;
      }
      else {
        DAT_20001d0a = 0;
        for (uVar5 = 0; uVar1 = DAT_20001d0a, uVar5 < 0xd; uVar5 = uVar5 + 1 & 0xff) {
          (&DAT_20001d0b)[uVar5] = 0;
        }
      }
    }
  }
  DAT_20001d0a = uVar1;
  return;
}



/* ==== 0800bebc FUN_0800bebc ==== */

undefined4 FUN_0800bebc(int param_1)

{
  short extraout_r1;
  uint uVar1;
  
  if (param_1 < 500) {
    FUN_0800344e(((uint)DAT_20000514 - param_1) + 999,500);
    FUN_0800c650(extraout_r1 * 0x40 + 0x40,&DAT_20001dd8,0x40);
    for (uVar1 = 0; uVar1 < 0x40; uVar1 = uVar1 + 1 & 0xff) {
      if ((&DAT_20001dd8)[uVar1] != '\0') {
        return 1;
      }
    }
  }
  else {
    FUN_0800339a(&DAT_20001dd8,0x40);
  }
  return 0;
}



/* ==== 0800bf1c FUN_0800bf1c ==== */

void FUN_0800bf1c(void)

{
  uint uVar1;
  
  DAT_20001d6b = 0xff;
  for (uVar1 = 0; uVar1 < 8; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_20001aa4)[uVar1 * 0x40] = 0xff;
  }
  return;
}



/* ==== 0800bf44 FUN_0800bf44 ==== */

void FUN_0800bf44(void)

{
  DAT_2000040a = 0xa5;
  return;
}



/* ==== 0800bf50 FUN_0800bf50 ==== */

void FUN_0800bf50(void)

{
  int iVar1;
  short extraout_r1;
  undefined2 extraout_r1_00;
  
  FUN_0800344e(DAT_20000514,500);
  DAT_20000418 = DAT_20000418 + 1;
  if (DAT_20001d1d == '\0') {
    if (DAT_20001d9f == '\0') {
      if (DAT_2000040a == -0x5b) {
        DAT_2000040a = '\0';
        DAT_20001d1e = -0x5b;
        DAT_20001d1d = '\x01';
      }
    }
    else {
      DAT_20001d1e = '0';
      FUN_0800bbd0(DAT_20001d9f);
      FUN_080032e0(&DAT_20001d2b,&DAT_20001cdc,0x40);
      DAT_20001d1d = '\x01';
      DAT_20001d9f = '\0';
    }
  }
  else if (DAT_20001d1e == '0') {
    iVar1 = FUN_0800c688(extraout_r1 * 0x40 + 0x40,&DAT_20001d2b,0x40);
    if (iVar1 == 0) {
      DAT_20001d1e = '\0';
      DAT_20001d1d = '\0';
    }
    else {
      FUN_0800344e(extraout_r1 + 1,500);
      DAT_20001d1e = '1';
      DAT_20000514 = extraout_r1_00;
    }
  }
  else if (DAT_20001d1e == '1') {
    FUN_0800c688(0,&DAT_20000514,2);
    DAT_20001d1e = '\0';
    DAT_20001d1d = '\0';
  }
  else if (DAT_20001d1e == -0x5b) {
    if (DAT_2000040c < 0x200) {
      FUN_0800339a(&DAT_20001d2b,0x40);
      FUN_0800c688((DAT_2000040c & 0x3ff) << 6,&DAT_20001d2b,0x40);
      DAT_2000040c = DAT_2000040c + 1;
    }
    else {
      DAT_2000040c = 0;
      DAT_20001d1e = '\0';
      DAT_20001d1d = '\0';
      DAT_20000514 = 0;
    }
  }
  return;
}



/* ==== 0800c084 FUN_0800c084 ==== */

int FUN_0800c084(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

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
      iVar1 = FUN_08007bdc(uVar3);
      if (iVar1 == 0) {
        iVar2 = iVar2 + 0x1e13380;
      }
      else {
        iVar2 = iVar2 + 0x1e28500;
      }
    }
    for (uVar3 = 0; uVar3 < (param_2 - 1U & 0xff); uVar3 = uVar3 + 1 & 0xffff) {
      iVar2 = (uint)(byte)(&DAT_0801016c)[uVar3] * 0x15180 + iVar2;
      iVar1 = FUN_08007bdc(param_1);
      if ((iVar1 != 0) && (uVar3 == 1)) {
        iVar2 = iVar2 + 0x15180;
      }
    }
    param_6 = param_5 * 0x3c + param_4 * 0xe10 + (param_3 + -1) * 0x15180 + iVar2 + param_6;
  }
  return param_6;
}



/* ==== 0800c128 FUN_0800c128 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800c128(undefined1 *param_1)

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
  
  uVar5 = FUN_080033a2(&DAT_20001ddc);
  FUN_0800e2c8(&local_2c,uVar5);
  local_18 = local_28;
  uVar2 = local_18;
  local_1c = local_2c;
  uVar1 = local_1c;
  local_18._3_1_ = (undefined1)((uint)local_28 >> 0x18);
  DAT_20001a2b = local_18._3_1_;
  local_18._2_1_ = (undefined1)((uint)local_28 >> 0x10);
  DAT_20001a2c = local_18._2_1_;
  local_18._1_1_ = (undefined1)((uint)local_28 >> 8);
  DAT_20001a2d = local_18._1_1_;
  local_1c._3_1_ = (undefined1)((uint)local_2c >> 0x18);
  DAT_20001a2e = local_1c._3_1_;
  local_1c._2_1_ = (undefined1)((uint)local_2c >> 0x10);
  DAT_20001a2f = local_1c._2_1_;
  local_1c._1_1_ = (undefined1)((uint)local_2c >> 8);
  DAT_20001a30 = local_1c._1_1_;
  *param_1 = local_18._3_1_;
  param_1[1] = DAT_20001a2c;
  param_1[2] = DAT_20001a2d;
  param_1[3] = DAT_20001a2e;
  param_1[4] = DAT_20001a2f;
  param_1[5] = DAT_20001a30;
  param_1[6] = DAT_20001de1;
  param_1[7] = (char)((ushort)_DAT_20001de2 >> 8);
  param_1[8] = DAT_20001de2;
  param_1[9] = (char)((ushort)_DAT_20001de4 >> 8);
  param_1[10] = DAT_20001de4;
  param_1[0xb] = DAT_20001de6;
  sVar4 = (DAT_20001dea + 0x111) * 10;
  param_1[0xc] = (char)((ushort)sVar4 >> 8);
  param_1[0xd] = (char)sVar4;
  sVar4 = (DAT_20001deb + 0x111) * 10;
  param_1[0xe] = (char)((ushort)sVar4 >> 8);
  param_1[0xf] = (char)sVar4;
  sVar4 = (DAT_20001dec + 0x111) * 10;
  param_1[0x10] = (char)((ushort)sVar4 >> 8);
  param_1[0x11] = (char)sVar4;
  sVar4 = (DAT_20001ded + 0x111) * 10;
  param_1[0x12] = (char)((ushort)sVar4 >> 8);
  param_1[0x13] = (char)sVar4;
  param_1[0x14] = DAT_20001def;
  param_1[0x15] = DAT_20001dee;
  param_1[0x16] = (char)((ushort)_DAT_20001df0 >> 8);
  param_1[0x17] = DAT_20001df0;
  local_1c = uVar1;
  local_18 = uVar2;
  FUN_0800344e(_DAT_20001df2,10,DAT_20001df3,DAT_20001df2,uVar5);
  param_1[0x18] = extraout_var;
  uVar3 = FUN_0800344e(_DAT_20001df2,10);
  param_1[0x19] = uVar3;
  FUN_0800344e(_DAT_20001df6,10);
  param_1[0x1a] = extraout_var_00;
  uVar3 = FUN_0800344e(_DAT_20001df6,10);
  param_1[0x1b] = uVar3;
  param_1[0x1c] = DAT_20001df8;
  param_1[0x1d] = DAT_20001df9;
  param_1[0x1e] = DAT_20001dfc;
  param_1[0x1f] = DAT_20001dfd;
  param_1[0x20] = DAT_20001dfe;
  param_1[0x21] = DAT_20001dfa;
  param_1[0x22] = DAT_20001e00;
  param_1[0x23] = DAT_20001dff;
  iVar6 = (uint)(DAT_20001e01 >> 4) * 10 + (DAT_20001e01 & 0xf) + (DAT_20001e02 & 0xf) * 100 +
          ((int)(uint)CONCAT11(DAT_20001e02,DAT_20001e01) >> 0xc) * 1000;
  param_1[0x24] = (char)((uint)iVar6 >> 8);
  param_1[0x25] = (char)iVar6;
  param_1[0x26] = DAT_20001e03;
  param_1[0x27] = DAT_20001e04;
  param_1[0x28] = DAT_20001e07;
  param_1[0x29] = DAT_20001e08;
  param_1[0x2a] = DAT_20001e09;
  param_1[0x2b] = DAT_20001e0a;
  param_1[0x2c] = DAT_20001e0b;
  param_1[0x2d] = DAT_20001e0c;
  param_1[0x2e] = DAT_20001e0d;
  param_1[0x2f] = DAT_20001de0;
  return;
}



/* ==== 0800c414 FUN_0800c414 ==== */

undefined4 FUN_0800c414(int param_1,int param_2,int param_3)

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
  FUN_08007c18(1,6);
  FUN_0800e64a(DAT_2000051c);
  for (uVar4 = 0; uVar4 < 4; uVar4 = uVar4 + 1 & 0xff) {
    FUN_08008058(*(undefined1 *)(local_20 * 4 + 0x8010516 + uVar4),(undefined1)DAT_2000051c);
  }
  for (uVar4 = 0; (int)uVar4 < param_3; uVar4 = uVar4 + 1 & 0xff) {
    uVar2 = FUN_08008058(0xff,(undefined1)DAT_2000051c);
    local_40[uVar4] = uVar2;
  }
  FUN_0800e64a(DAT_2000051c);
  FUN_08007e14(1,6);
  FUN_0800e64a((DAT_2000051c & 0x7fff) << 1);
  uVar4 = 0;
  while( true ) {
    if ((int)(((uint)(param_3 >> 0x1f) >> 0x1d) + param_3) >> 3 <= (int)uVar4) {
      return 1;
    }
    uVar2 = auStack_3a[uVar4 * 8];
    uVar1 = auStack_3a[uVar4 * 8 + 1];
    uVar3 = FUN_0800c5f8(local_40 + uVar4 * 8);
    if (CONCAT11(uVar2,uVar1) != uVar3) break;
    for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1 & 0xffff) {
      *(undefined1 *)(param_2 + uVar4 * 8 + uVar3) = local_40[uVar4 * 8 + uVar3];
    }
    uVar4 = uVar4 + 1 & 0xffff;
  }
  return 0;
}



/* ==== 0800c4f4 FUN_0800c4f4 ==== */

undefined4 FUN_0800c4f4(int param_1,undefined1 *param_2,int param_3)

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
      uVar1 = FUN_0800c5f8(param_2 + uVar3 * 8);
      param_2[uVar3 * 8 + 6] = (char)((ushort)uVar1 >> 8);
      param_2[uVar3 * 8 + 7] = (char)uVar1;
      for (uVar2 = 0; uVar2 < 8; uVar2 = uVar2 + 1 & 0xff) {
        local_40[local_44 * 8 + uVar2] = param_2[uVar3 * 8 + uVar2];
      }
    }
  }
  FUN_08007c18(1,6);
  FUN_0800e64a((DAT_2000051c & 0x7fff) << 1);
  for (uVar3 = 0; uVar3 < 4; uVar3 = uVar3 + 1 & 0xff) {
    FUN_08008058(*(undefined1 *)(local_20 * 4 + 0x8010516 + uVar3),(undefined1)DAT_2000051c);
    FUN_0800e64a(DAT_2000051c);
  }
  for (uVar3 = 0; (int)uVar3 < param_3; uVar3 = uVar3 + 1 & 0xff) {
    FUN_08008058(local_40[uVar3],(undefined1)DAT_2000051c);
    FUN_0800e64a(DAT_2000051c);
  }
  FUN_0800e64a(DAT_2000051c);
  FUN_08007e14(1,6);
  FUN_0800e64a((DAT_2000051c & 0x7fff) << 1);
  return 0;
}



/* ==== 0800c5f8 FUN_0800c5f8 ==== */

void FUN_0800c5f8(int param_1)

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



/* ==== 0800c63c FUN_0800c63c ==== */

void FUN_0800c63c(void)

{
  FUN_080068ba(0,2,&DAT_20000514,6);
  return;
}



/* ==== 0800c650 FUN_0800c650 ==== */

undefined4 FUN_0800c650(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (((param_1 < 0x7d41) && (-1 < param_1)) && (param_3 < 0x41)) {
    uVar1 = FUN_080068ba(param_1,2,param_2,param_3,param_4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c684 FUN_0800c684 ==== */

void FUN_0800c684(void)

{
  return;
}



/* ==== 0800c688 FUN_0800c688 ==== */

undefined4 FUN_0800c688(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (((param_1 < 0x7d41) && (-1 < param_1)) && (param_3 < 0x41)) {
    uVar1 = FUN_08006984(param_1,2,param_2,param_3,param_4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c6bc FUN_0800c6bc ==== */

undefined2 FUN_0800c6bc(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  uVar1 = FUN_080083cc(*param_1,param_1[1],param_3,param_4,param_4);
  uVar2 = FUN_080083cc(param_1[2],param_1[3]);
  return CONCAT11(uVar1,uVar2);
}



/* ==== 0800c6ec FUN_0800c6ec ==== */

int FUN_0800c6ec(uint param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int extraout_r1;
  int extraout_r1_00;
  int local_20;
  
  local_20 = 0x1e;
  if (param_1 < 56000) {
    local_20 = FUN_0800344e(DAT_2000026c,100);
  }
  else if (param_1 < 86000) {
    FUN_0800343a(param_1 - 56000,2000);
    iVar2 = FUN_0800343a(param_1 - 56000,2000);
    iVar3 = FUN_0800344e((&DAT_2000026c)[iVar2],100);
    iVar2 = FUN_0800344e((&DAT_2000026c)[iVar2 + 1],100);
    FUN_0800344e((2000 - extraout_r1) * iVar3 + extraout_r1 * iVar2,2000);
  }
  else {
    local_20 = FUN_0800344e(DAT_200002a8,100);
  }
  iVar2 = FUN_0800344e(local_20 * param_2,100);
  param_1 = param_1 - iVar2;
  if (param_1 < 56000) {
    sVar1 = FUN_0800344e(DAT_2000026c,100);
    iVar2 = (int)sVar1;
  }
  else if (param_1 < 86000) {
    FUN_0800343a(param_1 - 56000,2000);
    iVar2 = FUN_0800343a(param_1 - 56000,2000);
    iVar3 = FUN_0800344e((&DAT_2000026c)[iVar2],100);
    iVar2 = FUN_0800344e((&DAT_2000026c)[iVar2 + 1],100);
    sVar1 = FUN_0800344e((2000 - extraout_r1_00) * iVar3 + extraout_r1_00 * iVar2,2000);
    iVar2 = (int)sVar1;
  }
  else {
    sVar1 = FUN_0800344e(DAT_200002a8,100);
    iVar2 = (int)sVar1;
  }
  return iVar2;
}



/* ==== 0800c818 FUN_0800c818 ==== */

int FUN_0800c818(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = FUN_0800344e(param_1 * 10000,0xfff - param_1,param_1 * 10000,param_4,param_4);
  for (uVar2 = 0; (uVar2 < 0x92 && (uVar1 <= (uint)(&DAT_08010178)[uVar2])); uVar2 = uVar2 + 1 & 0xff) {
  }
  return uVar2 - 0x28;
}



/* ==== 0800c85c FUN_0800c85c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800c85c(void)

{
  undefined4 uVar1;
  
  if (_DAT_0803b000 == 0x145b5fad) {
    uVar1 = 1;
  }
  else {
    if (_DAT_0803b000 != -1) {
      FUN_0800c884();
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c884 FUN_0800c884 ==== */

void FUN_0800c884(void)

{
  FUN_0800ff8e(&DAT_0803b000);
  return;
}



/* ==== 0800c894 FUN_0800c894 ==== */

void FUN_0800c894(void)

{
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  local_18 = 0x145b5fad;
  uStack_14 = 0xffffffff;
  uStack_10 = 0xffffffff;
  FUN_0800ffdc(&DAT_0803b000,4,&local_18,(int)register0x00000054 + -0xc);
  return;
}



/* ==== 0800c8b8 FUN_0800c8b8 ==== */

void FUN_0800c8b8(void)

{
  DAT_20000540 = DAT_20000540 + 1;
  return;
}



/* ==== 0800c8c8 FUN_0800c8c8 ==== */

void FUN_0800c8c8(void)

{
  DAT_20000544 = DAT_20000544 + 1;
  return;
}



/* ==== 0800c8d8 FUN_0800c8d8 ==== */

void FUN_0800c8d8(void)

{
  DAT_20000548 = DAT_20000548 + 1;
  return;
}



/* ==== 0800c8e8 FUN_0800c8e8 ==== */

void FUN_0800c8e8(void)

{
  DAT_2000054c = DAT_2000054c + 1;
  return;
}



/* ==== 0800c8f8 FUN_0800c8f8 ==== */

void FUN_0800c8f8(void)

{
  DAT_20000550 = DAT_20000550 + 1;
  return;
}



/* ==== 0800c908 FUN_0800c908 ==== */

void FUN_0800c908(void)

{
  DAT_20000554 = DAT_20000554 + 1;
  return;
}



/* ==== 0800c918 FUN_0800c918 ==== */

void FUN_0800c918(void)

{
  DAT_20000558 = DAT_20000558 + 1;
  return;
}



/* ==== 0800c928 FUN_0800c928 ==== */

void FUN_0800c928(void)

{
  DAT_2000055c = DAT_2000055c + 1;
  return;
}



/* ==== 0800c938 vec1_0800c938 ==== */

void vec1_0800c938(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080071f4(1);
  cVar2 = FUN_080071f4(0x21);
  if (cVar1 != '\0') {
    FUN_08006c30(1);
    FUN_0800c8b8();
    DAT_20000686 = DAT_20000686 | 4;
  }
  if (cVar2 != '\0') {
    FUN_08006c30(0x21);
    FUN_0800c8f8();
  }
  return;
}



/* ==== 0800c980 vec2_0800c980 ==== */

void vec2_0800c980(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080071f4(2);
  cVar2 = FUN_080071f4(0x22);
  if (cVar1 != '\0') {
    FUN_08006c30(2);
    FUN_0800c8c8();
    DAT_20000686 = DAT_20000686 | 8;
  }
  if (cVar2 != '\0') {
    FUN_08006c30(0x22);
    FUN_0800c908();
  }
  return;
}



/* ==== 0800c9c8 vec3_0800c9c8 ==== */

void vec3_0800c9c8(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080071f4(3);
  cVar2 = FUN_080071f4(0x23);
  if (cVar1 != '\0') {
    FUN_08006c30(3);
    FUN_0800c8d8();
    DAT_20000686 = DAT_20000686 | 0x20;
  }
  if (cVar2 != '\0') {
    FUN_08006c30(0x23);
    FUN_0800c918();
    DAT_20000686 = DAT_20000686 | 0x10;
  }
  return;
}



/* ==== 0800ca1c vec4_0800ca1c ==== */

void vec4_0800ca1c(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080071f4(4);
  cVar2 = FUN_080071f4(0x24);
  if (cVar1 != '\0') {
    FUN_08006c30(4);
    FUN_0800c8e8();
  }
  if (cVar2 != '\0') {
    FUN_08006c30(0x24);
    FUN_0800c928();
  }
  return;
}



/* ==== 0800ca54 FUN_0800ca54 ==== */

void FUN_0800ca54(void)

{
  FUN_08007c44(0,3);
  return;
}



/* ==== 0800ca62 FUN_0800ca62 ==== */

void FUN_0800ca62(void)

{
  FUN_0800680e(1);
  return;
}



/* ==== 0800ca6c FUN_0800ca6c ==== */

void FUN_0800ca6c(void)

{
  FUN_0800680e(0);
  return;
}



/* ==== 0800ca76 FUN_0800ca76 ==== */

uint FUN_0800ca76(uint param_1)

{
  return (~((param_1 & 0xf) + ((param_1 & 0xff) >> 4) + ((param_1 & 0xfff) >> 8)) + 1 & 0xff) * 0x1000 + (param_1 & 0xfff) & 0xffff;
}



/* ==== 0800caac FUN_0800caac ==== */

void FUN_0800caac(void)

{
  int iVar1;
  
  iVar1 = FUN_0800dbf8(&DAT_2000074c,"thread_entry1",&LAB_0800e69c_1,1,&DAT_200007c4,0x400,6,10);
  if (iVar1 == 0) {
    FUN_0800dcb0(&DAT_2000074c);
  }
  iVar1 = FUN_0800dbf8(&DAT_20000bc4,"thread_entry2",&LAB_0800e6b4_1,2,&DAT_20000c3c,0x400,5,10);
  if (iVar1 == 0) {
    FUN_0800dcb0(&DAT_20000bc4);
  }
  iVar1 = FUN_0800dbf8(&DAT_2000103c,"thread_entry3",&LAB_0800e718_1,3,&DAT_200010b4,0x100,5,10);
  if (iVar1 == 0) {
    FUN_0800dcb0(&DAT_2000103c);
  }
  iVar1 = FUN_0800dbf8(&DAT_200011b4,"thread_entry4",&LAB_0800e72e_1,3,&DAT_2000122c,0x400,5,10);
  if (iVar1 == 0) {
    FUN_0800dcb0(&DAT_200011b4);
  }
  DAT_200028ec = 0;
  FUN_0800dbbc(0x800cc1d);
  FUN_0800ced4();
  FUN_08007e14(2,9);
  switchD_080047e2::caseD_17();
  FUN_08003b9a();
  FUN_0800e044();
  FUN_0800a4a4();
  FUN_08009400();
  FUN_0800ca54();
  FUN_08003f78();
  FUN_08007e14(2,8);
  do {
    FUN_0800da76(0xfa);
    FUN_08004304();
    FUN_0800a768();
  } while( true );
}



/* ==== 0800cc1c FUN_0800cc1c ==== */

void FUN_0800cc1c(void)

{
  if (DAT_20000200 == '\0') {
    FUN_0800acc0();
    DAT_20000200 = '\x01';
  }
  if (DAT_200028ed == '\x01') {
    FUN_080033c4(0,&DAT_20002084);
    FUN_0800cdb0();
    DataSynchronizationBarrier(0xf);
    DAT_e000ed0c = 0x5fa0004;
    DataSynchronizationBarrier(0xf);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (DAT_200003d4 == '\x01') {
    FUN_0800cf9c();
    DAT_200003d4 = '\0';
  }
  if (DAT_200016ee != '\0') {
    FUN_08009468();
    DAT_200016ee = '\0';
  }
  FUN_0800916c();
  return;
}



/* ==== 0800ccd0 FUN_0800ccd0 ==== */

void FUN_0800ccd0(void)

{
  FUN_0800d5fc();
  FUN_0800caac();
  return;
}



/* ==== 0800cce0 FUN_0800cce0 ==== */

bool FUN_0800cce0(int param_1)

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
  iVar5 = *(int *)(&DAT_20000458 + param_1 * 4);
  for (uVar2 = 0; uVar2 < 0x80; uVar2 = uVar2 + 1 & 0xffff) {
    uVar1 = FUN_080033a2(uVar2 * 4 + iVar5);
    bVar6 = CARRY4(uVar1,uVar3);
    uVar3 = uVar1 + uVar3;
    iVar4 = iVar4 + (uint)bVar6;
  }
  lVar7 = FUN_080033d4(iVar5 + 0x200);
  return lVar7 == CONCAT44(iVar4,uVar3);
}



/* ==== 0800cd28 FUN_0800cd28 ==== */

void FUN_0800cd28(void)

{
  FUN_080033c4(0x20220430,&DAT_20002084);
  FUN_0800b908();
  FUN_0800b284();
  FUN_0800ad4c();
  return;
}



/* ==== 0800cd48 FUN_0800cd48 ==== */

undefined4 FUN_0800cd48(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800cce0(0);
  if (iVar1 == 0) {
    iVar1 = FUN_0800cce0(1);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      func_0x0800cd78(1);
      uVar2 = 2;
    }
  }
  else {
    func_0x0800cd78(0);
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 0800cdb0 FUN_0800cdb0 ==== */

undefined4 FUN_0800cdb0(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_0800658a(0x850023c,&DAT_20001717,0x14);
  iVar1 = FUN_0800cce0(1);
  if (iVar1 == 0) {
    FUN_0800ce48(1);
    iVar1 = FUN_0800cce0(1);
    if (iVar1 == 0) {
      iVar1 = FUN_0800cce0(0);
      if (iVar1 == 0) {
        FUN_0800ce48(0);
        iVar1 = FUN_0800cce0(0);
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
      FUN_0800ce48(0);
      iVar1 = FUN_0800cce0(0);
      if (iVar1 == 0) {
        uVar2 = 2;
      }
      else {
        uVar2 = 3;
      }
    }
  }
  else {
    FUN_0800ce48(0);
    iVar1 = FUN_0800cce0(0);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      FUN_0800ce48(1);
      iVar1 = FUN_0800cce0(1);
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



/* ==== 0800ce48 FUN_0800ce48 ==== */

longlong FUN_0800ce48(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  uint local_20;
  
  DAT_20000454 = FUN_0800ff8e(*(undefined4 *)(&DAT_20000458 + param_1 * 4));
  DAT_20000454 = FUN_0800ff8e(*(int *)(&DAT_20000458 + param_1 * 4) + 0x200);
  FUN_0800340e(0,0,&DAT_20002088);
  local_20 = param_2;
  for (uVar2 = 0; uVar2 < 0x80; uVar2 = uVar2 + 1 & 0xffff) {
    lVar3 = FUN_080033d4(&DAT_20002088);
    uVar1 = FUN_080033a2(&DAT_20001e88 + uVar2 * 4);
    local_20 = (uint)(lVar3 + (ulonglong)uVar1);
    FUN_0800340e(local_20,(int)(lVar3 + (ulonglong)uVar1 >> 0x20),&DAT_20002088);
  }
  DAT_20000454 = FUN_0800ffdc(*(undefined4 *)(&DAT_20000458 + param_1 * 4),0x20c,&DAT_20001e88);
  return (ulonglong)local_20 << 0x20;
}



/* ==== 0800ced4 FUN_0800ced4 ==== */

void FUN_0800ced4(void)

{
  FUN_08007c44(2,6,4);
  FUN_08007c44(2,8,4);
  FUN_08007c44(2,9,4);
  FUN_08007c44(2,7,0);
  FUN_08007c44(2,5,0);
  FUN_08007c44(2,10,0);
  FUN_08007c44(2,10,0);
  return;
}



/* ==== 0800cf20 FUN_0800cf20 ==== */

void FUN_0800cf20(void)

{
  FUN_08007c18(2,6);
  FUN_08007c18(2,8);
  FUN_08007c18(2,9);
  FUN_08006790(1);
  FUN_080067e4(1);
  FUN_080067ba(0);
  if (DAT_200016de == '\0') {
    DAT_200016e5 = 0;
    DAT_200016e6 = 0;
    FUN_08007e70(1);
    FUN_08007f68();
    FUN_08007f1c(3);
  }
  DAT_200016e9 = 0;
  return;
}



/* ==== 0800cf7c FUN_0800cf7c ==== */

void FUN_0800cf7c(void)

{
  FUN_08007e14(2,6);
  FUN_08006790(0);
  FUN_080067e4(0);
  FUN_08007ef0();
  FUN_08007fc4();
  return;
}



/* ==== 0800cf9c FUN_0800cf9c ==== */

void FUN_0800cf9c(void)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int extraout_r1;
  short sVar5;
  short sVar6;
  short sVar7;
  bool bVar8;
  
  uVar3 = DAT_e000e010;
  DAT_e000e010 = uVar3 & 0xfffc;
  if (DAT_200016de == '\0') {
    iVar2 = FUN_0800abc0();
    if (iVar2 == 0) {
      uVar3 = DAT_e000e010;
      DAT_e000e010 = uVar3 | 3;
      return;
    }
  }
  else {
    iVar2 = FUN_0800ab80();
    if (iVar2 == 0) {
      uVar3 = DAT_e000e010;
      DAT_e000e010 = uVar3 | 3;
      return;
    }
  }
  FUN_08004880();
  FUN_08003c20();
  FUN_08009558();
  FUN_0800e188();
  FUN_0800cf20();
  FUN_0800ca62();
  DAT_20000686 = 0;
  DAT_200003e0 = 0;
  DAT_200003e4 = 0;
  sVar7 = 0;
  do {
    uVar1 = DAT_20000684;
    uVar3 = DAT_e000ed10;
    DAT_e000ed10 = uVar3 | 4;
    WaitForInterrupt();
    FUN_0800916c();
    uVar4 = (uint)DAT_200016e6;
    uVar3 = (uint)DAT_200016e5;
    sVar5 = ((ushort)(((uint)DAT_200016e6 << 0x18) >> 0x10) | (ushort)DAT_200016e5) + 1;
    DAT_200016e5 = (byte)sVar5;
    DAT_200016e6 = (byte)((ushort)sVar5 >> 8);
    if (0x294 < (int)((int)(uVar4 << 0x18) >> 0x10 | uVar3)) {
      sVar7 = ((ushort)(((uint)DAT_200016e8 << 0x18) >> 0x10) | (ushort)DAT_200016e7) + 1;
code_r0x0800d196:
      DAT_200016e6 = (byte)((ushort)sVar5 >> 8);
      DAT_200016e5 = (byte)sVar5;
      DAT_200016e8 = (byte)((ushort)sVar7 >> 8);
      DAT_200016e7 = (byte)sVar7;
      FUN_080048d0();
      FUN_08009580();
      FUN_0800fdc8();
      FUN_08003c28();
      FUN_0800e190();
      FUN_0800ac4c();
      FUN_0800ca6c();
      FUN_08004118();
      FUN_0800cf7c();
      uVar3 = DAT_e000e010;
      DAT_e000e010 = uVar3 | 3;
      return;
    }
    sVar6 = 2000;
    do {
      bVar8 = sVar6 != 0;
      sVar6 = sVar6 + -1;
    } while (bVar8);
    if (uVar1 < DAT_20000684) {
LAB_0800d0c2:
      DAT_200016e6 = (byte)((ushort)sVar5 >> 8);
      DAT_200016e5 = (byte)sVar5;
      uVar3 = FUN_08007c2c(2,5);
      if ((uVar3 & 0x20) != 0) {
        DAT_200016da = 0x14;
        DAT_200016e9 = DAT_200016e9 | 1;
      }
      uVar3 = FUN_08007c2c(2,10);
      if ((~(uVar3 >> 10) & 1) != 0) {
        DAT_200016e9 = DAT_200016e9 | 2;
      }
      if (uVar1 < DAT_20000684) {
        DAT_200016e9 = DAT_200016e9 | 4;
      }
      uVar3 = FUN_08007c2c(0,3);
      if ((~(uVar3 >> 3) & 1) != 0) {
        DAT_200016e9 = DAT_200016e9 | 8;
      }
      sVar5 = 0;
      sVar7 = 0;
      goto code_r0x0800d196;
    }
    uVar3 = FUN_08007c2c(0,3);
    sVar5 = CONCAT11(DAT_200016e6,DAT_200016e5);
    if ((~(uVar3 >> 3) & 1) != 0) goto LAB_0800d0c2;
    uVar3 = FUN_08007c2c(2,5);
    sVar5 = CONCAT11(DAT_200016e6,DAT_200016e5);
    if ((uVar3 & 0x20) != 0) goto LAB_0800d0c2;
    uVar3 = FUN_08007c2c(2,10);
    sVar5 = CONCAT11(DAT_200016e6,DAT_200016e5);
    if ((~(uVar3 >> 10) & 1) != 0) goto LAB_0800d0c2;
    sVar5 = sVar7 + 1;
    FUN_0800344e(sVar7,1);
    sVar7 = sVar5;
    if (extraout_r1 == 0) {
      FUN_08007e14(2,9);
      sVar5 = 2000;
      do {
        bVar8 = sVar5 != 0;
        sVar5 = sVar5 + -1;
      } while (bVar8);
      FUN_08007c18(2,9);
    }
  } while( true );
}



/* ==== 0800d1e8 FUN_0800d1e8 ==== */

void FUN_0800d1e8(void)

{
  short sVar1;
  ushort extraout_r1;
  uint uVar2;
  uint extraout_r1_00;
  int extraout_r1_01;
  uint extraout_r1_02;
  
  if (CONCAT11(DAT_200016eb,DAT_200016ea) == 0) {
    if ((DAT_20001715 == '\x04') || (DAT_20001715 == '\x04')) {
      FUN_08007c18(2,8);
    }
    else if (DAT_200016cc == '\0') {
      if ((DAT_200003e8 & 0xf) < 0xf) {
        FUN_08007c18(2,8);
      }
      else {
        FUN_08007e14(2,8);
      }
    }
    else if ((int)((int)((uint)DAT_200016c7 << 0x18) >> 0x10 | (uint)DAT_200016c6) < 1) {
      FUN_0800343a(DAT_200003e8,0x14);
      if (extraout_r1_00 < 9) {
        FUN_08007c18(2,8);
      }
      else {
        FUN_08007e14(2,8);
      }
    }
    else if ((DAT_200003e8 & 0xf) == 0) {
      FUN_08007c18(2,8);
    }
    else {
      FUN_08007e14(2,8);
    }
  }
  else {
    FUN_08007e28(2,8);
    uVar2 = CONCAT11(DAT_200016eb,DAT_200016ea) - 1 & 0xffff;
    DAT_200016ea = (undefined1)uVar2;
    DAT_200016eb = (undefined1)(uVar2 >> 8);
  }
  sVar1 = FUN_0800f50c();
  DAT_200016ec = (undefined1)sVar1;
  DAT_200016ed = (undefined1)((ushort)sVar1 >> 8);
  if (CONCAT11(DAT_200016eb,DAT_200016ea) == 0) {
    if ((DAT_20001715 == '\x04') || (DAT_20001715 == '\x04')) {
      FUN_08007c18(2,9);
    }
    else if (sVar1 == 0) {
      if (DAT_200016cd == '\x01') {
        FUN_08007e14(2,9);
      }
      else {
        FUN_08007c18(2,9);
      }
    }
    else {
      FUN_0800343a(DAT_200003e8,0x28);
      FUN_0800344e(CONCAT11(DAT_200016ed,DAT_200016ec),10);
      if ((int)extraout_r1_02 < 10) {
        if (CONCAT11(DAT_200016ed,DAT_200016ec) < 10) {
          FUN_08007c18(2,9);
        }
        else {
          FUN_08007e14(2,9);
        }
      }
      else if ((int)extraout_r1_02 < (int)((uint)extraout_r1 * 2 + 10)) {
        if ((extraout_r1_02 & 1) == 0) {
          FUN_08007c18(2,9);
        }
        else {
          FUN_08007e14(2,9);
        }
      }
      else {
        FUN_08007c18(2,9);
      }
    }
  }
  else {
    FUN_0800343a(DAT_200003e8,6);
    if (extraout_r1_01 == 0) {
      FUN_08007c18(2,9);
    }
  }
  DAT_200003e8 = DAT_200003e8 + 1;
  return;
}



/* ==== 0800d3bc FUN_0800d3bc ==== */

bool FUN_0800d3bc(int param_1)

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
  iVar5 = *(int *)(&DAT_20000464 + param_1 * 4);
  for (uVar2 = 0; uVar2 < 0x45; uVar2 = uVar2 + 1 & 0xffff) {
    uVar1 = FUN_080033a2(uVar2 * 4 + iVar5);
    bVar6 = CARRY4(uVar1,uVar3);
    uVar3 = uVar1 + uVar3;
    iVar4 = iVar4 + (uint)bVar6;
  }
  lVar7 = FUN_080033d4(iVar5 + 0x114);
  return lVar7 == CONCAT44(iVar4,uVar3);
}



/* ==== 0800d404 FUN_0800d404 ==== */

void FUN_0800d404(void)

{
  FUN_080033c4(0x20220430,&DAT_200021a4);
  FUN_080033c4(0x1441c,&DAT_200020a4);
  return;
}



/* ==== 0800d428 FUN_0800d428 ==== */

undefined4 FUN_0800d428(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800d3bc(0);
  if (iVar1 == 0) {
    iVar1 = FUN_0800d3bc(1);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      func_0x0800d4dc(1);
      uVar2 = 2;
    }
  }
  else {
    func_0x0800d4dc(0);
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 0800d456 FUN_0800d456 ==== */

undefined4 FUN_0800d456(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800d3bc(1);
  if (iVar1 == 0) {
    FUN_0800d514(1);
    iVar1 = FUN_0800d3bc(1);
    if (iVar1 == 0) {
      iVar1 = FUN_0800d3bc(0);
      if (iVar1 == 0) {
        FUN_0800d514(0);
        iVar1 = FUN_0800d3bc(0);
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
      FUN_0800d514(0);
      iVar1 = FUN_0800d3bc(0);
      if (iVar1 == 0) {
        uVar2 = 2;
      }
      else {
        uVar2 = 3;
      }
    }
  }
  else {
    FUN_0800d514(0);
    iVar1 = FUN_0800d3bc(0);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      FUN_0800d514(1);
      iVar1 = FUN_0800d3bc(1);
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



/* ==== 0800d514 FUN_0800d514 ==== */

longlong FUN_0800d514(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  uint local_20;
  
  DAT_20000460 = FUN_0800ff8e(*(undefined4 *)(&DAT_20000464 + param_1 * 4));
  DAT_20000460 = FUN_0800ff8e(*(int *)(&DAT_20000464 + param_1 * 4) + 0x200);
  FUN_0800340e(0,0,&DAT_200021a8);
  local_20 = param_2;
  for (uVar2 = 0; uVar2 < 0x45; uVar2 = uVar2 + 1 & 0xffff) {
    lVar3 = FUN_080033d4(&DAT_200021a8);
    uVar1 = FUN_080033a2(&DAT_20002094 + uVar2 * 4);
    local_20 = (uint)(lVar3 + (ulonglong)uVar1);
    FUN_0800340e(local_20,(int)(lVar3 + (ulonglong)uVar1 >> 0x20),&DAT_200021a8);
  }
  DAT_20000460 = FUN_0800ffdc(*(undefined4 *)(&DAT_20000464 + param_1 * 4),0x120,&DAT_20002094);
  return (ulonglong)local_20 << 0x20;
}



/* ==== 0800d5a0 FUN_0800d5a0 ==== */

undefined8 FUN_0800d5a0(void)

{
  undefined *puVar1;
  undefined4 uVar2;
  
  puVar1 = &DAT_20002cf0;
  uVar2 = 0x800;
  FUN_0800dbf8(&DAT_200034f0,&DAT_0800d5d8,0x800ccd1,0,&DAT_20002cf0,0x800,2,0x14);
  FUN_0800dcb0(&DAT_200034f0);
  return CONCAT44(uVar2,puVar1);
}



/* ==== 0800d5e0 FUN_0800d5e0 ==== */

void FUN_0800d5e0(void)

{
  undefined4 *puVar1;
  
  for (puVar1 = &DAT_08010684; puVar1 < &DAT_08010688; puVar1 = puVar1 + 1) {
    (*(code *)*puVar1)();
  }
  return;
}



/* ==== 0800d5fc FUN_0800d5fc ==== */

void FUN_0800d5fc(void)

{
  undefined4 *puVar1;
  
  for (puVar1 = &DAT_08010688; puVar1 < &DAT_0801068c; puVar1 = puVar1 + 1) {
    (*(code *)*puVar1)();
  }
  return;
}



/* ==== 0800d674 FUN_0800d674 ==== */

void FUN_0800d674(void)

{
  FUN_08008224();
  FUN_0800343a(DAT_200006f0,1000);
  FUN_08009178();
  FUN_0800d5e0();
  return;
}



/* ==== 0800d698 FUN_0800d698 ==== */

void FUN_0800d698(void)

{
  FUN_0800c894(0);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800d6a4 FUN_0800d6a4 ==== */

void FUN_0800d6a4(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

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



/* ==== 0800d6e4 FUN_0800d6e4 ==== */

void FUN_0800d6e4(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  DAT_20000704 = DAT_20000704 + '\x01';
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800d704 FUN_0800d704 ==== */

void FUN_0800d704(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  DAT_20000704 = DAT_20000704 + -1;
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800d724 FUN_0800d724 ==== */

void FUN_0800d724(int param_1)

{
  *(int *)(param_1 + 4) = param_1;
  *(int *)param_1 = param_1;
  return;
}



/* ==== 0800d72a FUN_0800d72a ==== */

void FUN_0800d72a(int param_1)

{
  *(int *)(param_1 + 4) = param_1;
  *(int *)param_1 = param_1;
  return;
}



/* ==== 0800d730 FUN_0800d730 ==== */

void FUN_0800d730(int *param_1,int *param_2)

{
  *(int **)(*param_1 + 4) = param_2;
  *param_2 = *param_1;
  *param_1 = (int)param_2;
  param_2[1] = (int)param_1;
  return;
}



/* ==== 0800d73e FUN_0800d73e ==== */

void FUN_0800d73e(int *param_1,int *param_2)

{
  *(int **)(*param_1 + 4) = param_2;
  *param_2 = *param_1;
  *param_1 = (int)param_2;
  param_2[1] = (int)param_1;
  return;
}



/* ==== 0800d74c FUN_0800d74c ==== */

bool FUN_0800d74c(int *param_1)

{
  return (int *)*param_1 == param_1;
}



/* ==== 0800d75c FUN_0800d75c ==== */

void FUN_0800d75c(int *param_1)

{
  *(int *)(*param_1 + 4) = param_1[1];
  *(int *)param_1[1] = *param_1;
  param_1[1] = (int)param_1;
  *param_1 = (int)param_1;
  return;
}



/* ==== 0800d76e FUN_0800d76e ==== */

void FUN_0800d76e(undefined4 *param_1,undefined1 param_2,uint param_3)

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



/* ==== 0800d7ba FUN_0800d7ba ==== */

void FUN_0800d7ba(int param_1)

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



/* ==== 0800d7e8 FUN_0800d7e8 ==== */

undefined1 * FUN_0800d7e8(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  while( true ) {
    if (1 < iVar1) {
      return (undefined1 *)0x0;
    }
    if ((byte)(&DAT_20000708)[iVar1 * 0x10] == param_1) break;
    iVar1 = iVar1 + 1;
  }
  return &DAT_20000708 + iVar1 * 0x10;
}



/* ==== 0800d80c FUN_0800d80c ==== */

void FUN_0800d80c(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int *piVar4;
  
  iVar1 = FUN_0800d7e8(param_2);
  *(byte *)(param_1 + 8) = (byte)param_2 | 0x80;
  FUN_0800d9a2(param_1,param_3,8);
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



/* ==== 0800d84e FUN_0800d84e ==== */

bool FUN_0800d84e(int param_1)

{
  return (*(byte *)(param_1 + 8) & 0x80) != 0;
}



/* ==== 0800d864 FUN_0800d864 ==== */

void FUN_0800d864(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = FUN_08003208();
  if (DAT_20000728 == 0) {
    iVar2 = FUN_08009240(DAT_20000734);
    iVar3 = *(int *)(&DAT_200036f0 + (iVar2 + -1) * 8);
    iVar4 = iVar3 + -0x14;
    if (iVar4 == DAT_2000072c) {
      FUN_08003210(uVar1);
    }
    else {
      DAT_20000730 = (undefined1)(iVar2 + -1);
      if (DAT_20000704 == '\0') {
        iVar2 = DAT_2000072c + 0x1c;
        DAT_2000072c = iVar4;
        FUN_08003216(iVar2,iVar3 + 8);
        FUN_08003210(uVar1);
      }
      else {
        iVar2 = DAT_2000072c + 0x1c;
        DAT_2000072c = iVar4;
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



/* ==== 0800d8f4 FUN_0800d8f4 ==== */

void FUN_0800d8f4(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  
  uVar1 = FUN_08003208();
  *(byte *)(param_1 + 0x34) = *(byte *)(param_1 + 0x34) & 0xf0 | 1;
  iVar3 = (uint)*(byte *)(param_1 + 0x35) * 8;
  puVar2 = (undefined4 *)(param_1 + 0x14);
  **(undefined4 **)(&DAT_200036f4 + iVar3) = puVar2;
  *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(&DAT_200036f4 + iVar3);
  *(undefined4 **)(&DAT_200036f4 + iVar3) = puVar2;
  *puVar2 = &DAT_200036f0 + iVar3;
  DAT_20000734 = *(uint *)(param_1 + 0x38) | DAT_20000734;
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800d948 FUN_0800d948 ==== */

void FUN_0800d948(int param_1)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = FUN_08003208();
  piVar2 = (int *)(param_1 + 0x14);
  *(undefined4 *)(*piVar2 + 4) = *(undefined4 *)(param_1 + 0x18);
  **(int **)(param_1 + 0x18) = *piVar2;
  *(int **)(param_1 + 0x18) = piVar2;
  *piVar2 = (int)piVar2;
  if (*(undefined4 **)(&DAT_200036f0 + (uint)*(byte *)(param_1 + 0x35) * 8) == (undefined4 *)(&DAT_200036f0 + (uint)*(byte *)(param_1 + 0x35) * 8)) {
    DAT_20000734 = DAT_20000734 & ~*(uint *)(param_1 + 0x38);
  }
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800d9a0 FUN_0800d9a0 ==== */

void FUN_0800d9a0(void)

{
  return;
}



/* ==== 0800d9a2 FUN_0800d9a2 ==== */

char * FUN_0800d9a2(char *param_1,char *param_2,int param_3)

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



/* ==== 0800d9dc FUN_0800d9dc ==== */

void FUN_0800d9dc(void)

{
  int iVar1;
  
  DAT_20000728 = 0;
  for (iVar1 = 0; iVar1 < 8; iVar1 = iVar1 + 1) {
    FUN_0800d724(&DAT_200036f0 + iVar1 * 8);
  }
  DAT_20000730 = 7;
  DAT_2000072c = 0;
  DAT_20000734 = 0;
  FUN_0800d724(&DAT_20000738);
  return;
}



/* ==== 0800da28 FUN_0800da28 ==== */

void FUN_0800da28(void)

{
  int iVar1;
  
  iVar1 = FUN_08009240(DAT_20000734);
  DAT_2000072c = *(int *)(&DAT_200036f0 + (iVar1 + -1) * 8) + -0x14;
  FUN_08003286(*(int *)(&DAT_200036f0 + (iVar1 + -1) * 8) + 8);
  return;
}



/* ==== 0800da58 FUN_0800da58 ==== */

void FUN_0800da58(void)

{
  bool bVar1;
  
  bVar1 = false;
  while (!bVar1) {
    FUN_0800d72a(&DAT_20000740);
    bVar1 = true;
  }
  return;
}



/* ==== 0800da74 FUN_0800da74 ==== */

void FUN_0800da74(void)

{
  return;
}



/* ==== 0800da76 FUN_0800da76 ==== */

void FUN_0800da76(undefined4 param_1)

{
  FUN_0800dc6c(param_1);
  return;
}



/* ==== 0800db80 FUN_0800db80 ==== */

undefined8 FUN_0800db80(void)

{
  undefined *puVar1;
  undefined4 uVar2;
  
  puVar1 = &DAT_200035e0;
  uVar2 = 0x100;
  FUN_0800dbf8(&DAT_20003568,"tidle",&DAT_0800dadd,0,&DAT_200035e0,0x100,7,0x20);
  FUN_0800dcb0(&DAT_20003568);
  return CONCAT44(uVar2,puVar1);
}



/* ==== 0800dbbc FUN_0800dbbc ==== */

undefined4 FUN_0800dbbc(undefined4 param_1)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  uVar3 = 0xfffffffd;
  uVar1 = FUN_08003208();
  uVar2 = 0;
  do {
    if (3 < uVar2) {
code_r0x0800dbe8:
      FUN_08003210(uVar1);
      return uVar3;
    }
    if ((&DAT_200036e0)[uVar2] == 0) {
      (&DAT_200036e0)[uVar2] = param_1;
      uVar3 = 0;
      goto code_r0x0800dbe8;
    }
    uVar2 = uVar2 + 1;
  } while( true );
}



/* ==== 0800dbf8 FUN_0800dbf8 ==== */

void FUN_0800dbf8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6,undefined4 param_7
                 ,undefined4 param_8)

{
  FUN_0800d80c(param_1,0,param_2);
  FUN_080092b0(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8);
  return;
}



/* ==== 0800dc24 FUN_0800dc24 ==== */

undefined4 FUN_0800dc24(int param_1)

{
  undefined4 uVar1;
  
  if ((*(byte *)(param_1 + 0x34) & 0xf) == 2) {
    uVar1 = FUN_08003208();
    FUN_0800d75c(param_1 + 0x14);
    FUN_0800dff0(param_1 + 0x44);
    FUN_08003210(uVar1);
    FUN_0800d8f4(param_1);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}



/* ==== 0800dc60 FUN_0800dc60 ==== */

undefined4 FUN_0800dc60(void)

{
  return DAT_2000072c;
}



/* ==== 0800dc6c FUN_0800dc6c ==== */

undefined4 FUN_0800dc6c(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uStack_10;
  
  uStack_10 = param_1;
  uVar2 = FUN_08003208();
  iVar1 = DAT_2000072c;
  FUN_0800dce0(DAT_2000072c);
  FUN_0800de64(iVar1 + 0x44,0,&uStack_10);
  FUN_0800dee8(iVar1 + 0x44);
  FUN_08003210(uVar2);
  FUN_0800d864();
  if (*(int *)(iVar1 + 0x30) == -2) {
    *(undefined4 *)(iVar1 + 0x30) = 0;
  }
  return 0;
}



/* ==== 0800dcb0 FUN_0800dcb0 ==== */

undefined4 FUN_0800dcb0(int param_1)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 0x35) = *(undefined1 *)(param_1 + 0x36);
  *(int *)(param_1 + 0x38) = 1 << *(sbyte *)(param_1 + 0x35);
  *(undefined1 *)(param_1 + 0x34) = 2;
  FUN_0800dc24(param_1);
  iVar1 = FUN_0800dc60();
  if (iVar1 != 0) {
    FUN_0800d864();
  }
  return 0;
}



/* ==== 0800dce0 FUN_0800dce0 ==== */

undefined4 FUN_0800dce0(int param_1)

{
  undefined4 uVar1;
  
  if ((*(byte *)(param_1 + 0x34) & 0xf) == 1) {
    uVar1 = FUN_08003208();
    *(byte *)(param_1 + 0x34) = *(byte *)(param_1 + 0x34) & 0xf0 | 2;
    FUN_0800d948(param_1);
    FUN_0800dff0(param_1 + 0x44);
    FUN_08003210(uVar1);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}



/* ==== 0800dd24 FUN_0800dd24 ==== */

void FUN_0800dd24(int param_1)

{
  *(undefined4 *)(param_1 + 0x30) = 0xfffffffe;
  FUN_0800d75c(param_1 + 0x14);
  FUN_0800d8f4(param_1);
  FUN_0800d864();
  return;
}



/* ==== 0800dd44 FUN_0800dd44 ==== */

undefined4 FUN_0800dd44(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  
  uVar2 = FUN_08003208();
  iVar1 = DAT_2000072c;
  if (((*(byte *)(DAT_2000072c + 0x34) & 0xf) == 1) && (*(int *)(DAT_2000072c + 0x14) != *(int *)(DAT_2000072c + 0x18))) {
    FUN_0800d75c(DAT_2000072c + 0x14);
    iVar4 = (uint)*(byte *)(iVar1 + 0x35) * 8;
    puVar3 = (undefined4 *)(iVar1 + 0x14);
    **(undefined4 **)(&DAT_200036f4 + iVar4) = puVar3;
    *(undefined4 *)(iVar1 + 0x18) = *(undefined4 *)(&DAT_200036f4 + iVar4);
    *(undefined4 **)(&DAT_200036f4 + iVar4) = puVar3;
    *puVar3 = &DAT_200036f0 + iVar4;
    FUN_08003210(uVar2);
    FUN_0800d864();
  }
  else {
    FUN_08003210(uVar2);
  }
  return 0;
}



/* ==== 0800dda8 FUN_0800dda8 ==== */

undefined4 FUN_0800dda8(void)

{
  return DAT_20000700;
}



/* ==== 0800ddb4 FUN_0800ddb4 ==== */

void FUN_0800ddb4(void)

{
  int iVar1;
  
  DAT_20000700 = DAT_20000700 + 1;
  iVar1 = FUN_0800dc60();
  *(int *)(iVar1 + 0x40) = *(int *)(iVar1 + 0x40) + -1;
  if (*(int *)(iVar1 + 0x40) == 0) {
    *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar1 + 0x3c);
    FUN_0800dd44();
  }
  FUN_0800dde4();
  return;
}



/* ==== 0800dde4 FUN_0800dde4 ==== */

void FUN_0800dde4(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar2 = FUN_0800dda8();
  uVar3 = FUN_08003208();
  while ((iVar4 = FUN_0800d74c(&DAT_20000740), iVar1 = DAT_20000740, iVar4 == 0 &&
         (iVar4 = DAT_20000740 + -0x14, (uint)(iVar2 - *(int *)(DAT_20000740 + 0x14)) < 0x7fffffff))) {
    FUN_08009374(iVar4);
    (**(code **)(iVar1 + 8))(*(undefined4 *)(iVar1 + 0xc));
    iVar2 = FUN_0800dda8();
    if (((*(byte *)(iVar1 + -0xb) & 2) == 0) || ((*(byte *)(iVar1 + -0xb) & 1) == 0)) {
      *(byte *)(iVar1 + -0xb) = *(byte *)(iVar1 + -0xb) & 0xfe;
    }
    else {
      *(byte *)(iVar1 + -0xb) = *(byte *)(iVar1 + -0xb) & 0xfe;
      FUN_0800dee8(iVar4);
    }
  }
  FUN_08003210(uVar3);
  return;
}



/* ==== 0800de64 FUN_0800de64 ==== */

undefined4 FUN_0800de64(int param_1,int param_2,undefined4 *param_3)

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



/* ==== 0800dea0 FUN_0800dea0 ==== */

undefined4 FUN_0800dea0(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  FUN_08009374(param_1);
  FUN_08003210(uVar1);
  FUN_0800d7ba(param_1);
  return 0;
}



/* ==== 0800dec0 FUN_0800dec0 ==== */

void FUN_0800dec0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6)

{
  FUN_0800d80c(param_1,9,param_2,param_4,param_4);
  FUN_08009338(param_1,param_3,param_4,param_5,param_6);
  return;
}



/* ==== 0800dee8 FUN_0800dee8 ==== */

/* WARNING: Removing unreachable block (ram,0x0800df6e) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

longlong FUN_0800dee8(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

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
  FUN_08009374(param_1);
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
  FUN_08003210(local_20[1]);
  iVar2 = FUN_0800dda8();
  *(int *)(param_1 + 0x28) = iVar2 + *(int *)(param_1 + 0x24);
  local_20[1] = (int *)FUN_08003208();
  local_20[0] = &DAT_20000740;
  bVar1 = false;
  while (!bVar1) {
    while ((local_20[0] != DAT_20000744 &&
           ((*(int *)(*local_20[0] + 0x14) == *(int *)(param_1 + 0x28) ||
            (0x7ffffffe < (uint)(*(int *)(*local_20[0] + 0x14) - *(int *)(param_1 + 0x28))))))) {
      local_20[0] = (int *)*local_20[0];
    }
    bVar1 = true;
  }
  uVar3 = DAT_20000748 + 1;
  DAT_20000748 = uVar3;
  FUN_0800d73e(local_20[0],param_1 + 0x14);
  uVar4 = 2;
  for (; (uVar4 < 2 && ((uVar3 & 3) == 0)); uVar3 = uVar3 >> 2) {
    FUN_0800d73e(local_20[1 - uVar4],(1 - uVar4) * 8 + param_1 + 0x14);
    uVar4 = uVar4 + 1;
  }
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) | 1;
  FUN_08003210(local_20[1]);
  return ZEXT48(local_20[0]) << 0x20;
}



/* ==== 0800dff0 FUN_0800dff0 ==== */

int FUN_0800dff0(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((*(byte *)(param_1 + 9) & 1) == 0) {
    iVar1 = (*(byte *)(param_1 + 9) & 1) - 1;
  }
  else {
    uVar2 = FUN_08003208();
    FUN_08009374(param_1);
    FUN_08003210(uVar2);
    *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
    iVar1 = 0;
  }
  return iVar1;
}



/* ==== 0800e020 FUN_0800e020 ==== */

void FUN_0800e020(void)

{
  return;
}



/* ==== 0800e024 FUN_0800e024 ==== */

void FUN_0800e024(void)

{
  DAT_20000568 = DAT_20000568 + 1;
  return;
}



/* ==== 0800e034 FUN_0800e034 ==== */

void FUN_0800e034(void)

{
  DAT_2000056c = DAT_2000056c + 1;
  return;
}



/* ==== 0800e044 FUN_0800e044 ==== */

void FUN_0800e044(void)

{
  FUN_08003e40();
  FUN_08003e58(0xf0,0x20);
  return;
}



/* ==== 0800e054 vec23_0800e054 ==== */

void vec23_0800e054(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007238(0x17);
  cVar2 = FUN_08007238(0x37);
  if (cVar1 != '\0') {
    if ((DAT_40044f5e & 0x10) != 0) {
      DAT_40044f5e = DAT_40044f5e & 0xef;
      FUN_08006d00(0x17);
      FUN_0800e020();
    }
    if ((DAT_40044f5e & 8) != 0) {
      DAT_40044f5e = DAT_40044f5e & 0xf7;
      FUN_08006d00(0x17);
      FUN_0800e024();
    }
  }
  if (cVar2 != '\0') {
    FUN_08006d00(0x37);
    FUN_0800e034();
  }
  return;
}



/* ==== 0800e0cc FUN_0800e0cc ==== */

void FUN_0800e0cc(void)

{
  DAT_2000042d = DAT_20001e18;
  DAT_2000042e = (char)((int)(uint)DAT_20001e19 >> 4) * '\n' + (DAT_20001e19 & 0xf);
  DAT_2000042f = (char)((int)(uint)DAT_20001e1a >> 4) * '\n' + (DAT_20001e1a & 0xf);
  DAT_20000430 = (char)((int)(uint)DAT_20001e1b >> 4) * '\n' + (DAT_20001e1b & 0xf);
  DAT_20000431 = (char)((int)(uint)DAT_20001e1c >> 4) * '\n' + (DAT_20001e1c & 0xf);
  DAT_20000432 = (char)((int)(uint)DAT_20001e1d >> 4) * '\n' + (DAT_20001e1d & 0xf);
  DAT_20000433 = (char)((int)(uint)DAT_20001e1e >> 4) * '\n' + (DAT_20001e1e & 0xf);
  DAT_20000434 = (char)((int)(uint)DAT_20001e1f >> 4) * '\n' + (DAT_20001e1f & 0xf);
  return;
}



/* ==== 0800e188 FUN_0800e188 ==== */

void FUN_0800e188(void)

{
  FUN_08003e18();
  return;
}



/* ==== 0800e190 FUN_0800e190 ==== */

void FUN_0800e190(void)

{
  FUN_08003e40();
  FUN_08003e58(0xf0,0x20);
  return;
}



/* ==== 0800e1a0 FUN_0800e1a0 ==== */

void FUN_0800e1a0(void)

{
  char cVar1;
  byte extraout_r1;
  byte extraout_r1_00;
  byte extraout_r1_01;
  byte extraout_r1_02;
  byte extraout_r1_03;
  byte extraout_r1_04;
  byte extraout_r1_05;
  
  FUN_0800344e(DAT_20000436,10);
  cVar1 = FUN_0800344e((uint)DAT_20000436 - (uint)extraout_r1,10);
  DAT_2000043d = cVar1 * '\x10' + extraout_r1;
  FUN_0800344e(DAT_20000437,10);
  cVar1 = FUN_0800344e((uint)DAT_20000437 - (uint)extraout_r1_00,10);
  DAT_2000043e = cVar1 * '\x10' + extraout_r1_00;
  FUN_0800344e(DAT_20000438,10);
  cVar1 = FUN_0800344e((uint)DAT_20000438 - (uint)extraout_r1_01,10);
  DAT_2000043f = cVar1 * '\x10' + extraout_r1_01;
  FUN_0800344e(DAT_20000439,10);
  cVar1 = FUN_0800344e((uint)DAT_20000439 - (uint)extraout_r1_02,10);
  DAT_20000440 = cVar1 * '\x10' + extraout_r1_02;
  FUN_0800344e(DAT_2000043a,10);
  cVar1 = FUN_0800344e((uint)DAT_2000043a - (uint)extraout_r1_03,10);
  DAT_20000441 = cVar1 * '\x10' + extraout_r1_03;
  FUN_0800344e(DAT_2000043b,10);
  cVar1 = FUN_0800344e((uint)DAT_2000043b - (uint)extraout_r1_04,10);
  DAT_20000442 = cVar1 * '\x10' + extraout_r1_04;
  FUN_0800344e(DAT_2000043c,10);
  cVar1 = FUN_0800344e((uint)DAT_2000043c - (uint)extraout_r1_05,10);
  DAT_20000443 = cVar1 * '\x10' + extraout_r1_05;
  return;
}



/* ==== 0800e28c FUN_0800e28c ==== */

undefined4 FUN_0800e28c(void)

{
  return 0;
}



/* ==== 0800e290 FUN_0800e290 ==== */

undefined4 FUN_0800e290(void)

{
  return 0;
}



/* ==== 0800e29c FUN_0800e29c ==== */

undefined4 FUN_0800e29c(void)

{
  FUN_08003208();
  FUN_0800d674();
  FUN_0800d9a0();
  FUN_0800da58();
  FUN_0800d9dc();
  FUN_0800d5a0();
  FUN_0800da74();
  FUN_0800db80();
  FUN_0800da28();
  return 0;
}



/* ==== 0800e2c8 FUN_0800e2c8 ==== */

void FUN_0800e2c8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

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
    iVar4 = FUN_08007bdc(sVar2);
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
    iVar4 = FUN_08007bdc((uStack_18 >> 0x18) + 2000);
    if ((iVar4 == 0) || (uVar5 != 1)) {
      if (uVar3 < (byte)(&DAT_0801016c)[uVar5]) break;
      uVar3 = uVar3 - (byte)(&DAT_0801016c)[uVar5];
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



/* ==== 0800e3cc FUN_0800e3cc ==== */

void FUN_0800e3cc(uint param_1)

{
  if (param_1 < 0x1441c) {
    param_1 = 0x1441c;
  }
  DAT_200003c0 = param_1;
  return;
}



/* ==== 0800e3e4 FUN_0800e3e4 ==== */

uint FUN_0800e3e4(uint param_1,uint param_2,undefined4 param_3,undefined4 param_4)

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
  }
  return param_1;
}



/* ==== 0800e458 FUN_0800e458 ==== */

undefined8 FUN_0800e458(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  if (param_1 < 60000) {
    param_1 = 60000;
  }
  if (DAT_200003c0 + 200U < param_1) {
    param_1 = DAT_200003c0 + 200;
  }
  iVar1 = FUN_0800343a(param_1 - 56000,1000,param_3,param_4,param_2,param_3,param_4);
  iVar2 = FUN_0800344e(0,1000);
  iVar3 = FUN_0800343a((param_1 - (iVar1 * 1000 + 56000)) * *(int *)(&DAT_20000340 + iVar1 * 4),1000);
  iVar3 = iVar3 - iVar2;
  for (uVar4 = 0; uVar4 < iVar1 - 4U; uVar4 = uVar4 + 1 & 0xff) {
    iVar3 = *(int *)(&DAT_20000340 + (uVar4 + 4) * 4) + iVar3;
  }
  return CONCAT44(iVar2,iVar3);
}



/* ==== 0800e4e8 FUN_0800e4e8 ==== */

void FUN_0800e4e8(void)

{
  return;
}



/* ==== 0800e4ec FUN_0800e4ec ==== */

void FUN_0800e4ec(void)

{
  DAT_20000640 = 0;
  return;
}



/* ==== 0800e4f8 FUN_0800e4f8 ==== */

void FUN_0800e4f8(void)

{
  DAT_20000648 = 0;
  return;
}



/* ==== 0800e504 vec14_0800e504 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec14_0800e504(void)

{
  char local_c;
  
  local_c = (char)(_DAT_40041402 & 1);
  _DAT_40041406 = _DAT_40041402 & 1;
  if (local_c == '\x01') {
    FUN_0800e4e8(_DAT_40041402 & 1);
  }
  else if ((DAT_2000064e == 0) && (DAT_20000646 < 2)) {
    if (DAT_20000646 == 1) {
      do {
      } while ((_DAT_40041402 & 0x20) == 0);
      if (DAT_20000640 != (undefined1 *)0x0) {
        *DAT_20000640 = DAT_40041512;
        DAT_20000646 = DAT_20000646 - 1;
      }
      FUN_0800e4ec();
    }
    if (DAT_20000648 != (undefined1 *)0x0) {
      if (((_DAT_4004140a & 0x4000) == 0) || ((_DAT_4004140e & 0x4000) == 0)) {
        do {
        } while ((_DAT_40041402 & 0x40) != 0);
      }
      FUN_0800e4f8();
    }
  }
  else {
    if (DAT_20000640 != (undefined1 *)0x0) {
      *DAT_20000640 = DAT_40041512;
      DAT_20000640 = DAT_20000640 + 1;
      DAT_20000646 = DAT_20000646 - 1;
    }
    if (DAT_20000648 == (undefined1 *)0x0) {
      if ((_DAT_4004140a & 0x4000) == 0) {
        DAT_40041512 = 0xff;
      }
    }
    else {
      DAT_40041512 = *DAT_20000648;
      DAT_20000648 = DAT_20000648 + 1;
      DAT_2000064e = DAT_2000064e + -1;
    }
  }
  FUN_08006dd0(0xe);
  return;
}



/* ==== 0800e638 FUN_0800e638 ==== */

void FUN_0800e638(void)

{
  undefined4 local_8;
  
  local_8 = 0xff;
  FUN_0800c4f4(8,&local_8,1);
  return;
}



/* ==== 0800e64a FUN_0800e64a ==== */

void FUN_0800e64a(short param_1)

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



/* ==== 0800e660 FUN_0800e660 ==== */

void FUN_0800e660(void)

{
  undefined4 local_8;
  
  local_8 = 0xff;
  FUN_0800c4f4(8,&local_8,1);
  return;
}



/* ==== 0800e674 FUN_0800e674 ==== */

int FUN_0800e674(int param_1)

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



/* ==== 0800e748 vec8_0800e748 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 vec8_0800e748(void)

{
  FUN_08006dd0(8);
  _DAT_40041006 = _DAT_40041002 & 7;
  (&DAT_200028ee)[DAT_20000684 & 0x1ff] = DAT_40041112;
  DAT_20000684 = DAT_20000684 + 1;
  return DAT_2000057c;
}



/* ==== 0800e7a0 vec7_0800e7a0 ==== */

void vec7_0800e7a0(void)

{
  char cVar1;
  
  cVar1 = FUN_0800727c(7);
  if (cVar1 != '\0') {
    DAT_20000686 = DAT_20000686 | 1;
    FUN_08006dd0(7);
  }
  return;
}



/* ==== 0800e7cc vec11_0800e7cc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 vec11_0800e7cc(void)

{
  FUN_08006dd0(0xb);
  _DAT_40041206 = _DAT_40041202 & 7;
  (&DAT_20002aee)[DAT_20000688 & 0x1ff] = DAT_40041312;
  DAT_20000688 = DAT_20000688 + 1;
  return DAT_200005d4;
}



/* ==== 0800e824 vec10_0800e824 ==== */

void vec10_0800e824(void)

{
  char cVar1;
  
  cVar1 = FUN_0800727c(10);
  if (cVar1 != '\0') {
    DAT_20000686 = DAT_20000686 | 2;
    FUN_08006dd0(10);
  }
  return;
}



/* ==== 0800e850 FUN_0800e850 ==== */

void FUN_0800e850(void)

{
  FUN_08008804();
  FUN_080085e8();
  return;
}



/* ==== 0800e85c FUN_0800e85c ==== */

void FUN_0800e85c(void)

{
  FUN_0800914c(0x1c200);
  FUN_08009128(0x2580);
  return;
}



/* ==== 0800e870 FUN_0800e870 ==== */

void FUN_0800e870(void)

{
  ushort uVar1;
  
  uVar1 = FUN_0800343a(DAT_20000474,10);
  if (DAT_20001eda == '\0') {
    DAT_200016ad = DAT_200016ad & 0xfb;
    DAT_200016bb = DAT_200016bb & 0xfb;
  }
  else if (CONCAT11(DAT_20001edf,DAT_20001ede) < uVar1) {
    if (DAT_20001a72 < DAT_20001ee2) {
      DAT_20001a72 = DAT_20001a72 + 2;
    }
    else {
      DAT_200016ad = (DAT_200016ad & 0xfb) + 4;
    }
    if (DAT_20001a70 < DAT_20001ee2) {
      DAT_20001a70 = DAT_20001a70 + 2;
    }
    else {
      DAT_200016bb = (DAT_200016bb & 0xfb) + 4;
    }
  }
  else if (CONCAT11(DAT_20001edd,DAT_20001edc) < uVar1) {
    if (DAT_20001a70 < DAT_20001ee2) {
      DAT_20001a70 = DAT_20001a70 + 2;
    }
    else {
      DAT_200016bb = (DAT_200016bb & 0xfb) + 4;
    }
  }
  else if (uVar1 <= CONCAT11(DAT_20001ee1,DAT_20001ee0)) {
    DAT_20001a72 = 0;
    DAT_20001a70 = 0;
    DAT_200016ad = DAT_200016ad & 0xfb;
    DAT_200016bb = DAT_200016bb & 0xfb;
  }
  if ((DAT_20001ed0 == '\0') || (9 < DAT_20001a88)) {
    DAT_200016ad = DAT_200016ad & 0xf7;
    DAT_200016bb = DAT_200016bb & 0xf7;
  }
  else if (uVar1 < CONCAT11(DAT_20001ed5,DAT_20001ed4)) {
    if (DAT_20001a76 < DAT_20001ed8) {
      DAT_20001a76 = DAT_20001a76 + 2;
    }
    else {
      DAT_200016ad = (DAT_200016ad & 0xf7) + 8;
    }
    if (DAT_20001a74 < DAT_20001ed8) {
      DAT_20001a74 = DAT_20001a74 + 2;
    }
    else {
      DAT_200016bb = (DAT_200016bb & 0xf7) + 8;
    }
  }
  else if (uVar1 < CONCAT11(DAT_20001ed3,DAT_20001ed2)) {
    if (DAT_20001a74 < DAT_20001ed8) {
      DAT_20001a74 = DAT_20001a74 + 2;
    }
    else {
      DAT_200016bb = (DAT_200016bb & 0xf7) + 8;
    }
  }
  else if (CONCAT11(DAT_20001ed7,DAT_20001ed6) <= uVar1) {
    DAT_20001a76 = 0;
    DAT_20001a74 = 0;
    DAT_200016ad = DAT_200016ad & 0xf7;
    DAT_200016bb = DAT_200016bb & 0xf7;
  }
  return;
}



/* ==== 0800ea80 FUN_0800ea80 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800ea80(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0;
  uVar3 = 0xffff;
  for (uVar1 = 0; uVar1 < 4; uVar1 = uVar1 + 1 & 0xff) {
    if (uVar2 < *(ushort *)(&DAT_2000166b + uVar1 * 2)) {
      uVar2 = (uint)*(ushort *)(&DAT_2000166b + uVar1 * 2);
    }
    if (*(ushort *)(&DAT_2000166b + uVar1 * 2) < uVar3) {
      uVar3 = (uint)*(ushort *)(&DAT_2000166b + uVar1 * 2);
    }
  }
  DAT_200016bd = (char)uVar2;
  DAT_200016be = (char)(uVar2 >> 8);
  DAT_200016bf = (char)uVar3;
  DAT_200016c0 = (char)(uVar3 >> 8);
  if (DAT_20001a88 < 0xb) {
    if (DAT_20001eb2 == '\0') {
      DAT_200016ae = DAT_200016ae & 0xfd;
      DAT_200016bc = DAT_200016bc & 0xfd;
      DAT_20001a90 = 0;
    }
    else if (CONCAT11(DAT_20001ebd,DAT_20001ebc) < uVar2) {
      if (DAT_20001a90 < 0x31) {
        if (DAT_20001a90 < 0x19) {
          DAT_20001a90 = DAT_20001a90 + 1;
        }
        else {
          DAT_20001a90 = DAT_20001a90 + 1;
          DAT_200016bc = (DAT_200016bc & 0xfd) + 2;
        }
      }
      else {
        DAT_200016ae = (DAT_200016ae & 0xfd) + 2;
        DAT_200016bc = (DAT_200016bc & 0xfd) + 2;
      }
    }
    else if (CONCAT11(DAT_20001ebb,DAT_20001eba) < uVar2) {
      if (DAT_20001a90 < 0x1a) {
        if (DAT_20001a90 < 0x19) {
          DAT_20001a90 = DAT_20001a90 + 1;
        }
        else {
          DAT_200016bc = (DAT_200016bc & 0xfd) + 2;
        }
      }
      else {
        DAT_20001a90 = DAT_20001a90 - 1;
        DAT_200016bc = (DAT_200016bc & 0xfd) + 2;
      }
    }
    else if (uVar2 <= CONCAT11(DAT_20001ebf,DAT_20001ebe)) {
      DAT_200016ae = DAT_200016ae & 0xfd;
      DAT_200016bc = DAT_200016bc & 0xfd;
      DAT_20001a90 = 0;
    }
    if (DAT_20001ea4 == '\0') {
      DAT_200016ae = DAT_200016ae & 0xf7;
      DAT_200016bc = DAT_200016bc & 0xf7;
      DAT_20001a8e = 0;
    }
    else if (uVar3 < CONCAT11(DAT_20001eaf,DAT_20001eae)) {
      if (DAT_20001a8e < 0x31) {
        if (DAT_20001a8e < 0x19) {
          DAT_20001a8e = DAT_20001a8e + 1;
        }
        else {
          DAT_20001a8e = DAT_20001a8e + 1;
          DAT_200016bc = (DAT_200016bc & 0xf7) + 8;
        }
      }
      else {
        DAT_200016ae = (DAT_200016ae & 0xf7) + 8;
        DAT_200016bc = (DAT_200016bc & 0xf7) + 8;
      }
    }
    else if (uVar3 < CONCAT11(DAT_20001ead,DAT_20001eac)) {
      if (DAT_20001a8e < 0x1a) {
        if (DAT_20001a8e < 0x19) {
          DAT_20001a8e = DAT_20001a8e + 1;
        }
        else {
          DAT_200016bc = (DAT_200016bc & 0xf7) + 8;
        }
      }
      else {
        DAT_20001a8e = DAT_20001a8e - 1;
      }
    }
    else if (CONCAT11(DAT_20001eb1,DAT_20001eb0) <= uVar3) {
      DAT_200016ae = DAT_200016ae & 0xf7;
      DAT_200016bc = DAT_200016bc & 0xf7;
      DAT_20001a8e = 0;
    }
  }
  else {
    if (DAT_20001eb2 == '\0') {
      DAT_200016ae = DAT_200016ae & 0xfe;
      DAT_200016bc = DAT_200016bc & 0xfe;
      DAT_20001a8c = 0;
    }
    else if (CONCAT11(DAT_20001eb7,DAT_20001eb6) < uVar2) {
      if (DAT_20001a8c < 0x31) {
        if (DAT_20001a8c < 0x19) {
          DAT_20001a8c = DAT_20001a8c + 1;
        }
        else {
          DAT_20001a8c = DAT_20001a8c + 1;
          DAT_200016bc = (DAT_200016bc & 0xfe) + 1;
        }
      }
      else {
        DAT_200016ae = (DAT_200016ae & 0xfe) + 1;
        DAT_200016bc = (DAT_200016bc & 0xfe) + 1;
      }
    }
    else if (CONCAT11(DAT_20001eb5,DAT_20001eb4) < uVar2) {
      if (DAT_20001a8c < 0x1a) {
        if (DAT_20001a8c < 0x19) {
          DAT_20001a8c = DAT_20001a8c + 1;
        }
        else {
          DAT_200016bc = (DAT_200016bc & 0xfe) + 1;
        }
      }
      else {
        DAT_20001a8c = DAT_20001a8c - 1;
        DAT_200016bc = (DAT_200016bc & 0xfe) + 1;
      }
    }
    else if (uVar2 <= CONCAT11(DAT_20001eb9,DAT_20001eb8)) {
      DAT_200016ae = DAT_200016ae & 0xfe;
      DAT_200016bc = DAT_200016bc & 0xfe;
      DAT_20001a8c = 0;
    }
    if (DAT_20001ea4 == '\0') {
      DAT_200016ae = DAT_200016ae & 0xfb;
      DAT_200016bc = DAT_200016bc & 0xfb;
      DAT_20001a8a = 0;
    }
    else if (uVar3 < _DAT_20001ea8) {
      if (DAT_20001a8a < 0x31) {
        if (DAT_20001a8a < 0x19) {
          DAT_20001a8a = DAT_20001a8a + 1;
        }
        else {
          DAT_20001a8a = DAT_20001a8a + 1;
          DAT_200016bc = (DAT_200016bc & 0xfb) + 4;
        }
      }
      else {
        DAT_200016ae = (DAT_200016ae & 0xfb) + 4;
        DAT_200016bc = (DAT_200016bc & 0xfb) + 4;
      }
    }
    else if (uVar3 < _DAT_20001ea6) {
      if (DAT_20001a8a < 0x1a) {
        if (DAT_20001a8a < 0x19) {
          DAT_20001a8a = DAT_20001a8a + 1;
        }
        else {
          DAT_200016bc = (DAT_200016bc & 0xfb) + 4;
        }
      }
      else {
        DAT_20001a8a = DAT_20001a8a - 1;
        DAT_200016bc = (DAT_200016bc & 0xfb) + 4;
      }
    }
    else if (_DAT_20001eaa <= uVar3) {
      DAT_200016ae = DAT_200016ae & 0xfb;
      DAT_200016bc = DAT_200016bc & 0xfb;
      DAT_20001a8a = 0;
    }
  }
  return 0;
}



/* ==== 0800efd0 FUN_0800efd0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800efd0(void)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  
  if (DAT_20001eee == '\0') {
    DAT_200016ad = DAT_200016ad & 0xfe;
    DAT_200016bb = DAT_200016bb & 0xfe;
  }
  else {
    uVar1 = FUN_0800344e(DAT_2000046e,10);
    if (CONCAT11(DAT_20001ef3,DAT_20001ef2) < uVar1) {
      if (DAT_20001a6a < DAT_20001ef6) {
        DAT_20001a6a = DAT_20001a6a + 2;
      }
      else {
        DAT_200016ad = (DAT_200016ad & 0xfe) + 1;
      }
      if (DAT_20001a68 < DAT_20001ef6) {
        DAT_20001a68 = DAT_20001a68 + 2;
      }
      else {
        DAT_200016bb = (DAT_200016bb & 0xfe) + 1;
      }
    }
    else if (CONCAT11(DAT_20001ef1,DAT_20001ef0) < uVar1) {
      if (DAT_20001a68 < DAT_20001ef6) {
        DAT_20001a68 = DAT_20001a68 + 2;
      }
      else {
        DAT_200016bb = (DAT_200016bb & 0xfe) + 1;
      }
    }
    else if (uVar1 <= CONCAT11(DAT_20001ef5,DAT_20001ef4)) {
      DAT_20001a6a = 0;
      DAT_20001a68 = 0;
      DAT_200016ad = DAT_200016ad & 0xfe;
      DAT_200016bb = DAT_200016bb & 0xfe;
    }
  }
  if ((DAT_20001ee4 == '\0') || (9 < DAT_20001a88)) {
    DAT_200016ad = DAT_200016ad & 0xfd;
    DAT_200016bb = DAT_200016bb & 0xfd;
  }
  else {
    uVar1 = FUN_0800344e(DAT_20000470,10);
    if (uVar1 < _DAT_20001ee8) {
      if (DAT_20001a6e < DAT_20001eec) {
        DAT_20001a6e = DAT_20001a6e + 2;
      }
      else {
        DAT_200016ad = (DAT_200016ad & 0xfd) + 2;
      }
      if (DAT_20001a6c < DAT_20001eec) {
        DAT_20001a6c = DAT_20001a6c + 2;
      }
      else {
        DAT_200016bb = (DAT_200016bb & 0xfd) + 2;
      }
    }
    else if (uVar1 < _DAT_20001ee6) {
      if (DAT_20001a6c < DAT_20001eec) {
        DAT_20001a6c = DAT_20001a6c + 2;
      }
      else {
        DAT_200016bb = (DAT_200016bb & 0xfd) + 2;
      }
    }
    else if (_DAT_20001eea <= uVar1) {
      DAT_20001a6e = 0;
      DAT_20001a6c = 0;
      DAT_200016ad = DAT_200016ad & 0xfd;
      DAT_200016bb = DAT_200016bb & 0xfd;
    }
  }
  if (DAT_20000470 + 5000 < (uint)DAT_2000046e) {
    if (DAT_20001a7e < 100) {
      DAT_20001a7e = DAT_20001a7e + 1;
    }
    else {
      DAT_200016bb = (DAT_200016bb & 0xbf) + 0x40;
    }
  }
  else if ((uint)DAT_2000046e < DAT_20000470 + 0x9c4) {
    if (DAT_20001a7e == 0) {
      DAT_200016bb = DAT_200016bb & 0xbf;
    }
    else {
      DAT_20001a7e = DAT_20001a7e - 1;
    }
  }
  if ((DAT_200016bb & 1) == 0) {
    if ((DAT_200016bb & 3) >> 1 == 0) {
      for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
        (&DAT_2000168e)[uVar3] = 0;
      }
    }
    else {
      for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
        uVar2 = FUN_0800343a((&DAT_20002390)[uVar3],10);
        if (uVar2 < _DAT_20001ee6) {
          (&DAT_2000168e)[uVar3] = 1;
        }
        else {
          (&DAT_2000168e)[uVar3] = 0;
        }
      }
    }
  }
  else {
    for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
      uVar2 = FUN_0800343a((&DAT_20002390)[uVar3],10);
      if (CONCAT11(DAT_20001ef1,DAT_20001ef0) < uVar2) {
        (&DAT_2000168e)[uVar3] = 2;
      }
      else {
        (&DAT_2000168e)[uVar3] = 0;
      }
    }
  }
  return;
}



/* ==== 0800f308 FUN_0800f308 ==== */

void FUN_0800f308(void)

{
  DAT_200016ad = 0;
  DAT_200016ae = 0;
  DAT_200016b1 = 0;
  DAT_200016bb = 0;
  DAT_200016bc = 0;
  DAT_20001a6e = 0;
  DAT_20001a6c = 0;
  DAT_20001a76 = 0;
  DAT_20001a74 = 0;
  DAT_20001a80 = 0;
  return;
}



/* ==== 0800f334 FUN_0800f334 ==== */

void FUN_0800f334(void)

{
  DAT_200016ad = DAT_200016ad & 0xc0;
  DAT_200016ae = 0;
  DAT_200016b1 = 0;
  DAT_200016bb = 0;
  DAT_200016bc = 0;
  DAT_20001a6e = 0;
  DAT_20001a6c = 0;
  DAT_20001a76 = 0;
  DAT_20001a74 = 0;
  DAT_20001a80 = 0;
  return;
}



/* ==== 0800f368 FUN_0800f368 ==== */

void FUN_0800f368(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = (uint)CONCAT11(DAT_20001efd,DAT_20001efc) * 10;
  if (uVar1 < 0x1473c) {
    uVar1 = 0x1473c;
  }
  uVar2 = FUN_080033a2(&DAT_200020a4);
  if (uVar1 - 800 < uVar2) {
    FUN_080033c4(uVar1 - 800,&DAT_200020a4);
  }
  uVar2 = FUN_080033a2(&DAT_200020a4);
  if (uVar2 < 0x1441c) {
    FUN_080033c4(0x1441c,&DAT_200020a4);
  }
  if ((DAT_20000478 < 1) || (499 < DAT_20000478)) {
    DAT_20001a7a = 0;
  }
  else if ((DAT_200003c0 + 800 < DAT_20000308) && (DAT_200003c0 < uVar1 - 800)) {
    if (DAT_20001a7a < 100) {
      DAT_20001a7a = DAT_20001a7a + 1;
    }
    else {
      DAT_200003c0 = DAT_200003c0 + 1;
      iVar3 = FUN_080033a2(&DAT_200020a4);
      if (iVar3 + 100U < DAT_200003c0) {
        FUN_080033c4(DAT_200003c0,&DAT_200020a4);
        DAT_20001714 = 1;
      }
    }
  }
  else {
    DAT_20001a7a = 0;
  }
  if ((DAT_20000308 < uVar1) || (DAT_200002d4 < 999)) {
    DAT_20001a78 = 0;
    DAT_200016ae = DAT_200016ae & 0x7f;
  }
  else if (DAT_20001a78 < 600) {
    DAT_20001a78 = DAT_20001a78 + 2;
  }
  else {
    DAT_200016ae = (DAT_200016ae & 0x7f) + 0x80;
  }
  if ((DAT_200002d4 < 100) && (DAT_20001a88 < 10)) {
    if (DAT_20001a7c < 600) {
      DAT_20001a7c = DAT_20001a7c + 2;
    }
    else {
      DAT_200016bc = (DAT_200016bc & 0x7f) + 0x80;
    }
  }
  else {
    DAT_20001a7c = 0;
    DAT_200016bc = DAT_200016bc & 0x7f;
  }
  return;
}



/* ==== 0800f50c FUN_0800f50c ==== */

undefined4 FUN_0800f50c(void)

{
  undefined4 uVar1;
  
  if ((DAT_200016ad & 0xf0) == 0) {
    if ((DAT_200016bb & 0x30) == 0) {
      if ((DAT_200016ad & 5) == 0) {
        if ((DAT_200016bb & 5) == 0) {
          if ((DAT_200016ad & 10) == 0) {
            if ((DAT_200016bb & 10) == 0) {
              if ((DAT_200016ae & 0x33) == 0) {
                if ((DAT_200016bc & 0x53) == 0) {
                  if ((DAT_200016ae & 0x4c) == 0) {
                    if ((DAT_200016bc & 0x2c) == 0) {
                      if ((DAT_200016b1 & 0x20) == 0) {
                        DAT_20001a84 = ((uint)DAT_200016ad << 8 | DAT_200016ae & 0x7f) << 8 | (uint)DAT_200016b1;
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



/* ==== 0800f5f4 FUN_0800f5f4 ==== */

undefined4 FUN_0800f5f4(void)

{
  ushort uVar1;
  
  uVar1 = CONCAT11(DAT_20001678,DAT_20001677);
  if (DAT_20001e9c == '\0') {
    DAT_200016ae = DAT_200016ae & 0xef;
    DAT_200016bc = DAT_200016bc & 0xbf;
    DAT_20001a92 = 0;
  }
  else if (CONCAT11(DAT_20001ea1,DAT_20001ea0) < uVar1) {
    if (DAT_20001a92 < 0x31) {
      if (DAT_20001a92 < 0x19) {
        DAT_20001a92 = DAT_20001a92 + 1;
      }
      else {
        DAT_20001a92 = DAT_20001a92 + 1;
        DAT_200016bc = (DAT_200016bc & 0xbf) + 0x40;
      }
    }
    else {
      DAT_200016ae = (DAT_200016ae & 0xef) + 0x10;
      DAT_200016bc = (DAT_200016bc & 0xbf) + 0x40;
    }
  }
  else if (CONCAT11(DAT_20001e9f,DAT_20001e9e) < uVar1) {
    if (DAT_20001a92 < 0x1a) {
      if (DAT_20001a92 < 0x19) {
        DAT_20001a92 = DAT_20001a92 + 1;
      }
      else {
        DAT_200016bc = (DAT_200016bc & 0xbf) + 0x40;
      }
    }
    else {
      DAT_20001a92 = DAT_20001a92 - 1;
      DAT_200016bc = (DAT_200016bc & 0xbf) + 0x40;
    }
  }
  else if (uVar1 <= CONCAT11(DAT_20001ea3,DAT_20001ea2)) {
    DAT_200016ae = DAT_200016ae & 0xef;
    DAT_200016bc = DAT_200016bc & 0xbf;
    DAT_20001a92 = 0;
  }
  return 0;
}



/* ==== 0800f748 FUN_0800f748 ==== */

undefined4 FUN_0800f748(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = FUN_0800a220();
  if (iVar2 == 0) {
    DAT_200016ad = DAT_200016ad & 0x7f;
  }
  else {
    DAT_200016ad = (DAT_200016ad & 0x7f) + 0x80;
  }
  iVar2 = FUN_0800a1bc();
  if (iVar2 == 0) {
    DAT_200016ad = DAT_200016ad & 0xbf;
  }
  else {
    DAT_200016ad = (DAT_200016ad & 0xbf) + 0x40;
  }
  if (DAT_20001ec0 == '\0') {
    DAT_200016ad = DAT_200016ad & 0xdf;
    DAT_200016bb = DAT_200016bb & 0xdf;
  }
  else {
    sVar1 = FUN_0800344e(-DAT_20000478,10);
    iVar2 = (int)sVar1;
    if ((int)((uint)CONCAT11(DAT_20001ec5,DAT_20001ec4) * 100) < iVar2) {
      if (DAT_20001a5e < DAT_20001ec6) {
        DAT_20001a5e = DAT_20001a5e + 2;
      }
      else {
        DAT_200016ad = (DAT_200016ad & 0xdf) + 0x20;
      }
      if (DAT_20001a5c < DAT_20001ec6) {
        DAT_20001a5c = DAT_20001a5c + 2;
      }
      else {
        DAT_200016bb = (DAT_200016bb & 0xdf) + 0x20;
      }
      DAT_20001a60 = 0;
    }
    else if ((int)((uint)CONCAT11(DAT_20001ec3,DAT_20001ec2) * 100) < iVar2) {
      if (DAT_20001a5c < DAT_20001ec6) {
        DAT_20001a5c = DAT_20001a5c + 2;
      }
      else {
        DAT_200016bb = (DAT_200016bb & 0xdf) + 0x20;
      }
      DAT_20001a60 = 0;
    }
    else if (iVar2 < 100) {
      DAT_20001a5e = 0;
      DAT_20001a5c = 0;
      if (DAT_20001a60 < 100) {
        DAT_20001a60 = DAT_20001a60 + 1;
      }
      else {
        DAT_200016bb = DAT_200016bb & 0xdf;
      }
    }
  }
  if (DAT_20001ec8 == '\0') {
    DAT_200016ad = DAT_200016ad & 0xef;
    DAT_200016bb = DAT_200016bb & 0xef;
  }
  else {
    sVar1 = FUN_0800344e(DAT_20000478,10);
    iVar2 = (int)sVar1;
    if (DAT_20001a88 < 7) {
      iVar2 = 0;
    }
    if ((int)((uint)CONCAT11(DAT_20001ecd,DAT_20001ecc) * 100) < iVar2) {
      if (DAT_20001a66 < DAT_20001ece) {
        DAT_20001a66 = DAT_20001a66 + 2;
      }
      else {
        DAT_200016ad = (DAT_200016ad & 0xef) + 0x10;
      }
      if (DAT_20001a64 < DAT_20001ece) {
        DAT_20001a64 = DAT_20001a64 + 2;
      }
      else {
        DAT_200016bb = (DAT_200016bb & 0xef) + 0x10;
      }
    }
    else if ((int)((uint)CONCAT11(DAT_20001ecb,DAT_20001eca) * 100) < iVar2) {
      if (DAT_20001a64 < DAT_20001ece) {
        DAT_20001a64 = DAT_20001a64 + 2;
      }
      else {
        DAT_200016bb = (DAT_200016bb & 0xef) + 0x10;
      }
    }
    else if (iVar2 < 100) {
      DAT_20001a66 = 0;
      DAT_20001a64 = 0;
    }
  }
  return 0;
}



/* ==== 0800f9a8 FUN_0800f9a8 ==== */

undefined4 FUN_0800f9a8(void)

{
  int iVar1;
  
  if (CONCAT11(DAT_200016c4,DAT_200016c3) < 0x3d4) {
    if (CONCAT11(DAT_200016c4,DAT_200016c3) < 800) {
      if (DAT_20001a80 == 0) {
        DAT_200016bb = DAT_200016bb & 0x7f;
      }
      else {
        DAT_20001a80 = DAT_20001a80 - 1;
      }
    }
  }
  else if (DAT_20001a80 < 0x960) {
    DAT_20001a80 = DAT_20001a80 + 1;
  }
  else {
    DAT_200016bb = (DAT_200016bb & 0x7f) + 0x80;
  }
  iVar1 = FUN_0800a1e0();
  if (iVar1 == 0) {
    DAT_200016b1 = DAT_200016b1 & 0xdf;
  }
  else {
    DAT_200016b1 = (DAT_200016b1 & 0xdf) + 0x20;
  }
  return 0;
}



/* ==== 0800fa5c FUN_0800fa5c ==== */

undefined4 FUN_0800fa5c(void)

{
  ushort uVar1;
  
  uVar1 = CONCAT11(DAT_2000167a,DAT_20001679);
  if (DAT_20001e88 == '\0') {
    DAT_20001a96 = 0;
    DAT_200016bc = DAT_200016bc & 0xcf;
    DAT_200016ae = DAT_200016ae & 0x9f;
    DAT_20001a94 = 0;
  }
  else if (CONCAT11(DAT_20001e93,DAT_20001e92) < uVar1) {
    if (DAT_20001a96 < 0x31) {
      if (DAT_20001a96 < 0x19) {
        DAT_20001a96 = DAT_20001a96 + 1;
      }
      else {
        DAT_20001a96 = DAT_20001a96 + 1;
        DAT_200016bc = (DAT_200016bc & 0xef) + 0x10;
      }
    }
    else {
      DAT_200016ae = (DAT_200016ae & 0xdf) + 0x20;
      DAT_200016bc = (DAT_200016bc & 0xef) + 0x10;
    }
    DAT_20001a94 = 0;
    DAT_200016ae = DAT_200016ae & 0xbf;
    DAT_200016bc = DAT_200016bc & 0xdf;
  }
  else if (CONCAT11(DAT_20001e91,DAT_20001e90) < uVar1) {
    if (DAT_20001a96 < 0x1a) {
      if (DAT_20001a96 < 0x19) {
        DAT_20001a96 = DAT_20001a96 + 1;
      }
      else {
        DAT_200016bc = (DAT_200016bc & 0xef) + 0x10;
      }
    }
    else {
      DAT_20001a96 = DAT_20001a96 - 1;
      DAT_200016bc = (DAT_200016bc & 0xef) + 0x10;
    }
    DAT_20001a94 = 0;
    DAT_200016ae = DAT_200016ae & 0xbf;
    DAT_200016bc = DAT_200016bc & 0xdf;
  }
  else if (CONCAT11(DAT_20001e95,DAT_20001e94) < uVar1) {
    DAT_20001a94 = 0;
    DAT_200016ae = DAT_200016ae & 0xbf;
    DAT_200016bc = DAT_200016bc & 0xdf;
  }
  else if (CONCAT11(DAT_20001e8f,DAT_20001e8e) < uVar1) {
    DAT_20001a96 = 0;
    DAT_20001a94 = 0;
    DAT_200016ae = DAT_200016ae & 0x9f;
    DAT_200016bc = DAT_200016bc & 0xcf;
  }
  else if (CONCAT11(DAT_20001e8b,DAT_20001e8a) < uVar1) {
    DAT_20001a96 = 0;
    DAT_200016ae = DAT_200016ae & 0xdf;
    DAT_200016bc = DAT_200016bc & 0xef;
  }
  else if (CONCAT11(DAT_20001e8d,DAT_20001e8c) < uVar1) {
    DAT_200016ae = DAT_200016ae & 0xdf;
    DAT_20001a96 = 0;
    if (DAT_20001a94 < 0x1a) {
      if (DAT_20001a94 < 0x19) {
        DAT_20001a94 = DAT_20001a94 + 1;
        DAT_200016bc = DAT_200016bc & 0xef;
      }
      else {
        DAT_200016bc = (DAT_200016bc & 0xcf) + 0x20;
      }
    }
    else {
      DAT_20001a94 = DAT_20001a94 - 1;
      DAT_200016bc = (DAT_200016bc & 0xcf) + 0x20;
    }
  }
  else {
    DAT_20001a96 = 0;
    if (DAT_20001a94 < 0x31) {
      if (DAT_20001a94 < 0x19) {
        DAT_20001a94 = DAT_20001a94 + 1;
        DAT_200016ae = DAT_200016ae & 0xdf;
        DAT_200016bc = DAT_200016bc & 0xef;
      }
      else {
        DAT_20001a94 = DAT_20001a94 + 1;
        DAT_200016ae = DAT_200016ae & 0xdf;
        DAT_200016bc = (DAT_200016bc & 0xcf) + 0x20;
      }
    }
    else {
      DAT_200016ae = (DAT_200016ae & 0x9f) + 0x40;
      DAT_200016bc = (DAT_200016bc & 0xcf) + 0x20;
    }
  }
  return 0;
}



/* ==== 0800fdc8 FUN_0800fdc8 ==== */

void FUN_0800fdc8(void)

{
  DAT_20001a98 = FUN_080093d0();
  DAT_20001a9a = 0x32 < DAT_20001a98;
  return;
}



/* ==== 0800fdf4 FUN_0800fdf4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800fdf4(void)

{
  uint uVar1;
  int extraout_r1;
  int extraout_r1_00;
  
  FUN_0800f748();
  uVar1 = FUN_080033a2(&DAT_20001703);
  if (0x1e < uVar1) {
    FUN_0800efd0();
  }
  FUN_0800e870();
  FUN_0800f368();
  FUN_0800ea80();
  FUN_0800f5f4();
  FUN_0800fa5c();
  FUN_0800f9a8();
  if ((DAT_20000478 < 0xc9) || (DAT_200016cd == '\0')) {
    if (DAT_20001a88 != 0) {
      DAT_20001a88 = DAT_20001a88 - 1;
    }
  }
  else if (DAT_20001a88 < 0x14) {
    DAT_20001a88 = DAT_20001a88 + 1;
  }
  if (_DAT_200016ec == 0) {
    DAT_20000400 = 0;
  }
  else {
    DAT_20000400 = DAT_20000400 + 1;
    if (DAT_20000400 < 1000) {
      FUN_0800344e(DAT_20000400,0xfa);
      if (extraout_r1 == 0x32) {
        FUN_0800bbc4(0x50);
      }
    }
    else {
      FUN_0800344e(DAT_20000400,2000);
      if (extraout_r1_00 == 100) {
        FUN_0800bbc4(0x50);
      }
    }
    if (DAT_20001a84 != DAT_20000404) {
      DAT_20000400 = 0x14;
    }
  }
  DAT_20000404 = DAT_20001a84;
  if (DAT_200016c5 < 0x65) {
    if (DAT_200016c5 < 0x50) {
      if (DAT_20001a9b < 0x32) {
        DAT_20001a9b = DAT_20001a9b + 1;
      }
      else {
        DAT_200016b1 = (DAT_200016b1 & 0xf7) + 8;
      }
    }
  }
  else if (DAT_20001a9b != 0) {
    DAT_20001a9b = DAT_20001a9b - 1;
  }
  return 0;
}



/* ==== 0800ff44 vec-14_0800ff44 ==== */

void vec_14_0800ff44(void)

{
  DAT_200006ec = DAT_200006ec + 1;
  return;
}



/* ==== 0800ff8e FUN_0800ff8e ==== */

bool FUN_0800ff8e(undefined4 *param_1)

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



/* ==== 0800ffdc FUN_0800ffdc ==== */

void FUN_0800ffdc(undefined1 *param_1,uint param_2,undefined1 *param_3)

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



/* ==== 0801002c vec31_0801002c ==== */

void vec31_0801002c(void)

{
  FUN_08006b60(0x1f);
  return;
}



/* ==== 08010036 FUN_08010036 ==== */

undefined4 FUN_08010036(byte *param_1,uint param_2,undefined1 *param_3)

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
      FUN_0800ffdc(param_1,param_2,param_3);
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
        FUN_0800ff8e(uVar2 << 9);
        FUN_0800ffdc(uVar2 << 9,0x200,local_228);
      }
      else {
        FUN_0800ff8e(uVar2 << 9);
        FUN_0800ff8e((uVar2 + 1) * 0x200);
        FUN_0800ffdc(uVar2 << 9,0x400,local_228);
      }
    }
  }
  else {
    local_24 = 0x80;
  }
  return local_24;
}


