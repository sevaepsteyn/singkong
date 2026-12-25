/* Automatic Ghidra output, not original source. Types, names and control flow may be wrong. */

/* ==== 080030d0 FUN_080030d0 ==== */

/* WARNING: Removing unreachable block (ram,0x080030e8) */
/* WARNING: Removing unreachable block (ram,0x080030fa) */

void FUN_080030d0(void)

{
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x80035fe)(&DAT_080102b0,&DAT_20000200,0x56c);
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
  FUN_08007db0();
  FUN_080030d0();
  FUN_08003130();
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x80035fe)(&DAT_080102b0,&DAT_20000200,0x56c);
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
  return 0x20003bd0200036d0;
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
  if (DAT_2000071c != 1) {
    DAT_2000071c = 1;
    DAT_20000714 = param_1;
  }
  DAT_20000718 = param_2;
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
  if (DAT_2000071c != 0) {
    DAT_2000071c = 0;
    if (DAT_20000714 != (int *)0x0) {
      iVar2 = getProcessStackPointer();
      *DAT_20000714 = iVar2 + -0x20;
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
      setProcessStackPointer(*DAT_20000718 + 0x20);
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
  
  DAT_20000718 = param_1;
  DAT_20000714 = 0;
  DAT_2000071c = 1;
  uVar3 = DAT_e000ed20;
  DAT_e000ed20 = uVar3 | 0xffff0000;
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
  FUN_0800cfe8(uVar1);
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
  return &DAT_20003670;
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
  FUN_0800dbe8();
  return 0;
}



/* ==== 08003660 FUN_08003660 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 FUN_08003660(undefined1 param_1,uint param_2,ushort *param_3)

{
  undefined2 uVar1;
  int iVar2;
  uint uVar3;
  int local_18;
  
  local_18 = 0;
  FUN_08006bb8(0x16);
  DAT_40045002 = 8;
  DAT_40045006 = 0;
  DAT_40045000 = DAT_40045000 & 0xfe | 1;
  DAT_40045008 = param_1;
  for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1) {
    DAT_40045000 = DAT_40045000 | 0x80;
    do {
      iVar2 = FUN_08006df8(0x16);
    } while (iVar2 == 0);
    FUN_08006910(0x16);
    *param_3 = _DAT_4004500e;
    param_3 = param_3 + 1;
    local_18 = (uint)_DAT_4004500e + local_18;
  }
  uVar1 = FUN_0800343a(local_18,param_2);
  return uVar1;
}



/* ==== 080036e0 FUN_080036e0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080036e0(void)

{
  byte bVar1;
  
  FUN_08006bb8(0x16);
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 | 1;
  DAT_40045000 = 0;
  FUN_08006910(0x16);
  FUN_08007834(0x16);
  _DAT_40040050 = _DAT_40040050 | 7;
  DAT_40045002 = 0;
  DAT_40045004 = 0;
  DAT_40045006 = 0;
  DAT_4004500b = 0xff;
  DAT_4004500a = 0;
  DAT_40045000 = 0x29;
  return;
}



/* ==== 0800376c FUN_0800376c ==== */

void FUN_0800376c(void)

{
  DAT_40045000 = DAT_40045000 & 0xfe;
  return;
}



/* ==== 08003780 FUN_08003780 ==== */

void FUN_08003780(void)

{
  DAT_40045000 = DAT_40045000 & 0x7f;
  FUN_08006bb8(0x16);
  FUN_08006910(0x16);
  FUN_08007834(0x16);
  return;
}



/* ==== 080037a8 FUN_080037a8 ==== */

void FUN_080037a8(void)

{
  int iVar1;
  int extraout_r1;
  int extraout_r1_00;
  int extraout_r1_01;
  
  if (DAT_20000534 < 8) {
    if ((DAT_200006bc & 1) == 0) {
      FUN_080078ac(2,0);
      if ((DAT_20000540 & 0x80) == 0) {
        FUN_080078ac(2,1);
      }
      else {
        FUN_08007aa8(2,1);
      }
      DAT_20000540 = DAT_20000540 << 1;
    }
    else {
      DAT_20000541 = DAT_20000541 << 1;
      iVar1 = FUN_080078c0(2);
      if (iVar1 != 0) {
        DAT_20000541 = DAT_20000541 | 1;
      }
      FUN_08007aa8(2,0);
      if (DAT_20000534 < 7) {
        DAT_20000534 = DAT_20000534 + 1;
      }
      else if (DAT_20000538 + 1U < DAT_2000053c) {
        FUN_0800343a(DAT_20000538,0x26);
        (&DAT_200023fc)[extraout_r1] = DAT_20000541;
        DAT_20000538 = DAT_20000538 + 1;
        FUN_0800343a(DAT_20000538,0x26);
        DAT_20000540 = (&DAT_2000050c)[extraout_r1_00];
        DAT_20000534 = 0;
      }
      else {
        FUN_0800343a(DAT_20000538,0x26);
        (&DAT_200023fc)[extraout_r1_01] = DAT_20000541;
        DAT_20000534 = 8;
      }
    }
  }
  else {
    FUN_08007aa8(2,1);
  }
  return;
}



/* ==== 080038bc FUN_080038bc ==== */

void FUN_080038bc(void)

{
  FUN_080078ac(3,7);
  FUN_080078ac(3,8);
  FUN_080038ec();
  FUN_08007aa8(3,7);
  FUN_080038ec();
  FUN_080078ac(3,7);
  FUN_080038ec();
  return;
}



/* ==== 080038ec FUN_080038ec ==== */

void FUN_080038ec(void)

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



/* ==== 08003904 FUN_08003904 ==== */

void FUN_08003904(void)

{
  FUN_080078ac(3,7);
  FUN_08007aa8(3,8);
  FUN_080038ec();
  FUN_08007aa8(3,7);
  FUN_080038ec();
  FUN_080078ac(3,7);
  FUN_080038ec();
  return;
}



/* ==== 08003934 FUN_08003934 ==== */

uint FUN_08003934(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_08007aa8(3,8);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_080078ac(3,7);
    FUN_080038ec();
    FUN_08007aa8(3,7);
    FUN_080038ec();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_080078c0(3,8);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_080078ac(3,7);
  return unaff_r4;
}



/* ==== 08003982 FUN_08003982 ==== */

void FUN_08003982(uint param_1)

{
  byte bVar1;
  
  FUN_080078ac(3,7);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_080078ac(3,8);
    }
    else {
      FUN_08007aa8(3,8);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_080038ec();
    FUN_08007aa8(3,7);
    FUN_080038ec();
    FUN_080078ac(3,7);
    FUN_080038ec();
  }
  FUN_080078ac(3,7);
  return;
}



/* ==== 080039e0 FUN_080039e0 ==== */

undefined4 FUN_080039e0(void)

{
  FUN_08007aa8(3,8);
  FUN_08007aa8(3,7);
  FUN_080038ec();
  FUN_080078ac(3,8);
  FUN_080038ec();
  FUN_080078ac(3,8);
  FUN_080038ec();
  return 1;
}



/* ==== 08003a12 FUN_08003a12 ==== */

void FUN_08003a12(void)

{
  FUN_080078ac(3,7);
  FUN_080078ac(3,8);
  FUN_080038ec();
  FUN_08007aa8(3,7);
  FUN_080038ec();
  FUN_08007aa8(3,8);
  FUN_080038ec();
  return;
}



/* ==== 08003a42 FUN_08003a42 ==== */

undefined4 FUN_08003a42(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_08007aa8(3,8);
  FUN_080038ec();
  FUN_08007aa8(3,7);
  FUN_080038ec();
  do {
    iVar1 = FUN_080078c0(3,8);
    if (iVar1 == 0) {
      FUN_080078ac(3,7);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_08003a12();
  return 0;
}



/* ==== 08003a86 FUN_08003a86 ==== */

void FUN_08003a86(void)

{
  FUN_080078d8(3,9,5);
  FUN_080078ac(3,9);
  FUN_080078d8(3,7,5);
  FUN_080078ac(3,7);
  FUN_080078d8(3,8,5);
  FUN_080078ac(3,8);
  return;
}



/* ==== 08003ac0 FUN_08003ac0 ==== */

void FUN_08003ac0(void)

{
  FUN_080078d8(3,9,4);
  FUN_080078d8(3,7,5);
  FUN_080078d8(3,8,5);
  FUN_08007aa8(3,9);
  FUN_08007aa8(3,8);
  FUN_08007aa8(3,7);
  return;
}



/* ==== 08003afa FUN_08003afa ==== */

undefined4 FUN_08003afa(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_080039e0();
  if (iVar1 == 0) {
    FUN_08003a12();
    uVar2 = 0;
  }
  else {
    FUN_08003982(0x70);
    iVar1 = FUN_08003a42();
    if (iVar1 == 0) {
      FUN_08003a12();
      uVar2 = 0;
    }
    else {
      FUN_08003982(0xbe);
      iVar1 = FUN_08003a42();
      if (iVar1 == 0) {
        FUN_08003a12();
        uVar2 = 0;
      }
      else {
        FUN_08003982(8);
        iVar1 = FUN_08003a42();
        if (iVar1 == 0) {
          FUN_08003a12();
          uVar2 = 0;
        }
        else {
          FUN_08003982(0);
          iVar1 = FUN_08003a42();
          if (iVar1 == 0) {
            FUN_08003a12();
            uVar2 = 0;
          }
          else {
            FUN_08003a12();
            uVar2 = 1;
          }
        }
      }
    }
  }
  return uVar2;
}



/* ==== 08003b6c FUN_08003b6c ==== */

undefined4 FUN_08003b6c(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_080039e0();
  if (iVar2 == 0) {
    FUN_08003a12();
    uVar3 = 0;
  }
  else {
    FUN_08003982(0x71);
    iVar2 = FUN_08003a42();
    if (iVar2 == 0) {
      FUN_08003a12();
      uVar3 = 0;
    }
    else {
      for (uVar4 = 0; uVar4 < 6; uVar4 = uVar4 + 1 & 0xff) {
        uVar1 = FUN_08003934();
        *(undefined1 *)(param_1 + uVar4) = uVar1;
        if (uVar4 + 1 < 6) {
          FUN_080038bc();
        }
        else {
          FUN_08003904();
        }
      }
      FUN_08003a12();
      uVar3 = 1;
    }
  }
  return uVar3;
}



/* ==== 08003bc0 FUN_08003bc0 ==== */

short FUN_08003bc0(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = FUN_080039e0();
  if (iVar2 == 0) {
    FUN_08003a12();
    sVar1 = 0;
  }
  else {
    FUN_08003982(0x71);
    iVar2 = FUN_08003a42();
    if (iVar2 == 0) {
      FUN_08003a12();
      sVar1 = 0;
    }
    else {
      sVar1 = FUN_08003934();
      FUN_08003904();
      FUN_08003a12();
      sVar1 = sVar1 * 0x100 + 1;
    }
  }
  return sVar1;
}



/* ==== 08003bfe FUN_08003bfe ==== */

undefined4 FUN_08003bfe(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_080039e0();
  if (iVar1 == 0) {
    FUN_08003a12();
    uVar2 = 0;
  }
  else {
    FUN_08003982(0x70);
    iVar1 = FUN_08003a42();
    if (iVar1 == 0) {
      FUN_08003a12();
      uVar2 = 0;
    }
    else {
      FUN_08003982(0xba);
      FUN_08003a42();
      FUN_08003a12();
      uVar2 = 1;
    }
  }
  return uVar2;
}



/* ==== 08003c38 FUN_08003c38 ==== */

undefined4 FUN_08003c38(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_080039e0();
  if (iVar1 == 0) {
    FUN_08003a12();
    uVar2 = 0;
  }
  else {
    FUN_08003982(0x70);
    iVar1 = FUN_08003a42();
    if (iVar1 == 0) {
      FUN_08003a12();
      uVar2 = 0;
    }
    else {
      FUN_08003982(0xac);
      iVar1 = FUN_08003a42();
      if (iVar1 == 0) {
        FUN_08003a12();
        uVar2 = 0;
      }
      else {
        FUN_08003982(0x33);
        iVar1 = FUN_08003a42();
        if (iVar1 == 0) {
          FUN_08003a12();
          uVar2 = 0;
        }
        else {
          FUN_08003982(0);
          iVar1 = FUN_08003a42();
          if (iVar1 == 0) {
            FUN_08003a12();
            uVar2 = 0;
          }
          else {
            FUN_08003a12();
            uVar2 = 1;
          }
        }
      }
    }
  }
  return uVar2;
}



/* ==== 08003caa FUN_08003caa ==== */

void FUN_08003caa(void)

{
  FUN_08003ac0();
  return;
}



/* ==== 08003cb4 FUN_08003cb4 ==== */

void FUN_08003cb4(void)

{
  uint uVar1;
  
  if (DAT_2000040c == '\0') {
    FUN_08003bfe();
    DAT_2000040c = '\x01';
  }
  else if (DAT_2000040c == '\x01') {
    uVar1 = FUN_08003bc0();
    if ((uVar1 & 1) != 0) {
      if ((uVar1 & 0x800) == 0) {
        FUN_08003afa();
      }
      else {
        FUN_08003c38();
        DAT_2000040c = '\x03';
      }
    }
  }
  else if (DAT_2000040c == '\x02') {
    FUN_08003c38();
    DAT_2000040c = '\x03';
  }
  else if (DAT_2000040c == '\x03') {
    FUN_08003b6c(&DAT_2000040e);
    FUN_0800b740();
    DAT_2000040c = '\0';
  }
  return;
}



/* ==== 08003d30 FUN_08003d30 ==== */

void FUN_08003d30(void)

{
  FUN_08003a86();
  return;
}



/* ==== 08003d38 FUN_08003d38 ==== */

void FUN_08003d38(void)

{
  FUN_08003ac0();
  return;
}



/* ==== 08003d40 FUN_08003d40 ==== */

void FUN_08003d40(void)

{
  FUN_080078ac(3,0xb);
  FUN_080078ac(3,10);
  FUN_08003d70();
  FUN_08007aa8(3,0xb);
  FUN_08003d70();
  FUN_080078ac(3,0xb);
  FUN_08003d70();
  return;
}



/* ==== 08003d70 FUN_08003d70 ==== */

void FUN_08003d70(void)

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



/* ==== 08003d88 FUN_08003d88 ==== */

void FUN_08003d88(void)

{
  FUN_080078ac(3,0xb);
  FUN_08007aa8(3,10);
  FUN_08003d70();
  FUN_08007aa8(3,0xb);
  FUN_08003d70();
  FUN_080078ac(3,0xb);
  FUN_08003d70();
  return;
}



/* ==== 08003db8 FUN_08003db8 ==== */

uint FUN_08003db8(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_08007aa8(3,10);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_080078ac(3,0xb);
    FUN_08003d70();
    FUN_08007aa8(3,0xb);
    FUN_08003d70();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_080078c0(3,10);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_080078ac(3,0xb);
  return unaff_r4;
}



/* ==== 08003e06 FUN_08003e06 ==== */

void FUN_08003e06(uint param_1)

{
  byte bVar1;
  
  FUN_080078ac(3,0xb);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_080078ac(3,10);
    }
    else {
      FUN_08007aa8(3,10);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08003d70();
    FUN_08007aa8(3,0xb);
    FUN_08003d70();
    FUN_080078ac(3,0xb);
    FUN_08003d70();
  }
  FUN_080078ac(3,0xb);
  return;
}



/* ==== 08003e64 FUN_08003e64 ==== */

undefined4 FUN_08003e64(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_08007aa8(3,10);
  FUN_08007aa8(3,0xb);
  FUN_08003d70();
  iVar1 = FUN_080078c0(3,10);
  uVar2 = 0;
  if (iVar1 != 0) {
    FUN_080078ac(3,10);
    FUN_08003d70();
    iVar1 = FUN_080078c0(3,10);
    if (iVar1 == 0) {
      FUN_080078ac(3,10);
      FUN_08003d70();
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* ==== 08003eb4 FUN_08003eb4 ==== */

void FUN_08003eb4(void)

{
  FUN_080078ac(3,0xb);
  FUN_080078ac(3,10);
  FUN_08003d70();
  FUN_08007aa8(3,0xb);
  FUN_08003d70();
  FUN_08007aa8(3,10);
  FUN_08003d70();
  return;
}



/* ==== 08003ee4 FUN_08003ee4 ==== */

undefined4 FUN_08003ee4(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_08007aa8(3,10);
  FUN_08003d70();
  FUN_08007aa8(3,0xb);
  FUN_08003d70();
  do {
    iVar1 = FUN_080078c0(3,10);
    if (iVar1 == 0) {
      FUN_080078ac(3,0xb);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_08003eb4();
  return 0;
}



/* ==== 08003f28 FUN_08003f28 ==== */

void FUN_08003f28(void)

{
  FUN_080078d8(3,0xb,5);
  FUN_080078ac(3,0xb);
  FUN_080078d8(3,10,5);
  FUN_080078ac(3,10);
  return;
}



/* ==== 08003f50 FUN_08003f50 ==== */

void FUN_08003f50(void)

{
  FUN_080078d8(3,0xb,5);
  FUN_080078d8(3,10,5);
  return;
}



/* ==== 08003f68 FUN_08003f68 ==== */

undefined4 FUN_08003f68(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08003e64();
  if (iVar1 == 0) {
    FUN_08003eb4();
    uVar2 = 0;
  }
  else {
    FUN_08003e06(100);
    iVar1 = FUN_08003ee4();
    if (iVar1 == 0) {
      FUN_08003eb4();
      uVar2 = 0;
    }
    else {
      FUN_08003e06(param_1);
      iVar1 = FUN_08003ee4();
      if (iVar1 == 0) {
        FUN_08003eb4();
        uVar2 = 0;
      }
      else {
        FUN_08003e06(param_2);
        iVar1 = FUN_08003ee4();
        if (iVar1 == 0) {
          FUN_08003eb4();
          uVar2 = 0;
        }
        else {
          FUN_08003eb4();
          uVar2 = 1;
        }
      }
    }
  }
  return uVar2;
}



/* ==== 08003fc8 FUN_08003fc8 ==== */

undefined4 FUN_08003fc8(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_08003e64();
  if (iVar2 == 0) {
    FUN_08003eb4();
    uVar3 = 0;
  }
  else {
    FUN_08003e06(0x65);
    iVar2 = FUN_08003ee4();
    if (iVar2 == 0) {
      FUN_08003eb4();
      uVar3 = 0;
    }
    else {
      for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1 & 0xff) {
        uVar1 = FUN_08003db8();
        *(undefined1 *)(param_1 + uVar4) = uVar1;
        if (uVar4 + 1 < 8) {
          FUN_08003d40();
        }
        else {
          FUN_08003d88();
        }
      }
      FUN_08003eb4();
      uVar3 = 1;
    }
  }
  return uVar3;
}



/* ==== 0800401c FUN_0800401c ==== */

undefined4 FUN_0800401c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = FUN_08003e64();
  if (iVar1 == 0) {
    FUN_08003eb4();
    uVar2 = 0;
  }
  else {
    FUN_08003e06(100);
    iVar1 = FUN_08003ee4();
    if (iVar1 == 0) {
      FUN_08003eb4();
      uVar2 = 0;
    }
    else {
      FUN_08003e06(0);
      iVar1 = FUN_08003ee4();
      if (iVar1 == 0) {
        FUN_08003eb4();
        uVar2 = 0;
      }
      else {
        for (uVar3 = 0; uVar3 < 7; uVar3 = uVar3 + 1 & 0xff) {
          FUN_08003e06(*(undefined1 *)(param_1 + uVar3));
          iVar1 = FUN_08003ee4();
          if (iVar1 == 0) {
            FUN_08003eb4();
            return 0;
          }
        }
        FUN_08003eb4();
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}



/* ==== 08004088 FUN_08004088 ==== */

void FUN_08004088(void)

{
  int iVar1;
  
  DAT_2000172f = 0;
  DAT_200016ee = 1;
  DAT_200016f0 = 0;
  DAT_200016f1 = 0;
  DAT_200016f4 = 0x30;
  DAT_200016f5 = 0x30;
  DAT_200016aa = 0x10;
  DAT_200016ab = 0x27;
  DAT_200016e6 = 0;
  DAT_200016e7 = 0;
  DAT_200016fe = 0;
  DAT_20001703 = 0;
  DAT_20001704 = 0;
  DAT_200016ff = 0;
  DAT_20001700 = 0;
  FUN_080033c4(0,&DAT_20001723);
  FUN_0800eeb8();
  DAT_20001710 = 0;
  DAT_20001735 = 0;
  iVar1 = FUN_0800c20c();
  if (iVar1 != 0) {
    DAT_20001711 = 1;
    FUN_0800c234();
  }
  DAT_20001731 = 0;
  DAT_20001732 = 0;
  DAT_20001736 = 1;
  FUN_0800b4ac();
  return;
}



/* ==== 08004110 FUN_08004110 ==== */

void FUN_08004110(void)

{
  DAT_2000172f = 0;
  DAT_200016ee = 1;
  DAT_200016f0 = 0;
  DAT_200016f1 = 0;
  DAT_200016f4 = 0x30;
  DAT_200016f5 = 0x30;
  DAT_200016aa = 0x10;
  DAT_200016ab = 0x27;
  DAT_200016e6 = 0;
  DAT_200016e7 = 0;
  DAT_200016fe = 0;
  DAT_20001703 = 0;
  DAT_20001704 = 0;
  DAT_200016ff = 0;
  DAT_20001700 = 0;
  FUN_080033c4(0,&DAT_20001723);
  DAT_20001701 = 0;
  DAT_20001702 = 0;
  FUN_0800eee4();
  DAT_20001710 = 1;
  DAT_20001735 = 0;
  return;
}



/* ==== 0800417c FUN_0800417c ==== */

undefined8 FUN_0800417c(int param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  if ((int)param_2 < 2) {
    uVar1 = 0;
  }
  else {
    DAT_20002622 = 0xa5;
    for (uVar2 = 0; (int)uVar2 < (int)param_2; uVar2 = uVar2 + 1 & 0xffff) {
      (&DAT_20002623)[uVar2] = *(undefined1 *)(param_1 + uVar2);
    }
    param_2 = param_2 + 1 & 0xffff;
    DAT_2000054e = DAT_2000054e + 1;
    switchD_0800472a::caseD_37(0xb,9,0,0,param_2,&DAT_20002622,&DAT_40041110);
    uVar1 = FUN_080048d4(0xb);
  }
  return CONCAT44(param_2,uVar1);
}



/* ==== 080041dc FUN_080041dc ==== */

undefined8 FUN_080041dc(int param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  if ((int)param_2 < 2) {
    uVar1 = 0;
  }
  else {
    DAT_20002622 = 0xaa;
    for (uVar2 = 0; (int)uVar2 < (int)param_2; uVar2 = uVar2 + 1 & 0xffff) {
      (&DAT_20002623)[uVar2] = *(undefined1 *)(param_1 + uVar2);
    }
    param_2 = param_2 + 1 & 0xffff;
    DAT_2000054e = DAT_2000054e + 1;
    switchD_0800472a::caseD_37(0xb,9,0,0,param_2,&DAT_20002622,&DAT_40041110);
    uVar1 = FUN_080048d4(0xb);
  }
  return CONCAT44(param_2,uVar1);
}



/* ==== 0800423c FUN_0800423c ==== */

undefined8 FUN_0800423c(int param_1,int param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  if (param_2 < 2) {
    uVar1 = 0;
  }
  else {
    for (uVar2 = 0; (int)uVar2 < param_2; uVar2 = uVar2 + 1 & 0xffff) {
      (&DAT_20002422)[uVar2] = *(undefined1 *)(param_1 + uVar2);
    }
    DAT_20000548 = DAT_20000548 + 1;
    switchD_0800472a::caseD_37(0xd,0xb,0,0,param_2,&DAT_20002422,&DAT_40041310);
    uVar1 = FUN_080048d4(0xd);
  }
  return CONCAT44(param_2,uVar1);
}



/* ==== 08004294 FUN_08004294 ==== */

void FUN_08004294(void)

{
  FUN_0800e40a();
  return;
}



/* ==== 0800429c FUN_0800429c ==== */

void FUN_0800429c(void)

{
  FUN_0800e402();
  FUN_080078d8(2,3,5);
  FUN_080078ac(2,3);
  FUN_080078d8(2,4,5);
  FUN_080078ac(2,4);
  FUN_080078d8(1,0,5);
  FUN_080078ac(1,0);
  FUN_080078d8(7,2,5);
  FUN_080078ac(7,2);
  return;
}



/* ==== 080042ec FUN_080042ec ==== */

void FUN_080042ec(void)

{
  FUN_0800e40a();
  return;
}



/* ==== 080042f4 FUN_080042f4 ==== */

void FUN_080042f4(void)

{
  return;
}



/* ==== 080042f6 vec13_080042f6 ==== */

void vec13_080042f6(void)

{
  FUN_08006aa8(0xd);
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
  
  DAT_2000170e = 1;
  iVar5 = FUN_080033a2(&DAT_20001723);
  FUN_080033c4(iVar5 + 1,&DAT_20001723);
  uVar6 = FUN_080033a2(&DAT_20001723);
  if ((uVar6 & 3) == 0) {
    iVar5 = FUN_080033a2(&DAT_200020a8);
    FUN_080033c4(iVar5 + 1,&DAT_200020a8);
  }
  if (DAT_2000172f != '\0') {
    DAT_2000172f = DAT_2000172f + -1;
  }
                    /* WARNING: Switch is manually overridden */
  switch(DAT_20001735) {
  case 0:
    FUN_08007aa8(2,6);
  case 1:
    iVar5 = FUN_0800c6bc();
    if (iVar5 == 0) {
      FUN_0800c69c();
      DAT_20001733 = '\x01';
    }
    else {
      iVar5 = FUN_080033a2(&DAT_20002090);
      if (iVar5 != 0x20220430) {
        FUN_0800c69c();
        DAT_20001733 = '\x01';
      }
    }
    if (CONCAT11(DAT_20001732,DAT_20001731) == 0) {
      FUN_080090dc(DAT_20001ea4,(uint)DAT_20001ea6 * 0x19,(DAT_20001ed8 & 0x7f) << 1,(uint)DAT_20001eda * 100);
    }
    else {
      FUN_080090dc(5,500,0x14);
    }
    FUN_08009318(CONCAT11(DAT_20001f8b,DAT_20001f8a),(uint)DAT_20001ea2 * 0x19);
    FUN_080094cc((uint)CONCAT11(DAT_20001f05,DAT_20001f04) * 10,(uint)CONCAT11(DAT_20001f07,DAT_20001f06) * 10);
    DAT_20001f3d = 0;
    iVar5 = FUN_0800cd6c();
    if (iVar5 == 0) {
      FUN_0800cd48();
      DAT_20001734 = '\x01';
    }
    if (DAT_20001736 != '\0') {
      DAT_20001736 = '\0';
      iVar5 = FUN_080033a2(&DAT_200020a0);
      FUN_080033c4(iVar5 + 1,&DAT_200020a0);
      DAT_20001734 = '\x01';
    }
    FUN_080033a2(&DAT_200020b0);
    FUN_0800dd18();
    uVar7 = FUN_080033a2(&DAT_200020a4);
    uVar4 = FUN_0800dd30(_DAT_200016aa,uVar7);
    DAT_200016a6 = (undefined1)uVar4;
    DAT_200016a7 = (undefined1)((ushort)uVar4 >> 8);
    if (DAT_20001aa6 != '\0') {
      DAT_200016d1 = (DAT_200016d1 & 0xf7) + 8;
    }
    DAT_20001735 = 2;
  case 9:
    break;
  case 2:
    uVar6 = FUN_080033a2(&DAT_20001723);
    if (0x14 < uVar6) {
      if (DAT_20001710 == '\0') {
        FUN_0800b7c4(1);
      }
      else {
        FUN_0800b7c4(0x30);
      }
      DAT_20001735 = 3;
    }
  case 3:
    uVar6 = FUN_080033a2(&DAT_20001723);
    if (10 < uVar6) {
      FUN_0800f9a4();
    }
    FUN_0800aed4();
    iVar5 = FUN_0800aa98();
    if ((iVar5 == 4) || (iVar5 == 5)) {
      FUN_08007c78();
      DAT_200003d4 = '\x01';
      DAT_20001735 = (undefined1)iVar5;
    }
    break;
  case 4:
    if (DAT_200003d4 == '\0') {
      DAT_20001735 = 3;
    }
    break;
  case 5:
    if (DAT_200003d4 == '\0') {
      DAT_20001735 = 3;
    }
    break;
  case 6:
    break;
  case 7:
    break;
  case 8:
  }
  uVar6 = FUN_080078c0(0,3);
  DAT_200016ea = ~(byte)(uVar6 >> 3) & 1;
  uVar6 = FUN_080078c0(2,5);
  DAT_200016e8 = (undefined1)((uVar6 & 0x20) >> 5);
  uVar6 = FUN_080078c0(2,10);
  DAT_200016e9 = ~(byte)(uVar6 >> 10) & 1;
  uVar6 = FUN_080078c0(2,7);
  sVar2 = CONCAT11(DAT_20001700,DAT_200016ff);
  sVar1 = CONCAT11(DAT_200016e7,DAT_200016e6);
  bVar3 = ~(byte)(uVar6 >> 7);
  DAT_200016eb = bVar3 & 1;
  DAT_200016cf = bVar3 << 7 | DAT_200016cf & 0x7f;
  if (0 < (int)((int)((uint)DAT_200016e7 << 0x18) >> 0x10 | (uint)DAT_200016e6)) {
    sVar1 = ((ushort)(((uint)DAT_200016e7 << 0x18) >> 0x10) | (ushort)DAT_200016e6) - 1;
    DAT_20001712 = 1;
  }
  DAT_200016e7 = (byte)((ushort)sVar1 >> 8);
  DAT_200016e6 = (byte)sVar1;
  if (0 < (int)((int)((uint)DAT_20001700 << 0x18) >> 0x10 | (uint)DAT_200016ff)) {
    sVar2 = ((ushort)(((uint)DAT_20001700 << 0x18) >> 0x10) | (ushort)DAT_200016ff) - 1;
  }
  DAT_20001700 = (byte)((ushort)sVar2 >> 8);
  DAT_200016ff = (byte)sVar2;
  if ('\0' < DAT_200016fa) {
    DAT_200016fa = DAT_200016fa + -1;
  }
  iVar5 = FUN_0800344e(DAT_20000460,10);
  if (iVar5 < (int)(uint)CONCAT11(DAT_20001f0f,DAT_20001f0e)) {
    sVar1 = ((ushort)(((uint)DAT_20001702 << 0x18) >> 0x10) | (ushort)DAT_20001701) + 1;
  }
  else {
    sVar1 = 0;
  }
  DAT_20001702 = (byte)((ushort)sVar1 >> 8);
  DAT_20001701 = (byte)sVar1;
  if (DAT_20001733 != '\0') {
    FUN_0800c724();
    sVar1 = CONCAT11(DAT_20001702,DAT_20001701);
    DAT_20001733 = '\0';
  }
  DAT_20001702 = (byte)((ushort)sVar1 >> 8);
  DAT_20001701 = (byte)sVar1;
  if (DAT_20001734 != '\0') {
    func_0x0800cd9a();
    sVar1 = CONCAT11(DAT_20001702,DAT_20001701);
    DAT_20001734 = '\0';
  }
  DAT_20001702 = (byte)((ushort)sVar1 >> 8);
  DAT_20001701 = (byte)sVar1;
  return;
}



/* ==== 0800470c FUN_0800470c ==== */

undefined1 * FUN_0800470c(void)

{
  byte bVar1;
  undefined1 *puVar2;
  uint uVar3;
  
  bVar1 = DAT_40021c20;
  uVar3 = DAT_080000c2 & 0xf8 | (uint)bVar1;
  puVar2 = (undefined1 *)0xf4240;
  if (uVar3 == 0xea) {
    puVar2 = (undefined1 *)0x7a1200;
  }
  else if (uVar3 < 0xeb) {
                    /* WARNING: Switch is manually overridden */
    puVar2 = (undefined1 *)0xf4240;
    switch((uint)(&switchD_0800472a::switchdataD_0800464e)[uVar3] * 2) {
    case 0x2c:
      puVar2 = (undefined1 *)0x1e84800;
      break;
    case 0x30:
      puVar2 = (undefined1 *)0x16e3600;
      break;
    case 0x34:
      puVar2 = (undefined1 *)0xf42400;
      break;
    case 0x38:
      puVar2 = (undefined1 *)0xb71b00;
      break;
    case 0x40:
      puVar2 = (undefined1 *)0x5b8d80;
      break;
    case 0x48:
      puVar2 = (undefined1 *)0x2dc6c0;
    }
  }
  else if (uVar3 == 0xed) {
    puVar2 = (undefined1 *)0xf4240;
  }
  else if (uVar3 < 0xee) {
    if (uVar3 == 0xeb) {
      puVar2 = (undefined1 *)0x3d0900;
    }
    else if (uVar3 == 0xec) {
      puVar2 = &DAT_001e8480;
    }
  }
  else if (uVar3 == 0xf0) {
    puVar2 = (undefined1 *)0x2dc6c00;
  }
  else if (uVar3 == 0xf8) {
    puVar2 = (undefined1 *)0x3d09000;
  }
  return puVar2;
}



/* ==== 080047c0 caseD_37 ==== */

void switchD_0800472a::caseD_37(int param_1,int param_2,ushort param_3,short param_4,undefined2 param_5,uint param_6,uint param_7)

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



/* ==== 080048d4 FUN_080048d4 ==== */

void FUN_080048d4(int param_1)

{
  DAT_4000500c = 0xf1;
  (&DAT_40005010)[(int)(((uint)(param_1 >> 0x1f) >> 0x1d) + param_1) >> 3] =
       (char)(1 << (param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1d) + param_1) >> 3) * -8 & 0xffU));
  DAT_4000500c = 0;
  return;
}



/* ==== 0800490c FUN_0800490c ==== */

void FUN_0800490c(undefined4 param_1)

{
  undefined1 uVar1;
  undefined1 extraout_var;
  undefined1 extraout_var_00;
  undefined1 extraout_var_01;
  undefined2 uVar2;
  undefined1 extraout_var_02;
  uint uVar3;
  uint uVar4;
  
  DAT_20001937 = 0;
  DAT_20001938 = 0;
  DAT_20001939 = 0x14;
  uVar3 = 3;
  for (uVar4 = 0; uVar4 < 0x14; uVar4 = uVar4 + 1 & 0xff) {
    FUN_0800343a((&DAT_2000235c)[uVar4],10);
    (&DAT_20001937)[uVar3] = extraout_var;
    uVar1 = FUN_0800343a((&DAT_2000235c)[uVar4],10);
    (&DAT_20001938)[uVar3] = uVar1;
    uVar3 = uVar3 + 2 & 0xffff;
  }
  (&DAT_20001937)[uVar3] = 8;
  uVar3 = uVar3 + 1;
  for (uVar4 = 0; uVar3 = uVar3 & 0xffff, uVar4 < 8; uVar4 = uVar4 + 1 & 0xff) {
    (&DAT_20001937)[uVar3] = (char)((ushort)*(undefined2 *)(&DAT_2000168b + uVar4 * 2) >> 8);
    (&DAT_20001938)[uVar3] = (&DAT_2000168b)[uVar4 * 2];
    uVar3 = uVar3 + 2;
  }
  (&DAT_20001937)[uVar3] = DAT_200016a0;
  (&DAT_20001938)[uVar3] = DAT_2000169f;
  uVar3 = uVar3 + 2 & 0xffff;
  (&DAT_20001937)[uVar3] = DAT_200016a2;
  (&DAT_20001938)[uVar3] = DAT_200016a1;
  uVar3 = uVar3 + 2 & 0xffff;
  FUN_0800344e(CONCAT11(DAT_200016a4,DAT_200016a3),10);
  (&DAT_20001937)[uVar3] = extraout_var_00;
  uVar1 = FUN_0800344e(CONCAT11(DAT_200016a4,DAT_200016a3),10);
  (&DAT_20001938)[uVar3] = uVar1;
  uVar3 = uVar3 + 2 & 0xffff;
  (&DAT_20001937)[uVar3] = 0;
  uVar3 = uVar3 + 1 & 0xffff;
  FUN_0800344e(CONCAT11(DAT_200016a7,DAT_200016a6),10);
  (&DAT_20001937)[uVar3] = extraout_var_01;
  uVar1 = FUN_0800344e(CONCAT11(DAT_200016a7,DAT_200016a6),10);
  (&DAT_20001938)[uVar3] = uVar1;
  uVar3 = uVar3 + 2 & 0xffff;
  uVar2 = FUN_080033a2(&DAT_200020a4);
  DAT_200016a8 = (undefined1)uVar2;
  DAT_200016a9 = (undefined1)((ushort)uVar2 >> 8);
  (&DAT_20001937)[uVar3] = DAT_200016a9;
  (&DAT_20001938)[uVar3] = DAT_200016a8;
  uVar3 = uVar3 + 2 & 0xffff;
  FUN_0800344e(CONCAT11(DAT_200016ab,DAT_200016aa),10);
  (&DAT_20001937)[uVar3] = extraout_var_02;
  uVar1 = FUN_0800344e(CONCAT11(DAT_200016ab,DAT_200016aa),10);
  (&DAT_20001938)[uVar3] = uVar1;
  FUN_08005e68(param_1,0x42,&DAT_20001937,uVar3 + 2 & 0xffff);
  return;
}



/* ==== 08004b08 FUN_08004b08 ==== */

void FUN_08004b08(undefined4 param_1)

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
  FUN_08005e68(param_1,0xc1,&local_20,0x14);
  return;
}



/* ==== 08004b4c FUN_08004b4c ==== */

void FUN_08004b4c(undefined4 param_1)

{
  undefined1 auStack_1c [20];
  
  FUN_08003150(auStack_1c,"KSS16pA-3029-1.16",0x14);
  FUN_08005e68(param_1,0xc1,auStack_1c,0x14);
  return;
}



/* ==== 08004b70 FUN_08004b70 ==== */

void FUN_08004b70(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  undefined4 local_18;
  undefined4 local_14;
  
  DAT_20001937 = 0;
  DAT_20001938 = 0;
  DAT_20001939 = 0x14;
  uVar2 = 3;
  for (uVar1 = 0; uVar1 < 0x14; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_20001937)[uVar2] = (&DAT_200016ae)[uVar1];
    uVar2 = uVar2 + 1 & 0xffff;
  }
  (&DAT_20001937)[uVar2] = 8;
  for (uVar1 = 0; uVar2 = uVar2 + 1 & 0xffff, uVar1 < 8; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_20001937)[uVar2] = (&DAT_200016c2)[uVar1];
  }
  (&DAT_20001937)[uVar2] = DAT_200016ca;
  uVar1 = uVar2 + 1 & 0xffff;
  (&DAT_20001937)[uVar1] = DAT_200016cb;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_20001937)[uVar1] = DAT_200016cc;
  for (uVar2 = 0; uVar1 = uVar1 + 1 & 0xffff, uVar2 < 5; uVar2 = uVar2 + 1 & 0xff) {
    (&DAT_20001937)[uVar1] = (&DAT_200016cd)[uVar2];
  }
  local_18 = param_3;
  local_14 = param_4;
  FUN_08009fb0(&local_18);
  DAT_200016d3 = (undefined1)local_18;
  DAT_200016d4 = (undefined1)((uint)local_18 >> 8);
  DAT_200016d5 = (undefined1)((uint)local_18 >> 0x10);
  DAT_200016d6 = (undefined1)((uint)local_18 >> 0x18);
  DAT_200016d7 = (undefined1)local_14;
  DAT_200016d8 = (undefined1)((uint)local_14 >> 8);
  (&DAT_20001937)[uVar1] = DAT_200016d3;
  (&DAT_20001938)[uVar1] = DAT_200016d4;
  uVar1 = uVar1 + 2;
  for (uVar2 = 0; uVar1 = uVar1 & 0xffff, uVar2 < 2; uVar2 = uVar2 + 1 & 0xff) {
    (&DAT_20001937)[uVar1] = (&DAT_200016db)[uVar2];
    uVar1 = uVar1 + 1;
  }
  (&DAT_20001937)[uVar1] = 1;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_20001937)[uVar1] = 0x14;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_20001937)[uVar1] = 0;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_20001937)[uVar1] = DAT_200016d5;
  (&DAT_20001938)[uVar1] = DAT_200016d6;
  FUN_08005e68(param_1,0x44,&DAT_20001937,uVar1 + 2 & 0xffff);
  return;
}



