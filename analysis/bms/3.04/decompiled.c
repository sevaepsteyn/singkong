/* Automatic Ghidra output, not original source. Types, names and control flow may be wrong. */

/* ==== 080030d0 FUN_080030d0 ==== */

/* WARNING: Removing unreachable block (ram,0x080030e8) */
/* WARNING: Removing unreachable block (ram,0x080030fa) */

void FUN_080030d0(void)

{
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x80035fe)(&DAT_08010728,&DAT_20000200,0x6ac);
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
  FUN_08008040();
  FUN_080030d0();
  FUN_08003130();
                    /* WARNING: Could not recover jumptable at 0x08003102. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x80035fe)(&DAT_08010728,&DAT_20000200,0x6ac);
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
  return 0x20003dc0200038c0;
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
  if (DAT_2000085c != 1) {
    DAT_2000085c = 1;
    DAT_20000854 = param_1;
  }
  DAT_20000858 = param_2;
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
  if (DAT_2000085c != 0) {
    DAT_2000085c = 0;
    if (DAT_20000854 != (int *)0x0) {
      iVar2 = getProcessStackPointer();
      *DAT_20000854 = iVar2 + -0x20;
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
      setProcessStackPointer(*DAT_20000858 + 0x20);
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
  
  DAT_20000858 = param_1;
  DAT_20000854 = 0;
  DAT_2000085c = 1;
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
  FUN_0800d5c4(uVar1);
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
  return &DAT_20003860;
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
  FUN_0800e1c8();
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
  FUN_08006c18(0x16);
  DAT_40045002 = 8;
  DAT_40045006 = 0;
  DAT_40045000 = DAT_40045000 & 0xfe | 1;
  DAT_40045008 = param_1;
  for (uVar3 = 0; uVar3 < param_2; uVar3 = uVar3 + 1) {
    DAT_40045000 = DAT_40045000 | 0x80;
    do {
      iVar2 = FUN_08006e18(0x16);
    } while (iVar2 == 0);
    FUN_08006930(0x16);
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
  
  FUN_08006c18(0x16);
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 | 1;
  DAT_40045000 = 0;
  FUN_08006930(0x16);
  FUN_08008ee8(0x16);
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
  FUN_08006c18(0x16);
  FUN_08006930(0x16);
  FUN_08008ee8(0x16);
  return;
}



/* ==== 080037ac FUN_080037ac ==== */

void FUN_080037ac(void)

{
  FUN_08007830(3,7);
  FUN_08007830(3,8);
  FUN_080037dc();
  FUN_08007a2c(3,7);
  FUN_080037dc();
  FUN_08007830(3,7);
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
  FUN_08007830(3,7);
  FUN_08007a2c(3,8);
  FUN_080037dc();
  FUN_08007a2c(3,7);
  FUN_080037dc();
  FUN_08007830(3,7);
  FUN_080037dc();
  return;
}



/* ==== 08003824 FUN_08003824 ==== */

uint FUN_08003824(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_08007a2c(3,8);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007830(3,7);
    FUN_080037dc();
    FUN_08007a2c(3,7);
    FUN_080037dc();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_08007844(3,8);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08007830(3,7);
  return unaff_r4;
}



/* ==== 08003872 FUN_08003872 ==== */

void FUN_08003872(uint param_1)

{
  byte bVar1;
  
  FUN_08007830(3,7);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007830(3,8);
    }
    else {
      FUN_08007a2c(3,8);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_080037dc();
    FUN_08007a2c(3,7);
    FUN_080037dc();
    FUN_08007830(3,7);
    FUN_080037dc();
  }
  FUN_08007830(3,7);
  return;
}



/* ==== 080038d0 FUN_080038d0 ==== */

undefined4 FUN_080038d0(void)

{
  FUN_08007a2c(3,8);
  FUN_08007a2c(3,7);
  FUN_080037dc();
  FUN_08007830(3,8);
  FUN_080037dc();
  FUN_08007830(3,8);
  FUN_080037dc();
  return 1;
}



/* ==== 08003902 FUN_08003902 ==== */

void FUN_08003902(void)

{
  FUN_08007830(3,7);
  FUN_08007830(3,8);
  FUN_080037dc();
  FUN_08007a2c(3,7);
  FUN_080037dc();
  FUN_08007a2c(3,8);
  FUN_080037dc();
  return;
}



/* ==== 08003932 FUN_08003932 ==== */

undefined4 FUN_08003932(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_08007a2c(3,8);
  FUN_080037dc();
  FUN_08007a2c(3,7);
  FUN_080037dc();
  do {
    iVar1 = FUN_08007844(3,8);
    if (iVar1 == 0) {
      FUN_08007830(3,7);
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
  FUN_0800785c(0,10);
  FUN_0800785c(3,9,5);
  FUN_08007830(3,9);
  FUN_0800785c(3,7,5);
  FUN_08007830(3,7);
  FUN_0800785c(3,8,5);
  FUN_08007830(3,8);
  return;
}



/* ==== 080039ba FUN_080039ba ==== */

void FUN_080039ba(void)

{
  FUN_0800785c(3,9,4);
  FUN_0800785c(3,7,5);
  FUN_0800785c(3,8,5);
  FUN_08007a2c(3,9);
  FUN_08007a2c(3,8);
  FUN_08007a2c(3,7);
  return;
}



/* ==== 080039f4 FUN_080039f4 ==== */

undefined4 FUN_080039f4(void)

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



/* ==== 08003a66 FUN_08003a66 ==== */

undefined4 FUN_08003a66(int param_1)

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



/* ==== 08003aba FUN_08003aba ==== */

short FUN_08003aba(void)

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



/* ==== 08003af8 FUN_08003af8 ==== */

undefined4 FUN_08003af8(void)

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



/* ==== 08003b32 FUN_08003b32 ==== */

undefined4 FUN_08003b32(void)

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



/* ==== 08003ba4 FUN_08003ba4 ==== */

void FUN_08003ba4(void)

{
  FUN_080039ba();
  return;
}



/* ==== 08003bac FUN_08003bac ==== */

void FUN_08003bac(void)

{
  uint uVar1;
  
  if (DAT_2000057c == '\0') {
    FUN_08003af8();
    DAT_2000057c = '\x01';
  }
  else if (DAT_2000057c == '\x01') {
    uVar1 = FUN_08003aba();
    if ((uVar1 & 1) != 0) {
      if ((uVar1 & 0x800) == 0) {
        FUN_080039f4();
      }
      else {
        FUN_08003b32();
        DAT_2000057c = '\x03';
      }
    }
  }
  else if (DAT_2000057c == '\x02') {
    FUN_08003b32();
    DAT_2000057c = '\x03';
  }
  else if (DAT_2000057c == '\x03') {
    FUN_08003a66(&DAT_2000057e);
    FUN_0800b98c();
    DAT_2000057c = '\0';
  }
  return;
}



/* ==== 08003c28 FUN_08003c28 ==== */

void FUN_08003c28(void)

{
  FUN_08003976();
  return;
}



/* ==== 08003c30 FUN_08003c30 ==== */

void FUN_08003c30(void)

{
  FUN_080039ba();
  return;
}



/* ==== 08003c38 FUN_08003c38 ==== */

void FUN_08003c38(void)

{
  FUN_08007830(3,0xb);
  FUN_08007830(3,10);
  FUN_08003c68();
  FUN_08007a2c(3,0xb);
  FUN_08003c68();
  FUN_08007830(3,0xb);
  FUN_08003c68();
  return;
}



/* ==== 08003c68 FUN_08003c68 ==== */

void FUN_08003c68(void)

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



/* ==== 08003c80 FUN_08003c80 ==== */

void FUN_08003c80(void)

{
  FUN_08007830(3,0xb);
  FUN_08007a2c(3,10);
  FUN_08003c68();
  FUN_08007a2c(3,0xb);
  FUN_08003c68();
  FUN_08007830(3,0xb);
  FUN_08003c68();
  return;
}



/* ==== 08003cb0 FUN_08003cb0 ==== */

uint FUN_08003cb0(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_08007a2c(3,10);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007830(3,0xb);
    FUN_08003c68();
    FUN_08007a2c(3,0xb);
    FUN_08003c68();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_08007844(3,10);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08007830(3,0xb);
  return unaff_r4;
}



/* ==== 08003cfe FUN_08003cfe ==== */

void FUN_08003cfe(uint param_1)

{
  byte bVar1;
  
  FUN_08007830(3,0xb);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007830(3,10);
    }
    else {
      FUN_08007a2c(3,10);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08003c68();
    FUN_08007a2c(3,0xb);
    FUN_08003c68();
    FUN_08007830(3,0xb);
    FUN_08003c68();
  }
  FUN_08007830(3,0xb);
  return;
}



/* ==== 08003d5c FUN_08003d5c ==== */

undefined4 FUN_08003d5c(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_08007a2c(3,10);
  FUN_08007a2c(3,0xb);
  FUN_08003c68();
  iVar1 = FUN_08007844(3,10);
  uVar2 = 0;
  if (iVar1 != 0) {
    FUN_08007830(3,10);
    FUN_08003c68();
    iVar1 = FUN_08007844(3,10);
    if (iVar1 == 0) {
      FUN_08007830(3,10);
      FUN_08003c68();
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* ==== 08003dac FUN_08003dac ==== */

void FUN_08003dac(void)

{
  FUN_08007830(3,0xb);
  FUN_08007830(3,10);
  FUN_08003c68();
  FUN_08007a2c(3,0xb);
  FUN_08003c68();
  FUN_08007a2c(3,10);
  FUN_08003c68();
  return;
}



/* ==== 08003ddc FUN_08003ddc ==== */

undefined4 FUN_08003ddc(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_08007a2c(3,10);
  FUN_08003c68();
  FUN_08007a2c(3,0xb);
  FUN_08003c68();
  do {
    iVar1 = FUN_08007844(3,10);
    if (iVar1 == 0) {
      FUN_08007830(3,0xb);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_08003dac();
  return 0;
}



/* ==== 08003e20 FUN_08003e20 ==== */

void FUN_08003e20(void)

{
  FUN_0800785c(3,0xb,5);
  FUN_08007a2c(3,0xb);
  FUN_0800785c(3,10,5);
  FUN_08007a2c(3,10);
  return;
}



/* ==== 08003e48 FUN_08003e48 ==== */

void FUN_08003e48(void)

{
  FUN_0800785c(3,0xb,5);
  FUN_0800785c(3,10,5);
  return;
}



/* ==== 08003e60 FUN_08003e60 ==== */

undefined4 FUN_08003e60(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_08003d5c();
  if (iVar1 == 0) {
    FUN_08003dac();
    uVar2 = 0;
  }
  else {
    FUN_08003cfe(100);
    iVar1 = FUN_08003ddc();
    if (iVar1 == 0) {
      FUN_08003dac();
      uVar2 = 0;
    }
    else {
      FUN_08003cfe(param_1);
      iVar1 = FUN_08003ddc();
      if (iVar1 == 0) {
        FUN_08003dac();
        uVar2 = 0;
      }
      else {
        FUN_08003cfe(param_2);
        iVar1 = FUN_08003ddc();
        if (iVar1 == 0) {
          FUN_08003dac();
          uVar2 = 0;
        }
        else {
          FUN_08003dac();
          uVar2 = 1;
        }
      }
    }
  }
  return uVar2;
}



/* ==== 08003ec0 FUN_08003ec0 ==== */

undefined4 FUN_08003ec0(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_08003d5c();
  if (iVar2 == 0) {
    FUN_08003dac();
    uVar3 = 0;
  }
  else {
    FUN_08003cfe(0x65);
    iVar2 = FUN_08003ddc();
    if (iVar2 == 0) {
      FUN_08003dac();
      uVar3 = 0;
    }
    else {
      for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1 & 0xff) {
        uVar1 = FUN_08003cb0();
        *(undefined1 *)(param_1 + uVar4) = uVar1;
        if (uVar4 + 1 < 8) {
          FUN_08003c38();
        }
        else {
          FUN_08003c80();
        }
      }
      FUN_08003dac();
      uVar3 = 1;
    }
  }
  return uVar3;
}



/* ==== 08003f14 FUN_08003f14 ==== */

undefined4 FUN_08003f14(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = FUN_08003d5c();
  if (iVar1 == 0) {
    FUN_08003dac();
    uVar2 = 0;
  }
  else {
    FUN_08003cfe(100);
    iVar1 = FUN_08003ddc();
    if (iVar1 == 0) {
      FUN_08003dac();
      uVar2 = 0;
    }
    else {
      FUN_08003cfe(0);
      iVar1 = FUN_08003ddc();
      if (iVar1 == 0) {
        FUN_08003dac();
        uVar2 = 0;
      }
      else {
        for (uVar3 = 0; uVar3 < 7; uVar3 = uVar3 + 1 & 0xff) {
          FUN_08003cfe(*(undefined1 *)(param_1 + uVar3));
          iVar1 = FUN_08003ddc();
          if (iVar1 == 0) {
            FUN_08003dac();
            return 0;
          }
        }
        FUN_08003dac();
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}



/* ==== 08003f80 FUN_08003f80 ==== */

void FUN_08003f80(void)

{
  undefined2 uVar1;
  int iVar2;
  
  DAT_2000187a = 0;
  DAT_2000182e = 1;
  DAT_20001830 = 0;
  DAT_20001831 = 0;
  DAT_20001834 = 0x30;
  DAT_20001835 = 0x30;
  FUN_08007cb8();
  FUN_08007d04();
  uVar1 = FUN_08007de0(DAT_2000188a,DAT_2000188c);
  DAT_200017ea = (undefined1)uVar1;
  DAT_200017eb = (undefined1)((ushort)uVar1 >> 8);
  DAT_20001826 = 0;
  DAT_20001827 = 0;
  DAT_2000183e = 0;
  DAT_20001845 = 0;
  DAT_20001846 = 0;
  DAT_2000183f = 0;
  DAT_20001840 = 0;
  FUN_080033c4(0,&DAT_2000186e);
  FUN_0800f2f0();
  DAT_20001858 = 0;
  DAT_20001880 = 0;
  iVar2 = FUN_0800c6a8();
  if (iVar2 != 0) {
    DAT_20001859 = 1;
    FUN_0800c6d0();
  }
  DAT_2000187c = 0;
  DAT_2000187d = 0;
  DAT_20001881 = 1;
  FUN_0800b6f8();
  return;
}



/* ==== 08004018 FUN_08004018 ==== */

void FUN_08004018(void)

{
  undefined2 uVar1;
  
  DAT_2000187a = 0;
  DAT_2000182e = 1;
  DAT_20001830 = 0;
  DAT_20001831 = 0;
  DAT_20001834 = 0x30;
  DAT_20001835 = 0x30;
  FUN_08007d04();
  uVar1 = FUN_08007de0(DAT_2000188a,DAT_2000188c);
  DAT_200017ea = (undefined1)uVar1;
  DAT_200017eb = (undefined1)((ushort)uVar1 >> 8);
  DAT_20001826 = 0;
  DAT_20001827 = 0;
  DAT_2000183e = 0;
  DAT_20001845 = 0;
  DAT_20001846 = 0;
  DAT_2000183f = 0;
  DAT_20001840 = 0;
  FUN_080033c4(0,&DAT_2000186e);
  DAT_20001841 = 0;
  DAT_20001842 = 0;
  FUN_0800f31c();
  DAT_20001858 = 1;
  DAT_20001880 = 0;
  return;
}



/* ==== 08004094 FUN_08004094 ==== */

undefined8 FUN_08004094(int param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  if ((int)param_2 < 2) {
    uVar1 = 0;
  }
  else {
    DAT_20002810 = 0xa5;
    for (uVar2 = 0; (int)uVar2 < (int)param_2; uVar2 = uVar2 + 1 & 0xffff) {
      (&DAT_20002811)[uVar2] = *(undefined1 *)(param_1 + uVar2);
    }
    param_2 = param_2 + 1 & 0xffff;
    DAT_20000690 = DAT_20000690 + 1;
    FUN_08004768(0xb,9,0,0,param_2,&DAT_20002810,&DAT_40041110);
    uVar1 = FUN_080042a8(0xb);
  }
  return CONCAT44(param_2,uVar1);
}



/* ==== 080040f4 FUN_080040f4 ==== */

undefined8 FUN_080040f4(int param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  if ((int)param_2 < 2) {
    uVar1 = 0;
  }
  else {
    DAT_20002810 = 0xaa;
    for (uVar2 = 0; (int)uVar2 < (int)param_2; uVar2 = uVar2 + 1 & 0xffff) {
      (&DAT_20002811)[uVar2] = *(undefined1 *)(param_1 + uVar2);
    }
    param_2 = param_2 + 1 & 0xffff;
    DAT_20000690 = DAT_20000690 + 1;
    FUN_08004768(0xb,9,0,0,param_2,&DAT_20002810,&DAT_40041110);
    uVar1 = FUN_080042a8(0xb);
  }
  return CONCAT44(param_2,uVar1);
}



/* ==== 08004154 FUN_08004154 ==== */

undefined8 FUN_08004154(int param_1,int param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  if (param_2 < 2) {
    uVar1 = 0;
  }
  else {
    for (uVar2 = 0; (int)uVar2 < param_2; uVar2 = uVar2 + 1 & 0xffff) {
      (&DAT_20002610)[uVar2] = *(undefined1 *)(param_1 + uVar2);
    }
    DAT_2000068a = DAT_2000068a + 1;
    FUN_08004768(0xd,0xb,0,0,param_2,&DAT_20002610,&DAT_40041310);
    uVar1 = FUN_080042a8(0xd);
  }
  return CONCAT44(param_2,uVar1);
}



/* ==== 080041ac FUN_080041ac ==== */

undefined4 FUN_080041ac(void)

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
    switch((uint)*(byte *)((int)&DAT_080040ec + uVar3 + 2) * 2) {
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



/* ==== 08004260 FUN_08004260 ==== */

void FUN_08004260(void)

{
  FUN_0800e830();
  return;
}



/* ==== 08004268 FUN_08004268 ==== */

void FUN_08004268(void)

{
  FUN_0800e824();
  FUN_0800785c(2,3);
  FUN_0800785c(2,4,3);
  FUN_0800785c(1,0,5);
  FUN_08007830(1,0);
  FUN_0800785c(7,2,3);
  return;
}



/* ==== 080042a0 FUN_080042a0 ==== */

void FUN_080042a0(void)

{
  FUN_0800e830();
  return;
}



/* ==== 080042a8 FUN_080042a8 ==== */

void FUN_080042a8(int param_1)

{
  DAT_4000500c = 0xf1;
  (&DAT_40005010)[(int)(((uint)(param_1 >> 0x1f) >> 0x1d) + param_1) >> 3] =
       (char)(1 << (param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1d) + param_1) >> 3) * -8 & 0xffU));
  DAT_4000500c = 0;
  return;
}



/* ==== 080042e0 FUN_080042e0 ==== */

void FUN_080042e0(void)

{
  FUN_080080d8(1);
  return;
}



/* ==== 080042ea vec13_080042ea ==== */

void vec13_080042ea(void)

{
  FUN_08006ac8(0xd);
  return;
}



/* ==== 080042f4 FUN_080042f4 ==== */

void FUN_080042f4(void)

{
  DAT_40021001 = 0xac;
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
  uint uVar7;
  
  DAT_20001856 = 1;
  iVar5 = FUN_080033a2(&DAT_2000186e);
  FUN_080033c4(iVar5 + 1,&DAT_2000186e);
  uVar6 = FUN_080033a2(&DAT_2000186e);
  if ((uVar6 & 3) == 0) {
    iVar5 = FUN_080033a2(&DAT_2000220c);
    FUN_080033c4(iVar5 + 1,&DAT_2000220c);
  }
  if (DAT_2000187a != '\0') {
    DAT_2000187a = DAT_2000187a + -1;
  }
                    /* WARNING: Switch is manually overridden */
  switch(DAT_20001880) {
  case 0:
    FUN_08007a2c(2,6);
  case 1:
    iVar5 = FUN_0800cb5c();
    if (iVar5 == 0) {
      FUN_0800cb38(1);
      DAT_2000187e = '\x01';
    }
    else {
      iVar5 = FUN_080033a2(&DAT_200021f4);
      if (iVar5 != 0x20220430) {
        FUN_0800cb38(0);
        DAT_2000187e = '\x01';
      }
    }
    if (CONCAT11(DAT_2000187d,DAT_2000187c) == 0) {
      FUN_080092cc(DAT_20002008,(uint)DAT_2000200a * 0x19,0x28,5000,CONCAT11(DAT_200020ef,DAT_200020ee),(uint)DAT_20002006 * 0x19);
    }
    else {
      FUN_080092cc(10,500,0x14,1000,CONCAT11(DAT_200020ef,DAT_200020ee),900);
    }
    FUN_08009728((uint)CONCAT11(DAT_20002069,DAT_20002068) * 10,(uint)CONCAT11(DAT_2000206b,DAT_2000206a) * 10);
    DAT_200020a1 = 0;
    iVar5 = FUN_0800d32c();
    if (iVar5 == 0) {
      FUN_0800d308();
      DAT_2000187f = '\x01';
    }
    if (DAT_20001881 != '\0') {
      DAT_20001881 = '\0';
      iVar5 = FUN_080033a2(&DAT_20002204);
      FUN_080033c4(iVar5 + 1,&DAT_20002204);
      DAT_2000187f = '\x01';
    }
    FUN_080033a2(&DAT_20002214);
    FUN_0800e2f8();
    iVar5 = FUN_080033a2(&DAT_20002208);
    uVar4 = FUN_0800e3a0(_DAT_200017ea,iVar5 + (uint)CONCAT11(DAT_20001883,DAT_20001882));
    DAT_200017e6 = (undefined1)uVar4;
    DAT_200017e7 = (undefined1)((ushort)uVar4 >> 8);
    if (DAT_20001c0a != '\0') {
      DAT_20001811 = (DAT_20001811 & 0xf7) + 8;
    }
    DAT_20001880 = 2;
  case 9:
    break;
  case 2:
    uVar6 = FUN_080033a2(&DAT_2000186e);
    if (0x14 < uVar6) {
      if (DAT_20001858 == '\0') {
        FUN_0800ba10(1);
      }
      else {
        FUN_0800ba10(0x30);
      }
      DAT_20001880 = 3;
    }
  case 3:
    uVar6 = FUN_080033a2(&DAT_2000186e);
    if (10 < uVar6) {
      FUN_0800fe28();
    }
    FUN_0800b20c();
    iVar5 = FUN_0800ace4();
    if ((iVar5 == 4) || (iVar5 == 5)) {
      FUN_08007e90();
      DAT_20000540 = '\x01';
      DAT_20001880 = (undefined1)iVar5;
    }
    break;
  case 4:
    if (DAT_20000540 == '\0') {
      DAT_20001880 = 3;
    }
    break;
  case 5:
    if (DAT_20000540 == '\0') {
      DAT_20001880 = 3;
    }
    break;
  case 6:
    break;
  case 7:
    break;
  case 8:
  }
  uVar6 = FUN_08007844(0,3);
  DAT_2000182a = ~(byte)(uVar6 >> 3) & 1;
  uVar6 = FUN_08007844(2,5);
  DAT_20001828 = (undefined1)((uVar6 & 0x20) >> 5);
  uVar6 = FUN_08007844(2,10);
  DAT_20001829 = ~(byte)(uVar6 >> 10) & 1;
  uVar6 = FUN_08007844(2,7);
  sVar2 = CONCAT11(DAT_20001840,DAT_2000183f);
  sVar1 = CONCAT11(DAT_20001827,DAT_20001826);
  bVar3 = ~(byte)(uVar6 >> 7);
  DAT_2000182b = bVar3 & 1;
  DAT_2000180f = bVar3 << 7 | DAT_2000180f & 0x7f;
  if (0 < (int)((int)((uint)DAT_20001827 << 0x18) >> 0x10 | (uint)DAT_20001826)) {
    sVar1 = ((ushort)(((uint)DAT_20001827 << 0x18) >> 0x10) | (ushort)DAT_20001826) - 1;
    DAT_2000185a = 1;
  }
  DAT_20001827 = (byte)((ushort)sVar1 >> 8);
  DAT_20001826 = (byte)sVar1;
  if (0 < (int)((int)((uint)DAT_20001840 << 0x18) >> 0x10 | (uint)DAT_2000183f)) {
    sVar2 = ((ushort)(((uint)DAT_20001840 << 0x18) >> 0x10) | (ushort)DAT_2000183f) - 1;
  }
  DAT_20001840 = (byte)((ushort)sVar2 >> 8);
  DAT_2000183f = (byte)sVar2;
  if ('\0' < DAT_2000183a) {
    DAT_2000183a = DAT_2000183a + -1;
  }
  iVar5 = FUN_0800344e(DAT_200005d0,10);
  if (iVar5 < (int)(uint)CONCAT11(DAT_20002073,DAT_20002072)) {
    sVar1 = ((ushort)(((uint)DAT_20001842 << 0x18) >> 0x10) | (ushort)DAT_20001841) + 1;
  }
  else {
    sVar1 = 0;
  }
  DAT_20001842 = (byte)((ushort)sVar1 >> 8);
  DAT_20001841 = (byte)sVar1;
  uVar6 = FUN_0800343a(DAT_200005d4,0x14);
  uVar7 = FUN_0800344e((uint)CONCAT11(DAT_20002073,DAT_20002072) << 2,5);
  if (uVar6 < uVar7) {
    sVar1 = ((ushort)(((uint)DAT_20001844 << 0x18) >> 0x10) | (ushort)DAT_20001843) + 1;
  }
  else {
    sVar1 = 0;
  }
  DAT_20001844 = (byte)((ushort)sVar1 >> 8);
  DAT_20001843 = (byte)sVar1;
  if (DAT_2000187e != '\0') {
    FUN_0800cbc4();
    sVar1 = CONCAT11(DAT_20001844,DAT_20001843);
    DAT_2000187e = '\0';
  }
  DAT_20001844 = (byte)((ushort)sVar1 >> 8);
  DAT_20001843 = (byte)sVar1;
  if (DAT_2000187f != '\0') {
    FUN_0800d35c();
    sVar1 = CONCAT11(DAT_20001844,DAT_20001843);
    DAT_2000187f = '\0';
  }
  DAT_20001844 = (byte)((ushort)sVar1 >> 8);
  DAT_20001843 = (byte)sVar1;
  return;
}



/* ==== 08004768 FUN_08004768 ==== */

void FUN_08004768(int param_1,int param_2,ushort param_3,short param_4,undefined2 param_5,uint param_6,uint param_7)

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



/* ==== 0800487c FUN_0800487c ==== */

void FUN_0800487c(undefined4 param_1)

{
  undefined1 uVar1;
  undefined1 extraout_var;
  undefined1 extraout_var_02;
  undefined1 extraout_var_00;
  undefined1 extraout_var_01;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  DAT_20001a98 = 0;
  DAT_20001a99 = 0;
  DAT_20001a9a = 0x14;
  uVar3 = 3;
  for (uVar4 = 0; uVar4 < 0x14; uVar4 = uVar4 + 1 & 0xff) {
    FUN_0800343a((&DAT_200024c0)[uVar4],10);
    (&DAT_20001a98)[uVar3] = extraout_var;
    uVar1 = FUN_0800343a((&DAT_200024c0)[uVar4],10);
    (&DAT_20001a99)[uVar3] = uVar1;
    uVar3 = uVar3 + 2 & 0xffff;
  }
  (&DAT_20001a98)[uVar3] = 8;
  uVar3 = uVar3 + 1;
  for (uVar4 = 0; uVar3 = uVar3 & 0xffff, uVar4 < 8; uVar4 = uVar4 + 1 & 0xff) {
    (&DAT_20001a98)[uVar3] = (char)((ushort)*(undefined2 *)(&DAT_200017cb + uVar4 * 2) >> 8);
    (&DAT_20001a99)[uVar3] = (&DAT_200017cb)[uVar4 * 2];
    uVar3 = uVar3 + 2;
  }
  (&DAT_20001a98)[uVar3] = DAT_200017e0;
  (&DAT_20001a99)[uVar3] = DAT_200017df;
  uVar3 = uVar3 + 2 & 0xffff;
  (&DAT_20001a98)[uVar3] = DAT_200017e2;
  (&DAT_20001a99)[uVar3] = DAT_200017e1;
  uVar3 = uVar3 + 2 & 0xffff;
  FUN_0800344e(CONCAT11(DAT_200017e4,DAT_200017e3),10);
  (&DAT_20001a98)[uVar3] = extraout_var_00;
  uVar1 = FUN_0800344e(CONCAT11(DAT_200017e4,DAT_200017e3),10);
  (&DAT_20001a99)[uVar3] = uVar1;
  uVar3 = uVar3 + 2 & 0xffff;
  (&DAT_20001a98)[uVar3] = 0;
  uVar3 = uVar3 + 1 & 0xffff;
  FUN_0800344e(CONCAT11(DAT_200017e7,DAT_200017e6),10);
  (&DAT_20001a98)[uVar3] = extraout_var_01;
  uVar1 = FUN_0800344e(CONCAT11(DAT_200017e7,DAT_200017e6),10);
  (&DAT_20001a99)[uVar3] = uVar1;
  uVar4 = uVar3 + 2 & 0xffff;
  iVar2 = FUN_080033a2(&DAT_20002208);
  uVar3 = iVar2 + (uint)CONCAT11(DAT_20001883,DAT_20001882) & 0xffff;
  DAT_200017e8 = (undefined1)uVar3;
  DAT_200017e9 = (undefined1)(uVar3 >> 8);
  (&DAT_20001a98)[uVar4] = DAT_200017e9;
  (&DAT_20001a99)[uVar4] = DAT_200017e8;
  uVar3 = uVar4 + 2 & 0xffff;
  FUN_0800344e(CONCAT11(DAT_200017eb,DAT_200017ea),10);
  (&DAT_20001a98)[uVar3] = extraout_var_02;
  uVar1 = FUN_0800344e(CONCAT11(DAT_200017eb,DAT_200017ea),10);
  (&DAT_20001a99)[uVar3] = uVar1;
  FUN_08005d78(param_1,0x42,&DAT_20001a98,uVar3 + 2 & 0xffff);
  return;
}



/* ==== 08004a88 FUN_08004a88 ==== */

void FUN_08004a88(undefined4 param_1)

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
  FUN_08005d78(param_1,0xc1,&local_20,0x14);
  return;
}



/* ==== 08004acc FUN_08004acc ==== */

void FUN_08004acc(undefined4 param_1)

{
  undefined1 auStack_1c [20];
  
  FUN_08003150(auStack_1c,"KSS16+A-3057-3.04",0x14);
  FUN_08005d78(param_1,0xc1,auStack_1c,0x14);
  return;
}



/* ==== 08004af0 FUN_08004af0 ==== */

void FUN_08004af0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  undefined4 local_18;
  undefined4 local_14;
  
  DAT_20001a98 = 0;
  DAT_20001a99 = 0;
  DAT_20001a9a = 0x14;
  uVar2 = 3;
  for (uVar1 = 0; uVar1 < 0x14; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_20001a98)[uVar2] = (&DAT_200017ee)[uVar1];
    uVar2 = uVar2 + 1 & 0xffff;
  }
  (&DAT_20001a98)[uVar2] = 8;
  for (uVar1 = 0; uVar2 = uVar2 + 1 & 0xffff, uVar1 < 8; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_20001a98)[uVar2] = (&DAT_20001802)[uVar1];
  }
  (&DAT_20001a98)[uVar2] = DAT_2000180a;
  uVar1 = uVar2 + 1 & 0xffff;
  (&DAT_20001a98)[uVar1] = DAT_2000180b;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_20001a98)[uVar1] = DAT_2000180c;
  for (uVar2 = 0; uVar1 = uVar1 + 1 & 0xffff, uVar2 < 5; uVar2 = uVar2 + 1 & 0xff) {
    (&DAT_20001a98)[uVar1] = (&DAT_2000180d)[uVar2];
  }
  local_18 = param_3;
  local_14 = param_4;
  FUN_0800a1f8(&local_18);
  DAT_20001813 = (undefined1)local_18;
  DAT_20001814 = (undefined1)((uint)local_18 >> 8);
  DAT_20001815 = (undefined1)((uint)local_18 >> 0x10);
  DAT_20001816 = (undefined1)((uint)local_18 >> 0x18);
  DAT_20001817 = (undefined1)local_14;
  DAT_20001818 = (undefined1)((uint)local_14 >> 8);
  (&DAT_20001a98)[uVar1] = DAT_20001813;
  (&DAT_20001a99)[uVar1] = DAT_20001814;
  uVar1 = uVar1 + 2;
  for (uVar2 = 0; uVar1 = uVar1 & 0xffff, uVar2 < 2; uVar2 = uVar2 + 1 & 0xff) {
    (&DAT_20001a98)[uVar1] = (&DAT_2000181b)[uVar2];
    uVar1 = uVar1 + 1;
  }
  (&DAT_20001a98)[uVar1] = 1;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_20001a98)[uVar1] = 0x14;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_20001a98)[uVar1] = 0;
  uVar1 = uVar1 + 1 & 0xffff;
  (&DAT_20001a98)[uVar1] = DAT_20001815;
  (&DAT_20001a99)[uVar1] = DAT_20001816;
  FUN_08005d78(param_1,0x44,&DAT_20001a98,uVar1 + 2 & 0xffff);
  return;
}



