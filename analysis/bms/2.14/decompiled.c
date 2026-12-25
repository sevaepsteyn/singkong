/* Automatic Ghidra output, not original source. Types, names and control flow may be wrong. */

/* ==== 080030d0 FUN_080030d0 ==== */

/* WARNING: Removing unreachable block (ram,0x080030e8) */
/* WARNING: Removing unreachable block (ram,0x080030fa) */

void FUN_080030d0(void)

{
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x80035fe)(&DAT_08011eac,&DAT_20000200,0x6b4);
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
  FUN_08008690();
  FUN_080030d0();
  FUN_08003130();
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x80035fe)(&DAT_08011eac,&DAT_20000200,0x6b4);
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
  return 0x20003f0820003a08;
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
  FUN_0800eac4(uVar1);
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
  return &DAT_200039a8;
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
  FUN_0800f6c8();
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
  FUN_0800725c(0x16);
  DAT_40045002 = 8;
  DAT_40045006 = 0;
  DAT_40045000 = DAT_40045000 & 0xfe | 1;
  DAT_40045008 = param_1;
  for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1) {
    DAT_40045000 = DAT_40045000 | 0x80;
    do {
      iVar2 = FUN_0800745c(0x16);
    } while (iVar2 == 0);
    FUN_08006f74(0x16);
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
  
  FUN_0800725c(0x16);
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 | 1;
  DAT_40045000 = 0;
  FUN_08006f74(0x16);
  FUN_0800957c(0x16);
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
  FUN_0800725c(0x16);
  FUN_08006f74(0x16);
  FUN_0800957c(0x16);
  return;
}



/* ==== 080037ac FUN_080037ac ==== */

void FUN_080037ac(int param_1)