/* ==== 08004cc8 FUN_08004cc8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08004cc8(int param_1,undefined1 *param_2,undefined1 *param_3)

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
  
  uVar6 = DAT_20001f8a;
  uVar5 = DAT_20001f7f;
  uVar4 = DAT_20001f7e;
  uVar3 = DAT_20001f7d;
  uVar2 = DAT_20001f7c;
  uVar1 = DAT_20001f7a;
  if (param_1 == 0xab) {
    DAT_20001f88 = param_2[1];
    DAT_20001f89 = *param_2;
    DAT_20001733 = 1;
    param_1 = 0;
    *param_3 = 0;
  }
  else if (param_1 < 0xac) {
    if (param_1 == 0xa6) {
      *param_3 = DAT_20001f7b;
      param_3[1] = uVar1;
      param_3[2] = uVar3;
      param_3[3] = uVar2;
      param_3[4] = uVar5;
      param_3[5] = uVar4;
      param_1 = 6;
    }
    else if (param_1 < 0xa7) {
      if (param_1 == 0x31) {
        uVar8 = FUN_080033a2(&DAT_200020ac);
        FUN_080033c4(uVar8,&DAT_20001f8c);
        iVar9 = FUN_080033a2(&DAT_20001f8c);
        iVar10 = FUN_0800343a(DAT_20000300,0x168);
        iVar9 = iVar9 + iVar10;
        *param_3 = DAT_200016e5;
        param_3[1] = (char)((uint)iVar9 >> 0x18);
        param_3[2] = (char)((uint)iVar9 >> 0x10);
        param_3[3] = (char)((uint)iVar9 >> 8);
        param_3[4] = (char)iVar9;
        param_1 = 5;
      }
      else if (param_1 == 0x33) {
        FUN_080033c4(CONCAT13(param_2[4],CONCAT12(param_2[5],CONCAT11(param_2[6],param_2[7]))),&DAT_20001f8c);
        uVar8 = FUN_080033a2(&DAT_20001f8c);
        FUN_080033c4(uVar8,&DAT_200020ac);
        DAT_20000300 = 0;
        DAT_20001734 = 1;
        param_1 = 0;
        *param_3 = 0;
      }
    }
    else if (param_1 == 0xa7) {
      DAT_20001f7a = param_2[1];
      DAT_20001f7b = *param_2;
      DAT_20001f7c = param_2[3];
      DAT_20001f7d = param_2[2];
      DAT_20001f7e = param_2[5];
      DAT_20001f7f = param_2[4];
      DAT_20001733 = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xa9) {
      DAT_20001f80 = param_2[1];
      DAT_20001f81 = *param_2;
      DAT_20001733 = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xaa) {
      DAT_20001f86 = param_2[1];
      DAT_20001f87 = *param_2;
      DAT_20001733 = 1;
      param_1 = 0;
      *param_3 = 0;
    }
  }
  else if (param_1 == 0xbd) {
    FUN_080033c4(CONCAT11(*param_2,param_2[1]),&DAT_200020a4);
    uVar7 = FUN_080033a2(&DAT_200020a4);
    DAT_20001f78 = (undefined1)uVar7;
    DAT_20001f79 = (undefined1)((ushort)uVar7 >> 8);
    uVar8 = FUN_080033a2(&DAT_200020a4);
    uVar7 = FUN_0800dd30(_DAT_200016aa,uVar8);
    DAT_200016a6 = (undefined1)uVar7;
    DAT_200016a7 = (undefined1)((ushort)uVar7 >> 8);
    DAT_20001734 = 1;
    param_1 = 0;
    *param_3 = 0;
  }
  else if (param_1 < 0xbe) {
    if (param_1 == 0xac) {
      DAT_20001f84 = param_2[1];
      DAT_20001f85 = *param_2;
      DAT_20001733 = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xad) {
      DAT_20001f82 = param_2[1];
      DAT_20001f83 = *param_2;
      DAT_20001733 = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xb4) {
      DAT_20001733 = 1;
      param_1 = 0;
      *param_3 = 0;
    }
  }
  else if (param_1 == 0xc4) {
    DAT_20001f8a = param_2[1];
    DAT_20001f8b = *param_2;
    DAT_20001733 = 1;
    FUN_08009318(CONCAT11(DAT_20001f8b,DAT_20001f8a),(uint)DAT_20001ea2 * 0x19);
    param_1 = 0;
    *param_3 = 0;
  }
  else if (param_1 == 0xc5) {
    *param_3 = DAT_20001f8b;
    param_3[1] = uVar6;
    param_1 = 2;
  }
  return param_1;
}



/* ==== 08004f94 FUN_08004f94 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_08004f94(undefined1 *param_1,byte *param_2,byte *param_3,undefined4 param_4)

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
  
  bVar6 = DAT_20001f43;
  bVar5 = DAT_20001f42;
  bVar4 = DAT_20001f41;
  bVar3 = DAT_20001f40;
  bVar2 = DAT_20001f3f;
  if (param_1 == (undefined1 *)0xb7) {
    DAT_20001f3c = *param_2;
    DAT_20001f3d = 0;
    DAT_20001733 = 1;
    param_1 = (undefined1 *)0x0;
    goto LAB_08005002;
  }
  if ((int)param_1 < 0xb8) {
    if (param_1 == (undefined1 *)0xa1) {
      iVar8 = FUN_0800ba70(CONCAT11(*param_2,param_2[1]) & 0xfff);
      if (iVar8 == 0) {
        FUN_0800339a(param_3,0x30);
        param_1 = (undefined1 *)0x30;
      }
      else {
        FUN_0800bcbc(param_3);
        param_1 = (undefined1 *)0x30;
      }
      goto LAB_08005002;
    }
    if ((int)param_1 < 0xa2) {
      if (param_1 == (undefined1 *)0x32) {
        param_1 = (undefined1 *)(uint)*param_2;
        if (param_1 != (undefined1 *)0x30) {
          if (*param_2 == 0x31) {
            FUN_08009e24();
            FUN_0800eeb8();
            param_1 = &DAT_200016ee;
            DAT_200016fc = 0;
          }
          else {
            param_1 = (undefined1 *)(uint)*param_2;
            if (param_1 == (undefined1 *)0x20) {
              param_1 = (undefined1 *)(uint)param_2[1];
            }
          }
        }
        goto LAB_08005002;
      }
      if (param_1 == (undefined1 *)0x35) goto LAB_08005002;
      if (param_1 == (undefined1 *)0x9e) {
        *param_3 = DAT_20001f77;
        param_3[1] = DAT_20001f76;
        param_1 = (undefined1 *)0x2;
        goto LAB_08005002;
      }
      bVar12 = param_1 == (undefined1 *)0x9f;
    }
    else {
      if (param_1 == (undefined1 *)0xb1) {
        *param_3 = DAT_20000424;
        param_3[1] = DAT_20000423;
        param_3[2] = DAT_20000422;
        param_3[3] = DAT_20000420;
        param_3[4] = DAT_2000041f;
        param_3[5] = DAT_2000041e;
        param_1 = (undefined1 *)0x6;
        goto LAB_08005002;
      }
      if (param_1 == (undefined1 *)0xb2) {
        pbVar11 = (byte *)(uint)param_2[4];
        FUN_0800a8f0(*param_2,param_2[1],param_2[2],param_2[3],pbVar11,param_2[5],param_4);
        param_1 = (undefined1 *)0x0;
        param_2 = pbVar11;
        goto LAB_08005002;
      }
      bVar12 = false;
      if (param_1 == (undefined1 *)0xb3) {
        FUN_0800bad8();
        param_1 = (undefined1 *)0x0;
        goto LAB_08005002;
      }
    }
    if (bVar12) {
      DAT_20001f77 = *param_2;
      DAT_20001f76 = param_2[1];
      DAT_20001733 = 1;
      param_1 = (undefined1 *)0x0;
      goto LAB_08005002;
    }
override_jmp_08004fce_case_5:
  }
  else {
                    /* WARNING: Switch is manually overridden */
    pbVar11 = param_1 + 0x8004f1a;
    param_1 = param_1 + -0xb8;
    switch((uint)*pbVar11 * 2) {
    case 0x58:
      *param_3 = DAT_20001f3c;
      param_1 = (undefined1 *)0x1;
      break;
    case 0x6a:
      DAT_20001f3e = *param_2;
      DAT_20001f3f = param_2[1];
      DAT_20001f40 = param_2[2];
      DAT_20001f41 = param_2[3];
      DAT_20001f42 = param_2[4];
      DAT_20001f43 = param_2[5];
      DAT_20001733 = 1;
      param_1 = (undefined1 *)0x0;
      break;
    case 0x90:
      param_2 = (byte *)(uint)DAT_20001f43;
      *param_3 = DAT_20001f3e;
      param_3[1] = bVar2;
      param_3[2] = bVar3;
      param_3[3] = bVar4;
      param_3[4] = bVar5;
      param_3[5] = bVar6;
      param_1 = (undefined1 *)0x6;
      break;
    case 0xc2:
      goto override_jmp_08004fce_case_5;
    case 200:
      DAT_20001f44 = *param_2;
      DAT_20001f45 = param_2[1];
      DAT_20001f46 = param_2[2];
      DAT_20001f47 = param_2[3];
      DAT_20001f48 = param_2[4];
      DAT_20001f49 = param_2[5];
      DAT_20001733 = 1;
      param_1 = (undefined1 *)0x0;
      break;
    case 0xee:
      param_2 = (byte *)(uint)DAT_20001f43;
      *param_3 = DAT_20001f3e;
      param_3[1] = bVar2;
      param_3[2] = bVar3;
      param_3[3] = bVar4;
      param_3[4] = bVar5;
      param_3[5] = bVar6;
      param_1 = (undefined1 *)0x6;
      break;
    case 0x15a:
      param_1 = (undefined1 *)(uint)*param_2;
      if (param_1 == (undefined1 *)0x1) {
        DAT_20001f4b = param_2[1];
        DAT_20001f4a = param_2[2];
        DAT_20001f4c = param_2[3];
        DAT_20001f4d = param_2[4];
        DAT_20001f4e = param_2[5];
        *param_3 = 1;
        param_3[1] = DAT_20001f4b;
        param_3[2] = DAT_20001f4a;
        param_3[3] = DAT_20001f4c;
        param_3[4] = DAT_20001f4d;
        param_3[5] = DAT_20001f4e;
        FUN_080033c4(DAT_20001f4e,&DAT_200020a8);
        uVar10 = (uint)DAT_20001f4d;
        iVar8 = FUN_080033a2(&DAT_200020a8);
        FUN_080033c4(iVar8 + uVar10 * 0x3c,&DAT_200020a8);
        uVar10 = (uint)DAT_20001f4c;
        iVar8 = FUN_080033a2(&DAT_200020a8);
        FUN_080033c4(iVar8 + uVar10 * 0xe10,&DAT_200020a8);
        uVar1 = CONCAT11(DAT_20001f4b,DAT_20001f4a);
        iVar8 = FUN_080033a2(&DAT_200020a8);
        FUN_080033c4(iVar8 + (uint)uVar1 * 0x15180,&DAT_200020a8);
        DAT_20001734 = 1;
        param_1 = (undefined1 *)0x6;
      }
      break;
    case 0x1fa:
      pbVar11 = param_2;
      uVar9 = FUN_080033a2(&DAT_200020a8);
      FUN_0800343a(uVar9,0x3c);
      DAT_20001f4e = extraout_r1;
      uVar9 = FUN_0800343a(uVar9,0x3c);
      FUN_0800343a(uVar9,0x3c);
      DAT_20001f4d = extraout_r1_00;
      uVar9 = FUN_0800343a(uVar9,0x3c);
      FUN_0800343a(uVar9,0x18);
      DAT_20001f4c = extraout_r1_01;
      uVar10 = FUN_0800343a(uVar9,0x18);
      DAT_20001f4a = (byte)(uVar10 & 0xffff);
      DAT_20001f4b = (byte)((uVar10 & 0xffff) >> 8);
      param_3[1] = DAT_20001f4b;
      param_3[2] = DAT_20001f4a;
      param_3[3] = DAT_20001f4c;
      param_3[4] = DAT_20001f4d;
      param_3[5] = DAT_20001f4e;
      param_3[6] = (byte)((ushort)_DAT_200016e3 >> 8);
      param_3[7] = DAT_200016e3;
      param_3[8] = (byte)((ushort)_DAT_200016e1 >> 8);
      param_3[9] = DAT_200016e1;
      if (_DAT_2000171d < 0x961) {
        cVar7 = FUN_0800344e(_DAT_2000171d,10);
        param_3[10] = cVar7 + 10;
      }
      else {
        param_3[10] = 0xfa;
      }
      param_1 = (undefined1 *)(uint)*param_2;
      param_2 = pbVar11;
      if (param_1 == (undefined1 *)0x1) {
        *param_3 = 1;
        param_1 = (undefined1 *)0x6;
      }
      else if (param_1 == (undefined1 *)0x2) {
        *param_3 = 2;
        param_1 = (undefined1 *)0xa;
      }
      else if (param_1 == (undefined1 *)0x3) {
        *param_3 = 3;
        param_1 = (undefined1 *)0xb;
      }
    }
  }
LAB_08005002:
  return CONCAT44(param_2,param_1);
}



/* ==== 080053cc FUN_080053cc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_080053cc(int param_1,byte *param_2,byte *param_3)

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
  
  bVar90 = DAT_20001f11;
  bVar89 = DAT_20001f10;
  bVar88 = DAT_20001f0c;
  bVar87 = DAT_20001f0b;
  bVar86 = DAT_20001f0a;
  bVar85 = DAT_20001f08;
  bVar84 = DAT_20001f07;
  bVar83 = DAT_20001f06;
  bVar82 = DAT_20001f04;
  bVar81 = DAT_20001f02;
  bVar80 = DAT_20001f01;
  bVar79 = DAT_20001f00;
  bVar78 = DAT_20001eff;
  bVar77 = DAT_20001efe;
  bVar76 = DAT_20001efd;
  bVar75 = DAT_20001efc;
  bVar74 = DAT_20001ef8;
  bVar73 = DAT_20001ef7;
  bVar72 = DAT_20001ef6;
  bVar71 = DAT_20001ef5;
  bVar70 = DAT_20001ef4;
  bVar69 = DAT_20001ef3;
  bVar68 = DAT_20001ef2;
  bVar67 = DAT_20001eee;
  bVar66 = DAT_20001eed;
  bVar65 = DAT_20001eec;
  bVar64 = DAT_20001eeb;
  bVar63 = DAT_20001eea;
  bVar62 = DAT_20001ee9;
  bVar61 = DAT_20001ee8;
  bVar60 = DAT_20001ee4;
  bVar59 = DAT_20001ee3;
  bVar58 = DAT_20001ee2;
  bVar57 = DAT_20001ee1;
  bVar56 = DAT_20001ee0;
  bVar55 = DAT_20001edf;
  bVar54 = DAT_20001ede;
  bVar53 = DAT_20001eda;
  bVar52 = DAT_20001ed9;
  bVar51 = DAT_20001ed8;
  bVar50 = DAT_20001ed7;
  bVar49 = DAT_20001ed6;
  bVar48 = DAT_20001ed2;
  bVar47 = DAT_20001ed1;
  bVar46 = DAT_20001ed0;
  uVar45 = _DAT_20001ece;
  bVar44 = DAT_20001ecb;
  bVar43 = DAT_20001eca;
  bVar42 = DAT_20001ec9;
  bVar41 = DAT_20001ec8;
  bVar40 = DAT_20001ec7;
  bVar39 = DAT_20001ec6;
  bVar38 = DAT_20001ec5;
  bVar37 = DAT_20001ec4;
  bVar36 = DAT_20001ec3;
  bVar35 = DAT_20001ec2;
  bVar34 = DAT_20001ec1;
  bVar33 = DAT_20001ec0;
  bVar32 = DAT_20001ebd;
  bVar31 = DAT_20001ebc;
  bVar30 = DAT_20001ebb;
  bVar29 = DAT_20001eba;
  bVar28 = DAT_20001eb9;
  bVar27 = DAT_20001eb8;
  bVar26 = DAT_20001eb7;
  bVar25 = DAT_20001eb6;
  bVar24 = DAT_20001eb5;
  bVar23 = DAT_20001eb4;
  bVar22 = DAT_20001eb3;
  bVar21 = DAT_20001eb2;
  bVar20 = DAT_20001eaf;
  bVar19 = DAT_20001eae;
  bVar18 = DAT_20001ead;
  bVar17 = DAT_20001eac;
  bVar16 = DAT_20001eab;
  bVar15 = DAT_20001eaa;
  bVar14 = DAT_20001ea6;
  bVar13 = DAT_20001ea4;
  bVar12 = DAT_20001ea1;
  bVar11 = DAT_20001ea0;
  bVar10 = DAT_20001e9f;
  bVar9 = DAT_20001e9e;
  bVar8 = DAT_20001e9d;
  bVar7 = DAT_20001e9c;
  bVar6 = DAT_20001e9b;
  bVar5 = DAT_20001e9a;
  bVar4 = DAT_20001e99;
  bVar3 = DAT_20001e98;
  bVar2 = DAT_20001e97;
  bVar1 = DAT_20001e96;
  if (param_1 == 0xd8) {
    DAT_20001ed4 = *param_2;
    DAT_20001ed6 = param_2[2];
    DAT_20001ed7 = param_2[1];
    DAT_20001ed8 = param_2[4];
    DAT_20001ed9 = param_2[3];
    DAT_20001eda = param_2[5];
    DAT_20001733 = 1;
    FUN_080090dc(DAT_20001ea4,(uint)DAT_20001ea6 * 0x19,(DAT_20001ed8 & 0x7f) << 1,(uint)DAT_20001eda * 100);
    return (undefined *)0x0;
  }
  if (param_1 < 0xd9) {
    if (param_1 == 0xd0) {
      DAT_20001733 = 1;
      DAT_20001efa = *param_2;
      DAT_20001efc = param_2[2];
      DAT_20001efd = param_2[1];
      DAT_20001efe = param_2[4];
      DAT_20001eff = param_2[3];
      DAT_20001f00 = param_2[6];
      DAT_20001f01 = param_2[5];
      DAT_20001f02 = param_2[7];
      return (undefined *)0x0;
    }
    if (param_1 < 0xd1) {
      if (param_1 == 0xae) {
        DAT_20001733 = 1;
        DAT_20001f08 = param_2[1];
        DAT_20001f09 = *param_2;
        DAT_20001f0a = param_2[3];
        DAT_20001f0b = param_2[2];
        DAT_20001f0c = param_2[4];
        return (undefined *)0x0;
      }
      if (param_1 < 0xaf) {
        if (param_1 == 0xa0) {
          bVar1 = DAT_20001f0e;
          *param_3 = DAT_20001f0f;
          param_3[1] = bVar1;
          param_3[2] = bVar90;
          param_3[3] = bVar89;
          return &Reset;
        }
        if (param_1 == 0xa4) {
          FUN_0800c69c();
          FUN_080090dc(DAT_20001ea4,(uint)DAT_20001ea6 * 0x19,(DAT_20001ed8 & 0x7f) << 1,(uint)DAT_20001eda * 100);
          FUN_08009318(CONCAT11(DAT_20001f8b,DAT_20001f8a),(uint)DAT_20001ea2 * 0x19);
          FUN_080094cc((uint)CONCAT11(DAT_20001f05,DAT_20001f04) * 10,(uint)CONCAT11(DAT_20001f07,DAT_20001f06) * 10);
          DAT_20001733 = 1;
          FUN_0800cd48();
          FUN_0800dd18(0x1441c);
          DAT_20001734 = 1;
          return &DAT_2000172c;
        }
        bVar91 = param_1 == 0xa8;
      }
      else {
        if (param_1 == 0xaf) {
          *param_3 = DAT_20001f09;
          param_3[1] = bVar85;
          param_3[2] = bVar87;
          param_3[3] = bVar86;
          param_3[4] = bVar88;
          return (undefined *)0x5;
        }
        if (param_1 == 0xb5) {
          DAT_20001f04 = param_2[1];
          DAT_20001f05 = *param_2;
          DAT_20001f06 = param_2[3];
          DAT_20001f07 = param_2[2];
          FUN_080094cc((uint)CONCAT11(DAT_20001f05,DAT_20001f04) * 10,(uint)CONCAT11(DAT_20001f07,DAT_20001f06) * 10);
          DAT_20001733 = 1;
          return (undefined *)0x0;
        }
        bVar91 = false;
        if (param_1 == 0xb6) {
          *param_3 = DAT_20001f05;
          param_3[1] = bVar82;
          param_3[2] = bVar84;
          param_3[3] = bVar83;
          return &Reset;
        }
      }
      if (bVar91) {
        _DAT_20001f0e = CONCAT11(*param_2,param_2[1]);
        if (0xed8 < _DAT_20001f0e) {
          _DAT_20001f0e = 0xed8;
        }
        DAT_20001733 = 1;
        DAT_20001f10 = param_2[3];
        DAT_20001f11 = param_2[2];
        return (undefined *)0x0;
      }
    }
    else {
      switch(param_1) {
      case 0xd1:
        *param_3 = DAT_20001efa;
        param_3[1] = bVar76;
        param_3[2] = bVar75;
        param_3[3] = bVar78;
        param_3[4] = bVar77;
        param_3[5] = bVar80;
        param_3[6] = bVar79;
        param_3[7] = bVar81;
        return (undefined *)0x8;
      case 0xd2:
        DAT_20001733 = 1;
        DAT_20001ef0 = *param_2;
        DAT_20001ef2 = param_2[2];
        DAT_20001ef3 = param_2[1];
        DAT_20001ef4 = param_2[4];
        DAT_20001ef5 = param_2[3];
        DAT_20001ef6 = param_2[6];
        DAT_20001ef7 = param_2[5];
        DAT_20001ef8 = param_2[7];
        return (undefined *)0x0;
      case 0xd3:
        *param_3 = DAT_20001ef0;
        param_3[1] = bVar69;
        param_3[2] = bVar68;
        param_3[3] = bVar71;
        param_3[4] = bVar70;
        param_3[5] = bVar73;
        param_3[6] = bVar72;
        param_3[7] = bVar74;
        return (undefined *)0x8;
      case 0xd4:
        DAT_20001733 = 1;
        DAT_20001ee6 = *param_2;
        DAT_20001ee8 = param_2[2];
        DAT_20001ee9 = param_2[1];
        DAT_20001eea = param_2[4];
        DAT_20001eeb = param_2[3];
        DAT_20001eec = param_2[6];
        DAT_20001eed = param_2[5];
        DAT_20001eee = param_2[7];
        return (undefined *)0x0;
      case 0xd5:
        *param_3 = DAT_20001ee6;
        param_3[1] = bVar62;
        param_3[2] = bVar61;
        param_3[3] = bVar64;
        param_3[4] = bVar63;
        param_3[5] = bVar66;
        param_3[6] = bVar65;
        param_3[7] = bVar67;
        return (undefined *)0x8;
      case 0xd6:
        DAT_20001733 = 1;
        DAT_20001edc = *param_2;
        DAT_20001ede = param_2[2];
        DAT_20001edf = param_2[1];
        DAT_20001ee0 = param_2[4];
        DAT_20001ee1 = param_2[3];
        DAT_20001ee2 = param_2[6];
        DAT_20001ee3 = param_2[5];
        DAT_20001ee4 = param_2[7];
        return (undefined *)0x0;
      case 0xd7:
        *param_3 = DAT_20001edc;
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
    switch((uint)*(byte *)(param_1 + 0x8005351) * 2) {
    case 0x12:
      DAT_20001733 = 1;
      DAT_20001e94 = *param_2;
      DAT_20001e96 = param_2[2];
      DAT_20001e97 = param_2[1];
      DAT_20001e98 = param_2[4];
      DAT_20001e99 = param_2[3];
      DAT_20001e9a = param_2[6];
      DAT_20001e9b = param_2[5];
      DAT_20001e9c = param_2[8];
      DAT_20001e9d = param_2[7];
      DAT_20001e9e = param_2[10];
      DAT_20001e9f = param_2[9];
      DAT_20001ea0 = param_2[0xc];
      DAT_20001ea1 = param_2[0xb];
      return (undefined *)0x0;
    case 0x84:
      *param_3 = DAT_20001e94;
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
      DAT_20001ea2 = *param_2;
      DAT_20001733 = 1;
      FUN_08009318(CONCAT11(DAT_20001f8b,DAT_20001f8a),(uint)DAT_20001ea2 * 0x19);
      return (undefined *)0x0;
    case 0x144:
      *param_3 = DAT_20001ea2;
      return (undefined *)0x1;
    case 0x14e:
      DAT_20001ea4 = param_2[1];
      DAT_20001ea5 = *param_2;
      DAT_20001ea6 = param_2[2];
      DAT_20001733 = 1;
      FUN_080090dc(DAT_20001ea4,(uint)DAT_20001ea6 * 0x19,(DAT_20001ed8 & 0x7f) << 1,(uint)DAT_20001eda * 100);
      return (undefined *)0x0;
    case 0x1a6:
      *param_3 = DAT_20001ea5;
      param_3[1] = bVar13;
      param_3[2] = bVar14;
      return (undefined *)0x3;
    case 0x1c2:
      DAT_20001733 = 1;
      DAT_20001ea8 = *param_2;
      DAT_20001eaa = param_2[2];
      DAT_20001eab = param_2[1];
      DAT_20001eac = param_2[4];
      DAT_20001ead = param_2[3];
      DAT_20001eae = param_2[6];
      DAT_20001eaf = param_2[5];
      return (undefined *)0x0;
    case 0x1ee:
      *param_3 = DAT_20001ea8;
      param_3[1] = bVar16;
      param_3[2] = bVar15;
      param_3[3] = bVar18;
      param_3[4] = bVar17;
      param_3[5] = bVar20;
      param_3[6] = bVar19;
      return (undefined *)0x7;
    case 0x1f0:
      *param_3 = DAT_20001eb0;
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
      DAT_20001733 = 1;
      DAT_20001eb0 = *param_2;
      DAT_20001eb2 = param_2[2];
      DAT_20001eb3 = param_2[1];
      DAT_20001eb4 = param_2[4];
      DAT_20001eb5 = param_2[3];
      DAT_20001eb6 = param_2[6];
      DAT_20001eb7 = param_2[5];
      DAT_20001eb8 = param_2[8];
      DAT_20001eb9 = param_2[7];
      DAT_20001eba = param_2[10];
      DAT_20001ebb = param_2[9];
      DAT_20001ebc = param_2[0xc];
      DAT_20001ebd = param_2[0xb];
      return (undefined *)0x0;
    case 500:
      *param_3 = DAT_20001ebe;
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
      DAT_20001733 = 1;
      DAT_20001ebe = *param_2;
      DAT_20001ec0 = param_2[2];
      DAT_20001ec1 = param_2[1];
      DAT_20001ec2 = param_2[4];
      DAT_20001ec3 = param_2[3];
      DAT_20001ec4 = param_2[6];
      DAT_20001ec5 = param_2[5];
      DAT_20001ec6 = param_2[8];
      DAT_20001ec7 = param_2[7];
      DAT_20001ec8 = param_2[10];
      DAT_20001ec9 = param_2[9];
      DAT_20001eca = param_2[0xc];
      DAT_20001ecb = param_2[0xb];
      return (undefined *)0x0;
    case 0x1f8:
      *param_3 = DAT_20001ecc;
      param_3[1] = (byte)((ushort)uVar45 >> 8);
      param_3[2] = (byte)uVar45;
      param_3[3] = bVar47;
      param_3[4] = bVar46;
      param_3[5] = bVar48;
      return (undefined *)0x6;
    case 0x1fa:
      _DAT_20001ece = CONCAT11(param_2[1],param_2[2]);
      DAT_20001733 = 1;
      DAT_20001ecc = *param_2;
      DAT_20001ed0 = param_2[4];
      DAT_20001ed1 = param_2[3];
      DAT_20001ed2 = param_2[5];
      return (undefined *)0x0;
    case 0x1fc:
      *param_3 = DAT_20001ed4;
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



/* ==== 08005e68 FUN_08005e68 ==== */

void FUN_08005e68(int param_1,undefined4 param_2,int param_3,uint param_4)

{
  undefined4 uVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = (param_4 & 0xff) * 2;
  uVar1 = FUN_0800c3ea(iVar3);
  DAT_20001737 = 0x7e;
  DAT_20001738 = 0x32;
  DAT_20001739 = 0x35;
  FUN_0800671a(param_1 + 1U & 0xff,&DAT_2000173a);
  DAT_2000173c = 0x34;
  DAT_2000173d = 0x36;
  FUN_0800671a(param_2,&DAT_2000173e);
  FUN_080066da(uVar1,&DAT_20001740);
  for (uVar4 = 0; (int)uVar4 < (int)param_4; uVar4 = uVar4 + 1 & 0xffff) {
    FUN_0800671a(*(undefined1 *)(param_3 + uVar4),&DAT_20001744 + uVar4 * 2);
  }
  uVar2 = 0;
  for (uVar4 = 0; uVar4 < iVar3 + 0xcU; uVar4 = uVar4 + 1 & 0xffff) {
    uVar2 = (byte)(&DAT_20001738)[uVar4] + uVar2;
  }
  FUN_080066da(~uVar2 + 1,&DAT_20001744 + iVar3);
  (&DAT_20001748)[iVar3] = 0xd;
  if (param_1 == 1) {
    FUN_080041dc(&DAT_20001737,iVar3 + 0x12);
  }
  else {
    FUN_0800423c(&DAT_20001737,iVar3 + 0x12);
  }
  return;
}



/* ==== 08005f40 FUN_08005f40 ==== */

void FUN_08005f40(void)

{
  DAT_200002e4 = 2000;
  FUN_08007f90(1,60000);
  return;
}