/* ==== 08004c48 FUN_08004c48 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08004c48(int param_1,undefined1 *param_2,undefined1 *param_3)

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
  
  uVar6 = DAT_200020ee;
  uVar5 = DAT_200020e3;
  uVar4 = DAT_200020e2;
  uVar3 = DAT_200020e1;
  uVar2 = DAT_200020e0;
  uVar1 = DAT_200020de;
  if (param_1 == 0xab) {
    DAT_200020ec = param_2[1];
    DAT_200020ed = *param_2;
    DAT_2000187e = 1;
    param_1 = 0;
    *param_3 = 0;
  }
  else if (param_1 < 0xac) {
    if (param_1 == 0xa6) {
      *param_3 = DAT_200020df;
      param_3[1] = uVar1;
      param_3[2] = uVar3;
      param_3[3] = uVar2;
      param_3[4] = uVar5;
      param_3[5] = uVar4;
      param_1 = 6;
    }
    else if (param_1 < 0xa7) {
      if (param_1 == 0x31) {
        uVar8 = FUN_080033a2(&DAT_20002210);
        FUN_080033c4(uVar8,&DAT_200020f0);
        iVar9 = FUN_080033a2(&DAT_200020f0);
        iVar10 = FUN_0800343a(DAT_200002fc,0x168);
        iVar9 = iVar9 + iVar10;
        *param_3 = DAT_20001825;
        param_3[1] = (char)((uint)iVar9 >> 0x18);
        param_3[2] = (char)((uint)iVar9 >> 0x10);
        param_3[3] = (char)((uint)iVar9 >> 8);
        param_3[4] = (char)iVar9;
        param_1 = 5;
      }
      else if (param_1 == 0x33) {
        FUN_080033c4(CONCAT13(param_2[4],CONCAT12(param_2[5],CONCAT11(param_2[6],param_2[7]))),&DAT_200020f0);
        uVar8 = FUN_080033a2(&DAT_200020f0);
        FUN_080033c4(uVar8,&DAT_20002210);
        DAT_200002fc = 0;
        DAT_2000187f = 1;
        param_1 = 0;
        *param_3 = 0;
      }
    }
    else if (param_1 == 0xa7) {
      DAT_200020de = param_2[1];
      DAT_200020df = *param_2;
      DAT_200020e0 = param_2[3];
      DAT_200020e1 = param_2[2];
      DAT_200020e2 = param_2[5];
      DAT_200020e3 = param_2[4];
      DAT_2000187e = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xa9) {
      DAT_200020e4 = param_2[1];
      DAT_200020e5 = *param_2;
      DAT_2000187e = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xaa) {
      DAT_200020ea = param_2[1];
      DAT_200020eb = *param_2;
      DAT_2000187e = 1;
      param_1 = 0;
      *param_3 = 0;
    }
  }
  else if (param_1 == 0xbd) {
    FUN_080033c4(CONCAT11(*param_2,param_2[1]),&DAT_20002208);
    uVar7 = FUN_080033a2(&DAT_20002208);
    DAT_200020dc = (undefined1)uVar7;
    DAT_200020dd = (undefined1)((ushort)uVar7 >> 8);
    iVar9 = FUN_080033a2(&DAT_20002208);
    uVar7 = FUN_0800e3a0(_DAT_200017ea,iVar9 + (uint)CONCAT11(DAT_20001883,DAT_20001882));
    DAT_200017e6 = (undefined1)uVar7;
    DAT_200017e7 = (undefined1)((ushort)uVar7 >> 8);
    DAT_2000187f = 1;
    param_1 = 0;
    *param_3 = 0;
  }
  else if (param_1 < 0xbe) {
    if (param_1 == 0xac) {
      DAT_200020e8 = param_2[1];
      DAT_200020e9 = *param_2;
      DAT_2000187e = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xad) {
      DAT_200020e6 = param_2[1];
      DAT_200020e7 = *param_2;
      DAT_2000187e = 1;
      param_1 = 0;
      *param_3 = 0;
    }
    else if (param_1 == 0xb4) {
      DAT_2000187e = 1;
      param_1 = 0;
      *param_3 = 0;
    }
  }
  else if (param_1 == 0xc4) {
    DAT_200020ee = param_2[1];
    DAT_200020ef = *param_2;
    DAT_2000187e = 1;
    FUN_08009694(CONCAT11(DAT_200020ef,DAT_200020ee),(uint)DAT_20002006 * 0x19);
    param_1 = 0;
    *param_3 = 0;
  }
  else if (param_1 == 0xc5) {
    *param_3 = DAT_200020ef;
    param_3[1] = uVar6;
    param_1 = 2;
  }
  return param_1;
}



/* ==== 08004f20 FUN_08004f20 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_08004f20(undefined1 *param_1,byte *param_2,byte *param_3)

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
  
  bVar6 = DAT_200020a7;
  bVar5 = DAT_200020a6;
  bVar4 = DAT_200020a5;
  bVar3 = DAT_200020a4;
  bVar2 = DAT_200020a3;
  if (param_1 == (undefined1 *)0xb7) {
    DAT_200020a0 = *param_2;
    DAT_200020a1 = 0;
    DAT_2000187e = 1;
    param_1 = (undefined1 *)0x0;
    goto LAB_08004f8a;
  }
  if ((int)param_1 < 0xb8) {
    if (param_1 == (undefined1 *)0xa1) {
      iVar8 = FUN_0800bcec(CONCAT11(*param_2,param_2[1]) & 0xfff);
      if (iVar8 == 0) {
        param_1 = (undefined1 *)0x30;
      }
      else {
        FUN_0800bf58(param_3);
        param_1 = (undefined1 *)0x30;
      }
      goto LAB_08004f8a;
    }
    if ((int)param_1 < 0xa2) {
      if (param_1 == (undefined1 *)0x32) {
        param_1 = (undefined1 *)(uint)*param_2;
        if (param_1 != (undefined1 *)0x30) {
          if (*param_2 == 0x31) {
            FUN_0800a07c();
            FUN_0800f2f0();
            param_1 = &DAT_2000182e;
            DAT_2000183c = 0;
          }
          else {
            param_1 = (undefined1 *)(uint)*param_2;
            if (param_1 == (undefined1 *)0x20) {
              param_1 = (undefined1 *)(uint)param_2[1];
            }
          }
        }
        goto LAB_08004f8a;
      }
      if (param_1 == (undefined1 *)0x35) goto LAB_08004f8a;
      if (param_1 == (undefined1 *)0x9e) {
        *param_3 = DAT_200020db;
        param_3[1] = DAT_200020da;
        param_1 = (undefined1 *)0x2;
        goto LAB_08004f8a;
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
        goto LAB_08004f8a;
      }
      if (param_1 == (undefined1 *)0xb2) {
        pbVar11 = (byte *)(uint)param_2[4];
        FUN_0800ab34(*param_2,param_2[1],param_2[2],param_2[3],pbVar11,param_2[5],0);
        param_1 = (undefined1 *)0x0;
        param_2 = pbVar11;
        goto LAB_08004f8a;
      }
      bVar12 = false;
      if (param_1 == (undefined1 *)0xb3) {
        FUN_0800bd74();
        param_1 = (undefined1 *)0x0;
        goto LAB_08004f8a;
      }
    }
    if (bVar12) {
      DAT_200020db = *param_2;
      DAT_200020da = param_2[1];
      DAT_2000187e = 1;
      param_1 = (undefined1 *)0x0;
      goto LAB_08004f8a;
    }
override_jmp_08004f5e_case_5:
  }
  else {
                    /* WARNING: Switch is manually overridden */
    pbVar11 = param_1 + 0x8004eaa;
    param_1 = param_1 + -0xb8;
    switch((uint)*pbVar11 * 2) {
    case 0x50:
      *param_3 = DAT_200020a0;
      param_1 = (undefined1 *)0x1;
      break;
    case 0x62:
      DAT_200020a2 = *param_2;
      DAT_200020a3 = param_2[1];
      DAT_200020a4 = param_2[2];
      DAT_200020a5 = param_2[3];
      DAT_200020a6 = param_2[4];
      DAT_200020a7 = param_2[5];
      DAT_2000187e = 1;
      param_1 = (undefined1 *)0x0;
      break;
    case 0x88:
      param_2 = (byte *)(uint)DAT_200020a7;
      *param_3 = DAT_200020a2;
      param_3[1] = bVar2;
      param_3[2] = bVar3;
      param_3[3] = bVar4;
      param_3[4] = bVar5;
      param_3[5] = bVar6;
      param_1 = (undefined1 *)0x6;
      break;
    case 0xb4:
      DAT_200020a8 = *param_2;
      DAT_200020a9 = param_2[1];
      DAT_200020aa = param_2[2];
      DAT_200020ab = param_2[3];
      DAT_200020ac = param_2[4];
      DAT_200020ad = param_2[5];
      DAT_2000187e = 1;
      param_1 = (undefined1 *)0x0;
      break;
    case 0xe0:
      goto override_jmp_08004f5e_case_5;
    case 0xe6:
      param_2 = (byte *)(uint)DAT_200020a7;
      *param_3 = DAT_200020a2;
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
        DAT_200020af = param_2[1];
        DAT_200020ae = param_2[2];
        DAT_200020b0 = param_2[3];
        DAT_200020b1 = param_2[4];
        DAT_200020b2 = param_2[5];
        *param_3 = 1;
        param_3[1] = DAT_200020af;
        param_3[2] = DAT_200020ae;
        param_3[3] = DAT_200020b0;
        param_3[4] = DAT_200020b1;
        param_3[5] = DAT_200020b2;
        FUN_080033c4(DAT_200020b2,&DAT_2000220c);
        uVar10 = (uint)DAT_200020b1;
        iVar8 = FUN_080033a2(&DAT_2000220c);
        FUN_080033c4(iVar8 + uVar10 * 0x3c,&DAT_2000220c);
        uVar10 = (uint)DAT_200020b0;
        iVar8 = FUN_080033a2(&DAT_2000220c);
        FUN_080033c4(iVar8 + uVar10 * 0xe10,&DAT_2000220c);
        uVar1 = CONCAT11(DAT_200020af,DAT_200020ae);
        iVar8 = FUN_080033a2(&DAT_2000220c);
        FUN_080033c4(iVar8 + (uint)uVar1 * 0x15180,&DAT_2000220c);
        DAT_2000187f = 1;
        param_1 = (undefined1 *)0x6;
      }
      break;
    case 0x1f8:
      pbVar11 = param_2;
      uVar9 = FUN_080033a2(&DAT_2000220c);
      FUN_0800343a(uVar9,0x3c);
      DAT_200020b2 = extraout_r1;
      uVar9 = FUN_0800343a(uVar9,0x3c);
      FUN_0800343a(uVar9,0x3c);
      DAT_200020b1 = extraout_r1_00;
      uVar9 = FUN_0800343a(uVar9,0x3c);
      FUN_0800343a(uVar9,0x18);
      DAT_200020b0 = extraout_r1_01;
      uVar10 = FUN_0800343a(uVar9,0x18);
      DAT_200020ae = (byte)(uVar10 & 0xffff);
      DAT_200020af = (byte)((uVar10 & 0xffff) >> 8);
      param_3[1] = DAT_200020af;
      param_3[2] = DAT_200020ae;
      param_3[3] = DAT_200020b0;
      param_3[4] = DAT_200020b1;
      param_3[5] = DAT_200020b2;
      param_3[6] = (byte)((ushort)_DAT_20001823 >> 8);
      param_3[7] = DAT_20001823;
      param_3[8] = (byte)((ushort)_DAT_20001821 >> 8);
      param_3[9] = DAT_20001821;
      if (_DAT_20001867 < 0x961) {
        cVar7 = FUN_0800344e(_DAT_20001867,10);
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
LAB_08004f8a:
  return CONCAT44(param_2,param_1);
}



/* ==== 08005348 FUN_08005348 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_08005348(int param_1,byte *param_2,byte *param_3)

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
  
  bVar90 = DAT_20002075;
  bVar89 = DAT_20002074;
  bVar88 = DAT_20002070;
  bVar87 = DAT_2000206f;
  bVar86 = DAT_2000206e;
  bVar85 = DAT_2000206c;
  bVar84 = DAT_2000206b;
  bVar83 = DAT_2000206a;
  bVar82 = DAT_20002066;
  bVar81 = DAT_20002065;
  bVar80 = DAT_20002064;
  bVar79 = DAT_20002063;
  bVar78 = DAT_20002062;
  bVar77 = DAT_20002061;
  bVar76 = DAT_20002060;
  bVar75 = DAT_2000205c;
  bVar74 = DAT_2000205b;
  bVar73 = DAT_2000205a;
  bVar72 = DAT_20002059;
  bVar71 = DAT_20002058;
  bVar70 = DAT_20002057;
  bVar69 = DAT_20002056;
  bVar68 = DAT_20002052;
  bVar67 = DAT_20002051;
  bVar66 = DAT_20002050;
  bVar65 = DAT_2000204f;
  bVar64 = DAT_2000204e;
  bVar63 = DAT_2000204d;
  bVar62 = DAT_2000204c;
  bVar61 = DAT_20002048;
  bVar60 = DAT_20002047;
  bVar59 = DAT_20002046;
  bVar58 = DAT_20002045;
  bVar57 = DAT_20002044;
  bVar56 = DAT_20002043;
  bVar55 = DAT_20002042;
  bVar54 = DAT_2000203e;
  bVar53 = DAT_2000203d;
  bVar52 = DAT_2000203c;
  bVar51 = DAT_2000203b;
  bVar50 = DAT_2000203a;
  bVar49 = DAT_20002036;
  bVar48 = DAT_20002035;
  bVar47 = DAT_20002034;
  bVar46 = DAT_20002033;
  bVar45 = DAT_20002032;
  bVar44 = DAT_2000202f;
  bVar43 = DAT_2000202e;
  bVar42 = DAT_2000202d;
  bVar41 = DAT_2000202c;
  bVar40 = DAT_2000202b;
  bVar39 = DAT_2000202a;
  bVar38 = DAT_20002029;
  bVar37 = DAT_20002028;
  bVar36 = DAT_20002027;
  bVar35 = DAT_20002026;
  bVar34 = DAT_20002025;
  bVar33 = DAT_20002024;
  bVar32 = DAT_20002021;
  bVar31 = DAT_20002020;
  bVar30 = DAT_2000201f;
  bVar29 = DAT_2000201e;
  bVar28 = DAT_2000201d;
  bVar27 = DAT_2000201c;
  bVar26 = DAT_2000201b;
  bVar25 = DAT_2000201a;
  bVar24 = DAT_20002019;
  bVar23 = DAT_20002018;
  bVar22 = DAT_20002017;
  bVar21 = DAT_20002016;
  bVar20 = DAT_20002013;
  bVar19 = DAT_20002012;
  bVar18 = DAT_20002011;
  bVar17 = DAT_20002010;
  bVar16 = DAT_2000200f;
  bVar15 = DAT_2000200e;
  bVar14 = DAT_2000200a;
  bVar13 = DAT_20002008;
  bVar12 = DAT_20002005;
  bVar11 = DAT_20002004;
  bVar10 = DAT_20002003;
  bVar9 = DAT_20002002;
  bVar8 = DAT_20002001;
  bVar7 = DAT_20002000;
  bVar6 = DAT_20001fff;
  bVar5 = DAT_20001ffe;
  bVar4 = DAT_20001ffd;
  bVar3 = DAT_20001ffc;
  bVar2 = DAT_20001ffb;
  bVar1 = DAT_20001ffa;
  if (param_1 == 0xd8) {
    DAT_2000187e = 1;
    DAT_20002038 = *param_2;
    DAT_2000203a = param_2[2];
    DAT_2000203b = param_2[1];
    DAT_2000203c = param_2[4];
    DAT_2000203d = param_2[3];
    DAT_2000203e = param_2[5];
    return (undefined *)0x0;
  }
  if (param_1 < 0xd9) {
    if (param_1 == 0xd0) {
      DAT_2000187e = 1;
      DAT_2000205e = *param_2;
      DAT_20002060 = param_2[2];
      DAT_20002061 = param_2[1];
      DAT_20002062 = param_2[4];
      DAT_20002063 = param_2[3];
      DAT_20002064 = param_2[6];
      DAT_20002065 = param_2[5];
      DAT_20002066 = param_2[7];
      return (undefined *)0x0;
    }
    if (param_1 < 0xd1) {
      if (param_1 == 0xae) {
        DAT_2000187e = 1;
        DAT_2000206c = param_2[1];
        DAT_2000206d = *param_2;
        DAT_2000206e = param_2[3];
        DAT_2000206f = param_2[2];
        DAT_20002070 = param_2[4];
        return (undefined *)0x0;
      }
      if (param_1 < 0xaf) {
        if (param_1 == 0xa0) {
          bVar1 = DAT_20002072;
          *param_3 = DAT_20002073;
          param_3[1] = bVar1;
          param_3[2] = bVar90;
          param_3[3] = bVar89;
          return &Reset;
        }
        if (param_1 == 0xa4) {
          FUN_0800cb38(1);
          FUN_080092cc(DAT_20002008,(uint)DAT_2000200a * 0x19,0x28,5000,CONCAT11(DAT_200020ef,DAT_200020ee),(uint)DAT_20002006 * 0x19);
          FUN_08009728((uint)_DAT_20002068 * 10,(uint)CONCAT11(DAT_2000206b,DAT_2000206a) * 10);
          DAT_2000187e = 1;
          FUN_0800d308();
          FUN_0800e2f8(0x1441c);
          DAT_2000187f = 1;
          return &DAT_2000186c;
        }
        bVar91 = param_1 == 0xa8;
      }
      else {
        if (param_1 == 0xaf) {
          *param_3 = DAT_2000206d;
          param_3[1] = bVar85;
          param_3[2] = bVar87;
          param_3[3] = bVar86;
          param_3[4] = bVar88;
          return (undefined *)0x5;
        }
        if (param_1 == 0xb5) {
          _DAT_20002068 = CONCAT11(*param_2,param_2[1]);
          DAT_2000206a = param_2[3];
          DAT_2000206b = param_2[2];
          FUN_08009728((uint)_DAT_20002068 * 10,(uint)CONCAT11(DAT_2000206b,DAT_2000206a) * 10);
          DAT_2000187e = 1;
          return (undefined *)0x0;
        }
        bVar91 = false;
        if (param_1 == 0xb6) {
          bVar1 = DAT_20002068;
          *param_3 = DAT_20002069;
          param_3[1] = bVar1;
          param_3[2] = bVar84;
          param_3[3] = bVar83;
          return &Reset;
        }
      }
      if (bVar91) {
        _DAT_20002072 = CONCAT11(*param_2,param_2[1]);
        if (0xed8 < _DAT_20002072) {
          _DAT_20002072 = 0xed8;
        }
        DAT_2000187e = 1;
        DAT_20002074 = param_2[3];
        DAT_20002075 = param_2[2];
        return (undefined *)0x0;
      }
    }
    else {
      switch(param_1) {
      case 0xd1:
        *param_3 = DAT_2000205e;
        param_3[1] = bVar77;
        param_3[2] = bVar76;
        param_3[3] = bVar79;
        param_3[4] = bVar78;
        param_3[5] = bVar81;
        param_3[6] = bVar80;
        param_3[7] = bVar82;
        return (undefined *)0x8;
      case 0xd2:
        DAT_2000187e = 1;
        DAT_20002054 = *param_2;
        DAT_20002056 = param_2[2];
        DAT_20002057 = param_2[1];
        DAT_20002058 = param_2[4];
        DAT_20002059 = param_2[3];
        DAT_2000205a = param_2[6];
        DAT_2000205b = param_2[5];
        DAT_2000205c = param_2[7];
        return (undefined *)0x0;
      case 0xd3:
        *param_3 = DAT_20002054;
        param_3[1] = bVar70;
        param_3[2] = bVar69;
        param_3[3] = bVar72;
        param_3[4] = bVar71;
        param_3[5] = bVar74;
        param_3[6] = bVar73;
        param_3[7] = bVar75;
        return (undefined *)0x8;
      case 0xd4:
        DAT_2000187e = 1;
        DAT_2000204a = *param_2;
        DAT_2000204c = param_2[2];
        DAT_2000204d = param_2[1];
        DAT_2000204e = param_2[4];
        DAT_2000204f = param_2[3];
        DAT_20002050 = param_2[6];
        DAT_20002051 = param_2[5];
        DAT_20002052 = param_2[7];
        return (undefined *)0x0;
      case 0xd5:
        *param_3 = DAT_2000204a;
        param_3[1] = bVar63;
        param_3[2] = bVar62;
        param_3[3] = bVar65;
        param_3[4] = bVar64;
        param_3[5] = bVar67;
        param_3[6] = bVar66;
        param_3[7] = bVar68;
        return (undefined *)0x8;
      case 0xd6:
        DAT_2000187e = 1;
        DAT_20002040 = *param_2;
        DAT_20002042 = param_2[2];
        DAT_20002043 = param_2[1];
        DAT_20002044 = param_2[4];
        DAT_20002045 = param_2[3];
        DAT_20002046 = param_2[6];
        DAT_20002047 = param_2[5];
        DAT_20002048 = param_2[7];
        return (undefined *)0x0;
      case 0xd7:
        *param_3 = DAT_20002040;
        param_3[1] = bVar56;
        param_3[2] = bVar55;
        param_3[3] = bVar58;
        param_3[4] = bVar57;
        param_3[5] = bVar60;
        param_3[6] = bVar59;
        param_3[7] = bVar61;
        return (undefined *)0x8;
      }
    }
  }
  else {
                    /* WARNING: Switch is manually overridden */
    switch((uint)*(byte *)(param_1 + 0x80052cd) * 2) {
    case 0x12:
      DAT_2000187e = 1;
      DAT_20001ff8 = *param_2;
      DAT_20001ffa = param_2[2];
      DAT_20001ffb = param_2[1];
      DAT_20001ffc = param_2[4];
      DAT_20001ffd = param_2[3];
      DAT_20001ffe = param_2[6];
      DAT_20001fff = param_2[5];
      DAT_20002000 = param_2[8];
      DAT_20002001 = param_2[7];
      DAT_20002002 = param_2[10];
      DAT_20002003 = param_2[9];
      DAT_20002004 = param_2[0xc];
      DAT_20002005 = param_2[0xb];
      return (undefined *)0x0;
    case 0x84:
      *param_3 = DAT_20001ff8;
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
      DAT_20002006 = *param_2;
      DAT_2000187e = 1;
      FUN_08009694(CONCAT11(DAT_200020ef,DAT_200020ee),(uint)DAT_20002006 * 0x19);
      return (undefined *)0x0;
    case 0x144:
      *param_3 = DAT_20002006;
      return (undefined *)0x1;
    case 0x14e:
      DAT_20002008 = param_2[1];
      DAT_20002009 = *param_2;
      DAT_2000200a = param_2[2];
      DAT_2000187e = 1;
      FUN_08009638(DAT_20002008,(uint)DAT_2000200a * 0x19,0x28,5000);
      return (undefined *)0x0;
    case 0x18c:
      *param_3 = DAT_20002009;
      param_3[1] = bVar13;
      param_3[2] = bVar14;
      return (undefined *)0x3;
    case 0x1a8:
      DAT_2000187e = 1;
      DAT_2000200c = *param_2;
      DAT_2000200e = param_2[2];
      DAT_2000200f = param_2[1];
      DAT_20002010 = param_2[4];
      DAT_20002011 = param_2[3];
      DAT_20002012 = param_2[6];
      DAT_20002013 = param_2[5];
      return (undefined *)0x0;
    case 0x1ea:
      *param_3 = DAT_20002014;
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
    case 0x1ec:
      DAT_2000187e = 1;
      DAT_20002014 = *param_2;
      DAT_20002016 = param_2[2];
      DAT_20002017 = param_2[1];
      DAT_20002018 = param_2[4];
      DAT_20002019 = param_2[3];
      DAT_2000201a = param_2[6];
      DAT_2000201b = param_2[5];
      DAT_2000201c = param_2[8];
      DAT_2000201d = param_2[7];
      DAT_2000201e = param_2[10];
      DAT_2000201f = param_2[9];
      DAT_20002020 = param_2[0xc];
      DAT_20002021 = param_2[0xb];
      return (undefined *)0x0;
    case 0x1ee:
      *param_3 = DAT_20002022;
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
    case 0x1f0:
      DAT_2000187e = 1;
      DAT_20002022 = *param_2;
      DAT_20002024 = param_2[2];
      DAT_20002025 = param_2[1];
      DAT_20002026 = param_2[4];
      DAT_20002027 = param_2[3];
      DAT_20002028 = param_2[6];
      DAT_20002029 = param_2[5];
      DAT_2000202a = param_2[8];
      DAT_2000202b = param_2[7];
      DAT_2000202c = param_2[10];
      DAT_2000202d = param_2[9];
      DAT_2000202e = param_2[0xc];
      DAT_2000202f = param_2[0xb];
      return (undefined *)0x0;
    case 0x1f2:
      *param_3 = DAT_20002030;
      param_3[1] = bVar46;
      param_3[2] = bVar45;
      param_3[3] = bVar48;
      param_3[4] = bVar47;
      param_3[5] = bVar49;
      return (undefined *)0x6;
    case 500:
      DAT_2000187e = 1;
      DAT_20002030 = *param_2;
      DAT_20002032 = param_2[2];
      DAT_20002033 = param_2[1];
      DAT_20002034 = param_2[4];
      DAT_20002035 = param_2[3];
      DAT_20002036 = param_2[5];
      return (undefined *)0x0;
    case 0x1f6:
      *param_3 = DAT_20002038;
      param_3[1] = bVar51;
      param_3[2] = bVar50;
      param_3[3] = bVar53;
      param_3[4] = bVar52;
      param_3[5] = bVar54;
      return (undefined *)0x6;
    case 0x1f8:
      *param_3 = DAT_2000200c;
      param_3[1] = bVar16;
      param_3[2] = bVar15;
      param_3[3] = bVar18;
      param_3[4] = bVar17;
      param_3[5] = bVar20;
      param_3[6] = bVar19;
      return (undefined *)0x7;
    }
  }
  return (undefined *)0x0;
}



/* ==== 08005d78 FUN_08005d78 ==== */

void FUN_08005d78(int param_1,undefined4 param_2,int param_3,uint param_4)

{
  undefined4 uVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = (param_4 & 0xff) * 2;
  uVar1 = FUN_0800c886(iVar3);
  DAT_20001898 = 0x7e;
  DAT_20001899 = 0x32;
  DAT_2000189a = 0x35;
  FUN_0800673c(param_1 + 1U & 0xff,&DAT_2000189b);
  DAT_2000189d = 0x34;
  DAT_2000189e = 0x36;
  FUN_0800673c(param_2,&DAT_2000189f);
  FUN_080066fc(uVar1,&DAT_200018a1);
  for (uVar4 = 0; (int)uVar4 < (int)param_4; uVar4 = uVar4 + 1 & 0xffff) {
    FUN_0800673c(*(undefined1 *)(param_3 + uVar4),&DAT_200018a5 + uVar4 * 2);
  }
  uVar2 = 0;
  for (uVar4 = 0; uVar4 < iVar3 + 0xcU; uVar4 = uVar4 + 1 & 0xffff) {
    uVar2 = (byte)(&DAT_20001899)[uVar4] + uVar2;
  }
  FUN_080066fc(~uVar2 + 1,&DAT_200018a5 + iVar3);
  (&DAT_200018a9)[iVar3] = 0xd;
  if (param_1 == 1) {
    FUN_080040f4(&DAT_20001898,iVar3 + 0x12);
  }
  else {
    FUN_08004154(&DAT_20001898,iVar3 + 0x12);
  }
  return;
}



/* ==== 08005e50 FUN_08005e50 ==== */

void FUN_08005e50(void)

{
  DAT_200002e0 = 2000;
  FUN_080080e8(1,60000);
  return;
}



/* ==== 08005e6c FUN_08005e6c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08005e6c(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  DAT_20000530 = FUN_08006384();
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
    iVar4 = FUN_080033a2(&DAT_20002210);
    iVar5 = FUN_0800343a(DAT_200002fc,0x168);
    FUN_080033c4(iVar4 + iVar5,&DAT_20002210);
    DAT_200002fc = 0;
    DAT_2000187f = 1;
  }
  DAT_20000210 = DAT_20000210 + 1;
  DAT_20000208 = DAT_20000208 + iVar2;
  DAT_2000020c = DAT_2000020c + param_2;
  if (0x1f < DAT_20000210) {
    DAT_20000210 = 0;
    DAT_20000208 = 0;
    DAT_2000020c = 0;
  }
  iVar4 = FUN_0800c538(param_2,iVar2);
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
  DAT_200002d4 = FUN_0800e428(DAT_20000520);
  DAT_200002d8 = FUN_0800e428(DAT_20000304);
  iVar2 = FUN_0800344e(DAT_200002dc,200);
  iVar5 = 2000 - DAT_200002e0;
  iVar4 = FUN_0800344e(DAT_200002d8,200);
  iVar2 = FUN_0800344e(iVar5 * iVar2 + DAT_200002e0 * iVar4,10);
  DAT_200002dc = iVar2 + iVar3;
  uVar1 = FUN_0800344e(DAT_200002d4,100);
  iVar2 = FUN_0800344e(DAT_200002dc,100);
  DAT_200002d0 = FUN_0800344e(iVar2 * 1000,uVar1);
  DAT_200002f0 = FUN_0800344e(DAT_200002dc,0x4ce);
  DAT_200002ec = (uint)_DAT_200017e6;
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
    DAT_200017e3 = (undefined1)DAT_200002ec;
    DAT_200017e4 = (undefined1)(DAT_200002ec >> 8);
  }
  else if (DAT_200002e4 < 0) {
    DAT_200017e3 = 0;
    DAT_200017e4 = 0;
  }
  else {
    DAT_200017e3 = (undefined1)DAT_200002e4;
    DAT_200017e4 = (undefined1)((uint)DAT_200002e4 >> 8);
  }
  if (((int)((int)((uint)DAT_20001827 << 0x18) >> 0x10 | (uint)DAT_20001826) < 1) && (10 < DAT_20001bf8)) {
    DAT_200002f4 = DAT_200002f4 + iVar3;
    iVar2 = FUN_0800344e(DAT_200002d4 * 9,10);
    if (iVar2 < DAT_200002f4) {
      DAT_200002f4 = 0;
      iVar2 = FUN_080033a2(&DAT_20002208);
      if (iVar2 + (uint)CONCAT11(DAT_20001883,DAT_20001882) < 0x60000) {
        iVar2 = FUN_080033a2(&DAT_20002208);
        FUN_080033c4(iVar2 + 1,&DAT_20002208);
      }
      iVar2 = FUN_080033a2(&DAT_20002208);
      _DAT_200017e6 = FUN_0800e3a0(_DAT_200017ea,iVar2 + (uint)CONCAT11(DAT_20001883,DAT_20001882));
      DAT_2000187f = 1;
    }
  }
  return;
}



/* ==== 08006384 FUN_08006384 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08006384(void)

{
  short sVar1;
  
  sVar1 = -_DAT_40042180 - DAT_20000534;
  DAT_20000534 = -_DAT_40042180;
  return (int)sVar1;
}



/* ==== 080063a4 FUN_080063a4 ==== */

void FUN_080063a4(void)

{
  FUN_0800785c(1,6,3);
  FUN_0800785c(2,0,3);
  FUN_0800785c(2,1,3);
  FUN_0800785c(2,2,4);
  FUN_08007a2c(2);
  return;
}



/* ==== 080063d8 FUN_080063d8 ==== */

void FUN_080063d8(void)

{
  FUN_0800785c(1,6,4);
  FUN_0800785c(2,0,4);
  FUN_0800785c(2,1,4);
  FUN_0800785c(2,2,1);
  return;
}



/* ==== 08006404 FUN_08006404 ==== */

void FUN_08006404(undefined1 *param_1,undefined1 *param_2,uint param_3)

{
  while (param_3 != 0) {
    *param_2 = *param_1;
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
    param_3 = param_3 - 1 & 0xff;
  }
  return;
}



/* ==== 0800641e FUN_0800641e ==== */

bool FUN_0800641e(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  iVar1 = FUN_080100aa(param_1,param_3,param_2);
  return iVar1 == 0;
}



/* ==== 0800643c FUN_0800643c ==== */

undefined8 FUN_0800643c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  uStack_14 = param_2;
  uStack_10 = param_3;
  iVar1 = FUN_080100aa(param_1,2,&uStack_14);
  return CONCAT44(param_1,(uint)(iVar1 == 0));
}



/* ==== 08006458 FUN_08006458 ==== */

void FUN_08006458(void)

{
  FUN_08007830(3,0xb);
  FUN_08007830(3,10);
  FUN_08006488();
  FUN_08007a2c(3,0xb);
  FUN_08006488();
  FUN_08007830(3,0xb);
  FUN_08006488();
  return;
}



/* ==== 08006488 FUN_08006488 ==== */

void FUN_08006488(void)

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



/* ==== 080064a0 FUN_080064a0 ==== */

void FUN_080064a0(void)

{
  FUN_08007830(3,0xb);
  FUN_08007a2c(3,10);
  FUN_08006488();
  FUN_08007a2c(3,0xb);
  FUN_08006488();
  FUN_08007830(3,0xb);
  FUN_08006488();
  return;
}



/* ==== 080064d0 FUN_080064d0 ==== */

uint FUN_080064d0(void)

{
  byte bVar1;
  int iVar2;
  uint unaff_r4;
  
  FUN_08007a2c(3,10);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007830(3,0xb);
    FUN_08006488();
    FUN_08007a2c(3,0xb);
    FUN_08006488();
    unaff_r4 = (unaff_r4 & 0x7f) << 1;
    iVar2 = FUN_08007844(3,10);
    if (iVar2 != 0) {
      unaff_r4 = unaff_r4 | 1;
    }
  }
  FUN_08007830(3,0xb);
  return unaff_r4;
}



/* ==== 0800651e FUN_0800651e ==== */

void FUN_0800651e(uint param_1)

{
  byte bVar1;
  
  FUN_08007830(3,0xb);
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    if ((param_1 & 0x80) == 0) {
      FUN_08007830(3,10);
    }
    else {
      FUN_08007a2c(3,10);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_08006488();
    FUN_08007a2c(3,0xb);
    FUN_08006488();
    FUN_08007830(3,0xb);
    FUN_08006488();
  }
  FUN_08007830(3,0xb);
  return;
}



/* ==== 0800657c FUN_0800657c ==== */