{
  FUN_08007eac((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4],5);
  FUN_08007e80((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_08007e80((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_08003818();
  FUN_0800807c((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_08003818();
  FUN_08007e80((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_08003818();
  return;
}



/* ==== 08003818 FUN_08003818 ==== */

void FUN_08003818(void)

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



/* ==== 08003830 FUN_08003830 ==== */

void FUN_08003830(int param_1)

{
  FUN_08007eac((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4],5);
  FUN_08007e80((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_0800807c((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_08003818();
  FUN_0800807c((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_08003818();
  FUN_08007e80((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_08003818();
  return;
}



/* ==== 0800389c FUN_0800389c ==== */

uint FUN_0800389c(int param_1)

{
  byte bVar1;
  int iVar2;
  uint unaff_r5;
  
  FUN_08007eac((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4],0);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007e80((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
    FUN_08003818();
    FUN_0800807c((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
    FUN_08003818();
    unaff_r5 = (unaff_r5 & 0x7f) << 1;
    iVar2 = FUN_08007e94((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
    if (iVar2 != 0) {
      unaff_r5 = unaff_r5 | 1;
    }
  }
  FUN_08007e80((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  return unaff_r5;
}



/* ==== 08003920 FUN_08003920 ==== */

void FUN_08003920(uint param_1,int param_2)

{
  byte bVar1;
  
  FUN_08007eac((&DAT_20000686)[param_2 * 4],(&DAT_20000687)[param_2 * 4],5);
  FUN_08007e80((&DAT_20000684)[param_2 * 4],(&DAT_20000685)[param_2 * 4]);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007e80((&DAT_20000686)[param_2 * 4],(&DAT_20000687)[param_2 * 4]);
    }
    else {
      FUN_0800807c((&DAT_20000686)[param_2 * 4],(&DAT_20000687)[param_2 * 4]);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08003818();
    FUN_0800807c((&DAT_20000684)[param_2 * 4],(&DAT_20000685)[param_2 * 4]);
    FUN_08003818();
    FUN_08007e80((&DAT_20000684)[param_2 * 4],(&DAT_20000685)[param_2 * 4]);
    FUN_08003818();
  }
  return;
}



/* ==== 080039bc FUN_080039bc ==== */

undefined4 FUN_080039bc(int param_1)

{
  FUN_08007eac((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4],5);
  FUN_0800807c((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_0800807c((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_08003818();
  FUN_08007e80((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_08003818();
  FUN_08007e80((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_08003818();
  return 1;
}



/* ==== 08003a2c FUN_08003a2c ==== */

void FUN_08003a2c(int param_1)

{
  FUN_08007eac((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4],5);
  FUN_08007e80((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_08007e80((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_08003818();
  FUN_0800807c((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_08003818();
  FUN_0800807c((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_08003818();
  return;
}



/* ==== 08003a9c FUN_08003a9c ==== */

undefined4 FUN_08003a9c(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 9999;
  FUN_08007eac((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4],0);
  FUN_0800807c((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
  FUN_08003818();
  FUN_0800807c((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
  FUN_08003818();
  do {
    iVar1 = FUN_08007e94((&DAT_20000686)[param_1 * 4],(&DAT_20000687)[param_1 * 4]);
    if (iVar1 == 0) {
      FUN_08007e80((&DAT_20000684)[param_1 * 4],(&DAT_20000685)[param_1 * 4]);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_08003a2c(param_1);
  return 0;
}



/* ==== 08003b24 FUN_08003b24 ==== */

void FUN_08003b24(void)

{
  FUN_08007eac(DAT_20000684,DAT_20000685,5);
  FUN_08007eac(DAT_20000686,DAT_20000687,5);
  return;
}



/* ==== 08003b44 FUN_08003b44 ==== */

undefined4 FUN_08003b44(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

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
  iVar2 = FUN_080039bc(param_1);
  if (iVar2 == 0) {
    FUN_08003a2c(param_1);
    uVar3 = 0;
  }
  else {
    FUN_08003920(0x40,param_1);
    iVar2 = FUN_08003a9c(param_1);
    if (iVar2 == 0) {
      FUN_08003a2c(param_1);
      uVar3 = 0;
    }
    else {
      FUN_08003920(local_20,param_1);
      iVar2 = FUN_08003a9c(param_1);
      if (iVar2 == 0) {
        FUN_08003a2c(param_1);
        uVar3 = 0;
      }
      else {
        iVar2 = FUN_080039bc(param_1);
        if (iVar2 == 0) {
          FUN_08003a2c(param_1);
          uVar3 = 0;
        }
        else {
          FUN_08003920(0x41,param_1);
          iVar2 = FUN_08003a9c(param_1);
          if (iVar2 == 0) {
            FUN_08003a2c(param_1);
            uVar3 = 0;
          }
          else {
            uVar3 = FUN_0800cec4(0x40,0);
            uVar3 = FUN_0800cec4(local_20,uVar3);
            uVar3 = FUN_0800cec4(0x41,uVar3);
            for (uVar5 = 0; (int)uVar5 < param_4; uVar5 = uVar5 + 1 & 0xffff) {
              bVar1 = FUN_0800389c(param_1);
              local_144[uVar5 * 2] = bVar1;
              FUN_080037ac(param_1);
              bVar1 = FUN_0800389c(param_1);
              local_144[uVar5 * 2 + 1] = bVar1;
              if ((int)(uVar5 + 1) < param_4) {
                FUN_080037ac(param_1);
              }
              else {
                FUN_08003830(param_1);
              }
            }
            FUN_08003a2c(param_1);
            for (uVar5 = 0; (int)uVar5 < param_4; uVar5 = uVar5 + 1 & 0xffff) {
              uVar4 = FUN_0800cec4(local_144[uVar5 * 2],uVar3);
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



/* ==== 08003c72 FUN_08003c72 ==== */

undefined4 FUN_08003c72(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined4 local_28;
  
  iVar1 = FUN_080039bc(param_1);
  if (iVar1 == 0) {
    FUN_08003a2c(param_1);
    uVar2 = 0;
  }
  else {
    FUN_08003920(0x40,param_1);
    iVar1 = FUN_08003a9c(param_1);
    if (iVar1 == 0) {
      FUN_08003a2c(param_1);
      uVar2 = 0;
    }
    else {
      FUN_08003920(param_2,param_1);
      iVar1 = FUN_08003a9c(param_1);
      if (iVar1 == 0) {
        FUN_08003a2c(param_1);
        uVar2 = 0;
      }
      else {
        uVar2 = FUN_0800cec4(0x40,0);
        local_28 = FUN_0800cec4(param_2,uVar2);
        for (uVar3 = 0; (int)uVar3 < param_4; uVar3 = uVar3 + 1 & 0xff) {
          uVar2 = FUN_0800cec4(*(undefined1 *)(param_3 + uVar3),local_28);
          FUN_08003920(*(undefined1 *)(param_3 + uVar3),param_1);
          iVar1 = FUN_08003a9c(param_1);
          if (iVar1 == 0) {
            FUN_08003a2c(param_1);
            return 0;
          }
          FUN_08003920(uVar2,param_1);
          iVar1 = FUN_08003a9c(param_1);
          if (iVar1 == 0) {
            FUN_08003a2c(param_1);
            return 0;
          }
          local_28 = 0;
        }
        FUN_08003a2c(param_1);
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}



/* ==== 08003d3c FUN_08003d3c ==== */

void FUN_08003d3c(void)

{
  FUN_08007e80(3,7);
  FUN_08007e80(3,8);
  FUN_08003d6c();
  FUN_0800807c(3,7);
  FUN_08003d6c();
  FUN_08007e80(3,7);
  FUN_08003d6c();
  return;
}



/* ==== 08003d6c FUN_08003d6c ==== */

void FUN_08003d6c(void)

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



/* ==== 08003d84 FUN_08003d84 ==== */

void FUN_08003d84(void)

{
  FUN_08007e80(3,7);
  FUN_0800807c(3,8);
  FUN_08003d6c();
  FUN_0800807c(3,7);
  FUN_08003d6c();
  FUN_08007e80(3,7);
  FUN_08003d6c();
  return;
}



/* ==== 08003db4 FUN_08003db4 ==== */

uint FUN_08003db4(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_0800807c(3,8);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007e80(3,7);
    FUN_08003d6c();
    FUN_0800807c(3,7);
    FUN_08003d6c();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_08007e94(3,8);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08007e80(3,7);
  return unaff_r4;
}



/* ==== 08003e02 FUN_08003e02 ==== */

void FUN_08003e02(uint param_1)

{
  byte bVar1;
  
  FUN_08007e80(3,7);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007e80(3,8);
    }
    else {
      FUN_0800807c(3,8);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08003d6c();
    FUN_0800807c(3,7);
    FUN_08003d6c();
    FUN_08007e80(3,7);
    FUN_08003d6c();
  }
  FUN_08007e80(3,7);
  return;
}



/* ==== 08003e60 FUN_08003e60 ==== */

undefined4 FUN_08003e60(void)

{
  FUN_0800807c(3,8);
  FUN_0800807c(3,7);
  FUN_08003d6c();
  FUN_08007e80(3,8);
  FUN_08003d6c();
  FUN_08007e80(3,8);
  FUN_08003d6c();
  return 1;
}



/* ==== 08003e92 FUN_08003e92 ==== */

void FUN_08003e92(void)

{
  FUN_08007e80(3,7);
  FUN_08007e80(3,8);
  FUN_08003d6c();
  FUN_0800807c(3,7);
  FUN_08003d6c();
  FUN_0800807c(3,8);
  FUN_08003d6c();
  return;
}



/* ==== 08003ec2 FUN_08003ec2 ==== */

undefined4 FUN_08003ec2(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_0800807c(3,8);
  FUN_08003d6c();
  FUN_0800807c(3,7);
  FUN_08003d6c();
  do {
    iVar1 = FUN_08007e94(3,8);
    if (iVar1 == 0) {
      FUN_08007e80(3,7);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_08003e92();
  return 0;
}



/* ==== 08003f06 FUN_08003f06 ==== */

void FUN_08003f06(void)

{
  FUN_08007eac(0,10);
  FUN_08007eac(3,9,5);
  FUN_08007e80(3,9);
  FUN_08007eac(3,7,5);
  FUN_08007e80(3,7);
  FUN_08007eac(3,8,5);
  FUN_08007e80(3,8);
  return;
}



/* ==== 08003f4a FUN_08003f4a ==== */

void FUN_08003f4a(void)

{
  FUN_08007eac(3,9,4);
  FUN_08007eac(3,7,5);
  FUN_08007eac(3,8,5);
  FUN_0800807c(3,9);
  FUN_0800807c(3,8);
  FUN_0800807c(3,7);
  return;
}



/* ==== 08003f84 FUN_08003f84 ==== */

undefined4 FUN_08003f84(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08003e60();
  if (iVar1 == 0) {
    FUN_08003e92();
    uVar2 = 0;
  }
  else {
    FUN_08003e02(0x70);
    iVar1 = FUN_08003ec2();
    if (iVar1 == 0) {
      FUN_08003e92();
      uVar2 = 0;
    }
    else {
      FUN_08003e02(0xbe);
      iVar1 = FUN_08003ec2();
      if (iVar1 == 0) {
        FUN_08003e92();
        uVar2 = 0;
      }
      else {
        FUN_08003e02(8);
        iVar1 = FUN_08003ec2();
        if (iVar1 == 0) {
          FUN_08003e92();
          uVar2 = 0;
        }
        else {
          FUN_08003e02(0);
          iVar1 = FUN_08003ec2();
          if (iVar1 == 0) {
            FUN_08003e92();
            uVar2 = 0;
          }
          else {
            FUN_08003e92();
            uVar2 = 1;
          }
        }
      }
    }
  }
  return uVar2;
}



/* ==== 08003ff6 FUN_08003ff6 ==== */

undefined4 FUN_08003ff6(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_08003e60();
  if (iVar2 == 0) {
    FUN_08003e92();
    uVar3 = 0;
  }
  else {
    FUN_08003e02(0x71);
    iVar2 = FUN_08003ec2();
    if (iVar2 == 0) {
      FUN_08003e92();
      uVar3 = 0;
    }
    else {
      for (uVar4 = 0; uVar4 < 6; uVar4 = uVar4 + 1 & 0xff) {
        uVar1 = FUN_08003db4();
        *(undefined1 *)(param_1 + uVar4) = uVar1;
        if (uVar4 + 1 < 6) {
          FUN_08003d3c();
        }
        else {
          FUN_08003d84();
        }
      }
      FUN_08003e92();
      uVar3 = 1;
    }
  }
  return uVar3;
}



/* ==== 0800404a FUN_0800404a ==== */

short FUN_0800404a(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = FUN_08003e60();
  if (iVar2 == 0) {
    FUN_08003e92();
    sVar1 = 0;
  }
  else {
    FUN_08003e02(0x71);
    iVar2 = FUN_08003ec2();
    if (iVar2 == 0) {
      FUN_08003e92();
      sVar1 = 0;
    }
    else {
      sVar1 = FUN_08003db4();
      FUN_08003d84();
      FUN_08003e92();
      sVar1 = sVar1 * 0x100 + 1;
    }
  }
  return sVar1;
}



/* ==== 08004088 FUN_08004088 ==== */

undefined4 FUN_08004088(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08003e60();
  if (iVar1 == 0) {
    FUN_08003e92();
    uVar2 = 0;
  }
  else {
    FUN_08003e02(0x70);
    iVar1 = FUN_08003ec2();
    if (iVar1 == 0) {
      FUN_08003e92();
      uVar2 = 0;
    }
    else {
      FUN_08003e02(0xba);
      FUN_08003ec2();
      FUN_08003e92();
      uVar2 = 1;
    }
  }
  return uVar2;
}



/* ==== 080040c2 FUN_080040c2 ==== */

undefined4 FUN_080040c2(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08003e60();
  if (iVar1 == 0) {
    FUN_08003e92();
    uVar2 = 0;
  }
  else {
    FUN_08003e02(0x70);
    iVar1 = FUN_08003ec2();
    if (iVar1 == 0) {
      FUN_08003e92();
      uVar2 = 0;
    }
    else {
      FUN_08003e02(0xac);
      iVar1 = FUN_08003ec2();
      if (iVar1 == 0) {
        FUN_08003e92();
        uVar2 = 0;
      }
      else {
        FUN_08003e02(0x33);
        iVar1 = FUN_08003ec2();
        if (iVar1 == 0) {
          FUN_08003e92();
          uVar2 = 0;
        }
        else {
          FUN_08003e02(0);
          iVar1 = FUN_08003ec2();
          if (iVar1 == 0) {
            FUN_08003e92();
            uVar2 = 0;
          }
          else {
            FUN_08003e92();
            uVar2 = 1;
          }
        }
      }
    }
  }
  return uVar2;
}



/* ==== 08004134 FUN_08004134 ==== */

void FUN_08004134(void)

{
  FUN_08003f4a();
  return;
}



/* ==== 0800413c FUN_0800413c ==== */

void FUN_0800413c(void)

{
  uint uVar1;
  
  if (DAT_20000568 == '\0') {
    FUN_08004088();
    DAT_20000568 = '\x01';
  }
  else if (DAT_20000568 == '\x01') {
    uVar1 = FUN_0800404a();
    if ((uVar1 & 1) != 0) {
      if ((uVar1 & 0x800) == 0) {
        FUN_08003f84();
      }
      else {
        FUN_080040c2();
        DAT_20000568 = '\x03';
      }
    }
  }
  else if (DAT_20000568 == '\x02') {
    FUN_080040c2();
    DAT_20000568 = '\x03';
  }
  else if (DAT_20000568 == '\x03') {
    FUN_08003ff6(&DAT_2000056a);
    FUN_0800ce44();
    DAT_20000568 = '\0';
  }
  return;
}



/* ==== 080041b8 FUN_080041b8 ==== */

void FUN_080041b8(void)

{
  FUN_08003f06();
  return;
}



/* ==== 080041c0 FUN_080041c0 ==== */

void FUN_080041c0(void)

{
  FUN_08003f4a();
  return;
}



/* ==== 080041c8 FUN_080041c8 ==== */

void FUN_080041c8(void)

{
  FUN_08007e80(3,0xb);
  FUN_08007e80(3,10);
  FUN_080041f8();
  FUN_0800807c(3,0xb);
  FUN_080041f8();
  FUN_08007e80(3,0xb);
  FUN_080041f8();
  return;
}



/* ==== 080041f8 FUN_080041f8 ==== */

void FUN_080041f8(void)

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



/* ==== 08004210 FUN_08004210 ==== */

void FUN_08004210(void)

{
  FUN_08007e80(3,0xb);
  FUN_0800807c(3,10);
  FUN_080041f8();
  FUN_0800807c(3,0xb);
  FUN_080041f8();
  FUN_08007e80(3,0xb);
  FUN_080041f8();
  return;
}



/* ==== 08004240 FUN_08004240 ==== */

uint FUN_08004240(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_0800807c(3,10);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007e80(3,0xb);
    FUN_080041f8();
    FUN_0800807c(3,0xb);
    FUN_080041f8();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_08007e94(3,10);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08007e80(3,0xb);
  return unaff_r4;
}



/* ==== 0800428e FUN_0800428e ==== */

void FUN_0800428e(uint param_1)

{
  byte bVar1;
  
  FUN_08007e80(3,0xb);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007e80(3,10);
    }
    else {
      FUN_0800807c(3,10);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_080041f8();
    FUN_0800807c(3,0xb);
    FUN_080041f8();
    FUN_08007e80(3,0xb);
    FUN_080041f8();
  }
  FUN_08007e80(3,0xb);
  return;
}



/* ==== 080042ec FUN_080042ec ==== */

void FUN_080042ec(void)

{
  FUN_0800fd30();
  return;
}



/* ==== 080042f4 FUN_080042f4 ==== */

void FUN_080042f4(void)

{
  FUN_0800fd30();
  return;
}



/* ==== 080042fc FUN_080042fc ==== */

undefined4 FUN_080042fc(void)

{
  return 0;
}



/* ==== 08004304 FUN_08004304 ==== */

undefined4 FUN_08004304(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_0800807c(3,10);
  FUN_0800807c(3,0xb);
  FUN_080041f8();
  iVar1 = FUN_08007e94(3,10);
  uVar2 = 0;
  if (iVar1 != 0) {
    FUN_08007e80(3,10);
    FUN_080041f8();
    iVar1 = FUN_08007e94(3,10);
    if (iVar1 == 0) {
      FUN_08007e80(3,10);
      FUN_080041f8();
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* ==== 08004354 FUN_08004354 ==== */

void FUN_08004354(void)

{
  FUN_08007e80(3,0xb);
  FUN_08007e80(3,10);
  FUN_080041f8();
  FUN_0800807c(3,0xb);
  FUN_080041f8();
  FUN_0800807c(3,10);
  FUN_080041f8();
  return;
}



/* ==== 08004384 FUN_08004384 ==== */

undefined4 FUN_08004384(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_0800807c(3,10);
  FUN_080041f8();
  FUN_0800807c(3,0xb);
  FUN_080041f8();
  do {
    iVar1 = FUN_08007e94(3,10);
    if (iVar1 == 0) {
      FUN_08007e80(3,0xb);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_08004354();
  return 0;
}



/* ==== 080043c8 FUN_080043c8 ==== */

void FUN_080043c8(void)

{
  FUN_08007eac(3,0xb,5);
  FUN_0800807c(3,0xb);
  FUN_08007eac(3,10,5);
  FUN_0800807c(3,10);
  return;
}



/* ==== 080043f0 FUN_080043f0 ==== */

void FUN_080043f0(void)

{
  FUN_08007eac(3,0xb,5);
  FUN_08007eac(3,10,5);
  return;
}



/* ==== 08004408 FUN_08004408 ==== */

undefined4 FUN_08004408(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08004304();
  if (iVar1 == 0) {
    FUN_08004354();
    uVar2 = 0;
  }
  else {
    FUN_0800428e(100);
    iVar1 = FUN_08004384();
    if (iVar1 == 0) {
      FUN_08004354();
      uVar2 = 0;
    }
    else {
      FUN_0800428e(param_1);
      iVar1 = FUN_08004384();
      if (iVar1 == 0) {
        FUN_08004354();
        uVar2 = 0;
      }
      else {
        FUN_0800428e(param_2);
        iVar1 = FUN_08004384();
        if (iVar1 == 0) {
          FUN_08004354();
          uVar2 = 0;
        }
        else {
          FUN_08004354();
          uVar2 = 1;
        }
      }
    }
  }
  return uVar2;
}



/* ==== 08004468 FUN_08004468 ==== */

undefined4 FUN_08004468(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_08004304();
  if (iVar2 == 0) {
    FUN_08004354();
    uVar3 = 0;
  }
  else {
    FUN_0800428e(0x65);
    iVar2 = FUN_08004384();
    if (iVar2 == 0) {
      FUN_08004354();
      uVar3 = 0;
    }
    else {
      for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1 & 0xff) {
        uVar1 = FUN_08004240();
        *(undefined1 *)(param_1 + uVar4) = uVar1;
        if (uVar4 + 1 < 8) {
          FUN_080041c8();
        }
        else {
          FUN_08004210();
        }
      }
      FUN_08004354();
      uVar3 = 1;
    }
  }
  return uVar3;
}



/* ==== 080044bc FUN_080044bc ==== */

undefined4 FUN_080044bc(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = FUN_08004304();
  if (iVar1 == 0) {
    FUN_08004354();
    uVar2 = 0;
  }
  else {
    FUN_0800428e(100);
    iVar1 = FUN_08004384();
    if (iVar1 == 0) {
      FUN_08004354();
      uVar2 = 0;
    }
    else {
      FUN_0800428e(0);
      iVar1 = FUN_08004384();
      if (iVar1 == 0) {
        FUN_08004354();
        uVar2 = 0;
      }
      else {
        for (uVar3 = 0; uVar3 < 7; uVar3 = uVar3 + 1 & 0xff) {
          FUN_0800428e(*(undefined1 *)(param_1 + uVar3));
          iVar1 = FUN_08004384();
          if (iVar1 == 0) {
            FUN_08004354();
            return 0;
          }
        }
        FUN_08004354();
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}



/* ==== 08004528 FUN_08004528 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08004528(void)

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
    FUN_0800807c(2,6);
  case 1:
    iVar5 = FUN_0800e050();
    if (iVar5 == 0) {
      FUN_0800e02c(1);
      DAT_2000188a = '\x01';
    }
    else {
      iVar5 = FUN_080033a2(&DAT_2000221c);
      if (iVar5 != 0x20220430) {
        FUN_0800e02c(0);
        DAT_2000188a = '\x01';
      }
    }
    if (CONCAT11(DAT_20001889,DAT_20001888) == 0) {
      FUN_08009a7c(DAT_20002030,(uint)DAT_20002032 * 0x19,0x28,5000,CONCAT11(DAT_20002117,DAT_20002116),(uint)DAT_2000202e * 0x19);
    }
    else {
      FUN_08009a7c(5,500,0x14,1000,CONCAT11(DAT_20002117,DAT_20002116),900);
    }
    FUN_0800a0b4((uint)CONCAT11(DAT_20002091,DAT_20002090) * 10,(uint)CONCAT11(DAT_20002093,DAT_20002092) * 10);
    DAT_200020c9 = 0;
    iVar5 = FUN_0800e82c();
    if (iVar5 == 0) {
      FUN_0800e808();
      DAT_2000188b = '\x01';
    }
    if (DAT_2000188d != '\0') {
      DAT_2000188d = '\0';
      iVar5 = FUN_080033a2(&DAT_2000222c);
      FUN_080033c4(iVar5 + 1,&DAT_2000222c);
      DAT_2000188b = '\x01';
    }
    FUN_080033a2(&DAT_2000223c);
    FUN_0800f7f8();
    iVar5 = FUN_080033a2(&DAT_20002230);
    uVar4 = FUN_0800f8a0(_DAT_200017f2,iVar5 + (uint)CONCAT11(DAT_2000188f,DAT_2000188e));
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
        FUN_0800ced8(1);
      }
      else {
        FUN_0800ced8(0x30);
      }
      DAT_2000188c = 3;
    }
  case 3:
    uVar6 = FUN_080033a2(&DAT_2000187a);
    if (10 < uVar6) {
      FUN_08011498();
    }
    FUN_0800c6d4();
    iVar5 = FUN_0800c1b8();
    if ((iVar5 == 4) || (iVar5 == 5)) {
      FUN_080084e0();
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
  uVar6 = FUN_08007e94(0,3);
  DAT_20001836 = ~(byte)(uVar6 >> 3) & 1;
  uVar6 = FUN_08007e94(2,5);
  DAT_20001834 = (undefined1)((uVar6 & 0x20) >> 5);
  uVar6 = FUN_08007e94(2,10);
  DAT_20001835 = ~(byte)(uVar6 >> 10) & 1;
  uVar6 = FUN_08007e94(2,7);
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
    FUN_0800e0b8();
    sVar1 = CONCAT11(DAT_20001850,DAT_2000184f);
    DAT_2000188a = '\0';
  }
  DAT_20001850 = (byte)((ushort)sVar1 >> 8);
  DAT_2000184f = (byte)sVar1;
  if (DAT_2000188b != '\0') {
    FUN_0800e85c();
    sVar1 = CONCAT11(DAT_20001850,DAT_2000184f);
    DAT_2000188b = '\0';
  }
  DAT_20001850 = (byte)((ushort)sVar1 >> 8);
  DAT_2000184f = (byte)sVar1;
  return;
}



/* ==== 08004990 FUN_08004990 ==== */

void FUN_08004990(void)

{
  undefined2 uVar1;
  int iVar2;
  
  DAT_20001886 = 0;
  DAT_2000183a = 1;
  DAT_2000183c = 0;
  DAT_2000183d = 0;
  DAT_20001840 = 0x30;
  DAT_20001841 = 0x30;
  FUN_08008308();
  FUN_08008354();
  uVar1 = FUN_08008430(DAT_20001896,DAT_20001898);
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
  FUN_08010844();
  DAT_20001864 = 0;
  DAT_2000188c = 0;
  iVar2 = FUN_0800db9c();
  if (iVar2 != 0) {
    DAT_20001865 = 1;
    FUN_0800dbc4();
  }
  DAT_20001888 = 0;
  DAT_20001889 = 0;
  DAT_2000188d = 1;
  FUN_0800cbb0();
  return;
}



/* ==== 08004a28 FUN_08004a28 ==== */

void FUN_08004a28(void)

{
  undefined2 uVar1;
  
  DAT_20001886 = 0;
  DAT_2000183a = 1;
  DAT_2000183c = 0;
  DAT_2000183d = 0;
  DAT_20001840 = 0x30;
  DAT_20001841 = 0x30;
  FUN_08008354();
  uVar1 = FUN_08008430(DAT_20001896,DAT_20001898);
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
  FUN_08010870();
  DAT_20001864 = 1;
  DAT_2000188c = 0;
  return;
}



/* ==== 08004aa4 FUN_08004aa4 ==== */

undefined8 FUN_08004aa4(int param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  if ((int)param_2 < 2) {
    uVar1 = 0;
  }
  else {
    DAT_20002954 = 0xa5;
    for (uVar2 = 0; (int)uVar2 < (int)param_2; uVar2 = uVar2 + 1 & 0xffff) {
      (&DAT_20002955)[uVar2] = *(undefined1 *)(param_1 + uVar2);
    }
    param_2 = param_2 + 1 & 0xffff;
    DAT_20000698 = DAT_20000698 + 1;
    FUN_08004ca8(0xb,9,0,0,param_2,&DAT_20002954,&DAT_40041110);
    uVar1 = FUN_08004dbc(0xb);
  }
  return CONCAT44(param_2,uVar1);
}



/* ==== 08004bbc FUN_08004bbc ==== */

undefined4 FUN_08004bbc(void)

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
    switch((uint)(&switchD_08004bda::switchdataD_08004afe)[uVar3] * 2) {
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



/* ==== 08004c70 caseD_17 ==== */

void switchD_08004bda::caseD_17(void)

{
  FUN_0800fd24();
  FUN_08007eac(2,3);
  FUN_08007eac(2,4,3);
  FUN_08007eac(1,0,5);
  FUN_08007e80(1,0);
  FUN_08007eac(7,2,3);
  return;
}



/* ==== 08004ca8 FUN_08004ca8 ==== */

void FUN_08004ca8(int param_1,int param_2,ushort param_3,short param_4,undefined2 param_5,uint param_6,uint param_7)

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



/* ==== 08004dbc FUN_08004dbc ==== */

void FUN_08004dbc(int param_1)

{
  DAT_4000500c = 0xf1;
  (&DAT_40005010)[(int)(((uint)(param_1 >> 0x1f) >> 0x1d) + param_1) >> 3] =
       (char)(1 << (param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1d) + param_1) >> 3) * -8 & 0xffU));
  DAT_4000500c = 0;
  return;
}



/* ==== 08004df4 FUN_08004df4 ==== */

void FUN_08004df4(undefined4 param_1)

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
    FUN_0800343a((&DAT_20002604)[uVar4],10);
    (&DAT_20001aa4)[uVar3] = extraout_var;
    uVar1 = FUN_0800343a((&DAT_20002604)[uVar4],10);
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
  FUN_080063b0(param_1,0x42,&DAT_20001aa4,uVar3 + 1 & 0xffff);
  return;
}



/* ==== 080050bc FUN_080050bc ==== */

void FUN_080050bc(undefined4 param_1)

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
  FUN_080063b0(param_1,0xc1,&local_20,0x14);
  return;
}



/* ==== 08005100 FUN_08005100 ==== */

void FUN_08005100(undefined4 param_1)

{
  undefined1 auStack_1c [20];
  
  FUN_08003150(auStack_1c,"KSS16+A-3058-2.14",0x14);
  FUN_080063b0(param_1,0xc1,auStack_1c,0x14);
  return;
}



/* ==== 08005124 FUN_08005124 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08005124(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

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
  FUN_0800b0b8(&local_18);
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
  FUN_080063b0(param_1,0x44,&DAT_20001aa4,uVar1 + 2 & 0xffff);
  return;
}



/* ==== 08005280 FUN_08005280 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08005280(int param_1,undefined1 *param_2,undefined1 *param_3)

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
    uVar7 = FUN_0800f8a0(_DAT_200017f2,iVar9 + (uint)CONCAT11(DAT_2000188f,DAT_2000188e));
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
    FUN_0800a014(CONCAT11(DAT_20002117,DAT_20002116),(uint)DAT_2000202e * 0x19);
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



/* ==== 08005558 FUN_08005558 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_08005558(undefined1 *param_1,byte *param_2,byte *param_3)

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
    goto LAB_080055c2;
  }
  if ((int)param_1 < 0xb8) {
    if (param_1 == (undefined1 *)0xa1) {
      iVar8 = FUN_0800d1b4(CONCAT11(*param_2,param_2[1]) & 0xfff);
      if (iVar8 == 0) {
        param_1 = (undefined1 *)0x30;
      }
      else {
        FUN_0800d420(param_3);
        param_1 = (undefined1 *)0x30;
      }
      goto LAB_080055c2;
    }
    if ((int)param_1 < 0xa2) {
      if (param_1 == (undefined1 *)0x32) {
        param_1 = (undefined1 *)(uint)*param_2;
        if (param_1 != (undefined1 *)0x30) {
          if (*param_2 == 0x31) {
            FUN_0800adf8();
            FUN_08010844();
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
        goto LAB_080055c2;
      }
      if (param_1 == (undefined1 *)0x35) goto LAB_080055c2;
      if (param_1 == (undefined1 *)0x9e) {
        *param_3 = DAT_20002103;
        param_3[1] = DAT_20002102;
        param_1 = (undefined1 *)0x2;
        goto LAB_080055c2;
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
        goto LAB_080055c2;
      }
      if (param_1 == (undefined1 *)0xb2) {
        pbVar11 = (byte *)(uint)param_2[4];
        FUN_0800c008(*param_2,param_2[1],param_2[2],param_2[3],pbVar11,param_2[5],0);
        param_1 = (undefined1 *)0x0;
        param_2 = pbVar11;
        goto LAB_080055c2;
      }
      bVar12 = false;
      if (param_1 == (undefined1 *)0xb3) {
        FUN_0800d23c();
        param_1 = (undefined1 *)0x0;
        goto LAB_080055c2;
      }
    }
    if (bVar12) {
      DAT_20002103 = *param_2;
      DAT_20002102 = param_2[1];
      DAT_2000188a = 1;
      param_1 = (undefined1 *)0x0;
      goto LAB_080055c2;
    }
override_jmp_08005596_case_5:
  }
  else {
                    /* WARNING: Switch is manually overridden */
    pbVar11 = param_1 + 0x80054e2;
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
      goto override_jmp_08005596_case_5;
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
LAB_080055c2:
  return CONCAT44(param_2,param_1);
}



/* ==== 08005980 FUN_08005980 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 * FUN_08005980(int param_1,byte *param_2,byte *param_3)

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
          FUN_0800e02c(1);
          FUN_08009a7c(DAT_20002030,(uint)DAT_20002032 * 0x19,0x28,5000,CONCAT11(DAT_20002117,DAT_20002116),(uint)DAT_2000202e * 0x19);
          FUN_0800a0b4((uint)_DAT_20002090 * 10,(uint)CONCAT11(DAT_20002093,DAT_20002092) * 10);
          DAT_2000188a = 1;
          FUN_0800e808();
          FUN_0800f7f8(0x1441c);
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
          FUN_0800a0b4((uint)_DAT_20002090 * 10,(uint)CONCAT11(DAT_20002093,DAT_20002092) * 10);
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
    switch((uint)*(byte *)(param_1 + 0x8005905) * 2) {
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
      FUN_0800a014(CONCAT11(DAT_20002117,DAT_20002116),(uint)DAT_2000202e * 0x19);
      return (undefined1 *)0x0;
    case 0x144:
      *param_3 = DAT_2000202e;
      return (undefined1 *)0x1;
    case 0x14e:
      DAT_20002030 = param_2[1];
      DAT_20002031 = *param_2;
      DAT_20002032 = param_2[2];
      DAT_2000188a = 1;
      FUN_08009f88(DAT_20002030,(uint)DAT_20002032 * 0x19,0x28,5000);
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



/* ==== 080063b0 FUN_080063b0 ==== */

void FUN_080063b0(int param_1,undefined4 param_2,int param_3,uint param_4)

{
  undefined4 uVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = (param_4 & 0xff) * 2;
  uVar1 = FUN_0800dd7a(iVar3);
  DAT_200018a4 = 0x7e;
  DAT_200018a5 = 0x32;
  DAT_200018a6 = 0x35;
  FUN_08006d80(param_1 + 1U & 0xff,&DAT_200018a7);
  DAT_200018a9 = 0x34;
  DAT_200018aa = 0x36;
  FUN_08006d80(param_2,&DAT_200018ab);
  FUN_08006d40(uVar1,&DAT_200018ad);
  for (uVar4 = 0; (int)uVar4 < (int)param_4; uVar4 = uVar4 + 1 & 0xffff) {
    FUN_08006d80(*(undefined1 *)(param_3 + uVar4),&DAT_200018b1 + uVar4 * 2);
  }
  uVar2 = 0;
  for (uVar4 = 0; uVar4 < iVar3 + 0xcU; uVar4 = uVar4 + 1 & 0xffff) {
    uVar2 = (byte)(&DAT_200018a5)[uVar4] + uVar2;
  }
  FUN_08006d40(~uVar2 + 1,&DAT_200018b1 + iVar3);
  (&DAT_200018b5)[iVar3] = 0xd;
  if (param_1 == 1) {
    func_0x08004b04(&DAT_200018a4,iVar3 + 0x12);
  }
  else {
    func_0x08004b64(&DAT_200018a4,iVar3 + 0x12);
  }
  return;
}



/* ==== 08006488 FUN_08006488 ==== */

void FUN_08006488(void)

{
  FUN_08008728(1);
  return;
}



/* ==== 08006494 FUN_08006494 ==== */

void FUN_08006494(void)

{
  DAT_200002e0 = 2000;
  FUN_08008738(1,60000);
  return;
}



/* ==== 080064b0 FUN_080064b0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080064b0(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  DAT_20000530 = FUN_080069c8();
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
  iVar4 = FUN_0800da00(param_2,iVar2);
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
  DAT_200002d4 = FUN_0800f928(DAT_20000520);
  DAT_200002d8 = FUN_0800f928(DAT_20000304);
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
      _DAT_200017ee = FUN_0800f8a0(_DAT_200017f2,iVar2 + (uint)CONCAT11(DAT_2000188f,DAT_2000188e));
      DAT_2000188b = 1;
    }
  }
  return;
}



/* ==== 080069c8 FUN_080069c8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_080069c8(void)

{
  short sVar1;
  
  sVar1 = -_DAT_40042180 - DAT_20000534;
  DAT_20000534 = -_DAT_40042180;
  return (int)sVar1;
}



/* ==== 080069e8 FUN_080069e8 ==== */

void FUN_080069e8(void)

{
  FUN_08007eac(1,6,3);
  FUN_08007eac(2,0,3);
  FUN_08007eac(2,1,3);
  FUN_08007eac(2,2,4);
  FUN_0800807c(2);
  return;
}



/* ==== 08006a1c FUN_08006a1c ==== */

void FUN_08006a1c(void)

{
  FUN_08007eac(1,6,4);
  FUN_08007eac(2,0,4);
  FUN_08007eac(2,1,4);
  FUN_08007eac(2,2,1);
  return;
}



/* ==== 08006a48 FUN_08006a48 ==== */

void FUN_08006a48(undefined1 *param_1,undefined1 *param_2,uint param_3)

{
  while (param_3 != 0) {
    *param_2 = *param_1;
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
    param_3 = param_3 - 1 & 0xff;
  }
  return;
}



/* ==== 08006a62 FUN_08006a62 ==== */

bool FUN_08006a62(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = FUN_0801172e(param_1,param_3,param_2);
  return iVar1 == 0;
}



/* ==== 08006a80 FUN_08006a80 ==== */

undefined8 FUN_08006a80(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  uStack_14 = param_2;
  uStack_10 = param_3;
  iVar1 = FUN_0801172e(param_1,2,&uStack_14);
  return CONCAT44(param_1,(uint)(iVar1 == 0));
}



/* ==== 08006a9c FUN_08006a9c ==== */

void FUN_08006a9c(void)

{
  FUN_08007e80(3,0xb);
  FUN_08007e80(3,10);
  FUN_08006acc();
  FUN_0800807c(3,0xb);
  FUN_08006acc();
  FUN_08007e80(3,0xb);
  FUN_08006acc();
  return;
}



/* ==== 08006acc FUN_08006acc ==== */

void FUN_08006acc(void)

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



/* ==== 08006ae4 FUN_08006ae4 ==== */

void FUN_08006ae4(void)

{
  FUN_08007e80(3,0xb);
  FUN_0800807c(3,10);
  FUN_08006acc();
  FUN_0800807c(3,0xb);
  FUN_08006acc();
  FUN_08007e80(3,0xb);
  FUN_08006acc();
  return;
}



/* ==== 08006b14 FUN_08006b14 ==== */

uint FUN_08006b14(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_0800807c(3,10);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007e80(3,0xb);
    FUN_08006acc();
    FUN_0800807c(3,0xb);
    FUN_08006acc();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_08007e94(3,10);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08007e80(3,0xb);
  return unaff_r4;
}



/* ==== 08006b62 FUN_08006b62 ==== */

void FUN_08006b62(uint param_1)

{
  byte bVar1;
  
  FUN_08007e80(3,0xb);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007e80(3,10);
    }
    else {
      FUN_0800807c(3,10);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08006acc();
    FUN_0800807c(3,0xb);
    FUN_08006acc();
    FUN_08007e80(3,0xb);
    FUN_08006acc();
  }
  FUN_08007e80(3,0xb);
  return;
}



/* ==== 08006bc0 FUN_08006bc0 ==== */

undefined4 FUN_08006bc0(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_0800807c(3,10);
  FUN_0800807c(3,0xb);
  FUN_08006acc();
  iVar1 = FUN_08007e94(3,10);
  uVar2 = 0;
  if (iVar1 != 0) {
    FUN_08007e80(3,10);
    FUN_08006acc();
    iVar1 = FUN_08007e94(3,10);
    if (iVar1 == 0) {
      FUN_08007e80(3,10);
      FUN_08006acc();
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* ==== 08006c10 FUN_08006c10 ==== */

void FUN_08006c10(void)

{
  FUN_08007e80(3,0xb);
  FUN_08007e80(3,10);
  FUN_08006acc();
  FUN_0800807c(3,0xb);
  FUN_08006acc();
  FUN_0800807c(3,10);
  FUN_08006acc();
  return;
}



/* ==== 08006c40 FUN_08006c40 ==== */

undefined4 FUN_08006c40(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_0800807c(3,10);
  FUN_08006acc();
  FUN_0800807c(3,0xb);
  FUN_08006acc();
  do {
    iVar1 = FUN_08007e94(3,10);
    if (iVar1 == 0) {
      FUN_08007e80(3,0xb);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_08006c10();
  return 0;
}



/* ==== 08006c84 FUN_08006c84 ==== */

void FUN_08006c84(int param_1)

{
  if (param_1 == 0) {
    FUN_080079ce(1);
  }
  else if (param_1 == 1) {
    FUN_0800756c(1,2);
    FUN_08007928(1);
  }
  return;
}



/* ==== 08006cae FUN_08006cae ==== */

void FUN_08006cae(int param_1)

{
  if (param_1 == 0) {
    FUN_08007eac(7,2,4);
    FUN_080079ce(0x40);
  }
  else if (param_1 == 1) {
    FUN_08007eac(7,2,6);
    FUN_0800756c(0x40,2);
    FUN_08007928(0x40);
  }
  return;
}



/* ==== 08006cec FUN_08006cec ==== */

void FUN_08006cec(int param_1)

{
  if (param_1 == 0) {
    FUN_080079ce(2);
  }
  else if (param_1 == 1) {
    FUN_0800756c(2,1);
    FUN_08007928(2);
  }
  return;
}



/* ==== 08006d16 FUN_08006d16 ==== */

void FUN_08006d16(int param_1)

{
  if (param_1 == 0) {
    FUN_080079ce(4);
  }
  else if (param_1 == 1) {
    FUN_0800756c(4,1);
    FUN_08007928(4);
  }
  return;
}



/* ==== 08006d40 FUN_08006d40 ==== */

void FUN_08006d40(uint param_1,int param_2)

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



/* ==== 08006d80 FUN_08006d80 ==== */

void FUN_08006d80(uint param_1,char *param_2)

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



/* ==== 08006dc2 FUN_08006dc2 ==== */

undefined4 FUN_08006dc2(uint param_1,int param_2,int param_3,int param_4)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_08006bc0();
  if (iVar2 == 0) {
    FUN_08006c10();
    uVar3 = 0;
  }
  else {
    FUN_08006b62(0xa0);
    iVar2 = FUN_08006c40();
    if (iVar2 == 0) {
      FUN_08006c10();
      uVar3 = 0;
    }
    else {
      if (param_2 == 1) {
        FUN_08006b62(param_1 & 0xff);
        iVar2 = FUN_08006c40();
        if (iVar2 == 0) {
          FUN_08006c10();
          return 0;
        }
      }
      else {
        FUN_08006b62((int)param_1 >> 8);
        iVar2 = FUN_08006c40();
        if (iVar2 == 0) {
          FUN_08006c10();
          return 0;
        }
        FUN_08006b62(param_1 & 0xff);
        iVar2 = FUN_08006c40();
        if (iVar2 == 0) {
          FUN_08006c10();
          return 0;
        }
      }
      iVar2 = FUN_08006bc0();
      if (iVar2 == 0) {
        FUN_08006c10();
        uVar3 = 0;
      }
      else {
        FUN_08006b62(0xa1);
        iVar2 = FUN_08006c40();
        if (iVar2 == 0) {
          FUN_08006c10();
          uVar3 = 0;
        }
        else {
          for (uVar4 = 0; (int)uVar4 < param_4; uVar4 = uVar4 + 1 & 0xff) {
            uVar1 = FUN_08006b14();
            *(undefined1 *)(param_3 + uVar4) = uVar1;
            if ((int)(uVar4 + 1) < param_4) {
              FUN_08006a9c();
            }
            else {
              FUN_08006ae4();
            }
          }
          FUN_08006c10();
          uVar3 = 1;
        }
      }
    }
  }
  return uVar3;
}



/* ==== 08006e8c FUN_08006e8c ==== */

undefined4 FUN_08006e8c(uint param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = FUN_08006bc0();
  if (iVar1 == 0) {
    FUN_08006c10();
    uVar2 = 0;
  }
  else {
    FUN_08006b62(0xa0);
    iVar1 = FUN_08006c40();
    if (iVar1 == 0) {
      FUN_08006c10();
      uVar2 = 0;
    }
    else {
      if (param_2 == 1) {
        FUN_08006b62(param_1 & 0xff);
        iVar1 = FUN_08006c40();
        if (iVar1 == 0) {
          FUN_08006c10();
          return 0;
        }
      }
      else {
        FUN_08006b62((int)param_1 >> 8);
        iVar1 = FUN_08006c40();
        if (iVar1 == 0) {
          FUN_08006c10();
          return 0;
        }
        FUN_08006b62(param_1 & 0xff);
        iVar1 = FUN_08006c40();
        if (iVar1 == 0) {
          FUN_08006c10();
          return 0;
        }
      }
      for (uVar3 = 0; (int)uVar3 < param_4; uVar3 = uVar3 + 1 & 0xff) {
        FUN_08006b62(*(undefined1 *)(param_3 + uVar3));
        iVar1 = FUN_08006c40();
        if (iVar1 == 0) {
          FUN_08006c10();
          return 0;
        }
      }
      FUN_08006c10();
      uVar2 = 1;
    }
  }
  return uVar2;
}



/* ==== 08006f30 FUN_08006f30 ==== */

void FUN_08006f30(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006f74 FUN_08006f74 ==== */

void FUN_08006f74(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006fb8 FUN_08006fb8 ==== */

void FUN_08006fb8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006ffc FUN_08006ffc ==== */

void FUN_08006ffc(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08007040 FUN_08007040 ==== */

void FUN_08007040(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08007084 FUN_08007084 ==== */

void FUN_08007084(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080070c8 FUN_080070c8 ==== */

void FUN_080070c8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 0800710c FUN_0800710c ==== */

void FUN_0800710c(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08007150 FUN_08007150 ==== */

void FUN_08007150(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08007194 FUN_08007194 ==== */

void FUN_08007194(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080071d8 FUN_080071d8 ==== */

void FUN_080071d8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 0800721c FUN_0800721c ==== */

void FUN_0800721c(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 0800725c FUN_0800725c ==== */

void FUN_0800725c(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 0800729c FUN_0800729c ==== */

void FUN_0800729c(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 080072dc FUN_080072dc ==== */

void FUN_080072dc(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 0800731c FUN_0800731c ==== */

void FUN_0800731c(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 0800735c FUN_0800735c ==== */

void FUN_0800735c(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 0800739c FUN_0800739c ==== */

void FUN_0800739c(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080073dc FUN_080073dc ==== */

void FUN_080073dc(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 0800741c FUN_0800741c ==== */

void FUN_0800741c(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 0800745c FUN_0800745c ==== */

undefined1 FUN_0800745c(int param_1)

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



/* ==== 080074a0 FUN_080074a0 ==== */

undefined1 FUN_080074a0(int param_1)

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



/* ==== 080074e4 FUN_080074e4 ==== */

undefined1 FUN_080074e4(int param_1)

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



/* ==== 08007528 FUN_08007528 ==== */

undefined1 FUN_08007528(int param_1)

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



/* ==== 0800756c FUN_0800756c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800756c(uint param_1,uint param_2)

{
  byte bVar1;
  
  if ((param_1 & 1) != 0) {
    DAT_400409e0 = 5;
    _DAT_40040014 = _DAT_40040014 | 0x20;
    _DAT_40040054 = _DAT_40040054 & 0xffdf;
    FUN_0800729c(1);
    FUN_08006fb8(1);
    DAT_40045b39 = DAT_40045b39 & 0xfe | (byte)param_2 & 1;
    DAT_40045b38 = DAT_40045b38 & 0xfe | (byte)((param_2 & 2) >> 1);
  }
  if ((param_1 & 2) != 0) {
    DAT_400409e1 = 6;
    _DAT_40040014 = _DAT_40040014 | 0x400;
    _DAT_40040054 = _DAT_40040054 & 0xfbff;
    FUN_0800729c(2);
    FUN_08006fb8(2);
    DAT_40045b39 = DAT_40045b39 & 0xfd | (byte)((param_2 & 1) << 1);
    DAT_40045b38 = DAT_40045b38 & 0xfd | (byte)param_2 & 2;
  }
  if ((param_1 & 4) != 0) {
    DAT_400409e2 = 3;
    _DAT_40040010 = _DAT_40040010 | 8;
    _DAT_40040050 = _DAT_40040050 & 0xfff7;
    FUN_0800729c(3);
    FUN_08006fb8(3);
    DAT_40045b39 = DAT_40045b39 & 0xfb | (byte)((param_2 & 1) << 2);
    DAT_40045b38 = DAT_40045b38 & 0xfb | (byte)(((param_2 & 2) >> 1) << 2);
  }
  if ((param_1 & 8) != 0) {
    DAT_400409e3 = 0;
    _DAT_40040010 = _DAT_40040010 | 0x10;
    _DAT_40040050 = _DAT_40040050 & 0xffef;
    FUN_0800729c(4);
    FUN_08006fb8(4);
    DAT_40045b39 = DAT_40045b39 & 0xf7 | (byte)((param_2 & 1) << 3);
    DAT_40045b38 = DAT_40045b38 & 0xf7 | (byte)(((param_2 & 2) >> 1) << 3);
  }
  if ((param_1 & 0x10) != 0) {
    DAT_400409e4 = 1;
    _DAT_40040016 = _DAT_40040016 | 2;
    _DAT_40040056 = _DAT_40040056 & 0xfffd;
    FUN_0800729c(0x21);
    FUN_08006fb8(0x21);
    DAT_40045b39 = DAT_40045b39 & 0xef | (byte)((param_2 & 1) << 4);
    DAT_40045b38 = DAT_40045b38 & 0xef | (byte)(((param_2 & 2) >> 1) << 4);
  }
  if ((param_1 & 0x20) != 0) {
    DAT_400409e5 = 4;
    _DAT_40040016 = _DAT_40040016 | 0x100;
    _DAT_40040056 = _DAT_40040056 & 0xfeff;
    FUN_0800729c(0x22);
    FUN_08006fb8(0x22);
    DAT_40045b39 = DAT_40045b39 & 0xdf | (byte)((param_2 & 1) << 5);
    DAT_40045b38 = DAT_40045b38 & 0xdf | (byte)(((param_2 & 2) >> 1) << 5);
  }
  if ((param_1 & 0x40) != 0) {
    DAT_400409e6 = 3;
    _DAT_4004001e = _DAT_4004001e | 4;
    _DAT_40040052 = _DAT_40040052 & 0xfffb;
    FUN_0800729c(0x23);
    FUN_08006fb8(0x23);
    DAT_40045b39 = DAT_40045b39 & 0xbf | (byte)((param_2 & 1) << 6);
    DAT_40045b38 = DAT_40045b38 & 0xbf | (byte)(((param_2 & 2) >> 1) << 6);
  }
  if ((param_1 & 0x80) != 0) {
    DAT_400409e7 = 2;
    _DAT_40040012 = _DAT_40040012 | 0x20;
    _DAT_40040052 = _DAT_40040052 & 0xffdf;
    FUN_0800729c(0x24);
    FUN_08006fb8(0x24);
    DAT_40045b39 = DAT_40045b39 & 0x7f | (byte)((param_2 & 1) << 7);
    DAT_40045b38 = DAT_40045b38 & 0x7f | (byte)(((param_2 & 2) >> 1) << 7);
  }
  for (bVar1 = 0; bVar1 < 2; bVar1 = bVar1 + 1) {
  }
  return;
}



/* ==== 08007928 FUN_08007928 ==== */

void FUN_08007928(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_08006fb8(1);
    FUN_0800739c(1);
  }
  if ((param_1 & 2) != 0) {
    FUN_08006fb8(2);
    FUN_0800739c(2);
  }
  if ((param_1 & 4) != 0) {
    FUN_08006fb8(3);
    FUN_0800739c(3);
  }
  if ((param_1 & 8) != 0) {
    FUN_08006fb8(4);
    FUN_0800739c(4);
  }
  if ((param_1 & 0x10) != 0) {
    FUN_08006fb8(0x21);
    FUN_0800739c(0x21);
  }
  if ((param_1 & 0x20) != 0) {
    FUN_08006fb8(0x22);
    FUN_0800739c(0x22);
  }
  if ((param_1 & 0x40) != 0) {
    FUN_08006fb8(0x23);
    FUN_0800739c(0x23);
  }
  if ((param_1 & 0x80) != 0) {
    FUN_08006fb8(0x24);
    FUN_0800739c(0x24);
  }
  return;
}



/* ==== 080079ce FUN_080079ce ==== */

void FUN_080079ce(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_0800729c(1);
    FUN_08006fb8(1);
  }
  if ((param_1 & 2) != 0) {
    FUN_0800729c(2);
    FUN_08006fb8(2);
  }
  if ((param_1 & 4) != 0) {
    FUN_0800729c(3);
    FUN_08006fb8(3);
  }
  if ((param_1 & 8) != 0) {
    FUN_0800729c(4);
    FUN_08006fb8(4);
  }
  if ((param_1 & 0x10) != 0) {
    FUN_0800729c(0x21);
    FUN_08006fb8(0x21);
  }
  if ((param_1 & 0x20) != 0) {
    FUN_0800729c(1);
    FUN_08006fb8(0x22);
  }
  if ((param_1 & 0x40) != 0) {
    FUN_0800729c(0x23);
    FUN_08006fb8(0x23);
  }
  if ((param_1 & 0x80) != 0) {
    FUN_0800729c(0x24);
    FUN_08006fb8(0x24);
  }
  return;
}



/* ==== 08007a74 vec13_08007a74 ==== */

void vec13_08007a74(void)

{
  FUN_0800710c(0xd);
  return;
}



/* ==== 08007a80 vec18_08007a80 ==== */

void vec18_08007a80(void)

{
  FUN_08007150(0x12);
  if (DAT_20000804 == 0) {
    FUN_08008708(1);
  }
  else {
    DAT_20000804 = DAT_20000804 + -1;
  }
  return;
}



/* ==== 08007aa8 vec19_08007aa8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec19_08007aa8(void)

{
  FUN_08007150(0x13);
  DAT_20000808 = DAT_20000808 + 1;
  if ((_DAT_40041da2 & 1) == 0) {
    DAT_200007f8 = _DAT_40041f1a + 1;
  }
  else {
    DAT_200007f8 = _DAT_40041f1a + 0x10001;
  }
  return;
}



/* ==== 08007af4 vec20_08007af4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec20_08007af4(void)

{
  FUN_08007150(0x14);
  DAT_2000080c = DAT_2000080c + 1;
  if ((_DAT_40041da4 & 1) == 0) {
    DAT_200007fc = _DAT_40041f64 + 1;
  }
  else {
    DAT_200007fc = _DAT_40041f64 + 0x10001;
  }
  return;
}



/* ==== 08007b40 vec21_08007b40 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec21_08007b40(void)

{
  FUN_08007150(0x15);
  DAT_20000810 = DAT_20000810 + 1;
  if ((_DAT_40041da6 & 1) == 0) {
    DAT_20000800 = _DAT_40041f66 + 1;
  }
  else {
    DAT_20000800 = _DAT_40041f66 + 0x10001;
  }
  return;
}



/* ==== 08007b8c vec27_08007b8c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec27_08007b8c(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007528(0x1b);
  cVar2 = FUN_08007528(0x3b);
  if (cVar1 != '\0') {
    FUN_080071d8(0x1b);
    DAT_20000834 = DAT_20000834 + 1;
    if ((_DAT_400421a0 & 1) == 0) {
      DAT_20000814 = _DAT_40042318 + 1;
    }
    else {
      DAT_20000814 = _DAT_40042318 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_080071d8(0x3b);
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



/* ==== 08007c3c vec28_08007c3c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec28_08007c3c(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007528(0x1b);
  cVar2 = FUN_08007528(0x3b);
  if (cVar1 != '\0') {
    FUN_080071d8(0x1c);
    DAT_20000838 = DAT_20000838 + 1;
    if ((_DAT_400421a2 & 1) == 0) {
      DAT_20000818 = _DAT_4004231a + 1;
    }
    else {
      DAT_20000818 = _DAT_4004231a + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_080071d8(0x3c);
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



/* ==== 08007cec vec29_08007cec ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec29_08007cec(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007528(0x1b);
  cVar2 = FUN_08007528(0x3b);
  if (cVar1 != '\0') {
    FUN_080071d8(0x1d);
    DAT_2000083c = DAT_2000083c + 1;
    if ((_DAT_400421a4 & 1) == 0) {
      DAT_2000081c = _DAT_40042364 + 1;
    }
    else {
      DAT_2000081c = _DAT_40042364 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_080071d8(0x3d);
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



/* ==== 08007d98 vec30_08007d98 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec30_08007d98(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08007528(0x1b);
  cVar2 = FUN_08007528(0x3b);
  if (cVar1 != '\0') {
    FUN_080071d8(0x1e);
    DAT_20000840 = DAT_20000840 + 1;
    if ((_DAT_400421a6 & 1) == 0) {
      DAT_20000820 = _DAT_40042366 + 1;
    }
    else {
      DAT_20000820 = _DAT_40042366 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_080071d8(0x3e);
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



/* ==== 08007e44 FUN_08007e44 ==== */

undefined4 FUN_08007e44(int param_1)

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



/* ==== 08007e80 FUN_08007e80 ==== */

void FUN_08007e80(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040070) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 08007e94 FUN_08007e94 ==== */

uint FUN_08007e94(int param_1,uint param_2)

{
  return (uint)*(ushort *)(param_1 * 2 + 0x40040080) & 1 << (param_2 & 0xff) & 0xffffU;
}



/* ==== 08007eac FUN_08007eac ==== */

void FUN_08007eac(int param_1,uint param_2,undefined4 param_3)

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



/* ==== 0800807c FUN_0800807c ==== */

void FUN_0800807c(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040060) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 08008090 FUN_08008090 ==== */

void FUN_08008090(int param_1,uint param_2)

{
  *(ushort *)(param_1 * 2 + 0x40040000) = *(ushort *)(param_1 * 2 + 0x40040000) ^ (ushort)(1 << (param_2 & 0xff));
  return;
}



/* ==== 080080b0 FUN_080080b0 ==== */

void FUN_080080b0(void)

{
  FUN_0800d37c(DAT_20000594 + 2000,DAT_20000593,DAT_20000592,DAT_20000590,DAT_2000058f,DAT_2000058e);
  return;
}



/* ==== 080080d8 FUN_080080d8 ==== */

void FUN_080080d8(undefined1 *param_1)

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



/* ==== 0800813c FUN_0800813c ==== */

void FUN_0800813c(int param_1)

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



/* ==== 080081bc FUN_080081bc ==== */

void FUN_080081bc(void)

{
  DAT_40044f5d = DAT_40044f5d & 0xf8;
  DAT_40044f5e = DAT_40044f5e & 0xf7;
  FUN_08007040(0x17);
  FUN_08009594(0x17);
  return;
}



/* ==== 080081e8 FUN_080081e8 ==== */

undefined4 FUN_080081e8(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((param_1 < 1) || (6 < param_1)) {
    uVar1 = 0x81;
  }
  else {
    FUN_080072dc(0x17);
    DAT_40044f5d = DAT_40044f5d & 0xf8 | (byte)param_1;
    DAT_40044f5e = DAT_40044f5e & 0xf7;
    FUN_08007040(0x17);
    FUN_08009594(0x17);
    FUN_080073dc(0x17);
  }
  return uVar1;
}



/* ==== 08008234 FUN_08008234 ==== */

void FUN_08008234(undefined1 *param_1)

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



/* ==== 0800828c FUN_0800828c ==== */

void FUN_0800828c(void)

{
  byte bVar1;
  
  FUN_08007040(0x17);
  FUN_08009594(0x17);
  FUN_080073dc(0x17);
  bVar1 = DAT_40044f5e;
  DAT_40044f5d = DAT_40044f5d | 0x80;
  do {
  } while ((DAT_40044f5e & 2) == 0);
  DAT_40044f5e = DAT_40044f5e & 0xfe;
  do {
  } while ((bVar1 & 2) != 0);
  return;
}



/* ==== 080082e8 FUN_080082e8 ==== */

void FUN_080082e8(void)

{
  DAT_40044f5d = 0;
  FUN_080072dc(0x17);
  FUN_08007040(0x17);
  FUN_08009594(0x17);
  return;
}



/* ==== 08008308 FUN_08008308 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008308(void)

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



/* ==== 08008354 FUN_08008354 ==== */

void FUN_08008354(void)

{
  FUN_08006a48(0x850023c,&DAT_20001890,0x14);
  if ((((DAT_20001890 != 'K') || (DAT_20001891 != 'S')) || (DAT_20001892 != 'C')) &&
     (((FUN_08006a48(0x850023c,&DAT_20001890,0x14), DAT_20001890 != 'K' || (DAT_20001891 != 'S')) || (DAT_20001892 != 'C')))) {
    FUN_080032e0(&DAT_20001890,"KSC02AV0222D08***",0x14);
  }
  return;
}



/* ==== 080083c8 FUN_080083c8 ==== */

uint FUN_080083c8(uint param_1,undefined4 param_2)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007e80(2,0);
    if ((param_1 & 0x80) == 0) {
      FUN_08007e80(2,1);
    }
    else {
      FUN_0800807c(2,1);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_0800fb16(param_2);
    FUN_0800807c(2,0);
    uVar3 = (uVar3 & 0x7f) * 2;
    iVar2 = FUN_08007e94(2);
    if (iVar2 != 0) {
      uVar3 = uVar3 + 1;
    }
    FUN_0800fb16(param_2);
  }
  return uVar3;
}



/* ==== 08008430 FUN_08008430 ==== */

uint FUN_08008430(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
                    /* WARNING: Switch is manually overridden */
  switch((uint)*(byte *)(param_1 + 0x8008401) * 2) {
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



/* ==== 080084e0 FUN_080084e0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080084e0(void)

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



/* ==== 08008670 vec-1_08008670 ==== */

void vec_1_08008670(void)

{
  FUN_0800eb10();
  FUN_0800f1e0();
  FUN_0800eb30();
  return;
}



/* ==== 08008680 FUN_08008680 ==== */

void FUN_08008680(void)

{
  DAT_20000858 = FUN_08004bbc();
  return;
}



/* ==== 08008690 FUN_08008690 ==== */

void FUN_08008690(void)

{
  disableIRQinterrupts();
  DAT_20000858 = FUN_08004bbc();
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



/* ==== 08008708 FUN_08008708 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008708(ushort param_1)

{
  _DAT_40041db4 = _DAT_40041db4 | param_1;
  return;
}



/* ==== 08008718 FUN_08008718 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008718(ushort param_1)

{
  _DAT_400421b2 = _DAT_400421b2 | param_1;
  return;
}



/* ==== 08008728 FUN_08008728 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008728(ushort param_1)

{
  _DAT_400421b4 = _DAT_400421b4 | param_1;
  return;
}



/* ==== 08008738 FUN_08008738 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008738(int param_1,short param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 2;
  _DAT_400421b6 = 0xf0;
  FUN_08008728(param_1);
  if (param_1 == 1) {
    FUN_08007194(0x1b);
    FUN_080095c4(0x1b);
    _DAT_40042190 = 0x8000;
    _DAT_40042318 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffe;
  }
  else if (param_1 == 2) {
    FUN_08007194(0x1c);
    FUN_080095c4(0x1c);
    _DAT_40042192 = 0x8000;
    _DAT_4004231a = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffd;
  }
  else if (param_1 == 4) {
    FUN_08007194(0x1d);
    FUN_080095c4(0x1d);
    _DAT_40042194 = 0x8000;
    _DAT_40042364 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffb;
  }
  else if (param_1 == 8) {
    FUN_08007194(0x1e);
    FUN_080095c4(0x1e);
    _DAT_40042196 = 0x8000;
    _DAT_40042366 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfff7;
  }
  FUN_08008718(param_1);
  return;
}



/* ==== 0800882c FUN_0800882c ==== */

uint FUN_0800882c(int param_1,int param_2)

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



/* ==== 080088a0 FUN_080088a0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_080088a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_18;
  
  local_18 = param_4;
  iVar1 = FUN_08008ca0(param_1,param_2,&local_18);
  if (iVar1 == 0) {
    _DAT_40041014 = 3;
    _DAT_40041016 = _DAT_40041016 & 0xfff0 | (ushort)(byte)local_18;
    _DAT_40041110 = (ushort)local_18._1_1_ << 9;
    _DAT_40041112 = (ushort)local_18._1_1_ << 9;
    _DAT_40041012 = _DAT_40041012 | 3;
  }
  return iVar1;
}



/* ==== 08008904 FUN_08008904 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_08008904(undefined4 param_1,undefined4 param_2)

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
  uVar2 = FUN_080088a0(param_1,param_2);
  return uVar2;
}



/* ==== 08008a20 FUN_08008a20 ==== */

void FUN_08008a20(void)

{
  FUN_08006f30(7);
  FUN_08006f30(8);
  FUN_08009564(7);
  FUN_08009564(8);
  FUN_0800735c(7);
  FUN_0800735c(8);
  return;
}



/* ==== 08008a48 FUN_08008a48 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008a48(void)

{
  FUN_0800721c(7);
  FUN_0800721c(7);
  _DAT_40041014 = _DAT_40041014 | 3;
  _DAT_4004101a = _DAT_4004101a & 0xfffe;
  FUN_08006f30(7);
  FUN_08006f30(7);
  return;
}



/* ==== 08008a84 FUN_08008a84 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08008a84(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_18;
  
  local_18 = param_4;
  iVar1 = FUN_08008ca0(param_1,param_2,&local_18);
  if (iVar1 == 0) {
    _DAT_40041214 = 3;
    _DAT_40041216 = (ushort)(byte)local_18;
    _DAT_40041310 = (ushort)local_18._1_1_ << 9;
    _DAT_40041312 = (ushort)local_18._1_1_ << 9;
    _DAT_40041212 = _DAT_40041212 | 3;
  }
  return iVar1;
}



/* ==== 08008ad4 FUN_08008ad4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_08008ad4(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  undefined4 uVar2;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 8;
  _DAT_40041214 = _DAT_40041214 | 3;
  FUN_0800731c(10);
  FUN_0800731c(0xb);
  FUN_0800731c(0xc);
  FUN_080070c8(10);
  FUN_080070c8(0xb);
  FUN_080070c8(0xc);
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
  uVar2 = FUN_08008a84(param_1,param_2);
  FUN_08008c14();
  return uVar2;
}



/* ==== 08008c14 FUN_08008c14 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008c14(void)

{
  _DAT_40041218 = _DAT_40041218 | 1;
  _DAT_4004121a = _DAT_4004121a | 1;
  _DAT_40041212 = _DAT_40041212 | 3;
  FUN_080070c8(10);
  FUN_080070c8(0xb);
  FUN_080095ac(10);
  FUN_080095ac(0xb);
  FUN_0800741c(10);
  FUN_0800741c(0xb);
  return;
}



/* ==== 08008c64 FUN_08008c64 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008c64(void)

{
  FUN_0800731c(10);
  FUN_0800731c(0xb);
  _DAT_40041214 = _DAT_40041214 | 3;
  _DAT_4004121a = _DAT_4004121a & 0xfffe;
  FUN_080070c8(10);
  FUN_080070c8(0xb);
  return;
}



/* ==== 08008ca0 FUN_08008ca0 ==== */

undefined4 FUN_08008ca0(undefined4 param_1,undefined4 param_2,undefined1 *param_3)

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
    uVar1 = FUN_0800343a(param_1,(&DAT_08011d3a)[uVar4]);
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



/* ==== 08008d18 FUN_08008d18 ==== */

void FUN_08008d18(void)

{
  if (DAT_200007f0 != 0) {
    if (DAT_2000069a < DAT_200007f0) {
      DAT_2000069a = DAT_200007f0;
    }
    if (DAT_200007f0 + 4 < (uint)DAT_2000069a) {
      DAT_20000696 = DAT_20000696 + 1;
      FUN_080093cc(&DAT_20002b62,DAT_200007f0);
      DAT_2000069a = 0;
      DAT_200007f0 = 0;
    }
    else {
      DAT_2000069a = DAT_2000069a + 1;
    }
  }
  return;
}



/* ==== 08008d80 FUN_08008d80 ==== */

void FUN_08008d80(void)

{
  if (DAT_200007f2 != 0) {
    if (DAT_2000068c < DAT_200007f2) {
      DAT_2000068c = DAT_200007f2;
    }
    if (DAT_200007f2 + 4 < (uint)DAT_2000068c) {
      DAT_20000690 = DAT_20000690 + 1;
      FUN_0800943c(&DAT_20002d62,DAT_200007f2);
      DAT_2000068c = 0;
      DAT_200007f2 = 0;
    }
    else {
      DAT_2000068c = DAT_2000068c + 1;
    }
  }
  return;
}



/* ==== 08008de8 FUN_08008de8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008de8(undefined4 param_1,char *param_2,int param_3)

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
  FUN_0800882c(param_2[1],param_2[2]);
  uVar1 = FUN_0800882c(param_2[3],param_2[4]);
  FUN_0800882c(param_2[5],param_2[6]);
  iVar4 = FUN_0800882c(param_2[7],param_2[8]);
  iVar5 = FUN_0800c100(local_24,param_2);
  if (iVar5 == 0) {
    return;
  }
  DAT_2000053b = DAT_2000053b + '\x01';
  DAT_20000538 = (undefined1)iVar4;
  DAT_20000539 = (undefined1)param_1;
  DAT_20001886 = 200;
  DAT_2000053a = uVar1;
  for (uVar6 = 0; (int)uVar6 < (int)((uint)local_24[0] + ((int)(uint)local_24[0] >> 6) * -0x40); uVar6 = uVar6 + 1 & 0xffff) {
    cVar2 = FUN_0800882c(param_2[uVar6 * 2 + 0xd],param_2[uVar6 * 2 + 0xe]);
    local_64[uVar6] = cVar2;
  }
  if (iVar4 == 0xb9) goto LAB_08009348;
  if (iVar4 < 0xba) {
    if (iVar4 == 0xa4) goto LAB_080092fc;
    if (iVar4 < 0xa5) {
      if (iVar4 == 0x99) {
        FUN_080063b0(param_1,0x99,auStack_a4,0);
        return;
      }
      if (iVar4 < 0x9a) {
        if (iVar4 == 0x3d) {
          uVar6 = FUN_080033a2(&DAT_2000187a);
          if (uVar6 < 0x65) {
            return;
          }
          FUN_0800cbe4();
          return;
        }
        if (iVar4 < 0x3e) {
          if (iVar4 == 0x31) goto LAB_08009390;
          if (iVar4 == 0x32) goto LAB_08009348;
          if (iVar4 == 0x33) goto LAB_08009390;
          bVar7 = iVar4 == 0x35;
        }
        else {
          if (iVar4 == 0x42) {
            if ((DAT_20001863 == 0) || (iVar4 = FUN_080042fc(), iVar4 != 1)) {
              FUN_08004df4(param_1);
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
            FUN_08005124(param_1);
            return;
          }
          if (iVar4 == 0x8c) goto LAB_08009390;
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
        switch((uint)*(byte *)(iVar4 + 0x8008e42) * 2) {
        case 0xb2:
          goto LAB_08008e06;
        case 0x1bc:
          break;
        case 0x1be:
          goto LAB_080092fc;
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
          FUN_080063b0(param_1,0x9d,auStack_a4,0);
          return;
        case 0x1c6:
          if (local_64[0] != '\0') {
            DAT_2000184a = 1;
            DAT_2000184b = 10;
            DAT_2000184c = 0;
          }
          FUN_080063b0(param_1,0x9c,auStack_a4,0);
          return;
        case 0x1c8:
          if (local_64[0] == '\0') {
            DAT_20001844 = 0x78;
            DAT_20001845 = 1;
            FUN_0800ab68(1);
          }
          else {
            DAT_20001845 = 0x78;
            DAT_20001844 = 1;
            FUN_0800ab68(0);
          }
          FUN_080063b0(param_1,0x9b,auStack_a4,0);
          return;
        case 0x1ca:
          if (local_64[0] == '\0') {
            DAT_20001842 = 0x78;
            DAT_20001843 = 1;
            FUN_0800ab58(1);
          }
          else {
            DAT_20001843 = 0x78;
            DAT_20001842 = 1;
            FUN_0800ab58(0);
          }
          FUN_080063b0(param_1,0x9a,auStack_a4,0);
          return;
        }
      }
      goto LAB_08009348;
    }
                    /* WARNING: Switch is manually overridden */
    switch((uint)*(byte *)(iVar4 + 0x8008e4a) * 2) {
    case 0x9e:
LAB_08008e06:
      return;
    case 0x1b8:
      goto LAB_08009348;
    case 0x1ba:
      goto LAB_08009348;
    case 0x1bc:
      goto LAB_080092fc;
    case 0x1be:
      goto LAB_080092fc;
    case 0x1c0:
      break;
    case 0x1c2:
      goto LAB_08009348;
    case 0x1c4:
      goto LAB_08009348;
    case 0x1c6:
      goto LAB_08009348;
    case 0x1c8:
      goto LAB_080092fc;
    case 0x1ca:
      goto LAB_080092fc;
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
      goto LAB_080092fc;
    case 0x1d8:
      break;
    case 0x1da:
    }
LAB_08009390:
    iVar4 = FUN_08005280(iVar4,local_64,auStack_a4,local_24[0]);
    FUN_080063b0(param_1,0,auStack_a4,iVar4 + ((int)(((uint)(iVar4 >> 0x1f) >> 0x1a) + iVar4) >> 6) * -0x40 & 0xff);
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((uint)*(byte *)(iVar4 + 0x8008e56) * 2) {
  case 0x48:
    if ((((local_64[0] == 'U') && (local_64[1] == 'I')) && (local_64[2] == 'D')) && (local_64[3] == '?')) {
      FUN_080050bc(param_1);
    }
    else {
      FUN_08005100(param_1);
    }
    DAT_20001866 = 1;
    return;
  case 0x7e:
    goto LAB_08008e06;
  case 0x90:
    for (uVar6 = 0; uVar6 < 0x14; uVar6 = uVar6 + 1 & 0xff) {
      auStack_a4[uVar6] = (&DAT_20001890)[uVar6];
    }
    FUN_080063b0(param_1,0xc2,auStack_a4,0x14);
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
      FUN_080063b0(param_1,0xc3,auStack_a4,0);
      _DAT_200017f2 = FUN_08008430(DAT_20001896,DAT_20001898);
      iVar4 = FUN_080033a2(&DAT_20002230);
      uVar3 = FUN_0800f8a0(_DAT_200017f2,iVar4 + (uint)CONCAT11(DAT_2000188f,DAT_2000188e));
      DAT_200017ee = (char)uVar3;
      DAT_200017ef = (char)((ushort)uVar3 >> 8);
      return;
    }
    return;
  case 0x1bc:
    if (local_64[0] == -0x20) {
      FUN_0800adf8();
      FUN_08010844();
      DAT_20001848 = 0;
      DAT_20001866 = 1;
      FUN_080063b0(param_1,0xff,auStack_a4,0);
      return;
    }
    if (local_64[0] == 'P') {
      FUN_0800cbe4();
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
    goto LAB_08009390;
  case 0x1f0:
    goto LAB_08009390;
  case 0x1f2:
    goto LAB_08009348;
  case 500:
    goto LAB_08009348;
  case 0x1f6:
    goto LAB_08009390;
  case 0x1f8:
    goto LAB_08009348;
  case 0x1fa:
    goto LAB_08009348;
  case 0x1fc:
LAB_08009348:
    iVar4 = FUN_08005558(iVar4,local_64,auStack_a4,local_24[0]);
    FUN_080063b0(param_1,0,auStack_a4,iVar4 + ((int)(((uint)(iVar4 >> 0x1f) >> 0x1a) + iVar4) >> 6) * -0x40 & 0xff);
    return;
  }
LAB_080092fc:
  iVar4 = FUN_08005980(iVar4,local_64,auStack_a4,local_24[0]);
  FUN_080063b0(param_1,0,auStack_a4,iVar4 + ((int)(((uint)(iVar4 >> 0x1f) >> 0x1a) + iVar4) >> 6) * -0x40 & 0xff);
  return;
}



/* ==== 080093cc FUN_080093cc ==== */

int FUN_080093cc(char *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (param_2 < 2) {
    iVar1 = 0;
  }
  else if (param_1[1] == '~') {
    iVar2 = FUN_0800882c(param_1[2],param_1[3],param_3,param_4,param_4);
    iVar3 = FUN_0800882c(param_1[4],param_1[5]);
    iVar4 = FUN_0800882c(param_1[6],param_1[7]);
    iVar1 = iVar4;
    if (((iVar2 == 0x25) && (iVar1 = iVar3, iVar3 == 2)) && (iVar4 == 0x46)) {
      if (*param_1 == -0x5b) {
        FUN_08008de8(1,param_1 + 1,param_2 - 1U & 0xffff);
      }
      else if (*param_1 == -0x56) {
        func_0x08004b64(param_1 + 1,param_2 - 1U & 0xffff);
      }
      iVar1 = 0;
    }
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}



/* ==== 0800943c FUN_0800943c ==== */

undefined4 FUN_0800943c(char *param_1,int param_2)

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
    iVar2 = FUN_0800882c(param_1[1],param_1[2]);
    local_18 = FUN_0800882c(param_1[3],param_1[4]);
    iVar3 = FUN_0800882c(param_1[5],param_1[6]);
    if (((iVar2 == 0x25) && (local_18 == 2)) && (iVar3 == 0x46)) {
      FUN_08004aa4(param_1,param_2);
      uVar1 = 0;
    }
    else {
      uVar1 = FUN_08008de8(0,param_1,param_2);
    }
  }
  else {
    if (((*param_1 == -0x56) && (param_1[1] == 'U')) && (param_1[2] == 'a')) {
      local_21 = 0x30;
      FUN_080063b0(0,0x3d,auStack_30,0x10);
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 080094c4 FUN_080094c4 ==== */

void FUN_080094c4(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_08008904(DAT_20000858,param_1);
  FUN_08008a20();
  if (iVar1 != 0x80) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080094e8 FUN_080094e8 ==== */

void FUN_080094e8(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_08008ad4(DAT_20000858,param_1);
  if (iVar1 != 0x80) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08009508 FUN_08009508 ==== */

void FUN_08009508(void)

{
  DAT_40021001 = 0xac;
  return;
}



/* ==== 08009514 FUN_08009514 ==== */

bool FUN_08009514(int param_1)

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



/* ==== 08009564 FUN_08009564 ==== */

void FUN_08009564(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 0800957c FUN_0800957c ==== */

void FUN_0800957c(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08009594 FUN_08009594 ==== */

void FUN_08009594(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 080095ac FUN_080095ac ==== */

void FUN_080095ac(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 080095c4 FUN_080095c4 ==== */

void FUN_080095c4(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 080095dc FUN_080095dc ==== */

int FUN_080095dc(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_1 != 0) {
    if ((param_1 & 0xff) == 0) {
      if ((param_1 & 0xff00) == 0) {
        if ((param_1 & 0xff0000) == 0) {
          iVar1 = (byte)(&DAT_08011d5a)[param_1 >> 0x18] + 0x19;
        }
        else {
          iVar1 = (byte)(&DAT_08011d5a)[(int)(param_1 & 0xff0000) >> 0x10] + 0x11;
        }
      }
      else {
        iVar1 = (byte)(&DAT_08011d5a)[(int)(param_1 & 0xff00) >> 8] + 9;
      }
    }
    else {
      iVar1 = (byte)(&DAT_08011d5a)[param_1 & 0xff] + 1;
    }
  }
  return iVar1;
}



/* ==== 0800964c FUN_0800964c ==== */

longlong FUN_0800964c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6,undefined1 param_7,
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
  FUN_0800eb9a(*(undefined4 *)(param_1 + 0x28),0x23,*(undefined4 *)(param_1 + 0x2c),param_4,param_2,param_3,param_4);
  uVar2 = FUN_0800ead0(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24),*(int *)(param_1 + 0x28) + *(int *)(param_1 + 0x2c) + -4,
                       &LAB_0800eeb0_1,*(undefined4 *)(param_1 + 0x20));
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
  FUN_0800f2ec(param_1 + 0x44,param_1,0x800f151,param_1,0,0);
  return (ulonglong)uVar3 << 0x20;
}



/* ==== 080096d4 FUN_080096d4 ==== */

void FUN_080096d4(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 9) = param_5;
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
  *(undefined4 *)(param_1 + 0x1c) = param_2;
  *(undefined4 *)(param_1 + 0x20) = param_3;
  *(undefined4 *)(param_1 + 0x28) = 0;
  *(undefined4 *)(param_1 + 0x24) = param_4;
  for (iVar1 = 0; iVar1 < 1; iVar1 = iVar1 + 1) {
    FUN_0800eb56(iVar1 * 8 + param_1 + 0x14);
  }
  return;
}



/* ==== 08009710 FUN_08009710 ==== */

void FUN_08009710(int param_1)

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



/* ==== 08009740 FUN_08009740 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08009740(short param_1)

{
  short sVar1;
  
  sVar1 = FUN_0800344e((short)(_DAT_08500c6c - param_1) * 0x3c,(int)_DAT_08500c6c - (int)_DAT_08500c68);
  return (int)(short)(sVar1 + 0x19);
}



/* ==== 0800976c FUN_0800976c ==== */

undefined2 FUN_0800976c(void)

{
  undefined2 uVar1;
  
  DAT_2000200c = FUN_08003664(0,10,&DAT_20001fa8);
  uVar1 = FUN_0800343a(DAT_2000200c * 0x3d,0x66d);
  return uVar1;
}



/* ==== 0800979c FUN_0800979c ==== */

void FUN_0800979c(void)

{
  FUN_080036e4();
  return;
}



/* ==== 080097a4 vec22_080097a4 ==== */

/* WARNING: Removing unreachable block (ram,0x080097c6) */
/* WARNING: Removing unreachable block (ram,0x080097ca) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec22_080097a4(void)

{
  DAT_40006058 = 0;
  *DAT_2000069c = DAT_4004500f;
  DAT_2000069c = DAT_2000069c + 1;
  *DAT_200006a0 = _DAT_4004500e;
  DAT_200006a0 = DAT_200006a0 + 1;
  DAT_200006a4 = DAT_200006a4 + 1;
  DAT_200006a8 = FUN_08009740((int)_DAT_4004500e);
  return;
}



/* ==== 08009840 FUN_08009840 ==== */

void FUN_08009840(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  
  if (DAT_200005e0 == '\0') {
    DAT_2000200c = FUN_08003664(0,10,&DAT_20001fa8);
    DAT_20002010 = FUN_08003664(1,10,&DAT_20001fbc);
    DAT_20002014 = FUN_08003664(2,10,&DAT_20001fd0);
    DAT_20002018 = FUN_08003664(0x81,10,&DAT_20001fe4);
    DAT_2000201c = FUN_08003664(0x1a,10,&DAT_20001ff8);
    DAT_200005ae = FUN_0800343a(DAT_2000200c * 0x17d2,DAT_20002018);
    sVar1 = FUN_0800db2c(DAT_20002010);
    DAT_200005b0 = sVar1 + -4;
    sVar1 = FUN_0800db2c(DAT_20002014);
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
    DAT_2000200c = FUN_08003664(0,10,&DAT_20001fa8);
    DAT_20002010 = FUN_08003664(1,10,&DAT_20001fbc);
    DAT_20002014 = FUN_08003664(2,10,&DAT_20001fd0);
    DAT_20002018 = FUN_08003664(0x81,10,&DAT_20001fe4);
    DAT_200005ae = FUN_0800343a(DAT_2000200c * 0x17d2,DAT_20002018);
    sVar1 = FUN_0800db2c(DAT_20002010);
    DAT_200005b0 = sVar1 + -4;
    sVar1 = FUN_0800db2c(DAT_20002014);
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



/* ==== 08009a4c FUN_08009a4c ==== */

void FUN_08009a4c(void)

{
  byte bVar1;
  
  FUN_08003784();
  FUN_08003770();
  DAT_40045000 = 0;
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 & 0xfe;
  return;
}



/* ==== 08009a74 FUN_08009a74 ==== */

void FUN_08009a74(void)

{
  FUN_080036e4();
  return;
}



/* ==== 08009a7c FUN_08009a7c ==== */

void FUN_08009a7c(undefined1 param_1,undefined2 param_2,undefined4 param_3,undefined4 param_4,undefined2 param_5,undefined2 param_6)

{
  DAT_200024cd = (undefined1)param_3;
  DAT_200024d0 = (undefined2)param_4;
  DAT_200024d2 = param_5;
  DAT_200024d4 = param_6;
  DAT_200024cc = param_1;
  DAT_200024ce = param_2;
  FUN_08009ab4(3,6,param_3,param_4,param_4);
  DAT_200005ed = 1;
  return;
}



/* ==== 08009ab4 FUN_08009ab4 ==== */

/* WARNING: Removing unreachable block (ram,0x08009e60) */
/* WARNING: Removing unreachable block (ram,0x08009c3e) */
/* WARNING: Removing unreachable block (ram,0x08009c42) */
/* WARNING: Removing unreachable block (ram,0x08009c44) */
/* WARNING: Removing unreachable block (ram,0x08009c48) */
/* WARNING: Removing unreachable block (ram,0x08009c4a) */
/* WARNING: Removing unreachable block (ram,0x08009e02) */
/* WARNING: Removing unreachable block (ram,0x08009e06) */
/* WARNING: Removing unreachable block (ram,0x08009e08) */
/* WARNING: Removing unreachable block (ram,0x08009cee) */

undefined4 FUN_08009ab4(int param_1,int param_2)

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
      FUN_08003c72(0,0x5e,&local_20,4);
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
      FUN_08003c72(0,0x62,&local_20,2);
    }
  }
  else {
    if ((param_1 == 1) || (param_1 == 3)) {
      local_18 = 4;
      local_1c = 4;
      FUN_08003150(local_30,&DAT_08011bf4,0x14);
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
    FUN_0800d7ec(1,&DAT_2000246c,8);
  }
  return 1;
}



/* ==== 08009ee4 FUN_08009ee4 ==== */

bool FUN_08009ee4(void)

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



/* ==== 08009f88 FUN_08009f88 ==== */

void FUN_08009f88(undefined1 param_1,undefined2 param_2,undefined4 param_3,undefined4 param_4)

{
  DAT_200024cd = (undefined1)param_3;
  DAT_200024d0 = (undefined2)param_4;
  DAT_200024cc = param_1;
  DAT_200024ce = param_2;
  FUN_08009ab4(1,6,param_3,param_4,param_4);
  DAT_200005ed = 1;
  return;
}



/* ==== 08009fb4 FUN_08009fb4 ==== */

bool FUN_08009fb4(void)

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



/* ==== 0800a014 FUN_0800a014 ==== */

void FUN_0800a014(undefined2 param_1,undefined2 param_2)

{
  DAT_200024d2 = param_1;
  DAT_200024d4 = param_2;
  FUN_08009ab4(2,6);
  DAT_200005ed = 1;
  return;
}



/* ==== 0800a038 FUN_0800a038 ==== */

void FUN_0800a038(void)

{
  if ((DAT_200005e0 != '\0') &&
     (((((DAT_2000248d & 0x3f) != 0 || ((DAT_20002495 & 0x3f) != 0)) || ((DAT_2000249d & 0x3f) != 0)) || ((DAT_200024a5 & 0x3f) != 0)))) {
    DAT_2000244d = DAT_2000244d & 0xc0;
    DAT_20002455 = DAT_20002455 & 0xc0;
    DAT_2000245d = DAT_2000245d & 0xc0;
    DAT_20002465 = DAT_20002465 & 0xc0;
    FUN_0800d7ec(0,&DAT_2000244c,0x20);
  }
  return;
}



/* ==== 0800a0b4 FUN_0800a0b4 ==== */

void FUN_0800a0b4(uint param_1,uint param_2)

{
  DAT_20000650 = param_1;
  if (param_1 < 35000) {
    DAT_20000650 = 35000;
  }
  DAT_20000654 = param_2;
  if (param_2 < 0x14) {
    DAT_20000654 = 0x14;
  }
  return;
}



/* ==== 0800a0e8 FUN_0800a0e8 ==== */

void FUN_0800a0e8(void)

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
      uVar1 = FUN_0800343a((&DAT_20002604)[uVar4] * 4 + (uint)*(ushort *)(&DAT_20002591 + uVar4 * 2),5);
      (&DAT_20002604)[uVar4] = uVar1;
    }
    for (uVar4 = 0; uVar4 < 4; uVar4 = uVar4 + 1 & 0xff) {
      uVar1 = FUN_0800343a((&DAT_20002604)[uVar4 + 0x10] * 4 + (uint)*(ushort *)(&DAT_20002591 + (uVar4 * 2 + 0x11) * 2),5);
      (&DAT_20002604)[uVar4 + 0x10] = uVar1;
    }
  }
  else {
    for (uVar4 = 0; uVar4 < 0x14; uVar4 = uVar4 + 1 & 0xff) {
      uVar1 = FUN_0800343a((&DAT_20002604)[uVar4] * 4 + (uint)(ushort)(&DAT_200023ec)[uVar4] * 10,5);
      (&DAT_20002604)[uVar4] = uVar1;
    }
  }
  DAT_2000065c = 0;
  DAT_20000660 = 50000;
  for (uVar4 = 0; uVar4 < 0x14; uVar4 = uVar4 + 1 & 0xff) {
    if (DAT_2000065c < (uint)(&DAT_20002604)[uVar4]) {
      DAT_2000065c = (&DAT_20002604)[uVar4];
      DAT_20000664 = (undefined1)uVar4;
    }
    if ((uint)(&DAT_20002604)[uVar4] < DAT_20000660) {
      DAT_20000660 = (&DAT_20002604)[uVar4];
    }
  }
  uVar4 = DAT_20000668 + 1;
  if (DAT_20000668 < 2) {
    iVar5 = 0;
    if (DAT_200005e0 == '\0') {
      DAT_20000668 = uVar4;
      for (uVar2 = 0; uVar2 < 0x14; uVar2 = uVar2 + 1 & 0xff) {
        (&DAT_20002604)[uVar2] = (uint)*(ushort *)(&DAT_20002591 + uVar2 * 2);
        iVar5 = (&DAT_20002604)[uVar2] + iVar5;
      }
    }
    else {
      DAT_20000668 = uVar4;
      for (uVar2 = 0; uVar2 < 0x14; uVar2 = uVar2 + 1 & 0xff) {
        (&DAT_20002604)[uVar2] = (uint)(ushort)(&DAT_200023ec)[uVar2];
        iVar5 = (&DAT_20002604)[uVar2] + iVar5;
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
          if ((iVar5 + DAT_2000065c >> 1 < (uint)(&DAT_20002604)[uVar4]) && (DAT_20000650 < (uint)(&DAT_20002604)[uVar4])) {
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
      FUN_0800b51c();
      if ((((local_10 & 0xff) != (uint)DAT_200025db) || (local_10._1_1_ != DAT_200025dc)) || (local_10._2_1_ != DAT_200025dd)) {
        FUN_08003c72(0,0x67,&local_10,3);
      }
    }
    else {
      FUN_0800b51c(0);
      if (((((local_10 & 0xff) != (DAT_2000248d & 0x3f)) || (local_10._1_1_ != (DAT_20002495 & 0x3f))) || (local_10._2_1_ != (DAT_2000249d & 0x3f)))
         || (local_10._3_1_ != (DAT_200024a5 & 0x3f))) {
        DAT_2000244d = DAT_2000244d & 0xc0 | (byte)local_10 & 0x3f;
        DAT_20002455 = local_10._1_1_ & 0x3f | DAT_20002455 & 0xc0;
        DAT_2000245d = local_10._2_1_ & 0x3f | DAT_2000245d & 0xc0;
        DAT_20002465 = DAT_20002465 & 0xc0 | local_10._3_1_ & 0x3f;
        FUN_0800aaa0(0);
        FUN_0800b51c(0);
      }
    }
  }
  return;
}



/* ==== 0800aaa0 FUN_0800aaa0 ==== */

void FUN_0800aaa0(int param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  undefined4 local_18;
  uint local_14;
  undefined4 uStack_10;
  
  uStack_10 = param_4;
  if (DAT_200005e0 == '\0') {
    local_18 = 0x528ff2c;
    local_14 = param_3 & 0xffff0000;
    FUN_08003c72(0,0x55,&local_18,6);
    local_18 = 0x48000055;
    local_14._0_2_ = 0x28cd;
    FUN_08003c72(0,0x6a,&local_18,6);
    local_18 = 0;
    local_14 = CONCAT22(local_14._2_2_,0x7f48);
    FUN_08003c72(0,0x70,&local_18,6);
    local_18 = CONCAT22((short)((uint)local_18 >> 0x10),0xc000);
    FUN_08003c72(0,0x76,&local_18,2);
  }
  else {
    local_18 = param_2;
    local_14 = param_3;
    FUN_0800d7ec(0,&DAT_2000244c,0x20);
    FUN_0800d7ec(1,&DAT_2000246c,0x20);
  }
  if (param_1 != 0) {
    DAT_200024dc = (undefined1)param_1;
  }
  return;
}



/* ==== 0800ab58 FUN_0800ab58 ==== */

void FUN_0800ab58(byte param_1)

{
  DAT_200005ea = param_1 | 0x80;
  return;
}



/* ==== 0800ab68 FUN_0800ab68 ==== */

void FUN_0800ab68(byte param_1)

{
  DAT_200005eb = param_1 | 0x80;
  return;
}



/* ==== 0800ab78 FUN_0800ab78 ==== */

void FUN_0800ab78(byte param_1)

{
  DAT_200005ec = param_1 | 0x80;
  return;
}



/* ==== 0800ab88 FUN_0800ab88 ==== */

void FUN_0800ab88(void)

{
  FUN_08003150(&DAT_2000244c,&DAT_20000608,0x40);
  return;
}



/* ==== 0800aba0 FUN_0800aba0 ==== */

undefined4 FUN_0800aba0(void)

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



/* ==== 0800abdc FUN_0800abdc ==== */

undefined4 FUN_0800abdc(void)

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



/* ==== 0800ac18 FUN_0800ac18 ==== */

undefined1 FUN_0800ac18(void)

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



/* ==== 0800ac40 FUN_0800ac40 ==== */

undefined4 FUN_0800ac40(void)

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



/* ==== 0800ac7c FUN_0800ac7c ==== */

undefined4 FUN_0800ac7c(void)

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



/* ==== 0800acb4 FUN_0800acb4 ==== */

undefined4 FUN_0800acb4(void)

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



/* ==== 0800acf0 FUN_0800acf0 ==== */

bool FUN_0800acf0(undefined1 param_1)

{
  DAT_200005e1 = param_1;
  return DAT_200005cc == '\b';
}



/* ==== 0800ad10 FUN_0800ad10 ==== */

bool FUN_0800ad10(undefined1 param_1)

{
  DAT_200005e2 = param_1;
  return DAT_200005cc == '\x05';
}



/* ==== 0800ad30 FUN_0800ad30 ==== */

void FUN_0800ad30(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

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
    FUN_08003c72(0,0x51,&local_10,1);
  }
  else {
    DAT_2000244c = DAT_2000244c & 0xfe | (byte)param_1 & 1;
    local_10 = param_4;
    FUN_0800d7ec(0,&DAT_2000244c,8);
  }
  return;
}



/* ==== 0800ad9c FUN_0800ad9c ==== */

void FUN_0800ad9c(void)

{
  uint in_r3;
  uint local_8;
  
  local_8 = (uint)DAT_200005e0;
  if (local_8 == 0) {
    FUN_08003c72(0,0,&local_8,1);
  }
  else {
    local_8 = in_r3;
    FUN_0800fb04();
  }
  DAT_200024df = 0;
  DAT_200024e0 = 0;
  DAT_200024e1 = 0;
  DAT_200024e2 = 0;
  return;
}



/* ==== 0800add0 FUN_0800add0 ==== */

void FUN_0800add0(void)

{
  undefined4 local_8;
  
  if (DAT_200005e0 == '\0') {
    local_8 = 7;
    FUN_08003c72(0,0,&local_8,1);
  }
  return;
}



/* ==== 0800adf8 FUN_0800adf8 ==== */

void FUN_0800adf8(void)

{
  DAT_200005e8 = 1;
  return;
}



/* ==== 0800ae04 FUN_0800ae04 ==== */

void FUN_0800ae04(void)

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



/* ==== 0800aea8 FUN_0800aea8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800aea8(void)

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
  
  uVar2 = DAT_20002350;
  uVar1 = DAT_2000234c;
  if (DAT_200005e0 == '\0') {
    DAT_20002574 = DAT_200024e4;
    DAT_20002575 = DAT_200024e5;
    _DAT_20002576 = CONCAT11(DAT_200024e6,DAT_200024e7);
    DAT_20002578 = DAT_200024ea;
    DAT_20002579 = DAT_200024e9;
    DAT_2000257a = DAT_200024e8;
    DAT_200005dc = _DAT_20002576 * -5;
    DAT_200005d8 = _DAT_20002576 * -5;
  }
  else {
    local_20._2_2_ = (ushort)((uint)DAT_2000234c >> 0x10);
    uVar5 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
    local_20._0_2_ = (undefined2)uVar1;
    local_20 = CONCAT22(uVar5,(undefined2)local_20);
    local_1c._0_2_ = (ushort)uVar2;
    iVar7 = FUN_0800344e((short)((ushort)local_1c >> 8 | (ushort)local_1c << 8) * 0x239b,1000);
    uVar5 = FUN_0800344e(iVar7,10);
    uVar3 = DAT_20002358;
    uVar1 = DAT_20002354;
    local_1c = CONCAT22((short)((uint)uVar2 >> 0x10),uVar5);
    DAT_200023cc = local_20;
    DAT_200023d0 = local_1c;
    DAT_200005dc = -iVar7;
    DAT_200005d8 = -iVar7;
    local_20._2_2_ = (ushort)((uint)DAT_20002354 >> 0x10);
    uVar5 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
    uVar4 = DAT_20002360;
    uVar2 = DAT_2000235c;
    local_20._0_2_ = (undefined2)uVar1;
    local_20 = CONCAT22(uVar5,(undefined2)local_20);
    DAT_200023d8 = uVar3;
    DAT_200023d4 = local_20;
    local_20._2_2_ = (ushort)((uint)DAT_2000235c >> 0x10);
    uVar5 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
    uVar3 = DAT_20002368;
    uVar1 = DAT_20002364;
    local_20._0_2_ = (undefined2)uVar2;
    local_20 = CONCAT22(uVar5,(undefined2)local_20);
    DAT_200023e0 = uVar4;
    DAT_200023dc = local_20;
    local_20._2_2_ = (ushort)((uint)DAT_20002364 >> 0x10);
    uVar6 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
    local_20._0_2_ = (undefined2)uVar1;
    local_20 = CONCAT22(uVar6,(undefined2)local_20);
    DAT_200023e8 = uVar3;
    DAT_200023e4 = local_20;
    DAT_200005d4 = (DAT_200023cc >> 0x10) + (DAT_200023d4 >> 0x10) + (DAT_200023dc >> 0x10) + (uint)uVar6;
  }
  return;
}



/* ==== 0800b048 FUN_0800b048 ==== */

void FUN_0800b048(uint param_1,undefined4 param_2,undefined4 param_3,uint param_4)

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
    FUN_08003c72(0,0x51,&local_10,1);
  }
  else {
    DAT_2000244c = DAT_2000244c & 0xfd | (byte)((param_1 & 1) << 1);
    local_10 = param_4;
    FUN_0800d7ec(0,&DAT_2000244c,8);
  }
  return;
}



/* ==== 0800b0b8 FUN_0800b0b8 ==== */

void FUN_0800b0b8(undefined2 *param_1)

{
  uint uVar1;
  uint uVar2;
  undefined2 local_c;
  
  local_c = (ushort)CONCAT31((int3)DAT_20000648,(char)(DAT_20000648 >> 8)) & 0xff7f;
  uVar1 = DAT_20000648 & 0x7fffff;
  uVar2 = DAT_20000648 & 0xffffff;
  *param_1 = CONCAT11((undefined1)local_c,local_c._1_1_);
  param_1[1] = CONCAT11((char)(uVar2 >> 0x17),(char)(uVar1 >> 0xf));
  param_1[2] = 0;
  return;
}



/* ==== 0800b11c FUN_0800b11c ==== */

void FUN_0800b11c(uint param_1)

{
  undefined4 local_10;
  
  if (DAT_200005e0 == '\0') {
    local_10 = 0xe;
    FUN_08003c72(param_1 & 1,1,&local_10);
  }
  return;
}



/* ==== 0800b148 FUN_0800b148 ==== */

undefined4 FUN_0800b148(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 local_10;
  
  if (DAT_200005e0 == '\0') {
    local_10 = 0xf;
    uVar1 = FUN_08003c72(param_1 & 1,1,&local_10);
  }
  else {
    local_10 = param_4;
    FUN_0800bfb8();
    FUN_0800fb2c();
    uVar1 = 1;
  }
  return uVar1;
}



/* ==== 0800b17c FUN_0800b17c ==== */

void FUN_0800b17c(void)

{
  FUN_08007eac(3,4,1);
  DAT_200005e0 = FUN_08007e94(3,4);
  if (DAT_200005e0 == '\0') {
    FUN_08007eac(0,4);
    FUN_0800807c(0,4);
  }
  FUN_0800ab88();
  FUN_08007eac(1,4);
  FUN_08007eac(1,5);
  FUN_0800807c(1,4);
  FUN_0800807c(1,5);
  DAT_200024cd = 0x14;
  DAT_200024d0 = 100;
  DAT_200024cc = 0x3c;
  DAT_200024ce = 100;
  DAT_200024d2 = 100;
  DAT_200024d4 = 10;
  DAT_200024e3 = 0xfa;
  FUN_080033c4(0,&DAT_20001882);
  if (DAT_200005e0 == '\0') {
    FUN_08003b24();
  }
  else {
    FUN_08006a1c();
  }
  FUN_08006494();
  DAT_200005cc = 0;
  return;
}



/* ==== 0800b228 FUN_0800b228 ==== */

void FUN_0800b228(uint param_1,undefined4 param_2,undefined4 param_3,uint param_4)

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
    FUN_08003c72(0,0x51,&local_10,1);
  }
  else {
    DAT_2000244c = DAT_2000244c & 0xfc | (byte)param_1 & 1 | (byte)((param_1 & 1) << 1);
    local_10 = param_4;
    FUN_0800d7ec(0,&DAT_2000244c,8);
  }
  return;
}



/* ==== 0800b2a8 FUN_0800b2a8 ==== */

void FUN_0800b2a8(void)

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
    uVar4 = FUN_0800db70(uVar3);
    uVar5 = (uVar4 + 0x111) * 10 & 0xffff;
    DAT_200017d3 = (undefined1)uVar5;
    DAT_200017d4 = (undefined1)(uVar5 >> 8);
    DAT_20001794 = (undefined1)(uVar4 & 0xffff);
    DAT_20001795 = (undefined1)((uVar4 & 0xffff) >> 8);
    uVar3 = FUN_0800344e((uint)CONCAT11(DAT_20002588,DAT_20002587) * 10000,uVar2 - CONCAT11(DAT_20002588,DAT_20002587));
    uVar4 = FUN_0800db70(uVar3);
    uVar5 = (uVar4 + 0x111) * 10 & 0xffff;
    DAT_200017d5 = (undefined1)uVar5;
    DAT_200017d6 = (undefined1)(uVar5 >> 8);
    DAT_20001796 = (undefined1)(uVar4 & 0xffff);
    DAT_20001797 = (undefined1)((uVar4 & 0xffff) >> 8);
    uVar3 = FUN_0800344e((uint)CONCAT11(DAT_2000258c,DAT_2000258b) * 10000,uVar2 - CONCAT11(DAT_2000258c,DAT_2000258b));
    uVar2 = FUN_0800db70(uVar3);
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
      uVar1 = FUN_0800db2c(uVar3);
      (&DAT_2000242c)[uVar2 * 4] = uVar1;
      *(short *)(&DAT_200017d3 + uVar2 * 2) = ((&DAT_2000242c)[uVar2 * 4] + 0x111) * 10;
      uVar1 = (&DAT_2000242c)[uVar2 * 4];
      (&DAT_20001794)[uVar2 * 2] = (char)uVar1;
      (&DAT_20001795)[uVar2 * 2] = (char)((ushort)uVar1 >> 8);
      uVar3 = FUN_0800343a(((int)(uint)(ushort)(&DAT_200023ae)[uVar2 * 4] >> 8 | ((ushort)(&DAT_200023ae)[uVar2 * 4] & 0x7f) << 8) * 0xe3,1000);
      uVar1 = FUN_0800db2c(uVar3);
      (&DAT_2000242e)[uVar2 * 4] = uVar1;
    }
    uVar1 = FUN_0800344e(DAT_200005d8,10);
    DAT_200017e7 = (undefined1)uVar1;
    DAT_200017e8 = (undefined1)((ushort)uVar1 >> 8);
    uVar1 = FUN_0800343a(DAT_200005d4,10);
    DAT_200017e9 = (undefined1)uVar1;
    DAT_200017ea = (undefined1)((ushort)uVar1 >> 8);
    DAT_20001817 = (byte)((((byte)DAT_200023cc & 3) >> 1) << 2) | ((byte)DAT_200023cc & 1) << 1 | DAT_20001817 & 0xf9;
  }
  return;
}



/* ==== 0800b51c FUN_0800b51c ==== */

void FUN_0800b51c(void)

{
  int iVar1;
  
  if (DAT_200005e0 == '\0') {
    DAT_200005f0 = DAT_200005f0 + 1;
    iVar1 = FUN_08003b44(0,0x67,&DAT_2000254b,3);
    if (iVar1 != 0) {
      DAT_200005f8 = DAT_200005f8 + 1;
      FUN_0800ae04(0);
      DAT_200024e3 = 0xfa;
    }
    DAT_20000600 = FUN_0800343a(DAT_200005f8 * 100,DAT_200005f0);
  }
  else {
    FUN_0800b73c(0);
  }
  return;
}



/* ==== 0800b590 FUN_0800b590 ==== */

void FUN_0800b590(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    if (DAT_200005e0 == '\0') {
      DAT_200005f0 = DAT_200005f0 + 1;
      iVar1 = FUN_08003b44(0,0x1d,&DAT_20002501,0x34);
      if (iVar1 != 0) {
        DAT_200005f8 = DAT_200005f8 + 1;
        FUN_0800be30(0);
        DAT_200024e3 = 0xfa;
      }
      DAT_20000600 = FUN_0800343a(DAT_200005f8 * 100,DAT_200005f0);
    }
    else {
      iVar1 = FUN_0800d70c(3,&DAT_2000236c,0x20);
      if (iVar1 != 0) {
        DAT_200024e3 = 0xfa;
      }
    }
  }
  else if (param_1 == 1) {
    if (DAT_200005e0 == '\0') {
      DAT_200005f0 = DAT_200005f0 + 1;
      iVar1 = FUN_08003b44(0,0x1d,&DAT_20002501,0x34);
      if (iVar1 != 0) {
        DAT_200005f8 = DAT_200005f8 + 1;
        FUN_0800be30(0);
        DAT_200024e3 = 0xfa;
      }
      DAT_20000600 = FUN_0800343a(DAT_200005f8 * 100,DAT_200005f0);
    }
    else {
      iVar1 = FUN_0800d70c(4,&DAT_2000238c,0x20);
      if (iVar1 != 0) {
        DAT_200024e3 = 0xfa;
      }
    }
  }
  return;
}



/* ==== 0800b68c FUN_0800b68c ==== */

void FUN_0800b68c(void)

{
  int iVar1;
  
  if (DAT_200005e0 == '\0') {
    DAT_200005f0 = DAT_200005f0 + 1;
    iVar1 = FUN_08003b44(0,0,&DAT_200024e4,7);
    if (iVar1 != 0) {
      DAT_200005f8 = DAT_200005f8 + 1;
      FUN_0800aea8(0);
      FUN_080064b0(DAT_200005dc,DAT_200005d4);
      DAT_200024e3 = 0xfa;
    }
    DAT_20000600 = FUN_0800343a(DAT_200005f8 * 100,DAT_200005f0);
  }
  else {
    iVar1 = FUN_0800d70c(2,&DAT_2000234c,0x20);
    FUN_0800aea8(0);
    FUN_080064b0(DAT_200005dc,DAT_200005d4);
    if (iVar1 != 0) {
      DAT_200024e3 = 0xfa;
    }
  }
  return;
}



/* ==== 0800b73c FUN_0800b73c ==== */

void FUN_0800b73c(int param_1)

{
  int iVar1;
  
  if (DAT_200005e0 == '\0') {
    DAT_200005f0 = DAT_200005f0 + 1;
    iVar1 = FUN_08003b44(0,0x4d,&DAT_20002531,0x43);
    if (iVar1 != 0) {
      DAT_200005f8 = DAT_200005f8 + 1;
      FUN_0800ae04(0);
      DAT_200024e3 = 0xfa;
    }
    DAT_20000600 = FUN_0800343a(DAT_200005f8 * 100,DAT_200005f0);
  }
  else if (param_1 == 0) {
    iVar1 = FUN_0800d70c(6,&DAT_2000248c,0x20);
    if (iVar1 != 0) {
      DAT_200024e3 = 0xfa;
    }
  }
  else {
    iVar1 = FUN_0800d70c(7,&DAT_200024ac,0x20);
    if (iVar1 != 0) {
      DAT_200024e3 = 0xfa;
    }
  }
  return;
}



/* ==== 0800b7e0 FUN_0800b7e0 ==== */

int FUN_0800b7e0(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = FUN_08003b44(0,0x8f,&DAT_20002573,1);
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



/* ==== 0800b810 FUN_0800b810 ==== */

void FUN_0800b810(void)

{
  int iVar1;
  
  if (DAT_200005e0 == '\0') {
    DAT_200005f0 = DAT_200005f0 + 1;
    iVar1 = FUN_08003b44(0,7,&DAT_200024eb,0x16);
    if (iVar1 != 0) {
      DAT_200005f8 = DAT_200005f8 + 1;
      DAT_200024e3 = 0xfa;
    }
    DAT_20000600 = FUN_0800343a(DAT_200005f8 * 100,DAT_200005f0);
  }
  else {
    iVar1 = FUN_0800d70c(5,&DAT_200023ac,0x20);
    if (iVar1 != 0) {
      DAT_200024e3 = 0xfa;
    }
  }
  return;
}



/* ==== 0800b890 FUN_0800b890 ==== */

void FUN_0800b890(void)

{
  undefined4 local_8;
  
  if (DAT_200005e0 == '\0') {
    local_8 = 0xd;
    FUN_08003c72(0,0,&local_8,1);
  }
  DAT_200024df = 0;
  DAT_200024e0 = 0;
  DAT_200024e1 = 0;
  DAT_200024e2 = 0;
  return;
}



/* ==== 0800b8c8 FUN_0800b8c8 ==== */

void FUN_0800b8c8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int extraout_r1;
  
                    /* WARNING: Switch is manually overridden */
  switch(DAT_200005cc) {
  case 0:
    FUN_0800807c(1,4);
    if (DAT_200005e0 == '\0') {
      FUN_0800b7e0();
    }
    DAT_200005cc = 1;
    break;
  case 1:
    if (DAT_200005e0 == '\0') {
      FUN_0800b7e0();
    }
    uVar2 = FUN_080033a2(&DAT_20001882);
    if (10 < uVar2) {
      DAT_200005cc = 2;
    }
    FUN_08007e80(1,4);
    break;
  default:
    FUN_0800807c(1,4);
    DAT_200005e7 = '\x01';
    if (DAT_200005e0 == '\0') {
      FUN_0800b7e0();
    }
    if (DAT_200005e9 == '\0') {
      DAT_200005e8 = '\x01';
    }
    else {
      FUN_0800add0();
    }
    DAT_200005ed = '\x01';
    DAT_200005cc = 4;
    break;
  case 4:
    FUN_0800b68c();
    if (DAT_200005e6 != '\0') {
      FUN_0800b890();
      DAT_200005e6 = '\0';
    }
    if (DAT_200005e7 != '\0') {
      FUN_0800aaa0(6);
      FUN_08009ab4(3,6);
      DAT_200005e7 = '\0';
      DAT_200005ed = '\x01';
      FUN_08009508();
    }
    if (DAT_200005e8 != '\0') {
      FUN_0800ad9c();
      DAT_200005e8 = '\0';
      FUN_08009508();
    }
    if (DAT_200005ec == 0) {
      if (DAT_200005ea == 0) {
        if (DAT_200005eb != 0) {
          FUN_0800b048(DAT_200005eb & 1);
          DAT_200005eb = 0;
          DAT_200005ed = '\x01';
          FUN_08009508();
        }
      }
      else {
        FUN_0800ad30(DAT_200005ea & 1);
        DAT_200005ea = 0;
        DAT_200005ed = '\x01';
        FUN_08009508();
      }
    }
    else {
      FUN_0800b228(DAT_200005ec & 1);
      DAT_200005ec = 0;
      FUN_08009508();
    }
    if (DAT_200005ed == '\0') {
      uVar3 = FUN_080033a2(&DAT_20001882);
      FUN_0800343a(uVar3,5);
      if (extraout_r1 == 0) {
        FUN_0800b590(0);
      }
      else if (extraout_r1 == 1) {
        FUN_0800b590(1);
      }
      else if (extraout_r1 == 2) {
        FUN_0800b810(0);
      }
      else {
        FUN_0800be30(0);
        DAT_200005ee = '\x01';
        if (DAT_200024dc == '\0') {
          FUN_0800a0e8();
        }
      }
    }
    else {
      FUN_0800b73c(0);
      FUN_0800b73c(1);
      DAT_200005ed = '\0';
      if (DAT_200024dc != '\0') {
        DAT_200024dc = DAT_200024dc + -1;
        iVar4 = func_0x0800a570();
        if (iVar4 == 0) {
          if (DAT_200024dc == '\0') {
            DAT_200024df = 1;
            DAT_200024e2 = 1;
          }
          else {
            FUN_0800aaa0(0);
            DAT_200005ed = '\x01';
          }
        }
        else {
          DAT_200024df = 0;
          DAT_200024dc = '\0';
        }
      }
      if (DAT_200024dd != '\0') {
        DAT_200024dd = DAT_200024dd + -1;
        iVar4 = FUN_08009ee4();
        if (iVar4 == 0) {
          if (DAT_200024dd == '\0') {
            DAT_200024e0 = 1;
            DAT_200024e2 = 1;
          }
          else {
            FUN_08009ab4(1,0);
            DAT_200005ed = '\x01';
          }
        }
        else {
          DAT_200024e0 = 0;
          DAT_200024dd = '\0';
        }
      }
      if (DAT_200024de != '\0') {
        DAT_200024de = DAT_200024de + -1;
        iVar4 = FUN_08009fb4();
        if (iVar4 == 0) {
          if (DAT_200024de == '\0') {
            DAT_200024e1 = 1;
            DAT_200024e2 = 1;
          }
          else {
            FUN_08009ab4(2,0);
            DAT_200005ed = '\x01';
          }
        }
        else {
          DAT_200024e1 = 0;
          DAT_200024de = '\0';
        }
      }
    }
    if ('\0' < DAT_200005e2) {
      DAT_200005cc = 5;
    }
    if ('\0' < DAT_200005e1) {
      FUN_08009a7c(5,500,0x14,1000,200,900);
      DAT_200005cc = 5;
    }
    break;
  case 5:
    FUN_0800b73c(0);
    if (DAT_200005e2 < '\x01') {
      DAT_200005cc = 2;
    }
    else {
      DAT_200005e2 = DAT_200005e2 + -1;
      FUN_0800a038();
      if (DAT_200005e0 == '\0') {
        FUN_0800b11c();
      }
      DAT_200005e2 = '\0';
    }
    if ('\0' < DAT_200005e1) {
      FUN_0800a038();
      DAT_200005cc = 6;
    }
    break;
  case 6:
    FUN_0800b73c(0);
    FUN_0800b73c(1);
    if (DAT_200024dd != '\0') {
      DAT_200024dd = DAT_200024dd + -1;
      iVar4 = FUN_08009ee4();
      if (iVar4 == 0) {
        if (DAT_200024dd == '\0') {
          DAT_200024e0 = 1;
          DAT_200024e2 = 1;
        }
        else {
          FUN_08009ab4(1,0);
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
    else if (DAT_200005e1 < '\x01') {
      DAT_200005cc = 2;
    }
    else {
      DAT_200005e1 = DAT_200005e1 + -1;
    }
    break;
  case 7:
    cVar1 = FUN_0800b148();
    if (cVar1 == '\x01') {
      DAT_200005cc = 8;
    }
    else if (DAT_200005e1 < '\x01') {
      DAT_200005cc = 2;
    }
    else {
      DAT_200005e1 = DAT_200005e1 + -1;
    }
    break;
  case 8:
    FUN_08007e80(1,4,param_3,DAT_200005cc,param_3,param_4);
    if (DAT_200005e1 < '\x01') {
      DAT_200005cc = 2;
    }
    else {
      DAT_200005e1 = DAT_200005e1 + -1;
    }
    break;
  case 9:
  }
  if (DAT_200005ee != '\0') {
    FUN_0800b2a8();
    DAT_200005ee = '\0';
  }
  if (DAT_200024e3 != '\0') {
    DAT_200024e3 = DAT_200024e3 + -1;
  }
  iVar4 = FUN_080033a2(&DAT_20001882);
  FUN_080033c4(iVar4 + 1,&DAT_20001882);
  return;
}



/* ==== 0800bd48 FUN_0800bd48 ==== */

undefined4 FUN_0800bd48(void)

{
  DAT_200005e9 = (byte)(((byte)DAT_200023cc & 0xf) >> 3);
  if (DAT_200005e0 == '\0') {
    DAT_200005e9 = DAT_20002574 & 7;
    FUN_08007eac(0,4);
    FUN_08007e80(0,4);
  }
  FUN_08007eac(1,4,0);
  FUN_08007eac(1,5,0);
  FUN_08007eac(3,4);
  if (DAT_200005e0 != '\0') {
    FUN_080069e8();
  }
  FUN_08006488();
  return 1;
}



/* ==== 0800bdbc FUN_0800bdbc ==== */

undefined4 FUN_0800bdbc(void)

{
  DAT_200005e9 = (byte)(((byte)DAT_200023cc & 0xf) >> 3);
  if (DAT_200005e0 == '\0') {
    DAT_200005e9 = DAT_20002574 & 7;
    FUN_08007eac(0,4);
    FUN_08007e80(0,4);
  }
  FUN_08007eac(1,4,0);
  FUN_08007eac(1,5,0);
  if (DAT_200005e0 != '\0') {
    FUN_080069e8();
  }
  FUN_08007eac(3,4);
  FUN_08006488();
  return 1;
}



/* ==== 0800be30 FUN_0800be30 ==== */

void FUN_0800be30(undefined4 param_1,undefined4 param_2,uint param_3,undefined1 *param_4)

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
      uVar1 = FUN_0800343a(((int)(uint)*(ushort *)(&DAT_2000236c + (uint)(byte)(&DAT_08011bdc)[uVar2] * 2) >> 8 |
                           (*(ushort *)(&DAT_2000236c + (uint)(byte)(&DAT_08011bdc)[uVar2] * 2) & 0x7f) << 8) * 0xb7,1000);
      (&DAT_200023ec)[uVar2] = uVar1;
    }
  }
  return;
}



/* ==== 0800bf1c FUN_0800bf1c ==== */

void FUN_0800bf1c(void)

{
  FUN_08007eac(3,4,1);
  DAT_200005e0 = FUN_08007e94(3,4);
  if (DAT_200005e0 == '\0') {
    FUN_08007eac(0,4);
    FUN_0800807c(0,4);
  }
  FUN_08007eac(1,4);
  FUN_0800807c(1,4);
  DAT_200024cd = 0x14;
  DAT_200024d0 = 100;
  DAT_200024cc = 0x3c;
  DAT_200024ce = 100;
  DAT_200024d2 = 100;
  DAT_200024d4 = 10;
  DAT_200024e3 = 0xfa;
  FUN_080033c4(0,&DAT_20001882);
  if (DAT_200005e0 == '\0') {
    FUN_08003b24();
  }
  else {
    FUN_08006a1c();
  }
  FUN_08006494();
  FUN_0800acf0(0);
  DAT_200005cc = 3;
  return;
}



/* ==== 0800bfb8 FUN_0800bfb8 ==== */

void FUN_0800bfb8(void)

{
  DAT_2000248f = (DAT_2000248f & 0xcf) + 0x10;
  FUN_0800d7ec(0,&DAT_2000248c,8);
  return;
}



/* ==== 0800bfd8 FUN_0800bfd8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800bfd8(void)

{
  undefined1 *puVar1;
  uint uVar2;
  
  if (_DAT_08020000 != -1) {
    puVar1 = &DAT_08020000;
    for (uVar2 = 0; uVar2 < 2; uVar2 = uVar2 + 1) {
      FUN_0801164e(puVar1);
      puVar1 = puVar1 + 0x200;
    }
  }
  return;
}



/* ==== 0800c008 FUN_0800c008 ==== */

void FUN_0800c008(undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4,undefined1 param_5,undefined1 param_6)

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



/* ==== 0800c030 FUN_0800c030 ==== */

void FUN_0800c030(void)

{
  if (DAT_200005ad != '\0') {
    DAT_200005ad = '\0';
    FUN_0800f5cc();
    FUN_080044bc(&DAT_2000059d);
  }
  FUN_08004468(&DAT_20001f98);
  FUN_0800f4f8();
  return;
}



/* ==== 0800c064 FUN_0800c064 ==== */

void FUN_0800c064(int param_1)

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



/* ==== 0800c100 FUN_0800c100 ==== */

undefined4 FUN_0800c100(undefined2 *param_1,char *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  ushort uVar4;
  
  uVar4 = 0;
  if (*param_2 == '~') {
    uVar2 = FUN_0800d9d0(param_2 + 9);
    if ((~(((int)uVar2 >> 8 & 0xfU) + ((int)(uVar2 & 0xff) >> 4) + (uVar2 & 0xf)) + 1 & 0xf) == (int)uVar2 >> 0xc) {
      uVar2 = uVar2 & 0xfff;
      if (uVar2 + 0x12 < 0xfb) {
        for (uVar3 = 0; uVar3 < uVar2 + 0xc; uVar3 = uVar3 + 1 & 0xff) {
          uVar4 = (byte)param_2[uVar3 + 1] + uVar4;
        }
        uVar3 = FUN_0800d9d0(param_2 + uVar2 + 0xd);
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



/* ==== 0800c1b8 FUN_0800c1b8 ==== */

undefined4 FUN_0800c1b8(void)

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
            ((uVar2 = FUN_08007e94(2,5,DAT_20001833,DAT_2000209c,in_r3), (uVar2 & 0x20) != 0 || (DAT_200005d8 < -499)))))) || (499 < DAT_200005d8)) {
    uVar2 = FUN_08007e94(0,3);
    if ((((((~(uVar2 >> 3) & 1) == 0) && (uVar2 = FUN_08007e94(2,10), (~(uVar2 >> 10) & 1) == 0)) && (DAT_20001886 < 0x65)) &&
        ((uVar2 = FUN_08007e94(2,5), (uVar2 & 0x20) == 0 && (-0x1f5 < DAT_200005d8)))) &&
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
      FUN_0800ced8(0x31);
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
        iVar3 = FUN_0800acf0(0x14);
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
        FUN_0800ab78(0);
        DAT_20001851 = 0xf0;
        DAT_20001852 = 0;
        uVar5 = 0;
        sVar1 = CONCAT11(DAT_2000185a,DAT_20001859);
      }
      goto LAB_0800c478;
    }
    if (DAT_20001839 != '\0') {
      FUN_0800ab58(0);
      DAT_20001851 = 0xf0;
      DAT_20001852 = 0;
      uVar5 = 0;
      sVar1 = CONCAT11(DAT_2000185a,DAT_20001859);
      goto LAB_0800c478;
    }
    iVar3 = FUN_0800ad10(0x14);
    if (iVar3 != 0) {
      uVar5 = 4;
      sVar1 = CONCAT11(DAT_2000185a,DAT_20001859);
      goto LAB_0800c478;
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
LAB_0800c478:
  DAT_2000185a = (byte)((ushort)sVar1 >> 8);
  DAT_20001859 = (byte)sVar1;
  return uVar5;
}



/* ==== 0800c534 FUN_0800c534 ==== */

/* WARNING: Removing unreachable block (ram,0x0800c558) */

undefined4 FUN_0800c534(void)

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



/* ==== 0800c584 FUN_0800c584 ==== */

undefined4 FUN_0800c584(void)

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



/* ==== 0800c5e0 FUN_0800c5e0 ==== */

/* WARNING: Removing unreachable block (ram,0x0800c610) */
/* WARNING: Removing unreachable block (ram,0x0800c618) */
/* WARNING: Removing unreachable block (ram,0x0800c608) */

undefined4 FUN_0800c5e0(void)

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



/* ==== 0800c624 FUN_0800c624 ==== */

undefined4 FUN_0800c624(void)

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



/* ==== 0800c684 FUN_0800c684 ==== */

void FUN_0800c684(void)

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



/* ==== 0800c6d4 FUN_0800c6d4 ==== */

void FUN_0800c6d4(void)

{
  int iVar1;
  uint uVar2;
  
  DAT_20001838 = FUN_0800abdc();
  DAT_20001839 = FUN_0800aba0();
  if (DAT_20001838 == '\0') {
    if ((DAT_20001844 < 0xb) || (DAT_20001845 != 0)) {
      iVar1 = FUN_0800c624();
      if ((iVar1 == 1) && (DAT_20001845 == 0)) {
        if (DAT_20001840 == '\0') {
          FUN_0800ab68(1);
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
            FUN_08010844();
            FUN_0800adf8();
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
      FUN_0800ab68(1);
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
        FUN_0800ab68(0);
        DAT_20001841 = '\x06';
      }
      else {
        DAT_20001841 = DAT_20001841 + -1;
      }
    }
    else if ((((int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832) < 1) && (iVar1 = FUN_0800c5e0(), iVar1 == 0)) &&
            (DAT_20001844 == 0)) {
      if (DAT_20001841 == '\0') {
        FUN_0800ab68(0);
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
        FUN_08009a7c(DAT_20002030,(uint)DAT_20002032 * 0x19,0x28,5000,CONCAT11(DAT_20002117,DAT_20002116),(uint)DAT_2000202e * 0x19);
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
      iVar1 = FUN_0800c534();
      if ((iVar1 == 0) && (DAT_20001842 == 0)) {
        if (DAT_2000183d == '\0') {
          FUN_0800ab58(0);
          FUN_0800ced8(10);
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
      FUN_0800ab58(0);
      FUN_0800ced8(10);
      DAT_2000183d = '\x06';
    }
    else {
      DAT_2000183d = DAT_2000183d + -1;
    }
    DAT_2000183c = '\0';
    DAT_2000183a = 1;
    goto LAB_0800cb58;
  }
  if ((DAT_2000183a == '\0') && (DAT_20001834 != 0)) {
    FUN_08010844();
    FUN_0800adf8();
    DAT_20001844 = 1;
    DAT_20001845 = 1;
    DAT_20001842 = 1;
    DAT_20001843 = 1;
    DAT_2000183c = '\x06';
    DAT_20001848 = 0;
    DAT_2000184d = 0;
    DAT_2000184e = 0;
  }
  if ((DAT_2000183a == '\x01') && (DAT_20001834 == 0)) {
    DAT_20001823 = DAT_20001823 & 0xef;
  }
  DAT_2000183a = DAT_20001834;
  if ((DAT_20001842 < 0xb) || (DAT_20001843 != 0)) {
    iVar1 = FUN_0800c584();
    if (iVar1 != 0) {
      if ('\0' < DAT_20001846) {
        FUN_0800ab58(1);
        DAT_20001846 = '\0';
        FUN_0800ced8(4);
        DAT_20001866 = 1;
        goto LAB_0800cb22;
      }
    }
    iVar1 = FUN_0800c584();
    if ((iVar1 != 0) && (DAT_2000183c == '\x05')) {
      FUN_0800ab58(1);
      FUN_0800ced8(4);
      DAT_20001866 = 1;
    }
  }
  else {
    FUN_0800ab58(1);
    DAT_20001866 = 1;
  }
LAB_0800cb22:
  DAT_20001817 = (DAT_20001834 & 1) << 5 | DAT_20001817 & 0xdf;
  DAT_2000183d = '\x18';
  if (DAT_2000183c != '\0') {
    DAT_2000183c = DAT_2000183c + -1;
  }
LAB_0800cb58:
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



/* ==== 0800cbb0 FUN_0800cbb0 ==== */

void FUN_0800cbb0(void)

{
  undefined4 local_10;
  
  local_10 = 0;
  if ((((DAT_08500bf1 != '\0') || (DAT_08500bf2 != '\0')) || (DAT_08500bf3 != '\0')) || (DAT_08500bf4 != '\0')) {
    FUN_0801172e(&DAT_08500bf1,4,&local_10);
  }
  return;
}



/* ==== 0800cbe4 FUN_0800cbe4 ==== */

void FUN_0800cbe4(void)

{
  undefined4 local_8;
  
  local_8 = 0xaaaaaaaa;
  FUN_0801172e(&DAT_08500bf1,4,&local_8);
  DAT_20002b61 = 1;
  return;
}



/* ==== 0800cc0c FUN_0800cc0c ==== */

void FUN_0800cc0c(void)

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
  DAT_20002092 = 0x14;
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



/* ==== 0800ce44 FUN_0800ce44 ==== */

void FUN_0800ce44(void)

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



/* ==== 0800cec4 FUN_0800cec4 ==== */

undefined1 FUN_0800cec4(uint param_1,uint param_2)

{
  return (&DAT_08011c3a)[param_2 ^ param_1];
}



/* ==== 0800ced8 FUN_0800ced8 ==== */

void FUN_0800ced8(undefined1 param_1)

{
  DAT_20001f1f = param_1;
  return;
}



/* ==== 0800cee4 FUN_0800cee4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800cee4(int param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined4 uVar3;
  uint uVar4;
  
  if (param_1 < 0xfe) {
    FUN_080033c4(0x1451090,&DAT_20001e5c);
    DAT_20001e64 = (char)param_1;
    uVar3 = FUN_080080b0();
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
    DAT_20001e6e = FUN_0800fb40(_DAT_20001825);
    DAT_20001e6f = FUN_0800fb40(_DAT_20001827);
    DAT_20001e70 = FUN_0800fb40(_DAT_200017df);
    DAT_20001e71 = FUN_0800fb40(_DAT_200017e1);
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
    DAT_20001e85 = 0x14;
    DAT_20001e86 = 2;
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



/* ==== 0800d1b4 FUN_0800d1b4 ==== */

undefined4 FUN_0800d1b4(int param_1)

{
  short extraout_r1;
  uint uVar1;
  
  if (param_1 < 500) {
    FUN_0800344e(((uint)DAT_20000678 - param_1) + 999,500);
    FUN_0800d94c(extraout_r1 * 0x40 + 0x40,&DAT_20001f58,0x40);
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



/* ==== 0800d214 FUN_0800d214 ==== */

void FUN_0800d214(void)

{
  uint uVar1;
  
  DAT_20001eeb = 0xff;
  for (uVar1 = 0; uVar1 < 8; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_20001c24)[uVar1 * 0x40] = 0xff;
  }
  return;
}



/* ==== 0800d23c FUN_0800d23c ==== */

void FUN_0800d23c(void)

{
  DAT_2000057a = 0xa5;
  return;
}



/* ==== 0800d248 FUN_0800d248 ==== */

void FUN_0800d248(void)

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
      FUN_0800cee4(DAT_20001f1f);
      FUN_080032e0(&DAT_20001eab,&DAT_20001e5c,0x40);
      DAT_20001e9d = '\x01';
      DAT_20001f1f = '\0';
    }
  }
  else if (DAT_20001e9e == '0') {
    iVar1 = FUN_0800d99c(extraout_r1 * 0x40 + 0x40,&DAT_20001eab,0x40);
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
    FUN_0800d99c(0,&DAT_20000678,2);
    DAT_20001e9e = '\0';
    DAT_20001e9d = '\0';
  }
  else if (DAT_20001e9e == -0x5b) {
    if (DAT_2000057c < 0x200) {
      FUN_0800339a(&DAT_20001eab,0x40);
      FUN_0800d99c((DAT_2000057c & 0x3ff) << 6,&DAT_20001eab,0x40);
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



/* ==== 0800d37c FUN_0800d37c ==== */

int FUN_0800d37c(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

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
      iVar1 = FUN_08007e44(uVar3);
      if (iVar1 == 0) {
        iVar2 = iVar2 + 0x1e13380;
      }
      else {
        iVar2 = iVar2 + 0x1e28500;
      }
    }
    for (uVar3 = 0; uVar3 < (param_2 - 1U & 0xff); uVar3 = uVar3 + 1 & 0xffff) {
      iVar2 = (uint)(byte)(&DAT_08011868)[uVar3] * 0x15180 + iVar2;
      iVar1 = FUN_08007e44(param_1);
      if ((iVar1 != 0) && (uVar3 == 1)) {
        iVar2 = iVar2 + 0x15180;
      }
    }
    param_6 = param_5 * 0x3c + param_4 * 0xe10 + (param_3 + -1) * 0x15180 + iVar2 + param_6;
  }
  return param_6;
}



/* ==== 0800d420 FUN_0800d420 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d420(undefined1 *param_1)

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
  FUN_0800f6f4(&local_2c,uVar5);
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



/* ==== 0800d70c FUN_0800d70c ==== */

undefined4 FUN_0800d70c(int param_1,int param_2,int param_3)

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
  FUN_08007e80(1,6);
  FUN_0800fb16(DAT_20000680);
  for (uVar4 = 0; uVar4 < 4; uVar4 = uVar4 + 1 & 0xff) {
    FUN_080083c8(*(undefined1 *)(local_20 * 4 + 0x8011c12 + uVar4),(undefined1)DAT_20000680);
  }
  for (uVar4 = 0; (int)uVar4 < param_3; uVar4 = uVar4 + 1 & 0xff) {
    uVar2 = FUN_080083c8(0xff,(undefined1)DAT_20000680);
    local_40[uVar4] = uVar2;
  }
  FUN_0800fb16(DAT_20000680);
  FUN_0800807c(1,6);
  FUN_0800fb16((DAT_20000680 & 0x7fff) << 1);
  uVar4 = 0;
  while( true ) {
    if ((int)(((uint)(param_3 >> 0x1f) >> 0x1d) + param_3) >> 3 <= (int)uVar4) {
      return 1;
    }
    uVar2 = auStack_3a[uVar4 * 8];
    uVar1 = auStack_3a[uVar4 * 8 + 1];
    uVar3 = FUN_0800d8f0(local_40 + uVar4 * 8);
    if (CONCAT11(uVar2,uVar1) != uVar3) break;
    for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1 & 0xffff) {
      *(undefined1 *)(param_2 + uVar4 * 8 + uVar3) = local_40[uVar4 * 8 + uVar3];
    }
    uVar4 = uVar4 + 1 & 0xffff;
  }
  return 0;
}



/* ==== 0800d7ec FUN_0800d7ec ==== */

undefined4 FUN_0800d7ec(int param_1,undefined1 *param_2,int param_3)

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
      uVar1 = FUN_0800d8f0(param_2 + uVar3 * 8);
      param_2[uVar3 * 8 + 6] = (char)((ushort)uVar1 >> 8);
      param_2[uVar3 * 8 + 7] = (char)uVar1;
      for (uVar2 = 0; uVar2 < 8; uVar2 = uVar2 + 1 & 0xff) {
        local_40[local_44 * 8 + uVar2] = param_2[uVar3 * 8 + uVar2];
      }
    }
  }
  FUN_08007e80(1,6);
  FUN_0800fb16((DAT_20000680 & 0x7fff) << 1);
  for (uVar3 = 0; uVar3 < 4; uVar3 = uVar3 + 1 & 0xff) {
    FUN_080083c8(*(undefined1 *)(local_20 * 4 + 0x8011c12 + uVar3),(undefined1)DAT_20000680);
    FUN_0800fb16(DAT_20000680);
  }
  for (uVar3 = 0; (int)uVar3 < param_3; uVar3 = uVar3 + 1 & 0xff) {
    FUN_080083c8(local_40[uVar3],(undefined1)DAT_20000680);
    FUN_0800fb16(DAT_20000680);
  }
  FUN_0800fb16(DAT_20000680);
  FUN_0800807c(1,6);
  FUN_0800fb16((DAT_20000680 & 0x7fff) << 1);
  return 0;
}



/* ==== 0800d8f0 FUN_0800d8f0 ==== */

void FUN_0800d8f0(int param_1)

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



/* ==== 0800d934 FUN_0800d934 ==== */

void FUN_0800d934(void)

{
  return;
}



/* ==== 0800d938 FUN_0800d938 ==== */

void FUN_0800d938(void)

{
  FUN_08006dc2(0,2,&DAT_20000678,6);
  return;
}



/* ==== 0800d94c FUN_0800d94c ==== */

undefined4 FUN_0800d94c(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (((param_1 < 0x7d41) && (-1 < param_1)) && (param_3 < 0x41)) {
    uVar1 = FUN_08006dc2(param_1,2,param_2,param_3,param_4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800d980 FUN_0800d980 ==== */

void FUN_0800d980(void)

{
  return;
}



/* ==== 0800d982 FUN_0800d982 ==== */

void FUN_0800d982(void)

{
  FUN_08007eac(3,0xb,5);
  FUN_08007eac(3,10,5);
  return;
}



/* ==== 0800d99c FUN_0800d99c ==== */

undefined4 FUN_0800d99c(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (((param_1 < 0x7d41) && (-1 < param_1)) && (param_3 < 0x41)) {
    uVar1 = FUN_08006e8c(param_1,2,param_2,param_3,param_4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800d9d0 FUN_0800d9d0 ==== */

undefined2 FUN_0800d9d0(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  uVar1 = FUN_0800882c(*param_1,param_1[1],param_3,param_4,param_4);
  uVar2 = FUN_0800882c(param_1[2],param_1[3]);
  return CONCAT11(uVar1,uVar2);
}



/* ==== 0800da00 FUN_0800da00 ==== */

int FUN_0800da00(uint param_1,int param_2)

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



/* ==== 0800db2c FUN_0800db2c ==== */

int FUN_0800db2c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = FUN_0800344e(param_1 * 10000,0xfff - param_1,param_1 * 10000,param_4,param_4);
  for (uVar2 = 0; (uVar2 < 0x92 && (uVar1 <= (uint)(&DAT_08011874)[uVar2])); uVar2 = uVar2 + 1 & 0xff) {
  }
  return uVar2 - 0x28;
}



/* ==== 0800db70 FUN_0800db70 ==== */

int FUN_0800db70(uint param_1)

{
  uint uVar1;
  
  for (uVar1 = 0; (uVar1 < 0x92 && (param_1 <= (uint)(&DAT_08011874)[uVar1])); uVar1 = uVar1 + 1 & 0xff) {
  }
  return uVar1 - 0x28;
}



/* ==== 0800db9c FUN_0800db9c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800db9c(void)

{
  undefined4 uVar1;
  
  if (_DAT_0803b000 == 0x145b5fad) {
    uVar1 = 1;
  }
  else {
    if (_DAT_0803b000 != -1) {
      FUN_0800dbc4();
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800dbc4 FUN_0800dbc4 ==== */

void FUN_0800dbc4(void)

{
  FUN_0801164e(&DAT_0803b000);
  return;
}



/* ==== 0800dbd4 FUN_0800dbd4 ==== */

void FUN_0800dbd4(void)

{
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  local_18 = 0x145b5fad;
  uStack_14 = 0xffffffff;
  uStack_10 = 0xffffffff;
  FUN_0801169c(&DAT_0803b000,4,&local_18,(int)register0x00000054 + -0xc);
  return;
}



/* ==== 0800dbf8 FUN_0800dbf8 ==== */

void FUN_0800dbf8(void)

{
  DAT_200006ac = DAT_200006ac + 1;
  return;
}



/* ==== 0800dc08 FUN_0800dc08 ==== */

void FUN_0800dc08(void)

{
  DAT_200006b0 = DAT_200006b0 + 1;
  return;
}



/* ==== 0800dc18 FUN_0800dc18 ==== */

void FUN_0800dc18(void)

{
  DAT_200006b4 = DAT_200006b4 + 1;
  return;
}



/* ==== 0800dc28 FUN_0800dc28 ==== */

void FUN_0800dc28(void)

{
  DAT_200006b8 = DAT_200006b8 + 1;
  return;
}



/* ==== 0800dc38 FUN_0800dc38 ==== */

void FUN_0800dc38(void)

{
  DAT_200006bc = DAT_200006bc + 1;
  return;
}



/* ==== 0800dc48 FUN_0800dc48 ==== */

void FUN_0800dc48(void)

{
  DAT_200006c0 = DAT_200006c0 + 1;
  return;
}



/* ==== 0800dc58 FUN_0800dc58 ==== */

void FUN_0800dc58(void)

{
  DAT_200006c4 = DAT_200006c4 + 1;
  return;
}



/* ==== 0800dc68 FUN_0800dc68 ==== */

void FUN_0800dc68(void)

{
  DAT_200006c8 = DAT_200006c8 + 1;
  return;
}



/* ==== 0800dc78 vec1_0800dc78 ==== */

void vec1_0800dc78(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080074a0(1);
  cVar2 = FUN_080074a0(0x21);
  if (cVar1 != '\0') {
    FUN_08006ffc(1);
    FUN_0800dbf8();
  }
  if (cVar2 != '\0') {
    FUN_08006ffc(0x21);
    FUN_0800dc38();
  }
  return;
}



/* ==== 0800dcb0 vec2_0800dcb0 ==== */

void vec2_0800dcb0(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080074a0(2);
  cVar2 = FUN_080074a0(0x22);
  if (cVar1 != '\0') {
    FUN_08006ffc(2);
    FUN_0800dc08();
  }
  if (cVar2 != '\0') {
    FUN_08006ffc(0x22);
    FUN_0800dc48();
  }
  return;
}



/* ==== 0800dce8 vec3_0800dce8 ==== */

void vec3_0800dce8(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080074a0(3);
  cVar2 = FUN_080074a0(0x23);
  if (cVar1 != '\0') {
    FUN_08006ffc(3);
    FUN_0800dc18();
  }
  if (cVar2 != '\0') {
    FUN_08006ffc(0x23);
    FUN_0800dc58();
  }
  return;
}



/* ==== 0800dd20 vec4_0800dd20 ==== */

void vec4_0800dd20(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080074a0(4);
  cVar2 = FUN_080074a0(0x24);
  if (cVar1 != '\0') {
    FUN_08006ffc(4);
    FUN_0800dc28();
  }
  if (cVar2 != '\0') {
    FUN_08006ffc(0x24);
    FUN_0800dc68();
  }
  return;
}



/* ==== 0800dd58 FUN_0800dd58 ==== */

void FUN_0800dd58(void)

{
  FUN_08007eac(0,3);
  return;
}



/* ==== 0800dd66 FUN_0800dd66 ==== */

void FUN_0800dd66(void)

{
  FUN_08006d16(1);
  return;
}



/* ==== 0800dd70 FUN_0800dd70 ==== */

void FUN_0800dd70(void)

{
  FUN_08006d16(0);
  return;
}



/* ==== 0800dd7a FUN_0800dd7a ==== */

uint FUN_0800dd7a(uint param_1)

{
  return (~((param_1 & 0xf) + ((param_1 & 0xff) >> 4) + ((param_1 & 0xfff) >> 8)) + 1 & 0xff) * 0x1000 + (param_1 & 0xfff) & 0xffff;
}



/* ==== 0800ddb0 FUN_0800ddb0 ==== */

void FUN_0800ddb0(void)

{
  int iVar1;
  
  iVar1 = FUN_0800f024(&DAT_200008b4,"thread_entry1",&LAB_0800fb68_1,1,&DAT_2000092c,0x400,6,10);
  if (iVar1 == 0) {
    FUN_0800f0dc(&DAT_200008b4);
  }
  iVar1 = FUN_0800f024(&DAT_20000d2c,"thread_entry2",&LAB_0800fb80_1,2,&DAT_20000da4,0x400,5,10);
  if (iVar1 == 0) {
    FUN_0800f0dc(&DAT_20000d2c);
  }
  iVar1 = FUN_0800f024(&DAT_200011a4,"thread_entry3",&LAB_0800fbe4_1,3,&DAT_2000121c,0x100,5,10);
  if (iVar1 == 0) {
    FUN_0800f0dc(&DAT_200011a4);
  }
  iVar1 = FUN_0800f024(&DAT_2000131c,"thread_entry4",&LAB_0800fbfa_1,3,&DAT_20001394,0x400,5,10);
  if (iVar1 == 0) {
    FUN_0800f0dc(&DAT_2000131c);
  }
  DAT_20002b60 = 0;
  FUN_0800efe8(0x800df21);
  FUN_0800e1dc();
  FUN_0800807c(2,9);
  FUN_080042ec();
  FUN_08004134();
  FUN_0800f470();
  FUN_0800b17c();
  FUN_0800979c();
  FUN_0800dd58();
  FUN_08004990();
  FUN_0800807c(2,8);
  do {
    FUN_0800eea2(0xfa);
    FUN_08004528();
    FUN_0800b8c8();
  } while( true );
}



/* ==== 0800df20 FUN_0800df20 ==== */

void FUN_0800df20(void)

{
  if (DAT_20000200 == '\0') {
    FUN_0800bfd8();
    DAT_20000200 = '\x01';
  }
  if (DAT_20002b61 == '\x01') {
    FUN_080033c4(0,&DAT_2000221c);
    FUN_0800e0b8();
    DataSynchronizationBarrier(0xf);
    DAT_e000ed0c = 0x5fa0004;
    DataSynchronizationBarrier(0xf);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (DAT_20000540 == '\x01') {
    FUN_0800e2d0();
    DAT_20000540 = '\0';
  }
  if (DAT_20001862 != '\0') {
    FUN_08009840();
    DAT_20001862 = '\0';
  }
  FUN_08009508();
  return;
}



/* ==== 0800dfd4 FUN_0800dfd4 ==== */

void FUN_0800dfd4(void)

{
  FUN_0800ea28();
  FUN_0800ddb0();
  return;
}



/* ==== 0800dfe4 FUN_0800dfe4 ==== */

bool FUN_0800dfe4(int param_1)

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



/* ==== 0800e02c FUN_0800e02c ==== */

void FUN_0800e02c(undefined4 param_1)

{
  FUN_080033c4(0x20220430,&DAT_2000221c);
  FUN_0800cc0c();
  FUN_0800c684();
  FUN_0800c064(param_1);
  return;
}



/* ==== 0800e050 FUN_0800e050 ==== */

undefined4 FUN_0800e050(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800dfe4(0);
  if (iVar1 == 0) {
    iVar1 = FUN_0800dfe4(1);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      func_0x0800e080(1);
      uVar2 = 2;
    }
  }
  else {
    func_0x0800e080(0);
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 0800e0b8 FUN_0800e0b8 ==== */

undefined4 FUN_0800e0b8(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_08006a62(0x850023c,&DAT_20001890,0x14);
  iVar1 = FUN_0800dfe4(1);
  if (iVar1 == 0) {
    FUN_0800e150(1);
    iVar1 = FUN_0800dfe4(1);
    if (iVar1 == 0) {
      iVar1 = FUN_0800dfe4(0);
      if (iVar1 == 0) {
        FUN_0800e150(0);
        iVar1 = FUN_0800dfe4(0);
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
      FUN_0800e150(0);
      iVar1 = FUN_0800dfe4(0);
      if (iVar1 == 0) {
        uVar2 = 2;
      }
      else {
        uVar2 = 3;
      }
    }
  }
  else {
    FUN_0800e150(0);
    iVar1 = FUN_0800dfe4(0);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      FUN_0800e150(1);
      iVar1 = FUN_0800dfe4(1);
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



/* ==== 0800e150 FUN_0800e150 ==== */

longlong FUN_0800e150(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  uint local_20;
  
  DAT_200005b4 = FUN_0801164e(*(undefined4 *)(&DAT_200005b8 + param_1 * 4));
  DAT_200005b4 = FUN_0801164e(*(int *)(&DAT_200005b8 + param_1 * 4) + 0x200);
  FUN_0800340e(0,0,&DAT_20002220);
  local_20 = param_2;
  for (uVar2 = 0; uVar2 < 0x80; uVar2 = uVar2 + 1 & 0xffff) {
    lVar3 = FUN_080033d4(&DAT_20002220);
    uVar1 = FUN_080033a2(&DAT_20002020 + uVar2 * 4);
    local_20 = (uint)(lVar3 + (ulonglong)uVar1);
    FUN_0800340e(local_20,(int)(lVar3 + (ulonglong)uVar1 >> 0x20),&DAT_20002220);
  }
  DAT_200005b4 = FUN_0801169c(*(undefined4 *)(&DAT_200005b8 + param_1 * 4),0x20c,&DAT_20002020);
  return (ulonglong)local_20 << 0x20;
}



/* ==== 0800e1dc FUN_0800e1dc ==== */

void FUN_0800e1dc(void)

{
  FUN_08007eac(2,6,4);
  FUN_08007eac(2,8,4);
  FUN_08007eac(2,9,4);
  FUN_08007eac(2,7,0);
  FUN_08007eac(2,5,0);
  FUN_08007eac(2,10,0);
  return;
}



/* ==== 0800e21c FUN_0800e21c ==== */

void FUN_0800e21c(void)

{
  FUN_08007e80(2,6);
  FUN_08007e80(2,8);
  FUN_08007e80(2,9);
  FUN_08006c84(1);
  FUN_08006cec(1);
  FUN_08006cae(1);
  DAT_200006c4 = 0;
  if (DAT_2000184a == '\0') {
    DAT_20001859 = 0;
    DAT_2000185a = 0;
    FUN_0800813c(1);
    FUN_0800828c();
    FUN_080081e8(3);
    DAT_20000541 = 0;
    DAT_20000542 = 0;
    DAT_20000543 = 0;
    DAT_20000544 = 1;
    DAT_20000545 = 1;
    DAT_20000546 = 1;
    DAT_20000547 = 1;
    FUN_08008234(&DAT_20000541);
  }
  DAT_2000185d = 0;
  FUN_080033c4(0x54600,&DAT_20001855);
  return;
}



/* ==== 0800e2b0 FUN_0800e2b0 ==== */

void FUN_0800e2b0(void)

{
  FUN_0800807c(2,6);
  FUN_08006c84(0);
  FUN_08006cec(0);
  FUN_080081bc();
  FUN_080082e8();
  return;
}



/* ==== 0800e2d0 FUN_0800e2d0 ==== */

void FUN_0800e2d0(undefined4 param_1,uint param_2,uint param_3,undefined4 param_4)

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
    iVar1 = FUN_0800bdbc();
    if (iVar1 == 0) {
      uVar2 = DAT_e000e010;
      DAT_e000e010 = uVar2 | 3;
      return;
    }
  }
  else {
    iVar1 = FUN_0800bd48();
    if (iVar1 == 0) {
      uVar2 = DAT_e000e010;
      DAT_e000e010 = uVar2 | 3;
      return;
    }
  }
  switchD_08004bda::caseD_17();
  FUN_080041b8();
  FUN_0800d934();
  FUN_08009a4c();
  FUN_0800f5b4();
  FUN_0800e21c();
  FUN_0800dd66();
  sVar4 = 0;
  while( true ) {
    local_18 = (uint)DAT_200007f0;
    uVar2 = DAT_e000ed10;
    DAT_e000ed10 = uVar2 | 4;
    WaitForInterrupt();
    FUN_08009508();
    sVar3 = CONCAT11(DAT_2000185a,DAT_20001859);
    if (DAT_2000184a == '\0') {
      FUN_080080d8(&local_20);
      sVar3 = CONCAT11(DAT_2000185a,DAT_20001859);
      if (0x32 < ((((int)(uint)local_20._1_1_ >> 4) * 10 + (local_20._1_1_ & 0xf)) * 0x3c + ((int)(local_20 & 0xff) >> 4) * 10 + (local_20 & 0xf) &
                 0xffff)) {
        FUN_08008234(&DAT_20000541);
        sVar3 = ((ushort)(((uint)DAT_2000185a << 0x18) >> 0x10) | (ushort)DAT_20001859) + 1;
        if (0x474 < (int)((int)((uint)DAT_2000185a << 0x18) >> 0x10 | (uint)DAT_20001859)) {
          sVar4 = ((ushort)(((uint)DAT_2000185c << 0x18) >> 0x10) | (ushort)DAT_2000185b) + 1;
          goto code_r0x0800e588;
        }
      }
    }
    else if ((DAT_20001875 < 6) &&
            (sVar3 = ((ushort)(((uint)DAT_2000185a << 0x18) >> 0x10) | (ushort)DAT_20001859) + 1,
            0x474 < (int)((int)((uint)DAT_2000185a << 0x18) >> 0x10 | (uint)DAT_20001859))) {
      sVar4 = ((ushort)(((uint)DAT_2000185c << 0x18) >> 0x10) | (ushort)DAT_2000185b) + 1;
      goto code_r0x0800e588;
    }
    DAT_2000185a = (byte)((ushort)sVar3 >> 8);
    DAT_20001859 = (byte)sVar3;
    sVar3 = 2000;
    do {
      bVar5 = sVar3 != 0;
      sVar3 = sVar3 + -1;
    } while (bVar5);
    uVar2 = FUN_08007e94(0,3);
    if (((((~(uVar2 >> 3) & 1) != 0) || (uVar2 = FUN_08007e94(2,5), (uVar2 & 0x20) != 0)) || (uVar2 = FUN_08007e94(2,10), (~(uVar2 >> 10) & 1) != 0))
       || (5 < DAT_200006c4)) break;
    sVar3 = sVar4 + 1;
    FUN_0800344e(sVar4,1);
    sVar4 = sVar3;
    if (extraout_r1 == 0) {
      FUN_0800807c(2,9);
      local_1c = 2000;
      do {
        uVar2 = local_1c - 1 & 0xffff;
        bVar5 = local_1c != 0;
        local_1c = uVar2;
      } while (bVar5);
      FUN_08007e80(2,9);
    }
  }
  uVar2 = FUN_08007e94(2,5);
  if ((uVar2 & 0x20) != 0) {
    DAT_20001846 = 0x14;
    DAT_2000185d = DAT_2000185d | 1;
  }
  uVar2 = FUN_08007e94(2,10);
  if ((~(uVar2 >> 10) & 1) != 0) {
    DAT_2000185d = DAT_2000185d | 2;
  }
  uVar2 = FUN_08007e94(0,3);
  if ((~(uVar2 >> 3) & 1) != 0) {
    DAT_2000185d = DAT_2000185d | 8;
  }
  uVar2 = FUN_08007e94(7,2);
  if ((uVar2 & 4) != 0) {
    DAT_2000185d = DAT_2000185d | 4;
  }
  if (5 < DAT_200006c4) {
    DAT_2000185d = DAT_2000185d | 0x80;
  }
  sVar3 = 0;
  sVar4 = 0;
code_r0x0800e588:
  DAT_2000185a = (byte)((ushort)sVar3 >> 8);
  DAT_20001859 = (byte)sVar3;
  DAT_2000185c = (byte)((ushort)sVar4 >> 8);
  DAT_2000185b = (byte)sVar4;
  FUN_080042f4();
  FUN_08009a74();
  if (DAT_200005e0 != '\0') {
    FUN_08011470();
  }
  FUN_080041c0();
  FUN_0800d982();
  FUN_0800f5bc();
  FUN_0800bf1c();
  FUN_0800dd70();
  FUN_08004a28();
  FUN_0800e2b0();
  uVar2 = DAT_e000e010;
  DAT_e000e010 = uVar2 | 3;
  return;
}



/* ==== 0800e5ec FUN_0800e5ec ==== */

void FUN_0800e5ec(void)

{
  short sVar1;
  ushort extraout_r1;
  uint uVar2;
  uint extraout_r1_00;
  int extraout_r1_01;
  uint extraout_r1_02;
  
  if (CONCAT11(DAT_2000185f,DAT_2000185e) == 0) {
    if ((DAT_2000188c == '\x04') || (DAT_2000188c == '\x04')) {
      FUN_08007e80(2,8);
    }
    else if (DAT_20001838 == '\0') {
      if ((DAT_20000548 & 0xf) < 0xf) {
        FUN_08007e80(2,8);
      }
      else {
        FUN_0800807c(2,8);
      }
    }
    else if ((int)((int)((uint)DAT_20001833 << 0x18) >> 0x10 | (uint)DAT_20001832) < 1) {
      FUN_0800343a(DAT_20000548,0x14);
      if (extraout_r1_00 < 9) {
        FUN_08007e80(2,8);
      }
      else {
        FUN_0800807c(2,8);
      }
    }
    else if ((DAT_20000548 & 0xf) == 0) {
      FUN_08007e80(2,8);
    }
    else {
      FUN_0800807c(2,8);
    }
  }
  else {
    FUN_08008090(2,8);
    uVar2 = CONCAT11(DAT_2000185f,DAT_2000185e) - 1 & 0xffff;
    DAT_2000185e = (undefined1)uVar2;
    DAT_2000185f = (undefined1)(uVar2 >> 8);
  }
  sVar1 = FUN_08010a48();
  DAT_20001860 = (undefined1)sVar1;
  DAT_20001861 = (undefined1)((ushort)sVar1 >> 8);
  if (CONCAT11(DAT_2000185f,DAT_2000185e) == 0) {
    if ((DAT_2000188c == '\x04') || (DAT_2000188c == '\x04')) {
      FUN_08007e80(2,9);
    }
    else if (sVar1 == 0) {
      if (DAT_20001839 == '\x01') {
        FUN_0800807c(2,9);
      }
      else {
        FUN_08007e80(2,9);
      }
    }
    else {
      FUN_0800343a(DAT_20000548,0x28);
      FUN_0800344e(CONCAT11(DAT_20001861,DAT_20001860),10);
      if ((int)extraout_r1_02 < 10) {
        if (CONCAT11(DAT_20001861,DAT_20001860) < 10) {
          FUN_08007e80(2,9);
        }
        else {
          FUN_0800807c(2,9);
        }
      }
      else if ((int)extraout_r1_02 < (int)((uint)extraout_r1 * 2 + 10)) {
        if ((extraout_r1_02 & 1) == 0) {
          FUN_08007e80(2,9);
        }
        else {
          FUN_0800807c(2,9);
        }
      }
      else {
        FUN_08007e80(2,9);
      }
    }
  }
  else {
    FUN_0800343a(DAT_20000548,6);
    if (extraout_r1_01 == 0) {
      FUN_08007e80(2,9);
    }
  }
  DAT_20000548 = DAT_20000548 + 1;
  return;
}



/* ==== 0800e7c0 FUN_0800e7c0 ==== */

bool FUN_0800e7c0(int param_1)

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



/* ==== 0800e808 FUN_0800e808 ==== */

void FUN_0800e808(void)

{
  FUN_080033c4(0x20220430,&DAT_2000233c);
  FUN_080033c4(0x1441c,&DAT_2000223c);
  return;
}



/* ==== 0800e82c FUN_0800e82c ==== */

undefined4 FUN_0800e82c(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800e7c0(0);
  if (iVar1 == 0) {
    iVar1 = FUN_0800e7c0(1);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      func_0x0800e908(1);
      uVar2 = 2;
    }
  }
  else {
    func_0x0800e908(0);
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 0800e85c FUN_0800e85c ==== */

undefined4 FUN_0800e85c(void)

{
  int iVar1;
  undefined4 uVar2;
  
  if (CONCAT11(DAT_20002105,DAT_20002104) == 0) {
    FUN_08006a80(&DAT_0850020a,0,2);
    FUN_08008308();
  }
  iVar1 = FUN_0800e7c0(1);
  if (iVar1 == 0) {
    FUN_0800e940(1);
    iVar1 = FUN_0800e7c0(1);
    if (iVar1 == 0) {
      iVar1 = FUN_0800e7c0(0);
      if (iVar1 == 0) {
        FUN_0800e940(0);
        iVar1 = FUN_0800e7c0(0);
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
      FUN_0800e940(0);
      iVar1 = FUN_0800e7c0(0);
      if (iVar1 == 0) {
        uVar2 = 2;
      }
      else {
        uVar2 = 3;
      }
    }
  }
  else {
    FUN_0800e940(0);
    iVar1 = FUN_0800e7c0(0);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      FUN_0800e940(1);
      iVar1 = FUN_0800e7c0(1);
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



/* ==== 0800e940 FUN_0800e940 ==== */

longlong FUN_0800e940(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  uint local_20;
  
  DAT_200005c0 = FUN_0801164e(*(undefined4 *)(&DAT_200005c4 + param_1 * 4));
  DAT_200005c0 = FUN_0801164e(*(int *)(&DAT_200005c4 + param_1 * 4) + 0x200);
  FUN_0800340e(0,0,&DAT_20002340);
  local_20 = param_2;
  for (uVar2 = 0; uVar2 < 0x45; uVar2 = uVar2 + 1 & 0xffff) {
    lVar3 = FUN_080033d4(&DAT_20002340);
    uVar1 = FUN_080033a2(&DAT_2000222c + uVar2 * 4);
    local_20 = (uint)(lVar3 + (ulonglong)uVar1);
    FUN_0800340e(local_20,(int)(lVar3 + (ulonglong)uVar1 >> 0x20),&DAT_20002340);
  }
  DAT_200005c0 = FUN_0801169c(*(undefined4 *)(&DAT_200005c4 + param_1 * 4),0x120,&DAT_2000222c);
  return (ulonglong)local_20 << 0x20;
}



/* ==== 0800e9cc FUN_0800e9cc ==== */

undefined8 FUN_0800e9cc(void)

{
  undefined *puVar1;
  undefined4 uVar2;
  
  puVar1 = &DAT_20002f68;
  uVar2 = 0x800;
  FUN_0800f024(&DAT_20003768,&DAT_0800ea04,0x800dfd5,0,&DAT_20002f68,0x800,2,0x14);
  FUN_0800f0dc(&DAT_20003768);
  return CONCAT44(uVar2,puVar1);
}



/* ==== 0800ea0c FUN_0800ea0c ==== */

void FUN_0800ea0c(void)

{
  undefined4 *puVar1;
  
  for (puVar1 = &DAT_08011e80; puVar1 < &DAT_08011e84; puVar1 = puVar1 + 1) {
    (*(code *)*puVar1)();
  }
  return;
}



/* ==== 0800ea28 FUN_0800ea28 ==== */

void FUN_0800ea28(void)

{
  undefined4 *puVar1;
  
  for (puVar1 = &DAT_08011e84; puVar1 < &DAT_08011e88; puVar1 = puVar1 + 1) {
    (*(code *)*puVar1)();
  }
  return;
}



/* ==== 0800eaa0 FUN_0800eaa0 ==== */

void FUN_0800eaa0(void)

{
  FUN_08008680();
  FUN_0800343a(DAT_20000858,1000);
  FUN_08009514();
  FUN_0800ea0c();
  return;
}



/* ==== 0800eac4 FUN_0800eac4 ==== */

void FUN_0800eac4(void)

{
  FUN_0800dbd4(0);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800ead0 FUN_0800ead0 ==== */

void FUN_0800ead0(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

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



/* ==== 0800eb10 FUN_0800eb10 ==== */

void FUN_0800eb10(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  DAT_2000086c = DAT_2000086c + '\x01';
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800eb30 FUN_0800eb30 ==== */

void FUN_0800eb30(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  DAT_2000086c = DAT_2000086c + -1;
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800eb50 FUN_0800eb50 ==== */

void FUN_0800eb50(int param_1)

{
  *(int *)(param_1 + 4) = param_1;
  *(int *)param_1 = param_1;
  return;
}



/* ==== 0800eb56 FUN_0800eb56 ==== */

void FUN_0800eb56(int param_1)

{
  *(int *)(param_1 + 4) = param_1;
  *(int *)param_1 = param_1;
  return;
}



/* ==== 0800eb5c FUN_0800eb5c ==== */

void FUN_0800eb5c(int *param_1,int *param_2)

{
  *(int **)(*param_1 + 4) = param_2;
  *param_2 = *param_1;
  *param_1 = (int)param_2;
  param_2[1] = (int)param_1;
  return;
}



/* ==== 0800eb6a FUN_0800eb6a ==== */

void FUN_0800eb6a(int *param_1,int *param_2)

{
  *(int **)(*param_1 + 4) = param_2;
  *param_2 = *param_1;
  *param_1 = (int)param_2;
  param_2[1] = (int)param_1;
  return;
}



/* ==== 0800eb78 FUN_0800eb78 ==== */

bool FUN_0800eb78(int *param_1)

{
  return (int *)*param_1 == param_1;
}



/* ==== 0800eb88 FUN_0800eb88 ==== */

void FUN_0800eb88(int *param_1)

{
  *(int *)(*param_1 + 4) = param_1[1];
  *(int *)param_1[1] = *param_1;
  param_1[1] = (int)param_1;
  *param_1 = (int)param_1;
  return;
}



/* ==== 0800eb9a FUN_0800eb9a ==== */

void FUN_0800eb9a(undefined4 *param_1,undefined1 param_2,uint param_3)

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



/* ==== 0800ebe6 FUN_0800ebe6 ==== */

void FUN_0800ebe6(int param_1)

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



/* ==== 0800ec14 FUN_0800ec14 ==== */

undefined1 * FUN_0800ec14(uint param_1)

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



/* ==== 0800ec38 FUN_0800ec38 ==== */

void FUN_0800ec38(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int *piVar4;
  
  iVar1 = FUN_0800ec14(param_2);
  *(byte *)(param_1 + 8) = (byte)param_2 | 0x80;
  FUN_0800edce(param_1,param_3,8);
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



/* ==== 0800ec7a FUN_0800ec7a ==== */

bool FUN_0800ec7a(int param_1)

{
  return (*(byte *)(param_1 + 8) & 0x80) != 0;
}



/* ==== 0800ec90 FUN_0800ec90 ==== */

void FUN_0800ec90(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = FUN_08003208();
  if (DAT_20000890 == 0) {
    iVar2 = FUN_080095dc(DAT_2000089c);
    iVar3 = *(int *)(&DAT_20003968 + (iVar2 + -1) * 8);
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



/* ==== 0800ed20 FUN_0800ed20 ==== */

void FUN_0800ed20(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  
  uVar1 = FUN_08003208();
  *(byte *)(param_1 + 0x34) = *(byte *)(param_1 + 0x34) & 0xf0 | 1;
  iVar3 = (uint)*(byte *)(param_1 + 0x35) * 8;
  puVar2 = (undefined4 *)(param_1 + 0x14);
  **(undefined4 **)(&DAT_2000396c + iVar3) = puVar2;
  *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(&DAT_2000396c + iVar3);
  *(undefined4 **)(&DAT_2000396c + iVar3) = puVar2;
  *puVar2 = &DAT_20003968 + iVar3;
  DAT_2000089c = *(uint *)(param_1 + 0x38) | DAT_2000089c;
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800ed74 FUN_0800ed74 ==== */

void FUN_0800ed74(int param_1)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = FUN_08003208();
  piVar2 = (int *)(param_1 + 0x14);
  *(undefined4 *)(*piVar2 + 4) = *(undefined4 *)(param_1 + 0x18);
  **(int **)(param_1 + 0x18) = *piVar2;
  *(int **)(param_1 + 0x18) = piVar2;
  *piVar2 = (int)piVar2;
  if (*(undefined4 **)(&DAT_20003968 + (uint)*(byte *)(param_1 + 0x35) * 8) == (undefined4 *)(&DAT_20003968 + (uint)*(byte *)(param_1 + 0x35) * 8)) {
    DAT_2000089c = DAT_2000089c & ~*(uint *)(param_1 + 0x38);
  }
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800edcc FUN_0800edcc ==== */

void FUN_0800edcc(void)

{
  return;
}



/* ==== 0800edce FUN_0800edce ==== */

char * FUN_0800edce(char *param_1,char *param_2,int param_3)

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



/* ==== 0800ee08 FUN_0800ee08 ==== */

void FUN_0800ee08(void)

{
  int iVar1;
  
  DAT_20000890 = 0;
  for (iVar1 = 0; iVar1 < 8; iVar1 = iVar1 + 1) {
    FUN_0800eb50(&DAT_20003968 + iVar1 * 8);
  }
  DAT_20000898 = 7;
  DAT_20000894 = 0;
  DAT_2000089c = 0;
  FUN_0800eb50(&DAT_200008a0);
  return;
}



/* ==== 0800ee54 FUN_0800ee54 ==== */

void FUN_0800ee54(void)

{
  int iVar1;
  
  iVar1 = FUN_080095dc(DAT_2000089c);
  DAT_20000894 = *(int *)(&DAT_20003968 + (iVar1 + -1) * 8) + -0x14;
  FUN_08003286(*(int *)(&DAT_20003968 + (iVar1 + -1) * 8) + 8);
  return;
}



/* ==== 0800ee84 FUN_0800ee84 ==== */

void FUN_0800ee84(void)

{
  bool bVar1;
  
  bVar1 = false;
  while (!bVar1) {
    FUN_0800eb56(&DAT_200008a8);
    bVar1 = true;
  }
  return;
}



/* ==== 0800eea0 FUN_0800eea0 ==== */

void FUN_0800eea0(void)

{
  return;
}



/* ==== 0800eea2 FUN_0800eea2 ==== */

void FUN_0800eea2(undefined4 param_1)

{
  FUN_0800f098(param_1);
  return;
}



/* ==== 0800efac FUN_0800efac ==== */

undefined8 FUN_0800efac(void)

{
  undefined *puVar1;
  undefined4 uVar2;
  
  puVar1 = &DAT_20003858;
  uVar2 = 0x100;
  FUN_0800f024(&DAT_200037e0,"tidle",&DAT_0800ef09,0,&DAT_20003858,0x100,7,0x20);
  FUN_0800f0dc(&DAT_200037e0);
  return CONCAT44(uVar2,puVar1);
}



/* ==== 0800efe8 FUN_0800efe8 ==== */

undefined4 FUN_0800efe8(undefined4 param_1)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  uVar3 = 0xfffffffd;
  uVar1 = FUN_08003208();
  uVar2 = 0;
  do {
    if (3 < uVar2) {
code_r0x0800f014:
      FUN_08003210(uVar1);
      return uVar3;
    }
    if ((&DAT_20003958)[uVar2] == 0) {
      (&DAT_20003958)[uVar2] = param_1;
      uVar3 = 0;
      goto code_r0x0800f014;
    }
    uVar2 = uVar2 + 1;
  } while( true );
}



/* ==== 0800f024 FUN_0800f024 ==== */

void FUN_0800f024(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6,undefined4 param_7
                 ,undefined4 param_8)

{
  FUN_0800ec38(param_1,0,param_2);
  FUN_0800964c(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8);
  return;
}



/* ==== 0800f050 FUN_0800f050 ==== */

undefined4 FUN_0800f050(int param_1)

{
  undefined4 uVar1;
  
  if ((*(byte *)(param_1 + 0x34) & 0xf) == 2) {
    uVar1 = FUN_08003208();
    FUN_0800eb88(param_1 + 0x14);
    FUN_0800f41c(param_1 + 0x44);
    FUN_08003210(uVar1);
    FUN_0800ed20(param_1);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}



/* ==== 0800f08c FUN_0800f08c ==== */

undefined4 FUN_0800f08c(void)

{
  return DAT_20000894;
}



/* ==== 0800f098 FUN_0800f098 ==== */

undefined4 FUN_0800f098(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uStack_10;
  
  uStack_10 = param_1;
  uVar2 = FUN_08003208();
  iVar1 = DAT_20000894;
  FUN_0800f10c(DAT_20000894);
  FUN_0800f290(iVar1 + 0x44,0,&uStack_10);
  FUN_0800f314(iVar1 + 0x44);
  FUN_08003210(uVar2);
  FUN_0800ec90();
  if (*(int *)(iVar1 + 0x30) == -2) {
    *(undefined4 *)(iVar1 + 0x30) = 0;
  }
  return 0;
}



/* ==== 0800f0dc FUN_0800f0dc ==== */

undefined4 FUN_0800f0dc(int param_1)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 0x35) = *(undefined1 *)(param_1 + 0x36);
  *(int *)(param_1 + 0x38) = 1 << *(sbyte *)(param_1 + 0x35);
  *(undefined1 *)(param_1 + 0x34) = 2;
  FUN_0800f050(param_1);
  iVar1 = FUN_0800f08c();
  if (iVar1 != 0) {
    FUN_0800ec90();
  }
  return 0;
}



/* ==== 0800f10c FUN_0800f10c ==== */

undefined4 FUN_0800f10c(int param_1)

{
  undefined4 uVar1;
  
  if ((*(byte *)(param_1 + 0x34) & 0xf) == 1) {
    uVar1 = FUN_08003208();
    *(byte *)(param_1 + 0x34) = *(byte *)(param_1 + 0x34) & 0xf0 | 2;
    FUN_0800ed74(param_1);
    FUN_0800f41c(param_1 + 0x44);
    FUN_08003210(uVar1);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}



/* ==== 0800f150 FUN_0800f150 ==== */

void FUN_0800f150(int param_1)

{
  *(undefined4 *)(param_1 + 0x30) = 0xfffffffe;
  FUN_0800eb88(param_1 + 0x14);
  FUN_0800ed20(param_1);
  FUN_0800ec90();
  return;
}



/* ==== 0800f170 FUN_0800f170 ==== */

undefined4 FUN_0800f170(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  
  uVar2 = FUN_08003208();
  iVar1 = DAT_20000894;
  if (((*(byte *)(DAT_20000894 + 0x34) & 0xf) == 1) && (*(int *)(DAT_20000894 + 0x14) != *(int *)(DAT_20000894 + 0x18))) {
    FUN_0800eb88(DAT_20000894 + 0x14);
    iVar4 = (uint)*(byte *)(iVar1 + 0x35) * 8;
    puVar3 = (undefined4 *)(iVar1 + 0x14);
    **(undefined4 **)(&DAT_2000396c + iVar4) = puVar3;
    *(undefined4 *)(iVar1 + 0x18) = *(undefined4 *)(&DAT_2000396c + iVar4);
    *(undefined4 **)(&DAT_2000396c + iVar4) = puVar3;
    *puVar3 = &DAT_20003968 + iVar4;
    FUN_08003210(uVar2);
    FUN_0800ec90();
  }
  else {
    FUN_08003210(uVar2);
  }
  return 0;
}



/* ==== 0800f1d4 FUN_0800f1d4 ==== */

undefined4 FUN_0800f1d4(void)

{
  return DAT_20000868;
}



/* ==== 0800f1e0 FUN_0800f1e0 ==== */

void FUN_0800f1e0(void)

{
  int iVar1;
  
  DAT_20000868 = DAT_20000868 + 1;
  iVar1 = FUN_0800f08c();
  *(int *)(iVar1 + 0x40) = *(int *)(iVar1 + 0x40) + -1;
  if (*(int *)(iVar1 + 0x40) == 0) {
    *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar1 + 0x3c);
    FUN_0800f170();
  }
  FUN_0800f210();
  return;
}



/* ==== 0800f210 FUN_0800f210 ==== */

void FUN_0800f210(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar2 = FUN_0800f1d4();
  uVar3 = FUN_08003208();
  while ((iVar4 = FUN_0800eb78(&DAT_200008a8), iVar1 = DAT_200008a8, iVar4 == 0 &&
         (iVar4 = DAT_200008a8 + -0x14, (uint)(iVar2 - *(int *)(DAT_200008a8 + 0x14)) < 0x7fffffff))) {
    FUN_08009710(iVar4);
    (**(code **)(iVar1 + 8))(*(undefined4 *)(iVar1 + 0xc));
    iVar2 = FUN_0800f1d4();
    if (((*(byte *)(iVar1 + -0xb) & 2) == 0) || ((*(byte *)(iVar1 + -0xb) & 1) == 0)) {
      *(byte *)(iVar1 + -0xb) = *(byte *)(iVar1 + -0xb) & 0xfe;
    }
    else {
      *(byte *)(iVar1 + -0xb) = *(byte *)(iVar1 + -0xb) & 0xfe;
      FUN_0800f314(iVar4);
    }
  }
  FUN_08003210(uVar3);
  return;
}



/* ==== 0800f290 FUN_0800f290 ==== */

undefined4 FUN_0800f290(int param_1,int param_2,undefined4 *param_3)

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



/* ==== 0800f2cc FUN_0800f2cc ==== */

undefined4 FUN_0800f2cc(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  FUN_08009710(param_1);
  FUN_08003210(uVar1);
  FUN_0800ebe6(param_1);
  return 0;
}



/* ==== 0800f2ec FUN_0800f2ec ==== */

void FUN_0800f2ec(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6)

{
  FUN_0800ec38(param_1,9,param_2,param_4,param_4);
  FUN_080096d4(param_1,param_3,param_4,param_5,param_6);
  return;
}



/* ==== 0800f314 FUN_0800f314 ==== */

/* WARNING: Removing unreachable block (ram,0x0800f39a) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

longlong FUN_0800f314(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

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
  FUN_08009710(param_1);
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
  FUN_08003210(local_20[1]);
  iVar2 = FUN_0800f1d4();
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
  FUN_0800eb6a(local_20[0],param_1 + 0x14);
  uVar4 = 2;
  for (; (uVar4 < 2 && ((uVar3 & 3) == 0)); uVar3 = uVar3 >> 2) {
    FUN_0800eb6a(local_20[1 - uVar4],(1 - uVar4) * 8 + param_1 + 0x14);
    uVar4 = uVar4 + 1;
  }
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) | 1;
  FUN_08003210(local_20[1]);
  return ZEXT48(local_20[0]) << 0x20;
}



/* ==== 0800f41c FUN_0800f41c ==== */

int FUN_0800f41c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((*(byte *)(param_1 + 9) & 1) == 0) {
    iVar1 = (*(byte *)(param_1 + 9) & 1) - 1;
  }
  else {
    uVar2 = FUN_08003208();
    FUN_08009710(param_1);
    FUN_08003210(uVar2);
    *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
    iVar1 = 0;
  }
  return iVar1;
}



/* ==== 0800f44c FUN_0800f44c ==== */

void FUN_0800f44c(void)

{
  return;
}



/* ==== 0800f450 FUN_0800f450 ==== */

void FUN_0800f450(void)

{
  DAT_200006d4 = DAT_200006d4 + 1;
  return;
}



/* ==== 0800f460 FUN_0800f460 ==== */

void FUN_0800f460(void)

{
  DAT_200006d8 = DAT_200006d8 + 1;
  return;
}



/* ==== 0800f470 FUN_0800f470 ==== */

void FUN_0800f470(void)

{
  FUN_080043f0();
  FUN_08004408(0xf0,0x20);
  return;
}



/* ==== 0800f480 vec23_0800f480 ==== */

void vec23_0800f480(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_080074e4(0x17);
  cVar2 = FUN_080074e4(0x37);
  if (cVar1 != '\0') {
    if ((DAT_40044f5e & 0x10) != 0) {
      DAT_40044f5e = DAT_40044f5e & 0xef;
      FUN_08007084(0x17);
      FUN_0800f44c();
    }
    if ((DAT_40044f5e & 8) != 0) {
      DAT_40044f5e = DAT_40044f5e & 0xf7;
      FUN_08007084(0x17);
      FUN_0800f450();
    }
  }
  if (cVar2 != '\0') {
    FUN_08007084(0x37);
    FUN_0800f460();
  }
  return;
}



/* ==== 0800f4f8 FUN_0800f4f8 ==== */

void FUN_0800f4f8(void)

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



/* ==== 0800f5b4 FUN_0800f5b4 ==== */

void FUN_0800f5b4(void)

{
  FUN_080043c8();
  return;
}



/* ==== 0800f5bc FUN_0800f5bc ==== */

void FUN_0800f5bc(void)

{
  FUN_080043f0();
  FUN_08004408(0xf0,0x20);
  return;
}



/* ==== 0800f5cc FUN_0800f5cc ==== */

void FUN_0800f5cc(void)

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



/* ==== 0800f6b8 FUN_0800f6b8 ==== */

undefined4 FUN_0800f6b8(void)

{
  return 0;
}



/* ==== 0800f6bc FUN_0800f6bc ==== */

undefined4 FUN_0800f6bc(void)

{
  return 0;
}



/* ==== 0800f6c8 FUN_0800f6c8 ==== */

undefined4 FUN_0800f6c8(void)

{
  FUN_08003208();
  FUN_0800eaa0();
  FUN_0800edcc();
  FUN_0800ee84();
  FUN_0800ee08();
  FUN_0800e9cc();
  FUN_0800eea0();
  FUN_0800efac();
  FUN_0800ee54();
  return 0;
}



/* ==== 0800f6f4 FUN_0800f6f4 ==== */

void FUN_0800f6f4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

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
    iVar4 = FUN_08007e44(sVar2);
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
    iVar4 = FUN_08007e44((uStack_18 >> 0x18) + 2000);
    if ((iVar4 == 0) || (uVar5 != 1)) {
      if (uVar3 < (byte)(&DAT_08011868)[uVar5]) break;
      uVar3 = uVar3 - (byte)(&DAT_08011868)[uVar5];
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



/* ==== 0800f7f8 FUN_0800f7f8 ==== */

void FUN_0800f7f8(uint param_1)

{
  if (param_1 < 0x1441c) {
    param_1 = 0x1441c;
  }
  if (0x15950 < param_1) {
    FUN_0800e02c(0);
    FUN_08009a7c(DAT_20002030,(uint)DAT_20002032 * 0x19,0x28,5000,CONCAT11(DAT_20002117,DAT_20002116),(uint)DAT_2000202e * 0x19);
    FUN_0800a0b4((uint)CONCAT11(DAT_20002091,DAT_20002090) * 10,(uint)CONCAT11(DAT_20002093,DAT_20002092) * 10);
    DAT_2000188a = 1;
    FUN_0800e808();
    param_1 = 0x1441c;
    DAT_2000188b = 1;
  }
  DAT_20000520 = param_1;
  return;
}



/* ==== 0800f8a0 FUN_0800f8a0 ==== */

uint FUN_0800f8a0(uint param_1,uint param_2,undefined4 param_3,undefined4 param_4)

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



/* ==== 0800f928 FUN_0800f928 ==== */

undefined8 FUN_0800f928(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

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



/* ==== 0800f9b4 FUN_0800f9b4 ==== */

void FUN_0800f9b4(void)

{
  return;
}



/* ==== 0800f9b8 FUN_0800f9b8 ==== */

void FUN_0800f9b8(void)

{
  DAT_200007ac = 0;
  return;
}



/* ==== 0800f9c4 FUN_0800f9c4 ==== */

void FUN_0800f9c4(void)

{
  DAT_200007b4 = 0;
  return;
}



/* ==== 0800f9d0 vec14_0800f9d0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec14_0800f9d0(void)

{
  char local_c;
  
  local_c = (char)(_DAT_40041402 & 1);
  _DAT_40041406 = _DAT_40041402 & 1;
  if (local_c == '\x01') {
    FUN_0800f9b4(_DAT_40041402 & 1);
  }
  else if ((DAT_200007ba == 0) && (DAT_200007b2 < 2)) {
    if (DAT_200007b2 == 1) {
      do {
      } while ((_DAT_40041402 & 0x20) == 0);
      if (DAT_200007ac != (undefined1 *)0x0) {
        *DAT_200007ac = DAT_40041512;
        DAT_200007b2 = DAT_200007b2 - 1;
      }
      FUN_0800f9b8();
    }
    if (DAT_200007b4 != (undefined1 *)0x0) {
      if (((_DAT_4004140a & 0x4000) == 0) || ((_DAT_4004140e & 0x4000) == 0)) {
        do {
        } while ((_DAT_40041402 & 0x40) != 0);
      }
      FUN_0800f9c4();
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
  FUN_0800710c(0xe);
  return;
}



/* ==== 0800fb04 FUN_0800fb04 ==== */

void FUN_0800fb04(void)

{
  undefined4 local_8;
  
  local_8 = 0xff;
  FUN_0800d7ec(8,&local_8,1);
  return;
}



/* ==== 0800fb16 FUN_0800fb16 ==== */

void FUN_0800fb16(short param_1)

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



/* ==== 0800fb2c FUN_0800fb2c ==== */

void FUN_0800fb2c(void)

{
  undefined4 local_8;
  
  local_8 = 0xff;
  FUN_0800d7ec(8,&local_8,1);
  return;
}



/* ==== 0800fb40 FUN_0800fb40 ==== */

int FUN_0800fb40(int param_1)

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



/* ==== 0800fc14 vec8_0800fc14 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 vec8_0800fc14(void)

{
  FUN_0800710c(8);
  _DAT_40041006 = _DAT_40041002 & 7;
  (&DAT_20002b62)[DAT_200007f0 & 0x1ff] = DAT_40041112;
  DAT_200007f0 = DAT_200007f0 + 1;
  return DAT_200006e8;
}



/* ==== 0800fc6c vec7_0800fc6c ==== */

void vec7_0800fc6c(void)

{
  FUN_0800710c(7);
  return;
}



/* ==== 0800fc78 vec11_0800fc78 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 vec11_0800fc78(void)

{
  FUN_0800710c(0xb);
  _DAT_40041206 = _DAT_40041202 & 7;
  (&DAT_20002d62)[DAT_200007f2 & 0x1ff] = DAT_40041312;
  DAT_200007f2 = DAT_200007f2 + 1;
  return DAT_20000740;
}



/* ==== 0800fcd0 vec10_0800fcd0 ==== */

/* WARNING: Removing unreachable block (ram,0x0800fcf0) */
/* WARNING: Removing unreachable block (ram,0x0800fcf4) */
/* WARNING: Removing unreachable block (ram,0x0800fd0c) */

void vec10_0800fcd0(void)

{
  char cVar1;
  
  cVar1 = DAT_40006028;
  if (cVar1 != '\0') {
    FUN_0800710c(10);
  }
  return;
}



/* ==== 0800fd24 FUN_0800fd24 ==== */

void FUN_0800fd24(void)

{
  FUN_08008c64();
  FUN_08008a48();
  return;
}



/* ==== 0800fd30 FUN_0800fd30 ==== */

void FUN_0800fd30(void)

{
  FUN_080094e8(0x1c200);
  FUN_080094c4(0x2580);
  return;
}



/* ==== 0800fd44 FUN_0800fd44 ==== */

void FUN_0800fd44(void)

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



/* ==== 0800ff54 FUN_0800ff54 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800ff54(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0;
  uVar3 = 0xffff;
  if (DAT_200005e0 == '\0') {
    for (uVar1 = 0; uVar1 < 2; uVar1 = uVar1 + 1 & 0xff) {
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



/* ==== 0801050c FUN_0801050c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0801050c(void)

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
        uVar2 = FUN_0800343a((&DAT_20002604)[uVar3],10);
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
      uVar2 = FUN_0800343a((&DAT_20002604)[uVar3],10);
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



/* ==== 08010844 FUN_08010844 ==== */

void FUN_08010844(void)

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



/* ==== 08010870 FUN_08010870 ==== */

void FUN_08010870(void)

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



/* ==== 080108a4 FUN_080108a4 ==== */

void FUN_080108a4(void)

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



/* ==== 08010a48 FUN_08010a48 ==== */

undefined4 FUN_08010a48(void)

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



/* ==== 08010b30 FUN_08010b30 ==== */

undefined4 FUN_08010b30(void)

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



/* ==== 08010c84 FUN_08010c84 ==== */

undefined4 FUN_08010c84(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = FUN_0800acb4();
  if (iVar2 == 0) {
    DAT_20001815 = DAT_20001815 & 0x7f;
  }
  else {
    DAT_20001815 = (DAT_20001815 & 0x7f) + 0x80;
  }
  iVar2 = FUN_0800ac40();
  if (iVar2 == 0) {
    DAT_20001815 = DAT_20001815 & 0xbf;
  }
  else {
    DAT_20001815 = (DAT_20001815 & 0xbf) + 0x40;
  }
  iVar2 = FUN_0800ac18();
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



/* ==== 08010f30 FUN_08010f30 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_08010f30(void)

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
  iVar1 = FUN_0800ac7c();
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



/* ==== 08011104 FUN_08011104 ==== */

undefined4 FUN_08011104(void)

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



/* ==== 08011470 FUN_08011470 ==== */

void FUN_08011470(void)

{
  DAT_20001c18 = FUN_0800976c();
  DAT_20001c1a = 0x32 < DAT_20001c18;
  return;
}



/* ==== 08011498 FUN_08011498 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_08011498(void)

{
  uint uVar1;
  int extraout_r1;
  int extraout_r1_00;
  
  FUN_08010c84();
  uVar1 = FUN_080033a2(&DAT_2000187a);
  if (0x1e < uVar1) {
    FUN_0801050c();
  }
  FUN_0800fd44();
  FUN_080108a4();
  FUN_0800ff54();
  FUN_08010b30();
  FUN_08011104();
  FUN_08010f30();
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
        FUN_0800ced8(0x50);
      }
    }
    else {
      FUN_0800344e(DAT_20000562,2000);
      if (extraout_r1_00 == 100) {
        FUN_0800ced8(0x50);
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



/* ==== 08011604 vec-14_08011604 ==== */

void vec_14_08011604(void)

{
  DAT_20000854 = DAT_20000854 + 1;
  return;
}



/* ==== 0801164e FUN_0801164e ==== */

bool FUN_0801164e(undefined4 *param_1)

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



/* ==== 0801169c FUN_0801169c ==== */

void FUN_0801169c(undefined1 *param_1,uint param_2,undefined1 *param_3)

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



/* ==== 080116ec vec31_080116ec ==== */

/* WARNING: Removing unreachable block (ram,0x0801170e) */
/* WARNING: Removing unreachable block (ram,0x08011712) */

void vec31_080116ec(void)

{
  DAT_4000607c = 0;
  return;
}



/* ==== 0801172e FUN_0801172e ==== */

undefined4 FUN_0801172e(byte *param_1,uint param_2,undefined1 *param_3)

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
      FUN_0801169c(param_1,param_2,param_3);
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
        FUN_0801164e(uVar2 << 9);
        FUN_0801169c(uVar2 << 9,0x200,local_228);
      }
      else {
        FUN_0801164e(uVar2 << 9);
        FUN_0801164e((uVar2 + 1) * 0x200);
        FUN_0801169c(uVar2 << 9,0x400,local_228);
      }
    }
  }
  else {
    local_24 = 0x80;
  }
  return local_24;
}