/* ==== 08005f5c FUN_08005f5c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08005f5c(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  
  DAT_200003cc = FUN_08006420();
  iVar1 = FUN_0800344e(param_1 * DAT_200003cc,0xec4);
  DAT_20000304 = DAT_20000304 + iVar1;
  if (param_1 < -300) {
    iVar2 = FUN_0800344e(-param_1,10);
    iVar3 = FUN_0800343a(param_2,1000);
    iVar2 = FUN_0800343a(iVar3 * iVar2 * 9,0x26);
    DAT_20000300 = iVar2 + DAT_20000300;
  }
  else if ((param_1 < 300) && (360000 < DAT_20000300)) {
    iVar2 = FUN_080033a2(&DAT_200020ac);
    iVar3 = FUN_0800343a(DAT_20000300,0x168);
    FUN_080033c4(iVar2 + iVar3,&DAT_200020ac);
    DAT_20000300 = 0;
    DAT_20001734 = 1;
  }
  DAT_20000214 = DAT_20000214 + 1;
  DAT_2000020c = DAT_2000020c + param_1;
  DAT_20000210 = DAT_20000210 + param_2;
  if (0x1f < DAT_20000214) {
    DAT_20000214 = 0;
    DAT_2000020c = 0;
    DAT_20000210 = 0;
  }
  iVar2 = FUN_0800c09c(param_2,param_1);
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
  DAT_200002d8 = FUN_0800dda4(DAT_200003c0);
  DAT_200002dc = FUN_0800dda4(DAT_20000308);
  iVar2 = FUN_0800344e(DAT_200002e0,200);
  iVar6 = 2000 - DAT_200002e4;
  iVar3 = FUN_0800344e(DAT_200002dc,200);
  iVar2 = FUN_0800344e(iVar6 * iVar2 + DAT_200002e4 * iVar3,10);
  DAT_200002e0 = iVar2 + iVar1;
  uVar4 = FUN_0800344e(DAT_200002d8,100);
  iVar2 = FUN_0800344e(DAT_200002e0,100);
  DAT_200002d4 = FUN_0800344e(iVar2 * 1000,uVar4);
  DAT_200002f4 = FUN_0800344e(DAT_200002e0,0x4ce);
  DAT_200002f0 = (uint)_DAT_200016a6;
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
    DAT_200016a3 = (undefined1)DAT_200002f0;
    DAT_200016a4 = (undefined1)(DAT_200002f0 >> 8);
  }
  else if (DAT_200002e8 < 0) {
    DAT_200016a3 = 0;
    DAT_200016a4 = 0;
  }
  else {
    DAT_200016a3 = (undefined1)DAT_200002e8;
    DAT_200016a4 = (undefined1)((uint)DAT_200002e8 >> 8);
  }
  if (((int)((int)((uint)DAT_200016e7 << 0x18) >> 0x10 | (uint)DAT_200016e6) < 1) && (10 < DAT_20001a94)) {
    DAT_200002f8 = DAT_200002f8 + iVar1;
    iVar1 = FUN_0800344e(DAT_200002d8 * 9,10);
    if (iVar1 < DAT_200002f8) {
      DAT_200002f8 = 0;
      uVar5 = FUN_080033a2(&DAT_200020a4);
      if (uVar5 < 0x60000) {
        iVar1 = FUN_080033a2(&DAT_200020a4);
        FUN_080033c4(iVar1 + 1,&DAT_200020a4);
      }
      uVar4 = FUN_080033a2(&DAT_200020a4);
      _DAT_200016a6 = FUN_0800dd30(CONCAT11(DAT_200016ab,DAT_200016aa),uVar4);
      DAT_20001734 = 1;
    }
  }
  return;
}



/* ==== 08006420 FUN_08006420 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08006420(void)

{
  short sVar1;
  
  sVar1 = -_DAT_40042180 - DAT_200003d0;
  DAT_200003d0 = -_DAT_40042180;
  return (int)sVar1;
}



/* ==== 08006440 FUN_08006440 ==== */

void FUN_08006440(void)

{
  FUN_080078d8(1,6,4);
  FUN_080078d8(2,0,4);
  FUN_080078d8(2,1,4);
  FUN_080078d8(2,2,1);
  FUN_08007e44(1);
  return;
}



/* ==== 08006474 FUN_08006474 ==== */

void FUN_08006474(void)

{
  FUN_080078ac(3,0xb);
  FUN_080078ac(3,10);
  FUN_080064a4();
  FUN_08007aa8(3,0xb);
  FUN_080064a4();
  FUN_080078ac(3,0xb);
  FUN_080064a4();
  return;
}



/* ==== 080064a4 FUN_080064a4 ==== */

void FUN_080064a4(void)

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



/* ==== 080064bc FUN_080064bc ==== */

void FUN_080064bc(void)

{
  FUN_080078ac(3,0xb);
  FUN_08007aa8(3,10);
  FUN_080064a4();
  FUN_08007aa8(3,0xb);
  FUN_080064a4();
  FUN_080078ac(3,0xb);
  FUN_080064a4();
  return;
}



/* ==== 080064ec FUN_080064ec ==== */

uint FUN_080064ec(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_08007aa8(3,10);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_080078ac(3,0xb);
    FUN_080064a4();
    FUN_08007aa8(3,0xb);
    FUN_080064a4();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_080078c0(3,10);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_080078ac(3,0xb);
  return unaff_r4;
}



/* ==== 0800653a FUN_0800653a ==== */

void FUN_0800653a(uint param_1)

{
  byte bVar1;
  
  FUN_080078ac(3,0xb);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_080078ac(3,10);
    }
    else {
      FUN_08007aa8(3,10);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_080064a4();
    FUN_08007aa8(3,0xb);
    FUN_080064a4();
    FUN_080078ac(3,0xb);
    FUN_080064a4();
  }
  FUN_080078ac(3,0xb);
  return;
}



/* ==== 08006598 FUN_08006598 ==== */