undefined4 FUN_0800657c(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_08007a2c(3,10);
  FUN_08007a2c(3,0xb);
  FUN_08006488();
  iVar1 = FUN_08007844(3,10);
  uVar2 = 0;
  if (iVar1 != 0) {
    FUN_08007830(3,10);
    FUN_08006488();
    iVar1 = FUN_08007844(3,10);
    if (iVar1 == 0) {
      FUN_08007830(3,10);
      FUN_08006488();
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}



/* ==== 080065cc FUN_080065cc ==== */

void FUN_080065cc(void)

{
  FUN_08007830(3,0xb);
  FUN_08007830(3,10);
  FUN_08006488();
  FUN_08007a2c(3,0xb);
  FUN_08006488();
  FUN_08007a2c(3,10);
  FUN_08006488();
  return;
}



/* ==== 080065fc FUN_080065fc ==== */

undefined4 FUN_080065fc(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 100;
  FUN_08007a2c(3,10);
  FUN_08006488();
  FUN_08007a2c(3,0xb);
  FUN_08006488();
  do {
    iVar1 = FUN_08007844(3,10);
    if (iVar1 == 0) {
      FUN_08007830(3,0xb);
      return 1;
    }
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  FUN_080065cc();
  return 0;
}



/* ==== 08006640 FUN_08006640 ==== */

void FUN_08006640(int param_1)

{
  if (param_1 == 0) {
    FUN_0800738a(1);
  }
  else if (param_1 == 1) {
    FUN_08006f28(1,2);
    FUN_080072e4(1);
  }
  return;
}



/* ==== 0800666a FUN_0800666a ==== */

void FUN_0800666a(int param_1)

{
  if (param_1 == 0) {
    FUN_0800785c(7,2,4);
    FUN_0800738a(0x40);
  }
  else if (param_1 == 1) {
    FUN_0800785c(7,2,6);
    FUN_08006f28(0x40,2);
    FUN_080072e4(0x40);
  }
  return;
}



/* ==== 080066a8 FUN_080066a8 ==== */

void FUN_080066a8(int param_1)

{
  if (param_1 == 0) {
    FUN_0800738a(2);
  }
  else if (param_1 == 1) {
    FUN_08006f28(2,1);
    FUN_080072e4(2);
  }
  return;
}



/* ==== 080066d2 FUN_080066d2 ==== */

void FUN_080066d2(int param_1)

{
  if (param_1 == 0) {
    FUN_0800738a(4);
  }
  else if (param_1 == 1) {
    FUN_08006f28(4,1);
    FUN_080072e4(4);
  }
  return;
}



/* ==== 080066fc FUN_080066fc ==== */

void FUN_080066fc(uint param_1,int param_2)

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



/* ==== 0800673c FUN_0800673c ==== */

void FUN_0800673c(uint param_1,char *param_2)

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



/* ==== 0800677e FUN_0800677e ==== */

undefined4 FUN_0800677e(uint param_1,int param_2,int param_3,int param_4)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = FUN_0800657c();
  if (iVar2 == 0) {
    FUN_080065cc();
    uVar3 = 0;
  }
  else {
    FUN_0800651e(0xa0);
    iVar2 = FUN_080065fc();
    if (iVar2 == 0) {
      FUN_080065cc();
      uVar3 = 0;
    }
    else {
      if (param_2 == 1) {
        FUN_0800651e(param_1 & 0xff);
        iVar2 = FUN_080065fc();
        if (iVar2 == 0) {
          FUN_080065cc();
          return 0;
        }
      }
      else {
        FUN_0800651e((int)param_1 >> 8);
        iVar2 = FUN_080065fc();
        if (iVar2 == 0) {
          FUN_080065cc();
          return 0;
        }
        FUN_0800651e(param_1 & 0xff);
        iVar2 = FUN_080065fc();
        if (iVar2 == 0) {
          FUN_080065cc();
          return 0;
        }
      }
      iVar2 = FUN_0800657c();
      if (iVar2 == 0) {
        FUN_080065cc();
        uVar3 = 0;
      }
      else {
        FUN_0800651e(0xa1);
        iVar2 = FUN_080065fc();
        if (iVar2 == 0) {
          FUN_080065cc();
          uVar3 = 0;
        }
        else {
          for (uVar4 = 0; (int)uVar4 < param_4; uVar4 = uVar4 + 1 & 0xff) {
            uVar1 = FUN_080064d0();
            *(undefined1 *)(param_3 + uVar4) = uVar1;
            if ((int)(uVar4 + 1) < param_4) {
              FUN_08006458();
            }
            else {
              FUN_080064a0();
            }
          }
          FUN_080065cc();
          uVar3 = 1;
        }
      }
    }
  }
  return uVar3;
}



/* ==== 08006848 FUN_08006848 ==== */

undefined4 FUN_08006848(uint param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  
  iVar1 = FUN_0800657c();
  if (iVar1 == 0) {
    FUN_080065cc();
    uVar2 = 0;
  }
  else {
    FUN_0800651e(0xa0);
    iVar1 = FUN_080065fc();
    if (iVar1 == 0) {
      FUN_080065cc();
      uVar2 = 0;
    }
    else {
      if (param_2 == 1) {
        FUN_0800651e(param_1 & 0xff);
        iVar1 = FUN_080065fc();
        if (iVar1 == 0) {
          FUN_080065cc();
          return 0;
        }
      }
      else {
        FUN_0800651e((int)param_1 >> 8);
        iVar1 = FUN_080065fc();
        if (iVar1 == 0) {
          FUN_080065cc();
          return 0;
        }
        FUN_0800651e(param_1 & 0xff);
        iVar1 = FUN_080065fc();
        if (iVar1 == 0) {
          FUN_080065cc();
          return 0;
        }
      }
      for (uVar3 = 0; (int)uVar3 < param_4; uVar3 = uVar3 + 1 & 0xff) {
        FUN_0800651e(*(undefined1 *)(param_3 + uVar3));
        iVar1 = FUN_080065fc();
        if (iVar1 == 0) {
          FUN_080065cc();
          return 0;
        }
      }
      FUN_080065cc();
      uVar2 = 1;
    }
  }
  return uVar2;
}



/* ==== 080068ec FUN_080068ec ==== */

void FUN_080068ec(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006930 FUN_08006930 ==== */

void FUN_08006930(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006974 FUN_08006974 ==== */

void FUN_08006974(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080069b8 FUN_080069b8 ==== */

void FUN_080069b8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 080069fc FUN_080069fc ==== */

void FUN_080069fc(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006a40 FUN_08006a40 ==== */

void FUN_08006a40(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006a84 FUN_08006a84 ==== */

void FUN_08006a84(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006ac8 FUN_08006ac8 ==== */

void FUN_08006ac8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006b0c FUN_08006b0c ==== */

void FUN_08006b0c(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006b50 FUN_08006b50 ==== */

void FUN_08006b50(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006b94 FUN_08006b94 ==== */

void FUN_08006b94(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006000)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006001)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006bd8 FUN_08006bd8 ==== */

void FUN_08006bd8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08006c18 FUN_08006c18 ==== */

void FUN_08006c18(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08006c58 FUN_08006c58 ==== */

void FUN_08006c58(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08006c98 FUN_08006c98 ==== */

void FUN_08006c98(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08006cd8 FUN_08006cd8 ==== */

void FUN_08006cd8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 1;
  }
  return;
}



/* ==== 08006d18 FUN_08006d18 ==== */

void FUN_08006d18(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006d58 FUN_08006d58 ==== */

void FUN_08006d58(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006d98 FUN_08006d98 ==== */

void FUN_08006d98(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006dd8 FUN_08006dd8 ==== */

void FUN_08006dd8(int param_1)

{
  if (param_1 < 0x20) {
    (&DAT_40006100)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  else if (param_1 < 0x40) {
    (&DAT_40006101)[(param_1 + ((int)(((uint)(param_1 >> 0x1f) >> 0x1b) + param_1) >> 5) * -0x20) * 4] = 0;
  }
  return;
}



/* ==== 08006e18 FUN_08006e18 ==== */

undefined1 FUN_08006e18(int param_1)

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



/* ==== 08006e5c FUN_08006e5c ==== */

undefined1 FUN_08006e5c(int param_1)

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



/* ==== 08006ea0 FUN_08006ea0 ==== */

undefined1 FUN_08006ea0(int param_1)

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



/* ==== 08006ee4 FUN_08006ee4 ==== */

undefined1 FUN_08006ee4(int param_1)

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



/* ==== 08006f28 FUN_08006f28 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08006f28(uint param_1,uint param_2)

{
  byte bVar1;
  
  if ((param_1 & 1) != 0) {
    DAT_400409e0 = 5;
    _DAT_40040014 = _DAT_40040014 | 0x20;
    _DAT_40040054 = _DAT_40040054 & 0xffdf;
    FUN_08006c58(1);
    FUN_08006974(1);
    DAT_40045b39 = DAT_40045b39 & 0xfe | (byte)param_2 & 1;
    DAT_40045b38 = DAT_40045b38 & 0xfe | (byte)((param_2 & 2) >> 1);
  }
  if ((param_1 & 2) != 0) {
    DAT_400409e1 = 6;
    _DAT_40040014 = _DAT_40040014 | 0x400;
    _DAT_40040054 = _DAT_40040054 & 0xfbff;
    FUN_08006c58(2);
    FUN_08006974(2);
    DAT_40045b39 = DAT_40045b39 & 0xfd | (byte)((param_2 & 1) << 1);
    DAT_40045b38 = DAT_40045b38 & 0xfd | (byte)param_2 & 2;
  }
  if ((param_1 & 4) != 0) {
    DAT_400409e2 = 3;
    _DAT_40040010 = _DAT_40040010 | 8;
    _DAT_40040050 = _DAT_40040050 & 0xfff7;
    FUN_08006c58(3);
    FUN_08006974(3);
    DAT_40045b39 = DAT_40045b39 & 0xfb | (byte)((param_2 & 1) << 2);
    DAT_40045b38 = DAT_40045b38 & 0xfb | (byte)(((param_2 & 2) >> 1) << 2);
  }
  if ((param_1 & 8) != 0) {
    DAT_400409e3 = 0;
    _DAT_40040010 = _DAT_40040010 | 0x10;
    _DAT_40040050 = _DAT_40040050 & 0xffef;
    FUN_08006c58(4);
    FUN_08006974(4);
    DAT_40045b39 = DAT_40045b39 & 0xf7 | (byte)((param_2 & 1) << 3);
    DAT_40045b38 = DAT_40045b38 & 0xf7 | (byte)(((param_2 & 2) >> 1) << 3);
  }
  if ((param_1 & 0x10) != 0) {
    DAT_400409e4 = 1;
    _DAT_40040016 = _DAT_40040016 | 2;
    _DAT_40040056 = _DAT_40040056 & 0xfffd;
    FUN_08006c58(0x21);
    FUN_08006974(0x21);
    DAT_40045b39 = DAT_40045b39 & 0xef | (byte)((param_2 & 1) << 4);
    DAT_40045b38 = DAT_40045b38 & 0xef | (byte)(((param_2 & 2) >> 1) << 4);
  }
  if ((param_1 & 0x20) != 0) {
    DAT_400409e5 = 4;
    _DAT_40040016 = _DAT_40040016 | 0x100;
    _DAT_40040056 = _DAT_40040056 & 0xfeff;
    FUN_08006c58(0x22);
    FUN_08006974(0x22);
    DAT_40045b39 = DAT_40045b39 & 0xdf | (byte)((param_2 & 1) << 5);
    DAT_40045b38 = DAT_40045b38 & 0xdf | (byte)(((param_2 & 2) >> 1) << 5);
  }
  if ((param_1 & 0x40) != 0) {
    DAT_400409e6 = 3;
    _DAT_4004001e = _DAT_4004001e | 4;
    _DAT_40040052 = _DAT_40040052 & 0xfffb;
    FUN_08006c58(0x23);
    FUN_08006974(0x23);
    DAT_40045b39 = DAT_40045b39 & 0xbf | (byte)((param_2 & 1) << 6);
    DAT_40045b38 = DAT_40045b38 & 0xbf | (byte)(((param_2 & 2) >> 1) << 6);
  }
  if ((param_1 & 0x80) != 0) {
    DAT_400409e7 = 2;
    _DAT_40040012 = _DAT_40040012 | 0x20;
    _DAT_40040052 = _DAT_40040052 & 0xffdf;
    FUN_08006c58(0x24);
    FUN_08006974(0x24);
    DAT_40045b39 = DAT_40045b39 & 0x7f | (byte)((param_2 & 1) << 7);
    DAT_40045b38 = DAT_40045b38 & 0x7f | (byte)(((param_2 & 2) >> 1) << 7);
  }
  for (bVar1 = 0; bVar1 < 2; bVar1 = bVar1 + 1) {
  }
  return;
}



/* ==== 080072e4 FUN_080072e4 ==== */

void FUN_080072e4(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_08006974(1);
    FUN_08006d58(1);
  }
  if ((param_1 & 2) != 0) {
    FUN_08006974(2);
    FUN_08006d58(2);
  }
  if ((param_1 & 4) != 0) {
    FUN_08006974(3);
    FUN_08006d58(3);
  }
  if ((param_1 & 8) != 0) {
    FUN_08006974(4);
    FUN_08006d58(4);
  }
  if ((param_1 & 0x10) != 0) {
    FUN_08006974(0x21);
    FUN_08006d58(0x21);
  }
  if ((param_1 & 0x20) != 0) {
    FUN_08006974(0x22);
    FUN_08006d58(0x22);
  }
  if ((param_1 & 0x40) != 0) {
    FUN_08006974(0x23);
    FUN_08006d58(0x23);
  }
  if ((param_1 & 0x80) != 0) {
    FUN_08006974(0x24);
    FUN_08006d58(0x24);
  }
  return;
}



/* ==== 0800738a FUN_0800738a ==== */

void FUN_0800738a(uint param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_08006c58(1);
    FUN_08006974(1);
  }
  if ((param_1 & 2) != 0) {
    FUN_08006c58(2);
    FUN_08006974(2);
  }
  if ((param_1 & 4) != 0) {
    FUN_08006c58(3);
    FUN_08006974(3);
  }
  if ((param_1 & 8) != 0) {
    FUN_08006c58(4);
    FUN_08006974(4);
  }
  if ((param_1 & 0x10) != 0) {
    FUN_08006c58(0x21);
    FUN_08006974(0x21);
  }
  if ((param_1 & 0x20) != 0) {
    FUN_08006c58(1);
    FUN_08006974(0x22);
  }
  if ((param_1 & 0x40) != 0) {
    FUN_08006c58(0x23);
    FUN_08006974(0x23);
  }
  if ((param_1 & 0x80) != 0) {
    FUN_08006c58(0x24);
    FUN_08006974(0x24);
  }
  return;
}



/* ==== 08007430 vec18_08007430 ==== */

void vec18_08007430(void)

{
  FUN_08006b0c(0x12);
  if (DAT_200007fc == 0) {
    FUN_080080b8(1);
  }
  else {
    DAT_200007fc = DAT_200007fc + -1;
  }
  return;
}



/* ==== 08007458 vec19_08007458 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec19_08007458(void)

{
  FUN_08006b0c(0x13);
  DAT_20000800 = DAT_20000800 + 1;
  if ((_DAT_40041da2 & 1) == 0) {
    DAT_200007f0 = _DAT_40041f1a + 1;
  }
  else {
    DAT_200007f0 = _DAT_40041f1a + 0x10001;
  }
  return;
}



/* ==== 080074a4 vec20_080074a4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec20_080074a4(void)

{
  FUN_08006b0c(0x14);
  DAT_20000804 = DAT_20000804 + 1;
  if ((_DAT_40041da4 & 1) == 0) {
    DAT_200007f4 = _DAT_40041f64 + 1;
  }
  else {
    DAT_200007f4 = _DAT_40041f64 + 0x10001;
  }
  return;
}



/* ==== 080074f0 vec21_080074f0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec21_080074f0(void)

{
  FUN_08006b0c(0x15);
  DAT_20000808 = DAT_20000808 + 1;
  if ((_DAT_40041da6 & 1) == 0) {
    DAT_200007f8 = _DAT_40041f66 + 1;
  }
  else {
    DAT_200007f8 = _DAT_40041f66 + 0x10001;
  }
  return;
}



/* ==== 0800753c vec27_0800753c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec27_0800753c(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006ee4(0x1b);
  cVar2 = FUN_08006ee4(0x3b);
  if (cVar1 != '\0') {
    FUN_08006b94(0x1b);
    DAT_2000082c = DAT_2000082c + 1;
    if ((_DAT_400421a0 & 1) == 0) {
      DAT_2000080c = _DAT_40042318 + 1;
    }
    else {
      DAT_2000080c = _DAT_40042318 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_08006b94(0x3b);
    DAT_2000083c = DAT_2000083c + 1;
    if ((_DAT_400421a8 & 1) == 0) {
      DAT_2000081c = _DAT_40042368 + 1;
    }
    else {
      DAT_2000081c = _DAT_40042368 + 0x10001;
    }
  }
  return;
}



/* ==== 080075ec vec28_080075ec ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec28_080075ec(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006ee4(0x1b);
  cVar2 = FUN_08006ee4(0x3b);
  if (cVar1 != '\0') {
    FUN_08006b94(0x1c);
    DAT_20000830 = DAT_20000830 + 1;
    if ((_DAT_400421a2 & 1) == 0) {
      DAT_20000810 = _DAT_4004231a + 1;
    }
    else {
      DAT_20000810 = _DAT_4004231a + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_08006b94(0x3c);
    DAT_20000840 = DAT_20000840 + 1;
    if ((_DAT_400421aa & 1) == 0) {
      DAT_20000820 = _DAT_4004236a + 1;
    }
    else {
      DAT_20000820 = _DAT_4004236a + 0x10001;
    }
  }
  return;
}



/* ==== 0800769c vec29_0800769c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec29_0800769c(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006ee4(0x1b);
  cVar2 = FUN_08006ee4(0x3b);
  if (cVar1 != '\0') {
    FUN_08006b94(0x1d);
    DAT_20000834 = DAT_20000834 + 1;
    if ((_DAT_400421a4 & 1) == 0) {
      DAT_20000814 = _DAT_40042364 + 1;
    }
    else {
      DAT_20000814 = _DAT_40042364 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_08006b94(0x3d);
    DAT_20000844 = DAT_20000844 + 1;
    if ((_DAT_400421ac & 1) == 0) {
      DAT_20000824 = _DAT_4004236c + 1;
    }
    else {
      DAT_20000824 = _DAT_4004236c + 0x10001;
    }
  }
  return;
}



/* ==== 08007748 vec30_08007748 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec30_08007748(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006ee4(0x1b);
  cVar2 = FUN_08006ee4(0x3b);
  if (cVar1 != '\0') {
    FUN_08006b94(0x1e);
    DAT_20000838 = DAT_20000838 + 1;
    if ((_DAT_400421a6 & 1) == 0) {
      DAT_20000818 = _DAT_40042366 + 1;
    }
    else {
      DAT_20000818 = _DAT_40042366 + 0x10001;
    }
  }
  if (cVar2 != '\0') {
    FUN_08006b94(0x3e);
    DAT_20000848 = DAT_20000848 + 1;
    if ((_DAT_400421ae & 1) == 0) {
      DAT_20000828 = _DAT_4004236e + 1;
    }
    else {
      DAT_20000828 = _DAT_4004236e + 0x10001;
    }
  }
  return;
}



/* ==== 080077f4 FUN_080077f4 ==== */

undefined4 FUN_080077f4(int param_1)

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



/* ==== 08007830 FUN_08007830 ==== */

void FUN_08007830(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040070) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 08007844 FUN_08007844 ==== */

uint FUN_08007844(int param_1,uint param_2)

{
  return (uint)*(ushort *)(param_1 * 2 + 0x40040080) & 1 << (param_2 & 0xff) & 0xffffU;
}



/* ==== 0800785c FUN_0800785c ==== */

void FUN_0800785c(int param_1,uint param_2,undefined4 param_3)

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



/* ==== 08007a2c FUN_08007a2c ==== */

void FUN_08007a2c(int param_1,uint param_2)

{
  *(short *)(param_1 * 2 + 0x40040060) = (short)(1 << (param_2 & 0xff));
  return;
}



/* ==== 08007a40 FUN_08007a40 ==== */

void FUN_08007a40(int param_1,uint param_2)

{
  *(ushort *)(param_1 * 2 + 0x40040000) = *(ushort *)(param_1 * 2 + 0x40040000) ^ (ushort)(1 << (param_2 & 0xff));
  return;
}



/* ==== 08007a60 FUN_08007a60 ==== */

void FUN_08007a60(void)

{
  FUN_0800beb4(DAT_20000594 + 2000,DAT_20000593,DAT_20000592,DAT_20000590,DAT_2000058f,DAT_2000058e);
  return;
}



/* ==== 08007a88 FUN_08007a88 ==== */

void FUN_08007a88(undefined1 *param_1)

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



/* ==== 08007aec FUN_08007aec ==== */

void FUN_08007aec(int param_1)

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



/* ==== 08007b6c FUN_08007b6c ==== */

void FUN_08007b6c(void)

{
  DAT_40044f5d = DAT_40044f5d & 0xf8;
  DAT_40044f5e = DAT_40044f5e & 0xf7;
  FUN_080069fc(0x17);
  FUN_08008f00(0x17);
  return;
}



/* ==== 08007b98 FUN_08007b98 ==== */

undefined4 FUN_08007b98(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((param_1 < 1) || (6 < param_1)) {
    uVar1 = 0x81;
  }
  else {
    FUN_08006c98(0x17);
    DAT_40044f5d = DAT_40044f5d & 0xf8 | (byte)param_1;
    DAT_40044f5e = DAT_40044f5e & 0xf7;
    FUN_080069fc(0x17);
    FUN_08008f00(0x17);
    FUN_08006d98(0x17);
  }
  return uVar1;
}



/* ==== 08007be4 FUN_08007be4 ==== */

void FUN_08007be4(undefined1 *param_1)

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



/* ==== 08007c3c FUN_08007c3c ==== */

void FUN_08007c3c(void)

{
  byte bVar1;
  
  FUN_080069fc(0x17);
  FUN_08008f00(0x17);
  FUN_08006d98(0x17);
  bVar1 = DAT_40044f5e;
  DAT_40044f5d = DAT_40044f5d | 0x80;
  do {
  } while ((DAT_40044f5e & 2) == 0);
  DAT_40044f5e = DAT_40044f5e & 0xfe;
  do {
  } while ((bVar1 & 2) != 0);
  return;
}



/* ==== 08007c98 FUN_08007c98 ==== */

void FUN_08007c98(void)

{
  DAT_40044f5d = 0;
  FUN_08006c98(0x17);
  FUN_080069fc(0x17);
  FUN_08008f00(0x17);
  return;
}



/* ==== 08007cb8 FUN_08007cb8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007cb8(void)

{
  DAT_20001882 = (undefined1)_DAT_0850020a;
  DAT_20001883 = (undefined1)(_DAT_0850020a >> 8);
  if (_DAT_0850020a == 0xffff) {
    DAT_20001882 = 0;
    DAT_20001883 = 0;
  }
  else if (200 < _DAT_0850020a) {
    DAT_20001882 = 200;
    DAT_20001883 = 0;
  }
  return;
}



/* ==== 08007d04 FUN_08007d04 ==== */

void FUN_08007d04(void)

{
  FUN_08006404(0x850023c,&DAT_20001884,0x14);
  if ((((DAT_20001884 != 'K') || (DAT_20001885 != 'S')) || (DAT_20001886 != 'C')) &&
     (((FUN_08006404(0x850023c,&DAT_20001884,0x14), DAT_20001884 != 'K' || (DAT_20001885 != 'S')) || (DAT_20001886 != 'C')))) {
    FUN_080032e0(&DAT_20001884,"KSC02AV0222D08***",0x14);
  }
  return;
}



/* ==== 08007d78 FUN_08007d78 ==== */

uint FUN_08007d78(uint param_1,undefined4 param_2)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
    FUN_08007830(2,0);
    if ((param_1 & 0x80) == 0) {
      FUN_08007830(2,1);
    }
    else {
      FUN_08007a2c(2,1);
    }
    param_1 = (param_1 & 0x7f) << 1;
    FUN_0800e616(param_2);
    FUN_08007a2c(2,0);
    uVar3 = (uVar3 & 0x7f) * 2;
    iVar2 = FUN_08007844(2);
    if (iVar2 != 0) {
      uVar3 = uVar3 + 1;
    }
    FUN_0800e616(param_2);
  }
  return uVar3;
}



/* ==== 08007de0 FUN_08007de0 ==== */

uint FUN_08007de0(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
                    /* WARNING: Switch is manually overridden */
  switch((uint)*(byte *)(param_1 + 0x8007db1) * 2) {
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



/* ==== 08007e90 FUN_08007e90 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007e90(void)

{
  ushort uVar1;
  undefined2 uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  undefined4 in_r3;
  
  if ((DAT_2000185a == '\x01') || (CONCAT11(DAT_2000185c,DAT_2000185b) == 0)) {
    if ((uint)((int)(uint)_DAT_200017ea >> 2) < (uint)_DAT_200017e3) {
      iVar3 = FUN_0800344e((uint)_DAT_200017ea * 9,10,(uint)_DAT_200017ea * 8,DAT_200017ea,in_r3);
      if ((int)(uint)_DAT_200017e3 < iVar3) {
        DAT_2000185b = (undefined1)_DAT_200017e3;
        DAT_2000185c = (undefined1)(_DAT_200017e3 >> 8);
        uVar4 = FUN_080033a2(&DAT_20001861);
        FUN_080033c4(uVar4,&DAT_2000185d);
      }
    }
    DAT_20001865 = 0;
    DAT_20001866 = 0;
    DAT_2000185a = '\0';
  }
  else if ((0x9c4 < _DAT_200017e3) && (_DAT_200017e3 < 9000)) {
    iVar3 = FUN_0800344e(_DAT_200017ea,1000,DAT_200017eb,DAT_200017ea,in_r3);
    if ((int)(iVar3 + (uint)_DAT_200017e3) < (int)(uint)CONCAT11(DAT_2000185c,DAT_2000185b)) {
      uVar5 = FUN_080033a2(&DAT_20001861);
      iVar3 = FUN_080033a2(&DAT_2000185d);
      if (iVar3 + 0x54600U < uVar5) {
        uVar1 = CONCAT11(DAT_2000185c,DAT_2000185b);
        uVar5 = (uint)_DAT_200017e3;
        iVar3 = FUN_080033a2(&DAT_20001861);
        iVar6 = FUN_080033a2(&DAT_2000185d);
        uVar4 = FUN_0800343a(iVar3 - iVar6,100);
        uVar2 = FUN_0800343a((uVar1 - uVar5) * 0x17a0,uVar4);
        DAT_20001865 = (undefined1)uVar2;
        DAT_20001866 = (undefined1)((ushort)uVar2 >> 8);
        DAT_20001867 = DAT_20001865;
        DAT_20001868 = DAT_20001866;
      }
    }
  }
  return;
}



/* ==== 08008020 vec-1_08008020 ==== */

void vec_1_08008020(void)

{
  FUN_0800d610();
  FUN_0800dce0();
  FUN_0800d630();
  return;
}



/* ==== 08008030 FUN_08008030 ==== */

void FUN_08008030(void)

{
  DAT_20000850 = FUN_080041ac();
  return;
}



/* ==== 08008040 FUN_08008040 ==== */

void FUN_08008040(void)

{
  disableIRQinterrupts();
  DAT_20000850 = FUN_080041ac();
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



/* ==== 080080b8 FUN_080080b8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080080b8(ushort param_1)

{
  _DAT_40041db4 = _DAT_40041db4 | param_1;
  return;
}



/* ==== 080080c8 FUN_080080c8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080080c8(ushort param_1)

{
  _DAT_400421b2 = _DAT_400421b2 | param_1;
  return;
}



/* ==== 080080d8 FUN_080080d8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080080d8(ushort param_1)

{
  _DAT_400421b4 = _DAT_400421b4 | param_1;
  return;
}



/* ==== 080080e8 FUN_080080e8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080080e8(int param_1,short param_2)

{
  byte bVar1;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 2;
  _DAT_400421b6 = 0xf0;
  FUN_080080d8(param_1);
  if (param_1 == 1) {
    FUN_08006b50(0x1b);
    FUN_08008f30(0x1b);
    _DAT_40042190 = 0x8000;
    _DAT_40042318 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffe;
  }
  else if (param_1 == 2) {
    FUN_08006b50(0x1c);
    FUN_08008f30(0x1c);
    _DAT_40042192 = 0x8000;
    _DAT_4004231a = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffd;
  }
  else if (param_1 == 4) {
    FUN_08006b50(0x1d);
    FUN_08008f30(0x1d);
    _DAT_40042194 = 0x8000;
    _DAT_40042364 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfffb;
  }
  else if (param_1 == 8) {
    FUN_08006b50(0x1e);
    FUN_08008f30(0x1e);
    _DAT_40042196 = 0x8000;
    _DAT_40042366 = param_2 + -1;
    _DAT_400421ba = _DAT_400421ba & 0xfff7;
  }
  FUN_080080c8(param_1);
  return;
}



/* ==== 080081dc FUN_080081dc ==== */

uint FUN_080081dc(int param_1,int param_2)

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



/* ==== 08008250 FUN_08008250 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08008250(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_18;
  
  local_18 = param_4;
  iVar1 = FUN_08008650(param_1,param_2,&local_18);
  if (iVar1 == 0) {
    _DAT_40041014 = 3;
    _DAT_40041016 = _DAT_40041016 & 0xfff0 | (ushort)(byte)local_18;
    _DAT_40041110 = (ushort)local_18._1_1_ << 9;
    _DAT_40041112 = (ushort)local_18._1_1_ << 9;
    _DAT_40041012 = _DAT_40041012 | 3;
  }
  return iVar1;
}



/* ==== 080082b4 FUN_080082b4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_080082b4(undefined4 param_1,undefined4 param_2)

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
  uVar2 = FUN_08008250(param_1,param_2);
  return uVar2;
}



/* ==== 080083d0 FUN_080083d0 ==== */

void FUN_080083d0(void)

{
  FUN_080068ec(7);
  FUN_080068ec(8);
  FUN_08008ed0(7);
  FUN_08008ed0(8);
  FUN_08006d18(7);
  FUN_08006d18(8);
  return;
}



/* ==== 080083f8 FUN_080083f8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080083f8(void)

{
  FUN_08006bd8(7);
  FUN_08006bd8(7);
  _DAT_40041014 = _DAT_40041014 | 3;
  _DAT_4004101a = _DAT_4004101a & 0xfffe;
  FUN_080068ec(7);
  FUN_080068ec(7);
  return;
}



/* ==== 08008434 FUN_08008434 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_08008434(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_18;
  
  local_18 = param_4;
  iVar1 = FUN_08008650(param_1,param_2,&local_18);
  if (iVar1 == 0) {
    _DAT_40041214 = 3;
    _DAT_40041216 = (ushort)(byte)local_18;
    _DAT_40041310 = (ushort)local_18._1_1_ << 9;
    _DAT_40041312 = (ushort)local_18._1_1_ << 9;
    _DAT_40041212 = _DAT_40041212 | 3;
  }
  return iVar1;
}



/* ==== 08008484 FUN_08008484 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_08008484(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  undefined4 uVar2;
  
  bVar1 = DAT_40020420;
  DAT_40020420 = bVar1 | 8;
  _DAT_40041214 = _DAT_40041214 | 3;
  FUN_08006cd8(10);
  FUN_08006cd8(0xb);
  FUN_08006cd8(0xc);
  FUN_08006a84(10);
  FUN_08006a84(0xb);
  FUN_08006a84(0xc);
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
  uVar2 = FUN_08008434(param_1,param_2);
  FUN_080085c4();
  return uVar2;
}



/* ==== 080085c4 FUN_080085c4 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_080085c4(void)

{
  _DAT_40041218 = _DAT_40041218 | 1;
  _DAT_4004121a = _DAT_4004121a | 1;
  _DAT_40041212 = _DAT_40041212 | 3;
  FUN_08006a84(10);
  FUN_08006a84(0xb);
  FUN_08008f18(10);
  FUN_08008f18(0xb);
  FUN_08006dd8(10);
  FUN_08006dd8(0xb);
  return;
}



/* ==== 08008614 FUN_08008614 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008614(void)

{
  FUN_08006cd8(10);
  FUN_08006cd8(0xb);
  _DAT_40041214 = _DAT_40041214 | 3;
  _DAT_4004121a = _DAT_4004121a & 0xfffe;
  FUN_08006a84(10);
  FUN_08006a84(0xb);
  return;
}



/* ==== 08008650 FUN_08008650 ==== */

undefined4 FUN_08008650(undefined4 param_1,undefined4 param_2,undefined1 *param_3)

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
    uVar1 = FUN_0800343a(param_1,(&DAT_080105b6)[uVar4]);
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



/* ==== 080086c8 FUN_080086c8 ==== */

void FUN_080086c8(void)

{
  if (DAT_200007e8 != 0) {
    if (DAT_20000692 < DAT_200007e8) {
      DAT_20000692 = DAT_200007e8;
    }
    if (DAT_200007e8 + 4 < (uint)DAT_20000692) {
      DAT_2000068e = DAT_2000068e + 1;
      FUN_08008d44(&DAT_20002a1e,DAT_200007e8);
      DAT_20000692 = 0;
      DAT_200007e8 = 0;
    }
    else {
      DAT_20000692 = DAT_20000692 + 1;
    }
  }
  return;
}



/* ==== 08008730 FUN_08008730 ==== */

void FUN_08008730(void)

{
  if (DAT_200007ea != 0) {
    if (DAT_20000684 < DAT_200007ea) {
      DAT_20000684 = DAT_200007ea;
    }
    if (DAT_200007ea + 4 < (uint)DAT_20000684) {
      DAT_20000688 = DAT_20000688 + 1;
      FUN_08008db4(&DAT_20002c1e,DAT_200007ea);
      DAT_20000684 = 0;
      DAT_200007ea = 0;
    }
    else {
      DAT_20000684 = DAT_20000684 + 1;
    }
  }
  return;
}



/* ==== 08008798 FUN_08008798 ==== */

void FUN_08008798(undefined4 param_1,char *param_2,int param_3)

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
  FUN_080081dc(param_2[1],param_2[2]);
  uVar1 = FUN_080081dc(param_2[3],param_2[4]);
  FUN_080081dc(param_2[5],param_2[6]);
  iVar4 = FUN_080081dc(param_2[7],param_2[8]);
  iVar5 = FUN_0800ac2c(local_24,param_2);
  if (iVar5 == 0) {
    return;
  }
  DAT_2000053b = DAT_2000053b + '\x01';
  DAT_20000538 = (undefined1)iVar4;
  DAT_20000539 = (undefined1)param_1;
  DAT_2000187a = 200;
  DAT_2000053a = uVar1;
  for (uVar6 = 0; (int)uVar6 < (int)((uint)local_24[0] + ((int)(uint)local_24[0] >> 6) * -0x40); uVar6 = uVar6 + 1 & 0xffff) {
    cVar2 = FUN_080081dc(param_2[uVar6 * 2 + 0xd],param_2[uVar6 * 2 + 0xe]);
    local_64[uVar6] = cVar2;
  }
  if (iVar4 == 0xb9) goto LAB_08008cc0;
  if (iVar4 < 0xba) {
    if (iVar4 == 0xa4) goto LAB_08008c74;
    if (iVar4 < 0xa5) {
      if (iVar4 == 0x99) {
        FUN_08005d78(param_1,0x99,auStack_a4,0);
        return;
      }
      if (iVar4 < 0x9a) {
        if (iVar4 == 0x3d) {
          uVar6 = FUN_080033a2(&DAT_2000186e);
          if (uVar6 < 0x65) {
            return;
          }
          FUN_0800b72c();
          return;
        }
        if (iVar4 < 0x3e) {
          if (iVar4 == 0x31) goto LAB_08008d08;
          if (iVar4 == 0x32) goto LAB_08008cc0;
          if (iVar4 == 0x33) goto LAB_08008d08;
          bVar7 = iVar4 == 0x35;
        }
        else {
          if (iVar4 == 0x42) {
            if ((DAT_20001857 == 0) || (iVar4 = FUN_0800ba0c(), iVar4 != 1)) {
              FUN_0800487c(param_1);
              return;
            }
            return;
          }
          if (iVar4 == 0x44) {
            if (DAT_20001857 != 0) {
              DAT_20001857 = DAT_20001857 - 1;
              FUN_0800344e(DAT_20001857,10);
              if (extraout_r1 != 2) {
                iVar4 = FUN_0800ba0c();
                if (iVar4 != 0) {
                  if (DAT_20001857 < 0x14) {
                    DAT_20001857 = 200;
                    return;
                  }
                  return;
                }
                if (10 < DAT_20001857) {
                  DAT_20001857 = 10;
                }
              }
            }
            if (local_64[1] == '\x01') {
              DAT_20001826 = 0;
              DAT_20001827 = 0;
            }
            else {
              DAT_20001826 = 0xe8;
              DAT_20001827 = 3;
            }
            FUN_08004af0(param_1);
            return;
          }
          if (iVar4 == 0x8c) goto LAB_08008d08;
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
        switch((uint)*(byte *)(iVar4 + 0x80087f2) * 2) {
        case 0xb2:
          goto LAB_080087b6;
        case 0x1bc:
          break;
        case 0x1be:
          goto LAB_08008c74;
        case 0x1c0:
          break;
        case 0x1c2:
          break;
        case 0x1c4:
          if (local_64[0] != '\0') {
            DAT_2000183e = 0;
            DAT_2000183f = 10;
            DAT_20001840 = 0;
          }
          FUN_08005d78(param_1,0x9d,auStack_a4,0);
          return;
        case 0x1c6:
          if (local_64[0] != '\0') {
            DAT_2000183e = 1;
            DAT_2000183f = 10;
            DAT_20001840 = 0;
          }
          FUN_08005d78(param_1,0x9c,auStack_a4,0);
          return;
        case 0x1c8:
          if (local_64[0] == '\0') {
            DAT_20001838 = 0x78;
            DAT_20001839 = 1;
            FUN_08009f08(1);
          }
          else {
            DAT_20001839 = 0x78;
            DAT_20001838 = 1;
            FUN_08009f08(0);
          }
          FUN_08005d78(param_1,0x9b,auStack_a4,0);
          return;
        case 0x1ca:
          if (local_64[0] == '\0') {
            DAT_20001836 = 0x78;
            DAT_20001837 = 1;
            FUN_08009ef8(1);
          }
          else {
            DAT_20001837 = 0x78;
            DAT_20001836 = 1;
            FUN_08009ef8(0);
          }
          FUN_08005d78(param_1,0x9a,auStack_a4,0);
          return;
        }
      }
      goto LAB_08008cc0;
    }
                    /* WARNING: Switch is manually overridden */
    switch((uint)*(byte *)(iVar4 + 0x80087fa) * 2) {
    case 0x9e:
LAB_080087b6:
      return;
    case 0x1b8:
      goto LAB_08008cc0;
    case 0x1ba:
      goto LAB_08008cc0;
    case 0x1bc:
      goto LAB_08008c74;
    case 0x1be:
      goto LAB_08008c74;
    case 0x1c0:
      break;
    case 0x1c2:
      goto LAB_08008cc0;
    case 0x1c4:
      goto LAB_08008cc0;
    case 0x1c6:
      goto LAB_08008cc0;
    case 0x1c8:
      goto LAB_08008c74;
    case 0x1ca:
      goto LAB_08008c74;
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
      goto LAB_08008c74;
    case 0x1d8:
      break;
    case 0x1da:
    }
LAB_08008d08:
    iVar4 = FUN_08004c48(iVar4,local_64,auStack_a4,local_24[0]);
    FUN_08005d78(param_1,0,auStack_a4,iVar4 + ((int)(((uint)(iVar4 >> 0x1f) >> 0x1a) + iVar4) >> 6) * -0x40 & 0xff);
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((uint)*(byte *)(iVar4 + 0x8008806) * 2) {
  case 0x48:
    if ((((local_64[0] == 'U') && (local_64[1] == 'I')) && (local_64[2] == 'D')) && (local_64[3] == '?')) {
      FUN_08004a88(param_1);
    }
    else {
      FUN_08004acc(param_1);
    }
    DAT_2000185a = 1;
    return;
  case 0x7e:
    goto LAB_080087b6;
  case 0x90:
    for (uVar6 = 0; uVar6 < 0x14; uVar6 = uVar6 + 1 & 0xff) {
      auStack_a4[uVar6] = (&DAT_20001884)[uVar6];
    }
    FUN_08005d78(param_1,0xc2,auStack_a4,0x14);
    return;
  case 0x158:
    for (uVar6 = 0; uVar6 < 0x14; uVar6 = uVar6 + 1 & 0xffff) {
      cVar2 = local_64[uVar6];
      (&DAT_200020c4)[uVar6] = cVar2;
      (&DAT_20001884)[uVar6] = cVar2;
    }
    if (DAT_20001884 != 'K') {
      return;
    }
    if (DAT_20001885 != 'S') {
      return;
    }
    if (DAT_20001886 == 'C') {
      DAT_2000187e = 1;
      FUN_08005d78(param_1,0xc3,auStack_a4,0);
      uVar3 = FUN_08007de0(DAT_2000188a,DAT_2000188c);
      DAT_200017ea = (char)uVar3;
      DAT_200017eb = (char)((ushort)uVar3 >> 8);
      return;
    }
    return;
  case 0x1bc:
    if (local_64[0] == -0x20) {
      FUN_0800a07c();
      FUN_0800f2f0();
      DAT_2000183c = 0;
      DAT_2000185a = 1;
      FUN_08005d78(param_1,0xff,auStack_a4,0);
      return;
    }
    if (local_64[0] == 'P') {
      FUN_0800b72c();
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
    goto LAB_08008d08;
  case 0x1f0:
    goto LAB_08008d08;
  case 0x1f2:
    goto LAB_08008cc0;
  case 500:
    goto LAB_08008cc0;
  case 0x1f6:
    goto LAB_08008d08;
  case 0x1f8:
    goto LAB_08008cc0;
  case 0x1fa:
    goto LAB_08008cc0;
  case 0x1fc:
LAB_08008cc0:
    iVar4 = FUN_08004f20(iVar4,local_64,auStack_a4,local_24[0]);
    FUN_08005d78(param_1,0,auStack_a4,iVar4 + ((int)(((uint)(iVar4 >> 0x1f) >> 0x1a) + iVar4) >> 6) * -0x40 & 0xff);
    return;
  }
LAB_08008c74:
  iVar4 = FUN_08005348(iVar4,local_64,auStack_a4,local_24[0]);
  FUN_08005d78(param_1,0,auStack_a4,iVar4 + ((int)(((uint)(iVar4 >> 0x1f) >> 0x1a) + iVar4) >> 6) * -0x40 & 0xff);
  return;
}



/* ==== 08008d44 FUN_08008d44 ==== */

int FUN_08008d44(char *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (param_2 < 2) {
    iVar1 = 0;
  }
  else if (param_1[1] == '~') {
    iVar2 = FUN_080081dc(param_1[2],param_1[3],param_3,param_4,param_4);
    iVar3 = FUN_080081dc(param_1[4],param_1[5]);
    iVar4 = FUN_080081dc(param_1[6],param_1[7]);
    iVar1 = iVar4;
    if (((iVar2 == 0x25) && (iVar1 = iVar3, iVar3 == 2)) && (iVar4 == 0x46)) {
      if (*param_1 == -0x5b) {
        FUN_08008798(1,param_1 + 1,param_2 - 1U & 0xffff);
      }
      else if (*param_1 == -0x56) {
        FUN_08004154(param_1 + 1,param_2 - 1U & 0xffff);
      }
      iVar1 = 0;
    }
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}



/* ==== 08008db4 FUN_08008db4 ==== */

undefined4 FUN_08008db4(char *param_1,int param_2)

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
    iVar2 = FUN_080081dc(param_1[1],param_1[2]);
    local_18 = FUN_080081dc(param_1[3],param_1[4]);
    iVar3 = FUN_080081dc(param_1[5],param_1[6]);
    if (((iVar2 == 0x25) && (local_18 == 2)) && (iVar3 == 0x46)) {
      FUN_08004094(param_1,param_2);
      uVar1 = 0;
    }
    else {
      uVar1 = FUN_08008798(0,param_1,param_2);
    }
  }
  else {
    if (((*param_1 == -0x56) && (param_1[1] == 'U')) && (param_1[2] == 'a')) {
      local_21 = 0x30;
      FUN_08005d78(0,0x3d,auStack_30,0x10);
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 08008e3c FUN_08008e3c ==== */

void FUN_08008e3c(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_080082b4(DAT_20000850,param_1);
  FUN_080083d0();
  if (iVar1 != 0x80) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08008e60 FUN_08008e60 ==== */

void FUN_08008e60(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = FUN_08008484(DAT_20000850,param_1);
  if (iVar1 != 0x80) {
    return;
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08008e80 FUN_08008e80 ==== */

bool FUN_08008e80(int param_1)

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



/* ==== 08008ed0 FUN_08008ed0 ==== */

void FUN_08008ed0(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08008ee8 FUN_08008ee8 ==== */

void FUN_08008ee8(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08008f00 FUN_08008f00 ==== */

void FUN_08008f00(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08008f18 FUN_08008f18 ==== */

void FUN_08008f18(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08008f30 FUN_08008f30 ==== */

void FUN_08008f30(uint param_1)

{
  if (-1 < (int)param_1) {
    DAT_e000e280 = 1 << (param_1 & 0x1f);
  }
  return;
}



/* ==== 08008f48 FUN_08008f48 ==== */

int FUN_08008f48(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_1 != 0) {
    if ((param_1 & 0xff) == 0) {
      if ((param_1 & 0xff00) == 0) {
        if ((param_1 & 0xff0000) == 0) {
          iVar1 = (byte)(&DAT_080105d6)[param_1 >> 0x18] + 0x19;
        }
        else {
          iVar1 = (byte)(&DAT_080105d6)[(int)(param_1 & 0xff0000) >> 0x10] + 0x11;
        }
      }
      else {
        iVar1 = (byte)(&DAT_080105d6)[(int)(param_1 & 0xff00) >> 8] + 9;
      }
    }
    else {
      iVar1 = (byte)(&DAT_080105d6)[param_1 & 0xff] + 1;
    }
  }
  return iVar1;
}



/* ==== 08008fb8 FUN_08008fb8 ==== */

longlong FUN_08008fb8(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6,undefined1 param_7,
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
  FUN_0800d69a(*(undefined4 *)(param_1 + 0x28),0x23,*(undefined4 *)(param_1 + 0x2c),param_4,param_2,param_3,param_4);
  uVar2 = FUN_0800d5d0(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_1 + 0x24),*(int *)(param_1 + 0x28) + *(int *)(param_1 + 0x2c) + -4,
                       &LAB_0800d9b0_1,*(undefined4 *)(param_1 + 0x20));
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
  FUN_0800ddec(param_1 + 0x44,param_1,0x800dc51,param_1,0,0);
  return (ulonglong)uVar3 << 0x20;
}



/* ==== 08009040 FUN_08009040 ==== */

void FUN_08009040(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined1 param_5)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 9) = param_5;
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
  *(undefined4 *)(param_1 + 0x1c) = param_2;
  *(undefined4 *)(param_1 + 0x20) = param_3;
  *(undefined4 *)(param_1 + 0x28) = 0;
  *(undefined4 *)(param_1 + 0x24) = param_4;
  for (iVar1 = 0; iVar1 < 1; iVar1 = iVar1 + 1) {
    FUN_0800d656(iVar1 * 8 + param_1 + 0x14);
  }
  return;
}



/* ==== 0800907c FUN_0800907c ==== */

void FUN_0800907c(int param_1)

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



/* ==== 080090ac FUN_080090ac ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_080090ac(short param_1)

{
  short sVar1;
  
  sVar1 = FUN_0800344e((short)(_DAT_08500c6c - param_1) * 0x3c,(int)_DAT_08500c6c - (int)_DAT_08500c68);
  return (int)(short)(sVar1 + 0x19);
}



/* ==== 080090d8 FUN_080090d8 ==== */

undefined2 FUN_080090d8(void)

{
  undefined2 uVar1;
  
  DAT_20001fe8 = FUN_08003664(0,10,&DAT_20001f98);
  uVar1 = FUN_0800343a(DAT_20001fe8 * 0x3d,0x66d);
  return uVar1;
}



/* ==== 08009108 FUN_08009108 ==== */

void FUN_08009108(void)

{
  FUN_080036e4();
  return;
}



/* ==== 08009110 vec22_08009110 ==== */

/* WARNING: Removing unreachable block (ram,0x08009132) */
/* WARNING: Removing unreachable block (ram,0x08009136) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec22_08009110(void)

{
  DAT_40006058 = 0;
  *DAT_20000694 = DAT_4004500f;
  DAT_20000694 = DAT_20000694 + 1;
  *DAT_20000698 = _DAT_4004500e;
  DAT_20000698 = DAT_20000698 + 1;
  DAT_2000069c = DAT_2000069c + 1;
  DAT_200006a0 = FUN_080090ac((int)_DAT_4004500e);
  return;
}



/* ==== 080091ac FUN_080091ac ==== */

void FUN_080091ac(void)

{
  short sVar1;
  short sVar2;
  
  DAT_20001fe8 = FUN_08003664(0,10,&DAT_20001f98);
  DAT_20001fec = FUN_08003664(1,10,&DAT_20001fac);
  DAT_20001ff0 = FUN_08003664(2,10,&DAT_20001fc0);
  DAT_20001ff4 = FUN_08003664(0x81,10,&DAT_20001fd4);
  DAT_200005ae = FUN_0800343a(DAT_20001fe8 * 0x17d2,DAT_20001ff4);
  sVar1 = FUN_0800c664(DAT_20001fec);
  DAT_200005b0 = sVar1 + -4;
  sVar1 = FUN_0800c664(DAT_20001ff0);
  DAT_200005b2 = sVar1 + -5;
  sVar2 = (DAT_200005b0 + 0x111) * 10;
  DAT_200017d7 = (undefined1)sVar2;
  DAT_200017d8 = (undefined1)((ushort)sVar2 >> 8);
  sVar1 = (sVar1 + 0x10c) * 10;
  DAT_200017d9 = (undefined1)sVar1;
  DAT_200017da = (undefined1)((ushort)sVar1 >> 8);
  DAT_20001798 = (undefined1)DAT_200005b0;
  DAT_20001799 = (undefined1)((ushort)DAT_200005b0 >> 8);
  DAT_2000179a = (undefined1)DAT_200005b2;
  DAT_2000179b = (undefined1)((ushort)DAT_200005b2 >> 8);
  DAT_20001825 = FUN_0800344e(DAT_200005ae,100);
  return;
}



/* ==== 0800929c FUN_0800929c ==== */

void FUN_0800929c(void)

{
  byte bVar1;
  
  FUN_08003784();
  FUN_08003770();
  DAT_40045000 = 0;
  bVar1 = DAT_4002081a;
  DAT_4002081a = bVar1 & 0xfe;
  return;
}



/* ==== 080092c4 FUN_080092c4 ==== */

void FUN_080092c4(void)

{
  FUN_080036e4();
  return;
}



/* ==== 080092cc FUN_080092cc ==== */

void FUN_080092cc(undefined1 param_1,undefined2 param_2,undefined4 param_3,undefined4 param_4,undefined2 param_5,undefined2 param_6)

{
  DAT_200024a5 = (undefined1)param_3;
  DAT_200024a8 = (undefined2)param_4;
  DAT_200024aa = param_5;
  DAT_200024ac = param_6;
  DAT_200024a4 = param_1;
  DAT_200024a6 = param_2;
  FUN_08009304(3,6,param_3,param_4,param_4);
  DAT_200005ec = 1;
  return;
}



/* ==== 08009304 FUN_08009304 ==== */

/* WARNING: Removing unreachable block (ram,0x08009572) */
/* WARNING: Removing unreachable block (ram,0x08009350) */
/* WARNING: Removing unreachable block (ram,0x08009354) */
/* WARNING: Removing unreachable block (ram,0x08009356) */
/* WARNING: Removing unreachable block (ram,0x0800935a) */
/* WARNING: Removing unreachable block (ram,0x0800935c) */
/* WARNING: Removing unreachable block (ram,0x08009514) */
/* WARNING: Removing unreachable block (ram,0x08009518) */
/* WARNING: Removing unreachable block (ram,0x0800951a) */
/* WARNING: Removing unreachable block (ram,0x08009400) */

undefined4 FUN_08009304(int param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  ushort uVar4;
  uint uVar5;
  ushort local_30 [10];
  uint local_1c;
  undefined4 local_18;
  
  if ((param_1 == 1) || (param_1 == 3)) {
    local_18 = 4;
    local_1c = 4;
    FUN_08003150(local_30,&DAT_08010570,0x14);
    uVar3 = (uint)DAT_200024a4;
    uVar5 = (uint)DAT_200024a5;
    local_18 = (uint)DAT_200024a6;
    local_1c = (uint)DAT_200024a8;
    DAT_20002444 = (DAT_20002444 & 0x7f) + 0x80;
    if (0x5a < uVar3) {
      uVar3 = 0x5a;
    }
    if (0x5a < uVar5) {
      uVar5 = 0x5a;
    }
    bVar2 = FUN_0800344e(uVar3 * 10 + -0x2c,0x39);
    DAT_20002445 = bVar2 & 0xf | DAT_20002445 & 0xf0;
    bVar2 = FUN_0800344e(uVar5 * 10 + -0x2c,0x39);
    if (0x1400 < (int)local_18) {
      local_18 = 0x1400;
    }
    if (0x1400 < (int)local_1c) {
      local_1c = 0x1400;
    }
    for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1 & 0xff) {
      if (((int)(uint)local_30[uVar3] <= (int)local_18) && ((int)local_18 <= (int)(uint)local_30[uVar3 + 1])) {
        DAT_20002445 = DAT_20002445 & 0x8f | (byte)((uVar3 & 7) << 4);
        break;
      }
    }
    for (uVar3 = 0; bVar1 = bVar2 & 0xf | DAT_20002444 & 0xf0, uVar3 < 8; uVar3 = uVar3 + 1 & 0xff) {
      if (((int)(uint)local_30[uVar3] <= (int)local_1c) && ((int)local_1c <= (int)(uint)local_30[uVar3 + 1])) {
        bVar1 = bVar2 & 0xf | DAT_20002444 & 0x80 | (byte)((uVar3 & 7) << 4);
        break;
      }
    }
    DAT_20002444 = bVar1;
    DAT_200024ae = DAT_20002445 & 0xf;
    DAT_200024af = DAT_20002444 & 0xf;
    DAT_200024b0 = (undefined1)((DAT_20002445 & 0x7f) >> 4);
    DAT_200024b1 = (undefined1)((DAT_20002444 & 0x7f) >> 4);
    if (param_2 != 0) {
      DAT_200024b5 = (char)param_2;
    }
  }
  if ((param_1 == 2) || (param_1 == 3)) {
    local_30[8] = 0;
    local_30[9] = 0x1c2;
    local_1c = 0x4e202bc;
    local_18 = 0x10640;
    uVar3 = (uint)DAT_200024aa;
    uVar4 = DAT_200024ac;
    if (0x640 < DAT_200024ac) {
      uVar4 = 0x640;
    }
    DAT_20002444 = (DAT_20002444 & 0x7f) + 0x80;
    if (0xbe < uVar3) {
      uVar3 = 0xbe;
    }
    bVar2 = FUN_0800344e(uVar3 * 10 + -0xbc,0x72,10,local_30 + 0xe);
    DAT_20002446 = bVar2 & 0xf | DAT_20002446 & 0xf0;
    for (uVar3 = 0; uVar3 < 4; uVar3 = uVar3 + 1 & 0xff) {
      if ((local_30[uVar3 + 8] <= uVar4) && (uVar4 <= local_30[uVar3 + 9])) {
        DAT_20002446 = DAT_20002446 & 0xcf | (byte)((uVar3 & 3) << 4);
      }
    }
    DAT_200024b2 = DAT_20002446 & 0xf;
    DAT_200024b3 = (undefined1)((DAT_20002446 & 0x3f) >> 4);
    if (param_2 != 0) {
      DAT_200024b6 = (char)param_2;
    }
  }
  FUN_0800c324(1,&DAT_20002444,8);
  return 1;
}



/* ==== 080095e4 FUN_080095e4 ==== */

bool FUN_080095e4(void)

{
  return (DAT_20002484 & 0x7f) >> 4 == (uint)DAT_200024b1 &&
         ((DAT_20002485 & 0x7f) >> 4 == (uint)DAT_200024b0 && ((DAT_20002484 & 0xf) == DAT_200024af && (DAT_20002485 & 0xf) == DAT_200024ae));
}



/* ==== 08009638 FUN_08009638 ==== */

void FUN_08009638(undefined1 param_1,undefined2 param_2,undefined4 param_3,undefined4 param_4)

{
  DAT_200024a5 = (undefined1)param_3;
  DAT_200024a8 = (undefined2)param_4;
  DAT_200024a4 = param_1;
  DAT_200024a6 = param_2;
  FUN_08009304(1,6,param_3,param_4,param_4);
  DAT_200005ec = 1;
  return;
}



/* ==== 08009664 FUN_08009664 ==== */

bool FUN_08009664(void)

{
  return (DAT_20002486 & 0x3f) >> 4 == (uint)DAT_200024b3 && (DAT_20002486 & 0xf) == DAT_200024b2;
}



/* ==== 08009694 FUN_08009694 ==== */

void FUN_08009694(undefined2 param_1,undefined2 param_2)

{
  DAT_200024aa = param_1;
  DAT_200024ac = param_2;
  FUN_08009304(2,6);
  DAT_200005ec = 1;
  return;
}



/* ==== 080096b8 FUN_080096b8 ==== */

void FUN_080096b8(void)

{
  if (((((DAT_20002465 & 0x3f) != 0) || ((DAT_2000246d & 0x3f) != 0)) || ((DAT_20002475 & 0x3f) != 0)) || ((DAT_2000247d & 0x3f) != 0)) {
    DAT_20002425 = DAT_20002425 & 0xc0;
    DAT_2000242d = DAT_2000242d & 0xc0;
    DAT_20002435 = DAT_20002435 & 0xc0;
    DAT_2000243d = DAT_2000243d & 0xc0;
    FUN_0800c324(0,&DAT_20002424,0x20);
  }
  return;
}



/* ==== 08009728 FUN_08009728 ==== */

void FUN_08009728(uint param_1,uint param_2)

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



/* ==== 0800975c FUN_0800975c ==== */

void FUN_0800975c(void)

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
    uVar1 = FUN_0800343a((&DAT_200024c0)[uVar3] * 4 + (uint)(ushort)(&DAT_200023c4)[uVar3] * 10,5);
    (&DAT_200024c0)[uVar3] = uVar1;
  }
  DAT_2000065c = 0;
  DAT_20000660 = 50000;
  for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
    if (DAT_2000065c < (uint)(&DAT_200024c0)[uVar3]) {
      DAT_2000065c = (&DAT_200024c0)[uVar3];
      DAT_20000664 = (undefined1)uVar3;
    }
    if ((uint)(&DAT_200024c0)[uVar3] < DAT_20000660) {
      DAT_20000660 = (&DAT_200024c0)[uVar3];
    }
  }
  uVar3 = DAT_20000668 + 1;
  if (DAT_20000668 < 2) {
    iVar4 = 0;
    DAT_20000668 = uVar3;
    for (uVar2 = 0; uVar2 < 0x14; uVar2 = uVar2 + 1 & 0xff) {
      (&DAT_200024c0)[uVar2] = (uint)(ushort)(&DAT_200023c4)[uVar2];
      iVar4 = (&DAT_200024c0)[uVar2] + iVar4;
    }
    DAT_200005ce = FUN_0800344e(iVar4,0x14);
    DAT_2000066c = 0xffffffff;
    DAT_20000670 = -1;
    local_10 = 0xffffffff;
    DAT_200005d2 = DAT_20000664;
    DAT_200005d0 = DAT_200005ce;
  }
  else {
    DAT_20000668 = uVar3;
    FUN_0800343a(uVar3,0x19);
    if (extraout_r1 < 0x10) {
      DAT_2000066c = 0;
      DAT_20000670 = 0;
      DAT_20000674 = 0;
      if (((DAT_20000654 < DAT_2000065c - DAT_20000660) && (DAT_20000650 < DAT_2000065c)) &&
         ((int)((int)((uint)DAT_20001827 << 0x18) >> 0x10 | (uint)DAT_20001826) < 1)) {
        iVar4 = FUN_0800343a(DAT_200005d4 * 10,0x14);
        for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xffff) {
          if ((iVar4 + DAT_2000065c >> 1 < (uint)(&DAT_200024c0)[uVar3]) && (DAT_20000650 < (uint)(&DAT_200024c0)[uVar3])) {
            DAT_2000066c = DAT_2000066c | 1 << (uVar3 & 0xff);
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
      local_10 = CONCAT13((char)((DAT_2000066c & 0xf8000) >> 0xf),
                          CONCAT12((char)((DAT_2000066c & 0x7c00) >> 10),CONCAT11((char)((DAT_2000066c & 0x3e0) >> 5),(undefined1)DAT_2000066c))) &
                 0xffffff1f;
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
    FUN_0800a438();
    if (((((local_10 & 0xff) != (DAT_20002465 & 0x3f)) || (local_10._1_1_ != (DAT_2000246d & 0x3f))) || (local_10._2_1_ != (DAT_20002475 & 0x3f))) ||
       (local_10._3_1_ != (DAT_2000247d & 0x3f))) {
      DAT_20002425 = DAT_20002425 & 0xc0 | (byte)local_10 & 0x3f;
      DAT_2000242d = local_10._1_1_ & 0x3f | DAT_2000242d & 0xc0;
      DAT_20002435 = local_10._2_1_ & 0x3f | DAT_20002435 & 0xc0;
      DAT_2000243d = DAT_2000243d & 0xc0 | local_10._3_1_ & 0x3f;
      FUN_08009ecc(0);
      FUN_0800a438(0);
    }
  }
  return;
}



/* ==== 08009ecc FUN_08009ecc ==== */

void FUN_08009ecc(int param_1)

{
  FUN_0800c324(0,&DAT_20002424,0x20);
  FUN_0800c324(1,&DAT_20002444,0x20);
  if (param_1 != 0) {
    DAT_200024b4 = (undefined1)param_1;
  }
  return;
}



/* ==== 08009ef8 FUN_08009ef8 ==== */

void FUN_08009ef8(byte param_1)

{
  DAT_200005e9 = param_1 | 0x80;
  return;
}



/* ==== 08009f08 FUN_08009f08 ==== */

void FUN_08009f08(byte param_1)

{
  DAT_200005ea = param_1 | 0x80;
  return;
}



/* ==== 08009f18 FUN_08009f18 ==== */

void FUN_08009f18(byte param_1)

{
  DAT_200005eb = param_1 | 0x80;
  return;
}



/* ==== 08009f28 FUN_08009f28 ==== */

void FUN_08009f28(void)

{
  FUN_08003150(&DAT_20002424,&DAT_20000608,0x40);
  return;
}



/* ==== 08009f40 FUN_08009f40 ==== */

bool FUN_08009f40(void)

{
  return ((byte)DAT_200023a4 & 1) != 0;
}



/* ==== 08009f58 FUN_08009f58 ==== */

bool FUN_08009f58(void)

{
  return ((byte)DAT_200023a4 & 3) >> 1 != 0;
}



/* ==== 08009f70 FUN_08009f70 ==== */

bool FUN_08009f70(void)

{
  return ((byte)DAT_200023a4 & 0x7f) >> 6 != 0;
}



/* ==== 08009f88 FUN_08009f88 ==== */

bool FUN_08009f88(void)

{
  return ((byte)DAT_200023a4 & 7) >> 2 != 0;
}



/* ==== 08009fa0 FUN_08009fa0 ==== */

undefined4 FUN_08009fa0(void)

{
  undefined4 uVar1;
  
  if (((DAT_200024b7 == '\0') && (DAT_200024b8 == '\0')) && (DAT_200024b9 == '\0')) {
    DAT_200024ba = DAT_200024b9;
  }
  if (((DAT_200024bb < 10) || (DAT_200024bc < 10)) || (DAT_200024ba == '\x01')) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 08009fe0 FUN_08009fe0 ==== */

bool FUN_08009fe0(void)

{
  return ((byte)DAT_200023a4 & 0xf) >> 3 != 0;
}



/* ==== 08009ff8 FUN_08009ff8 ==== */

bool FUN_08009ff8(undefined1 param_1)

{
  DAT_200005e0 = param_1;
  return DAT_200005cc == '\b';
}



/* ==== 0800a018 FUN_0800a018 ==== */

bool FUN_0800a018(undefined1 param_1)

{
  DAT_200005e1 = param_1;
  return DAT_200005cc == '\x05';
}



/* ==== 0800a038 FUN_0800a038 ==== */

void FUN_0800a038(byte param_1)

{
  DAT_20002424 = DAT_20002424 & 0xfe | param_1 & 1;
  FUN_0800c324(0,&DAT_20002424,8);
  return;
}



/* ==== 0800a05c FUN_0800a05c ==== */

void FUN_0800a05c(void)

{
  FUN_0800e604();
  DAT_200024b7 = 0;
  DAT_200024b8 = 1;
  DAT_200024b9 = 0;
  DAT_200024ba = 0;
  return;
}



/* ==== 0800a078 FUN_0800a078 ==== */

void FUN_0800a078(void)

{
  return;
}



/* ==== 0800a07c FUN_0800a07c ==== */

void FUN_0800a07c(void)

{
  DAT_200005e7 = 1;
  return;
}



/* ==== 0800a088 FUN_0800a088 ==== */

void FUN_0800a088(void)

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
  
  uVar2 = DAT_20002328;
  uVar1 = DAT_20002324;
  local_20._2_2_ = (ushort)((uint)DAT_20002324 >> 0x10);
  uVar5 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
  local_20._0_2_ = (undefined2)uVar1;
  local_20 = CONCAT22(uVar5,(undefined2)local_20);
  local_1c._0_2_ = (ushort)uVar2;
  iVar7 = FUN_0800344e((short)((ushort)local_1c >> 8 | (ushort)local_1c << 8) * 0x239b,1000);
  uVar5 = FUN_0800344e(iVar7,10);
  uVar3 = DAT_20002330;
  uVar1 = DAT_2000232c;
  local_1c = CONCAT22((short)((uint)uVar2 >> 0x10),uVar5);
  DAT_200023a4 = local_20;
  DAT_200023a8 = local_1c;
  DAT_200005dc = -iVar7;
  DAT_200005d8 = -iVar7;
  local_20._2_2_ = (ushort)((uint)DAT_2000232c >> 0x10);
  uVar5 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
  uVar4 = DAT_20002338;
  uVar2 = DAT_20002334;
  local_20._0_2_ = (undefined2)uVar1;
  local_20 = CONCAT22(uVar5,(undefined2)local_20);
  DAT_200023b0 = uVar3;
  DAT_200023ac = local_20;
  local_20._2_2_ = (ushort)((uint)DAT_20002334 >> 0x10);
  uVar5 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
  uVar3 = DAT_20002340;
  uVar1 = DAT_2000233c;
  local_20._0_2_ = (undefined2)uVar2;
  local_20 = CONCAT22(uVar5,(undefined2)local_20);
  DAT_200023b8 = uVar4;
  DAT_200023b4 = local_20;
  local_20._2_2_ = (ushort)((uint)DAT_2000233c >> 0x10);
  uVar6 = FUN_0800343a(((int)(uint)local_20._2_2_ >> 8 | (local_20._2_2_ & 0x7f) << 8) * 0x5b9,1000);
  local_20._0_2_ = (undefined2)uVar1;
  local_20 = CONCAT22(uVar6,(undefined2)local_20);
  DAT_200023c0 = uVar3;
  DAT_200023bc = local_20;
  DAT_200005d4 = (DAT_200023a4 >> 0x10) + (DAT_200023ac >> 0x10) + (DAT_200023b4 >> 0x10) + (uint)uVar6;
  return;
}



/* ==== 0800a1d0 FUN_0800a1d0 ==== */

void FUN_0800a1d0(byte param_1)

{
  DAT_20002424 = DAT_20002424 & 0xfd | (param_1 & 1) << 1;
  FUN_0800c324(0,&DAT_20002424,8);
  return;
}



/* ==== 0800a1f8 FUN_0800a1f8 ==== */

void FUN_0800a1f8(undefined2 *param_1)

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



/* ==== 0800a25c FUN_0800a25c ==== */

undefined4 FUN_0800a25c(void)

{
  FUN_0800aae4();
  FUN_0800e62c();
  return 0;
}



/* ==== 0800a26c FUN_0800a26c ==== */

void FUN_0800a26c(void)

{
  FUN_08009f28();
  FUN_0800785c(1,4);
  FUN_0800785c(1,5);
  FUN_08007a2c(1,4);
  FUN_08007a2c(1,5);
  DAT_200024a5 = 0x14;
  DAT_200024a8 = 100;
  DAT_200024a4 = 0x3c;
  DAT_200024a6 = 100;
  DAT_200024aa = 100;
  DAT_200024ac = 10;
  DAT_200024bb = 0xfa;
  DAT_200024bc = 0xfa;
  FUN_080033c4(0,&DAT_20001876);
  FUN_080063d8();
  FUN_08005e50();
  DAT_200005cc = 0;
  return;
}



/* ==== 0800a2dc FUN_0800a2dc ==== */

void FUN_0800a2dc(byte param_1)

{
  DAT_20002424 = DAT_20002424 & 0xfc | param_1 & 1 | (param_1 & 1) << 1;
  FUN_0800c324(0,&DAT_20002424,8);
  return;
}



/* ==== 0800a314 FUN_0800a314 ==== */

void FUN_0800a314(void)

{
  undefined2 uVar1;
  undefined4 uVar2;
  uint uVar3;
  
  for (uVar3 = 0; uVar3 < 4; uVar3 = uVar3 + 1 & 0xff) {
    uVar2 = FUN_0800343a(((int)(uint)(ushort)(&DAT_20002384)[uVar3 * 4] >> 8 | ((ushort)(&DAT_20002384)[uVar3 * 4] & 0x7f) << 8) * 0xe3,1000);
    uVar1 = FUN_0800c664(uVar2);
    (&DAT_20002404)[uVar3 * 4] = uVar1;
    *(short *)(&DAT_200017cb + uVar3 * 2) = ((&DAT_20002404)[uVar3 * 4] + 0x111) * 10;
    uVar1 = (&DAT_20002404)[uVar3 * 4];
    (&DAT_2000178c)[uVar3 * 2] = (char)uVar1;
    (&DAT_2000178d)[uVar3 * 2] = (char)((ushort)uVar1 >> 8);
    uVar2 = FUN_0800343a(((int)(uint)(ushort)(&DAT_20002386)[uVar3 * 4] >> 8 | ((ushort)(&DAT_20002386)[uVar3 * 4] & 0x7f) << 8) * 0xe3,1000);
    uVar1 = FUN_0800c664(uVar2);
    (&DAT_20002406)[uVar3 * 4] = uVar1;
  }
  uVar1 = FUN_0800344e(DAT_200005d8,10);
  DAT_200017df = (undefined1)uVar1;
  DAT_200017e0 = (undefined1)((ushort)uVar1 >> 8);
  uVar1 = FUN_0800343a(DAT_200005d4,10);
  DAT_200017e1 = (char)uVar1;
  DAT_200017e2 = (char)((ushort)uVar1 >> 8);
  DAT_2000180f = (byte)((((byte)DAT_200023a4 & 3) >> 1) << 2) | ((byte)DAT_200023a4 & 1) << 1 | DAT_2000180f & 0xf9;
  return;
}



/* ==== 0800a438 FUN_0800a438 ==== */

void FUN_0800a438(void)

{
  FUN_0800a4dc(0);
  return;
}



/* ==== 0800a444 FUN_0800a444 ==== */

void FUN_0800a444(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = FUN_0800c244(3,&DAT_20002344,0x20);
    if (iVar1 != 0) {
      DAT_200024bb = 0xfa;
      DAT_200024bc = 0xfa;
    }
  }
  else if ((param_1 == 1) && (iVar1 = FUN_0800c244(4,&DAT_20002364,0x20), iVar1 != 0)) {
    DAT_200024bb = 0xfa;
    DAT_200024bc = 0xfa;
  }
  return;
}



/* ==== 0800a498 FUN_0800a498 ==== */

void FUN_0800a498(void)

{
  int iVar1;
  
  iVar1 = FUN_0800c244(2,&DAT_20002324,0x20);
  FUN_0800a088(0);
  FUN_08005e6c(DAT_200005dc,DAT_200005d4);
  if (iVar1 != 0) {
    DAT_200024bb = 0xfa;
    DAT_200024bc = 0xfa;
  }
  return;
}



/* ==== 0800a4dc FUN_0800a4dc ==== */

void FUN_0800a4dc(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    iVar1 = FUN_0800c244(6,&DAT_20002464,0x20);
    if (iVar1 != 0) {
      DAT_200024bb = 0xfa;
      DAT_200024bc = 0xfa;
    }
  }
  else {
    iVar1 = FUN_0800c244(7,&DAT_20002484,0x20);
    if (iVar1 != 0) {
      DAT_200024bb = 0xfa;
      DAT_200024bc = 0xfa;
    }
  }
  return;
}



/* ==== 0800a528 FUN_0800a528 ==== */

void FUN_0800a528(void)

{
  int iVar1;
  
  iVar1 = FUN_0800c244(5,&DAT_20002384,0x20);
  if (iVar1 != 0) {
    DAT_200024bb = 0xfa;
    DAT_200024bc = 0xfa;
  }
  return;
}



/* ==== 0800a550 FUN_0800a550 ==== */

void FUN_0800a550(void)

{
  DAT_200024b7 = 0;
  DAT_200024b8 = 1;
  DAT_200024b9 = 0;
  DAT_200024ba = 0;
  return;
}



/* ==== 0800a568 FUN_0800a568 ==== */

void FUN_0800a568(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  int extraout_r1;
  
                    /* WARNING: Switch is manually overridden */
  switch(DAT_200005cc) {
  case 0:
    FUN_08007a2c(1,4,param_3,DAT_200005cc,param_3,param_4);
    DAT_200005cc = 1;
    break;
  case 1:
    FUN_08007830(1,4);
    uVar2 = FUN_080033a2(&DAT_20001876);
    if (10 < uVar2) {
      DAT_200005cc = 2;
    }
    break;
  default:
    FUN_08007a2c(1,4,param_3,DAT_200005cc,param_3,param_4);
    DAT_200005e6 = '\x01';
    if (DAT_200005e8 == '\0') {
      DAT_200005e7 = '\x01';
    }
    else {
      FUN_0800a078();
    }
    DAT_200005ec = '\x01';
    DAT_200005cc = 4;
    break;
  case 4:
    FUN_0800a498();
    if (DAT_200005e5 != '\0') {
      FUN_0800a550();
      DAT_200005e5 = '\0';
    }
    if (DAT_200005e6 != '\0') {
      FUN_08009ecc(6);
      FUN_08009304(3,6);
      DAT_200005e6 = '\0';
      DAT_200005ec = '\x01';
      FUN_080042f4();
    }
    if (DAT_200005e7 != '\0') {
      FUN_0800a05c();
      DAT_200005e7 = '\0';
      FUN_080042f4();
    }
    if (DAT_200005eb == 0) {
      if (DAT_200005e9 == 0) {
        if (DAT_200005ea != 0) {
          FUN_0800a1d0(DAT_200005ea & 1);
          DAT_200005ea = 0;
          FUN_080042f4();
        }
      }
      else {
        FUN_0800a038(DAT_200005e9 & 1);
        DAT_200005e9 = 0;
        FUN_080042f4();
      }
    }
    else {
      FUN_0800a2dc(DAT_200005eb & 1);
      DAT_200005eb = 0;
      FUN_080042f4();
    }
    if (DAT_200005ec == '\0') {
      uVar3 = FUN_080033a2(&DAT_20001876);
      FUN_0800343a(uVar3,5);
      if (extraout_r1 == 0) {
        FUN_0800a444(0);
      }
      else if (extraout_r1 == 1) {
        FUN_0800a444(1);
      }
      else if (extraout_r1 == 2) {
        FUN_0800a528(0);
      }
      else {
        FUN_0800aa24(0);
        DAT_200005ed = '\x01';
        if (DAT_200024b4 == '\0') {
          FUN_0800975c();
        }
      }
    }
    else {
      FUN_0800a4dc(0);
      FUN_0800a4dc(1);
      DAT_200005ec = '\0';
      if (DAT_200024b4 != '\0') {
        DAT_200024b4 = DAT_200024b4 + -1;
        iVar4 = func_0x08009a98();
        if (iVar4 == 0) {
          if (DAT_200024b4 == '\0') {
            DAT_200024b7 = 1;
            DAT_200024ba = 1;
          }
          else {
            FUN_08009ecc(0);
            DAT_200005ec = '\x01';
          }
        }
        else {
          DAT_200024b7 = 0;
          DAT_200024b4 = '\0';
        }
      }
      if (DAT_200024b5 != '\0') {
        DAT_200024b5 = DAT_200024b5 + -1;
        iVar4 = FUN_080095e4();
        if (iVar4 == 0) {
          if (DAT_200024b5 == '\0') {
            DAT_200024b8 = 1;
            DAT_200024ba = 1;
          }
          else {
            FUN_08009304(1,0);
            DAT_200005ec = '\x01';
          }
        }
        else {
          DAT_200024b8 = 0;
          DAT_200024b5 = '\0';
        }
      }
      if (DAT_200024b6 != '\0') {
        DAT_200024b6 = DAT_200024b6 + -1;
        iVar4 = FUN_08009664();
        if (iVar4 == 0) {
          if (DAT_200024b6 == '\0') {
            DAT_200024b9 = 1;
            DAT_200024ba = 1;
          }
          else {
            FUN_08009304(2,0);
            DAT_200005ec = '\x01';
          }
        }
        else {
          DAT_200024b9 = 0;
          DAT_200024b6 = '\0';
        }
      }
    }
    if ('\0' < DAT_200005e1) {
      DAT_200005cc = 5;
    }
    if ('\0' < DAT_200005e0) {
      FUN_080092cc(10,500,0x14,1000,200,900);
      DAT_200005cc = 5;
    }
    break;
  case 5:
    FUN_0800a4dc(0);
    if (DAT_200005e1 < '\x01') {
      DAT_200005cc = 2;
    }
    else {
      DAT_200005e1 = DAT_200005e1 + -1;
      FUN_080096b8();
      DAT_200005e1 = '\0';
    }
    if ('\0' < DAT_200005e0) {
      FUN_080096b8();
      DAT_200005cc = 6;
    }
    break;
  case 6:
    FUN_0800a4dc(0);
    FUN_0800a4dc(1);
    if (DAT_200024b5 != '\0') {
      DAT_200024b5 = DAT_200024b5 + -1;
      iVar4 = FUN_080095e4();
      if (iVar4 == 0) {
        if (DAT_200024b5 == '\0') {
          DAT_200024b8 = 1;
          DAT_200024ba = 1;
        }
        else {
          FUN_08009304(1,0);
        }
      }
      else {
        DAT_200024b8 = 0;
        DAT_200024b5 = '\0';
      }
    }
    if (DAT_200024b5 == '\0') {
      DAT_200005cc = 7;
    }
    else if (DAT_200005e0 < '\x01') {
      DAT_200005cc = 2;
    }
    else {
      DAT_200005e0 = DAT_200005e0 + -1;
    }
    break;
  case 7:
    cVar1 = FUN_0800a25c();
    if (cVar1 == '\0') {
      DAT_200005cc = 8;
    }
    else if (DAT_200005e0 < '\x01') {
      DAT_200005cc = 2;
    }
    else {
      DAT_200005e0 = DAT_200005e0 + -1;
    }
    break;
  case 8:
    FUN_0800a498();
    FUN_08007830(1,4);
    if (DAT_200005e0 < '\x01') {
      DAT_200005cc = 2;
    }
    else {
      DAT_200005e0 = DAT_200005e0 + -1;
    }
    break;
  case 9:
  }
  if (DAT_200005ed != '\0') {
    FUN_0800a314();
    DAT_200005ed = '\0';
  }
  if (DAT_200024bb != '\0') {
    DAT_200024bb = DAT_200024bb + -1;
  }
  if (DAT_200024bc != '\0') {
    DAT_200024bc = DAT_200024bc + -1;
  }
  iVar4 = FUN_080033a2(&DAT_20001876);
  FUN_080033c4(iVar4 + 1,&DAT_20001876);
  return;
}



/* ==== 0800a9b4 FUN_0800a9b4 ==== */

undefined4 FUN_0800a9b4(void)

{
  DAT_200005e8 = (undefined1)(((byte)DAT_200023a4 & 0xf) >> 3);
  FUN_0800785c(1,4,0);
  FUN_0800785c(1,5,0);
  FUN_080063a4();
  FUN_080042e0();
  return 1;
}



/* ==== 0800a9ec FUN_0800a9ec ==== */

undefined4 FUN_0800a9ec(void)

{
  DAT_200005e8 = (undefined1)(((byte)DAT_200023a4 & 0xf) >> 3);
  FUN_0800785c(1,4,0);
  FUN_0800785c(1,5,0);
  FUN_080063a4();
  FUN_080042e0();
  return 1;
}



/* ==== 0800aa24 FUN_0800aa24 ==== */

void FUN_0800aa24(void)

{
  undefined2 uVar1;
  uint uVar2;
  
  for (uVar2 = 0; uVar2 < 0x18; uVar2 = uVar2 + 1 & 0xff) {
    uVar1 = FUN_0800343a(((int)(uint)*(ushort *)(&DAT_20002344 + (uint)(byte)(&DAT_08010558)[uVar2] * 2) >> 8 |
                         (*(ushort *)(&DAT_20002344 + (uint)(byte)(&DAT_08010558)[uVar2] * 2) & 0x7f) << 8) * 0xb7,1000);
    (&DAT_200023c4)[uVar2] = uVar1;
  }
  return;
}



/* ==== 0800aa70 FUN_0800aa70 ==== */

void FUN_0800aa70(void)

{
  FUN_0800785c(1,4);
  FUN_0800785c(1,5);
  FUN_08007a2c(1,4);
  FUN_08007a2c(1,5);
  DAT_200024a5 = 0x14;
  DAT_200024a8 = 100;
  DAT_200024a4 = 0x3c;
  DAT_200024a6 = 100;
  DAT_200024aa = 100;
  DAT_200024ac = 10;
  DAT_200024bb = 0xfa;
  DAT_200024bc = 0xfa;
  FUN_080033c4(0,&DAT_20001876);
  FUN_080063d8();
  FUN_08005e50();
  FUN_08009ff8(0);
  DAT_200005cc = 3;
  return;
}



/* ==== 0800aae4 FUN_0800aae4 ==== */

void FUN_0800aae4(void)

{
  DAT_20002467 = (DAT_20002467 & 0xcf) + 0x10;
  FUN_0800c324(0,&DAT_20002464,8);
  return;
}



/* ==== 0800ab04 FUN_0800ab04 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800ab04(void)

{
  undefined1 *puVar1;
  uint uVar2;
  
  if (_DAT_08020000 != -1) {
    puVar1 = &DAT_08020000;
    for (uVar2 = 0; uVar2 < 2; uVar2 = uVar2 + 1) {
      FUN_0800ffca(puVar1);
      puVar1 = puVar1 + 0x200;
    }
  }
  return;
}



/* ==== 0800ab34 FUN_0800ab34 ==== */

void FUN_0800ab34(undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4,undefined1 param_5,undefined1 param_6)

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



/* ==== 0800ab5c FUN_0800ab5c ==== */

void FUN_0800ab5c(void)

{
  if (DAT_200005ad != '\0') {
    DAT_200005ad = '\0';
    FUN_0800e0cc();
    FUN_08003f14(&DAT_2000059d);
  }
  FUN_08003ec0(&DAT_20001f88);
  FUN_0800dff8();
  return;
}



/* ==== 0800ab90 FUN_0800ab90 ==== */

void FUN_0800ab90(int param_1)

{
  uint uVar1;
  
  DAT_200020dc = 1;
  DAT_200020dd = 0;
  DAT_200020de = 100;
  DAT_200020df = 0;
  DAT_200020e0 = 200;
  DAT_200020e1 = 0;
  DAT_200020e2 = 0x2c;
  DAT_200020e3 = 1;
  DAT_200020e4 = 0xe8;
  DAT_200020e5 = 3;
  DAT_200020e6 = 0xf0;
  DAT_200020e7 = 0x3c;
  DAT_200020e8 = 10;
  DAT_200020e9 = 0;
  DAT_200020ea = 0x14;
  DAT_200020eb = 0;
  DAT_200020ec = 0x1e;
  DAT_200020ed = 0;
  DAT_200020ee = 200;
  DAT_200020ef = 0;
  FUN_080033c4(0x1e240,&DAT_200020f0);
  if (param_1 != 0) {
    for (uVar1 = 0; uVar1 < 0x14; uVar1 = uVar1 + 1 & 0xff) {
      (&DAT_200020c4)[uVar1] = s_KSC02AV0222D08____2000054c[uVar1];
    }
  }
  return;
}



/* ==== 0800ac2c FUN_0800ac2c ==== */

undefined4 FUN_0800ac2c(undefined2 *param_1,char *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  ushort uVar4;
  
  uVar4 = 0;
  if (*param_2 == '~') {
    uVar2 = FUN_0800c508(param_2 + 9);
    if ((~(((int)uVar2 >> 8 & 0xfU) + ((int)(uVar2 & 0xff) >> 4) + (uVar2 & 0xf)) + 1 & 0xf) == (int)uVar2 >> 0xc) {
      uVar2 = uVar2 & 0xfff;
      if (uVar2 + 0x12 < 0xfb) {
        for (uVar3 = 0; uVar3 < uVar2 + 0xc; uVar3 = uVar3 + 1 & 0xff) {
          uVar4 = (byte)param_2[uVar3 + 1] + uVar4;
        }
        uVar3 = FUN_0800c508(param_2 + uVar2 + 0xd);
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



/* ==== 0800ace4 FUN_0800ace4 ==== */

undefined4 FUN_0800ace4(void)

{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 in_r3;
  
  if (DAT_20000658 == '\x01') {
    DAT_20001847 = 0;
    DAT_20001848 = 0;
    uVar2 = FUN_080033a2(&DAT_20001849);
    if (uVar2 < 0x54602) {
      iVar3 = FUN_080033a2(&DAT_20001849);
      FUN_080033c4(iVar3 + 1,&DAT_20001849);
    }
  }
  iVar3 = 1;
  if ((DAT_20001811 & 0x20) != 0) {
    iVar3 = 5;
  }
  uVar2 = (int)((uint)DAT_20001842 << 0x18) >> 0x10 | (uint)DAT_20001841;
  iVar4 = ((uint)CONCAT11(DAT_20002075,DAT_20002074) + iVar3) * 0xf0 + 100;
  if (iVar4 < (int)uVar2) {
    DAT_2000183e = '\x01';
  }
  if (((((int)(((uint)CONCAT11(DAT_20002075,DAT_20002074) + iVar3) * 0xf0 + 100) <
         (int)((int)((uint)DAT_20001844 << 0x18) >> 0x10 | (uint)DAT_20001843)) &&
       (DAT_2000183e = '\x01', (int)((int)((uint)DAT_20001827 << 0x18) >> 0x10 | (uint)DAT_20001826) < 1)) && (-0x5dc < DAT_200005d8)) &&
     (DAT_200005d8 < 0x5dc)) {
    if (CONCAT11(DAT_20001846,DAT_20001845) < 0xf0) {
      DAT_20001845 = 0xf0;
      DAT_20001846 = 0;
    }
  }
  else if (((((int)((int)((uint)DAT_20001840 << 0x18) >> 0x10 | (uint)DAT_2000183f) < 1) && ((int)uVar2 <= iVar4)) ||
           ((0 < (int)((int)((uint)DAT_20001827 << 0x18) >> 0x10 | (uint)DAT_20001826) ||
            ((uVar2 = FUN_08007844(2,5,DAT_20001827,DAT_20002074,in_r3), (uVar2 & 0x20) != 0 || (DAT_200005d8 < -499)))))) || (499 < DAT_200005d8)) {
    uVar2 = FUN_08007844(0,3);
    if ((((((~(uVar2 >> 3) & 1) == 0) && (uVar2 = FUN_08007844(2,10), (~(uVar2 >> 10) & 1) == 0)) && (DAT_2000187a < 0x65)) &&
        ((uVar2 = FUN_08007844(2,5), (uVar2 & 0x20) == 0 && (-0x1f5 < DAT_200005d8)))) &&
       (((DAT_200005d8 < 0x1f5 &&
         ((CONCAT11(DAT_20001853,DAT_20001852) == 0 && ((int)((int)((uint)DAT_20001827 << 0x18) >> 0x10 | (uint)DAT_20001826) < 1)))) &&
        ((DAT_20000658 == '\0' || (uVar2 = FUN_080033a2(&DAT_20001849), 0x545ff < uVar2)))))) {
      if ((0 < (int)((int)((uint)DAT_2000184e << 0x18) >> 0x10 | (uint)DAT_2000184d)) &&
         ((int)((int)((uint)DAT_2000184e << 0x18) >> 0x10 | (uint)DAT_2000184d) < 5)) {
        if (3 < (int)((int)((uint)DAT_20001850 << 0x18) >> 0x10 | (uint)DAT_2000184f)) {
          DAT_2000183e = '\x01';
        }
        if (CONCAT11(DAT_20001846,DAT_20001845) < 0xf0) {
          DAT_20001845 = 0xf0;
          DAT_20001846 = 0;
        }
      }
    }
    else {
      if (0 < (int)((int)((uint)DAT_20001827 << 0x18) >> 0x10 | (uint)DAT_20001826)) {
        FUN_080033c4(0,&DAT_20001849);
      }
      DAT_2000184d = 0;
      DAT_2000184e = 0;
      DAT_2000184f = 0;
      DAT_20001850 = 0;
      DAT_20001845 = 0;
      DAT_20001846 = 0;
      DAT_2000185a = 1;
    }
  }
  else if (CONCAT11(DAT_20001846,DAT_20001845) < 0xf0) {
    DAT_20001845 = 0xf0;
    DAT_20001846 = 0;
  }
  if (CONCAT11(DAT_20001846,DAT_20001845) < 0xf2) {
    if (CONCAT11(DAT_20001846,DAT_20001845) == 0xf1) {
      FUN_0800ba10(0x31);
    }
    uVar2 = CONCAT11(DAT_20001846,DAT_20001845) + 1 & 0xffff;
    DAT_20001845 = (undefined1)uVar2;
    DAT_20001846 = (undefined1)(uVar2 >> 8);
  }
  else {
    if (DAT_2000183e != '\0') {
      if ((DAT_2000182c == '\0') && (DAT_2000182d == '\0')) {
        DAT_2000187c = 0xc;
        DAT_2000187d = 0;
        iVar3 = FUN_08009ff8(0x14);
        sVar1 = CONCAT11(DAT_2000184e,DAT_2000184d);
        if (iVar3 == 0) {
          uVar5 = 0;
        }
        else {
          uVar5 = 5;
          sVar1 = CONCAT11(DAT_2000184e,DAT_2000184d);
        }
      }
      else {
        FUN_08009f18(0);
        DAT_20001845 = 0xf0;
        DAT_20001846 = 0;
        uVar5 = 0;
        sVar1 = CONCAT11(DAT_2000184e,DAT_2000184d);
      }
      goto LAB_0800afa4;
    }
    if (DAT_2000182d != '\0') {
      FUN_08009ef8(0);
      DAT_20001845 = 0xf0;
      DAT_20001846 = 0;
      uVar5 = 0;
      sVar1 = CONCAT11(DAT_2000184e,DAT_2000184d);
      goto LAB_0800afa4;
    }
    iVar3 = FUN_0800a018(0x14);
    if (iVar3 != 0) {
      uVar5 = 4;
      sVar1 = CONCAT11(DAT_2000184e,DAT_2000184d);
      goto LAB_0800afa4;
    }
  }
  sVar1 = CONCAT11(DAT_2000184e,DAT_2000184d);
  if ((int)((int)((uint)DAT_2000184e << 0x18) >> 0x10 | (uint)DAT_2000184d) < 0x65) {
    if (0 < (int)((int)((uint)DAT_2000184e << 0x18) >> 0x10 | (uint)DAT_2000184d)) {
      sVar1 = ((ushort)(((uint)DAT_2000184e << 0x18) >> 0x10) | (ushort)DAT_2000184d) - 1;
    }
  }
  else {
    sVar1 = 100;
  }
  uVar5 = 0;
LAB_0800afa4:
  DAT_2000184e = (byte)((ushort)sVar1 >> 8);
  DAT_2000184d = (byte)sVar1;
  return uVar5;
}



/* ==== 0800b060 FUN_0800b060 ==== */

undefined4 FUN_0800b060(void)

{
  undefined4 uVar1;
  
  if ((DAT_2000180d & 0xf5) == 0) {
    if (DAT_2000180e == '\0') {
      if ((DAT_20001811 & 0x33) == 0) {
        if ((DAT_2000181b & 0x30) == 0) {
          if ((DAT_2000181c & 0x7f) == 0) {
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



/* ==== 0800b0bc FUN_0800b0bc ==== */

undefined4 FUN_0800b0bc(void)

{
  undefined4 uVar1;
  
  if ((DAT_2000180d & 0xf5) == 0) {
    if (DAT_2000180e == '\0') {
      if ((DAT_20001811 & 0x33) == 0) {
        if ((DAT_2000181b & 0x35) == 0) {
          if ((DAT_2000181c & 0x7f) == 0) {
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



/* ==== 0800b118 FUN_0800b118 ==== */

/* WARNING: Removing unreachable block (ram,0x0800b148) */
/* WARNING: Removing unreachable block (ram,0x0800b150) */
/* WARNING: Removing unreachable block (ram,0x0800b140) */

undefined4 FUN_0800b118(void)

{
  undefined4 uVar1;
  
  if ((DAT_2000180d & 0xe0) == 0) {
    if ((DAT_2000180e & 10) == 0) {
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



/* ==== 0800b15c FUN_0800b15c ==== */

undefined4 FUN_0800b15c(void)

{
  undefined4 uVar1;
  
  if ((DAT_2000180d & 0xea) == 0) {
    if ((DAT_2000180e & 0x7b) == 0) {
      if ((DAT_20001811 & 0x73) == 0) {
        if ((DAT_2000181b & 0x2a) == 0) {
          if ((DAT_2000181c & 0x7f) == 0) {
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



/* ==== 0800b1bc FUN_0800b1bc ==== */

void FUN_0800b1bc(void)

{
  DAT_200020a0 = 0x1e;
  DAT_200020a1 = 0;
  DAT_200020a2 = 0x18;
  DAT_200020a3 = 4;
  DAT_200020a4 = 0x16;
  DAT_200020a5 = 0;
  DAT_200020a6 = 0;
  DAT_200020a7 = 0;
  DAT_200020a8 = 0x18;
  DAT_200020a9 = 5;
  DAT_200020aa = 1;
  DAT_200020ab = 1;
  DAT_200020ac = 1;
  DAT_200020ad = 1;
  DAT_200020ae = 0;
  DAT_200020af = 0;
  DAT_200020b0 = 0;
  DAT_200020b1 = 0;
  DAT_200020b2 = 1;
  DAT_200020da = 1;
  DAT_200020db = 0;
  return;
}



/* ==== 0800b20c FUN_0800b20c ==== */

void FUN_0800b20c(void)

{
  int iVar1;
  uint uVar2;
  
  DAT_2000182c = FUN_08009f58();
  DAT_2000182d = FUN_08009f40();
  if (DAT_2000182c == '\0') {
    if ((DAT_20001838 < 0xb) || (DAT_20001839 != 0)) {
      iVar1 = FUN_0800b15c();
      if ((iVar1 == 1) && (DAT_20001839 == 0)) {
        if (DAT_20001834 == '\0') {
          FUN_08009f08(1);
          DAT_20001834 = '\x06';
        }
        else {
          DAT_20001834 = DAT_20001834 + -1;
        }
      }
      else {
        DAT_20001834 = '\x06';
        if (((DAT_20001839 == 0) && (DAT_2000183c < 10)) && (0xef < DAT_2000183d)) {
          if ((DAT_2000183b == '\x01') && (DAT_2000182b == '\0')) {
            FUN_0800f2f0();
            FUN_0800a07c();
            DAT_2000183c = DAT_2000183c + 1;
          }
          DAT_2000183b = DAT_2000182b;
        }
        if ((DAT_2000182b != '\0') && (DAT_2000183b = '\x01', 200 < DAT_2000183d)) {
          DAT_2000183d = 200;
        }
        if (DAT_2000183d < 0xf1) {
          DAT_2000183d = DAT_2000183d + 1;
        }
      }
    }
    else if (DAT_20001834 == '\0') {
      FUN_08009f08(1);
      DAT_20001834 = '\x06';
    }
    else {
      DAT_20001834 = DAT_20001834 + -1;
    }
    DAT_20001835 = '\x06';
    if (CONCAT11(DAT_2000187d,DAT_2000187c) != 0) {
      if ((DAT_2000180d & 0x7f) >> 6 != 0) {
        DAT_2000187c = 0xc;
        DAT_2000187d = 0;
      }
      if (CONCAT11(DAT_2000187d,DAT_2000187c) < 0xc) {
        uVar2 = CONCAT11(DAT_2000187d,DAT_2000187c) + 2 & 0xffff;
        DAT_2000187c = (undefined1)uVar2;
        DAT_2000187d = (undefined1)(uVar2 >> 8);
      }
    }
  }
  else {
    if ((((int)((int)((uint)DAT_20001827 << 0x18) >> 0x10 | (uint)DAT_20001826) < 1) && (10 < DAT_20001839)) && (DAT_20001838 == 0)) {
      if (DAT_20001835 == '\0') {
        FUN_08009f08(0);
        DAT_20001835 = '\x06';
      }
      else {
        DAT_20001835 = DAT_20001835 + -1;
      }
    }
    else if ((((int)((int)((uint)DAT_20001827 << 0x18) >> 0x10 | (uint)DAT_20001826) < 1) && (iVar1 = FUN_0800b118(), iVar1 == 0)) &&
            (DAT_20001838 == 0)) {
      if (DAT_20001835 == '\0') {
        FUN_08009f08(0);
        DAT_20001835 = '\x06';
      }
      else {
        DAT_20001835 = DAT_20001835 + -1;
      }
    }
    else {
      DAT_20001835 = '\x06';
    }
    if ((CONCAT11(DAT_2000187d,DAT_2000187c) != 0) && ((DAT_2000180d & 0x7f) >> 6 == 0)) {
      if (CONCAT11(DAT_2000187d,DAT_2000187c) == 1) {
        FUN_080092cc(DAT_20002008,(uint)DAT_2000200a * 0x19,0x28,5000,CONCAT11(DAT_200020ef,DAT_200020ee),(uint)DAT_20002006 * 0x19);
      }
      uVar2 = CONCAT11(DAT_2000187d,DAT_2000187c) - 1 & 0xffff;
      DAT_2000187c = (undefined1)uVar2;
      DAT_2000187d = (undefined1)(uVar2 >> 8);
    }
    DAT_20001834 = '\x18';
    DAT_2000183d = 0;
  }
  if (DAT_2000182d != '\0') {
    if ((DAT_20001837 < 0xb) || (DAT_20001836 != 0)) {
      iVar1 = FUN_0800b060();
      if ((iVar1 == 0) && (DAT_20001836 == 0)) {
        if (DAT_20001831 == '\0') {
          FUN_08009ef8(0);
          FUN_0800ba10(10);
          DAT_20001831 = '\x06';
        }
        else {
          DAT_20001831 = DAT_20001831 + -1;
        }
      }
      else {
        DAT_20001831 = '\x12';
        DAT_2000180f = (DAT_2000180f & 0xdf) + 0x20;
      }
    }
    else if (DAT_20001831 == '\0') {
      FUN_08009ef8(0);
      FUN_0800ba10(10);
      DAT_20001831 = '\x06';
    }
    else {
      DAT_20001831 = DAT_20001831 + -1;
    }
    DAT_20001830 = '\0';
    DAT_2000182e = 1;
    goto LAB_0800b6a0;
  }
  if ((DAT_2000182e == '\0') && (DAT_20001828 != 0)) {
    FUN_0800f2f0();
    FUN_0800a07c();
    DAT_20001838 = 1;
    DAT_20001839 = 1;
    DAT_20001836 = 1;
    DAT_20001837 = 1;
    DAT_20001830 = '\x06';
    DAT_2000183c = 0;
    DAT_20001841 = 0;
    DAT_20001842 = 0;
  }
  if ((DAT_2000182e == '\x01') && (DAT_20001828 == 0)) {
    DAT_2000181b = DAT_2000181b & 0xef;
  }
  DAT_2000182e = DAT_20001828;
  if ((DAT_20001836 < 0xb) || (DAT_20001837 != 0)) {
    iVar1 = FUN_0800b0bc();
    if (iVar1 != 0) {
      if ('\0' < DAT_2000183a) {
        FUN_08009ef8(1);
        DAT_2000183a = '\0';
        FUN_0800ba10(4);
        DAT_2000185a = 1;
        goto LAB_0800b66a;
      }
    }
    iVar1 = FUN_0800b0bc();
    if ((iVar1 != 0) && (DAT_20001830 == '\x05')) {
      FUN_08009ef8(1);
      FUN_0800ba10(4);
      DAT_2000185a = 1;
    }
  }
  else {
    FUN_08009ef8(1);
    DAT_2000185a = 1;
  }
LAB_0800b66a:
  DAT_2000180f = (DAT_20001828 & 1) << 5 | DAT_2000180f & 0xdf;
  DAT_20001831 = '\x18';
  if (DAT_20001830 != '\0') {
    DAT_20001830 = DAT_20001830 + -1;
  }
LAB_0800b6a0:
  if (DAT_20001839 != 0) {
    DAT_20001839 = DAT_20001839 - 1;
  }
  if (DAT_20001838 != 0) {
    DAT_20001838 = DAT_20001838 - 1;
  }
  if (DAT_20001837 != 0) {
    DAT_20001837 = DAT_20001837 - 1;
  }
  if (DAT_20001836 != 0) {
    DAT_20001836 = DAT_20001836 - 1;
  }
  return;
}



/* ==== 0800b6f8 FUN_0800b6f8 ==== */

void FUN_0800b6f8(void)

{
  undefined4 local_10;
  
  local_10 = 0;
  if ((((DAT_08500bf1 != '\0') || (DAT_08500bf2 != '\0')) || (DAT_08500bf3 != '\0')) || (DAT_08500bf4 != '\0')) {
    FUN_080100aa(&DAT_08500bf1,4,&local_10);
  }
  return;
}



/* ==== 0800b72c FUN_0800b72c ==== */

void FUN_0800b72c(void)

{
  undefined4 local_8;
  
  local_8 = 0xaaaaaaaa;
  FUN_080100aa(&DAT_08500bf1,4,&local_8);
  DAT_20002a1d = 1;
  return;
}



/* ==== 0800b754 FUN_0800b754 ==== */

void FUN_0800b754(void)

{
  DAT_20001ff8 = 0;
  DAT_20001ffa = 0xe2;
  DAT_20001ffb = 9;
  DAT_20001ffc = 0x7e;
  DAT_20001ffd = 9;
  DAT_20001ffe = 0xb0;
  DAT_20001fff = 9;
  DAT_20002000 = 0x34;
  DAT_20002001 = 0xd;
  DAT_20002002 = 0x66;
  DAT_20002003 = 0xd;
  DAT_20002004 = 2;
  DAT_20002005 = 0xd;
  DAT_20002006 = 0x14;
  DAT_20002008 = 100;
  DAT_20002009 = 0;
  DAT_2000200a = 3;
  DAT_2000200c = 1;
  DAT_2000200e = 0x66;
  DAT_2000200f = 0xd;
  DAT_20002010 = 0x98;
  DAT_20002011 = 0xd;
  DAT_20002012 = 0x34;
  DAT_20002013 = 0xd;
  DAT_20002014 = 1;
  DAT_20002016 = 200;
  DAT_20002017 = 10;
  DAT_20002018 = 0xa0;
  DAT_20002019 = 10;
  DAT_2000201a = 0xaa;
  DAT_2000201b = 10;
  DAT_2000201c = 0x46;
  DAT_2000201d = 10;
  DAT_2000201e = 0xe2;
  DAT_2000201f = 9;
  DAT_20002020 = 0x46;
  DAT_20002021 = 10;
  DAT_20002022 = 1;
  DAT_20002024 = 2;
  DAT_20002025 = 0xd;
  DAT_20002026 = 0x34;
  DAT_20002027 = 0xd;
  DAT_20002028 = 0x9e;
  DAT_20002029 = 0xc;
  DAT_2000202a = 2;
  DAT_2000202b = 0xd;
  DAT_2000202c = 0x34;
  DAT_2000202d = 0xd;
  DAT_2000202e = 0x9e;
  DAT_2000202f = 0xc;
  DAT_20002030 = 1;
  DAT_20002032 = 0x23;
  DAT_20002033 = 0;
  DAT_20002034 = 0x28;
  DAT_20002035 = 0;
  DAT_20002036 = 0x14;
  DAT_20002038 = 1;
  DAT_2000203a = 9;
  DAT_2000203b = 0;
  DAT_2000203c = 10;
  DAT_2000203d = 0;
  DAT_2000203e = 0x1e;
  DAT_20002040 = 1;
  DAT_20002042 = 0xe0;
  DAT_20002043 = 0x15;
  DAT_20002044 = 0x88;
  DAT_20002045 = 0x13;
  DAT_20002046 = 0x23;
  DAT_20002047 = 0x16;
  DAT_20002048 = 0x50;
  DAT_2000204a = 1;
  DAT_2000204c = 0x20;
  DAT_2000204d = 0x21;
  DAT_2000204e = 0x34;
  DAT_2000204f = 0x21;
  DAT_20002050 = 0x40;
  DAT_20002051 = 0x1f;
  DAT_20002052 = 10;
  DAT_20002054 = 1;
  DAT_20002056 = 0xf0;
  DAT_20002057 = 10;
  DAT_20002058 = 0xc4;
  DAT_20002059 = 9;
  DAT_2000205a = 0xb8;
  DAT_2000205b = 0xb;
  DAT_2000205c = 0x50;
  DAT_2000205e = 1;
  DAT_20002060 = 0xb8;
  DAT_20002061 = 0x10;
  DAT_20002062 = 0xcc;
  DAT_20002063 = 0x10;
  DAT_20002064 = 0x68;
  DAT_20002065 = 0x10;
  DAT_20002066 = 0x50;
  DAT_20002068 = 0x10;
  DAT_20002069 = 0xe;
  DAT_2000206a = 0x1e;
  DAT_2000206b = 0;
  DAT_2000206c = 0xf0;
  DAT_2000206d = 0x20;
  DAT_2000206e = 100;
  DAT_2000206f = 0;
  DAT_20002070 = 10;
  DAT_20002072 = 0xc4;
  DAT_20002073 = 9;
  DAT_20002074 = 1;
  DAT_20002075 = 0;
  return;
}



/* ==== 0800b98c FUN_0800b98c ==== */

void FUN_0800b98c(void)

{
  int iVar1;
  int iVar2;
  
  DAT_20000586 = DAT_2000057e;
  iVar2 = ((uint)DAT_2000057f << 0xc | (uint)DAT_20000580 << 4 | (int)(uint)DAT_20000581 >> 4) * 1000;
  iVar1 = iVar2 >> 0x14;
  DAT_20000588 = (short)iVar1;
  DAT_2000058a = (short)((int)(((DAT_20000581 & 0xf) << 0x10 | (uint)DAT_20000582 << 8 | (uint)DAT_20000583) * 2000) >> 0x14) + -500;
  DAT_20001821 = (char)DAT_2000058a;
  DAT_20001822 = (char)((ushort)DAT_2000058a >> 8);
  DAT_20001823 = (char)iVar1;
  DAT_20001824 = (char)(iVar2 >> 0x1c);
  return;
}



/* ==== 0800ba0c FUN_0800ba0c ==== */

undefined4 FUN_0800ba0c(void)

{
  return 0;
}



/* ==== 0800ba10 FUN_0800ba10 ==== */

void FUN_0800ba10(undefined1 param_1)

{
  DAT_20001f0f = param_1;
  return;
}



/* ==== 0800ba1c FUN_0800ba1c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800ba1c(int param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined4 uVar3;
  uint uVar4;
  
  if (param_1 < 0xfe) {
    FUN_080033c4(0x1451090,&DAT_20001e4c);
    DAT_20001e54 = (char)param_1;
    uVar3 = FUN_08007a60();
    FUN_080033c4(uVar3,&DAT_20001e50);
    DAT_20001e55 = FUN_080033a2(&DAT_20002204);
    uVar1 = FUN_0800344e(DAT_200005ce,10);
    DAT_20001e56 = (undefined1)uVar1;
    DAT_20001e57 = (undefined1)((ushort)uVar1 >> 8);
    uVar1 = FUN_0800344e(DAT_200005d0,10);
    DAT_20001e58 = (undefined1)uVar1;
    DAT_20001e59 = (undefined1)((ushort)uVar1 >> 8);
    DAT_20001e5a = DAT_20001865;
    uVar2 = FUN_0800343a(DAT_20000520 + -0x1441c,10);
    if (0xff < uVar2) {
      uVar2 = 0xff;
    }
    DAT_20001e5b = (undefined1)uVar2;
    DAT_20001e5e = FUN_0800e640(_DAT_2000181d);
    DAT_20001e5f = FUN_0800e640(_DAT_2000181f);
    DAT_20001e60 = FUN_0800e640(_DAT_200017d7);
    DAT_20001e61 = FUN_0800e640(_DAT_200017d9);
    uVar1 = FUN_0800344e(DAT_200005d8,10);
    DAT_20001e62 = (undefined1)uVar1;
    DAT_20001e63 = (undefined1)((ushort)uVar1 >> 8);
    uVar1 = FUN_0800343a(DAT_200005d4,10);
    DAT_20001e64 = (undefined1)uVar1;
    DAT_20001e65 = (undefined1)((ushort)uVar1 >> 8);
    DAT_20001e66 = (undefined1)_DAT_200017e3;
    DAT_20001e67 = (undefined1)((ushort)_DAT_200017e3 >> 8);
    DAT_20001e68 = (undefined1)_DAT_200017e6;
    DAT_20001e69 = (undefined1)((ushort)_DAT_200017e6 >> 8);
    DAT_20001e6a = (undefined1)(undefined2)DAT_200002f0;
    DAT_20001e6b = (undefined1)((ushort)(undefined2)DAT_200002f0 >> 8);
    FUN_080032e0(&DAT_20001e6c,&DAT_2000180d,5);
    DAT_20001e71 = DAT_2000181b;
    DAT_20001e72 = DAT_2000181c;
    _DAT_200017e8 = FUN_080033a2(&DAT_20002208);
    DAT_20001e73 = (undefined1)_DAT_200017e8;
    DAT_20001e74 = (undefined1)((ushort)_DAT_200017e8 >> 8);
    DAT_20001e75 = 4;
    DAT_20001e76 = 3;
    DAT_20001e77 = DAT_20001825;
    DAT_20001e78 = FUN_0800344e(_DAT_20001823,10);
    if ((param_1 == 0xef) || (param_1 == 0xf0)) {
      DAT_20001e7a = (char)param_1;
    }
    else if (param_1 == 0x30) {
      DAT_20001e7a = 0x30;
      DAT_20001e7b = DAT_20001851;
    }
    else if (param_1 == 0x31) {
      uVar3 = FUN_080033a2(&DAT_20001e50);
      FUN_080033c4(uVar3,&DAT_20001861);
      DAT_20001e7a = 0x31;
      DAT_20001e7b = DAT_2000183e;
      DAT_20001e7c = DAT_20001866;
      DAT_20001e7d = DAT_2000185b;
      DAT_20001e7e = DAT_2000185c;
      if (DAT_2000183e == '\x01') {
        DAT_20001869 = DAT_20001869 + '\x01';
      }
      else {
        DAT_20001869 = '\0';
      }
    }
    else if (param_1 == 1) {
      DAT_20001e7a = 1;
      DAT_20001e7b = DAT_20001859;
    }
    else {
      DAT_20001e7a = 0;
      for (uVar4 = 0; uVar4 < 0xd; uVar4 = uVar4 + 1 & 0xff) {
        (&DAT_20001e7b)[uVar4] = 0;
      }
    }
    DAT_20001e7f = DAT_20000658;
  }
  return;
}



/* ==== 0800bcec FUN_0800bcec ==== */

undefined4 FUN_0800bcec(int param_1)

{
  short extraout_r1;
  uint uVar1;
  
  if (param_1 < 500) {
    FUN_0800344e(((uint)DAT_20000678 - param_1) + 999,500);
    FUN_0800c484(extraout_r1 * 0x40 + 0x40,&DAT_20001f48,0x40);
    for (uVar1 = 0; uVar1 < 0x40; uVar1 = uVar1 + 1 & 0xff) {
      if ((&DAT_20001f48)[uVar1] != '\0') {
        return 1;
      }
    }
  }
  else {
    FUN_0800339a(&DAT_20001f48,0x40);
  }
  return 0;
}



/* ==== 0800bd4c FUN_0800bd4c ==== */

void FUN_0800bd4c(void)

{
  uint uVar1;
  
  DAT_20001edb = 0xff;
  for (uVar1 = 0; uVar1 < 8; uVar1 = uVar1 + 1 & 0xff) {
    (&DAT_20001c14)[uVar1 * 0x40] = 0xff;
  }
  return;
}



/* ==== 0800bd74 FUN_0800bd74 ==== */

void FUN_0800bd74(void)

{
  DAT_2000056a = 0xa5;
  return;
}



/* ==== 0800bd80 FUN_0800bd80 ==== */

void FUN_0800bd80(void)

{
  int iVar1;
  short extraout_r1;
  undefined2 extraout_r1_00;
  
  FUN_0800344e(DAT_20000678,500);
  DAT_20000578 = DAT_20000578 + 1;
  if (DAT_20001e8d == '\0') {
    if (DAT_20001f0f == '\0') {
      if (DAT_2000056a == -0x5b) {
        DAT_2000056a = '\0';
        DAT_20001e8e = -0x5b;
        DAT_20001e8d = '\x01';
      }
    }
    else {
      DAT_20001e8e = '0';
      FUN_0800ba1c(DAT_20001f0f);
      FUN_080032e0(&DAT_20001e9b,&DAT_20001e4c,0x40);
      DAT_20001e8d = '\x01';
      DAT_20001f0f = '\0';
    }
  }
  else if (DAT_20001e8e == '0') {
    iVar1 = FUN_0800c4d4(extraout_r1 * 0x40 + 0x40,&DAT_20001e9b,0x40);
    if (iVar1 == 0) {
      DAT_20001e8e = '\0';
      DAT_20001e8d = '\0';
    }
    else {
      FUN_0800344e(extraout_r1 + 1,500);
      DAT_20001e8e = '1';
      DAT_20000678 = extraout_r1_00;
    }
  }
  else if (DAT_20001e8e == '1') {
    FUN_0800c4d4(0,&DAT_20000678,2);
    DAT_20001e8e = '\0';
    DAT_20001e8d = '\0';
  }
  else if (DAT_20001e8e == -0x5b) {
    if (DAT_2000056c < 0x200) {
      FUN_0800339a(&DAT_20001e9b,0x40);
      FUN_0800c4d4((DAT_2000056c & 0x3ff) << 6,&DAT_20001e9b,0x40);
      DAT_2000056c = DAT_2000056c + 1;
    }
    else {
      DAT_2000056c = 0;
      DAT_20001e8e = '\0';
      DAT_20001e8d = '\0';
      DAT_20000678 = 0;
    }
  }
  return;
}



/* ==== 0800beb4 FUN_0800beb4 ==== */

int FUN_0800beb4(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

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
      iVar1 = FUN_080077f4(uVar3);
      if (iVar1 == 0) {
        iVar2 = iVar2 + 0x1e13380;
      }
      else {
        iVar2 = iVar2 + 0x1e28500;
      }
    }
    for (uVar3 = 0; uVar3 < (param_2 - 1U & 0xff); uVar3 = uVar3 + 1 & 0xffff) {
      iVar2 = (uint)(byte)(&DAT_080101e4)[uVar3] * 0x15180 + iVar2;
      iVar1 = FUN_080077f4(param_1);
      if ((iVar1 != 0) && (uVar3 == 1)) {
        iVar2 = iVar2 + 0x15180;
      }
    }
    param_6 = param_5 * 0x3c + param_4 * 0xe10 + (param_3 + -1) * 0x15180 + iVar2 + param_6;
  }
  return param_6;
}



/* ==== 0800bf58 FUN_0800bf58 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800bf58(undefined1 *param_1)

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
  
  uVar5 = FUN_080033a2(&DAT_20001f4c);
  FUN_0800e1f4(&local_2c,uVar5);
  local_18 = local_28;
  uVar2 = local_18;
  local_1c = local_2c;
  uVar1 = local_1c;
  local_18._3_1_ = (undefined1)((uint)local_28 >> 0x18);
  DAT_20001b98 = local_18._3_1_;
  local_18._2_1_ = (undefined1)((uint)local_28 >> 0x10);
  DAT_20001b99 = local_18._2_1_;
  local_18._1_1_ = (undefined1)((uint)local_28 >> 8);
  DAT_20001b9a = local_18._1_1_;
  local_1c._3_1_ = (undefined1)((uint)local_2c >> 0x18);
  DAT_20001b9b = local_1c._3_1_;
  local_1c._2_1_ = (undefined1)((uint)local_2c >> 0x10);
  DAT_20001b9c = local_1c._2_1_;
  local_1c._1_1_ = (undefined1)((uint)local_2c >> 8);
  DAT_20001b9d = local_1c._1_1_;
  *param_1 = local_18._3_1_;
  param_1[1] = DAT_20001b99;
  param_1[2] = DAT_20001b9a;
  param_1[3] = DAT_20001b9b;
  param_1[4] = DAT_20001b9c;
  param_1[5] = DAT_20001b9d;
  param_1[6] = DAT_20001f51;
  param_1[7] = (char)((ushort)_DAT_20001f52 >> 8);
  param_1[8] = DAT_20001f52;
  param_1[9] = (char)((ushort)_DAT_20001f54 >> 8);
  param_1[10] = DAT_20001f54;
  param_1[0xb] = DAT_20001f56;
  sVar4 = (DAT_20001f5a + 0x111) * 10;
  param_1[0xc] = (char)((ushort)sVar4 >> 8);
  param_1[0xd] = (char)sVar4;
  sVar4 = (DAT_20001f5b + 0x111) * 10;
  param_1[0xe] = (char)((ushort)sVar4 >> 8);
  param_1[0xf] = (char)sVar4;
  sVar4 = (DAT_20001f5c + 0x111) * 10;
  param_1[0x10] = (char)((ushort)sVar4 >> 8);
  param_1[0x11] = (char)sVar4;
  sVar4 = (DAT_20001f5d + 0x111) * 10;
  param_1[0x12] = (char)((ushort)sVar4 >> 8);
  param_1[0x13] = (char)sVar4;
  param_1[0x14] = DAT_20001f5f;
  param_1[0x15] = DAT_20001f5e;
  param_1[0x16] = (char)((ushort)_DAT_20001f60 >> 8);
  param_1[0x17] = DAT_20001f60;
  local_1c = uVar1;
  local_18 = uVar2;
  FUN_0800344e(_DAT_20001f62,10,DAT_20001f63,DAT_20001f62,uVar5);
  param_1[0x18] = extraout_var;
  uVar3 = FUN_0800344e(_DAT_20001f62,10);
  param_1[0x19] = uVar3;
  FUN_0800344e(_DAT_20001f66,10);
  param_1[0x1a] = extraout_var_00;
  uVar3 = FUN_0800344e(_DAT_20001f66,10);
  param_1[0x1b] = uVar3;
  param_1[0x1c] = DAT_20001f68;
  param_1[0x1d] = DAT_20001f69;
  param_1[0x1e] = DAT_20001f6c;
  param_1[0x1f] = DAT_20001f6d;
  param_1[0x20] = DAT_20001f6e;
  param_1[0x21] = DAT_20001f6a;
  param_1[0x22] = DAT_20001f70;
  param_1[0x23] = DAT_20001f6f;
  iVar6 = (uint)(DAT_20001f71 >> 4) * 10 + (DAT_20001f71 & 0xf) + (DAT_20001f72 & 0xf) * 100 +
          ((int)(uint)CONCAT11(DAT_20001f72,DAT_20001f71) >> 0xc) * 1000;
  param_1[0x24] = (char)((uint)iVar6 >> 8);
  param_1[0x25] = (char)iVar6;
  param_1[0x26] = DAT_20001f73;
  param_1[0x27] = DAT_20001f74;
  param_1[0x28] = DAT_20001f77;
  param_1[0x29] = DAT_20001f78;
  param_1[0x2a] = DAT_20001f79;
  param_1[0x2b] = DAT_20001f7a;
  param_1[0x2c] = DAT_20001f7b;
  param_1[0x2d] = DAT_20001f7c;
  param_1[0x2e] = DAT_20001f7d;
  param_1[0x2f] = DAT_20001f50;
  return;
}



/* ==== 0800c244 FUN_0800c244 ==== */

undefined4 FUN_0800c244(int param_1,int param_2,int param_3)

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
  FUN_08007830(1,6);
  FUN_0800e616(DAT_20000680);
  for (uVar4 = 0; uVar4 < 4; uVar4 = uVar4 + 1 & 0xff) {
    FUN_08007d78(*(undefined1 *)(local_20 * 4 + 0x801058e + uVar4),(undefined1)DAT_20000680);
  }
  for (uVar4 = 0; (int)uVar4 < param_3; uVar4 = uVar4 + 1 & 0xff) {
    uVar2 = FUN_08007d78(0xff,(undefined1)DAT_20000680);
    local_40[uVar4] = uVar2;
  }
  FUN_0800e616(DAT_20000680);
  FUN_08007a2c(1,6);
  FUN_0800e616((DAT_20000680 & 0x7fff) << 1);
  uVar4 = 0;
  while( true ) {
    if ((int)(((uint)(param_3 >> 0x1f) >> 0x1d) + param_3) >> 3 <= (int)uVar4) {
      return 1;
    }
    uVar2 = auStack_3a[uVar4 * 8];
    uVar1 = auStack_3a[uVar4 * 8 + 1];
    uVar3 = FUN_0800c428(local_40 + uVar4 * 8);
    if (CONCAT11(uVar2,uVar1) != uVar3) break;
    for (uVar3 = 0; uVar3 < 8; uVar3 = uVar3 + 1 & 0xffff) {
      *(undefined1 *)(param_2 + uVar4 * 8 + uVar3) = local_40[uVar4 * 8 + uVar3];
    }
    uVar4 = uVar4 + 1 & 0xffff;
  }
  return 0;
}



/* ==== 0800c324 FUN_0800c324 ==== */

undefined4 FUN_0800c324(int param_1,undefined1 *param_2,int param_3)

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
      uVar1 = FUN_0800c428(param_2 + uVar3 * 8);
      param_2[uVar3 * 8 + 6] = (char)((ushort)uVar1 >> 8);
      param_2[uVar3 * 8 + 7] = (char)uVar1;
      for (uVar2 = 0; uVar2 < 8; uVar2 = uVar2 + 1 & 0xff) {
        local_40[local_44 * 8 + uVar2] = param_2[uVar3 * 8 + uVar2];
      }
    }
  }
  FUN_08007830(1,6);
  FUN_0800e616((DAT_20000680 & 0x7fff) << 1);
  for (uVar3 = 0; uVar3 < 4; uVar3 = uVar3 + 1 & 0xff) {
    FUN_08007d78(*(undefined1 *)(local_20 * 4 + 0x801058e + uVar3),(undefined1)DAT_20000680);
    FUN_0800e616(DAT_20000680);
  }
  for (uVar3 = 0; (int)uVar3 < param_3; uVar3 = uVar3 + 1 & 0xff) {
    FUN_08007d78(local_40[uVar3],(undefined1)DAT_20000680);
    FUN_0800e616(DAT_20000680);
  }
  FUN_0800e616(DAT_20000680);
  FUN_08007a2c(1,6);
  FUN_0800e616((DAT_20000680 & 0x7fff) << 1);
  return 0;
}



/* ==== 0800c428 FUN_0800c428 ==== */

void FUN_0800c428(int param_1)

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



/* ==== 0800c46c FUN_0800c46c ==== */

void FUN_0800c46c(void)

{
  return;
}



/* ==== 0800c470 FUN_0800c470 ==== */

void FUN_0800c470(void)

{
  FUN_0800677e(0,2,&DAT_20000678,6);
  return;
}



/* ==== 0800c484 FUN_0800c484 ==== */

undefined4 FUN_0800c484(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (((param_1 < 0x7d41) && (-1 < param_1)) && (param_3 < 0x41)) {
    uVar1 = FUN_0800677e(param_1,2,param_2,param_3,param_4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c4b8 FUN_0800c4b8 ==== */

void FUN_0800c4b8(void)

{
  return;
}



/* ==== 0800c4ba FUN_0800c4ba ==== */

void FUN_0800c4ba(void)

{
  FUN_0800785c(3,0xb,5);
  FUN_0800785c(3,10,5);
  return;
}



/* ==== 0800c4d4 FUN_0800c4d4 ==== */

undefined4 FUN_0800c4d4(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  if (((param_1 < 0x7d41) && (-1 < param_1)) && (param_3 < 0x41)) {
    uVar1 = FUN_08006848(param_1,2,param_2,param_3,param_4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c508 FUN_0800c508 ==== */

undefined2 FUN_0800c508(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  uVar1 = FUN_080081dc(*param_1,param_1[1],param_3,param_4,param_4);
  uVar2 = FUN_080081dc(param_1[2],param_1[3]);
  return CONCAT11(uVar1,uVar2);
}



/* ==== 0800c538 FUN_0800c538 ==== */

int FUN_0800c538(uint param_1,int param_2)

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



/* ==== 0800c664 FUN_0800c664 ==== */

int FUN_0800c664(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = FUN_0800344e(param_1 * 10000,0xfff - param_1,param_1 * 10000,param_4,param_4);
  for (uVar2 = 0; (uVar2 < 0x92 && (uVar1 <= (uint)(&DAT_080101f0)[uVar2])); uVar2 = uVar2 + 1 & 0xff) {
  }
  return uVar2 - 0x28;
}



/* ==== 0800c6a8 FUN_0800c6a8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800c6a8(void)

{
  undefined4 uVar1;
  
  if (_DAT_0803b000 == 0x145b5fad) {
    uVar1 = 1;
  }
  else {
    if (_DAT_0803b000 != -1) {
      FUN_0800c6d0();
    }
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 0800c6d0 FUN_0800c6d0 ==== */

void FUN_0800c6d0(void)

{
  FUN_0800ffca(&DAT_0803b000);
  return;
}



/* ==== 0800c6e0 FUN_0800c6e0 ==== */

void FUN_0800c6e0(void)

{
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  local_18 = 0x145b5fad;
  uStack_14 = 0xffffffff;
  uStack_10 = 0xffffffff;
  FUN_08010018(&DAT_0803b000,4,&local_18,(int)register0x00000054 + -0xc);
  return;
}



/* ==== 0800c704 FUN_0800c704 ==== */

void FUN_0800c704(void)

{
  DAT_200006a4 = DAT_200006a4 + 1;
  return;
}



/* ==== 0800c714 FUN_0800c714 ==== */

void FUN_0800c714(void)

{
  DAT_200006a8 = DAT_200006a8 + 1;
  return;
}



/* ==== 0800c724 FUN_0800c724 ==== */

void FUN_0800c724(void)

{
  DAT_200006ac = DAT_200006ac + 1;
  return;
}



/* ==== 0800c734 FUN_0800c734 ==== */

void FUN_0800c734(void)

{
  DAT_200006b0 = DAT_200006b0 + 1;
  return;
}



/* ==== 0800c744 FUN_0800c744 ==== */

void FUN_0800c744(void)

{
  DAT_200006b4 = DAT_200006b4 + 1;
  return;
}



/* ==== 0800c754 FUN_0800c754 ==== */

void FUN_0800c754(void)

{
  DAT_200006b8 = DAT_200006b8 + 1;
  return;
}



/* ==== 0800c764 FUN_0800c764 ==== */

void FUN_0800c764(void)

{
  DAT_200006bc = DAT_200006bc + 1;
  return;
}



/* ==== 0800c774 FUN_0800c774 ==== */

void FUN_0800c774(void)

{
  DAT_200006c0 = DAT_200006c0 + 1;
  return;
}



/* ==== 0800c784 vec1_0800c784 ==== */

void vec1_0800c784(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006e5c(1);
  cVar2 = FUN_08006e5c(0x21);
  if (cVar1 != '\0') {
    FUN_080069b8(1);
    FUN_0800c704();
  }
  if (cVar2 != '\0') {
    FUN_080069b8(0x21);
    FUN_0800c744();
  }
  return;
}



/* ==== 0800c7bc vec2_0800c7bc ==== */

void vec2_0800c7bc(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006e5c(2);
  cVar2 = FUN_08006e5c(0x22);
  if (cVar1 != '\0') {
    FUN_080069b8(2);
    FUN_0800c714();
  }
  if (cVar2 != '\0') {
    FUN_080069b8(0x22);
    FUN_0800c754();
  }
  return;
}



/* ==== 0800c7f4 vec3_0800c7f4 ==== */

void vec3_0800c7f4(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006e5c(3);
  cVar2 = FUN_08006e5c(0x23);
  if (cVar1 != '\0') {
    FUN_080069b8(3);
    FUN_0800c724();
  }
  if (cVar2 != '\0') {
    FUN_080069b8(0x23);
    FUN_0800c764();
  }
  return;
}



/* ==== 0800c82c vec4_0800c82c ==== */

void vec4_0800c82c(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006e5c(4);
  cVar2 = FUN_08006e5c(0x24);
  if (cVar1 != '\0') {
    FUN_080069b8(4);
    FUN_0800c734();
  }
  if (cVar2 != '\0') {
    FUN_080069b8(0x24);
    FUN_0800c774();
  }
  return;
}



/* ==== 0800c864 FUN_0800c864 ==== */

void FUN_0800c864(void)

{
  FUN_0800785c(0,3);
  return;
}



/* ==== 0800c872 FUN_0800c872 ==== */

void FUN_0800c872(void)

{
  FUN_080066d2(1);
  return;
}



/* ==== 0800c87c FUN_0800c87c ==== */

void FUN_0800c87c(void)

{
  FUN_080066d2(0);
  return;
}



/* ==== 0800c886 FUN_0800c886 ==== */

uint FUN_0800c886(uint param_1)

{
  return (~((param_1 & 0xf) + ((param_1 & 0xff) >> 4) + ((param_1 & 0xfff) >> 8)) + 1 & 0xff) * 0x1000 + (param_1 & 0xfff) & 0xffff;
}



/* ==== 0800c8bc FUN_0800c8bc ==== */

void FUN_0800c8bc(void)

{
  int iVar1;
  
  iVar1 = FUN_0800db24(&DAT_200008ac,"thread_entry1",&LAB_0800e668_1,1,&DAT_20000924,0x400,6,10);
  if (iVar1 == 0) {
    FUN_0800dbdc(&DAT_200008ac);
  }
  iVar1 = FUN_0800db24(&DAT_20000d24,"thread_entry2",&LAB_0800e680_1,2,&DAT_20000d9c,0x400,5,10);
  if (iVar1 == 0) {
    FUN_0800dbdc(&DAT_20000d24);
  }
  iVar1 = FUN_0800db24(&DAT_2000119c,"thread_entry3",&LAB_0800e6e4_1,3,&DAT_20001214,0x100,5,10);
  if (iVar1 == 0) {
    FUN_0800dbdc(&DAT_2000119c);
  }
  iVar1 = FUN_0800db24(&DAT_20001314,"thread_entry4",&LAB_0800e6fa_1,3,&DAT_2000138c,0x400,5,10);
  if (iVar1 == 0) {
    FUN_0800dbdc(&DAT_20001314);
  }
  DAT_20002a1c = 0;
  FUN_0800dae8(0x800ca2d);
  FUN_0800cce8();
  FUN_08007a2c(2,9);
  FUN_08004260();
  FUN_08003ba4();
  FUN_0800df70();
  FUN_0800a26c();
  FUN_08009108();
  FUN_0800c864();
  FUN_08003f80();
  FUN_08007a2c(2,8);
  do {
    FUN_0800d9a2(0xfa);
    FUN_08004304();
    FUN_0800a568();
  } while( true );
}



/* ==== 0800ca2c FUN_0800ca2c ==== */

void FUN_0800ca2c(void)

{
  if (DAT_20000200 == '\0') {
    FUN_0800ab04();
    DAT_20000200 = '\x01';
  }
  if (DAT_20002a1d == '\x01') {
    FUN_080033c4(0,&DAT_200021f4);
    FUN_0800cbc4();
    DataSynchronizationBarrier(0xf);
    DAT_e000ed0c = 0x5fa0004;
    DataSynchronizationBarrier(0xf);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if (DAT_20000540 == '\x01') {
    FUN_0800cddc();
    DAT_20000540 = '\0';
  }
  if (DAT_20001856 != '\0') {
    FUN_080091ac();
    DAT_20001856 = '\0';
  }
  FUN_080042f4();
  return;
}



/* ==== 0800cae0 FUN_0800cae0 ==== */

void FUN_0800cae0(void)

{
  FUN_0800d528();
  FUN_0800c8bc();
  return;
}



/* ==== 0800caf0 FUN_0800caf0 ==== */

bool FUN_0800caf0(int param_1)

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



/* ==== 0800cb38 FUN_0800cb38 ==== */

void FUN_0800cb38(undefined4 param_1)

{
  FUN_080033c4(0x20220430,&DAT_200021f4);
  FUN_0800b754();
  FUN_0800b1bc();
  FUN_0800ab90(param_1);
  return;
}



/* ==== 0800cb5c FUN_0800cb5c ==== */

undefined4 FUN_0800cb5c(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800caf0(0);
  if (iVar1 == 0) {
    iVar1 = FUN_0800caf0(1);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      func_0x0800cb8c(1);
      uVar2 = 2;
    }
  }
  else {
    func_0x0800cb8c(0);
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 0800cbc4 FUN_0800cbc4 ==== */

undefined4 FUN_0800cbc4(void)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_0800641e(0x850023c,&DAT_20001884,0x14);
  iVar1 = FUN_0800caf0(1);
  if (iVar1 == 0) {
    FUN_0800cc5c(1);
    iVar1 = FUN_0800caf0(1);
    if (iVar1 == 0) {
      iVar1 = FUN_0800caf0(0);
      if (iVar1 == 0) {
        FUN_0800cc5c(0);
        iVar1 = FUN_0800caf0(0);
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
      FUN_0800cc5c(0);
      iVar1 = FUN_0800caf0(0);
      if (iVar1 == 0) {
        uVar2 = 2;
      }
      else {
        uVar2 = 3;
      }
    }
  }
  else {
    FUN_0800cc5c(0);
    iVar1 = FUN_0800caf0(0);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      FUN_0800cc5c(1);
      iVar1 = FUN_0800caf0(1);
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



/* ==== 0800cc5c FUN_0800cc5c ==== */

longlong FUN_0800cc5c(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  uint local_20;
  
  DAT_200005b4 = FUN_0800ffca(*(undefined4 *)(&DAT_200005b8 + param_1 * 4));
  DAT_200005b4 = FUN_0800ffca(*(int *)(&DAT_200005b8 + param_1 * 4) + 0x200);
  FUN_0800340e(0,0,&DAT_200021f8);
  local_20 = param_2;
  for (uVar2 = 0; uVar2 < 0x80; uVar2 = uVar2 + 1 & 0xffff) {
    lVar3 = FUN_080033d4(&DAT_200021f8);
    uVar1 = FUN_080033a2(&DAT_20001ff8 + uVar2 * 4);
    local_20 = (uint)(lVar3 + (ulonglong)uVar1);
    FUN_0800340e(local_20,(int)(lVar3 + (ulonglong)uVar1 >> 0x20),&DAT_200021f8);
  }
  DAT_200005b4 = FUN_08010018(*(undefined4 *)(&DAT_200005b8 + param_1 * 4),0x20c,&DAT_20001ff8);
  return (ulonglong)local_20 << 0x20;
}



/* ==== 0800cce8 FUN_0800cce8 ==== */

void FUN_0800cce8(void)

{
  FUN_0800785c(2,6,4);
  FUN_0800785c(2,8,4);
  FUN_0800785c(2,9,4);
  FUN_0800785c(2,7,0);
  FUN_0800785c(2,5,0);
  FUN_0800785c(2,10,0);
  return;
}



/* ==== 0800cd28 FUN_0800cd28 ==== */

void FUN_0800cd28(void)

{
  FUN_08007830(2,6);
  FUN_08007830(2,8);
  FUN_08007830(2,9);
  FUN_08006640(1);
  FUN_080066a8(1);
  FUN_0800666a(1);
  DAT_200006bc = 0;
  if (DAT_2000183e == '\0') {
    DAT_2000184d = 0;
    DAT_2000184e = 0;
    FUN_08007aec(1);
    FUN_08007c3c();
    FUN_08007b98(3);
    DAT_20000541 = 0;
    DAT_20000542 = 0;
    DAT_20000543 = 0;
    DAT_20000544 = 1;
    DAT_20000545 = 1;
    DAT_20000546 = 1;
    DAT_20000547 = 1;
    FUN_08007be4(&DAT_20000541);
  }
  DAT_20001851 = 0;
  FUN_080033c4(0x54600,&DAT_20001849);
  return;
}



/* ==== 0800cdbc FUN_0800cdbc ==== */

void FUN_0800cdbc(void)

{
  FUN_08007a2c(2,6);
  FUN_08006640(0);
  FUN_080066a8(0);
  FUN_08007b6c();
  FUN_08007c98();
  return;
}



/* ==== 0800cddc FUN_0800cddc ==== */

void FUN_0800cddc(undefined4 param_1,uint param_2,uint param_3,undefined4 param_4)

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
  if (DAT_2000183e == '\0') {
    iVar1 = FUN_0800a9ec();
    if (iVar1 == 0) {
      uVar2 = DAT_e000e010;
      DAT_e000e010 = uVar2 | 3;
      return;
    }
  }
  else {
    iVar1 = FUN_0800a9b4();
    if (iVar1 == 0) {
      uVar2 = DAT_e000e010;
      DAT_e000e010 = uVar2 | 3;
      return;
    }
  }
  FUN_08004268();
  FUN_08003c28();
  FUN_0800c46c();
  FUN_0800929c();
  FUN_0800e0b4();
  FUN_0800cd28();
  FUN_0800c872();
  sVar4 = 0;
  while( true ) {
    local_18 = (uint)DAT_200007e8;
    uVar2 = DAT_e000ed10;
    DAT_e000ed10 = uVar2 | 4;
    WaitForInterrupt();
    FUN_080042f4();
    sVar3 = CONCAT11(DAT_2000184e,DAT_2000184d);
    if (DAT_2000183e == '\0') {
      FUN_08007a88(&local_20);
      sVar3 = CONCAT11(DAT_2000184e,DAT_2000184d);
      if (0x32 < ((((int)(uint)local_20._1_1_ >> 4) * 10 + (local_20._1_1_ & 0xf)) * 0x3c + ((int)(local_20 & 0xff) >> 4) * 10 + (local_20 & 0xf) &
                 0xffff)) {
        FUN_08007be4(&DAT_20000541);
        sVar3 = ((ushort)(((uint)DAT_2000184e << 0x18) >> 0x10) | (ushort)DAT_2000184d) + 1;
        if (0x474 < (int)((int)((uint)DAT_2000184e << 0x18) >> 0x10 | (uint)DAT_2000184d)) {
          sVar4 = ((ushort)(((uint)DAT_20001850 << 0x18) >> 0x10) | (ushort)DAT_2000184f) + 1;
          goto code_r0x0800d094;
        }
      }
    }
    else if ((DAT_20001869 < 6) &&
            (sVar3 = ((ushort)(((uint)DAT_2000184e << 0x18) >> 0x10) | (ushort)DAT_2000184d) + 1,
            0x474 < (int)((int)((uint)DAT_2000184e << 0x18) >> 0x10 | (uint)DAT_2000184d))) {
      sVar4 = ((ushort)(((uint)DAT_20001850 << 0x18) >> 0x10) | (ushort)DAT_2000184f) + 1;
      goto code_r0x0800d094;
    }
    DAT_2000184e = (byte)((ushort)sVar3 >> 8);
    DAT_2000184d = (byte)sVar3;
    sVar3 = 2000;
    do {
      bVar5 = sVar3 != 0;
      sVar3 = sVar3 + -1;
    } while (bVar5);
    uVar2 = FUN_08007844(0,3);
    if (((((~(uVar2 >> 3) & 1) != 0) || (uVar2 = FUN_08007844(2,5), (uVar2 & 0x20) != 0)) || (uVar2 = FUN_08007844(2,10), (~(uVar2 >> 10) & 1) != 0))
       || (5 < DAT_200006bc)) break;
    sVar3 = sVar4 + 1;
    FUN_0800344e(sVar4,1);
    sVar4 = sVar3;
    if (extraout_r1 == 0) {
      FUN_08007a2c(2,9);
      local_1c = 2000;
      do {
        uVar2 = local_1c - 1 & 0xffff;
        bVar5 = local_1c != 0;
        local_1c = uVar2;
      } while (bVar5);
      FUN_08007830(2,9);
    }
  }
  uVar2 = FUN_08007844(2,5);
  if ((uVar2 & 0x20) != 0) {
    DAT_2000183a = 0x14;
    DAT_20001851 = DAT_20001851 | 1;
  }
  uVar2 = FUN_08007844(2,10);
  if ((~(uVar2 >> 10) & 1) != 0) {
    DAT_20001851 = DAT_20001851 | 2;
  }
  uVar2 = FUN_08007844(0,3);
  if ((~(uVar2 >> 3) & 1) != 0) {
    DAT_20001851 = DAT_20001851 | 8;
  }
  uVar2 = FUN_08007844(7,2);
  if ((uVar2 & 4) != 0) {
    DAT_20001851 = DAT_20001851 | 4;
  }
  if (5 < DAT_200006bc) {
    DAT_20001851 = DAT_20001851 | 0x80;
  }
  sVar3 = 0;
  sVar4 = 0;
code_r0x0800d094:
  DAT_2000184e = (byte)((ushort)sVar3 >> 8);
  DAT_2000184d = (byte)sVar3;
  DAT_20001850 = (byte)((ushort)sVar4 >> 8);
  DAT_2000184f = (byte)sVar4;
  FUN_080042a0();
  FUN_080092c4();
  FUN_0800fdfc();
  FUN_08003c30();
  FUN_0800c4ba();
  FUN_0800e0bc();
  FUN_0800aa70();
  FUN_0800c87c();
  FUN_08004018();
  FUN_0800cdbc();
  uVar2 = DAT_e000e010;
  DAT_e000e010 = uVar2 | 3;
  return;
}



/* ==== 0800d0ec FUN_0800d0ec ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800d0ec(void)

{
  short sVar1;
  ushort extraout_r1;
  uint extraout_r1_00;
  int extraout_r1_01;
  uint extraout_r1_02;
  
  if (_DAT_20001852 == 0) {
    if ((DAT_20001880 == '\x04') || (DAT_20001880 == '\x04')) {
      FUN_08007830(2,8);
    }
    else if (DAT_2000182c == '\0') {
      if ((DAT_20000548 & 0xf) < 0xf) {
        FUN_08007830(2,8);
      }
      else {
        FUN_08007a2c(2,8);
      }
    }
    else if ((int)((int)((uint)DAT_20001827 << 0x18) >> 0x10 | (uint)DAT_20001826) < 1) {
      FUN_0800343a(DAT_20000548,0x14);
      if (extraout_r1_00 < 9) {
        FUN_08007830(2,8);
      }
      else {
        FUN_08007a2c(2,8);
      }
    }
    else if ((DAT_20000548 & 0xf) == 0) {
      FUN_08007830(2,8);
    }
    else {
      FUN_08007a2c(2,8);
    }
  }
  else {
    FUN_08007a40(2,8);
    _DAT_20001852 = _DAT_20001852 + -1;
  }
  sVar1 = FUN_0800f4f4();
  DAT_20001854 = (undefined1)sVar1;
  DAT_20001855 = (undefined1)((ushort)sVar1 >> 8);
  if (_DAT_20001852 == 0) {
    if ((DAT_20001880 == '\x04') || (DAT_20001880 == '\x04')) {
      FUN_08007830(2,9);
    }
    else if (sVar1 == 0) {
      if (DAT_2000182d == '\x01') {
        FUN_08007a2c(2,9);
      }
      else {
        FUN_08007830(2,9);
      }
    }
    else {
      FUN_0800343a(DAT_20000548,0x28);
      FUN_0800344e(CONCAT11(DAT_20001855,DAT_20001854),10);
      if ((int)extraout_r1_02 < 10) {
        if (CONCAT11(DAT_20001855,DAT_20001854) < 10) {
          FUN_08007830(2,9);
        }
        else {
          FUN_08007a2c(2,9);
        }
      }
      else if ((int)extraout_r1_02 < (int)((uint)extraout_r1 * 2 + 10)) {
        if ((extraout_r1_02 & 1) == 0) {
          FUN_08007830(2,9);
        }
        else {
          FUN_08007a2c(2,9);
        }
      }
      else {
        FUN_08007830(2,9);
      }
    }
  }
  else {
    FUN_0800343a(DAT_20000548,6);
    if (extraout_r1_01 == 0) {
      FUN_08007830(2,9);
    }
  }
  DAT_20000548 = DAT_20000548 + 1;
  return;
}



/* ==== 0800d2c0 FUN_0800d2c0 ==== */

bool FUN_0800d2c0(int param_1)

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



/* ==== 0800d308 FUN_0800d308 ==== */

void FUN_0800d308(void)

{
  FUN_080033c4(0x20220430,&DAT_20002314);
  FUN_080033c4(0x1441c,&DAT_20002214);
  return;
}



/* ==== 0800d32c FUN_0800d32c ==== */

undefined4 FUN_0800d32c(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_0800d2c0(0);
  if (iVar1 == 0) {
    iVar1 = FUN_0800d2c0(1);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      func_0x0800d408(1);
      uVar2 = 2;
    }
  }
  else {
    func_0x0800d408(0);
    uVar2 = 1;
  }
  return uVar2;
}



/* ==== 0800d35c FUN_0800d35c ==== */

undefined4 FUN_0800d35c(void)

{
  int iVar1;
  undefined4 uVar2;
  
  if (CONCAT11(DAT_200020dd,DAT_200020dc) == 0) {
    FUN_0800643c(&DAT_0850020a,0,2);
    FUN_08007cb8();
  }
  iVar1 = FUN_0800d2c0(1);
  if (iVar1 == 0) {
    FUN_0800d440(1);
    iVar1 = FUN_0800d2c0(1);
    if (iVar1 == 0) {
      iVar1 = FUN_0800d2c0(0);
      if (iVar1 == 0) {
        FUN_0800d440(0);
        iVar1 = FUN_0800d2c0(0);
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
      FUN_0800d440(0);
      iVar1 = FUN_0800d2c0(0);
      if (iVar1 == 0) {
        uVar2 = 2;
      }
      else {
        uVar2 = 3;
      }
    }
  }
  else {
    FUN_0800d440(0);
    iVar1 = FUN_0800d2c0(0);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      FUN_0800d440(1);
      iVar1 = FUN_0800d2c0(1);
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



/* ==== 0800d440 FUN_0800d440 ==== */

longlong FUN_0800d440(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  uint local_20;
  
  DAT_200005c0 = FUN_0800ffca(*(undefined4 *)(&DAT_200005c4 + param_1 * 4));
  DAT_200005c0 = FUN_0800ffca(*(int *)(&DAT_200005c4 + param_1 * 4) + 0x200);
  FUN_0800340e(0,0,&DAT_20002318);
  local_20 = param_2;
  for (uVar2 = 0; uVar2 < 0x45; uVar2 = uVar2 + 1 & 0xffff) {
    lVar3 = FUN_080033d4(&DAT_20002318);
    uVar1 = FUN_080033a2(&DAT_20002204 + uVar2 * 4);
    local_20 = (uint)(lVar3 + (ulonglong)uVar1);
    FUN_0800340e(local_20,(int)(lVar3 + (ulonglong)uVar1 >> 0x20),&DAT_20002318);
  }
  DAT_200005c0 = FUN_08010018(*(undefined4 *)(&DAT_200005c4 + param_1 * 4),0x120,&DAT_20002204);
  return (ulonglong)local_20 << 0x20;
}



/* ==== 0800d4cc FUN_0800d4cc ==== */

undefined8 FUN_0800d4cc(void)

{
  undefined *puVar1;
  undefined4 uVar2;
  
  puVar1 = &DAT_20002e20;
  uVar2 = 0x800;
  FUN_0800db24(&DAT_20003620,&DAT_0800d504,0x800cae1,0,&DAT_20002e20,0x800,2,0x14);
  FUN_0800dbdc(&DAT_20003620);
  return CONCAT44(uVar2,puVar1);
}



/* ==== 0800d50c FUN_0800d50c ==== */

void FUN_0800d50c(void)

{
  undefined4 *puVar1;
  
  for (puVar1 = &DAT_080106fc; puVar1 < &DAT_08010700; puVar1 = puVar1 + 1) {
    (*(code *)*puVar1)();
  }
  return;
}



/* ==== 0800d528 FUN_0800d528 ==== */

void FUN_0800d528(void)

{
  undefined4 *puVar1;
  
  for (puVar1 = &DAT_08010700; puVar1 < &DAT_08010704; puVar1 = puVar1 + 1) {
    (*(code *)*puVar1)();
  }
  return;
}



/* ==== 0800d5a0 FUN_0800d5a0 ==== */

void FUN_0800d5a0(void)

{
  FUN_08008030();
  FUN_0800343a(DAT_20000850,1000);
  FUN_08008e80();
  FUN_0800d50c();
  return;
}



/* ==== 0800d5c4 FUN_0800d5c4 ==== */

void FUN_0800d5c4(void)

{
  FUN_0800c6e0(0);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800d5d0 FUN_0800d5d0 ==== */

void FUN_0800d5d0(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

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



/* ==== 0800d610 FUN_0800d610 ==== */

void FUN_0800d610(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  DAT_20000864 = DAT_20000864 + '\x01';
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800d630 FUN_0800d630 ==== */

void FUN_0800d630(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  DAT_20000864 = DAT_20000864 + -1;
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800d650 FUN_0800d650 ==== */

void FUN_0800d650(int param_1)

{
  *(int *)(param_1 + 4) = param_1;
  *(int *)param_1 = param_1;
  return;
}



/* ==== 0800d656 FUN_0800d656 ==== */

void FUN_0800d656(int param_1)

{
  *(int *)(param_1 + 4) = param_1;
  *(int *)param_1 = param_1;
  return;
}



/* ==== 0800d65c FUN_0800d65c ==== */

void FUN_0800d65c(int *param_1,int *param_2)

{
  *(int **)(*param_1 + 4) = param_2;
  *param_2 = *param_1;
  *param_1 = (int)param_2;
  param_2[1] = (int)param_1;
  return;
}



/* ==== 0800d66a FUN_0800d66a ==== */

void FUN_0800d66a(int *param_1,int *param_2)

{
  *(int **)(*param_1 + 4) = param_2;
  *param_2 = *param_1;
  *param_1 = (int)param_2;
  param_2[1] = (int)param_1;
  return;
}



/* ==== 0800d678 FUN_0800d678 ==== */

bool FUN_0800d678(int *param_1)

{
  return (int *)*param_1 == param_1;
}



/* ==== 0800d688 FUN_0800d688 ==== */

void FUN_0800d688(int *param_1)

{
  *(int *)(*param_1 + 4) = param_1[1];
  *(int *)param_1[1] = *param_1;
  param_1[1] = (int)param_1;
  *param_1 = (int)param_1;
  return;
}



/* ==== 0800d69a FUN_0800d69a ==== */

void FUN_0800d69a(undefined4 *param_1,undefined1 param_2,uint param_3)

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



/* ==== 0800d6e6 FUN_0800d6e6 ==== */

void FUN_0800d6e6(int param_1)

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



/* ==== 0800d714 FUN_0800d714 ==== */

undefined1 * FUN_0800d714(uint param_1)

{
  int iVar1;
  
  iVar1 = 0;
  while( true ) {
    if (1 < iVar1) {
      return (undefined1 *)0x0;
    }
    if ((byte)(&DAT_20000868)[iVar1 * 0x10] == param_1) break;
    iVar1 = iVar1 + 1;
  }
  return &DAT_20000868 + iVar1 * 0x10;
}



/* ==== 0800d738 FUN_0800d738 ==== */

void FUN_0800d738(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int *piVar4;
  
  iVar1 = FUN_0800d714(param_2);
  *(byte *)(param_1 + 8) = (byte)param_2 | 0x80;
  FUN_0800d8ce(param_1,param_3,8);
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



/* ==== 0800d77a FUN_0800d77a ==== */

bool FUN_0800d77a(int param_1)

{
  return (*(byte *)(param_1 + 8) & 0x80) != 0;
}



/* ==== 0800d790 FUN_0800d790 ==== */

void FUN_0800d790(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = FUN_08003208();
  if (DAT_20000888 == 0) {
    iVar2 = FUN_08008f48(DAT_20000894);
    iVar3 = *(int *)(&DAT_20003820 + (iVar2 + -1) * 8);
    iVar4 = iVar3 + -0x14;
    if (iVar4 == DAT_2000088c) {
      FUN_08003210(uVar1);
    }
    else {
      DAT_20000890 = (undefined1)(iVar2 + -1);
      if (DAT_20000864 == '\0') {
        iVar2 = DAT_2000088c + 0x1c;
        DAT_2000088c = iVar4;
        FUN_08003216(iVar2,iVar3 + 8);
        FUN_08003210(uVar1);
      }
      else {
        iVar2 = DAT_2000088c + 0x1c;
        DAT_2000088c = iVar4;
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



/* ==== 0800d820 FUN_0800d820 ==== */

void FUN_0800d820(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int iVar3;
  
  uVar1 = FUN_08003208();
  *(byte *)(param_1 + 0x34) = *(byte *)(param_1 + 0x34) & 0xf0 | 1;
  iVar3 = (uint)*(byte *)(param_1 + 0x35) * 8;
  puVar2 = (undefined4 *)(param_1 + 0x14);
  **(undefined4 **)(&DAT_20003824 + iVar3) = puVar2;
  *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(&DAT_20003824 + iVar3);
  *(undefined4 **)(&DAT_20003824 + iVar3) = puVar2;
  *puVar2 = &DAT_20003820 + iVar3;
  DAT_20000894 = *(uint *)(param_1 + 0x38) | DAT_20000894;
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800d874 FUN_0800d874 ==== */

void FUN_0800d874(int param_1)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = FUN_08003208();
  piVar2 = (int *)(param_1 + 0x14);
  *(undefined4 *)(*piVar2 + 4) = *(undefined4 *)(param_1 + 0x18);
  **(int **)(param_1 + 0x18) = *piVar2;
  *(int **)(param_1 + 0x18) = piVar2;
  *piVar2 = (int)piVar2;
  if (*(undefined4 **)(&DAT_20003820 + (uint)*(byte *)(param_1 + 0x35) * 8) == (undefined4 *)(&DAT_20003820 + (uint)*(byte *)(param_1 + 0x35) * 8)) {
    DAT_20000894 = DAT_20000894 & ~*(uint *)(param_1 + 0x38);
  }
  FUN_08003210(uVar1);
  return;
}



/* ==== 0800d8cc FUN_0800d8cc ==== */

void FUN_0800d8cc(void)

{
  return;
}



/* ==== 0800d8ce FUN_0800d8ce ==== */

char * FUN_0800d8ce(char *param_1,char *param_2,int param_3)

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



/* ==== 0800d908 FUN_0800d908 ==== */

void FUN_0800d908(void)

{
  int iVar1;
  
  DAT_20000888 = 0;
  for (iVar1 = 0; iVar1 < 8; iVar1 = iVar1 + 1) {
    FUN_0800d650(&DAT_20003820 + iVar1 * 8);
  }
  DAT_20000890 = 7;
  DAT_2000088c = 0;
  DAT_20000894 = 0;
  FUN_0800d650(&DAT_20000898);
  return;
}



/* ==== 0800d954 FUN_0800d954 ==== */

void FUN_0800d954(void)

{
  int iVar1;
  
  iVar1 = FUN_08008f48(DAT_20000894);
  DAT_2000088c = *(int *)(&DAT_20003820 + (iVar1 + -1) * 8) + -0x14;
  FUN_08003286(*(int *)(&DAT_20003820 + (iVar1 + -1) * 8) + 8);
  return;
}



/* ==== 0800d984 FUN_0800d984 ==== */

void FUN_0800d984(void)

{
  bool bVar1;
  
  bVar1 = false;
  while (!bVar1) {
    FUN_0800d656(&DAT_200008a0);
    bVar1 = true;
  }
  return;
}



/* ==== 0800d9a0 FUN_0800d9a0 ==== */

void FUN_0800d9a0(void)

{
  return;
}



/* ==== 0800d9a2 FUN_0800d9a2 ==== */

void FUN_0800d9a2(undefined4 param_1)

{
  FUN_0800db98(param_1);
  return;
}



/* ==== 0800daac FUN_0800daac ==== */

undefined8 FUN_0800daac(void)

{
  undefined *puVar1;
  undefined4 uVar2;
  
  puVar1 = &DAT_20003710;
  uVar2 = 0x100;
  FUN_0800db24(&DAT_20003698,"tidle",&DAT_0800da09,0,&DAT_20003710,0x100,7,0x20);
  FUN_0800dbdc(&DAT_20003698);
  return CONCAT44(uVar2,puVar1);
}



/* ==== 0800dae8 FUN_0800dae8 ==== */

undefined4 FUN_0800dae8(undefined4 param_1)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  uVar3 = 0xfffffffd;
  uVar1 = FUN_08003208();
  uVar2 = 0;
  do {
    if (3 < uVar2) {
code_r0x0800db14:
      FUN_08003210(uVar1);
      return uVar3;
    }
    if ((&DAT_20003810)[uVar2] == 0) {
      (&DAT_20003810)[uVar2] = param_1;
      uVar3 = 0;
      goto code_r0x0800db14;
    }
    uVar2 = uVar2 + 1;
  } while( true );
}



/* ==== 0800db24 FUN_0800db24 ==== */

void FUN_0800db24(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6,undefined4 param_7
                 ,undefined4 param_8)

{
  FUN_0800d738(param_1,0,param_2);
  FUN_08008fb8(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8);
  return;
}



/* ==== 0800db50 FUN_0800db50 ==== */

undefined4 FUN_0800db50(int param_1)

{
  undefined4 uVar1;
  
  if ((*(byte *)(param_1 + 0x34) & 0xf) == 2) {
    uVar1 = FUN_08003208();
    FUN_0800d688(param_1 + 0x14);
    FUN_0800df1c(param_1 + 0x44);
    FUN_08003210(uVar1);
    FUN_0800d820(param_1);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}



/* ==== 0800db8c FUN_0800db8c ==== */

undefined4 FUN_0800db8c(void)

{
  return DAT_2000088c;
}



/* ==== 0800db98 FUN_0800db98 ==== */

undefined4 FUN_0800db98(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uStack_10;
  
  uStack_10 = param_1;
  uVar2 = FUN_08003208();
  iVar1 = DAT_2000088c;
  FUN_0800dc0c(DAT_2000088c);
  FUN_0800dd90(iVar1 + 0x44,0,&uStack_10);
  FUN_0800de14(iVar1 + 0x44);
  FUN_08003210(uVar2);
  FUN_0800d790();
  if (*(int *)(iVar1 + 0x30) == -2) {
    *(undefined4 *)(iVar1 + 0x30) = 0;
  }
  return 0;
}



/* ==== 0800dbdc FUN_0800dbdc ==== */

undefined4 FUN_0800dbdc(int param_1)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 0x35) = *(undefined1 *)(param_1 + 0x36);
  *(int *)(param_1 + 0x38) = 1 << *(sbyte *)(param_1 + 0x35);
  *(undefined1 *)(param_1 + 0x34) = 2;
  FUN_0800db50(param_1);
  iVar1 = FUN_0800db8c();
  if (iVar1 != 0) {
    FUN_0800d790();
  }
  return 0;
}



/* ==== 0800dc0c FUN_0800dc0c ==== */

undefined4 FUN_0800dc0c(int param_1)

{
  undefined4 uVar1;
  
  if ((*(byte *)(param_1 + 0x34) & 0xf) == 1) {
    uVar1 = FUN_08003208();
    *(byte *)(param_1 + 0x34) = *(byte *)(param_1 + 0x34) & 0xf0 | 2;
    FUN_0800d874(param_1);
    FUN_0800df1c(param_1 + 0x44);
    FUN_08003210(uVar1);
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}



/* ==== 0800dc50 FUN_0800dc50 ==== */

void FUN_0800dc50(int param_1)

{
  *(undefined4 *)(param_1 + 0x30) = 0xfffffffe;
  FUN_0800d688(param_1 + 0x14);
  FUN_0800d820(param_1);
  FUN_0800d790();
  return;
}



/* ==== 0800dc70 FUN_0800dc70 ==== */

undefined4 FUN_0800dc70(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int iVar4;
  
  uVar2 = FUN_08003208();
  iVar1 = DAT_2000088c;
  if (((*(byte *)(DAT_2000088c + 0x34) & 0xf) == 1) && (*(int *)(DAT_2000088c + 0x14) != *(int *)(DAT_2000088c + 0x18))) {
    FUN_0800d688(DAT_2000088c + 0x14);
    iVar4 = (uint)*(byte *)(iVar1 + 0x35) * 8;
    puVar3 = (undefined4 *)(iVar1 + 0x14);
    **(undefined4 **)(&DAT_20003824 + iVar4) = puVar3;
    *(undefined4 *)(iVar1 + 0x18) = *(undefined4 *)(&DAT_20003824 + iVar4);
    *(undefined4 **)(&DAT_20003824 + iVar4) = puVar3;
    *puVar3 = &DAT_20003820 + iVar4;
    FUN_08003210(uVar2);
    FUN_0800d790();
  }
  else {
    FUN_08003210(uVar2);
  }
  return 0;
}



/* ==== 0800dcd4 FUN_0800dcd4 ==== */

undefined4 FUN_0800dcd4(void)

{
  return DAT_20000860;
}



/* ==== 0800dce0 FUN_0800dce0 ==== */

void FUN_0800dce0(void)

{
  int iVar1;
  
  DAT_20000860 = DAT_20000860 + 1;
  iVar1 = FUN_0800db8c();
  *(int *)(iVar1 + 0x40) = *(int *)(iVar1 + 0x40) + -1;
  if (*(int *)(iVar1 + 0x40) == 0) {
    *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar1 + 0x3c);
    FUN_0800dc70();
  }
  FUN_0800dd10();
  return;
}



/* ==== 0800dd10 FUN_0800dd10 ==== */

void FUN_0800dd10(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar2 = FUN_0800dcd4();
  uVar3 = FUN_08003208();
  while ((iVar4 = FUN_0800d678(&DAT_200008a0), iVar1 = DAT_200008a0, iVar4 == 0 &&
         (iVar4 = DAT_200008a0 + -0x14, (uint)(iVar2 - *(int *)(DAT_200008a0 + 0x14)) < 0x7fffffff))) {
    FUN_0800907c(iVar4);
    (**(code **)(iVar1 + 8))(*(undefined4 *)(iVar1 + 0xc));
    iVar2 = FUN_0800dcd4();
    if (((*(byte *)(iVar1 + -0xb) & 2) == 0) || ((*(byte *)(iVar1 + -0xb) & 1) == 0)) {
      *(byte *)(iVar1 + -0xb) = *(byte *)(iVar1 + -0xb) & 0xfe;
    }
    else {
      *(byte *)(iVar1 + -0xb) = *(byte *)(iVar1 + -0xb) & 0xfe;
      FUN_0800de14(iVar4);
    }
  }
  FUN_08003210(uVar3);
  return;
}



/* ==== 0800dd90 FUN_0800dd90 ==== */

undefined4 FUN_0800dd90(int param_1,int param_2,undefined4 *param_3)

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



/* ==== 0800ddcc FUN_0800ddcc ==== */

undefined4 FUN_0800ddcc(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_08003208();
  FUN_0800907c(param_1);
  FUN_08003210(uVar1);
  FUN_0800d6e6(param_1);
  return 0;
}



/* ==== 0800ddec FUN_0800ddec ==== */

void FUN_0800ddec(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6)

{
  FUN_0800d738(param_1,9,param_2,param_4,param_4);
  FUN_08009040(param_1,param_3,param_4,param_5,param_6);
  return;
}



/* ==== 0800de14 FUN_0800de14 ==== */

/* WARNING: Removing unreachable block (ram,0x0800de9a) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

longlong FUN_0800de14(int param_1,int *param_2,undefined4 param_3,undefined4 param_4)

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
  FUN_0800907c(param_1);
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
  FUN_08003210(local_20[1]);
  iVar2 = FUN_0800dcd4();
  *(int *)(param_1 + 0x28) = iVar2 + *(int *)(param_1 + 0x24);
  local_20[1] = (int *)FUN_08003208();
  local_20[0] = &DAT_200008a0;
  bVar1 = false;
  while (!bVar1) {
    while ((local_20[0] != DAT_200008a4 &&
           ((*(int *)(*local_20[0] + 0x14) == *(int *)(param_1 + 0x28) ||
            (0x7ffffffe < (uint)(*(int *)(*local_20[0] + 0x14) - *(int *)(param_1 + 0x28))))))) {
      local_20[0] = (int *)*local_20[0];
    }
    bVar1 = true;
  }
  uVar3 = DAT_200008a8 + 1;
  DAT_200008a8 = uVar3;
  FUN_0800d66a(local_20[0],param_1 + 0x14);
  uVar4 = 2;
  for (; (uVar4 < 2 && ((uVar3 & 3) == 0)); uVar3 = uVar3 >> 2) {
    FUN_0800d66a(local_20[1 - uVar4],(1 - uVar4) * 8 + param_1 + 0x14);
    uVar4 = uVar4 + 1;
  }
  *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) | 1;
  FUN_08003210(local_20[1]);
  return ZEXT48(local_20[0]) << 0x20;
}



/* ==== 0800df1c FUN_0800df1c ==== */

int FUN_0800df1c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((*(byte *)(param_1 + 9) & 1) == 0) {
    iVar1 = (*(byte *)(param_1 + 9) & 1) - 1;
  }
  else {
    uVar2 = FUN_08003208();
    FUN_0800907c(param_1);
    FUN_08003210(uVar2);
    *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) & 0xfe;
    iVar1 = 0;
  }
  return iVar1;
}



/* ==== 0800df4c FUN_0800df4c ==== */

void FUN_0800df4c(void)

{
  return;
}



/* ==== 0800df50 FUN_0800df50 ==== */

void FUN_0800df50(void)

{
  DAT_200006cc = DAT_200006cc + 1;
  return;
}



/* ==== 0800df60 FUN_0800df60 ==== */

void FUN_0800df60(void)

{
  DAT_200006d0 = DAT_200006d0 + 1;
  return;
}



/* ==== 0800df70 FUN_0800df70 ==== */

void FUN_0800df70(void)

{
  FUN_08003e48();
  FUN_08003e60(0xf0,0x20);
  return;
}



/* ==== 0800df80 vec23_0800df80 ==== */

void vec23_0800df80(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = FUN_08006ea0(0x17);
  cVar2 = FUN_08006ea0(0x37);
  if (cVar1 != '\0') {
    if ((DAT_40044f5e & 0x10) != 0) {
      DAT_40044f5e = DAT_40044f5e & 0xef;
      FUN_08006a40(0x17);
      FUN_0800df4c();
    }
    if ((DAT_40044f5e & 8) != 0) {
      DAT_40044f5e = DAT_40044f5e & 0xf7;
      FUN_08006a40(0x17);
      FUN_0800df50();
    }
  }
  if (cVar2 != '\0') {
    FUN_08006a40(0x37);
    FUN_0800df60();
  }
  return;
}



/* ==== 0800dff8 FUN_0800dff8 ==== */

void FUN_0800dff8(void)

{
  DAT_2000058d = DAT_20001f88;
  DAT_2000058e = (char)((int)(uint)DAT_20001f89 >> 4) * '\n' + (DAT_20001f89 & 0xf);
  DAT_2000058f = (char)((int)(uint)DAT_20001f8a >> 4) * '\n' + (DAT_20001f8a & 0xf);
  DAT_20000590 = (char)((int)(uint)DAT_20001f8b >> 4) * '\n' + (DAT_20001f8b & 0xf);
  DAT_20000591 = (char)((int)(uint)DAT_20001f8c >> 4) * '\n' + (DAT_20001f8c & 0xf);
  DAT_20000592 = (char)((int)(uint)DAT_20001f8d >> 4) * '\n' + (DAT_20001f8d & 0xf);
  DAT_20000593 = (char)((int)(uint)DAT_20001f8e >> 4) * '\n' + (DAT_20001f8e & 0xf);
  DAT_20000594 = (char)((int)(uint)DAT_20001f8f >> 4) * '\n' + (DAT_20001f8f & 0xf);
  return;
}



/* ==== 0800e0b4 FUN_0800e0b4 ==== */

void FUN_0800e0b4(void)

{
  FUN_08003e20();
  return;
}



/* ==== 0800e0bc FUN_0800e0bc ==== */

void FUN_0800e0bc(void)

{
  FUN_08003e48();
  FUN_08003e60(0xf0,0x20);
  return;
}



/* ==== 0800e0cc FUN_0800e0cc ==== */

void FUN_0800e0cc(void)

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



/* ==== 0800e1b8 FUN_0800e1b8 ==== */

undefined4 FUN_0800e1b8(void)

{
  return 0;
}



/* ==== 0800e1bc FUN_0800e1bc ==== */

undefined4 FUN_0800e1bc(void)

{
  return 0;
}



/* ==== 0800e1c8 FUN_0800e1c8 ==== */

undefined4 FUN_0800e1c8(void)

{
  FUN_08003208();
  FUN_0800d5a0();
  FUN_0800d8cc();
  FUN_0800d984();
  FUN_0800d908();
  FUN_0800d4cc();
  FUN_0800d9a0();
  FUN_0800daac();
  FUN_0800d954();
  return 0;
}



/* ==== 0800e1f4 FUN_0800e1f4 ==== */

void FUN_0800e1f4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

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
    iVar4 = FUN_080077f4(sVar2);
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
    iVar4 = FUN_080077f4((uStack_18 >> 0x18) + 2000);
    if ((iVar4 == 0) || (uVar5 != 1)) {
      if (uVar3 < (byte)(&DAT_080101e4)[uVar5]) break;
      uVar3 = uVar3 - (byte)(&DAT_080101e4)[uVar5];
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



/* ==== 0800e2f8 FUN_0800e2f8 ==== */

void FUN_0800e2f8(uint param_1)

{
  if (param_1 < 0x1441c) {
    param_1 = 0x1441c;
  }
  if (0x15950 < param_1) {
    FUN_0800cb38(0);
    FUN_080092cc(DAT_20002008,(uint)DAT_2000200a * 0x19,0x28,5000,CONCAT11(DAT_200020ef,DAT_200020ee),(uint)DAT_20002006 * 0x19);
    FUN_08009728((uint)CONCAT11(DAT_20002069,DAT_20002068) * 10,(uint)CONCAT11(DAT_2000206b,DAT_2000206a) * 10);
    DAT_2000187e = 1;
    FUN_0800d308();
    param_1 = 0x1441c;
    DAT_2000187f = 1;
  }
  DAT_20000520 = param_1;
  return;
}



/* ==== 0800e3a0 FUN_0800e3a0 ==== */

uint FUN_0800e3a0(uint param_1,uint param_2,undefined4 param_3,undefined4 param_4)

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



/* ==== 0800e428 FUN_0800e428 ==== */

undefined8 FUN_0800e428(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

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



/* ==== 0800e4b4 FUN_0800e4b4 ==== */

void FUN_0800e4b4(void)

{
  return;
}



/* ==== 0800e4b8 FUN_0800e4b8 ==== */

void FUN_0800e4b8(void)

{
  DAT_200007a4 = 0;
  return;
}



/* ==== 0800e4c4 FUN_0800e4c4 ==== */

void FUN_0800e4c4(void)

{
  DAT_200007ac = 0;
  return;
}



/* ==== 0800e4d0 vec14_0800e4d0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void vec14_0800e4d0(void)

{
  char local_c;
  
  local_c = (char)(_DAT_40041402 & 1);
  _DAT_40041406 = _DAT_40041402 & 1;
  if (local_c == '\x01') {
    FUN_0800e4b4(_DAT_40041402 & 1);
  }
  else if ((DAT_200007b2 == 0) && (DAT_200007aa < 2)) {
    if (DAT_200007aa == 1) {
      do {
      } while ((_DAT_40041402 & 0x20) == 0);
      if (DAT_200007a4 != (undefined1 *)0x0) {
        *DAT_200007a4 = DAT_40041512;
        DAT_200007aa = DAT_200007aa - 1;
      }
      FUN_0800e4b8();
    }
    if (DAT_200007ac != (undefined1 *)0x0) {
      if (((_DAT_4004140a & 0x4000) == 0) || ((_DAT_4004140e & 0x4000) == 0)) {
        do {
        } while ((_DAT_40041402 & 0x40) != 0);
      }
      FUN_0800e4c4();
    }
  }
  else {
    if (DAT_200007a4 != (undefined1 *)0x0) {
      *DAT_200007a4 = DAT_40041512;
      DAT_200007a4 = DAT_200007a4 + 1;
      DAT_200007aa = DAT_200007aa - 1;
    }
    if (DAT_200007ac == (undefined1 *)0x0) {
      if ((_DAT_4004140a & 0x4000) == 0) {
        DAT_40041512 = 0xff;
      }
    }
    else {
      DAT_40041512 = *DAT_200007ac;
      DAT_200007ac = DAT_200007ac + 1;
      DAT_200007b2 = DAT_200007b2 + -1;
    }
  }
  FUN_08006ac8(0xe);
  return;
}



/* ==== 0800e604 FUN_0800e604 ==== */

void FUN_0800e604(void)

{
  undefined4 local_8;
  
  local_8 = 0xff;
  FUN_0800c324(8,&local_8,1);
  return;
}



/* ==== 0800e616 FUN_0800e616 ==== */

void FUN_0800e616(short param_1)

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



/* ==== 0800e62c FUN_0800e62c ==== */

void FUN_0800e62c(void)

{
  undefined4 local_8;
  
  local_8 = 0xff;
  FUN_0800c324(8,&local_8,1);
  return;
}



/* ==== 0800e640 FUN_0800e640 ==== */

int FUN_0800e640(int param_1)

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



/* ==== 0800e714 vec8_0800e714 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 vec8_0800e714(void)

{
  FUN_08006ac8(8);
  _DAT_40041006 = _DAT_40041002 & 7;
  (&DAT_20002a1e)[DAT_200007e8 & 0x1ff] = DAT_40041112;
  DAT_200007e8 = DAT_200007e8 + 1;
  return DAT_200006e0;
}



/* ==== 0800e76c vec7_0800e76c ==== */

void vec7_0800e76c(void)

{
  FUN_08006ac8(7);
  return;
}



/* ==== 0800e778 vec11_0800e778 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 vec11_0800e778(void)

{
  FUN_08006ac8(0xb);
  _DAT_40041206 = _DAT_40041202 & 7;
  (&DAT_20002c1e)[DAT_200007ea & 0x1ff] = DAT_40041312;
  DAT_200007ea = DAT_200007ea + 1;
  return DAT_20000738;
}



/* ==== 0800e7d0 vec10_0800e7d0 ==== */

/* WARNING: Removing unreachable block (ram,0x0800e7f0) */
/* WARNING: Removing unreachable block (ram,0x0800e7f4) */
/* WARNING: Removing unreachable block (ram,0x0800e80c) */

void vec10_0800e7d0(void)

{
  char cVar1;
  
  cVar1 = DAT_40006028;
  if (cVar1 != '\0') {
    FUN_08006ac8(10);
  }
  return;
}



/* ==== 0800e824 FUN_0800e824 ==== */

void FUN_0800e824(void)

{
  FUN_08008614();
  FUN_080083f8();
  return;
}



/* ==== 0800e830 FUN_0800e830 ==== */

void FUN_0800e830(void)

{
  FUN_08008e60(0x1c200);
  FUN_08008e3c(0x2580);
  return;
}



/* ==== 0800e844 FUN_0800e844 ==== */

void FUN_0800e844(void)

{
  ushort uVar1;
  
  uVar1 = FUN_0800343a(DAT_200005d4,10);
  if (DAT_2000204a == '\0') {
    DAT_2000180d = DAT_2000180d & 0xfb;
    DAT_2000181b = DAT_2000181b & 0xfb;
  }
  else if (CONCAT11(DAT_2000204f,DAT_2000204e) < uVar1) {
    if (DAT_20001be2 < DAT_20002052) {
      DAT_20001be2 = DAT_20001be2 + 2;
    }
    else {
      DAT_2000180d = (DAT_2000180d & 0xfb) + 4;
    }
    if (DAT_20001be0 < DAT_20002052) {
      DAT_20001be0 = DAT_20001be0 + 2;
    }
    else {
      DAT_2000181b = (DAT_2000181b & 0xfb) + 4;
    }
  }
  else if (CONCAT11(DAT_2000204d,DAT_2000204c) < uVar1) {
    if (DAT_20001be0 < DAT_20002052) {
      DAT_20001be0 = DAT_20001be0 + 2;
    }
    else {
      DAT_2000181b = (DAT_2000181b & 0xfb) + 4;
    }
  }
  else if (uVar1 <= CONCAT11(DAT_20002051,DAT_20002050)) {
    DAT_20001be2 = 0;
    DAT_20001be0 = 0;
    DAT_2000180d = DAT_2000180d & 0xfb;
    DAT_2000181b = DAT_2000181b & 0xfb;
  }
  if ((DAT_20002040 == '\0') || (9 < DAT_20001bf8)) {
    DAT_2000180d = DAT_2000180d & 0xf7;
    DAT_2000181b = DAT_2000181b & 0xf7;
  }
  else if (uVar1 < CONCAT11(DAT_20002045,DAT_20002044)) {
    if (DAT_20001be6 < DAT_20002048) {
      DAT_20001be6 = DAT_20001be6 + 2;
    }
    else {
      DAT_2000180d = (DAT_2000180d & 0xf7) + 8;
    }
    if (DAT_20001be4 < DAT_20002048) {
      DAT_20001be4 = DAT_20001be4 + 2;
    }
    else {
      DAT_2000181b = (DAT_2000181b & 0xf7) + 8;
    }
  }
  else if (uVar1 < CONCAT11(DAT_20002043,DAT_20002042)) {
    if (DAT_20001be4 < DAT_20002048) {
      DAT_20001be4 = DAT_20001be4 + 2;
    }
    else {
      DAT_2000181b = (DAT_2000181b & 0xf7) + 8;
    }
  }
  else if (CONCAT11(DAT_20002047,DAT_20002046) <= uVar1) {
    DAT_20001be6 = 0;
    DAT_20001be4 = 0;
    DAT_2000180d = DAT_2000180d & 0xf7;
    DAT_2000181b = DAT_2000181b & 0xf7;
  }
  return;
}



/* ==== 0800ea54 FUN_0800ea54 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800ea54(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0;
  uVar3 = 0xffff;
  for (uVar1 = 0; uVar1 < 4; uVar1 = uVar1 + 1 & 0xff) {
    if (uVar2 < *(ushort *)(&DAT_200017cb + uVar1 * 2)) {
      uVar2 = (uint)*(ushort *)(&DAT_200017cb + uVar1 * 2);
    }
    if (*(ushort *)(&DAT_200017cb + uVar1 * 2) < uVar3) {
      uVar3 = (uint)*(ushort *)(&DAT_200017cb + uVar1 * 2);
    }
  }
  DAT_2000181d = (char)uVar2;
  DAT_2000181e = (char)(uVar2 >> 8);
  DAT_2000181f = (char)uVar3;
  DAT_20001820 = (char)(uVar3 >> 8);
  if ((DAT_20001bf8 < 0xb) || (0 < (int)((int)((uint)DAT_20001827 << 0x18) >> 0x10 | (uint)DAT_20001826))) {
    if (DAT_20002022 == '\0') {
      DAT_2000180e = DAT_2000180e & 0xfd;
      DAT_2000181c = DAT_2000181c & 0xfd;
      DAT_20001c00 = 0;
    }
    else if (CONCAT11(DAT_2000202d,DAT_2000202c) < uVar2) {
      if (DAT_20001c00 < 0x31) {
        if (DAT_20001c00 < 0x19) {
          DAT_20001c00 = DAT_20001c00 + 1;
        }
        else {
          DAT_20001c00 = DAT_20001c00 + 1;
          DAT_2000181c = (DAT_2000181c & 0xfd) + 2;
        }
      }
      else {
        DAT_2000180e = (DAT_2000180e & 0xfd) + 2;
        DAT_2000181c = (DAT_2000181c & 0xfd) + 2;
      }
    }
    else if (CONCAT11(DAT_2000202b,DAT_2000202a) < uVar2) {
      if (DAT_20001c00 < 0x1a) {
        if (DAT_20001c00 < 0x19) {
          DAT_20001c00 = DAT_20001c00 + 1;
        }
        else {
          DAT_2000181c = (DAT_2000181c & 0xfd) + 2;
        }
      }
      else {
        DAT_20001c00 = DAT_20001c00 - 1;
        DAT_2000181c = (DAT_2000181c & 0xfd) + 2;
      }
    }
    else if (uVar2 <= CONCAT11(DAT_2000202f,DAT_2000202e)) {
      DAT_2000180e = DAT_2000180e & 0xfd;
      DAT_2000181c = DAT_2000181c & 0xfd;
      DAT_20001c00 = 0;
    }
    if (DAT_20002014 == '\0') {
      DAT_2000180e = DAT_2000180e & 0xf7;
      DAT_2000181c = DAT_2000181c & 0xf7;
      DAT_20001bfe = 0;
    }
    else if (uVar3 < CONCAT11(DAT_2000201f,DAT_2000201e)) {
      if (DAT_20001bfe < 0x31) {
        if (DAT_20001bfe < 0x19) {
          DAT_20001bfe = DAT_20001bfe + 1;
        }
        else {
          DAT_20001bfe = DAT_20001bfe + 1;
          DAT_2000181c = (DAT_2000181c & 0xf7) + 8;
        }
      }
      else {
        DAT_2000180e = (DAT_2000180e & 0xf7) + 8;
        DAT_2000181c = (DAT_2000181c & 0xf7) + 8;
      }
    }
    else if (uVar3 < CONCAT11(DAT_2000201d,DAT_2000201c)) {
      if (DAT_20001bfe < 0x1a) {
        if (DAT_20001bfe < 0x19) {
          DAT_20001bfe = DAT_20001bfe + 1;
        }
        else {
          DAT_2000181c = (DAT_2000181c & 0xf7) + 8;
        }
      }
      else {
        DAT_20001bfe = DAT_20001bfe - 1;
      }
    }
    else if (CONCAT11(DAT_20002021,DAT_20002020) <= uVar3) {
      DAT_2000180e = DAT_2000180e & 0xf7;
      DAT_2000181c = DAT_2000181c & 0xf7;
      DAT_20001bfe = 0;
    }
  }
  else {
    if (DAT_20002022 == '\0') {
      DAT_2000180e = DAT_2000180e & 0xfe;
      DAT_2000181c = DAT_2000181c & 0xfe;
      DAT_20001bfc = 0;
    }
    else if (CONCAT11(DAT_20002027,DAT_20002026) < uVar2) {
      if (DAT_20001bfc < 0x31) {
        if (DAT_20001bfc < 0x19) {
          DAT_20001bfc = DAT_20001bfc + 1;
        }
        else {
          DAT_20001bfc = DAT_20001bfc + 1;
          DAT_2000181c = (DAT_2000181c & 0xfe) + 1;
        }
      }
      else {
        DAT_2000180e = (DAT_2000180e & 0xfe) + 1;
        DAT_2000181c = (DAT_2000181c & 0xfe) + 1;
      }
    }
    else if (CONCAT11(DAT_20002025,DAT_20002024) < uVar2) {
      if (DAT_20001bfc < 0x1a) {
        if (DAT_20001bfc < 0x19) {
          DAT_20001bfc = DAT_20001bfc + 1;
        }
        else {
          DAT_2000181c = (DAT_2000181c & 0xfe) + 1;
        }
      }
      else {
        DAT_20001bfc = DAT_20001bfc - 1;
        DAT_2000181c = (DAT_2000181c & 0xfe) + 1;
      }
    }
    else if (uVar2 <= CONCAT11(DAT_20002029,DAT_20002028)) {
      DAT_2000180e = DAT_2000180e & 0xfe;
      DAT_2000181c = DAT_2000181c & 0xfe;
      DAT_20001bfc = 0;
    }
    if (DAT_20002014 == '\0') {
      DAT_2000180e = DAT_2000180e & 0xfb;
      DAT_2000181c = DAT_2000181c & 0xfb;
      DAT_20001bfa = 0;
    }
    else if (uVar3 < _DAT_20002018) {
      if (DAT_20001bfa < 0x31) {
        if (DAT_20001bfa < 0x19) {
          DAT_20001bfa = DAT_20001bfa + 1;
        }
        else {
          DAT_20001bfa = DAT_20001bfa + 1;
          DAT_2000181c = (DAT_2000181c & 0xfb) + 4;
        }
      }
      else {
        DAT_2000180e = (DAT_2000180e & 0xfb) + 4;
        DAT_2000181c = (DAT_2000181c & 0xfb) + 4;
      }
    }
    else if (uVar3 < _DAT_20002016) {
      if (DAT_20001bfa < 0x1a) {
        if (DAT_20001bfa < 0x19) {
          DAT_20001bfa = DAT_20001bfa + 1;
        }
        else {
          DAT_2000181c = (DAT_2000181c & 0xfb) + 4;
        }
      }
      else {
        DAT_20001bfa = DAT_20001bfa - 1;
        DAT_2000181c = (DAT_2000181c & 0xfb) + 4;
      }
    }
    else if (_DAT_2000201a <= uVar3) {
      DAT_2000180e = DAT_2000180e & 0xfb;
      DAT_2000181c = DAT_2000181c & 0xfb;
      DAT_20001bfa = 0;
    }
  }
  return 0;
}



/* ==== 0800efb8 FUN_0800efb8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0800efb8(void)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  
  if (DAT_2000205e == '\0') {
    DAT_2000180d = DAT_2000180d & 0xfe;
    DAT_2000181b = DAT_2000181b & 0xfe;
  }
  else {
    uVar1 = FUN_0800344e(DAT_200005ce,10);
    if (CONCAT11(DAT_20002063,DAT_20002062) < uVar1) {
      if (DAT_20001bda < DAT_20002066) {
        DAT_20001bda = DAT_20001bda + 2;
      }
      else {
        DAT_2000180d = (DAT_2000180d & 0xfe) + 1;
      }
      if (DAT_20001bd8 < DAT_20002066) {
        DAT_20001bd8 = DAT_20001bd8 + 2;
      }
      else {
        DAT_2000181b = (DAT_2000181b & 0xfe) + 1;
      }
    }
    else if (CONCAT11(DAT_20002061,DAT_20002060) < uVar1) {
      if (DAT_20001bd8 < DAT_20002066) {
        DAT_20001bd8 = DAT_20001bd8 + 2;
      }
      else {
        DAT_2000181b = (DAT_2000181b & 0xfe) + 1;
      }
    }
    else if (uVar1 <= CONCAT11(DAT_20002065,DAT_20002064)) {
      DAT_20001bda = 0;
      DAT_20001bd8 = 0;
      DAT_2000180d = DAT_2000180d & 0xfe;
      DAT_2000181b = DAT_2000181b & 0xfe;
    }
  }
  if ((DAT_20002054 == '\0') || (9 < DAT_20001bf8)) {
    DAT_2000180d = DAT_2000180d & 0xfd;
    DAT_2000181b = DAT_2000181b & 0xfd;
  }
  else {
    uVar1 = FUN_0800344e(DAT_200005d0,10);
    if (uVar1 < _DAT_20002058) {
      if (DAT_20001bde < DAT_2000205c) {
        DAT_20001bde = DAT_20001bde + 2;
      }
      else {
        DAT_2000180d = (DAT_2000180d & 0xfd) + 2;
      }
      if (DAT_20001bdc < DAT_2000205c) {
        DAT_20001bdc = DAT_20001bdc + 2;
      }
      else {
        DAT_2000181b = (DAT_2000181b & 0xfd) + 2;
      }
    }
    else if (uVar1 < _DAT_20002056) {
      if (DAT_20001bdc < DAT_2000205c) {
        DAT_20001bdc = DAT_20001bdc + 2;
      }
      else {
        DAT_2000181b = (DAT_2000181b & 0xfd) + 2;
      }
    }
    else if (_DAT_2000205a <= uVar1) {
      DAT_20001bde = 0;
      DAT_20001bdc = 0;
      DAT_2000180d = DAT_2000180d & 0xfd;
      DAT_2000181b = DAT_2000181b & 0xfd;
    }
  }
  if (DAT_200005d0 + 5000 < (uint)DAT_200005ce) {
    if (DAT_20001bee < 100) {
      DAT_20001bee = DAT_20001bee + 1;
    }
    else {
      DAT_2000181b = (DAT_2000181b & 0xbf) + 0x40;
    }
  }
  else if ((uint)DAT_200005ce < DAT_200005d0 + 0x9c4) {
    if (DAT_20001bee == 0) {
      DAT_2000181b = DAT_2000181b & 0xbf;
    }
    else {
      DAT_20001bee = DAT_20001bee - 1;
    }
  }
  if ((DAT_2000181b & 1) == 0) {
    if ((DAT_2000181b & 3) >> 1 == 0) {
      for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
        (&DAT_200017ee)[uVar3] = 0;
      }
    }
    else {
      for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
        uVar2 = FUN_0800343a((&DAT_200024c0)[uVar3],10);
        if (uVar2 < _DAT_20002056) {
          (&DAT_200017ee)[uVar3] = 1;
        }
        else {
          (&DAT_200017ee)[uVar3] = 0;
        }
      }
    }
  }
  else {
    for (uVar3 = 0; uVar3 < 0x14; uVar3 = uVar3 + 1 & 0xff) {
      uVar2 = FUN_0800343a((&DAT_200024c0)[uVar3],10);
      if (CONCAT11(DAT_20002061,DAT_20002060) < uVar2) {
        (&DAT_200017ee)[uVar3] = 2;
      }
      else {
        (&DAT_200017ee)[uVar3] = 0;
      }
    }
  }
  return;
}



/* ==== 0800f2f0 FUN_0800f2f0 ==== */

void FUN_0800f2f0(void)

{
  DAT_2000180d = 0;
  DAT_2000180e = 0;
  DAT_20001811 = 0;
  DAT_2000181b = 0;
  DAT_2000181c = 0;
  DAT_20001bde = 0;
  DAT_20001bdc = 0;
  DAT_20001be6 = 0;
  DAT_20001be4 = 0;
  DAT_20001bf0 = 0;
  return;
}



/* ==== 0800f31c FUN_0800f31c ==== */

void FUN_0800f31c(void)

{
  DAT_2000180d = DAT_2000180d & 0xc0;
  DAT_2000180e = 0;
  DAT_20001811 = 0;
  DAT_2000181b = 0;
  DAT_2000181c = 0;
  DAT_20001bde = 0;
  DAT_20001bdc = 0;
  DAT_20001be6 = 0;
  DAT_20001be4 = 0;
  DAT_20001bf0 = 0;
  return;
}



/* ==== 0800f350 FUN_0800f350 ==== */

void FUN_0800f350(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  uVar1 = (uint)CONCAT11(DAT_2000206d,DAT_2000206c) * 10;
  if (uVar1 < 0x1473c) {
    uVar1 = 0x1473c;
  }
  uVar2 = FUN_080033a2(&DAT_20002214);
  if (uVar1 - 800 < uVar2) {
    FUN_080033c4(uVar1 - 800,&DAT_20002214);
  }
  uVar2 = FUN_080033a2(&DAT_20002214);
  if (uVar2 < 0x1441c) {
    FUN_080033c4(0x1441c,&DAT_20002214);
  }
  if ((DAT_200005d8 < 1) || (499 < DAT_200005d8)) {
    DAT_20001bea = 0;
  }
  else if ((DAT_20000520 + 800 < DAT_20000304) && (DAT_20000520 < uVar1 - 800)) {
    if (DAT_20001bea < 100) {
      DAT_20001bea = DAT_20001bea + 1;
    }
    else {
      DAT_20000520 = DAT_20000520 + 1;
      iVar3 = FUN_080033a2(&DAT_20002214);
      if (iVar3 + 100U < DAT_20000520) {
        FUN_080033c4(DAT_20000520,&DAT_20002214);
        DAT_2000187f = 1;
      }
    }
  }
  else {
    DAT_20001bea = 0;
  }
  if ((DAT_20000304 < uVar1) || (DAT_200002d0 < 999)) {
    DAT_20001be8 = 0;
    DAT_2000180e = DAT_2000180e & 0x7f;
  }
  else if (DAT_20001be8 < 600) {
    DAT_20001be8 = DAT_20001be8 + 2;
  }
  else {
    DAT_2000180e = (DAT_2000180e & 0x7f) + 0x80;
  }
  if ((DAT_200002d0 < 100) && (DAT_20001bf8 < 10)) {
    if (DAT_20001bec < 600) {
      DAT_20001bec = DAT_20001bec + 2;
    }
    else {
      DAT_2000181c = (DAT_2000181c & 0x7f) + 0x80;
    }
  }
  else {
    DAT_20001bec = 0;
    DAT_2000181c = DAT_2000181c & 0x7f;
  }
  return;
}



/* ==== 0800f4f4 FUN_0800f4f4 ==== */

undefined4 FUN_0800f4f4(void)

{
  undefined4 uVar1;
  
  if ((DAT_2000180d & 0xf0) == 0) {
    if ((DAT_2000181b & 0x30) == 0) {
      if ((DAT_2000180d & 5) == 0) {
        if ((DAT_2000181b & 5) == 0) {
          if ((DAT_2000180d & 10) == 0) {
            if ((DAT_2000181b & 10) == 0) {
              if ((DAT_2000180e & 0x33) == 0) {
                if ((DAT_2000181c & 0x53) == 0) {
                  if ((DAT_2000180e & 0x4c) == 0) {
                    if ((DAT_2000181c & 0x2c) == 0) {
                      if ((DAT_20001811 & 0x20) == 0) {
                        DAT_20001bf4 = ((uint)DAT_2000180d << 8 | DAT_2000180e & 0x7f) << 8 | (uint)DAT_20001811;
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



/* ==== 0800f5dc FUN_0800f5dc ==== */

undefined4 FUN_0800f5dc(void)

{
  ushort uVar1;
  
  uVar1 = CONCAT11(DAT_200017d8,DAT_200017d7);
  if (DAT_2000200c == '\0') {
    DAT_2000180e = DAT_2000180e & 0xef;
    DAT_2000181c = DAT_2000181c & 0xbf;
    DAT_20001c02 = 0;
  }
  else if (CONCAT11(DAT_20002011,DAT_20002010) < uVar1) {
    if (DAT_20001c02 < 0x31) {
      if (DAT_20001c02 < 0x19) {
        DAT_20001c02 = DAT_20001c02 + 1;
      }
      else {
        DAT_20001c02 = DAT_20001c02 + 1;
        DAT_2000181c = (DAT_2000181c & 0xbf) + 0x40;
      }
    }
    else {
      DAT_2000180e = (DAT_2000180e & 0xef) + 0x10;
      DAT_2000181c = (DAT_2000181c & 0xbf) + 0x40;
    }
  }
  else if (CONCAT11(DAT_2000200f,DAT_2000200e) < uVar1) {
    if (DAT_20001c02 < 0x1a) {
      if (DAT_20001c02 < 0x19) {
        DAT_20001c02 = DAT_20001c02 + 1;
      }
      else {
        DAT_2000181c = (DAT_2000181c & 0xbf) + 0x40;
      }
    }
    else {
      DAT_20001c02 = DAT_20001c02 - 1;
      DAT_2000181c = (DAT_2000181c & 0xbf) + 0x40;
    }
  }
  else if (uVar1 <= CONCAT11(DAT_20002013,DAT_20002012)) {
    DAT_2000180e = DAT_2000180e & 0xef;
    DAT_2000181c = DAT_2000181c & 0xbf;
    DAT_20001c02 = 0;
  }
  return 0;
}



/* ==== 0800f730 FUN_0800f730 ==== */

undefined4 FUN_0800f730(void)

{
  short sVar1;
  int iVar2;
  
  iVar2 = FUN_08009fe0();
  if (iVar2 == 0) {
    DAT_2000180d = DAT_2000180d & 0x7f;
  }
  else {
    DAT_2000180d = (DAT_2000180d & 0x7f) + 0x80;
  }
  iVar2 = FUN_08009f88();
  if (iVar2 == 0) {
    DAT_2000180d = DAT_2000180d & 0xbf;
  }
  else {
    DAT_2000180d = (DAT_2000180d & 0xbf) + 0x40;
  }
  iVar2 = FUN_08009f70();
  DAT_20000561 = iVar2 != 0;
  if (DAT_20002030 == '\0') {
    DAT_2000180d = DAT_2000180d & 0xdf;
    DAT_2000181b = DAT_2000181b & 0xdf;
  }
  else {
    sVar1 = FUN_0800344e(-DAT_200005d8,10);
    iVar2 = (int)sVar1;
    if ((int)((uint)CONCAT11(DAT_20002035,DAT_20002034) * 100) < iVar2) {
      if (DAT_20001bce < DAT_20002036) {
        DAT_20001bce = DAT_20001bce + 2;
      }
      else {
        DAT_2000180d = (DAT_2000180d & 0xdf) + 0x20;
      }
      if (DAT_20001bcc < DAT_20002036) {
        DAT_20001bcc = DAT_20001bcc + 2;
      }
      else {
        DAT_2000181b = (DAT_2000181b & 0xdf) + 0x20;
      }
      DAT_20001bd0 = 0;
    }
    else if ((int)((uint)CONCAT11(DAT_20002033,DAT_20002032) * 100) < iVar2) {
      if (DAT_20001bcc < DAT_20002036) {
        DAT_20001bcc = DAT_20001bcc + 2;
      }
      else {
        DAT_2000181b = (DAT_2000181b & 0xdf) + 0x20;
      }
      DAT_20001bd0 = 0;
    }
    else if (iVar2 < 100) {
      DAT_20001bce = 0;
      DAT_20001bcc = 0;
      if (DAT_20001bd0 < 100) {
        DAT_20001bd0 = DAT_20001bd0 + 1;
      }
      else {
        DAT_2000181b = DAT_2000181b & 0xdf;
      }
    }
  }
  if (DAT_20002038 == '\0') {
    DAT_20000560 = '\0';
    DAT_2000181b = DAT_2000181b & 0xef;
  }
  else {
    sVar1 = FUN_0800344e(DAT_200005d8,10);
    iVar2 = (int)sVar1;
    if (0 < (int)((int)((uint)DAT_20001827 << 0x18) >> 0x10 | (uint)DAT_20001826)) {
      iVar2 = 0;
    }
    if ((int)((uint)CONCAT11(DAT_2000203d,DAT_2000203c) * 100) < iVar2) {
      if (DAT_20001bd6 < DAT_2000203e) {
        DAT_20001bd6 = DAT_20001bd6 + 2;
      }
      else {
        DAT_20000560 = '\x01';
      }
      if (DAT_20001bd4 < DAT_2000203e) {
        DAT_20001bd4 = DAT_20001bd4 + 2;
      }
      else {
        DAT_2000181b = (DAT_2000181b & 0xef) + 0x10;
      }
    }
    else if ((int)((uint)CONCAT11(DAT_2000203b,DAT_2000203a) * 100) < iVar2) {
      if (DAT_20001bd4 < DAT_2000203e) {
        DAT_20001bd4 = DAT_20001bd4 + 2;
      }
      else {
        DAT_2000181b = (DAT_2000181b & 0xef) + 0x10;
      }
    }
    else if (iVar2 < 100) {
      DAT_20001bd6 = 0;
      DAT_20001bd4 = 0;
      DAT_20000560 = '\0';
    }
  }
  if ((DAT_20000560 == '\0') && (DAT_20000561 == '\0')) {
    DAT_2000180d = DAT_2000180d & 0xef;
  }
  else {
    DAT_2000180d = (DAT_2000180d & 0xef) + 0x10;
  }
  return 0;
}



/* ==== 0800f9dc FUN_0800f9dc ==== */

undefined4 FUN_0800f9dc(void)

{
  int iVar1;
  
  if (CONCAT11(DAT_20001824,DAT_20001823) < 0x3d4) {
    if (CONCAT11(DAT_20001824,DAT_20001823) < 0x3d4) {
      if (DAT_20001bf0 == 0) {
        DAT_2000181b = DAT_2000181b & 0x7f;
      }
      else {
        DAT_20001bf0 = DAT_20001bf0 - 1;
      }
    }
  }
  else if (DAT_20001bf0 < 0x960) {
    DAT_20001bf0 = DAT_20001bf0 + 1;
  }
  else {
    DAT_2000181b = (DAT_2000181b & 0x7f) + 0x80;
  }
  iVar1 = FUN_08009fa0();
  if (iVar1 == 0) {
    DAT_20001811 = DAT_20001811 & 0xdf;
  }
  else {
    DAT_20001811 = (DAT_20001811 & 0xdf) + 0x20;
  }
  return 0;
}



/* ==== 0800fa90 FUN_0800fa90 ==== */

undefined4 FUN_0800fa90(void)

{
  ushort uVar1;
  
  uVar1 = CONCAT11(DAT_200017da,DAT_200017d9);
  if (DAT_20001ff8 == '\0') {
    DAT_20001c06 = 0;
    DAT_2000181c = DAT_2000181c & 0xcf;
    DAT_2000180e = DAT_2000180e & 0x9f;
    DAT_20001c04 = 0;
  }
  else if (CONCAT11(DAT_20002003,DAT_20002002) < uVar1) {
    if (DAT_20001c06 < 0x31) {
      if (DAT_20001c06 < 0x19) {
        DAT_20001c06 = DAT_20001c06 + 1;
      }
      else {
        DAT_20001c06 = DAT_20001c06 + 1;
        DAT_2000181c = (DAT_2000181c & 0xef) + 0x10;
      }
    }
    else {
      DAT_2000180e = (DAT_2000180e & 0xdf) + 0x20;
      DAT_2000181c = (DAT_2000181c & 0xef) + 0x10;
    }
    DAT_20001c04 = 0;
    DAT_2000180e = DAT_2000180e & 0xbf;
    DAT_2000181c = DAT_2000181c & 0xdf;
  }
  else if (CONCAT11(DAT_20002001,DAT_20002000) < uVar1) {
    if (DAT_20001c06 < 0x1a) {
      if (DAT_20001c06 < 0x19) {
        DAT_20001c06 = DAT_20001c06 + 1;
      }
      else {
        DAT_2000181c = (DAT_2000181c & 0xef) + 0x10;
      }
    }
    else {
      DAT_20001c06 = DAT_20001c06 - 1;
      DAT_2000181c = (DAT_2000181c & 0xef) + 0x10;
    }
    DAT_20001c04 = 0;
    DAT_2000180e = DAT_2000180e & 0xbf;
    DAT_2000181c = DAT_2000181c & 0xdf;
  }
  else if (CONCAT11(DAT_20002005,DAT_20002004) < uVar1) {
    DAT_20001c04 = 0;
    DAT_2000180e = DAT_2000180e & 0xbf;
    DAT_2000181c = DAT_2000181c & 0xdf;
  }
  else if (CONCAT11(DAT_20001fff,DAT_20001ffe) < uVar1) {
    DAT_20001c06 = 0;
    DAT_20001c04 = 0;
    DAT_2000180e = DAT_2000180e & 0x9f;
    DAT_2000181c = DAT_2000181c & 0xcf;
  }
  else if (CONCAT11(DAT_20001ffb,DAT_20001ffa) < uVar1) {
    DAT_20001c06 = 0;
    DAT_2000180e = DAT_2000180e & 0xdf;
    DAT_2000181c = DAT_2000181c & 0xef;
  }
  else if (CONCAT11(DAT_20001ffd,DAT_20001ffc) < uVar1) {
    DAT_2000180e = DAT_2000180e & 0xdf;
    DAT_20001c06 = 0;
    if (DAT_20001c04 < 0x1a) {
      if (DAT_20001c04 < 0x19) {
        DAT_20001c04 = DAT_20001c04 + 1;
        DAT_2000181c = DAT_2000181c & 0xef;
      }
      else {
        DAT_2000181c = (DAT_2000181c & 0xcf) + 0x20;
      }
    }
    else {
      DAT_20001c04 = DAT_20001c04 - 1;
      DAT_2000181c = (DAT_2000181c & 0xcf) + 0x20;
    }
  }
  else {
    DAT_20001c06 = 0;
    if (DAT_20001c04 < 0x31) {
      if (DAT_20001c04 < 0x19) {
        DAT_20001c04 = DAT_20001c04 + 1;
        DAT_2000180e = DAT_2000180e & 0xdf;
        DAT_2000181c = DAT_2000181c & 0xef;
      }
      else {
        DAT_20001c04 = DAT_20001c04 + 1;
        DAT_2000180e = DAT_2000180e & 0xdf;
        DAT_2000181c = (DAT_2000181c & 0xcf) + 0x20;
      }
    }
    else {
      DAT_2000180e = (DAT_2000180e & 0x9f) + 0x40;
      DAT_2000181c = (DAT_2000181c & 0xcf) + 0x20;
    }
  }
  return 0;
}



/* ==== 0800fdfc FUN_0800fdfc ==== */

void FUN_0800fdfc(void)

{
  DAT_20001c08 = FUN_080090d8();
  DAT_20001c0a = 0x32 < DAT_20001c08;
  return;
}



/* ==== 0800fe28 FUN_0800fe28 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0800fe28(void)

{
  uint uVar1;
  int extraout_r1;
  int extraout_r1_00;
  
  FUN_0800f730();
  uVar1 = FUN_080033a2(&DAT_2000186e);
  if (0x1e < uVar1) {
    FUN_0800efb8();
  }
  FUN_0800e844();
  FUN_0800f350();
  FUN_0800ea54();
  FUN_0800f5dc();
  FUN_0800fa90();
  FUN_0800f9dc();
  if ((DAT_200005d8 < 0xc9) || (DAT_2000182d == '\0')) {
    if (DAT_20001bf8 != 0) {
      DAT_20001bf8 = DAT_20001bf8 - 1;
    }
  }
  else if (DAT_20001bf8 < 0x14) {
    DAT_20001bf8 = DAT_20001bf8 + 1;
  }
  if (_DAT_20001854 == 0) {
    DAT_20000562 = 0;
  }
  else {
    DAT_20000562 = DAT_20000562 + 1;
    if (DAT_20000562 < 1000) {
      FUN_0800344e(DAT_20000562,0xfa);
      if (extraout_r1 == 0x32) {
        FUN_0800ba10(0x50);
      }
    }
    else {
      FUN_0800344e(DAT_20000562,2000);
      if (extraout_r1_00 == 100) {
        FUN_0800ba10(0x50);
      }
    }
    if (DAT_20001bf4 != DAT_20000564) {
      DAT_20000562 = 0x14;
    }
  }
  DAT_20000564 = DAT_20001bf4;
  if (DAT_20001825 < 0x65) {
    if (DAT_20001825 < 0x50) {
      if (DAT_20001c0b < 0x32) {
        DAT_20001c0b = DAT_20001c0b + 1;
      }
      else {
        DAT_20001811 = (DAT_20001811 & 0xf7) + 8;
        DAT_20001c0a = 1;
      }
    }
  }
  else if (DAT_20001c0b != 0) {
    DAT_20001c0b = DAT_20001c0b - 1;
  }
  return 0;
}



/* ==== 0800ff80 vec-14_0800ff80 ==== */

void vec_14_0800ff80(void)

{
  DAT_2000084c = DAT_2000084c + 1;
  return;
}



/* ==== 0800ffca FUN_0800ffca ==== */

bool FUN_0800ffca(undefined4 *param_1)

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



/* ==== 08010018 FUN_08010018 ==== */

void FUN_08010018(undefined1 *param_1,uint param_2,undefined1 *param_3)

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



/* ==== 08010068 vec31_08010068 ==== */

/* WARNING: Removing unreachable block (ram,0x0801008a) */
/* WARNING: Removing unreachable block (ram,0x0801008e) */

void vec31_08010068(void)

{
  DAT_4000607c = 0;
  return;
}



/* ==== 080100aa FUN_080100aa ==== */

undefined4 FUN_080100aa(byte *param_1,uint param_2,undefined1 *param_3)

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
      FUN_08010018(param_1,param_2,param_3);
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
        FUN_0800ffca(uVar2 << 9);
        FUN_08010018(uVar2 << 9,0x200,local_228);
      }
      else {
        FUN_0800ffca(uVar2 << 9);
        FUN_0800ffca((uVar2 + 1) * 0x200);
        FUN_08010018(uVar2 << 9,0x400,local_228);
      }
    }
  }
  else {
    local_24 = 0x80;
  }
  return local_24;
}