undefined4 FUN_08006598(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_08007aa8(3,10);
  FUN_08007aa8(3,0xb);
  FUN_080064a4();
  iVar1 = FUN_080078c0(3,10);
  uVar2 = 0;
  if (iVar1 != 0) {
    FUN_080078ac(3,10);
    FUN_080064a4();
    iVar1 = FUN_080078c0(3,10);
    if (iVar1 == 0) {
      FUN_080078ac(3,10);
      FUN_080064a4();
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* ==== 080065e8 FUN_080065e8 ==== */

void FUN_080065e8(void)

{
  FUN_080078ac(3,0xb);
  FUN_080078ac(3,10);
  FUN_080064a4();
  FUN_08007aa8(3,0xb);
  FUN_080064a4();
  FUN_08007aa8(3,10);
  FUN_080064a4();
  return;
}



/* ==== 08006618 FUN_08006618 ==== */

undefined4 FUN_08006618(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_08007aa8(3,10);
  FUN_080064a4();
  FUN_08007aa8(3,0xb);
  FUN_080064a4();
  do {
    iVar1 = FUN_080078c0(3,10);
    if (iVar1 == 0) {
      FUN_080078ac(3,0xb);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_080065e8();
  return 0;
}



/* ==== 0800665c FUN_0800665c ==== */

void FUN_0800665c(int param_1)

{
  if (param_1 == 0) {
    FUN_0800736a(1);
  }
  else if (param_1 == 1) {
    FUN_08006f08(1,2);
    FUN_080072c4(1);
  }
  return;
}



/* ==== 08006686 FUN_08006686 ==== */

void FUN_08006686(int param_1)

{
  if (param_1 == 0) {
    FUN_0800736a(2);
  }
  else if (param_1 == 1) {
    FUN_08006f08(2,1);
    FUN_080072c4(2);
  }
  return;
}



/* ==== 080066b0 FUN_080066b0 ==== */

void FUN_080066b0(int param_1)

{
  if (param_1 == 0) {
    FUN_0800736a(4);
  }
  else if (param_1 == 1) {
    FUN_08006f08(4,1);
    FUN_080072c4(4);
  }
  return;
}



/* ==== 080066da FUN_080066da ==== */

void FUN_080066da(uint param_1,int param_2)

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



/* ==== 0800671a FUN_0800671a ==== */

void FUN_0800671a(uint param_1,char *param_2)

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



/* ==== 0800675c FUN_0800675c ==== */

undefined4 FUN_0800675c(uint param_1,int param_2,int param_3,int param_4)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_08006598();
  if (iVar2 == 0) {
    FUN_080065e8();
    uVar3 = 0;
  }
  else {
    FUN_0800653a(0xa0);
    iVar2 = FUN_08006618();
    if (iVar2 == 0) {
      FUN_080065e8();
      uVar3 = 0;
    }
    else {
      if (param_2 == 1) {
        FUN_0800653a(param_1 & 0xff);
        iVar2 = FUN_08006618();
        if (iVar2 == 0) {
          FUN_080065e8();
          return 0;
        }
      }
      else {
        FUN_0800653a((int)param_1 >> 8);
        iVar2 = FUN_08006618();
        if (iVar2 == 0) {
          FUN_080065e8();
          return 0;
        }
        FUN_0800653a(param_1 & 0xff);
        iVar2 = FUN_08006618();
        if (iVar2 == 0) {
          FUN_080065e8();
          return 0;
        }
      }
      iVar2 = FUN_08006598();
      if (iVar2 == 0) {
        FUN_080065e8();
        uVar3 = 0;
      }
      else {
        FUN_0800653a(0xa1);
        iVar2 = FUN_08006618();
        if (iVar2 == 0) {
          FUN_080065e8();
          uVar3 = 0;
        }
        else {
          for (uVar4 = 0; (int)uVar4 < param_4; uVar4 = uVar4 + 1 & 0xff) {
            uVar1 = FUN_080064ec();
            *(undefined1 *)(param_3 + uVar4) = uVar1;
            if ((int)(uVar4 + 1) < param_4) {
              FUN_08006474();
            }
            else {
              FUN_080064bc();
            }
          }
          FUN_080065e8();
          uVar3 = 1;
        }
      }
    }
  }
  return uVar3;
}



/* ==== 08006826 FUN_08006826 ==== */

undefined4 FUN_08006826(uint param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = FUN_08006598();
  if (iVar1 == 0) {
    FUN_080065e8();
    uVar2 = 0;
  }
  else {
    FUN_0800653a(0xa0);
    iVar1 = FUN_08006618();
    if (iVar1 == 0) {
      FUN_080065e8();
      uVar2 = 0;
    }
    else {
      if (param_2 == 1) {
        FUN_0800653a(param_1 & 0xff);
        iVar1 = FUN_08006618();
        if (iVar1 == 0) {
          FUN_080065e8();
          return 0;
        }
      }
      else {
        FUN_0800653a((int)param_1 >> 8);
        iVar1 = FUN_08006618();
        if (iVar1 == 0) {
          FUN_080065e8();
          return 0;
        }
        FUN_0800653a(param_1 & 0xff);
        iVar1 = FUN_08006618();
        if (iVar1 == 0) {
          FUN_080065e8();
          return 0;
        }
      }
      for (uVar3 = 0; (int)uVar3 < param_4; uVar3 = uVar3 + 1 & 0xff) {
        FUN_0800653a(*(undefined1 *)(param_3 + uVar3));
        iVar1 = FUN_08006618();
        if (iVar1 == 0) {
          FUN_080065e8();
          return 0;
        }
      }
      FUN_080065e8();
      uVar2 = 1;
    }
  }
  return uVar2;
}



/* ==== 080068cc FUN_080068cc ==== */

void FUN_080068cc(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006910 FUN_08006910 ==== */

void FUN_08006910(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006954 FUN_08006954 ==== */

void FUN_08006954(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006998 FUN_08006998 ==== */

void FUN_08006998(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080069dc FUN_080069dc ==== */

void FUN_080069dc(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006a20 FUN_08006a20 ==== */

void FUN_08006a20(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006a64 FUN_08006a64 ==== */

void FUN_08006a64(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006aa8 FUN_08006aa8 ==== */

void FUN_08006aa8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006aec FUN_08006aec ==== */

void FUN_08006aec(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006b30 FUN_08006b30 ==== */

void FUN_08006b30(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006b74 FUN_08006b74 ==== */

void FUN_08006b74(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006bb8 FUN_08006bb8 ==== */

void FUN_08006bb8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08006bf8 FUN_08006bf8 ==== */

void FUN_08006bf8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08006c38 FUN_08006c38 ==== */

void FUN_08006c38(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08006c78 FUN_08006c78 ==== */

void FUN_08006c78(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08006cb8 FUN_08006cb8 ==== */

void FUN_08006cb8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006cf8 FUN_08006cf8 ==== */

void FUN_08006cf8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006d38 FUN_08006d38 ==== */

void FUN_08006d38(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006d78 FUN_08006d78 ==== */

void FUN_08006d78(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006db8 FUN_08006db8 ==== */

void FUN_08006db8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006df8 FUN_08006df8 ==== */

undefined1 FUN_08006df8(int param_1)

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



/* ==== 08006e3c FUN_08006e3c ==== */

undefined1 FUN_08006e3c(int param_1)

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



/* ==== 08006e80 FUN_08006e80 ==== */

undefined1 FUN_08006e80(int param_1)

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



/* ==== 08006ec4 FUN_08006ec4 ==== */

undefined1 FUN_08006ec4(int param_1)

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



/* ==== 08006f08 FUN_08006f08 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08006f08(uint param_1,uint param_2)

{
  byte bVar1;
  
  if ((param_1 & 1) != 0) {
    DAT_400409e0 = 5;
    _DAT_40040014 = _DAT_40040014 | 0x20;
    _DAT_40040054 = _DAT_40040054 & 0xffdf;
    FUN_08006bf8(1);
    FUN_08006954(1);
    DAT_40045b39 = DAT_40045b39 & 0xfe | (byte)param_2 & 1;
    DAT_40045b38 = DAT_40045b38 & 0xfe | (byte)((param_2 & 2) >> 1);
  }
  if ((param_1 & 2) != 0) {
    DAT_400409e1 = 6;
    _DAT_40040014 = _DAT_40040014 | 0x400;
    _DAT_40040054 = _DAT_40040054 & 0xfbff;
    FUN_08006bf8(2);
    FUN_08006954(2);
    DAT_40045b39 = DAT_40045b39 & 0xfd | (byte)((param_2 & 1) << 1);
    DAT_40045b38 = DAT_40045b38 & 0xfd | (byte)param_2 & 2;
  }
  if ((param_1 & 4) != 0) {
    DAT_400409e2 = 3;
    _DAT_40040010 = _DAT_40040010 | 8;
    _DAT_40040050 = _DAT_40040050 & 0xfff7;
    FUN_08006bf8(3);
    FUN_08006954(3);
    DAT_40045b39 = DAT_40045b39 & 0xfb | (byte)((param_2 & 1) << 2);
    DAT_40045b38 = DAT_40045b38 & 0xfb | (byte)(((param_2 & 2) >> 1) << 2);
  }
  if ((param_1 & 8) != 0) {
    DAT_400409e3 = 0;
    _DAT_40040010 = _DAT_40040010 | 0x10;
    _DAT_40040050 = _DAT_40040050 & 0xffef;
    FUN_08006bf8(4);
    FUN_08006954(4);
    DAT_40045b39 = DAT_40045b39 & 0xf7 | (byte)((param_2 & 1) << 3);
    DAT_40045b38 = DAT_40045b38 & 0xf7 | (byte)(((param_2 & 2) >> 1) << 3);
  }
  if ((param_1 & 0x10) != 0) {
    DAT_400409e4 = 1;
    _DAT_40040016 = _DAT_40040016 | 2;
    _DAT_40040056 = _DAT_40040056 & 0xfffd;
    FUN_08006bf8(0x21);
    FUN_08006954(0x21);
    DAT_40045b39 = DAT_40045b39 & 0xef | (byte)((param_2 & 1) << 4);
    DAT_40045b38 = DAT_40045b38 & 0xef | (byte)(((param_2 & 2) >> 1) << 4);
  }
  if ((param_1 & 0x20) != 0) {
    DAT_400409e5 = 4;
    _DAT_40040016 = _DAT_40040016 | 0x100;
    _DAT_40040056 = _DAT_40040056 & 0xfeff;
    FUN_08006bf8(0x22);
    FUN_08006954(0x22);
    DAT_40045b39 = DAT_40045b39 & 0xdf | (byte)((param_2 & 1) << 5);
    DAT_40045b38 = DAT_40045b38 & 0xdf | (byte)(((param_2 & 2) >> 1) << 5);
  }
  if ((param_1 & 0x40) != 0) {
    DAT_400409e6 = 0;
    _DAT_40040012 = _DAT_40040012 | 1;
    _DAT_40040052 = _DAT_40040052 & 0xfffe;
    FUN_08006bf8(0x23);
    FUN_08006954(0x23);
    DAT_40045b39 = DAT_40045b39 & 0xbf | (byte)((param_2 & 1) << 6);
    DAT_40045b38 = DAT_40045b38 & 0xbf | (byte)(((param_2 & 2) >> 1) << 6);
  }
  if ((param_1 & 0x80) != 0) {
    DAT_400409e7 = 2;
    _DAT_40040012 = _DAT_40040012 | 0x20;
    _DAT_40040052 = _DAT_40040052 & 0xffdf;
    FUN_08006bf8(0x24);
    FUN_08006954(0x24);
    DAT_40045b39 = DAT_40045b39 & 0x7f | (byte)((param_2 & 1) << 7);
    DAT_40045b38 = DAT_40045b38 & 0x7f | (byte)(((param_2 & 2) >> 1) << 7);
  }
  for (bVar1 = 0; bVar1 < 2; bVar1 = bVar1 + 1) {
  }
  return;
}



/* ==== 080072c4 FUN_080072c4 ==== */

void FUN_080072c4(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_08006954(1);
    FUN_08006cf8(1);
  }
  if ((param_1 & 2) != 0) {
    FUN_08006954(2);
    FUN_08006cf8(2);
  }
  if ((param_1 & 4) != 0) {
    FUN_08006954(3);
    FUN_08006cf8(3);
  }
  if ((param_1 & 8) != 0) {
    FUN_08006954(4);
    FUN_08006cf8(4);
  }
  if ((param_1 & 0x10) != 0) {
    FUN_08006954(0x21);
    FUN_08006cf8(0x21);
  }
  if ((param_1 & 0x20) != 0) {
    FUN_08006954(0x22);
    FUN_08006cf8(0x22);
  }
  if ((param_1 & 0x40) != 0) {
    FUN_08006954(0x23);
    FUN_08006cf8(0x23);
  }
  if ((param_1 & 0x80) != 0) {
    FUN_08006954(0x24);
    FUN_08006cf8(0x24);
  }
  return;
}



/* ==== 0800736a FUN_0800736a ==== */

void FUN_0800736a(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_08006bf8(1);
    FUN_08006954(1);
  }
  if ((param_1 & 2) != 0) {
    FUN_08006bf8(2);
    FUN_08006954(2);
  }
  if ((param_1 & 4) != 0) {
    FUN_08006bf8(3);
    FUN_08006954(3);
  }
  if ((param_1 & 8) != 0) {
    FUN_08006bf8(4);
    FUN_08006954(4);
  }
  if ((param_1 & 0x10) != 0) {
    FUN_08006bf8(0x21);
    FUN_08006954(0x21);
  }
  if ((param_1 & 0x20) != 0) {
    FUN_08006bf8(1);
    FUN_08006954(0x22);
  }
  if ((param_1 & 0x40) != 0) {
    FUN_08006bf8(0x23);
    FUN_08006954(0x23);
  }
  if ((param_1 & 0x80) != 0) {
    FUN_08006bf8(0x24);
    FUN_08006954(0x24);
  }
  return;
}



/* ==== 08007410 vec18_08007410 ==== */

void vec18_08007410(void)

{
  FUN_08006aec(0x12);
  if (DAT_200006bc == 0) {
    FUN_08007e34(1);
    FUN_08007aa8(1,6);
  }
  else {
    FUN_080037a8();
    DAT_200006bc = DAT_200006bc + -1;
  }
  return;
}



/* ==== 08007444 vec19_08007444 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec19_08007444(void)

{
  FUN_08006aec(0x13);
  DAT_200006c0 = DAT_200006c0 + 1;
  if ((_DAT_40041da2 & 1) == 0) {
    DAT_200006b0 = _DAT_40041f1a + 1;
  }
  else {
    DAT_200006b0 = _DAT_40041f1a + 0x10001;
  }
  return;
}



/* ==== 08007490 vec20_08007490 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec20_08007490(void)

{
  FUN_08006aec(0x14);
  DAT_200006c4 = DAT_200006c4 + 1;
  if ((_DAT_40041da4 & 1) == 0) {
    DAT_200006b4 = _DAT_40041f64 + 1;
  }
  else {
    DAT_200006b4 = _DAT_40041f64 + 0x10001;
  }
  return;
}



/* ==== 080074dc vec21_080074dc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec21_080074dc(void)

{
  FUN_08006aec(0x15);
  DAT_200006c8 = DAT_200006c8 + 1;
  if ((_DAT_40041da6 & 1) == 0) {
    DAT_200006b8 = _DAT_40041f66 + 1;
  }
  else {
    DAT_200006b8 = _DAT_40041f66 + 0x10001;
  }
  return;
}



/* ==== 08007528 vec27_08007528 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec27_08007528(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006ec4(0x1b);
  cVar2 = FUN_08006ec4(0x3b);
  if (cVar1 != '\0') {
    FUN_08006b74(0x1b);
    DAT_200006ec = DAT_200006ec + 1;
    if ((_DAT_400421a0 & 1) == 0) {
      DAT_200006cc = _DAT_40042318 + 1;
    }
    else {
      DAT_200006cc = _DAT_40042318 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_08006b74(0x3b);
    DAT_200006fc = DAT_200006fc + 1;
    if ((_DAT_400421a8 & 1) == 0) {
      DAT_200006dc = _DAT_40042368 + 1;
    }
    else {
      DAT_200006dc = _DAT_40042368 + 0x10001;
    }
  }
  return;
}



/* ==== 080075d8 vec28_080075d8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec28_080075d8(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006ec4(0x1b);
  cVar2 = FUN_08006ec4(0x3b);
  if (cVar1 != '\0') {
    FUN_08006b74(0x1c);
    DAT_200006f0 = DAT_200006f0 + 1;
    if ((_DAT_400421a2 & 1) == 0) {
      DAT_200006d0 = _DAT_4004231a + 1;
    }
    else {
      DAT_200006d0 = _DAT_4004231a + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_08006b74(0x3c);
    DAT_20000700 = DAT_20000700 + 1;
    if ((_DAT_400421aa & 1) == 0) {
      DAT_200006e0 = _DAT_4004236a + 1;
    }
    else {
      DAT_200006e0 = _DAT_4004236a + 0x10001;
    }
  }
  return;
}



/* ==== 08007688 vec29_08007688 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec29_08007688(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006ec4(0x1b);
  cVar2 = FUN_08006ec4(0x3b);
  if (cVar1 != '\0') {
    FUN_08006b74(0x1d);
    DAT_200006f4 = DAT_200006f4 + 1;
    if ((_DAT_400421a4 & 1) == 0) {
      DAT_200006d4 = _DAT_40042364 + 1;
    }
    else {
      DAT_200006d4 = _DAT_40042364 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_08006b74(0x3d);
    DAT_20000704 = DAT_20000704 + 1;
    if ((_DAT_400421ac & 1) == 0) {
      DAT_200006e4 = _DAT_4004236c + 1;
    }
    else {
      DAT_200006e4 = _DAT_4004236c + 0x10001;
    }
  }
  return;
}



/* ==== 08007734 vec30_08007734 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec30_08007734(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006ec4(0x1b);
  cVar2 = FUN_08006ec4(0x3b);
  if (cVar1 != '\0') {
    FUN_08006b74(0x1e);
    DAT_200006f8 = DAT_200006f8 + 1;
    if ((_DAT_400421a6 & 1) == 0) {
      DAT_200006d8 = _DAT_40042366 + 1;
    }
    else {
      DAT_200006d8 = _DAT_40042366 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_08006b74(0x3e);
    DAT_20000708 = DAT_20000708 + 1;
    if ((_DAT_400421ae & 1) == 0) {
      DAT_200006e8 = _DAT_4004236e + 1;
    }
    else {
      DAT_200006e8 = _DAT_4004236e + 0x10001;
    }
  }
  return;
}



/* ==== 080077e0 FUN_080077e0 ==== */

undefined4 FUN_080077e0(int param_1)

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



/* ==== 0800781c FUN_0800781c ==== */

void FUN_0800781c(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08007834 FUN_08007834 ==== */

void FUN_08007834(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 0800784c FUN_0800784c ==== */

void FUN_0800784c(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08007864 FUN_08007864 ==== */

void FUN_08007864(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 0800787c FUN_0800787c ==== */

void FUN_0800787c(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08007894 FUN_08007894 ==== */

void FUN_08007894(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 080078ac FUN_080078ac ==== */

void FUN_080078ac(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040070) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 080078c0 FUN_080078c0 ==== */

uint FUN_080078c0(int param_1,uint param_2)

{
  return (uint)*(ushort *)(param_1 * 2 + 0x40040080) & 1 << (param_2 & 0xff) & 0xffffU;
}



/* ==== 080078d8 FUN_080078d8 ==== */

void FUN_080078d8(int param_1,uint param_2,undefined4 param_3)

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



/* ==== 08007aa8 FUN_08007aa8 ==== */

void FUN_08007aa8(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040060) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 08007abc FUN_08007abc ==== */

void FUN_08007abc(int param_1,uint param_2)

{
  *(ushort *)(param_1 * 2 + 0x40040000) = *(ushort *)(param_1 * 2 + 0x40040000) ^ (ushort)(1 << (param_2 & 0xff));
  return;
}



/* ==== 08007adc FUN_08007adc ==== */

void FUN_08007adc(void)

{
  FUN_0800bc18(DAT_20000424 + 2000,DAT_20000423,DAT_20000422,DAT_20000420,DAT_2000041f,DAT_2000041e);
  return;
}



/* ==== 08007b04 FUN_08007b04 ==== */

void FUN_08007b04(int param_1)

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



/* ==== 08007b84 FUN_08007b84 ==== */

void FUN_08007b84(void)

{
  DAT_40044f5d = DAT_40044f5d & 0xf8;
  DAT_40044f5e = DAT_40044f5e & 0xf7;
  FUN_080069dc(0x17);
  FUN_0800784c(0x17);
  return;
}



/* ==== 08007bb0 FUN_08007bb0 ==== */

undefined4 FUN_08007bb0(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((param_1 < 1) || (6 < param_1)) {
    uVar1 = 0x81;
  }
  else {
    FUN_08006c38(0x17);
    DAT_40044f5d = DAT_40044f5d & 0xf8 | (byte)param_1;
    DAT_40044f5e = DAT_40044f5e & 0xf7;
    FUN_080069dc(0x17);
    FUN_0800784c(0x17);
    FUN_08006d38(0x17);
  }
  return uVar1;
}



/* ==== 08007bfc FUN_08007bfc ==== */

void FUN_08007bfc(void)

{
  byte bVar1;
  
  FUN_080069dc(0x17);
  FUN_0800784c(0x17);
  FUN_08006d38(0x17);
  bVar1 = DAT_40044f5e;
  DAT_40044f5d = DAT_40044f5d | 0x80;
  do {
  } while ((DAT_40044f5e & 2) == 0);
  DAT_40044f5e = DAT_40044f5e & 0xfe;
  do {
  } while ((bVar1 & 2) != 0);
  return;
}



/* ==== 08007c58 FUN_08007c58 ==== */

void FUN_08007c58(void)

{
  DAT_40044f5d = 0;
  FUN_08006c38(0x17);
  FUN_080069dc(0x17);
  FUN_0800784c(0x17);
  return;
}



/* ==== 08007c78 FUN_08007c78 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007c78(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  if ((DAT_20001712 == '\x01') || (CONCAT11(DAT_20001714,DAT_20001713) == 0)) {
    if ((0x9c4 < _DAT_200016a3) && (_DAT_200016a3 < 9000)) {
      DAT_20001713 = (undefined1)_DAT_200016a3;
      DAT_20001714 = (undefined1)(_DAT_200016a3 >> 8);
      uVar3 = FUN_080033a2(&DAT_20001719);
      FUN_080033c4(uVar3,&DAT_20001715);
    }
    DAT_2000171d = 0;
    DAT_2000171e = 0;
    DAT_20001712 = '\0';
  }
  else if (_DAT_200016a3 + 10 < (uint)CONCAT11(DAT_20001714,DAT_20001713)) {
    uVar4 = FUN_080033a2(&DAT_20001719);
    iVar5 = FUN_080033a2(&DAT_20001715);
    if (iVar5 + 0x54600U < uVar4) {
      uVar1 = CONCAT11(DAT_20001714,DAT_20001713);
      uVar4 = (uint)_DAT_200016a3;
      iVar5 = FUN_080033a2(&DAT_20001719);
      iVar6 = FUN_080033a2(&DAT_20001715);
      uVar3 = FUN_0800343a(iVar5 - iVar6,100);
      uVar2 = FUN_0800343a((uVar1 - uVar4) * 0x17a0,uVar3);
      DAT_2000171d = (undefined1)uVar2;
      DAT_2000171e = (undefined1)((ushort)uVar2 >> 8);
    }
  }
  return;
}



/* ==== 08007d90 vec-1_08007d90 ==== */

void vec_1_08007d90(void)

{
  FUN_0800d034();
  FUN_0800d6b0();
  FUN_0800d054();
  return;
}



/* ==== 08007da0 FUN_08007da0 ==== */

void FUN_08007da0(void)

{
  DAT_20000710 = FUN_0800470c();
  return;
}



/* ==== 08007db0 FUN_08007db0 ==== */

void FUN_08007db0(void)

{
  DAT_20000710 = FUN_0800470c();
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



/* ==== 08007e24 FUN_08007e24 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007e24(ushort param_1)

{
  _DAT_40041db2 = _DAT_40041db2 | param_1;
  return;
}



/* ==== 08007e34 FUN_08007e34 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007e34(ushort param_1)

{
  _DAT_40041db4 = _DAT_40041db4 | param_1;
  return;
}



/* ==== 08007e44 FUN_08007e44 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007e44(int param_1,short param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 1;
  _DAT_40041db6 = 0xc0;
  FUN_08007e34(param_1);
  if (param_1 == 1) {
    FUN_08006aec(0x12);
    FUN_0800787c(0x12);
    _DAT_40041d90 = 0x8000;
    _DAT_40041f18 = param_2 + -1;
    _DAT_40041dba = _DAT_40041dba & 0xfffe;
  }
  else if (param_1 == 2) {
    FUN_08006aec(0x13);
    FUN_0800787c(0x13);
    _DAT_40041d92 = 0x8000;
    _DAT_40041f1a = param_2 + -1;
    _DAT_40041dba = _DAT_40041dba & 0xfffd;
  }
  else if (param_1 == 4) {
    FUN_08006aec(0x14);
    FUN_0800787c(0x14);
    _DAT_40041d94 = 0x8000;
    _DAT_40041f64 = param_2 + -1;
    _DAT_40041dba = _DAT_40041dba & 0xfffb;
  }
  else if (param_1 == 8) {
    FUN_08006aec(0x15);
    FUN_0800787c(0x15);
    _DAT_40041d96 = 0x8000;
    _DAT_40041f66 = param_2 + -1;
    _DAT_40041dba = _DAT_40041dba & 0xfff7;
  }
  if (param_1 == 1) {
    FUN_08006db8(0x12);
  }
  else if (param_1 == 2) {
    FUN_08006db8(0x13);
  }
  else if (param_1 == 4) {
    FUN_08006db8(0x14);
  }
  else if (param_1 == 8) {
    FUN_08006db8(0x15);
  }
  _DAT_40041db2 = _DAT_40041db2 | (ushort)param_1;
  return;
}



/* ==== 08007f70 FUN_08007f70 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007f70(ushort param_1)

{
  _DAT_400421b2 = _DAT_400421b2 | param_1;
  return;
}



/* ==== 08007f80 FUN_08007f80 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007f80(ushort param_1)

{
  _DAT_400421b4 = _DAT_400421b4 | param_1;
  return;
}



/* ==== 08007f90 FUN_08007f90 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007f90(int param_1,short param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 2;
  _DAT_400421b6 = 0xf0;
  FUN_08007f80(param_1);
  if (param_1 == 1) {
    FUN_08006b30(0x1b);
    FUN_08007894(0x1b);
    _DAT_40042190 = 0x8000;
    _DAT_40042318 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffe;
  }
  else if (param_1 == 2) {
    FUN_08006b30(0x1c);
    FUN_08007894(0x1c);
    _DAT_40042192 = 0x8000;
    _DAT_4004231a = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffd;
  }
  else if (param_1 == 4) {
    FUN_08006b30(0x1d);
    FUN_08007894(0x1d);
    _DAT_40042194 = 0x8000;
    _DAT_40042364 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffb;
  }
  else if (param_1 == 8) {
    FUN_08006b30(0x1e);
    FUN_08007894(0x1e);
    _DAT_40042196 = 0x8000;
    _DAT_40042366 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfff7;
  }
  FUN_08007f70(param_1);
  return;
}



/* ==== 08008084 FUN_08008084 ==== */

uint FUN_08008084(int param_1,int param_2)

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



/* ==== 080080f8 FUN_080080f8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_080080f8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_18;
  
  local_18 = param_4;
  iVar1 = FUN_080084bc(param_1,param_2,&local_18);
  if (iVar1 == 0) {
    _DAT_40041014 = 3;
    _DAT_40041016 = _DAT_40041016 & 0xfff0 | (ushort)(byte)local_18;
    _DAT_40041110 = (ushort)local_18._1_1_ << 9;
    _DAT_40041112 = (ushort)local_18._1_1_ << 9;
    _DAT_40041012 = _DAT_40041012 | 3;
  }
  return iVar1;
}



/* ==== 0800815c FUN_0800815c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800815c(undefined4 param_1,undefined4 param_2)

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
  uVar2 = FUN_080080f8(param_1,param_2);
  return uVar2;
}



/* ==== 08008278 FUN_08008278 ==== */

void FUN_08008278(void)

{
  FUN_080068cc(7);
  FUN_080068cc(8);
  FUN_0800781c(7);
  FUN_0800781c(8);
  FUN_08006cb8(7);
  FUN_08006cb8(8);
  return;
}



/* ==== 080082a0 FUN_080082a0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_080082a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_18;
  
  local_18 = param_4;
  iVar1 = FUN_080084bc(param_1,param_2,&local_18);
  if (iVar1 == 0) {
    _DAT_40041214 = 3;
    _DAT_40041216 = (ushort)(byte)local_18;
    _DAT_40041310 = (ushort)local_18._1_1_ << 9;
    _DAT_40041312 = (ushort)local_18._1_1_ << 9;
    _DAT_40041212 = _DAT_40041212 | 3;
  }
  return iVar1;
}



/* ==== 080082f0 FUN_080082f0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_080082f0(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  undefined4 uVar2;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 8;
  _DAT_40041214 = _DAT_40041214 | 3;
  FUN_08006c78(10);
  FUN_08006c78(0xb);
  FUN_08006c78(0xc);
  FUN_08006a64(10);
  FUN_08006a64(0xb);
  FUN_08006a64(0xc);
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
  uVar2 = FUN_080082a0(param_1,param_2);
  FUN_08008430();
  return uVar2;
}



/* ==== 08008430 FUN_08008430 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008430(void)

{
  _DAT_40041218 = _DAT_40041218 | 1;
  _DAT_4004121a = _DAT_4004121a | 1;
  _DAT_40041212 = _DAT_40041212 | 3;
  FUN_08006a64(10);
  FUN_08006a64(0xb);
  FUN_08007864(10);
  FUN_08007864(0xb);
  FUN_08006d78(10);
  FUN_08006d78(0xb);
  return;
}



/* ==== 08008480 FUN_08008480 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008480(void)

{
  FUN_08006c78(10);
  FUN_08006c78(0xb);
  _DAT_40041214 = _DAT_40041214 | 3;
  _DAT_4004121a = _DAT_4004121a & 0xfffe;
  FUN_08006a64(10);
  FUN_08006a64(0xb);
  return;
}



/* ==== 080084bc FUN_080084bc ==== */

undefined4 FUN_080084bc(undefined4 param_1,undefined4 param_2,undefined1 *param_3)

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
    uVar1 = FUN_0800343a(param_1,(&DAT_0801013e)[uVar4]);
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



/* ==== 08008534 FUN_08008534 ==== */

void FUN_08008534(void)

{
  if (DAT_200006a8 != 0) {
    if (DAT_20000550 < DAT_200006a8) {
      DAT_20000550 = DAT_200006a8;
    }
    if (DAT_200006a8 + 4 < (uint)DAT_20000550) {
      DAT_2000054c = DAT_2000054c + 1;
      FUN_08008b76(&DAT_20002830,DAT_200006a8);
      DAT_20000550 = 0;
      DAT_200006a8 = 0;
    }
    else {
      DAT_20000550 = DAT_20000550 + 1;
    }
  }
  return;
}



/* ==== 0800859c FUN_0800859c ==== */

void FUN_0800859c(void)

{
  if (DAT_200006aa != 0) {
    if (DAT_20000542 < DAT_200006aa) {
      DAT_20000542 = DAT_200006aa;
    }
    if (DAT_200006aa + 4 < (uint)DAT_20000542) {
      DAT_20000546 = DAT_20000546 + 1;
      FUN_08008be6(&DAT_20002a30,DAT_200006aa);
      DAT_20000542 = 0;
      DAT_200006aa = 0;
    }
    else {
      DAT_20000542 = DAT_20000542 + 1;
    }
  }
  return;
}



/* ==== 08008604 FUN_08008604 ==== */

void FUN_08008604(int param_1,char *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int extraout_r1;
  uint uVar4;
  bool bVar5;
  undefined1 auStack_c4 [16];
  uint local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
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
  local_a8 = FUN_08008084(param_2[1],param_2[2]);
  local_ac = FUN_08008084(param_2[3],param_2[4]);
  local_b0 = FUN_08008084(param_2[5],param_2[6]);
  iVar2 = FUN_08008084(param_2[7],param_2[8]);
  iVar3 = FUN_0800a9e0(local_24,param_2);
  if (iVar3 == 0) {
    return;
  }
  DAT_20000204 = DAT_20000204 + '\x01';
  DAT_20000201 = (undefined1)iVar2;
  DAT_20000203 = (undefined1)local_ac;
  DAT_20000202 = (undefined1)param_1;
  DAT_2000172f = 200;
  for (uVar4 = 0; (int)uVar4 < (int)((uint)local_24[0] + ((int)(uint)local_24[0] >> 6) * -0x40); uVar4 = uVar4 + 1 & 0xffff) {
    cVar1 = FUN_08008084(param_2[uVar4 * 2 + 0xd],param_2[uVar4 * 2 + 0xe]);
    local_64[uVar4] = cVar1;
  }
  if (iVar2 == 0xb9) goto LAB_08008af8;
  if (iVar2 < 0xba) {
    if (iVar2 == 0xa4) goto LAB_08008aac;
    if (iVar2 < 0xa5) {
      if (iVar2 == 0x99) {
        FUN_08005e68(param_1,0x99,auStack_a4,0);
        return;
      }
      if (iVar2 < 0x9a) {
        if (iVar2 == 0x3d) {
          FUN_0800b4e0();
          return;
        }
        if (iVar2 < 0x3e) {
          if (iVar2 == 0x31) goto LAB_08008b40;
          if (iVar2 == 0x32) goto LAB_08008af8;
          if (iVar2 == 0x33) goto LAB_08008b40;
          bVar5 = iVar2 == 0x35;
        }
        else {
          if (iVar2 == 0x42) {
            if ((DAT_2000170f == 0) || (iVar2 = FUN_0800b7c0(), iVar2 != 1)) {
              FUN_0800490c(param_1);
              return;
            }
            return;
          }
          if (iVar2 == 0x44) {
            if (DAT_2000170f != 0) {
              DAT_2000170f = DAT_2000170f - 1;
              FUN_0800344e(DAT_2000170f,10);
              if (extraout_r1 != 2) {
                iVar2 = FUN_0800b7c0();
                if (iVar2 != 0) {
                  if (DAT_2000170f < 0x14) {
                    DAT_2000170f = 200;
                    return;
                  }
                  return;
                }
                if (10 < DAT_2000170f) {
                  DAT_2000170f = 10;
                }
              }
            }
            if (local_64[1] == '\x01') {
              DAT_200016e6 = 0;
              DAT_200016e7 = 0;
            }
            else {
              DAT_200016e6 = 0xe8;
              DAT_200016e7 = 3;
            }
            FUN_08004b70(param_1);
            return;
          }
          if (iVar2 == 0x8c) goto LAB_08008b40;
          bVar5 = false;
          if (iVar2 == 0x93) {
            return;
          }
        }
        if (!bVar5) {
          return;
        }
      }
      else {
                    /* WARNING: Switch is manually overridden */
        switch((uint)*(byte *)(iVar2 + 0x800865e) * 2) {
        case 0xb2:
          goto LAB_08008622;
        case 0x1bc:
          break;
        case 0x1be:
          goto LAB_08008aac;
        case 0x1c0:
          break;
        case 0x1c2:
          break;
        case 0x1c4:
          if (local_64[0] != '\0') {
            DAT_200016fe = 0;
            DAT_200016ff = 10;
            DAT_20001700 = 0;
          }
          FUN_08005e68(param_1,0x9d,auStack_a4,0);
          return;
        case 0x1c6:
          if (local_64[0] != '\0') {
            DAT_200016fe = 1;
            DAT_200016ff = 10;
            DAT_20001700 = 0;
          }
          FUN_08005e68(param_1,0x9c,auStack_a4,0);
          return;
        case 0x1c8:
          if (local_64[0] == '\0') {
            DAT_200016f8 = 0x78;
            DAT_200016f9 = 1;
            FUN_08009cac(1);
          }
          else {
            DAT_200016f9 = 0x78;
            DAT_200016f8 = 1;
            FUN_08009cac(0);
          }
          FUN_08005e68(param_1,0x9b,auStack_a4,0);
          return;
        case 0x1ca:
          if (local_64[0] == '\0') {
            DAT_200016f6 = 0x78;
            DAT_200016f7 = 1;
            FUN_08009c9c(1);
          }
          else {
            DAT_200016f7 = 0x78;
            DAT_200016f6 = 1;
            FUN_08009c9c(0);
          }
          FUN_08005e68(param_1,0x9a,auStack_a4,0);
          return;
        }
      }
      goto LAB_08008af8;
    }
                    /* WARNING: Switch is manually overridden */
    switch((uint)*(byte *)(iVar2 + 0x8008666) * 2) {
    case 0x9e:
LAB_08008622:
      return;
    case 0x1b8:
      goto LAB_08008af8;
    case 0x1ba:
      goto LAB_08008af8;
    case 0x1bc:
      goto LAB_08008aac;
    case 0x1be:
      goto LAB_08008aac;
    case 0x1c0:
      break;
    case 0x1c2:
      goto LAB_08008af8;
    case 0x1c4:
      goto LAB_08008af8;
    case 0x1c6:
      goto LAB_08008af8;
    case 0x1c8:
      goto LAB_08008aac;
    case 0x1ca:
      goto LAB_08008aac;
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
      goto LAB_08008aac;
    case 0x1d8:
      break;
    case 0x1da:
    }
LAB_08008b40:
    iVar2 = FUN_08004cc8(iVar2,local_64,auStack_a4,local_24[0]);
    local_b4 = iVar2 + ((int)(((uint)(iVar2 >> 0x1f) >> 0x1a) + iVar2) >> 6) * -0x40 & 0xff;
    FUN_08005e68(param_1,0,auStack_a4,local_b4);
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((uint)*(byte *)(iVar2 + 0x8008672) * 2) {
  case 0x48:
    if ((((local_64[0] == 'U') && (local_64[1] == 'I')) && (local_64[2] == 'D')) && (local_64[3] == '?')) {
      FUN_08004b08(param_1);
    }
    else {
      FUN_08004b4c(param_1);
    }
    if (param_1 == 0) {
      return;
    }
    DAT_20001712 = 1;
    return;
  case 0x7e:
    goto LAB_08008622;
  case 0x9a:
    FUN_08003150(auStack_c4,"KSSCA302220308***",0x14);
    for (uVar4 = 0; uVar4 < 0x14; uVar4 = uVar4 + 1 & 0xff) {
      auStack_a4[uVar4] = auStack_c4[uVar4];
    }
    FUN_08005e68(param_1,0xc2,auStack_a4,0x14);
    return;
  case 0x164:
    for (uVar4 = 0; uVar4 < 0x14; uVar4 = uVar4 + 1 & 0xffff) {
      (&DAT_20001f60)[uVar4] = local_64[uVar4];
    }
    DAT_20001733 = 1;
    FUN_08005e68(param_1,0xc3,auStack_a4,0);
    return;
  case 0x1bc:
    if (local_64[0] == -0x20) {
      FUN_08009e24();
      FUN_0800eeb8();
      DAT_200016fc = 0;
      DAT_20001712 = 1;
      FUN_08005e68(param_1,0xff,auStack_a4,0);
      return;
    }
    if (local_64[0] == 'P') {
      FUN_0800b4e0();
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
    goto LAB_08008b40;
  case 0x1f0:
    goto LAB_08008b40;
  case 0x1f2:
    goto LAB_08008af8;
  case 500:
    goto LAB_08008af8;
  case 0x1f6:
    goto LAB_08008b40;
  case 0x1f8:
    goto LAB_08008af8;
  case 0x1fa:
    goto LAB_08008af8;
  case 0x1fc:
LAB_08008af8:
    iVar2 = FUN_08004f94(iVar2,local_64,auStack_a4,local_24[0]);
    local_b4 = iVar2 + ((int)(((uint)(iVar2 >> 0x1f) >> 0x1a) + iVar2) >> 6) * -0x40 & 0xff;
    FUN_08005e68(param_1,0,auStack_a4,local_b4);
    return;
  }
LAB_08008aac:
  iVar2 = FUN_080053cc(iVar2,local_64,auStack_a4,local_24[0]);
  local_b4 = iVar2 + ((int)(((uint)(iVar2 >> 0x1f) >> 0x1a) + iVar2) >> 6) * -0x40 & 0xff;
  FUN_08005e68(param_1,0,auStack_a4,local_b4);
  return;
}



/* ==== 08008b76 FUN_08008b76 ==== */

int FUN_08008b76(char *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (param_2 < 2) {
    iVar1 = 0;
  }
  else if (param_1[1] == '~') {
    iVar2 = FUN_08008084(param_1[2],param_1[3],param_3,param_4,param_4);
    iVar3 = FUN_08008084(param_1[4],param_1[5]);
    iVar4 = FUN_08008084(param_1[6],param_1[7]);
    iVar1 = iVar4;
    if (((iVar2 == 0x25) && (iVar1 = iVar3, iVar3 == 2)) && (iVar4 == 0x46)) {
      if (*param_1 == -0x5b) {
        FUN_08008604(1,param_1 + 1,param_2 - 1U & 0xffff);
      }
      else if (*param_1 == -0x56) {
        FUN_0800423c(param_1 + 1,param_2 - 1U & 0xffff);
      }
      iVar1 = 0;
    }
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}



/* ==== 08008be6 FUN_08008be6 ==== */

undefined4 FUN_08008be6(char *param_1,int param_2)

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
    iVar2 = FUN_08008084(param_1[1],param_1[2]);
    local_18 = FUN_08008084(param_1[3],param_1[4]);
    iVar3 = FUN_08008084(param_1[5],param_1[6]);
    if (((iVar2 == 0x25) && (local_18 == 2)) && (iVar3 == 0x46)) {
      FUN_0800417c(param_1,param_2);
      uVar1 = 0;
    }
    else {
      uVar1 = FUN_08008604(0,param_1,param_2);
    }
  }
  else {
    if (((*param_1 == -0x56) && (param_1[1] == 'U')) && (param_1[2] == 'a')) {
      local_21 = 0x30;
      FUN_08005e68(0,0x3d,auStack_30,0x10);
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 08008c6c FUN_08008c6c ==== */

void FUN_08008c6c(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_0800815c(DAT_20000710,param_1);
  FUN_08008278();
  if (iVar1 != 0x80) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08008c90 FUN_08008c90 ==== */

void FUN_08008c90(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_080082f0(DAT_20000710,param_1);
  if (iVar1 != 0x80) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08008cb0 FUN_08008cb0 ==== */

void FUN_08008cb0(void)

{
  DAT_40021001 = 0xac;
  return;
}



/* ==== 08008cbc FUN_08008cbc ==== */

bool FUN_08008cbc(int param_1)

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



/* ==== 08008d0c FUN_08008d0c ==== */

int FUN_08008d0c(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_1 != 0) {
    if ((param_1 & 0xff) == 0) {
      if ((param_1 & 0xff00) == 0) {
        if ((param_1 & 0xff0000) == 0) {
          iVar1 = (byte)(&DAT_0801015e)[param_1 >> 0x18] + 0x19;
        }
        else {
          iVar1 = (byte)(&DAT_0801015e)[(int)(param_1 & 0xff0000) >> 0x10] + 0x11;
        }
      }
      else {
        iVar1 = (byte)(&DAT_0801015e)[(int)(param_1 & 0xff00) >> 8] + 9;
      }
    }
    else {
      iVar1 = (byte)(&DAT_0801015e)[param_1 & 0xff] + 1;
    }
  }
  return iVar1;
}



/* ==== 08008d68 FUN_08008d68 ==== */

longlong FUN_08008d68(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6,undefined1 param_7,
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
  FUN_0800d0d0(*(undefined4 *)(param_1 + 0x28),0x23,*(undefined4 *)(param_1 + 0x2c),param_4,param_2,param_3,param_4);
  uVar2 = FUN_0800cff4(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24),*(int *)(param_1 + 0x28) + *(int *)(param_1 + 0x2c) + -4,
                       &LAB_0800d3f4_1,*(undefined4 *)(param_1 + 0x20));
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
  FUN_0800d818(param_1 + 0x44,param_1,0x800d621,param_1,0,0);
  return (ulonglong)uVar3 << 0x20;
}



/* ==== 08008df0 FUN_08008df0 ==== */

void FUN_08008df0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 9) = param_5;
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
  *(undefined4 *)(param_1 + 0x1c) = param_2;
  *(undefined4 *)(param_1 + 0x20) = param_3;
  *(undefined4 *)(param_1 + 0x28) = 0;
  *(undefined4 *)(param_1 + 0x24) = param_4;
  for (iVar1 = 0; iVar1 < 1; iVar1 = iVar1 + 1) {
    FUN_0800d07a(iVar1 * 8 + param_1 + 0x14);
  }
  return;
}



/* ==== 08008e2c FUN_08008e2c ==== */

void FUN_08008e2c(int param_1)

{
  int iVar1;
  
  for (iVar1 = 0; iVar1 < 1; iVar1 = iVar1 + 1) {
    FUN_0800d0be(iVar1 * 8 + param_1 + 0x14);
  }
  return;
}



/* ==== 08008e48 FUN_08008e48 ==== */

void FUN_08008e48(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  if (*(int *)(param_1 + 0x70) != 0) {
    (**(code **)(param_1 + 0x70))(param_1);
  }
  FUN_08003210(uVar1);
  return;
}



/* ==== 08008e68 FUN_08008e68 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08008e68(short param_1)

{
  short sVar1;
  
  sVar1 = FUN_0800344e((short)(_DAT_08500c6c - param_1) * 0x3c,(int)_DAT_08500c6c - (int)_DAT_08500c68);
  return (int)(short)(sVar1 + 0x19);
}



/* ==== 08008e94 FUN_08008e94 ==== */

undefined2 FUN_08008e94(void)

{
  undefined2 uVar1;
  
  DAT_20001e84 = FUN_08003660(0,10,&DAT_20001e34);
  uVar1 = FUN_0800343a(DAT_20001e84 * 0x3d,0x66d);
  return uVar1;
}



/* ==== 08008ec4 FUN_08008ec4 ==== */

void FUN_08008ec4(void)

{
  FUN_080036e0();
  return;
}



/* ==== 08008ecc vec22_08008ecc ==== */

/* WARNING: Removing unreachable block (ram,0x08008eee) */
/* WARNING: Removing unreachable block (ram,0x08008ef2) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec22_08008ecc(void)

{
  DAT_40006058 = 0;
  *DAT_20000554 = DAT_4004500f;
  DAT_20000554 = DAT_20000554 + 1;
  *DAT_20000558 = _DAT_4004500e;
  DAT_20000558 = DAT_20000558 + 1;
  DAT_2000055c = DAT_2000055c + 1;
  DAT_20000560 = FUN_08008e68((int)_DAT_4004500e);
  return;
}



/* ==== 08008f68 FUN_08008f68 ==== */

void FUN_08008f68(void)

{
  short sVar1;
  short sVar2;
  
  DAT_20001e84 = FUN_08003660(0,10,&DAT_20001e34);
  DAT_20001e88 = FUN_08003660(1,10,&DAT_20001e48);
  DAT_20001e8c = FUN_08003660(2,10,&DAT_20001e5c);
  DAT_20001e90 = FUN_08003660(0x81,10,&DAT_20001e70);
  DAT_2000043e = FUN_0800343a(DAT_20001e84 * 0x17d2,DAT_20001e90);
  sVar1 = FUN_0800c1c8(DAT_20001e88);
  DAT_20000440 = sVar1 + -4;
  sVar1 = FUN_0800c1c8(DAT_20001e8c);
  DAT_20000442 = sVar1 + -5;
  sVar2 = (DAT_20000440 + 0x111) * 10;
  DAT_20001697 = (undefined1)sVar2;
  DAT_20001698 = (undefined1)((ushort)sVar2 >> 8);
  sVar1 = (sVar1 + 0x10c) * 10;
  DAT_20001699 = (undefined1)sVar1;
  DAT_2000169a = (undefined1)((ushort)sVar1 >> 8);
  DAT_20001658 = (undefined1)DAT_20000440;
  DAT_20001659 = (undefined1)((ushort)DAT_20000440 >> 8);
  DAT_2000165a = (undefined1)DAT_20000442;
  DAT_2000165b = (undefined1)((ushort)DAT_20000442 >> 8);
  DAT_200016e5 = FUN_0800344e(DAT_2000043e,100);
  return;
}



/* ==== 08009058 FUN_08009058 ==== */

void FUN_08009058(void)

{
  byte bVar1;
  
  FUN_08003780();
  FUN_0800376c();
  DAT_40045000 = 0;
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 & 0xfe;
  return;
}



/* ==== 08009080 FUN_08009080 ==== */

void FUN_08009080(void)

{
  FUN_080036e0();
  return;
}



/* ==== 08009088 FUN_08009088 ==== */

bool FUN_08009088(void)

{
  return (DAT_20002320 & 0x7f) >> 4 == (uint)DAT_2000234d &&
         ((DAT_20002321 & 0x7f) >> 4 == (uint)DAT_2000234c && ((DAT_20002320 & 0xf) == DAT_2000234b && (DAT_20002321 & 0xf) == DAT_2000234a));
}



/* ==== 080090dc FUN_080090dc ==== */

undefined4 FUN_080090dc(undefined1 param_1,undefined2 param_2,undefined1 param_3,undefined2 param_4)

{
  DAT_20002340 = param_1;
  DAT_20002341 = param_3;
  DAT_20002342 = param_2;
  DAT_20002344 = param_4;
  FUN_08009100(6);
  return 1;
}



/* ==== 08009100 FUN_08009100 ==== */

/* WARNING: Removing unreachable block (ram,0x080091f2) */
/* WARNING: Removing unreachable block (ram,0x08009144) */
/* WARNING: Removing unreachable block (ram,0x08009148) */
/* WARNING: Removing unreachable block (ram,0x0800914a) */
/* WARNING: Removing unreachable block (ram,0x0800914e) */
/* WARNING: Removing unreachable block (ram,0x08009150) */

undefined4 FUN_08009100(int param_1)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  ushort uVar5;
  ushort local_2c [10];
  uint local_18;
  
  local_18 = 4;
  FUN_08003150(local_2c,&DAT_080100f8,0x14);
  uVar5 = DAT_20002342;
  uVar3 = (uint)DAT_20002340;
  uVar4 = (uint)DAT_20002341;
  local_18 = (uint)DAT_20002344;
  DAT_200022e0 = (DAT_200022e0 & 0x7f) + 0x80;
  if (0x5a < uVar3) {
    uVar3 = 0x5a;
  }
  if (0x5a < uVar4) {
    uVar4 = 0x5a;
  }
  bVar2 = FUN_0800344e(uVar3 * 10 + -0x2c,0x39);
  DAT_200022e1 = bVar2 & 0xf | DAT_200022e1 & 0xf0;
  bVar2 = FUN_0800344e(uVar4 * 10 + -0x2c,0x39);
  if (0x1400 < uVar5) {
    uVar5 = 0x1400;
  }
  if (0x1400 < (int)local_18) {
    local_18 = 0x1400;
  }
  for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1 & 0xff) {
    if ((local_2c[uVar3] <= uVar5) && (uVar5 <= local_2c[uVar3 + 1])) {
      DAT_200022e1 = DAT_200022e1 & 0x8f | (byte)((uVar3 & 7) << 4);
      break;
    }
  }
  uVar3 = 0;
  do {
    bVar1 = bVar2 & 0xf | DAT_200022e0 & 0xf0;
    if (7 < uVar3) {
code_r0x08009286:
      DAT_200022e0 = bVar1;
      DAT_2000234a = DAT_200022e1 & 0xf;
      DAT_2000234b = DAT_200022e0 & 0xf;
      DAT_2000234c = (undefined1)((DAT_200022e1 & 0x7f) >> 4);
      DAT_2000234d = (undefined1)((DAT_200022e0 & 0x7f) >> 4);
      if (param_1 != 0) {
        DAT_20002351 = (undefined1)param_1;
      }
      FUN_0800e198(1,&DAT_200022e0);
      while (DAT_200006bc != 0) {
        FUN_0800d3e6(10);
      }
      return 1;
    }
    if (((int)(uint)local_2c[uVar3] <= (int)local_18) && ((int)local_18 <= (int)(uint)local_2c[uVar3 + 1])) {
      bVar1 = bVar2 & 0xf | DAT_200022e0 & 0x80 | (byte)((uVar3 & 7) << 4);
      goto code_r0x08009286;
    }
    uVar3 = uVar3 + 1 & 0xff;
  } while( true );
}



/* ==== 080092e8 FUN_080092e8 ==== */

bool FUN_080092e8(void)

{
  return (DAT_20002322 & 0x3f) >> 4 == (uint)DAT_2000234f && (DAT_20002322 & 0xf) == DAT_2000234e;
}



/* ==== 08009318 FUN_08009318 ==== */

undefined4 FUN_08009318(undefined2 param_1,undefined2 param_2)

{
  DAT_20002346 = param_1;
  DAT_20002348 = param_2;
  FUN_08009334(6);
  return 1;
}



/* ==== 08009334 FUN_08009334 ==== */

/* WARNING: Removing unreachable block (ram,0x080093ca) */
/* WARNING: Removing unreachable block (ram,0x0800936c) */
/* WARNING: Removing unreachable block (ram,0x08009370) */
/* WARNING: Removing unreachable block (ram,0x08009372) */

undefined8 FUN_08009334(int param_1)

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
  uVar2 = (uint)DAT_20002346;
  uVar3 = DAT_20002348;
  if (0x640 < DAT_20002348) {
    uVar3 = 0x640;
  }
  DAT_200022e0 = (DAT_200022e0 & 0x7f) + 0x80;
  if (0xbe < uVar2) {
    uVar2 = 0xbe;
  }
  bVar1 = FUN_0800344e(uVar2 * 10 + -0xbc,0x72,10,(int)register0x00000054 + -0x14);
  DAT_200022e2 = bVar1 & 0xf | DAT_200022e2 & 0xf0;
  for (uVar2 = 0; uVar2 < 4; uVar2 = uVar2 + 1 & 0xff) {
    if ((*(ushort *)((int)&local_20 + uVar2 * 2) <= uVar3) && (uVar3 <= *(ushort *)((int)&local_20 + (uVar2 + 1) * 2))) {
      DAT_200022e2 = DAT_200022e2 & 0xcf | (byte)((uVar2 & 3) << 4);
    }
  }
  DAT_2000234e = DAT_200022e2 & 0xf;
  DAT_2000234f = (undefined1)((DAT_200022e2 & 0x3f) >> 4);
  if (param_1 != 0) {
    DAT_20002352 = (undefined1)param_1;
  }
  FUN_0800e198(1,&DAT_200022e0);
  while (DAT_200006bc != 0) {
    FUN_0800d3e6(10);
  }
  return CONCAT44(local_20,1);
}



/* ==== 0800944c FUN_0800944c ==== */

void FUN_0800944c(void)

{
  if (((((DAT_20002301 & 0x3f) != 0) || ((DAT_20002309 & 0x3f) != 0)) || ((DAT_20002311 & 0x3f) != 0)) || ((DAT_20002319 & 0x3f) != 0)) {
    DAT_200022c1 = DAT_200022c1 & 0xc0;
    DAT_200022c9 = DAT_200022c9 & 0xc0;
    DAT_200022d1 = DAT_200022d1 & 0xc0;
    DAT_200022d9 = DAT_200022d9 & 0xc0;
    FUN_0800e198(0);
    while (DAT_200006bc != 0) {
      FUN_0800d3e6(10);
    }
  }
  return;
}



/* ==== 080094cc FUN_080094cc ==== */

void FUN_080094cc(uint param_1,uint param_2)

{
  DAT_200004e0 = param_1;
  if (param_1 < 35000) {
    DAT_200004e0 = 35000;
  }
  DAT_200004e4 = param_2;
  if (param_2 < 0x32) {
    DAT_200004e4 = 0x32;
  }
  return;
}



/* ==== 08009500 FUN_08009500 ==== */

void FUN_08009500(void)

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
    uVar1 = FUN_0800343a((&DAT_2000235c)[uVar3] * 4 + (uint)(ushort)(&DAT_20002260)[uVar3] * 10,5);
    (&DAT_2000235c)[uVar3] = uVar1;
  }
  DAT_200004e8 = 0;
  DAT_200004ec = 50000;
  for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
    if (DAT_200004e8 < (uint)(&DAT_2000235c)[uVar3]) {
      DAT_200004e8 = (&DAT_2000235c)[uVar3];
      DAT_200004f0 = (undefined1)uVar3;
    }
    if ((uint)(&DAT_2000235c)[uVar3] < DAT_200004ec) {
      DAT_200004ec = (&DAT_2000235c)[uVar3];
    }
  }
  uVar3 = DAT_200004f4 + 1;
  if (DAT_200004f4 < 2) {
    iVar4 = 0;
    DAT_200004f4 = uVar3;
    for (uVar2 = 0; uVar2 < 0x14; uVar2 = uVar2 + 1 & 0xff) {
      (&DAT_2000235c)[uVar2] = (uint)(ushort)(&DAT_20002260)[uVar2];
      iVar4 = (&DAT_2000235c)[uVar2] + iVar4;
    }
    DAT_2000045e = FUN_0800344e(iVar4,0x14);
    DAT_200004f8 = 0xffffffff;
    DAT_200004fc = -1;
    local_10 = 0xffffffff;
    DAT_20000462 = DAT_200004f0;
    DAT_20000460 = DAT_2000045e;
  }
  else {
    DAT_200004f4 = uVar3;
    FUN_0800343a(uVar3,0x19);
    if (extraout_r1 < 0x10) {
      DAT_200004f8 = 0;
      DAT_200004fc = 0;
      DAT_20000500 = 0;
      if (((DAT_200004e4 < DAT_200004e8 - DAT_200004ec) && (DAT_200004e0 < DAT_200004e8)) &&
         ((int)((int)((uint)DAT_200016e7 << 0x18) >> 0x10 | (uint)DAT_200016e6) < 1)) {
        iVar4 = FUN_0800343a(DAT_20000464 * 10,0x14);
        for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xffff) {
          if ((iVar4 + DAT_200004e8 >> 1 < (uint)(&DAT_2000235c)[uVar3]) && (DAT_200004e0 < (uint)(&DAT_2000235c)[uVar3])) {
            DAT_200004f8 = DAT_200004f8 | 1 << (uVar3 & 0xff);
          }
        }
      }
      DAT_200004d8 = 0;
      DAT_200004dc = 0;
      DAT_2000045e = (undefined2)DAT_200004e8;
      DAT_20000460 = (undefined2)DAT_200004ec;
      DAT_20000462 = DAT_200004f0;
    }
    else {
      local_10 = CONCAT31(CONCAT21(CONCAT11((undefined1)DAT_200004f8,(char)((DAT_200004f8 & 0xfc0) >> 6)),(char)((DAT_200004f8 & 0x3f000) >> 0xc)),
                          (char)((DAT_200004f8 & 0xfc0000) >> 0x12)) & 0x3fffffff;
      DAT_200004d8 = DAT_200004f8;
      if (((DAT_200004f8 == 0) && (DAT_200004fc == 0)) || (FUN_0800343a(DAT_200004f4,0x19), extraout_r1_00 < 0x14)) {
        DAT_2000045e = (undefined2)DAT_200004e8;
        DAT_20000460 = (undefined2)DAT_200004ec;
        DAT_20000462 = DAT_200004f0;
      }
    }
  }
  if (((DAT_200004f4 & 3) == 0) &&
     ((((FUN_0800a1c8(), (local_10 & 0xff) != (DAT_20002319 & 0x3f) || (local_10._1_1_ != (DAT_20002311 & 0x3f))) ||
       (local_10._2_1_ != (DAT_20002309 & 0x3f))) || (local_10._3_1_ != (DAT_20002301 & 0x3f))))) {
    DAT_200022c1 = DAT_200022c1 & 0xc0 | local_10._3_1_ & 0x3f;
    DAT_200022c9 = local_10._2_1_ & 0x3f | DAT_200022c9 & 0xc0;
    DAT_200022d1 = local_10._1_1_ & 0x3f | DAT_200022d1 & 0xc0;
    DAT_200022d9 = DAT_200022d9 & 0xc0 | (byte)local_10 & 0x3f;
    FUN_08009c50(0);
  }
  return;
}



/* ==== 08009c50 FUN_08009c50 ==== */

void FUN_08009c50(int param_1)

{
  FUN_0800e198(0,&DAT_200022c0);
  while (DAT_200006bc != 0) {
    FUN_0800d3e6(10);
  }
  FUN_0800e198(1,&DAT_200022e0);
  while (DAT_200006bc != 0) {
    FUN_0800d3e6(10);
  }
  if (param_1 != 0) {
    DAT_20002350 = (undefined1)param_1;
  }
  return;
}



/* ==== 08009c9c FUN_08009c9c ==== */

void FUN_08009c9c(byte param_1)

{
  DAT_20000479 = param_1 | 0x80;
  return;
}



/* ==== 08009cac FUN_08009cac ==== */

void FUN_08009cac(byte param_1)

{
  DAT_2000047a = param_1 | 0x80;
  return;
}



/* ==== 08009cbc FUN_08009cbc ==== */

void FUN_08009cbc(void)

{
  FUN_08003150(&DAT_200022c0,&DAT_20000498,0x40);
  return;
}



/* ==== 08009cd4 FUN_08009cd4 ==== */

bool FUN_08009cd4(void)

{
  return ((byte)DAT_20002240 & 1) != 0;
}



/* ==== 08009cec FUN_08009cec ==== */

bool FUN_08009cec(void)

{
  return ((byte)DAT_20002240 & 3) >> 1 != 0;
}



/* ==== 08009d04 FUN_08009d04 ==== */

undefined4 FUN_08009d04(void)

{
  undefined4 uVar1;
  
  if ((((byte)DAT_20002240 & 0x7f) >> 6 == 0) && (((byte)DAT_20002240 & 7) >> 2 == 0)) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



/* ==== 08009d28 FUN_08009d28 ==== */

undefined4 FUN_08009d28(void)

{
  undefined4 uVar1;
  
  if (((DAT_20002353 == '\0') && (DAT_20002354 == '\0')) && (DAT_20002355 == '\0')) {
    DAT_20002356 = DAT_20002355;
  }
  if (((DAT_20002357 < 10) || (DAT_20002358 < 10)) || (DAT_20002356 == '\x01')) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 08009d68 FUN_08009d68 ==== */

bool FUN_08009d68(void)

{
  return ((byte)DAT_20002240 & 0xf) >> 3 != 0;
}



/* ==== 08009d80 FUN_08009d80 ==== */

bool FUN_08009d80(undefined1 param_1)

{
  DAT_20000470 = param_1;
  return DAT_2000045c == '\b';
}



/* ==== 08009da0 FUN_08009da0 ==== */

bool FUN_08009da0(undefined1 param_1)

{
  DAT_20000471 = param_1;
  return DAT_2000045c == '\x05';
}



/* ==== 08009dc0 FUN_08009dc0 ==== */

void FUN_08009dc0(byte param_1)

{
  DAT_200022c0 = DAT_200022c0 & 0xfe | param_1 & 1;
  FUN_0800e198(0);
  while (DAT_200006bc != 0) {
    FUN_0800d3e6(10);
  }
  return;
}



/* ==== 08009df8 FUN_08009df8 ==== */

void FUN_08009df8(void)

{
  FUN_0800df84();
  while (DAT_200006bc != 0) {
    FUN_0800d3e6(10);
  }
  DAT_20002355 = 0;
  DAT_20002354 = 0;
  DAT_20002356 = 0;
  return;
}



/* ==== 08009e20 FUN_08009e20 ==== */

void FUN_08009e20(void)

{
  return;
}



/* ==== 08009e24 FUN_08009e24 ==== */

void FUN_08009e24(void)

{
  DAT_20000477 = 1;
  return;
}



/* ==== 08009e30 FUN_08009e30 ==== */

void FUN_08009e30(void)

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
  
  uVar2 = DAT_200021c4;
  uVar1 = DAT_200021c0;
  local_20._2_2_ = (ushort)((uint)DAT_200021c0 >> 0x10);
  uVar5 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
  local_20._0_2_ = (undefined2)uVar1;
  local_20 = CONCAT22(uVar5,(undefined2)local_20);
  local_1c._0_2_ = (ushort)uVar2;
  iVar7 = FUN_0800344e((short)((ushort)local_1c >> 8 | (ushort)local_1c << 8) * 0x239b,1000);
  uVar5 = FUN_0800344e(iVar7,10);
  uVar3 = DAT_200021cc;
  uVar1 = DAT_200021c8;
  local_1c = CONCAT22((short)((uint)uVar2 >> 0x10),uVar5);
  DAT_20002240 = local_20;
  DAT_20002244 = local_1c;
  DAT_2000046c = -iVar7;
  DAT_20000468 = -iVar7;
  local_20._2_2_ = (ushort)((uint)DAT_200021c8 >> 0x10);
  uVar5 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
  uVar4 = DAT_200021d4;
  uVar2 = DAT_200021d0;
  local_20._0_2_ = (undefined2)uVar1;
  local_20 = CONCAT22(uVar5,(undefined2)local_20);
  DAT_2000224c = uVar3;
  DAT_20002248 = local_20;
  local_20._2_2_ = (ushort)((uint)DAT_200021d0 >> 0x10);
  uVar5 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
  uVar3 = DAT_200021dc;
  uVar1 = DAT_200021d8;
  local_20._0_2_ = (undefined2)uVar2;
  local_20 = CONCAT22(uVar5,(undefined2)local_20);
  DAT_20002254 = uVar4;
  DAT_20002250 = local_20;
  local_20._2_2_ = (ushort)((uint)DAT_200021d8 >> 0x10);
  uVar6 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
  local_20._0_2_ = (undefined2)uVar1;
  local_20 = CONCAT22(uVar6,(undefined2)local_20);
  DAT_2000225c = uVar3;
  DAT_20002258 = local_20;
  DAT_20000464 = (DAT_20002240 >> 0x10) + (DAT_20002248 >> 0x10) + (DAT_20002250 >> 0x10) + (uint)uVar6;
  return;
}



/* ==== 08009f78 FUN_08009f78 ==== */

void FUN_08009f78(byte param_1)

{
  DAT_200022c0 = DAT_200022c0 & 0xfd | (param_1 & 1) << 1;
  FUN_0800e198(0);
  while (DAT_200006bc != 0) {
    FUN_0800d3e6(10);
  }
  return;
}



/* ==== 08009fb0 FUN_08009fb0 ==== */

void FUN_08009fb0(undefined2 *param_1)

{
  uint uVar1;
  uint uVar2;
  undefined2 local_c;
  
  local_c = (ushort)CONCAT31((int3)DAT_200004d8,(char)(DAT_200004d8 >> 8)) & 0xff7f;
  uVar1 = DAT_200004d8 & 0x7fffff;
  uVar2 = DAT_200004d8 & 0xffffff;
  *param_1 = CONCAT11((undefined1)local_c,local_c._1_1_);
  param_1[1] = CONCAT11((char)(uVar2 >> 0x17),(char)(uVar1 >> 0xf));
  param_1[2] = 0;
  return;
}



/* ==== 0800a014 FUN_0800a014 ==== */

void FUN_0800a014(void)

{
  FUN_0800e110();
  while (DAT_200006bc != 0) {
    FUN_0800d3e6(10);
  }
  return;
}



/* ==== 0800a034 FUN_0800a034 ==== */

void FUN_0800a034(void)

{
  FUN_08009cbc();
  FUN_080078d8(1,4);
  FUN_080078d8(1,5);
  FUN_08007aa8(1,4);
  FUN_08007aa8(1,5);
  DAT_20002341 = 0x14;
  DAT_20002344 = 100;
  DAT_20002340 = 0x3c;
  DAT_20002342 = 100;
  DAT_20002346 = 100;
  DAT_20002348 = 10;
  DAT_20002357 = 0xfa;
  DAT_20002358 = 0xfa;
  FUN_080033c4(0,&DAT_2000172b);
  FUN_08006440();
  FUN_08005f40();
  DAT_2000045c = 0;
  return;
}



/* ==== 0800a0a4 FUN_0800a0a4 ==== */

void FUN_0800a0a4(void)

{
  undefined2 uVar1;
  undefined4 uVar2;
  uint uVar3;
  
  for (uVar3 = 0; uVar3 < 4; uVar3 = uVar3 + 1 & 0xff) {
    uVar2 = FUN_0800343a(((int)(uint)(ushort)(&DAT_20002220)[uVar3 * 4] >> 8 | ((ushort)(&DAT_20002220)[uVar3 * 4] & 0x7f) << 8) * 0xe3,1000);
    uVar1 = FUN_0800c1c8(uVar2);
    (&DAT_200022a0)[uVar3 * 4] = uVar1;
    *(short *)(&DAT_2000168b + uVar3 * 2) = ((&DAT_200022a0)[uVar3 * 4] + 0x111) * 10;
    uVar1 = (&DAT_200022a0)[uVar3 * 4];
    (&DAT_2000164c)[uVar3 * 2] = (char)uVar1;
    (&DAT_2000164d)[uVar3 * 2] = (char)((ushort)uVar1 >> 8);
    uVar2 = FUN_0800343a(((int)(uint)(ushort)(&DAT_20002222)[uVar3 * 4] >> 8 | ((ushort)(&DAT_20002222)[uVar3 * 4] & 0x7f) << 8) * 0xe3,1000);
    uVar1 = FUN_0800c1c8(uVar2);
    (&DAT_200022a2)[uVar3 * 4] = uVar1;
  }
  uVar1 = FUN_0800344e(DAT_20000468,10);
  DAT_2000169f = (undefined1)uVar1;
  DAT_200016a0 = (undefined1)((ushort)uVar1 >> 8);
  uVar1 = FUN_0800343a(DAT_20000464,10);
  DAT_200016a1 = (char)uVar1;
  DAT_200016a2 = (char)((ushort)uVar1 >> 8);
  DAT_200016cf = (byte)((((byte)DAT_20002240 & 3) >> 1) << 2) | ((byte)DAT_20002240 & 1) << 1 | DAT_200016cf & 0xf9;
  return;
}



/* ==== 0800a1c8 FUN_0800a1c8 ==== */

void FUN_0800a1c8(void)

{
  FUN_0800a2ac(0);
  return;
}



/* ==== 0800a1d4 FUN_0800a1d4 ==== */

void FUN_0800a1d4(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    FUN_0800e074(3);
    while (DAT_200006bc != 0) {
      FUN_0800d3e6(10);
    }
    iVar1 = FUN_0800e00c(&DAT_200021e0);
    if (iVar1 != 0) {
      DAT_20002357 = 0xfa;
      DAT_20002358 = 0xfa;
    }
  }
  else if (param_1 == 1) {
    FUN_0800e074(4);
    while (DAT_200006bc != 0) {
      FUN_0800d3e6(10);
    }
    iVar1 = FUN_0800e00c(&DAT_20002200);
    if (iVar1 != 0) {
      DAT_20002357 = 0xfa;
      DAT_20002358 = 0xfa;
    }
  }
  return;
}



/* ==== 0800a250 FUN_0800a250 ==== */

void FUN_0800a250(void)

{
  int iVar1;
  
  FUN_0800e074(2);
  while (DAT_200006bc != 0) {
    FUN_0800d3e6(10);
  }
  iVar1 = FUN_0800e00c(&DAT_200021c0);
  FUN_08009e30(0);
  FUN_08005f5c(DAT_2000046c,DAT_20000464);
  if (iVar1 != 0) {
    DAT_20002357 = 0xfa;
    DAT_20002358 = 0xfa;
  }
  return;
}



/* ==== 0800a2ac FUN_0800a2ac ==== */

void FUN_0800a2ac(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    FUN_0800e074(6);
    while (DAT_200006bc != 0) {
      FUN_0800d3e6(10);
    }
    iVar1 = FUN_0800e00c(&DAT_20002300);
    if (iVar1 != 0) {
      DAT_20002357 = 0xfa;
      DAT_20002358 = 0xfa;
    }
  }
  else {
    FUN_0800e074(7);
    while (DAT_200006bc != 0) {
      FUN_0800d3e6(10);
    }
    iVar1 = FUN_0800e00c(&DAT_20002320);
    if (iVar1 != 0) {
      DAT_20002357 = 0xfa;
      DAT_20002358 = 0xfa;
    }
  }
  return;
}



/* ==== 0800a320 FUN_0800a320 ==== */

void FUN_0800a320(void)

{
  int iVar1;
  
  FUN_0800e074(5);
  while (DAT_200006bc != 0) {
    FUN_0800d3e6(10);
  }
  iVar1 = FUN_0800e00c(&DAT_20002220);
  if (iVar1 != 0) {
    DAT_20002357 = 0xfa;
    DAT_20002358 = 0xfa;
  }
  return;
}



/* ==== 0800a360 FUN_0800a360 ==== */

void FUN_0800a360(void)

{
  DAT_20002355 = 0;
  DAT_20002354 = 0;
  DAT_20002356 = 0;
  return;
}



/* ==== 0800a370 FUN_0800a370 ==== */

void FUN_0800a370(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int extraout_r1;
  
                    /* WARNING: Switch is manually overridden */
  switch(DAT_2000045c) {
  case 0:
    FUN_08007aa8(1,4,param_3,DAT_2000045c,param_4);
    DAT_2000045c = 1;
    break;
  case 1:
    FUN_080078ac(1,4);
    uVar2 = FUN_080033a2(&DAT_2000172b);
    if (10 < uVar2) {
      DAT_2000045c = 2;
    }
    break;
  default:
    FUN_08007aa8(1,4,param_3,DAT_2000045c,param_4);
    DAT_20000476 = '\x01';
    if (DAT_20000478 == '\0') {
      DAT_20000477 = '\x01';
    }
    else {
      FUN_08009e20();
    }
    DAT_2000047b = '\x01';
    DAT_2000045c = 4;
    break;
  case 4:
    FUN_0800a250();
    if (DAT_20000475 != '\0') {
      FUN_0800a360();
      DAT_20000475 = '\0';
    }
    if (DAT_20000476 != '\0') {
      FUN_08009c50(6);
      FUN_08009100(6);
      FUN_08009334(6);
      DAT_20000476 = '\0';
      DAT_2000047b = '\x01';
      FUN_08008cb0();
    }
    if (DAT_20000477 != '\0') {
      FUN_08009df8();
      DAT_20000477 = '\0';
      FUN_08008cb0();
    }
    if (DAT_20000479 == 0) {
      if (DAT_2000047a != 0) {
        FUN_08009f78(DAT_2000047a & 1);
        DAT_2000047a = 0;
        FUN_08008cb0();
      }
    }
    else {
      FUN_08009dc0(DAT_20000479 & 1);
      DAT_20000479 = 0;
      DAT_2000047b = '\x01';
      FUN_08008cb0();
    }
    if (DAT_2000047b == '\0') {
      uVar3 = FUN_080033a2(&DAT_2000172b);
      FUN_0800343a(uVar3,5);
      if (extraout_r1 == 0) {
        FUN_0800a1d4(0);
      }
      else if (extraout_r1 == 1) {
        FUN_0800a1d4(1);
      }
      else if (extraout_r1 == 2) {
        FUN_0800a320(0);
      }
      else {
        FUN_0800a800(0);
        DAT_2000047c = '\x01';
        if (DAT_20002350 == '\0') {
          FUN_08009500();
        }
      }
    }
    else {
      FUN_0800a2ac(0);
      FUN_0800a2ac(1);
      DAT_2000047b = '\0';
      if (DAT_20002350 != '\0') {
        DAT_20002350 = DAT_20002350 + -1;
        iVar4 = func_0x0800981c();
        if (iVar4 == 0) {
          if (DAT_20002350 == '\0') {
            DAT_20002353 = 1;
            DAT_20002356 = 1;
          }
          else {
            FUN_08009c50(0);
            DAT_2000047b = '\x01';
          }
        }
        else {
          DAT_20002353 = 0;
          DAT_20002350 = '\0';
        }
      }
      if (DAT_20002351 != '\0') {
        DAT_20002351 = DAT_20002351 + -1;
        iVar4 = FUN_08009088();
        if (iVar4 == 0) {
          if (DAT_20002351 == '\0') {
            DAT_20002354 = 1;
            DAT_20002356 = 1;
          }
          else {
            FUN_08009100(0);
            DAT_2000047b = '\x01';
          }
        }
        else {
          DAT_20002354 = 0;
          DAT_20002351 = '\0';
        }
      }
      if (DAT_20002352 != '\0') {
        DAT_20002352 = DAT_20002352 + -1;
        iVar4 = FUN_080092e8();
        if (iVar4 == 0) {
          if (DAT_20002352 == '\0') {
            DAT_20002355 = 1;
            DAT_20002356 = 1;
          }
          else {
            FUN_08009334(0);
            DAT_2000047b = '\x01';
          }
        }
        else {
          DAT_20002355 = 0;
          DAT_20002352 = '\0';
        }
      }
    }
    if ('\0' < DAT_20000471) {
      DAT_2000045c = 5;
    }
    if ('\0' < DAT_20000470) {
      FUN_080090dc(5,500,0x14);
      DAT_2000045c = 5;
    }
    break;
  case 5:
    FUN_0800a2ac(0);
    if (DAT_20000471 < '\x01') {
      DAT_2000045c = 2;
    }
    else {
      DAT_20000471 = DAT_20000471 + -1;
      FUN_0800944c();
      DAT_20000471 = '\0';
    }
    if ('\0' < DAT_20000470) {
      FUN_0800944c();
      DAT_2000045c = 6;
    }
    break;
  case 6:
    FUN_0800a2ac(1);
    if (DAT_20002351 != '\0') {
      DAT_20002351 = DAT_20002351 + -1;
      iVar4 = FUN_08009088();
      if (iVar4 == 0) {
        if (DAT_20002351 == '\0') {
          DAT_20002354 = 1;
          DAT_20002356 = 1;
        }
        else {
          FUN_08009100(0);
        }
      }
      else {
        DAT_20002354 = 0;
        DAT_20002351 = '\0';
      }
    }
    if (DAT_20002351 == '\0') {
      DAT_2000045c = 7;
    }
    else if (DAT_20000470 < '\x01') {
      DAT_2000045c = 2;
    }
    else {
      DAT_20000470 = DAT_20000470 + -1;
    }
    break;
  case 7:
    cVar1 = FUN_0800a014();
    if (cVar1 == '\0') {
      DAT_2000045c = 8;
    }
    else if (DAT_20000470 < '\x01') {
      DAT_2000045c = 2;
    }
    else {
      DAT_20000470 = DAT_20000470 + -1;
    }
    break;
  case 8:
    FUN_0800a250();
    FUN_080078ac(1,4);
    if (DAT_20000470 < '\x01') {
      DAT_2000045c = 2;
    }
    else {
      DAT_20000470 = DAT_20000470 + -1;
    }
    break;
  case 9:
  }
  if (DAT_2000047c != '\0') {
    FUN_0800a0a4();
    DAT_2000047c = '\0';
  }
  if (DAT_20002357 != '\0') {
    DAT_20002357 = DAT_20002357 + -1;
  }
  if (DAT_20002358 != '\0') {
    DAT_20002358 = DAT_20002358 + -1;
  }
  iVar4 = FUN_080033a2(&DAT_2000172b);
  FUN_080033c4(iVar4 + 1,&DAT_2000172b);
  return;
}



/* ==== 0800a788 FUN_0800a788 ==== */

undefined4 FUN_0800a788(void)

{
  DAT_20000478 = (undefined1)(((byte)DAT_20002240 & 0xf) >> 3);
  FUN_080078d8(1,4,5);
  FUN_080078d8(1,5);
  FUN_080078ac(1,4);
  FUN_080042f4();
  return 1;
}



/* ==== 0800a7c4 FUN_0800a7c4 ==== */

undefined4 FUN_0800a7c4(void)

{
  DAT_20000478 = (undefined1)(((byte)DAT_20002240 & 0xf) >> 3);
  FUN_080078d8(1,4,5);
  FUN_080078d8(1,5);
  FUN_080078ac(1,4);
  FUN_080042f4();
  return 1;
}



/* ==== 0800a800 FUN_0800a800 ==== */

void FUN_0800a800(void)

{
  undefined2 uVar1;
  uint uVar2;
  
  for (uVar2 = 0; uVar2 < 0x18; uVar2 = uVar2 + 1 & 0xff) {
    uVar1 = FUN_0800343a(((int)(uint)*(ushort *)(&DAT_200021e0 + (uint)(byte)(&DAT_080100e0)[uVar2] * 2) >> 8 |
                         (*(ushort *)(&DAT_200021e0 + (uint)(byte)(&DAT_080100e0)[uVar2] * 2) & 0x7f) << 8) * 0xb7,1000);
    (&DAT_20002260)[uVar2] = uVar1;
  }
  return;
}



/* ==== 0800a84c FUN_0800a84c ==== */

void FUN_0800a84c(void)

{
  FUN_080078d8(1,4);
  FUN_080078d8(1,5);
  FUN_08007aa8(1,4);
  FUN_08007aa8(1,5);
  DAT_20002341 = 0x14;
  DAT_20002344 = 100;
  DAT_20002340 = 0x3c;
  DAT_20002342 = 100;
  DAT_20002346 = 100;
  DAT_20002348 = 10;
  DAT_20002357 = 0xfa;
  DAT_20002358 = 0xfa;
  FUN_080033c4(0,&DAT_2000172b);
  FUN_08006440();
  FUN_08005f40();
  FUN_08009d80(0);
  DAT_2000045c = 3;
  return;
}



/* ==== 0800a8c0 FUN_0800a8c0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800a8c0(void)

{
  undefined1 *puVar1;
  uint uVar2;
  
  if (_DAT_08020000 != -1) {
    puVar1 = &DAT_08020000;
    for (uVar2 = 0; uVar2 < 2; uVar2 = uVar2 + 1) {
      FUN_0800fb3e(puVar1);
      puVar1 = puVar1 + 0x200;
    }
  }
  return;
}



/* ==== 0800a8f0 FUN_0800a8f0 ==== */

void FUN_0800a8f0(undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4,undefined1 param_5,undefined1 param_6)

{
  DAT_2000042c = param_1;
  DAT_2000042b = param_2;
  DAT_2000042a = param_3;
  DAT_20000428 = param_4;
  DAT_20000427 = param_5;
  DAT_20000426 = param_6;
  DAT_2000043d = 1;
  return;
}



/* ==== 0800a918 FUN_0800a918 ==== */

void FUN_0800a918(void)

{
  if (DAT_2000043d != '\0') {
    DAT_2000043d = '\0';
    FUN_0800daec();
    FUN_0800401c(&DAT_2000042d);
  }
  FUN_08003fc8(&DAT_20001e24);
  FUN_0800da18();
  return;
}



/* ==== 0800a94c FUN_0800a94c ==== */

void FUN_0800a94c(void)

{
  uint uVar1;
  
  DAT_20001f78 = 1;
  DAT_20001f79 = 0;
  DAT_20001f7a = 100;
  DAT_20001f7b = 0;
  DAT_20001f7c = 200;
  DAT_20001f7d = 0;
  DAT_20001f7e = 0x2c;
  DAT_20001f7f = 1;
  DAT_20001f80 = 0xe8;
  DAT_20001f81 = 3;
  DAT_20001f82 = 0xf0;
  DAT_20001f83 = 0x3c;
  DAT_20001f84 = 10;
  DAT_20001f85 = 0;
  DAT_20001f86 = 0x14;
  DAT_20001f87 = 0;
  DAT_20001f88 = 0x1e;
  DAT_20001f89 = 0;
  DAT_20001f8a = 200;
  DAT_20001f8b = 0;
  FUN_080033c4(0x1e240,&DAT_20001f8c);
  for (uVar1 = 0; uVar1 < 0x14; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_20001f60)[uVar1] = s_KSSCA302220308____200003dc[uVar1];
  }
  return;
}



/* ==== 0800a9e0 FUN_0800a9e0 ==== */

undefined4 FUN_0800a9e0(undefined2 *param_1,char *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  ushort uVar4;
  
  uVar4 = 0;
  if (*param_2 == '~') {
    uVar2 = FUN_0800c06c(param_2 + 9);
    if ((~(((int)uVar2 >> 8 & 0xfU) + ((int)(uVar2 & 0xff) >> 4) + (uVar2 & 0xf)) + 1 & 0xf) == (int)uVar2 >> 0xc) {
      uVar2 = uVar2 & 0xfff;
      if (uVar2 + 0x12 < 0xfb) {
        for (uVar3 = 0; uVar3 < uVar2 + 0xc; uVar3 = uVar3 + 1 & 0xff) {
          uVar4 = (byte)param_2[uVar3 + 1] + uVar4;
        }
        uVar3 = FUN_0800c06c(param_2 + uVar2 + 0xd);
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



/* ==== 0800aa98 FUN_0800aa98 ==== */

undefined4 FUN_0800aa98(void)

{
  short sVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 1;
  if ((DAT_200016d1 & 0x20) != 0) {
    iVar4 = 5;
  }
  uVar3 = (int)((uint)DAT_20001702 << 0x18) >> 0x10 | (uint)DAT_20001701;
  iVar4 = ((uint)CONCAT11(DAT_20001f11,DAT_20001f10) + iVar4) * 0xf0 + 100;
  if (iVar4 < (int)uVar3) {
    DAT_200016fe = '\x01';
  }
  if ((((((int)((int)((uint)DAT_20001700 << 0x18) >> 0x10 | (uint)DAT_200016ff) < 1) && ((int)uVar3 <= iVar4)) ||
       (0 < (int)((int)((uint)DAT_200016e7 << 0x18) >> 0x10 | (uint)DAT_200016e6))) ||
      ((uVar3 = FUN_080078c0(2,5), (uVar3 & 0x20) != 0 || (DAT_20000468 < -499)))) || (499 < DAT_20000468)) {
    uVar3 = FUN_080078c0(0,3);
    if (((((~(uVar3 >> 3) & 1) == 0) && (uVar3 = FUN_080078c0(2,10), (~(uVar3 >> 10) & 1) == 0)) &&
        ((DAT_2000172f < 0x65 && (((uVar3 = FUN_080078c0(2,5), (uVar3 & 0x20) == 0 && (-0x1f5 < DAT_20000468)) && (DAT_20000468 < 0x1f5)))))) &&
       ((CONCAT11(DAT_2000170b,DAT_2000170a) == 0 && ((int)((int)((uint)DAT_200016e7 << 0x18) >> 0x10 | (uint)DAT_200016e6) < 1)))) {
      if ((0 < (int)((int)((uint)DAT_20001706 << 0x18) >> 0x10 | (uint)DAT_20001705)) &&
         ((int)((int)((uint)DAT_20001706 << 0x18) >> 0x10 | (uint)DAT_20001705) < 5)) {
        if (3 < (int)((int)((uint)DAT_20001708 << 0x18) >> 0x10 | (uint)DAT_20001707)) {
          DAT_200016fe = '\x01';
        }
        if (CONCAT11(DAT_20001704,DAT_20001703) < 0xf0) {
          DAT_20001703 = 0xf0;
          DAT_20001704 = 0;
        }
      }
    }
    else {
      DAT_20001705 = 0;
      DAT_20001706 = 0;
      DAT_20001707 = 0;
      DAT_20001708 = 0;
      DAT_20001703 = 0;
      DAT_20001704 = 0;
    }
  }
  else if (CONCAT11(DAT_20001704,DAT_20001703) < 0xf0) {
    DAT_20001703 = 0xf0;
    DAT_20001704 = 0;
  }
  if (CONCAT11(DAT_20001704,DAT_20001703) < 0xf2) {
    if (CONCAT11(DAT_20001704,DAT_20001703) == 0xf1) {
      FUN_0800b7c4(0x31);
    }
    uVar3 = CONCAT11(DAT_20001704,DAT_20001703) + 1 & 0xffff;
    DAT_20001703 = (undefined1)uVar3;
    DAT_20001704 = (undefined1)(uVar3 >> 8);
  }
  else {
    if (DAT_200016fe != '\0') {
      if (DAT_200016ec == '\0') {
        DAT_20001731 = 100;
        DAT_20001732 = 0;
        iVar4 = FUN_08009d80(0x14);
        sVar1 = CONCAT11(DAT_20001706,DAT_20001705);
        if (iVar4 == 0) {
          uVar2 = 0;
        }
        else {
          uVar2 = 5;
          sVar1 = CONCAT11(DAT_20001706,DAT_20001705);
        }
      }
      else {
        FUN_08009cac(0);
        DAT_20001703 = 0xf0;
        DAT_20001704 = 0;
        uVar2 = 0;
        sVar1 = CONCAT11(DAT_20001706,DAT_20001705);
      }
      goto LAB_0800ac84;
    }
    iVar4 = FUN_08009da0(0x14);
    if (iVar4 != 0) {
      uVar2 = 4;
      sVar1 = CONCAT11(DAT_20001706,DAT_20001705);
      goto LAB_0800ac84;
    }
  }
  sVar1 = CONCAT11(DAT_20001706,DAT_20001705);
  if ((int)((int)((uint)DAT_20001706 << 0x18) >> 0x10 | (uint)DAT_20001705) < 0x65) {
    if (0 < (int)((int)((uint)DAT_20001706 << 0x18) >> 0x10 | (uint)DAT_20001705)) {
      sVar1 = ((ushort)(((uint)DAT_20001706 << 0x18) >> 0x10) | (ushort)DAT_20001705) - 1;
    }
  }
  else {
    sVar1 = 100;
  }
  uVar2 = 0;
LAB_0800ac84:
  DAT_20001706 = (byte)((ushort)sVar1 >> 8);
  DAT_20001705 = (byte)sVar1;
  return uVar2;
}



/* ==== 0800ad28 FUN_0800ad28 ==== */

undefined4 FUN_0800ad28(void)

{
  undefined4 uVar1;
  
  if ((DAT_200016cd & 0xf5) == 0) {
    if (DAT_200016ce == '\0') {
      if ((DAT_200016d1 & 0x33) == 0) {
        if ((DAT_200016db & 0x30) == 0) {
          if ((DAT_200016dc & 0x7f) == 0) {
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



/* ==== 0800ad84 FUN_0800ad84 ==== */

undefined4 FUN_0800ad84(void)

{
  undefined4 uVar1;
  
  if ((DAT_200016cd & 0xf5) == 0) {
    if (DAT_200016ce == '\0') {
      if ((DAT_200016d1 & 0x33) == 0) {
        if ((DAT_200016db & 0x35) == 0) {
          if ((DAT_200016dc & 0x7f) == 0) {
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



/* ==== 0800ade0 FUN_0800ade0 ==== */

/* WARNING: Removing unreachable block (ram,0x0800ae10) */
/* WARNING: Removing unreachable block (ram,0x0800ae18) */
/* WARNING: Removing unreachable block (ram,0x0800ae08) */

undefined4 FUN_0800ade0(void)

{
  undefined4 uVar1;
  
  if ((DAT_200016cd & 0xe0) == 0) {
    if ((DAT_200016ce & 10) == 0) {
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



/* ==== 0800ae24 FUN_0800ae24 ==== */

undefined4 FUN_0800ae24(void)

{
  undefined4 uVar1;
  
  if ((DAT_200016cd & 0xea) == 0) {
    if ((DAT_200016ce & 0x7b) == 0) {
      if ((DAT_200016d1 & 0x73) == 0) {
        if ((DAT_200016db & 0x2a) == 0) {
          if ((DAT_200016dc & 0x7f) == 0) {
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



/* ==== 0800ae84 FUN_0800ae84 ==== */

void FUN_0800ae84(void)

{
  DAT_20001f3c = 0x1e;
  DAT_20001f3d = 0;
  DAT_20001f3e = 0x18;
  DAT_20001f3f = 4;
  DAT_20001f40 = 0x16;
  DAT_20001f41 = 0;
  DAT_20001f42 = 0;
  DAT_20001f43 = 0;
  DAT_20001f44 = 0x18;
  DAT_20001f45 = 5;
  DAT_20001f46 = 1;
  DAT_20001f47 = 1;
  DAT_20001f48 = 1;
  DAT_20001f49 = 1;
  DAT_20001f4a = 0;
  DAT_20001f4b = 0;
  DAT_20001f4c = 0;
  DAT_20001f4d = 0;
  DAT_20001f4e = 1;
  DAT_20001f76 = 1;
  DAT_20001f77 = 0;
  return;
}



/* ==== 0800aed4 FUN_0800aed4 ==== */

void FUN_0800aed4(void)

{
  int iVar1;
  uint uVar2;
  
  DAT_200016ec = FUN_08009cec();
  DAT_200016ed = FUN_08009cd4();
  if (DAT_200016ec == '\0') {
    if ((DAT_200016f8 < 0xb) || (DAT_200016f9 != 0)) {
      iVar1 = FUN_0800ae24();
      if ((iVar1 == 1) && (DAT_200016f9 == 0)) {
        if (DAT_200016f4 == '\0') {
          FUN_08009cac(1);
          DAT_200016f4 = '\x06';
        }
        else {
          DAT_200016f4 = DAT_200016f4 + -1;
        }
      }
      else {
        DAT_200016f4 = '\x06';
        if (((DAT_200016f9 == 0) && (DAT_200016fc < 10)) && (0xef < DAT_200016fd)) {
          if ((DAT_200016fb == '\x01') && (DAT_200016eb == '\0')) {
            FUN_0800eeb8();
            FUN_08009e24();
            DAT_200016fc = DAT_200016fc + 1;
          }
          DAT_200016fb = DAT_200016eb;
        }
        if ((DAT_200016eb != '\0') && (DAT_200016fb = '\x01', 200 < DAT_200016fd)) {
          DAT_200016fd = 200;
        }
        if (DAT_200016fd < 0xf1) {
          DAT_200016fd = DAT_200016fd + 1;
        }
      }
    }
    else if (DAT_200016f4 == '\0') {
      FUN_08009cac(1);
      DAT_200016f4 = '\x06';
    }
    else {
      DAT_200016f4 = DAT_200016f4 + -1;
    }
    DAT_200016f5 = '\x06';
    if (CONCAT11(DAT_20001732,DAT_20001731) != 0) {
      if ((DAT_200016cd & 0x7f) >> 6 != 0) {
        DAT_20001731 = 100;
        DAT_20001732 = 0;
      }
      if (CONCAT11(DAT_20001732,DAT_20001731) < 100) {
        uVar2 = CONCAT11(DAT_20001732,DAT_20001731) + 2 & 0xffff;
        DAT_20001731 = (undefined1)uVar2;
        DAT_20001732 = (undefined1)(uVar2 >> 8);
      }
    }
  }
  else {
    if ((((int)((int)((uint)DAT_200016e7 << 0x18) >> 0x10 | (uint)DAT_200016e6) < 1) && (10 < DAT_200016f9)) && (DAT_200016f8 == 0)) {
      if (DAT_200016f5 == '\0') {
        FUN_08009cac(0);
        DAT_200016f5 = '\x06';
      }
      else {
        DAT_200016f5 = DAT_200016f5 + -1;
      }
    }
    else if ((((int)((int)((uint)DAT_200016e7 << 0x18) >> 0x10 | (uint)DAT_200016e6) < 1) && (iVar1 = FUN_0800ade0(), iVar1 == 0)) &&
            (DAT_200016f8 == 0)) {
      if (DAT_200016f5 == '\0') {
        FUN_08009cac(0);
        DAT_200016f5 = '\x06';
      }
      else {
        DAT_200016f5 = DAT_200016f5 + -1;
      }
    }
    else {
      DAT_200016f5 = '\x06';
    }
    if ((CONCAT11(DAT_20001732,DAT_20001731) != 0) && ((DAT_200016cd & 0x7f) >> 6 == 0)) {
      if (CONCAT11(DAT_20001732,DAT_20001731) == 1) {
        FUN_080090dc(DAT_20001ea4,(uint)DAT_20001ea6 * 0x19,(DAT_20001ed8 & 0x7f) << 1,(uint)DAT_20001eda * 100);
      }
      uVar2 = CONCAT11(DAT_20001732,DAT_20001731) - 1 & 0xffff;
      DAT_20001731 = (undefined1)uVar2;
      DAT_20001732 = (undefined1)(uVar2 >> 8);
    }
    DAT_200016f4 = '\x18';
    DAT_200016fd = 0;
  }
  if (DAT_200016ed != '\0') {
    if ((DAT_200016f7 < 0xb) || (DAT_200016f6 != 0)) {
      iVar1 = FUN_0800ad28();
      if (((iVar1 == 0) || (0x17 < CONCAT11(DAT_200016f3,DAT_200016f2))) && (DAT_200016f6 == 0)) {
        if (DAT_200016f1 == '\0') {
          FUN_08009c9c(0);
          FUN_0800b7c4(10);
          DAT_200016f1 = '\x06';
        }
        else {
          DAT_200016f1 = DAT_200016f1 + -1;
        }
      }
      else {
        DAT_200016f1 = '\x12';
        DAT_200016cf = (DAT_200016cf & 0xdf) + 0x20;
      }
    }
    else if (DAT_200016f1 == '\0') {
      FUN_08009c9c(0);
      FUN_0800b7c4(10);
      DAT_200016f1 = '\x06';
    }
    else {
      DAT_200016f1 = DAT_200016f1 + -1;
    }
    if (DAT_20000468 < 100) {
      if (CONCAT11(DAT_200016f3,DAT_200016f2) < 0x54) {
        uVar2 = CONCAT11(DAT_200016f3,DAT_200016f2) + 0x3c & 0xffff;
        DAT_200016f2 = (undefined1)uVar2;
        DAT_200016f3 = (undefined1)(uVar2 >> 8);
      }
    }
    else if (DAT_20000468 < 200) {
      if (CONCAT11(DAT_200016f3,DAT_200016f2) < 0x22) {
        uVar2 = CONCAT11(DAT_200016f3,DAT_200016f2) + 10 & 0xffff;
        DAT_200016f2 = (undefined1)uVar2;
        DAT_200016f3 = (undefined1)(uVar2 >> 8);
      }
    }
    else if (DAT_20000468 < 300) {
      if (CONCAT11(DAT_200016f3,DAT_200016f2) < 0x18) {
        uVar2 = CONCAT11(DAT_200016f3,DAT_200016f2) + 1 & 0xffff;
        DAT_200016f2 = (undefined1)uVar2;
        DAT_200016f3 = (undefined1)(uVar2 >> 8);
      }
    }
    else if (CONCAT11(DAT_200016f3,DAT_200016f2) < 0x19) {
      if (5 < CONCAT11(DAT_200016f3,DAT_200016f2)) {
        uVar2 = CONCAT11(DAT_200016f3,DAT_200016f2) - 3 & 0xffff;
        DAT_200016f2 = (undefined1)uVar2;
        DAT_200016f3 = (undefined1)(uVar2 >> 8);
      }
    }
    else {
      DAT_200016f2 = 0x18;
      DAT_200016f3 = 0;
    }
    DAT_200016f0 = '\0';
    DAT_200016ee = 1;
    goto LAB_0800b450;
  }
  if ((DAT_200016ee == '\0') && (DAT_200016e8 != 0)) {
    FUN_0800eeb8();
    FUN_08009e24();
    DAT_200016f8 = 1;
    DAT_200016f9 = 1;
    DAT_200016f6 = 1;
    DAT_200016f7 = 1;
    DAT_200016f0 = '\x06';
    DAT_200016fc = 0;
    DAT_20001701 = 0;
    DAT_20001702 = 0;
  }
  if ((DAT_200016ee == '\x01') && (DAT_200016e8 == 0)) {
    DAT_200016db = DAT_200016db & 0xef;
  }
  DAT_200016ee = DAT_200016e8;
  if ((DAT_200016f6 < 0xb) || (DAT_200016f7 != 0)) {
    iVar1 = FUN_0800ad84();
    if (iVar1 != 0) {
      if ('\0' < DAT_200016fa) {
        FUN_08009c9c(1);
        DAT_200016fa = '\0';
        FUN_0800b7c4(4);
        DAT_20001712 = 1;
        goto LAB_0800b41a;
      }
    }
    iVar1 = FUN_0800ad84();
    if ((iVar1 != 0) && (DAT_200016f0 == '\x05')) {
      FUN_08009c9c(1);
      FUN_0800b7c4(4);
      DAT_20001712 = 1;
    }
  }
  else {
    FUN_08009c9c(1);
    DAT_20001712 = 1;
  }
LAB_0800b41a:
  DAT_200016cf = (DAT_200016e8 & 1) << 5 | DAT_200016cf & 0xdf;
  DAT_200016f1 = '\x18';
  if (DAT_200016f0 != '\0') {
    DAT_200016f0 = DAT_200016f0 + -1;
  }
LAB_0800b450:
  if (DAT_200016f9 != 0) {
    DAT_200016f9 = DAT_200016f9 - 1;
  }
  if (DAT_200016f8 != 0) {
    DAT_200016f8 = DAT_200016f8 - 1;
  }
  if (DAT_200016f7 != 0) {
    DAT_200016f7 = DAT_200016f7 - 1;
  }
  if (DAT_200016f6 != 0) {
    DAT_200016f6 = DAT_200016f6 - 1;
  }
  return;
}



/* ==== 0800b4ac FUN_0800b4ac ==== */

void FUN_0800b4ac(void)

{
  undefined4 local_10;
  
  local_10 = 0;
  if ((((DAT_08500bf1 != '\0') || (DAT_08500bf2 != '\0')) || (DAT_08500bf3 != '\0')) || (DAT_08500bf4 != '\0')) {
    FUN_0800fc1e(&DAT_08500bf1,4,&local_10);
  }
  return;
}



/* ==== 0800b4e0 FUN_0800b4e0 ==== */

void FUN_0800b4e0(void)

{
  undefined4 local_8;
  
  local_8 = 0xaaaaaaaa;
  FUN_0800fc1e(&DAT_08500bf1,4,&local_8);
  DAT_2000282f = 1;
  return;
}



/* ==== 0800b508 FUN_0800b508 ==== */

void FUN_0800b508(void)

{
  DAT_20001e94 = 0;
  DAT_20001e96 = 0x46;
  DAT_20001e97 = 10;
  DAT_20001e98 = 0xe2;
  DAT_20001e99 = 9;
  DAT_20001e9a = 0x78;
  DAT_20001e9b = 10;
  DAT_20001e9c = 0x9e;
  DAT_20001e9d = 0xc;
  DAT_20001e9e = 2;
  DAT_20001e9f = 0xd;
  DAT_20001ea0 = 0xd6;
  DAT_20001ea1 = 0xb;
  DAT_20001ea2 = 0x14;
  DAT_20001ea4 = 100;
  DAT_20001ea5 = 0;
  DAT_20001ea6 = 1;
  DAT_20001ea8 = 1;
  DAT_20001eaa = 0xde;
  DAT_20001eab = 0xd;
  DAT_20001eac = 0xfc;
  DAT_20001ead = 0xd;
  DAT_20001eae = 0x34;
  DAT_20001eaf = 0xd;
  DAT_20001eb0 = 1;
  DAT_20001eb2 = 200;
  DAT_20001eb3 = 10;
  DAT_20001eb4 = 0xa0;
  DAT_20001eb5 = 10;
  DAT_20001eb6 = 0xaa;
  DAT_20001eb7 = 10;
  DAT_20001eb8 = 0x46;
  DAT_20001eb9 = 10;
  DAT_20001eba = 0xe2;
  DAT_20001ebb = 9;
  DAT_20001ebc = 0x46;
  DAT_20001ebd = 10;
  DAT_20001ebe = 1;
  DAT_20001ec0 = 2;
  DAT_20001ec1 = 0xd;
  DAT_20001ec2 = 0x34;
  DAT_20001ec3 = 0xd;
  DAT_20001ec4 = 0x9e;
  DAT_20001ec5 = 0xc;
  DAT_20001ec6 = 0xd0;
  DAT_20001ec7 = 0xc;
  DAT_20001ec8 = 2;
  DAT_20001ec9 = 0xd;
  DAT_20001eca = 0x9e;
  DAT_20001ecb = 0xc;
  DAT_20001ecc = 1;
  DAT_20001ece = 0x2d;
  DAT_20001ecf = 0;
  DAT_20001ed0 = 0x37;
  DAT_20001ed1 = 0;
  DAT_20001ed2 = 0x14;
  DAT_20001ed4 = 1;
  DAT_20001ed6 = 0xb;
  DAT_20001ed7 = 0;
  DAT_20001ed8 = 0xc;
  DAT_20001ed9 = 0;
  DAT_20001eda = 10;
  DAT_20001edc = 1;
  DAT_20001ede = 0xc2;
  DAT_20001edf = 0x19;
  DAT_20001ee0 = 0x70;
  DAT_20001ee1 = 0x17;
  DAT_20001ee2 = 100;
  DAT_20001ee3 = 0x1a;
  DAT_20001ee4 = 0x50;
  DAT_20001ee6 = 1;
  DAT_20001ee8 = 0x20;
  DAT_20001ee9 = 0x21;
  DAT_20001eea = 0x34;
  DAT_20001eeb = 0x21;
  DAT_20001eec = 0x40;
  DAT_20001eed = 0x1f;
  DAT_20001eee = 10;
  DAT_20001ef0 = 1;
  DAT_20001ef2 = 0xf0;
  DAT_20001ef3 = 10;
  DAT_20001ef4 = 0xc4;
  DAT_20001ef5 = 9;
  DAT_20001ef6 = 0xb8;
  DAT_20001ef7 = 0xb;
  DAT_20001ef8 = 0x50;
  DAT_20001efa = 1;
  DAT_20001efc = 0x90;
  DAT_20001efd = 0x10;
  DAT_20001efe = 0x9a;
  DAT_20001eff = 0x10;
  DAT_20001f00 = 0x36;
  DAT_20001f01 = 0x10;
  DAT_20001f02 = 0x50;
  DAT_20001f04 = 0xd8;
  DAT_20001f05 = 0xe;
  DAT_20001f06 = 0x32;
  DAT_20001f07 = 0;
  DAT_20001f08 = 0xf0;
  DAT_20001f09 = 0x20;
  DAT_20001f0a = 100;
  DAT_20001f0b = 0;
  DAT_20001f0c = 10;
  DAT_20001f0e = 0xc4;
  DAT_20001f0f = 9;
  DAT_20001f10 = 1;
  DAT_20001f11 = 0;
  return;
}



/* ==== 0800b740 FUN_0800b740 ==== */

void FUN_0800b740(void)

{
  int iVar1;
  int iVar2;
  
  DAT_20000416 = DAT_2000040e;
  iVar2 = ((uint)DAT_2000040f << 0xc | (uint)DAT_20000410 << 4 | (int)(uint)DAT_20000411 >> 4) * 1000;
  iVar1 = iVar2 >> 0x14;
  DAT_20000418 = (short)iVar1;
  DAT_2000041a = (short)((int)(((DAT_20000411 & 0xf) << 0x10 | (uint)DAT_20000412 << 8 | (uint)DAT_20000413) * 2000) >> 0x14) + -500;
  DAT_200016e1 = (char)DAT_2000041a;
  DAT_200016e2 = (char)((ushort)DAT_2000041a >> 8);
  DAT_200016e3 = (char)iVar1;
  DAT_200016e4 = (char)(iVar2 >> 0x1c);
  return;
}



/* ==== 0800b7c0 FUN_0800b7c0 ==== */

undefined4 FUN_0800b7c0(void)

{
  return 0;
}



/* ==== 0800b7c4 FUN_0800b7c4 ==== */

void FUN_0800b7c4(undefined1 param_1)

{
  DAT_20001dab = param_1;
  return;
}



/* ==== 0800b7d0 FUN_0800b7d0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800b7d0(int param_1)

{
  undefined1 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined4 uVar4;
  uint uVar5;
  
  uVar1 = DAT_20001d16;
  if (param_1 < 0xfe) {
    FUN_080033c4(0x1451090,&DAT_20001ce8);
    uVar1 = (undefined1)param_1;
    DAT_20001cf0 = uVar1;
    uVar4 = FUN_08007adc();
    FUN_080033c4(uVar4,&DAT_20001cec);
    DAT_20001cf1 = FUN_080033a2(&DAT_200020a0);
    uVar2 = FUN_0800344e(DAT_2000045e,10);
    DAT_20001cf2 = (undefined1)uVar2;
    DAT_20001cf3 = (undefined1)((ushort)uVar2 >> 8);
    uVar2 = FUN_0800344e(DAT_20000460,10);
    DAT_20001cf4 = (undefined1)uVar2;
    DAT_20001cf5 = (undefined1)((ushort)uVar2 >> 8);
    DAT_20001cf6 = DAT_2000171d;
    uVar3 = FUN_0800343a(DAT_200003c0 + -0x1441c,10);
    if (0xff < uVar3) {
      uVar3 = 0xff;
    }
    DAT_20001cf7 = (undefined1)uVar3;
    DAT_20001cfa = FUN_0800e268(_DAT_200016dd);
    DAT_20001cfb = FUN_0800e268(_DAT_200016df);
    DAT_20001cfc = FUN_0800e268(_DAT_20001697);
    DAT_20001cfd = FUN_0800e268(_DAT_20001699);
    uVar2 = FUN_0800344e(DAT_20000468,10);
    DAT_20001cfe = (undefined1)uVar2;
    DAT_20001cff = (undefined1)((ushort)uVar2 >> 8);
    uVar2 = FUN_0800343a(DAT_20000464,10);
    DAT_20001d00 = (undefined1)uVar2;
    DAT_20001d01 = (undefined1)((ushort)uVar2 >> 8);
    DAT_20001d02 = (undefined1)_DAT_200016a3;
    DAT_20001d03 = (undefined1)((ushort)_DAT_200016a3 >> 8);
    DAT_20001d04 = (undefined1)_DAT_200016a6;
    DAT_20001d05 = (undefined1)((ushort)_DAT_200016a6 >> 8);
    DAT_20001d06 = (undefined1)(undefined2)DAT_200002f4;
    DAT_20001d07 = (undefined1)((ushort)(undefined2)DAT_200002f4 >> 8);
    FUN_080032e0(&DAT_20001d08,&DAT_200016cd,5);
    DAT_20001d0d = DAT_200016db;
    DAT_20001d0e = DAT_200016dc;
    _DAT_200016a8 = FUN_080033a2(&DAT_200020a4);
    DAT_20001d0f = (undefined1)_DAT_200016a8;
    DAT_20001d10 = (undefined1)((ushort)_DAT_200016a8 >> 8);
    DAT_20001d11 = 0x16;
    DAT_20001d12 = 1;
    DAT_20001d13 = DAT_200016e5;
    DAT_20001d14 = FUN_0800344e(_DAT_200016e3,10);
    if ((param_1 != 0xef) && (param_1 != 0xf0)) {
      if (param_1 == 0x30) {
        DAT_20001d16 = 0x30;
        DAT_20001d17 = DAT_20001709;
        uVar1 = DAT_20001d16;
      }
      else if (param_1 == 0x31) {
        uVar4 = FUN_080033a2(&DAT_20001cec);
        FUN_080033c4(uVar4,&DAT_20001719);
        DAT_20001d16 = 0x31;
        DAT_20001d17 = DAT_200016fe;
        DAT_20001d18 = DAT_2000171e;
        DAT_20001d19 = DAT_20001713;
        DAT_20001d1a = DAT_20001714;
        uVar1 = DAT_20001d16;
      }
      else if (param_1 == 1) {
        DAT_20001d16 = 1;
        DAT_20001d17 = DAT_20001711;
        uVar1 = DAT_20001d16;
      }
      else {
        DAT_20001d16 = 0;
        for (uVar5 = 0; uVar1 = DAT_20001d16, uVar5 < 0xd; uVar5 = uVar5 + 1 & 0xff) {
          (&DAT_20001d17)[uVar5] = 0;
        }
      }
    }
  }
  DAT_20001d16 = uVar1;
  return;
}



/* ==== 0800ba70 FUN_0800ba70 ==== */

bool FUN_0800ba70(int param_1)

{
  short extraout_r1;
  
  if (param_1 < 500) {
    FUN_0800344e(((uint)DAT_20000504 - param_1) + 999,500);
    FUN_0800c000(extraout_r1 * 0x40 + 0x40,&DAT_20001de4,0x40);
  }
  return param_1 < 500;
}



/* ==== 0800bab0 FUN_0800bab0 ==== */

void FUN_0800bab0(void)

{
  uint uVar1;
  
  DAT_20001d77 = 0xff;
  for (uVar1 = 0; uVar1 < 8; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_20001ab0)[uVar1 * 0x40] = 0xff;
  }
  return;
}



/* ==== 0800bad8 FUN_0800bad8 ==== */

void FUN_0800bad8(void)

{
  DAT_200003fa = 0xa5;
  return;
}



/* ==== 0800bae4 FUN_0800bae4 ==== */

void FUN_0800bae4(void)

{
  int iVar1;
  short extraout_r1;
  undefined2 extraout_r1_00;
  
  FUN_0800344e(DAT_20000504,500);
  DAT_20000408 = DAT_20000408 + 1;
  if (DAT_20001d29 == '\0') {
    if (DAT_20001dab == '\0') {
      if (DAT_200003fa == -0x5b) {
        DAT_200003fa = '\0';
        DAT_20001d2a = -0x5b;
        DAT_20001d29 = '\x01';
      }
    }
    else {
      DAT_20001d2a = '0';
      FUN_0800b7d0(DAT_20001dab);
      FUN_080032e0(&DAT_20001d37,&DAT_20001ce8,0x40);
      DAT_20001d29 = '\x01';
      DAT_20001dab = '\0';
    }
  }
  else if (DAT_20001d2a == '0') {
    iVar1 = FUN_0800c038(extraout_r1 * 0x40 + 0x40,&DAT_20001d37,0x40);
    if (iVar1 == 0) {
      DAT_20001d2a = '\0';
      DAT_20001d29 = '\0';
    }
    else {
      FUN_0800344e(extraout_r1 + 1,500);
      DAT_20001d2a = '1';
      DAT_20000504 = extraout_r1_00;
    }
  }
  else if (DAT_20001d2a == '1') {
    FUN_0800c038(0,&DAT_20000504,2);
    DAT_20001d2a = '\0';
    DAT_20001d29 = '\0';
  }
  else if (DAT_20001d2a == -0x5b) {
    if (DAT_200003fc < 0x200) {
      FUN_0800339a(&DAT_20001d37,0x40);
      FUN_0800c038((DAT_200003fc & 0x3ff) << 6,&DAT_20001d37,0x40);
      DAT_200003fc = DAT_200003fc + 1;
    }
    else {
      DAT_200003fc = 0;
      DAT_20001d2a = '\0';
      DAT_20001d29 = '\0';
      DAT_20000504 = 0;
    }
  }
  return;
}



/* ==== 0800bc18 FUN_0800bc18 ==== */

int FUN_0800bc18(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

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
      iVar1 = FUN_080077e0(uVar3);
      if (iVar1 == 0) {
        iVar2 = iVar2 + 0x1e13380;
      }
      else {
        iVar2 = iVar2 + 0x1e28500;
      }
    }
    for (uVar3 = 0; uVar3 < (param_2 - 1U & 0xff); uVar3 = uVar3 + 1 & 0xffff) {
      iVar2 = (uint)(byte)(&DAT_0800fd6c)[uVar3] * 0x15180 + iVar2;
      iVar1 = FUN_080077e0(param_1);
      if ((iVar1 != 0) && (uVar3 == 1)) {
        iVar2 = iVar2 + 0x15180;
      }
    }
    param_6 = param_5 * 0x3c + param_4 * 0xe10 + (param_3 + -1) * 0x15180 + iVar2 + param_6;
  }
  return param_6;
}



/* ==== 0800bcbc FUN_0800bcbc ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800bcbc(undefined1 *param_1)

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
  
  uVar5 = FUN_080033a2(&DAT_20001de8);
  FUN_0800dc14(&local_2c,uVar5);
  local_18 = local_28;
  uVar2 = local_18;
  local_1c = local_2c;
  uVar1 = local_1c;
  local_18._3_1_ = (undefined1)((uint)local_28 >> 0x18);
  DAT_20001a37 = local_18._3_1_;
  local_18._2_1_ = (undefined1)((uint)local_28 >> 0x10);
  DAT_20001a38 = local_18._2_1_;
  local_18._1_1_ = (undefined1)((uint)local_28 >> 8);
  DAT_20001a39 = local_18._1_1_;
  local_1c._3_1_ = (undefined1)((uint)local_2c >> 0x18);
  DAT_20001a3a = local_1c._3_1_;
  local_1c._2_1_ = (undefined1)((uint)local_2c >> 0x10);
  DAT_20001a3b = local_1c._2_1_;
  local_1c._1_1_ = (undefined1)((uint)local_2c >> 8);
  DAT_20001a3c = local_1c._1_1_;
  *param_1 = local_18._3_1_;
  param_1[1] = DAT_20001a38;
  param_1[2] = DAT_20001a39;
  param_1[3] = DAT_20001a3a;
  param_1[4] = DAT_20001a3b;
  param_1[5] = DAT_20001a3c;
  param_1[6] = DAT_20001ded;
  param_1[7] = (char)((ushort)_DAT_20001dee >> 8);
  param_1[8] = DAT_20001dee;
  param_1[9] = (char)((ushort)_DAT_20001df0 >> 8);
  param_1[10] = DAT_20001df0;
  param_1[0xb] = DAT_20001df2;
  sVar4 = (DAT_20001df6 + 0x111) * 10;
  param_1[0xc] = (char)((ushort)sVar4 >> 8);
  param_1[0xd] = (char)sVar4;
  sVar4 = (DAT_20001df7 + 0x111) * 10;
  param_1[0xe] = (char)((ushort)sVar4 >> 8);
  param_1[0xf] = (char)sVar4;
  sVar4 = (DAT_20001df8 + 0x111) * 10;
  param_1[0x10] = (char)((ushort)sVar4 >> 8);
  param_1[0x11] = (char)sVar4;
  sVar4 = (DAT_20001df9 + 0x111) * 10;
  param_1[0x12] = (char)((ushort)sVar4 >> 8);
  param_1[0x13] = (char)sVar4;
  param_1[0x14] = DAT_20001dfb;
  param_1[0x15] = DAT_20001dfa;
  param_1[0x16] = (char)((ushort)_DAT_20001dfc >> 8);
  param_1[0x17] = DAT_20001dfc;
  local_1c = uVar1;
  local_18 = uVar2;
  FUN_0800344e(_DAT_20001dfe,10,DAT_20001dff,DAT_20001dfe,uVar5);
  param_1[0x18] = extraout_var;
  uVar3 = FUN_0800344e(_DAT_20001dfe,10);
  param_1[0x19] = uVar3;
  FUN_0800344e(_DAT_20001e02,10);
  param_1[0x1a] = extraout_var_00;
  uVar3 = FUN_0800344e(_DAT_20001e02,10);
  param_1[0x1b] = uVar3;
  param_1[0x1c] = DAT_20001e04;
  param_1[0x1d] = DAT_20001e05;
  param_1[0x1e] = DAT_20001e08;
  param_1[0x1f] = DAT_20001e09;
  param_1[0x20] = DAT_20001e0a;
  param_1[0x21] = DAT_20001e06;
  param_1[0x22] = DAT_20001e0c;
  param_1[0x23] = DAT_20001e0b;
  iVar6 = (uint)(DAT_20001e0d >> 4) * 10 + (DAT_20001e0d & 0xf) + (DAT_20001e0e & 0xf) * 100 +
          ((int)(uint)CONCAT11(DAT_20001e0e,DAT_20001e0d) >> 0xc) * 1000;
  param_1[0x24] = (char)((uint)iVar6 >> 8);
  param_1[0x25] = (char)iVar6;
  param_1[0x26] = DAT_20001e0f;
  param_1[0x27] = DAT_20001e10;
  param_1[0x28] = DAT_20001e13;
  param_1[0x29] = DAT_20001e14;
  param_1[0x2a] = DAT_20001e15;
  param_1[0x2b] = DAT_20001e16;
  param_1[0x2c] = DAT_20001e17;
  param_1[0x2d] = DAT_20001e18;
  param_1[0x2e] = DAT_20001e19;
  param_1[0x2f] = DAT_20001dec;
  return;
}



/* ==== 0800bfa8 FUN_0800bfa8 ==== */

void FUN_0800bfa8(int param_1)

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



/* ==== 0800bfec FUN_0800bfec ==== */

void FUN_0800bfec(void)

{
  FUN_0800675c(0,2,&DAT_20000504,6);
  return;
}



/* ==== 0800c000 FUN_0800c000 ==== */

undefined4 FUN_0800c000(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (((param_1 < 0x7d41) && (-1 < param_1)) && (param_3 < 0x41)) {
    uVar1 = FUN_0800675c(param_1,2,param_2,param_3,param_4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c034 FUN_0800c034 ==== */

void FUN_0800c034(void)

{
  return;
}



/* ==== 0800c038 FUN_0800c038 ==== */

undefined4 FUN_0800c038(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (((param_1 < 0x7d41) && (-1 < param_1)) && (param_3 < 0x41)) {
    uVar1 = FUN_08006826(param_1,2,param_2,param_3,param_4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c06c FUN_0800c06c ==== */

undefined2 FUN_0800c06c(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  uVar1 = FUN_08008084(*param_1,param_1[1],param_3,param_4,param_4);
  uVar2 = FUN_08008084(param_1[2],param_1[3]);
  return CONCAT11(uVar1,uVar2);
}



/* ==== 0800c09c FUN_0800c09c ==== */

int FUN_0800c09c(uint param_1,int param_2)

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



/* ==== 0800c1c8 FUN_0800c1c8 ==== */

int FUN_0800c1c8(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = FUN_0800344e(param_1 * 10000,0xfff - param_1,param_1 * 10000,param_4,param_4);
  for (uVar2 = 0; (uVar2 < 0x92 && (uVar1 <= (uint)(&DAT_0800fd78)[uVar2])); uVar2 = uVar2 + 1 & 0xff) {
  }
  return uVar2 - 0x28;
}



/* ==== 0800c20c FUN_0800c20c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800c20c(void)

{
  undefined4 uVar1;
  
  if (_DAT_0803b000 == 0x145b5fad) {
    uVar1 = 1;
  }
  else {
    if (_DAT_0803b000 != -1) {
      FUN_0800c234();
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c234 FUN_0800c234 ==== */

void FUN_0800c234(void)

{
  FUN_0800fb3e(&DAT_0803b000);
  return;
}



/* ==== 0800c244 FUN_0800c244 ==== */

void FUN_0800c244(void)

{
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  local_18 = 0x145b5fad;
  uStack_14 = 0xffffffff;
  uStack_10 = 0xffffffff;
  FUN_0800fb8c(&DAT_0803b000,4,&local_18,(int)register0x00000054 + -0xc);
  return;
}



/* ==== 0800c268 FUN_0800c268 ==== */

void FUN_0800c268(void)

{
  DAT_20000564 = DAT_20000564 + 1;
  return;
}



/* ==== 0800c278 FUN_0800c278 ==== */

void FUN_0800c278(void)

{
  DAT_20000568 = DAT_20000568 + 1;
  return;
}



/* ==== 0800c288 FUN_0800c288 ==== */

void FUN_0800c288(void)

{
  DAT_2000056c = DAT_2000056c + 1;
  return;
}



/* ==== 0800c298 FUN_0800c298 ==== */

void FUN_0800c298(void)

{
  DAT_20000570 = DAT_20000570 + 1;
  return;
}



/* ==== 0800c2a8 FUN_0800c2a8 ==== */

void FUN_0800c2a8(void)

{
  DAT_20000574 = DAT_20000574 + 1;
  return;
}



/* ==== 0800c2b8 FUN_0800c2b8 ==== */

void FUN_0800c2b8(void)

{
  DAT_20000578 = DAT_20000578 + 1;
  return;
}



/* ==== 0800c2c8 FUN_0800c2c8 ==== */

void FUN_0800c2c8(void)

{
  DAT_2000057c = DAT_2000057c + 1;
  return;
}



/* ==== 0800c2d8 FUN_0800c2d8 ==== */

void FUN_0800c2d8(void)

{
  DAT_20000580 = DAT_20000580 + 1;
  return;
}



/* ==== 0800c2e8 vec1_0800c2e8 ==== */

void vec1_0800c2e8(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006e3c(1);
  cVar2 = FUN_08006e3c(0x21);
  if (cVar1 != '\0') {
    FUN_08006998(1);
    FUN_0800c268();
  }
  if (cVar2 != '\0') {
    FUN_08006998(0x21);
    FUN_0800c2a8();
  }
  return;
}



/* ==== 0800c320 vec2_0800c320 ==== */

void vec2_0800c320(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006e3c(2);
  cVar2 = FUN_08006e3c(0x22);
  if (cVar1 != '\0') {
    FUN_08006998(2);
    FUN_0800c278();
  }
  if (cVar2 != '\0') {
    FUN_08006998(0x22);
    FUN_0800c2b8();
  }
  return;
}



/* ==== 0800c358 vec3_0800c358 ==== */

void vec3_0800c358(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006e3c(3);
  cVar2 = FUN_08006e3c(0x23);
  if (cVar1 != '\0') {
    FUN_08006998(3);
    FUN_0800c288();
  }
  if (cVar2 != '\0') {
    FUN_08006998(0x23);
    FUN_0800c2c8();
  }
  return;
}



/* ==== 0800c390 vec4_0800c390 ==== */

void vec4_0800c390(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006e3c(4);
  cVar2 = FUN_08006e3c(0x24);
  if (cVar1 != '\0') {
    FUN_08006998(4);
    FUN_0800c298();
  }
  if (cVar2 != '\0') {
    FUN_08006998(0x24);
    FUN_0800c2d8();
  }
  return;
}



/* ==== 0800c3c8 FUN_0800c3c8 ==== */

void FUN_0800c3c8(void)

{
  FUN_080078d8(0,3);
  return;
}



/* ==== 0800c3d6 FUN_0800c3d6 ==== */

void FUN_0800c3d6(void)

{
  FUN_080066b0(1);
  return;
}



/* ==== 0800c3e0 FUN_0800c3e0 ==== */

void FUN_0800c3e0(void)

{
  FUN_080066b0(0);
  return;
}



/* ==== 0800c3ea FUN_0800c3ea ==== */

uint FUN_0800c3ea(uint param_1)

{
  return (~((param_1 & 0xf) + ((param_1 & 0xff) >> 4) + ((param_1 & 0xfff) >> 8)) + 1 & 0xff) * 0x1000 + (param_1 & 0xfff) & 0xffff;
}



/* ==== 0800c420 FUN_0800c420 ==== */

void FUN_0800c420(void)

{
  int iVar1;
  
  iVar1 = FUN_0800d4f4(&DAT_2000076c,"thread_entry1",&LAB_0800e290_1,1,&DAT_200007e4,0x400,6,10);
  if (iVar1 == 0) {
    FUN_0800d5ac(&DAT_2000076c);
  }
  iVar1 = FUN_0800d4f4(&DAT_20000be4,"thread_entry2",&LAB_0800e2a8_1,2,&DAT_20000c5c,0x400,5,10);
  if (iVar1 == 0) {
    FUN_0800d5ac(&DAT_20000be4);
  }
  iVar1 = FUN_0800d4f4(&DAT_2000105c,"thread_entry3",&LAB_0800e30c_1,3,&DAT_200010d4,0x100,5,10);
  if (iVar1 == 0) {
    FUN_0800d5ac(&DAT_2000105c);
  }
  iVar1 = FUN_0800d4f4(&DAT_200011d4,"thread_entry4",&LAB_0800e322_1,3,&DAT_2000124c,0x400,5,10);
  if (iVar1 == 0) {
    FUN_0800d5ac(&DAT_200011d4);
  }
  DAT_2000282e = 0;
  FUN_0800d4b8(0x800c591);
  FUN_0800c838();
  FUN_08007aa8(2,9);
  FUN_08004294();
  FUN_08003caa();
  FUN_0800d990();
  FUN_0800a034();
  FUN_08008ec4();
  FUN_0800c3c8();
  FUN_08004088();
  FUN_08007aa8(2,8);
  do {
    FUN_0800d3e6(0xfa);
    FUN_08004304();
    FUN_0800a370();
  } while( true );
}



/* ==== 0800c590 FUN_0800c590 ==== */

void FUN_0800c590(void)

{
  if (DAT_20000200 == '\0') {
    FUN_0800a8c0();
    DAT_20000200 = '\x01';
  }
  if (DAT_2000282f == '\x01') {
    FUN_080033c4(0,&DAT_20002090);
    FUN_0800c724();
    DataSynchronizationBarrier(0xf);
    DAT_e000ed0c = 0x5fa0004;
    DataSynchronizationBarrier(0xf);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (DAT_200003d4 == '\x01') {
    FUN_0800c8fc();
    DAT_200003d4 = '\0';
  }
  if (DAT_2000170e != '\0') {
    FUN_08008f68();
    DAT_2000170e = '\0';
  }
  FUN_08008cb0();
  return;
}



/* ==== 0800c644 FUN_0800c644 ==== */

void FUN_0800c644(void)

{
  FUN_0800cf40();
  FUN_0800c420();
  return;
}



/* ==== 0800c654 FUN_0800c654 ==== */

bool FUN_0800c654(int param_1)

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
  iVar5 = *(int *)(&DAT_20000448 + param_1 * 4);
  for (uVar2 = 0; uVar2 < 0x80; uVar2 = uVar2 + 1 & 0xffff) {
    uVar1 = FUN_080033a2(uVar2 * 4 + iVar5);
    bVar6 = CARRY4(uVar1,uVar3);
    uVar3 = uVar1 + uVar3;
    iVar4 = iVar4 + (uint)bVar6;
  }
  lVar7 = FUN_080033d4(iVar5 + 0x200);
  return lVar7 == CONCAT44(iVar4,uVar3);
}



/* ==== 0800c69c FUN_0800c69c ==== */

void FUN_0800c69c(void)

{
  FUN_080033c4(0x20220430,&DAT_20002090);
  FUN_0800b508();
  FUN_0800ae84();
  FUN_0800a94c();
  return;
}



/* ==== 0800c6bc FUN_0800c6bc ==== */

undefined4 FUN_0800c6bc(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800c654(0);
  if (iVar1 == 0) {
    iVar1 = FUN_0800c654(1);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      func_0x0800c6ec(1);
      uVar2 = 2;
    }
  }
  else {
    func_0x0800c6ec(0);
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 0800c724 FUN_0800c724 ==== */

undefined4 FUN_0800c724(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800c654(1);
  if (iVar1 == 0) {
    FUN_0800c7ac(1);
    iVar1 = FUN_0800c654(1);
    if (iVar1 == 0) {
      iVar1 = FUN_0800c654(0);
      if (iVar1 == 0) {
        FUN_0800c7ac(0);
        iVar1 = FUN_0800c654(0);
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
      FUN_0800c7ac(0);
      iVar1 = FUN_0800c654(0);
      if (iVar1 == 0) {
        uVar2 = 2;
      }
      else {
        uVar2 = 3;
      }
    }
  }
  else {
    FUN_0800c7ac(0);
    iVar1 = FUN_0800c654(0);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      FUN_0800c7ac(1);
      iVar1 = FUN_0800c654(1);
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



/* ==== 0800c7ac FUN_0800c7ac ==== */

longlong FUN_0800c7ac(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  uint local_20;
  
  DAT_20000444 = FUN_0800fb3e(*(undefined4 *)(&DAT_20000448 + param_1 * 4));
  DAT_20000444 = FUN_0800fb3e(*(int *)(&DAT_20000448 + param_1 * 4) + 0x200);
  FUN_0800340e(0,0,&DAT_20002094);
  local_20 = param_2;
  for (uVar2 = 0; uVar2 < 0x80; uVar2 = uVar2 + 1 & 0xffff) {
    lVar3 = FUN_080033d4(&DAT_20002094);
    uVar1 = FUN_080033a2(&DAT_20001e94 + uVar2 * 4);
    local_20 = (uint)(lVar3 + (ulonglong)uVar1);
    FUN_0800340e(local_20,(int)(lVar3 + (ulonglong)uVar1 >> 0x20),&DAT_20002094);
  }
  DAT_20000444 = FUN_0800fb8c(*(undefined4 *)(&DAT_20000448 + param_1 * 4),0x20c,&DAT_20001e94);
  return (ulonglong)local_20 << 0x20;
}



/* ==== 0800c838 FUN_0800c838 ==== */

void FUN_0800c838(void)

{
  FUN_080078d8(2,6,4);
  FUN_080078d8(2,8,4);
  FUN_080078d8(2,9,4);
  FUN_080078d8(2,7,0);
  FUN_080078d8(2,5,0);
  FUN_080078d8(2,10,0);
  FUN_080078d8(2,10,0);
  return;
}



/* ==== 0800c884 FUN_0800c884 ==== */

void FUN_0800c884(void)

{
  FUN_080078ac(2,6);
  FUN_080078ac(2,8);
  FUN_080078ac(2,9);
  FUN_0800665c(1);
  FUN_08006686(1);
  if (DAT_200016fe == '\0') {
    DAT_20001705 = 0;
    DAT_20001706 = 0;
    FUN_08007b04(1);
    FUN_08007bfc();
    FUN_08007bb0(3);
  }
  DAT_20001709 = 0;
  return;
}



/* ==== 0800c8dc FUN_0800c8dc ==== */

void FUN_0800c8dc(void)

{
  FUN_08007aa8(2,6);
  FUN_0800665c(0);
  FUN_08006686(0);
  FUN_08007b84();
  FUN_08007c58();
  return;
}



/* ==== 0800c8fc FUN_0800c8fc ==== */

void FUN_0800c8fc(void)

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
  if (DAT_200016fe == '\0') {
    iVar2 = FUN_0800a7c4();
    if (iVar2 == 0) {
      uVar3 = DAT_e000e010;
      DAT_e000e010 = uVar3 | 3;
      return;
    }
  }
  else {
    iVar2 = FUN_0800a788();
    if (iVar2 == 0) {
      uVar3 = DAT_e000e010;
      DAT_e000e010 = uVar3 | 3;
      return;
    }
  }
  FUN_0800429c();
  FUN_08003d30();
  FUN_08009058();
  FUN_0800dad4();
  FUN_0800c884();
  FUN_0800c3d6();
  sVar7 = 0;
  do {
    uVar1 = DAT_200006a8;
    uVar3 = DAT_e000ed10;
    DAT_e000ed10 = uVar3 | 4;
    WaitForInterrupt();
    FUN_08008cb0();
    uVar4 = (uint)DAT_20001706;
    uVar3 = (uint)DAT_20001705;
    sVar5 = ((ushort)(((uint)DAT_20001706 << 0x18) >> 0x10) | (ushort)DAT_20001705) + 1;
    DAT_20001705 = (byte)sVar5;
    DAT_20001706 = (byte)((ushort)sVar5 >> 8);
    if (0x3c < (int)((int)(uVar4 << 0x18) >> 0x10 | uVar3)) {
      sVar7 = ((ushort)(((uint)DAT_20001708 << 0x18) >> 0x10) | (ushort)DAT_20001707) + 1;
code_r0x0800cae2:
      DAT_20001706 = (byte)((ushort)sVar5 >> 8);
      DAT_20001705 = (byte)sVar5;
      DAT_20001708 = (byte)((ushort)sVar7 >> 8);
      DAT_20001707 = (byte)sVar7;
      FUN_080042ec();
      FUN_08009080();
      FUN_0800f978();
      FUN_08003d38();
      FUN_0800dadc();
      FUN_0800a84c();
      FUN_0800c3e0();
      FUN_08004110();
      FUN_0800c8dc();
      uVar3 = DAT_e000e010;
      DAT_e000e010 = uVar3 | 3;
      return;
    }
    sVar6 = 2000;
    do {
      bVar8 = sVar6 != 0;
      sVar6 = sVar6 + -1;
    } while (bVar8);
    if (uVar1 < DAT_200006a8) {
LAB_0800ca0e:
      DAT_20001706 = (byte)((ushort)sVar5 >> 8);
      DAT_20001705 = (byte)sVar5;
      uVar3 = FUN_080078c0(2,5);
      if ((uVar3 & 0x20) != 0) {
        DAT_200016fa = 0x14;
        DAT_20001709 = DAT_20001709 | 1;
      }
      uVar3 = FUN_080078c0(2,10);
      if ((~(uVar3 >> 10) & 1) != 0) {
        DAT_20001709 = DAT_20001709 | 2;
      }
      if (uVar1 < DAT_200006a8) {
        DAT_20001709 = DAT_20001709 | 4;
      }
      uVar3 = FUN_080078c0(0,3);
      if ((~(uVar3 >> 3) & 1) != 0) {
        DAT_20001709 = DAT_20001709 | 8;
      }
      sVar5 = 0;
      sVar7 = 0;
      goto code_r0x0800cae2;
    }
    uVar3 = FUN_080078c0(0,3);
    sVar5 = CONCAT11(DAT_20001706,DAT_20001705);
    if ((~(uVar3 >> 3) & 1) != 0) goto LAB_0800ca0e;
    uVar3 = FUN_080078c0(2,5);
    sVar5 = CONCAT11(DAT_20001706,DAT_20001705);
    if ((uVar3 & 0x20) != 0) goto LAB_0800ca0e;
    uVar3 = FUN_080078c0(2,10);
    sVar5 = CONCAT11(DAT_20001706,DAT_20001705);
    if ((~(uVar3 >> 10) & 1) != 0) goto LAB_0800ca0e;
    sVar5 = sVar7 + 1;
    FUN_0800344e(sVar7,1);
    sVar7 = sVar5;
    if (extraout_r1 == 0) {
      FUN_08007aa8(2,9);
      sVar5 = 2000;
      do {
        bVar8 = sVar5 != 0;
        sVar5 = sVar5 + -1;
      } while (bVar8);
      FUN_080078ac(2,9);
    }
  } while( true );
}



/* ==== 0800cb2c FUN_0800cb2c ==== */

void FUN_0800cb2c(void)

{
  short sVar1;
  ushort extraout_r1;
  uint uVar2;
  uint extraout_r1_00;
  int extraout_r1_01;
  uint extraout_r1_02;
  
  if (CONCAT11(DAT_2000170b,DAT_2000170a) == 0) {
    if ((DAT_20001735 == '\x04') || (DAT_20001735 == '\x04')) {
      FUN_080078ac(2,8);
    }
    else if (DAT_200016ec == '\0') {
      if ((DAT_200003d8 & 0xf) < 0xf) {
        FUN_080078ac(2,8);
      }
      else {
        FUN_08007aa8(2,8);
      }
    }
    else if ((int)((int)((uint)DAT_200016e7 << 0x18) >> 0x10 | (uint)DAT_200016e6) < 1) {
      FUN_0800343a(DAT_200003d8,0x14);
      if (extraout_r1_00 < 9) {
        FUN_080078ac(2,8);
      }
      else {
        FUN_08007aa8(2,8);
      }
    }
    else if ((DAT_200003d8 & 0xf) == 0) {
      FUN_080078ac(2,8);
    }
    else {
      FUN_08007aa8(2,8);
    }
  }
  else {
    FUN_08007abc(2,8);
    uVar2 = CONCAT11(DAT_2000170b,DAT_2000170a) - 1 & 0xffff;
    DAT_2000170a = (undefined1)uVar2;
    DAT_2000170b = (undefined1)(uVar2 >> 8);
  }
  sVar1 = FUN_0800f0bc();
  DAT_2000170c = (undefined1)sVar1;
  DAT_2000170d = (undefined1)((ushort)sVar1 >> 8);
  if (CONCAT11(DAT_2000170b,DAT_2000170a) == 0) {
    if ((DAT_20001735 == '\x04') || (DAT_20001735 == '\x04')) {
      FUN_080078ac(2,9);
    }
    else if (sVar1 == 0) {
      if (DAT_200016ed == '\x01') {
        FUN_08007aa8(2,9);
      }
      else {
        FUN_080078ac(2,9);
      }
    }
    else {
      FUN_0800343a(DAT_200003d8,0x28);
      FUN_0800344e(CONCAT11(DAT_2000170d,DAT_2000170c),10);
      if ((int)extraout_r1_02 < 10) {
        if (CONCAT11(DAT_2000170d,DAT_2000170c) < 10) {
          FUN_080078ac(2,9);
        }
        else {
          FUN_08007aa8(2,9);
        }
      }
      else if ((int)extraout_r1_02 < (int)((uint)extraout_r1 * 2 + 10)) {
        if ((extraout_r1_02 & 1) == 0) {
          FUN_080078ac(2,9);
        }
        else {
          FUN_08007aa8(2,9);
        }
      }
      else {
        FUN_080078ac(2,9);
      }
    }
  }
  else {
    FUN_0800343a(DAT_200003d8,6);
    if (extraout_r1_01 == 0) {
      FUN_080078ac(2,9);
    }
  }
  DAT_200003d8 = DAT_200003d8 + 1;
  return;
}



/* ==== 0800cd00 FUN_0800cd00 ==== */

bool FUN_0800cd00(int param_1)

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
  iVar5 = *(int *)(&DAT_20000454 + param_1 * 4);
  for (uVar2 = 0; uVar2 < 0x45; uVar2 = uVar2 + 1 & 0xffff) {
    uVar1 = FUN_080033a2(uVar2 * 4 + iVar5);
    bVar6 = CARRY4(uVar1,uVar3);
    uVar3 = uVar1 + uVar3;
    iVar4 = iVar4 + (uint)bVar6;
  }
  lVar7 = FUN_080033d4(iVar5 + 0x114);
  return lVar7 == CONCAT44(iVar4,uVar3);
}



/* ==== 0800cd48 FUN_0800cd48 ==== */

void FUN_0800cd48(void)

{
  FUN_080033c4(0x20220430,&DAT_200021b0);
  FUN_080033c4(0x1441c,&DAT_200020b0);
  return;
}



/* ==== 0800cd6c FUN_0800cd6c ==== */

undefined4 FUN_0800cd6c(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800cd00(0);
  if (iVar1 == 0) {
    iVar1 = FUN_0800cd00(1);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      func_0x0800ce20(1);
      uVar2 = 2;
    }
  }
  else {
    func_0x0800ce20(0);
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 0800cee4 FUN_0800cee4 ==== */

undefined8 FUN_0800cee4(void)

{
  undefined *puVar1;
  undefined4 uVar2;
  
  puVar1 = &DAT_20002c30;
  uVar2 = 0x800;
  FUN_0800d4f4(&DAT_20003430,&DAT_0800cf1c,0x800c645,0,&DAT_20002c30,0x800,2,0x14);
  FUN_0800d5ac(&DAT_20003430);
  return CONCAT44(uVar2,puVar1);
}



/* ==== 0800cf24 FUN_0800cf24 ==== */

void FUN_0800cf24(void)

{
  undefined4 *puVar1;
  
  for (puVar1 = &DAT_08010284; puVar1 < &DAT_08010288; puVar1 = puVar1 + 1) {
    (*(code *)*puVar1)();
  }
  return;
}



/* ==== 0800cf40 FUN_0800cf40 ==== */

void FUN_0800cf40(void)

{
  undefined4 *puVar1;
  
  for (puVar1 = &DAT_08010288; puVar1 < &DAT_0801028c; puVar1 = puVar1 + 1) {
    (*(code *)*puVar1)();
  }
  return;
}



/* ==== 0800cf5c FUN_0800cf5c ==== */

void FUN_0800cf5c(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  DAT_2000074c = DAT_2000074c + 1;
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800cf7c FUN_0800cf7c ==== */

void FUN_0800cf7c(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  DAT_2000074c = DAT_2000074c + -1;
  if (DAT_2000074c < 1) {
    DAT_2000074c = 0;
    FUN_08003210(uVar1);
    if (DAT_20000750 != 0) {
      FUN_0800d1e0();
    }
  }
  else {
    FUN_08003210(uVar1);
  }
  return;
}



/* ==== 0800cfc4 FUN_0800cfc4 ==== */

void FUN_0800cfc4(void)

{
  FUN_08007da0();
  FUN_0800343a(DAT_20000710,1000);
  FUN_08008cbc();
  FUN_0800cf24();
  return;
}



/* ==== 0800cfe8 FUN_0800cfe8 ==== */

void FUN_0800cfe8(void)

{
  FUN_0800c244(0);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800cff4 FUN_0800cff4 ==== */

void FUN_0800cff4(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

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



/* ==== 0800d034 FUN_0800d034 ==== */

void FUN_0800d034(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  DAT_20000724 = DAT_20000724 + '\x01';
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800d054 FUN_0800d054 ==== */

void FUN_0800d054(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  DAT_20000724 = DAT_20000724 + -1;
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800d074 FUN_0800d074 ==== */

void FUN_0800d074(int param_1)

{
  *(int *)(param_1 + 4) = param_1;
  *(int *)param_1 = param_1;
  return;
}



/* ==== 0800d07a FUN_0800d07a ==== */

void FUN_0800d07a(int param_1)

{
  *(int *)(param_1 + 4) = param_1;
  *(int *)param_1 = param_1;
  return;
}



/* ==== 0800d080 FUN_0800d080 ==== */

void FUN_0800d080(int *param_1,int *param_2)

{
  *(int **)(*param_1 + 4) = param_2;
  *param_2 = *param_1;
  *param_1 = (int)param_2;
  param_2[1] = (int)param_1;
  return;
}



/* ==== 0800d08e FUN_0800d08e ==== */

void FUN_0800d08e(int *param_1,int *param_2)

{
  *(int **)(*param_1 + 4) = param_2;
  *param_2 = *param_1;
  *param_1 = (int)param_2;
  param_2[1] = (int)param_1;
  return;
}



/* ==== 0800d09c FUN_0800d09c ==== */

bool FUN_0800d09c(int *param_1)

{
  return (int *)*param_1 == param_1;
}



/* ==== 0800d0ac FUN_0800d0ac ==== */

void FUN_0800d0ac(int *param_1)

{
  *(int *)(*param_1 + 4) = param_1[1];
  *(int *)param_1[1] = *param_1;
  param_1[1] = (int)param_1;
  *param_1 = (int)param_1;
  return;
}



/* ==== 0800d0be FUN_0800d0be ==== */

void FUN_0800d0be(int *param_1)

{
  *(int *)(*param_1 + 4) = param_1[1];
  *(int *)param_1[1] = *param_1;
  param_1[1] = (int)param_1;
  *param_1 = (int)param_1;
  return;
}



/* ==== 0800d0d0 FUN_0800d0d0 ==== */

void FUN_0800d0d0(undefined4 *param_1,undefined1 param_2,uint param_3)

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



/* ==== 0800d11c FUN_0800d11c ==== */

void FUN_0800d11c(int param_1)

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



/* ==== 0800d148 FUN_0800d148 ==== */

undefined1 * FUN_0800d148(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  while( true ) {
    if (1 < iVar1) {
      return (undefined1 *)0x0;
    }
    if ((byte)(&DAT_20000728)[iVar1 * 0x10] == param_1) break;
    iVar1 = iVar1 + 1;
  }
  return &DAT_20000728 + iVar1 * 0x10;
}



/* ==== 0800d16c FUN_0800d16c ==== */

void FUN_0800d16c(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int *piVar4;
  undefined4 *puVar5;
  
  iVar1 = FUN_0800d148(param_2);
  FUN_0800cf5c();
  for (puVar5 = *(undefined4 **)(iVar1 + 4); puVar5 != (undefined4 *)(iVar1 + 4); puVar5 = (undefined4 *)*puVar5) {
  }
  FUN_0800cf7c();
  *(byte *)(param_1 + 8) = (byte)param_2 | 0x80;
  FUN_0800d312(param_1,param_3,8);
  uVar2 = FUN_08003208();
  piVar3 = (int *)(iVar1 + 4);
  piVar4 = (int *)(param_1 + 0xc);
  *(int **)(*piVar3 + 4) = piVar4;
  *piVar4 = *piVar3;
  *piVar3 = (int)piVar4;
  *(int **)(param_1 + 0x10) = piVar3;
  FUN_08003210(uVar2);
  return;
}



/* ==== 0800d1ca FUN_0800d1ca ==== */

bool FUN_0800d1ca(int param_1)

{
  return (*(byte *)(param_1 + 8) & 0x80) != 0;
}



/* ==== 0800d1e0 FUN_0800d1e0 ==== */

void FUN_0800d1e0(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = FUN_08003208();
  if (DAT_2000074c == 0) {
    iVar2 = FUN_08008d0c(DAT_20000748);
    iVar3 = *(int *)(&DAT_20003630 + (iVar2 + -1) * 8);
    iVar4 = iVar3 + -0x14;
    if (iVar4 != DAT_20000750) {
      DAT_20000754 = (undefined1)(iVar2 + -1);
      if (DAT_20000724 == '\0') {
        iVar2 = DAT_20000750 + 0x1c;
        DAT_20000750 = iVar4;
        FUN_08003216(iVar2,iVar3 + 8);
        FUN_08003210(uVar1);
        return;
      }
      iVar2 = DAT_20000750 + 0x1c;
      DAT_20000750 = iVar4;
      FUN_08003216(iVar2,iVar3 + 8);
    }
  }
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800d264 FUN_0800d264 ==== */

void FUN_0800d264(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  
  uVar1 = FUN_08003208();
  *(byte *)(param_1 + 0x34) = *(byte *)(param_1 + 0x34) & 0xf0 | 1;
  iVar3 = (uint)*(byte *)(param_1 + 0x35) * 8;
  puVar2 = (undefined4 *)(param_1 + 0x14);
  **(undefined4 **)(&DAT_20003634 + iVar3) = puVar2;
  *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(&DAT_20003634 + iVar3);
  *(undefined4 **)(&DAT_20003634 + iVar3) = puVar2;
  *puVar2 = &DAT_20003630 + iVar3;
  DAT_20000748 = *(uint *)(param_1 + 0x38) | DAT_20000748;
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800d2b8 FUN_0800d2b8 ==== */

void FUN_0800d2b8(int param_1)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = FUN_08003208();
  piVar2 = (int *)(param_1 + 0x14);
  *(undefined4 *)(*piVar2 + 4) = *(undefined4 *)(param_1 + 0x18);
  **(int **)(param_1 + 0x18) = *piVar2;
  *(int **)(param_1 + 0x18) = piVar2;
  *piVar2 = (int)piVar2;
  if (*(undefined4 **)(&DAT_20003630 + (uint)*(byte *)(param_1 + 0x35) * 8) == (undefined4 *)(&DAT_20003630 + (uint)*(byte *)(param_1 + 0x35) * 8)) {
    DAT_20000748 = DAT_20000748 & ~*(uint *)(param_1 + 0x38);
  }
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800d310 FUN_0800d310 ==== */

void FUN_0800d310(void)

{
  return;
}



/* ==== 0800d312 FUN_0800d312 ==== */

char * FUN_0800d312(char *param_1,char *param_2,int param_3)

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



/* ==== 0800d34c FUN_0800d34c ==== */

void FUN_0800d34c(void)

{
  int iVar1;
  
  DAT_2000074c = 0;
  for (iVar1 = 0; iVar1 < 8; iVar1 = iVar1 + 1) {
    FUN_0800d074(&DAT_20003630 + iVar1 * 8);
  }
  DAT_20000754 = 7;
  DAT_20000750 = 0;
  DAT_20000748 = 0;
  FUN_0800d074(&DAT_20000758);
  return;
}



/* ==== 0800d398 FUN_0800d398 ==== */

void FUN_0800d398(void)

{
  int iVar1;
  
  iVar1 = FUN_08008d0c(DAT_20000748);
  DAT_20000750 = *(int *)(&DAT_20003630 + (iVar1 + -1) * 8) + -0x14;
  FUN_08003286(*(int *)(&DAT_20003630 + (iVar1 + -1) * 8) + 8);
  return;
}



/* ==== 0800d3c8 FUN_0800d3c8 ==== */

void FUN_0800d3c8(void)

{
  bool bVar1;
  
  bVar1 = false;
  while (!bVar1) {
    FUN_0800d07a(&DAT_20000760);
    bVar1 = true;
  }
  return;
}



/* ==== 0800d3e4 FUN_0800d3e4 ==== */

void FUN_0800d3e4(void)

{
  return;
}



/* ==== 0800d3e6 FUN_0800d3e6 ==== */

void FUN_0800d3e6(undefined4 param_1)

{
  FUN_0800d568(param_1);
  return;
}



/* ==== 0800d47c FUN_0800d47c ==== */

undefined8 FUN_0800d47c(void)

{
  undefined *puVar1;
  undefined4 uVar2;
  
  puVar1 = &DAT_20003520;
  uVar2 = 0x100;
  FUN_0800d4f4(&DAT_200034a8,"tidle",&DAT_0800d44d,0,&DAT_20003520,0x100,7,0x20);
  FUN_0800d5ac(&DAT_200034a8);
  return CONCAT44(uVar2,puVar1);
}



/* ==== 0800d4b8 FUN_0800d4b8 ==== */

undefined4 FUN_0800d4b8(undefined4 param_1)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  uVar3 = 0xfffffffd;
  uVar1 = FUN_08003208();
  uVar2 = 0;
  do {
    if (3 < uVar2) {
code_r0x0800d4e4:
      FUN_08003210(uVar1);
      return uVar3;
    }
    if ((&DAT_20003620)[uVar2] == 0) {
      (&DAT_20003620)[uVar2] = param_1;
      uVar3 = 0;
      goto code_r0x0800d4e4;
    }
    uVar2 = uVar2 + 1;
  } while( true );
}



/* ==== 0800d4f4 FUN_0800d4f4 ==== */

void FUN_0800d4f4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6,undefined4 param_7
                 ,undefined4 param_8)

{
  FUN_0800d16c(param_1,1,param_2);
  FUN_08008d68(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8);
  return;
}



/* ==== 0800d520 FUN_0800d520 ==== */

undefined4 FUN_0800d520(int param_1)

{
  undefined4 uVar1;
  
  if ((*(byte *)(param_1 + 0x34) & 0xf) == 2) {
    uVar1 = FUN_08003208();
    FUN_0800d0ac(param_1 + 0x14);
    FUN_0800d93c(param_1 + 0x44);
    FUN_08003210(uVar1);
    FUN_0800d264(param_1);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}



/* ==== 0800d55c FUN_0800d55c ==== */

undefined4 FUN_0800d55c(void)

{
  return DAT_20000750;
}



/* ==== 0800d568 FUN_0800d568 ==== */

undefined4 FUN_0800d568(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uStack_10;
  
  uStack_10 = param_1;
  uVar2 = FUN_08003208();
  iVar1 = DAT_20000750;
  FUN_0800d5dc(DAT_20000750);
  FUN_0800d790(iVar1 + 0x44,0,&uStack_10);
  FUN_0800d840(iVar1 + 0x44);
  FUN_08003210(uVar2);
  FUN_0800d1e0();
  if (*(int *)(iVar1 + 0x30) == -2) {
    *(undefined4 *)(iVar1 + 0x30) = 0;
  }
  return 0;
}



/* ==== 0800d5ac FUN_0800d5ac ==== */

undefined4 FUN_0800d5ac(int param_1)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 0x35) = *(undefined1 *)(param_1 + 0x36);
  *(int *)(param_1 + 0x38) = 1 << *(sbyte *)(param_1 + 0x35);
  *(undefined1 *)(param_1 + 0x34) = 2;
  FUN_0800d520(param_1);
  iVar1 = FUN_0800d55c();
  if (iVar1 != 0) {
    FUN_0800d1e0();
  }
  return 0;
}



/* ==== 0800d5dc FUN_0800d5dc ==== */

undefined4 FUN_0800d5dc(int param_1)

{
  undefined4 uVar1;
  
  if ((*(byte *)(param_1 + 0x34) & 0xf) == 1) {
    uVar1 = FUN_08003208();
    FUN_0800d2b8(param_1);
    *(byte *)(param_1 + 0x34) = *(byte *)(param_1 + 0x34) & 0xf0 | 2;
    FUN_0800d93c(param_1 + 0x44);
    FUN_08003210(uVar1);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}



/* ==== 0800d620 FUN_0800d620 ==== */

void FUN_0800d620(int param_1)

{
  *(undefined4 *)(param_1 + 0x30) = 0xfffffffe;
  FUN_0800d0ac(param_1 + 0x14);
  FUN_0800d264(param_1);
  FUN_0800d1e0();
  return;
}



/* ==== 0800d640 FUN_0800d640 ==== */

undefined4 FUN_0800d640(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  
  uVar2 = FUN_08003208();
  iVar1 = DAT_20000750;
  if (((*(byte *)(DAT_20000750 + 0x34) & 0xf) == 1) && (*(int *)(DAT_20000750 + 0x14) != *(int *)(DAT_20000750 + 0x18))) {
    FUN_0800d0ac(DAT_20000750 + 0x14);
    iVar4 = (uint)*(byte *)(iVar1 + 0x35) * 8;
    puVar3 = (undefined4 *)(iVar1 + 0x14);
    **(undefined4 **)(&DAT_20003634 + iVar4) = puVar3;
    *(undefined4 *)(iVar1 + 0x18) = *(undefined4 *)(&DAT_20003634 + iVar4);
    *(undefined4 **)(&DAT_20003634 + iVar4) = puVar3;
    *puVar3 = &DAT_20003630 + iVar4;
    FUN_08003210(uVar2);
    FUN_0800d1e0();
  }
  else {
    FUN_08003210(uVar2);
  }
  return 0;
}



/* ==== 0800d6a4 FUN_0800d6a4 ==== */

undefined4 FUN_0800d6a4(void)

{
  return DAT_20000720;
}



/* ==== 0800d6b0 FUN_0800d6b0 ==== */

void FUN_0800d6b0(void)

{
  int iVar1;
  
  DAT_20000720 = DAT_20000720 + 1;
  iVar1 = FUN_0800d55c();
  *(int *)(iVar1 + 0x40) = *(int *)(iVar1 + 0x40) + -1;
  if (*(int *)(iVar1 + 0x40) == 0) {
    *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar1 + 0x3c);
    FUN_0800d640();
  }
  FUN_0800d6e0();
  return;
}



/* ==== 0800d6e0 FUN_0800d6e0 ==== */

void FUN_0800d6e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  uStack_18 = param_3;
  uStack_14 = param_4;
  FUN_0800d07a(&uStack_18);
  iVar2 = FUN_0800d6a4();
  uVar3 = FUN_08003208();
  while ((iVar5 = FUN_0800d09c(&DAT_20000760), iVar1 = DAT_20000760, iVar5 == 0 &&
         (iVar5 = DAT_20000760 + -0x14, (uint)(iVar2 - *(int *)(DAT_20000760 + 0x14)) < 0x7fffffff))) {
    FUN_08008e2c(iVar5);
    if ((*(byte *)(iVar1 + -0xb) & 2) == 0) {
      *(byte *)(iVar1 + -0xb) = *(byte *)(iVar1 + -0xb) & 0xfe;
    }
    FUN_0800d08e(&uStack_18,iVar1);
    (**(code **)(iVar1 + 8))(*(undefined4 *)(iVar1 + 0xc));
    iVar2 = FUN_0800d6a4();
    iVar4 = FUN_0800d09c(&uStack_18);
    if (((iVar4 == 0) && (FUN_0800d0be(iVar1), (*(byte *)(iVar1 + -0xb) & 2) != 0)) && ((*(byte *)(iVar1 + -0xb) & 1) != 0)) {
      *(byte *)(iVar1 + -0xb) = *(byte *)(iVar1 + -0xb) & 0xfe;
      FUN_0800d840(iVar5);
    }
  }
  FUN_08003210(uVar3);
  return;
}



/* ==== 0800d790 FUN_0800d790 ==== */

undefined4 FUN_0800d790(int param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
                    /* WARNING: Switch is manually overridden */
  switch(param_2) {
  case 0:
    *(undefined4 *)(param_1 + 0x24) = *param_3;
    break;
  case 1:
    *param_3 = *(undefined4 *)(param_1 + 0x24);
    break;
  case 2:
    *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfd;
    break;
  case 3:
    *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) | 2;
    break;
  case 4:
    if ((*(byte *)(param_1 + 9) & 1) == 0) {
      *param_3 = 0;
    }
    else {
      *param_3 = 1;
    }
  }
  FUN_08003210(uVar1);
  return 0;
}



/* ==== 0800d7f0 FUN_0800d7f0 ==== */

undefined4 FUN_0800d7f0(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  FUN_08008e2c(param_1);
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
  FUN_08003210(uVar1);
  FUN_0800d11c(param_1);
  return 0;
}



/* ==== 0800d818 FUN_0800d818 ==== */

void FUN_0800d818(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6)

{
  FUN_0800d16c(param_1,10,param_2,param_4,param_4);
  FUN_08008df0(param_1,param_3,param_4,param_5,param_6);
  return;
}



/* ==== 0800d840 FUN_0800d840 ==== */

/* WARNING: Removing unreachable block (ram,0x0800d8ba) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

longlong FUN_0800d840(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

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
  FUN_08008e2c(param_1);
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
  iVar2 = FUN_0800d6a4();
  *(int *)(param_1 + 0x28) = iVar2 + *(int *)(param_1 + 0x24);
  local_20[0] = &DAT_20000760;
  bVar1 = false;
  while (!bVar1) {
    while ((local_20[0] != DAT_20000764 &&
           ((*(int *)(*local_20[0] + 0x14) == *(int *)(param_1 + 0x28) ||
            (0x7ffffffe < (uint)(*(int *)(*local_20[0] + 0x14) - *(int *)(param_1 + 0x28))))))) {
      local_20[0] = (int *)*local_20[0];
    }
    bVar1 = true;
  }
  uVar3 = DAT_20000768 + 1;
  DAT_20000768 = uVar3;
  FUN_0800d08e(local_20[0],param_1 + 0x14);
  uVar4 = 2;
  for (; (uVar4 < 2 && ((uVar3 & 3) == 0)); uVar3 = uVar3 >> 2) {
    FUN_0800d08e(local_20[1 - uVar4],(1 - uVar4) * 8 + param_1 + 0x14);
    uVar4 = uVar4 + 1;
  }
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) | 1;
  FUN_08003210(local_20[1]);
  return ZEXT48(local_20[0]) << 0x20;
}



/* ==== 0800d93c FUN_0800d93c ==== */

int FUN_0800d93c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((*(byte *)(param_1 + 9) & 1) == 0) {
    iVar1 = (*(byte *)(param_1 + 9) & 1) - 1;
  }
  else {
    uVar2 = FUN_08003208();
    FUN_08008e2c(param_1);
    *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
    FUN_08003210(uVar2);
    iVar1 = 0;
  }
  return iVar1;
}



/* ==== 0800d96c FUN_0800d96c ==== */

void FUN_0800d96c(void)

{
  return;
}



/* ==== 0800d970 FUN_0800d970 ==== */

void FUN_0800d970(void)

{
  DAT_2000058c = DAT_2000058c + 1;
  return;
}



/* ==== 0800d980 FUN_0800d980 ==== */

void FUN_0800d980(void)

{
  DAT_20000590 = DAT_20000590 + 1;
  return;
}



/* ==== 0800d990 FUN_0800d990 ==== */

void FUN_0800d990(void)

{
  FUN_08003f50();
  FUN_08003f68(0xf0,0x20);
  return;
}



/* ==== 0800d9a0 vec23_0800d9a0 ==== */

void vec23_0800d9a0(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006e80(0x17);
  cVar2 = FUN_08006e80(0x37);
  if (cVar1 != '\0') {
    if ((DAT_40044f5e & 0x10) != 0) {
      DAT_40044f5e = DAT_40044f5e & 0xef;
      FUN_08006a20(0x17);
      FUN_0800d96c();
    }
    if ((DAT_40044f5e & 8) != 0) {
      DAT_40044f5e = DAT_40044f5e & 0xf7;
      FUN_08006a20(0x17);
      FUN_0800d970();
    }
  }
  if (cVar2 != '\0') {
    FUN_08006a20(0x37);
    FUN_0800d980();
  }
  return;
}



/* ==== 0800da18 FUN_0800da18 ==== */

void FUN_0800da18(void)

{
  DAT_2000041d = DAT_20001e24;
  DAT_2000041e = (char)((int)(uint)DAT_20001e25 >> 4) * '\n' + (DAT_20001e25 & 0xf);
  DAT_2000041f = (char)((int)(uint)DAT_20001e26 >> 4) * '\n' + (DAT_20001e26 & 0xf);
  DAT_20000420 = (char)((int)(uint)DAT_20001e27 >> 4) * '\n' + (DAT_20001e27 & 0xf);
  DAT_20000421 = (char)((int)(uint)DAT_20001e28 >> 4) * '\n' + (DAT_20001e28 & 0xf);
  DAT_20000422 = (char)((int)(uint)DAT_20001e29 >> 4) * '\n' + (DAT_20001e29 & 0xf);
  DAT_20000423 = (char)((int)(uint)DAT_20001e2a >> 4) * '\n' + (DAT_20001e2a & 0xf);
  DAT_20000424 = (char)((int)(uint)DAT_20001e2b >> 4) * '\n' + (DAT_20001e2b & 0xf);
  return;
}



/* ==== 0800dad4 FUN_0800dad4 ==== */

void FUN_0800dad4(void)

{
  FUN_08003f28();
  return;
}



/* ==== 0800dadc FUN_0800dadc ==== */

void FUN_0800dadc(void)

{
  FUN_08003f50();
  FUN_08003f68(0xf0,0x20);
  return;
}



/* ==== 0800daec FUN_0800daec ==== */

void FUN_0800daec(void)

{
  char cVar1;
  byte extraout_r1;
  byte extraout_r1_00;
  byte extraout_r1_01;
  byte extraout_r1_02;
  byte extraout_r1_03;
  byte extraout_r1_04;
  byte extraout_r1_05;
  
  FUN_0800344e(DAT_20000426,10);
  cVar1 = FUN_0800344e((uint)DAT_20000426 - (uint)extraout_r1,10);
  DAT_2000042d = cVar1 * '\x10' + extraout_r1;
  FUN_0800344e(DAT_20000427,10);
  cVar1 = FUN_0800344e((uint)DAT_20000427 - (uint)extraout_r1_00,10);
  DAT_2000042e = cVar1 * '\x10' + extraout_r1_00;
  FUN_0800344e(DAT_20000428,10);
  cVar1 = FUN_0800344e((uint)DAT_20000428 - (uint)extraout_r1_01,10);
  DAT_2000042f = cVar1 * '\x10' + extraout_r1_01;
  FUN_0800344e(DAT_20000429,10);
  cVar1 = FUN_0800344e((uint)DAT_20000429 - (uint)extraout_r1_02,10);
  DAT_20000430 = cVar1 * '\x10' + extraout_r1_02;
  FUN_0800344e(DAT_2000042a,10);
  cVar1 = FUN_0800344e((uint)DAT_2000042a - (uint)extraout_r1_03,10);
  DAT_20000431 = cVar1 * '\x10' + extraout_r1_03;
  FUN_0800344e(DAT_2000042b,10);
  cVar1 = FUN_0800344e((uint)DAT_2000042b - (uint)extraout_r1_04,10);
  DAT_20000432 = cVar1 * '\x10' + extraout_r1_04;
  FUN_0800344e(DAT_2000042c,10);
  cVar1 = FUN_0800344e((uint)DAT_2000042c - (uint)extraout_r1_05,10);
  DAT_20000433 = cVar1 * '\x10' + extraout_r1_05;
  return;
}



/* ==== 0800dbd8 FUN_0800dbd8 ==== */

undefined4 FUN_0800dbd8(void)

{
  return 0;
}



/* ==== 0800dbdc FUN_0800dbdc ==== */

undefined4 FUN_0800dbdc(void)

{
  return 0;
}



/* ==== 0800dbe8 FUN_0800dbe8 ==== */

undefined4 FUN_0800dbe8(void)

{
  FUN_08003208();
  FUN_0800cfc4();
  FUN_0800d310();
  FUN_0800d3c8();
  FUN_0800d34c();
  FUN_0800cee4();
  FUN_0800d3e4();
  FUN_0800d47c();
  FUN_0800d398();
  return 0;
}



/* ==== 0800dc14 FUN_0800dc14 ==== */

void FUN_0800dc14(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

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
    iVar4 = FUN_080077e0(sVar2);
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
    iVar4 = FUN_080077e0((uStack_18 >> 0x18) + 2000);
    if ((iVar4 == 0) || (uVar5 != 1)) {
      if (uVar3 < (byte)(&DAT_0800fd6c)[uVar5]) break;
      uVar3 = uVar3 - (byte)(&DAT_0800fd6c)[uVar5];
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



/* ==== 0800dd18 FUN_0800dd18 ==== */

void FUN_0800dd18(uint param_1)

{
  if (param_1 < 0x1441c) {
    param_1 = 0x1441c;
  }
  DAT_200003c0 = param_1;
  return;
}



/* ==== 0800dd30 FUN_0800dd30 ==== */

uint FUN_0800dd30(uint param_1,uint param_2,undefined4 param_3,undefined4 param_4)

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



/* ==== 0800dda4 FUN_0800dda4 ==== */

undefined8 FUN_0800dda4(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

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



/* ==== 0800de34 FUN_0800de34 ==== */

void FUN_0800de34(void)

{
  return;
}



/* ==== 0800de38 FUN_0800de38 ==== */

void FUN_0800de38(void)

{
  DAT_20000664 = 0;
  return;
}



/* ==== 0800de44 FUN_0800de44 ==== */

void FUN_0800de44(void)

{
  DAT_2000066c = 0;
  return;
}



/* ==== 0800de50 vec14_0800de50 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec14_0800de50(void)

{
  char local_c;
  
  local_c = (char)(_DAT_40041402 & 1);
  _DAT_40041406 = _DAT_40041402 & 1;
  if (local_c == '\x01') {
    FUN_0800de34(_DAT_40041402 & 1);
  }
  else if ((DAT_20000672 == 0) && (DAT_2000066a < 2)) {
    if (DAT_2000066a == 1) {
      do {
      } while ((_DAT_40041402 & 0x20) == 0);
      if (DAT_20000664 != (undefined1 *)0x0) {
        *DAT_20000664 = DAT_40041512;
        DAT_2000066a = DAT_2000066a - 1;
      }
      FUN_0800de38();
    }
    if (DAT_2000066c != (undefined1 *)0x0) {
      if (((_DAT_4004140a & 0x4000) == 0) || ((_DAT_4004140e & 0x4000) == 0)) {
        do {
        } while ((_DAT_40041402 & 0x40) != 0);
      }
      FUN_0800de44();
    }
  }
  else {
    if (DAT_20000664 != (undefined1 *)0x0) {
      *DAT_20000664 = DAT_40041512;
      DAT_20000664 = DAT_20000664 + 1;
      DAT_2000066a = DAT_2000066a - 1;
    }
    if (DAT_2000066c == (undefined1 *)0x0) {
      if ((_DAT_4004140a & 0x4000) == 0) {
        DAT_40041512 = 0xff;
      }
    }
    else {
      DAT_40041512 = *DAT_2000066c;
      DAT_2000066c = DAT_2000066c + 1;
      DAT_20000672 = DAT_20000672 + -1;
    }
  }
  FUN_08006aa8(0xe);
  return;
}



/* ==== 0800df84 FUN_0800df84 ==== */

void FUN_0800df84(void)

{
  uint uVar1;
  
  if (DAT_200006bc == 0) {
    for (uVar1 = 0; uVar1 < 4; uVar1 = uVar1 + 1 & 0xff) {
      (&DAT_2000050c)[uVar1] = (&DAT_08010136)[uVar1];
    }
    for (uVar1 = 0; uVar1 < 2; uVar1 = uVar1 + 1 & 0xff) {
      (&DAT_20000510)[uVar1] = 0xff;
    }
    DAT_2000053c = 5;
    DAT_200006bc = 0x52;
    DAT_20000538 = 0;
    DAT_20000534 = 0;
    DAT_20000540 = DAT_2000050c;
    FUN_080078ac(1,6);
    FUN_08007e24(1);
  }
  return;
}



/* ==== 0800e00c FUN_0800e00c ==== */

undefined4 FUN_0800e00c(int param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = 0;
  while( true ) {
    if (3 < uVar4) {
      return 1;
    }
    uVar1 = (&DAT_20002406)[uVar4 * 8];
    uVar2 = (&DAT_20002407)[uVar4 * 8];
    uVar3 = FUN_0800bfa8(&DAT_20002400 + uVar4 * 8);
    if (CONCAT11(uVar1,uVar2) != uVar3) break;
    for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1 & 0xffff) {
      *(undefined1 *)(param_1 + uVar4 * 8 + uVar3) = (&DAT_20002400)[uVar4 * 8 + uVar3];
    }
    uVar4 = uVar4 + 1 & 0xffff;
  }
  return 0;
}



/* ==== 0800e074 FUN_0800e074 ==== */

void FUN_0800e074(int param_1)

{
  uint uVar1;
  
  if (((DAT_200006bc == 0) && (1 < param_1)) && (param_1 < 8)) {
    for (uVar1 = 0; uVar1 < 4; uVar1 = uVar1 + 1 & 0xff) {
      (&DAT_2000050c)[uVar1] = *(undefined1 *)(param_1 * 4 + 0x8010116 + uVar1);
    }
    for (uVar1 = 0; uVar1 < 0x20; uVar1 = uVar1 + 1 & 0xff) {
      (&DAT_20000510)[uVar1] = 0xff;
    }
    DAT_2000053c = 0x24;
    DAT_200006bc = 0x242;
    DAT_20000538 = 0;
    DAT_20000534 = 0;
    DAT_20000540 = DAT_2000050c;
    FUN_080078ac(1,6);
    FUN_0800d3e6(2);
    FUN_08007e24(1);
  }
  return;
}



/* ==== 0800e110 FUN_0800e110 ==== */

void FUN_0800e110(void)

{
  uint uVar1;
  
  if (DAT_200006bc == 0) {
    for (uVar1 = 0; uVar1 < 4; uVar1 = uVar1 + 1 & 0xff) {
      (&DAT_2000050c)[uVar1] = (&DAT_0801013a)[uVar1];
    }
    for (uVar1 = 0; uVar1 < 2; uVar1 = uVar1 + 1 & 0xff) {
      (&DAT_20000510)[uVar1] = 0xff;
    }
    DAT_2000053c = 5;
    DAT_200006bc = 0x52;
    DAT_20000538 = 0;
    DAT_20000534 = 0;
    DAT_20000540 = DAT_2000050c;
    FUN_080078ac(1,6);
    FUN_08007e24(1);
  }
  return;
}



/* ==== 0800e198 FUN_0800e198 ==== */

void FUN_0800e198(int param_1,int param_2)

{
  undefined2 uVar1;
  uint uVar2;
  uint uVar3;
  uint local_18;
  
  local_18 = 4;
  if ((DAT_200006bc == 0) && (param_1 < 2)) {
    for (uVar2 = 0; uVar2 < 4; uVar2 = uVar2 + 1 & 0xff) {
      (&DAT_2000050c)[uVar2] = *(undefined1 *)(param_1 * 4 + 0x8010116 + uVar2);
    }
    for (uVar2 = 0; uVar2 < 4; uVar2 = uVar2 + 1 & 0xff) {
      local_18 = local_18 - 1 & 0xff;
      uVar1 = FUN_0800bfa8(uVar2 * 8 + param_2);
      *(char *)(param_2 + uVar2 * 8 + 6) = (char)((ushort)uVar1 >> 8);
      *(char *)(param_2 + uVar2 * 8 + 7) = (char)uVar1;
      for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1 & 0xff) {
        (&DAT_20000510)[local_18 * 8 + uVar3] = *(undefined1 *)(param_2 + uVar2 * 8 + uVar3);
      }
    }
    DAT_2000053c = 0x24;
    DAT_200006bc = 0x242;
    DAT_20000538 = 0;
    DAT_20000534 = 0;
    DAT_20000540 = DAT_2000050c;
    FUN_080078ac(1,6);
    FUN_08007e24(1);
  }
  return;
}



/* ==== 0800e268 FUN_0800e268 ==== */

int FUN_0800e268(int param_1)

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



/* ==== 0800e33c vec8_0800e33c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 vec8_0800e33c(void)

{
  FUN_08006aa8(8);
  _DAT_40041006 = _DAT_40041002 & 7;
  (&DAT_20002830)[DAT_200006a8 & 0x1ff] = DAT_40041112;
  DAT_200006a8 = DAT_200006a8 + 1;
  return DAT_200005a0;
}



/* ==== 0800e394 vec7_0800e394 ==== */

void vec7_0800e394(void)

{
  FUN_08006aa8(7);
  return;
}



/* ==== 0800e3a0 vec11_0800e3a0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 vec11_0800e3a0(void)

{
  FUN_08006aa8(0xb);
  _DAT_40041206 = _DAT_40041202 & 7;
  (&DAT_20002a30)[DAT_200006aa & 0x1ff] = DAT_40041312;
  DAT_200006aa = DAT_200006aa + 1;
  return DAT_200005f8;
}



/* ==== 0800e3f8 vec10_0800e3f8 ==== */

void vec10_0800e3f8(void)

{
  FUN_08006aa8(10);
  return;
}



/* ==== 0800e402 FUN_0800e402 ==== */

void FUN_0800e402(void)

{
  FUN_08008480();
  return;
}



/* ==== 0800e40a FUN_0800e40a ==== */

void FUN_0800e40a(void)

{
  FUN_08008c90(0x1c200);
  FUN_08008c6c(0x2580);
  return;
}



/* ==== 0800e420 FUN_0800e420 ==== */

void FUN_0800e420(void)

{
  ushort uVar1;
  
  uVar1 = FUN_0800343a(DAT_20000464,10);
  if (DAT_20001ee6 == '\0') {
    DAT_200016cd = DAT_200016cd & 0xfb;
    DAT_200016db = DAT_200016db & 0xfb;
  }
  else if (CONCAT11(DAT_20001eeb,DAT_20001eea) < uVar1) {
    if (DAT_20001a7e < DAT_20001eee) {
      DAT_20001a7e = DAT_20001a7e + 2;
    }
    else {
      DAT_200016cd = (DAT_200016cd & 0xfb) + 4;
    }
    if (DAT_20001a7c < DAT_20001eee) {
      DAT_20001a7c = DAT_20001a7c + 2;
    }
    else {
      DAT_200016db = (DAT_200016db & 0xfb) + 4;
    }
  }
  else if (CONCAT11(DAT_20001ee9,DAT_20001ee8) < uVar1) {
    if (DAT_20001a7c < DAT_20001eee) {
      DAT_20001a7c = DAT_20001a7c + 2;
    }
    else {
      DAT_200016db = (DAT_200016db & 0xfb) + 4;
    }
  }
  else if (uVar1 <= CONCAT11(DAT_20001eed,DAT_20001eec)) {
    DAT_20001a7e = 0;
    DAT_20001a7c = 0;
    DAT_200016cd = DAT_200016cd & 0xfb;
    DAT_200016db = DAT_200016db & 0xfb;
  }
  if ((DAT_20001edc == '\0') || (9 < DAT_20001a94)) {
    DAT_200016cd = DAT_200016cd & 0xf7;
    DAT_200016db = DAT_200016db & 0xf7;
  }
  else if (uVar1 < CONCAT11(DAT_20001ee1,DAT_20001ee0)) {
    if (DAT_20001a82 < DAT_20001ee4) {
      DAT_20001a82 = DAT_20001a82 + 2;
    }
    else {
      DAT_200016cd = (DAT_200016cd & 0xf7) + 8;
    }
    if (DAT_20001a80 < DAT_20001ee4) {
      DAT_20001a80 = DAT_20001a80 + 2;
    }
    else {
      DAT_200016db = (DAT_200016db & 0xf7) + 8;
    }
  }
  else if (uVar1 < CONCAT11(DAT_20001edf,DAT_20001ede)) {
    if (DAT_20001a80 < DAT_20001ee4) {
      DAT_20001a80 = DAT_20001a80 + 2;
    }
    else {
      DAT_200016db = (DAT_200016db & 0xf7) + 8;
    }
  }
  else if (CONCAT11(DAT_20001ee3,DAT_20001ee2) <= uVar1) {
    DAT_20001a82 = 0;
    DAT_20001a80 = 0;
    DAT_200016cd = DAT_200016cd & 0xf7;
    DAT_200016db = DAT_200016db & 0xf7;
  }
  return;
}



/* ==== 0800e630 FUN_0800e630 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800e630(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0;
  uVar3 = 0xffff;
  for (uVar1 = 0; uVar1 < 4; uVar1 = uVar1 + 1 & 0xff) {
    if (uVar2 < *(ushort *)(&DAT_2000168b + uVar1 * 2)) {
      uVar2 = (uint)*(ushort *)(&DAT_2000168b + uVar1 * 2);
    }
    if (*(ushort *)(&DAT_2000168b + uVar1 * 2) < uVar3) {
      uVar3 = (uint)*(ushort *)(&DAT_2000168b + uVar1 * 2);
    }
  }
  DAT_200016dd = (char)uVar2;
  DAT_200016de = (char)(uVar2 >> 8);
  DAT_200016df = (char)uVar3;
  DAT_200016e0 = (char)(uVar3 >> 8);
  if (DAT_20001a94 < 0xb) {
    if (DAT_20001ebe == '\0') {
      DAT_200016ce = DAT_200016ce & 0xfd;
      DAT_200016dc = DAT_200016dc & 0xfd;
      DAT_20001a9c = 0;
    }
    else if (CONCAT11(DAT_20001ec9,DAT_20001ec8) < uVar2) {
      if (DAT_20001a9c < 0x31) {
        if (DAT_20001a9c < 0x19) {
          DAT_20001a9c = DAT_20001a9c + 1;
        }
        else {
          DAT_20001a9c = DAT_20001a9c + 1;
          DAT_200016dc = (DAT_200016dc & 0xfd) + 2;
        }
      }
      else {
        DAT_200016ce = (DAT_200016ce & 0xfd) + 2;
        DAT_200016dc = (DAT_200016dc & 0xfd) + 2;
      }
    }
    else if (CONCAT11(DAT_20001ec7,DAT_20001ec6) < uVar2) {
      if (DAT_20001a9c < 0x1a) {
        if (DAT_20001a9c < 0x19) {
          DAT_20001a9c = DAT_20001a9c + 1;
        }
        else {
          DAT_200016dc = (DAT_200016dc & 0xfd) + 2;
        }
      }
      else {
        DAT_20001a9c = DAT_20001a9c - 1;
        DAT_200016dc = (DAT_200016dc & 0xfd) + 2;
      }
    }
    else if (uVar2 <= CONCAT11(DAT_20001ecb,DAT_20001eca)) {
      DAT_200016ce = DAT_200016ce & 0xfd;
      DAT_200016dc = DAT_200016dc & 0xfd;
      DAT_20001a9c = 0;
    }
    if (DAT_20001eb0 == '\0') {
      DAT_200016ce = DAT_200016ce & 0xf7;
      DAT_200016dc = DAT_200016dc & 0xf7;
      DAT_20001a9a = 0;
    }
    else if (uVar3 < CONCAT11(DAT_20001ebb,DAT_20001eba)) {
      if (DAT_20001a9a < 0x31) {
        if (DAT_20001a9a < 0x19) {
          DAT_20001a9a = DAT_20001a9a + 1;
        }
        else {
          DAT_20001a9a = DAT_20001a9a + 1;
          DAT_200016dc = (DAT_200016dc & 0xf7) + 8;
        }
      }
      else {
        DAT_200016ce = (DAT_200016ce & 0xf7) + 8;
        DAT_200016dc = (DAT_200016dc & 0xf7) + 8;
      }
    }
    else if (uVar3 < CONCAT11(DAT_20001eb9,DAT_20001eb8)) {
      if (DAT_20001a9a < 0x1a) {
        if (DAT_20001a9a < 0x19) {
          DAT_20001a9a = DAT_20001a9a + 1;
        }
        else {
          DAT_200016dc = (DAT_200016dc & 0xf7) + 8;
        }
      }
      else {
        DAT_20001a9a = DAT_20001a9a - 1;
      }
    }
    else if (CONCAT11(DAT_20001ebd,DAT_20001ebc) <= uVar3) {
      DAT_200016ce = DAT_200016ce & 0xf7;
      DAT_200016dc = DAT_200016dc & 0xf7;
      DAT_20001a9a = 0;
    }
  }
  else {
    if (DAT_20001ebe == '\0') {
      DAT_200016ce = DAT_200016ce & 0xfe;
      DAT_200016dc = DAT_200016dc & 0xfe;
      DAT_20001a98 = 0;
    }
    else if (CONCAT11(DAT_20001ec3,DAT_20001ec2) < uVar2) {
      if (DAT_20001a98 < 0x31) {
        if (DAT_20001a98 < 0x19) {
          DAT_20001a98 = DAT_20001a98 + 1;
        }
        else {
          DAT_20001a98 = DAT_20001a98 + 1;
          DAT_200016dc = (DAT_200016dc & 0xfe) + 1;
        }
      }
      else {
        DAT_200016ce = (DAT_200016ce & 0xfe) + 1;
        DAT_200016dc = (DAT_200016dc & 0xfe) + 1;
      }
    }
    else if (CONCAT11(DAT_20001ec1,DAT_20001ec0) < uVar2) {
      if (DAT_20001a98 < 0x1a) {
        if (DAT_20001a98 < 0x19) {
          DAT_20001a98 = DAT_20001a98 + 1;
        }
        else {
          DAT_200016dc = (DAT_200016dc & 0xfe) + 1;
        }
      }
      else {
        DAT_20001a98 = DAT_20001a98 - 1;
        DAT_200016dc = (DAT_200016dc & 0xfe) + 1;
      }
    }
    else if (uVar2 <= CONCAT11(DAT_20001ec5,DAT_20001ec4)) {
      DAT_200016ce = DAT_200016ce & 0xfe;
      DAT_200016dc = DAT_200016dc & 0xfe;
      DAT_20001a98 = 0;
    }
    if (DAT_20001eb0 == '\0') {
      DAT_200016ce = DAT_200016ce & 0xfb;
      DAT_200016dc = DAT_200016dc & 0xfb;
      DAT_20001a96 = 0;
    }
    else if (uVar3 < _DAT_20001eb4) {
      if (DAT_20001a96 < 0x31) {
        if (DAT_20001a96 < 0x19) {
          DAT_20001a96 = DAT_20001a96 + 1;
        }
        else {
          DAT_20001a96 = DAT_20001a96 + 1;
          DAT_200016dc = (DAT_200016dc & 0xfb) + 4;
        }
      }
      else {
        DAT_200016ce = (DAT_200016ce & 0xfb) + 4;
        DAT_200016dc = (DAT_200016dc & 0xfb) + 4;
      }
    }
    else if (uVar3 < _DAT_20001eb2) {
      if (DAT_20001a96 < 0x1a) {
        if (DAT_20001a96 < 0x19) {
          DAT_20001a96 = DAT_20001a96 + 1;
        }
        else {
          DAT_200016dc = (DAT_200016dc & 0xfb) + 4;
        }
      }
      else {
        DAT_20001a96 = DAT_20001a96 - 1;
        DAT_200016dc = (DAT_200016dc & 0xfb) + 4;
      }
    }
    else if (_DAT_20001eb6 <= uVar3) {
      DAT_200016ce = DAT_200016ce & 0xfb;
      DAT_200016dc = DAT_200016dc & 0xfb;
      DAT_20001a96 = 0;
    }
  }
  return 0;
}



/* ==== 0800eb80 FUN_0800eb80 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800eb80(void)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  
  if (DAT_20001efa == '\0') {
    DAT_200016cd = DAT_200016cd & 0xfe;
    DAT_200016db = DAT_200016db & 0xfe;
  }
  else {
    uVar1 = FUN_0800344e(DAT_2000045e,10);
    if (CONCAT11(DAT_20001eff,DAT_20001efe) < uVar1) {
      if (DAT_20001a76 < DAT_20001f02) {
        DAT_20001a76 = DAT_20001a76 + 2;
      }
      else {
        DAT_200016cd = (DAT_200016cd & 0xfe) + 1;
      }
      if (DAT_20001a74 < DAT_20001f02) {
        DAT_20001a74 = DAT_20001a74 + 2;
      }
      else {
        DAT_200016db = (DAT_200016db & 0xfe) + 1;
      }
    }
    else if (CONCAT11(DAT_20001efd,DAT_20001efc) < uVar1) {
      if (DAT_20001a74 < DAT_20001f02) {
        DAT_20001a74 = DAT_20001a74 + 2;
      }
      else {
        DAT_200016db = (DAT_200016db & 0xfe) + 1;
      }
    }
    else if (uVar1 <= CONCAT11(DAT_20001f01,DAT_20001f00)) {
      DAT_20001a76 = 0;
      DAT_20001a74 = 0;
      DAT_200016cd = DAT_200016cd & 0xfe;
      DAT_200016db = DAT_200016db & 0xfe;
    }
  }
  if ((DAT_20001ef0 == '\0') || (9 < DAT_20001a94)) {
    DAT_200016cd = DAT_200016cd & 0xfd;
    DAT_200016db = DAT_200016db & 0xfd;
  }
  else {
    uVar1 = FUN_0800344e(DAT_20000460,10);
    if (uVar1 < _DAT_20001ef4) {
      if (DAT_20001a7a < DAT_20001ef8) {
        DAT_20001a7a = DAT_20001a7a + 2;
      }
      else {
        DAT_200016cd = (DAT_200016cd & 0xfd) + 2;
      }
      if (DAT_20001a78 < DAT_20001ef8) {
        DAT_20001a78 = DAT_20001a78 + 2;
      }
      else {
        DAT_200016db = (DAT_200016db & 0xfd) + 2;
      }
    }
    else if (uVar1 < _DAT_20001ef2) {
      if (DAT_20001a78 < DAT_20001ef8) {
        DAT_20001a78 = DAT_20001a78 + 2;
      }
      else {
        DAT_200016db = (DAT_200016db & 0xfd) + 2;
      }
    }
    else if (_DAT_20001ef6 <= uVar1) {
      DAT_20001a7a = 0;
      DAT_20001a78 = 0;
      DAT_200016cd = DAT_200016cd & 0xfd;
      DAT_200016db = DAT_200016db & 0xfd;
    }
  }
  if (DAT_20000460 + 5000 < (uint)DAT_2000045e) {
    if (DAT_20001a8a < 100) {
      DAT_20001a8a = DAT_20001a8a + 1;
    }
    else {
      DAT_200016db = (DAT_200016db & 0xbf) + 0x40;
    }
  }
  else if ((uint)DAT_2000045e < DAT_20000460 + 0x9c4) {
    if (DAT_20001a8a == 0) {
      DAT_200016db = DAT_200016db & 0xbf;
    }
    else {
      DAT_20001a8a = DAT_20001a8a - 1;
    }
  }
  if ((DAT_200016db & 1) == 0) {
    if ((DAT_200016db & 3) >> 1 == 0) {
      for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
        (&DAT_200016ae)[uVar3] = 0;
      }
    }
    else {
      for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
        uVar2 = FUN_0800343a((&DAT_2000235c)[uVar3],10);
        if (uVar2 < _DAT_20001ef2) {
          (&DAT_200016ae)[uVar3] = 1;
        }
        else {
          (&DAT_200016ae)[uVar3] = 0;
        }
      }
    }
  }
  else {
    for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
      uVar2 = FUN_0800343a((&DAT_2000235c)[uVar3],10);
      if (CONCAT11(DAT_20001efd,DAT_20001efc) < uVar2) {
        (&DAT_200016ae)[uVar3] = 2;
      }
      else {
        (&DAT_200016ae)[uVar3] = 0;
      }
    }
  }
  return;
}



/* ==== 0800eeb8 FUN_0800eeb8 ==== */

void FUN_0800eeb8(void)

{
  DAT_200016cd = 0;
  DAT_200016ce = 0;
  DAT_200016d1 = 0;
  DAT_200016db = 0;
  DAT_200016dc = 0;
  DAT_20001a7a = 0;
  DAT_20001a78 = 0;
  DAT_20001a82 = 0;
  DAT_20001a80 = 0;
  DAT_20001a8c = 0;
  return;
}



/* ==== 0800eee4 FUN_0800eee4 ==== */

void FUN_0800eee4(void)

{
  DAT_200016cd = DAT_200016cd & 0xc0;
  DAT_200016ce = 0;
  DAT_200016d1 = 0;
  DAT_200016db = 0;
  DAT_200016dc = 0;
  DAT_20001a7a = 0;
  DAT_20001a78 = 0;
  DAT_20001a82 = 0;
  DAT_20001a80 = 0;
  DAT_20001a8c = 0;
  return;
}



/* ==== 0800ef18 FUN_0800ef18 ==== */

void FUN_0800ef18(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = (uint)CONCAT11(DAT_20001f09,DAT_20001f08) * 10;
  if (uVar1 < 0x1473c) {
    uVar1 = 0x1473c;
  }
  uVar2 = FUN_080033a2(&DAT_200020b0);
  if (uVar1 - 800 < uVar2) {
    FUN_080033c4(uVar1 - 800,&DAT_200020b0);
  }
  uVar2 = FUN_080033a2(&DAT_200020b0);
  if (uVar2 < 0x1441c) {
    FUN_080033c4(0x1441c,&DAT_200020b0);
  }
  if ((DAT_20000468 < 1) || (499 < DAT_20000468)) {
    DAT_20001a86 = 0;
  }
  else if ((DAT_200003c0 + 800 < DAT_20000308) && (DAT_200003c0 < uVar1 - 800)) {
    if (DAT_20001a86 < 100) {
      DAT_20001a86 = DAT_20001a86 + 1;
    }
    else {
      DAT_200003c0 = DAT_200003c0 + 1;
      iVar3 = FUN_080033a2(&DAT_200020b0);
      if (iVar3 + 100U < DAT_200003c0) {
        FUN_080033c4(DAT_200003c0,&DAT_200020b0);
        DAT_20001734 = 1;
      }
    }
  }
  else {
    DAT_20001a86 = 0;
  }
  if ((DAT_20000308 < uVar1) || (DAT_200002d4 < 999)) {
    DAT_20001a84 = 0;
    DAT_200016ce = DAT_200016ce & 0x7f;
  }
  else if (DAT_20001a84 < 600) {
    DAT_20001a84 = DAT_20001a84 + 2;
  }
  else {
    DAT_200016ce = (DAT_200016ce & 0x7f) + 0x80;
  }
  if ((DAT_200002d4 < 100) && (DAT_20001a94 < 10)) {
    if (DAT_20001a88 < 600) {
      DAT_20001a88 = DAT_20001a88 + 2;
    }
    else {
      DAT_200016dc = (DAT_200016dc & 0x7f) + 0x80;
    }
  }
  else {
    DAT_20001a88 = 0;
    DAT_200016dc = DAT_200016dc & 0x7f;
  }
  return;
}



/* ==== 0800f0bc FUN_0800f0bc ==== */

undefined4 FUN_0800f0bc(void)

{
  undefined4 uVar1;
  
  if ((DAT_200016cd & 0xf0) == 0) {
    if ((DAT_200016db & 0x30) == 0) {
      if ((DAT_200016cd & 5) == 0) {
        if ((DAT_200016db & 5) == 0) {
          if ((DAT_200016cd & 10) == 0) {
            if ((DAT_200016db & 10) == 0) {
              if ((DAT_200016ce & 0x33) == 0) {
                if ((DAT_200016dc & 0x53) == 0) {
                  if ((DAT_200016ce & 0x4c) == 0) {
                    if ((DAT_200016dc & 0x2c) == 0) {
                      if ((DAT_200016d1 & 0x20) == 0) {
                        DAT_20001a90 = ((uint)DAT_200016cd << 8 | DAT_200016ce & 0x7f) << 8 | (uint)DAT_200016d1;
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



/* ==== 0800f1a4 FUN_0800f1a4 ==== */

undefined4 FUN_0800f1a4(void)

{
  ushort uVar1;
  
  uVar1 = CONCAT11(DAT_20001698,DAT_20001697);
  if (DAT_20001ea8 == '\0') {
    DAT_200016ce = DAT_200016ce & 0xef;
    DAT_200016dc = DAT_200016dc & 0xbf;
    DAT_20001a9e = 0;
  }
  else if (CONCAT11(DAT_20001ead,DAT_20001eac) < uVar1) {
    if (DAT_20001a9e < 0x31) {
      if (DAT_20001a9e < 0x19) {
        DAT_20001a9e = DAT_20001a9e + 1;
      }
      else {
        DAT_20001a9e = DAT_20001a9e + 1;
        DAT_200016dc = (DAT_200016dc & 0xbf) + 0x40;
      }
    }
    else {
      DAT_200016ce = (DAT_200016ce & 0xef) + 0x10;
      DAT_200016dc = (DAT_200016dc & 0xbf) + 0x40;
    }
  }
  else if (CONCAT11(DAT_20001eab,DAT_20001eaa) < uVar1) {
    if (DAT_20001a9e < 0x1a) {
      if (DAT_20001a9e < 0x19) {
        DAT_20001a9e = DAT_20001a9e + 1;
      }
      else {
        DAT_200016dc = (DAT_200016dc & 0xbf) + 0x40;
      }
    }
    else {
      DAT_20001a9e = DAT_20001a9e - 1;
      DAT_200016dc = (DAT_200016dc & 0xbf) + 0x40;
    }
  }
  else if (uVar1 <= CONCAT11(DAT_20001eaf,DAT_20001eae)) {
    DAT_200016ce = DAT_200016ce & 0xef;
    DAT_200016dc = DAT_200016dc & 0xbf;
    DAT_20001a9e = 0;
  }
  return 0;
}



/* ==== 0800f2f8 FUN_0800f2f8 ==== */

undefined4 FUN_0800f2f8(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = FUN_08009d68();
  if (iVar2 == 0) {
    DAT_200016cd = DAT_200016cd & 0x7f;
  }
  else {
    DAT_200016cd = (DAT_200016cd & 0x7f) + 0x80;
  }
  iVar2 = FUN_08009d04();
  if (iVar2 == 0) {
    DAT_200016cd = DAT_200016cd & 0xbf;
  }
  else {
    DAT_200016cd = (DAT_200016cd & 0xbf) + 0x40;
  }
  if (DAT_20001ecc == '\0') {
    DAT_200016cd = DAT_200016cd & 0xdf;
    DAT_200016db = DAT_200016db & 0xdf;
  }
  else {
    sVar1 = FUN_0800344e(-DAT_20000468,10);
    iVar2 = (int)sVar1;
    if ((int)((uint)CONCAT11(DAT_20001ed1,DAT_20001ed0) * 100) < iVar2) {
      if (DAT_20001a6a < DAT_20001ed2) {
        DAT_20001a6a = DAT_20001a6a + 2;
      }
      else {
        DAT_200016cd = (DAT_200016cd & 0xdf) + 0x20;
      }
      if (DAT_20001a68 < DAT_20001ed2) {
        DAT_20001a68 = DAT_20001a68 + 2;
      }
      else {
        DAT_200016db = (DAT_200016db & 0xdf) + 0x20;
      }
      DAT_20001a6c = 0;
    }
    else if ((int)((uint)CONCAT11(DAT_20001ecf,DAT_20001ece) * 100) < iVar2) {
      if (DAT_20001a68 < DAT_20001ed2) {
        DAT_20001a68 = DAT_20001a68 + 2;
      }
      else {
        DAT_200016db = (DAT_200016db & 0xdf) + 0x20;
      }
      DAT_20001a6c = 0;
    }
    else if (iVar2 < 100) {
      DAT_20001a6a = 0;
      DAT_20001a68 = 0;
      if (DAT_20001a6c < 100) {
        DAT_20001a6c = DAT_20001a6c + 1;
      }
      else {
        DAT_200016db = DAT_200016db & 0xdf;
      }
    }
  }
  if (DAT_20001ed4 == '\0') {
    DAT_200016cd = DAT_200016cd & 0xef;
    DAT_200016db = DAT_200016db & 0xef;
  }
  else {
    sVar1 = FUN_0800344e(DAT_20000468,10);
    iVar2 = (int)sVar1;
    if (DAT_20001a94 < 7) {
      iVar2 = 0;
    }
    if ((int)((uint)CONCAT11(DAT_20001ed9,DAT_20001ed8) * 100) < iVar2) {
      if (DAT_20001a72 < DAT_20001eda) {
        DAT_20001a72 = DAT_20001a72 + 2;
      }
      else {
        DAT_200016cd = (DAT_200016cd & 0xef) + 0x10;
      }
      if (DAT_20001a70 < DAT_20001eda) {
        DAT_20001a70 = DAT_20001a70 + 2;
      }
      else {
        DAT_200016db = (DAT_200016db & 0xef) + 0x10;
      }
    }
    else if ((int)((uint)CONCAT11(DAT_20001ed7,DAT_20001ed6) * 100) < iVar2) {
      if (DAT_20001a70 < DAT_20001eda) {
        DAT_20001a70 = DAT_20001a70 + 2;
      }
      else {
        DAT_200016db = (DAT_200016db & 0xef) + 0x10;
      }
    }
    else if (iVar2 < 100) {
      DAT_20001a72 = 0;
      DAT_20001a70 = 0;
    }
  }
  return 0;
}



/* ==== 0800f558 FUN_0800f558 ==== */

undefined4 FUN_0800f558(void)

{
  int iVar1;
  
  if (CONCAT11(DAT_200016e4,DAT_200016e3) < 0x3d4) {
    if (CONCAT11(DAT_200016e4,DAT_200016e3) < 800) {
      if (DAT_20001a8c == 0) {
        DAT_200016db = DAT_200016db & 0x7f;
      }
      else {
        DAT_20001a8c = DAT_20001a8c - 1;
      }
    }
  }
  else if (DAT_20001a8c < 0x960) {
    DAT_20001a8c = DAT_20001a8c + 1;
  }
  else {
    DAT_200016db = (DAT_200016db & 0x7f) + 0x80;
  }
  iVar1 = FUN_08009d28();
  if (iVar1 == 0) {
    DAT_200016d1 = DAT_200016d1 & 0xdf;
  }
  else {
    DAT_200016d1 = (DAT_200016d1 & 0xdf) + 0x20;
  }
  return 0;
}



/* ==== 0800f60c FUN_0800f60c ==== */

undefined4 FUN_0800f60c(void)

{
  ushort uVar1;
  
  uVar1 = CONCAT11(DAT_2000169a,DAT_20001699);
  if (DAT_20001e94 == '\0') {
    DAT_20001aa2 = 0;
    DAT_200016dc = DAT_200016dc & 0xcf;
    DAT_200016ce = DAT_200016ce & 0x9f;
    DAT_20001aa0 = 0;
  }
  else if (CONCAT11(DAT_20001e9f,DAT_20001e9e) < uVar1) {
    if (DAT_20001aa2 < 0x31) {
      if (DAT_20001aa2 < 0x19) {
        DAT_20001aa2 = DAT_20001aa2 + 1;
      }
      else {
        DAT_20001aa2 = DAT_20001aa2 + 1;
        DAT_200016dc = (DAT_200016dc & 0xef) + 0x10;
      }
    }
    else {
      DAT_200016ce = (DAT_200016ce & 0xdf) + 0x20;
      DAT_200016dc = (DAT_200016dc & 0xef) + 0x10;
    }
    DAT_20001aa0 = 0;
    DAT_200016ce = DAT_200016ce & 0xbf;
    DAT_200016dc = DAT_200016dc & 0xdf;
  }
  else if (CONCAT11(DAT_20001e9d,DAT_20001e9c) < uVar1) {
    if (DAT_20001aa2 < 0x1a) {
      if (DAT_20001aa2 < 0x19) {
        DAT_20001aa2 = DAT_20001aa2 + 1;
      }
      else {
        DAT_200016dc = (DAT_200016dc & 0xef) + 0x10;
      }
    }
    else {
      DAT_20001aa2 = DAT_20001aa2 - 1;
      DAT_200016dc = (DAT_200016dc & 0xef) + 0x10;
    }
    DAT_20001aa0 = 0;
    DAT_200016ce = DAT_200016ce & 0xbf;
    DAT_200016dc = DAT_200016dc & 0xdf;
  }
  else if (CONCAT11(DAT_20001ea1,DAT_20001ea0) < uVar1) {
    DAT_20001aa0 = 0;
    DAT_200016ce = DAT_200016ce & 0xbf;
    DAT_200016dc = DAT_200016dc & 0xdf;
  }
  else if (CONCAT11(DAT_20001e9b,DAT_20001e9a) < uVar1) {
    DAT_20001aa2 = 0;
    DAT_20001aa0 = 0;
    DAT_200016ce = DAT_200016ce & 0x9f;
    DAT_200016dc = DAT_200016dc & 0xcf;
  }
  else if (CONCAT11(DAT_20001e97,DAT_20001e96) < uVar1) {
    DAT_20001aa2 = 0;
    DAT_200016ce = DAT_200016ce & 0xdf;
    DAT_200016dc = DAT_200016dc & 0xef;
  }
  else if (CONCAT11(DAT_20001e99,DAT_20001e98) < uVar1) {
    DAT_200016ce = DAT_200016ce & 0xdf;
    DAT_20001aa2 = 0;
    if (DAT_20001aa0 < 0x1a) {
      if (DAT_20001aa0 < 0x19) {
        DAT_20001aa0 = DAT_20001aa0 + 1;
        DAT_200016dc = DAT_200016dc & 0xef;
      }
      else {
        DAT_200016dc = (DAT_200016dc & 0xcf) + 0x20;
      }
    }
    else {
      DAT_20001aa0 = DAT_20001aa0 - 1;
      DAT_200016dc = (DAT_200016dc & 0xcf) + 0x20;
    }
  }
  else {
    DAT_20001aa2 = 0;
    if (DAT_20001aa0 < 0x31) {
      if (DAT_20001aa0 < 0x19) {
        DAT_20001aa0 = DAT_20001aa0 + 1;
        DAT_200016ce = DAT_200016ce & 0xdf;
        DAT_200016dc = DAT_200016dc & 0xef;
      }
      else {
        DAT_20001aa0 = DAT_20001aa0 + 1;
        DAT_200016ce = DAT_200016ce & 0xdf;
        DAT_200016dc = (DAT_200016dc & 0xcf) + 0x20;
      }
    }
    else {
      DAT_200016ce = (DAT_200016ce & 0x9f) + 0x40;
      DAT_200016dc = (DAT_200016dc & 0xcf) + 0x20;
    }
  }
  return 0;
}



/* ==== 0800f978 FUN_0800f978 ==== */

void FUN_0800f978(void)

{
  DAT_20001aa4 = FUN_08008e94();
  DAT_20001aa6 = 0x32 < DAT_20001aa4;
  return;
}



/* ==== 0800f9a4 FUN_0800f9a4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800f9a4(void)

{
  uint uVar1;
  int extraout_r1;
  int extraout_r1_00;
  
  FUN_0800f2f8();
  uVar1 = FUN_080033a2(&DAT_20001723);
  if (0x1e < uVar1) {
    FUN_0800eb80();
  }
  FUN_0800e420();
  FUN_0800ef18();
  FUN_0800e630();
  FUN_0800f1a4();
  FUN_0800f60c();
  FUN_0800f558();
  if ((DAT_20000468 < 0xc9) || (DAT_200016ed == '\0')) {
    if (DAT_20001a94 != 0) {
      DAT_20001a94 = DAT_20001a94 - 1;
    }
  }
  else if (DAT_20001a94 < 0x14) {
    DAT_20001a94 = DAT_20001a94 + 1;
  }
  if (_DAT_2000170c == 0) {
    DAT_200003f0 = 0;
  }
  else {
    DAT_200003f0 = DAT_200003f0 + 1;
    if (DAT_200003f0 < 1000) {
      FUN_0800344e(DAT_200003f0,0xfa);
      if (extraout_r1 == 0x32) {
        FUN_0800b7c4(0x50);
      }
    }
    else {
      FUN_0800344e(DAT_200003f0,2000);
      if (extraout_r1_00 == 100) {
        FUN_0800b7c4(0x50);
      }
    }
    if (DAT_20001a90 != DAT_200003f4) {
      DAT_200003f0 = 0x14;
    }
  }
  DAT_200003f4 = DAT_20001a90;
  if (DAT_200016e5 < 0x65) {
    if (DAT_200016e5 < 0x50) {
      if (DAT_20001aa7 < 0x32) {
        DAT_20001aa7 = DAT_20001aa7 + 1;
      }
      else {
        DAT_200016d1 = (DAT_200016d1 & 0xf7) + 8;
      }
    }
  }
  else if (DAT_20001aa7 != 0) {
    DAT_20001aa7 = DAT_20001aa7 - 1;
  }
  return 0;
}



/* ==== 0800faf4 vec-14_0800faf4 ==== */

void vec_14_0800faf4(void)

{
  DAT_2000070c = DAT_2000070c + 1;
  return;
}



/* ==== 0800fb3e FUN_0800fb3e ==== */

bool FUN_0800fb3e(undefined4 *param_1)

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



/* ==== 0800fb8c FUN_0800fb8c ==== */

void FUN_0800fb8c(undefined1 *param_1,uint param_2,undefined1 *param_3)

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



/* ==== 0800fbdc vec31_0800fbdc ==== */

/* WARNING: Removing unreachable block (ram,0x0800fbfe) */
/* WARNING: Removing unreachable block (ram,0x0800fc02) */

void vec31_0800fbdc(void)

{
  DAT_4000607c = 0;
  return;
}



/* ==== 0800fc1e FUN_0800fc1e ==== */

undefined4 FUN_0800fc1e(byte *param_1,uint param_2,undefined1 *param_3)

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
      FUN_0800fb8c(param_1,param_2,param_3);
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
        FUN_0800fb3e(uVar2 << 9);
        FUN_0800fb8c(uVar2 << 9,0x200,local_228);
      }
      else {
        FUN_0800fb3e(uVar2 << 9);
        FUN_0800fb3e((uVar2 + 1) * 0x200);
        FUN_0800fb8c(uVar2 << 9,0x400,local_228);
      }
    }
  }
  else {
    local_24 = 0x80;
  }
  return local_24;
}


