/* Automatic Ghidra output, not original source. Types, names and control flow may be wrong. */

/* ==== 08004138 FUN_08004138 ==== */

/* WARNING: Removing unreachable block (ram,0x0800414a) */
/* WARNING: Removing unreachable block (ram,0x0800415c) */

void FUN_08004138(void)

{
                    /* WARNING: Could not recover jumptable at 0x08004162. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x800416c)(&DAT_0800ad14,0x20000000,0x650);
  return;
}



/* ==== 080041e4 FUN_080041e4 ==== */

undefined8 FUN_080041e4(undefined4 param_1,undefined4 param_2)

{
  return CONCAT44(param_2,param_1);
}



/* ==== 080041e8 FUN_080041e8 ==== */

void FUN_080041e8(void)

{
  return;
}



/* ==== 080041ec FUN_080041ec ==== */

/* WARNING: Removing unreachable block (ram,0x0800414a) */
/* WARNING: Removing unreachable block (ram,0x0800415c) */

void FUN_080041ec(void)

{
  undefined4 uVar1;
  undefined4 extraout_r2;
  undefined8 uVar2;
  
  uVar1 = FUN_080046fc();
  FUN_080041e4(uVar1,extraout_r2);
  FUN_08008c44();
  uVar2 = FUN_08004746();
  FUN_080041e8();
  FUN_08004758((int)uVar2,(int)((ulonglong)uVar2 >> 0x20));
  FUN_0800658c();
  FUN_08004138();
  FUN_080041ec();
                    /* WARNING: Could not recover jumptable at 0x08004162. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x800416c)(&DAT_0800ad14,0x20000000,0x650);
  return;
}



/* ==== 0800420c Reset ==== */

/* WARNING: Removing unreachable block (ram,0x0800414a) */
/* WARNING: Removing unreachable block (ram,0x0800415c) */

void Reset(void)

{
  FUN_0800658c();
  FUN_08004138();
  FUN_080041ec();
                    /* WARNING: Could not recover jumptable at 0x08004162. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x800416c)(&DAT_0800ad14,0x20000000,0x650);
  return;
}



/* ==== 08004214 vec-14_08004214 ==== */

void vec_14_08004214(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08004218 vec-12_08004218 ==== */

void vec_12_08004218(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800421a vec-11_0800421a ==== */

void vec_11_0800421a(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800421c vec-10_0800421c ==== */

void vec_10_0800421c(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800421e vec-5_0800421e ==== */

void vec_5_0800421e(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08004220 vec-4_08004220 ==== */

void vec_4_08004220(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08004226 vec0_08004226 ==== */

void vec0_08004226(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08004228 FUN_08004228 ==== */

undefined8 FUN_08004228(void)

{
  return 0x2000556020004160;
}



/* ==== 0800424c FUN_0800424c ==== */

undefined4 FUN_0800424c(void)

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



/* ==== 08004254 FUN_08004254 ==== */

void FUN_08004254(uint param_1)

{
  bool bVar1;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    enableIRQinterrupts((param_1 & 1) == 1);
  }
  return;
}



/* ==== 0800427a FUN_0800427a ==== */

void FUN_0800427a(void)

{
  DAT_e000ed04 = 0x10000000;
  return;
}



/* ==== 08004284 FUN_08004284 ==== */

void FUN_08004284(void)

{
  DAT_e000ed04 = 0x10000000;
  return;
}



/* ==== 0800428e vec-2_0800428e ==== */

int vec_2_0800428e(void)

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
  
  disableIRQinterrupts();
  iVar2 = getProcessStackPointer();
  if (iVar2 != 0) {
    *(undefined4 *)(iVar2 + -0x20) = unaff_r4;
    *(undefined4 *)(iVar2 + -0x1c) = unaff_r5;
    *(undefined4 *)(iVar2 + -0x18) = unaff_r6;
    *(undefined4 *)(iVar2 + -0x14) = unaff_r7;
    *(undefined4 *)(iVar2 + -0x10) = unaff_r8;
    *(undefined4 *)(iVar2 + -0xc) = unaff_r9;
    *(undefined4 *)(iVar2 + -8) = unaff_r10;
    *(undefined4 *)(iVar2 + -4) = unaff_r11;
    *DAT_20000034 = iVar2 + -0x20;
  }
  FUN_08005d44();
  DAT_20000018 = DAT_20000019;
  DAT_20000034 = DAT_2000003c;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setProcessStackPointer(*DAT_2000003c + 0x20);
  }
  enableIRQinterrupts();
  return *DAT_2000003c + 0x20;
}



/* ==== 080042f8 FUN_080042f8 ==== */

undefined * FUN_080042f8(void)

{
  return &DAT_20004100;
}



/* ==== 08004320 FUN_08004320 ==== */

void FUN_08004320(short *param_1,int param_2,uint param_3)

{
  short *psVar1;
  short sVar2;
  short sVar3;
  byte bVar4;
  short sVar5;
  short sVar6;
  short *psVar7;
  short *psVar8;
  short *psVar9;
  short *psVar10;
  short *psVar11;
  short *psVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  uint uVar20;
  int iVar21;
  int iVar22;
  short *psVar23;
  
  uVar20 = 0;
  iVar14 = 0;
  do {
    psVar23 = (short *)(param_2 + (uVar20 >> 0x1a));
    iVar15 = (int)psVar23[0x20] + (int)psVar23[0x60];
    iVar16 = (int)psVar23[0x21] + (int)psVar23[0x61];
    iVar17 = iVar15 + psVar23[0x60] * -2;
    iVar18 = iVar16 + psVar23[0x61] * -2;
    sVar6 = (*psVar23 >> 2) + (psVar23[0x40] >> 2);
    sVar5 = (psVar23[1] >> 2) + (psVar23[0x41] >> 2);
    sVar3 = sVar6 + (short)(iVar15 >> 2);
    sVar2 = sVar5 + (short)(iVar16 >> 2);
    sVar6 = (sVar6 - (psVar23[0x40] >> 1)) + (short)(iVar18 >> 2);
    sVar5 = (sVar5 - (psVar23[0x41] >> 1)) - (short)(iVar17 >> 2);
    param_1[1] = sVar2;
    *param_1 = sVar3;
    param_1[3] = sVar5;
    param_1[2] = sVar6;
    param_1[5] = sVar2 - (short)(iVar16 >> 1);
    psVar23 = param_1 + 6;
    param_1[4] = sVar3 - (short)(iVar15 >> 1);
    param_1[7] = sVar5 + (short)(iVar17 >> 1);
    param_1 = param_1 + 8;
    *psVar23 = sVar6 - (short)(iVar18 >> 1);
    iVar14 = iVar14 + 1;
    bVar4 = (byte)iVar14;
    uVar20 = (uint)(byte)(((((((bVar4 & 1) << 1 | bVar4 >> 1 & 1) << 1 | bVar4 >> 2 & 1) << 1 | bVar4 >> 3 & 1) << 1 | bVar4 >> 4 & 1) << 1 |
                          bVar4 >> 5 & 1) << 2) << 0x18;
  } while (iVar14 != 0x10);
  iVar14 = 0x10;
  uVar20 = param_3 >> 4;
  psVar23 = &DAT_080044fe;
  do {
    psVar9 = (short *)((int)param_1 + iVar14 * 3 + param_3 * -4);
    uVar13 = uVar20 - 0x10000;
    while( true ) {
      iVar15 = uVar13 + iVar14 * 0x4000;
      do {
        iVar16 = iVar15;
        psVar10 = (short *)((int)psVar9 - iVar14);
        psVar7 = psVar23 + 2;
        iVar21 = ((int)psVar9[1] - (int)*psVar9) * (int)psVar23[1];
        iVar19 = (int)psVar9[1] * (int)*psVar23 + iVar21;
        iVar21 = (int)*psVar9 * ((int)*psVar23 + psVar23[1] * 2) + iVar21;
        psVar11 = (short *)((int)psVar10 - iVar14);
        psVar9 = psVar23 + 3;
        psVar8 = psVar23 + 4;
        iVar22 = ((int)psVar10[1] - (int)*psVar10) * (int)*psVar9;
        psVar12 = (short *)((int)psVar11 - iVar14);
        psVar1 = psVar23 + 5;
        psVar23 = psVar23 + 6;
        iVar15 = ((int)psVar11[1] - (int)*psVar11) * (int)*psVar1;
        iVar17 = (int)psVar11[1] * (int)*psVar8 + iVar15;
        iVar15 = (int)*psVar11 * ((int)*psVar8 + *psVar1 * 2) + iVar15;
        iVar18 = (int)*psVar10 * ((int)*psVar7 + *psVar9 * 2) + iVar22 + iVar21;
        iVar22 = (int)psVar10[1] * (int)*psVar7 + iVar22 + iVar19;
        iVar21 = iVar18 + iVar21 * -2;
        iVar19 = iVar22 + iVar19 * -2;
        sVar6 = (*psVar12 >> 2) + (short)((uint)iVar15 >> 0x10);
        sVar5 = (psVar12[1] >> 2) + (short)((uint)iVar17 >> 0x10);
        sVar3 = sVar6 + (short)((uint)iVar18 >> 0x10);
        sVar2 = sVar5 + (short)((uint)iVar22 >> 0x10);
        sVar6 = (sVar6 - (short)(iVar15 >> 0xf)) + (short)((uint)iVar19 >> 0x10);
        sVar5 = (sVar5 - (short)(iVar17 >> 0xf)) - (short)((uint)iVar21 >> 0x10);
        psVar12[1] = sVar2;
        *psVar12 = sVar3;
        psVar12 = (short *)((int)psVar12 + iVar14);
        psVar12[1] = sVar5;
        *psVar12 = sVar6;
        psVar12 = (short *)((int)psVar12 + iVar14);
        psVar12[1] = sVar2 - (short)(iVar22 >> 0xf);
        *psVar12 = sVar3 - (short)(iVar18 >> 0xf);
        psVar12 = (short *)((int)psVar12 + iVar14);
        psVar12[1] = sVar5 + (short)(iVar21 >> 0xf);
        psVar9 = psVar12 + 2;
        *psVar12 = sVar6 - (short)(iVar19 >> 0xf);
        iVar15 = iVar16 + -0x10000;
      } while (0xffff < iVar16);
      psVar9 = (short *)((int)psVar9 + iVar14 * 3);
      uVar13 = iVar16 - 0x10001;
      if ((uVar13 & 0xffff) == 0) break;
      psVar23 = (short *)((int)psVar23 + iVar14 * -3);
    }
    iVar14 = iVar14 << 2;
    uVar20 = uVar20 >> 2;
  } while (uVar20 != 0);
  return;
}



/* ==== 080045ee FUN_080045ee ==== */

undefined8 FUN_080045ee(uint *param_1,uint *param_2,uint param_3,uint param_4)

{
  bool bVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  byte *pbVar5;
  byte bVar6;
  undefined2 uVar7;
  byte in_r12;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  bool bVar13;
  
  puVar4 = param_2;
  if (3 < param_3) {
    uVar8 = (uint)param_1 & 3;
    puVar2 = param_1;
    uVar9 = uVar8;
    if (uVar8 != 0) {
      bVar6 = (byte)*param_2;
      puVar4 = (uint *)((int)param_2 + 1);
      if (uVar8 < 3) {
        puVar4 = (uint *)((int)param_2 + 2);
        uVar9 = (uint)*(byte *)((int)param_2 + 1);
      }
      *(byte *)param_1 = bVar6;
      param_2 = puVar4;
      if (uVar8 < 2) {
        param_2 = (uint *)((int)puVar4 + 1);
        bVar6 = (byte)*puVar4;
      }
      param_3 = (param_3 + uVar8) - 4;
      puVar4 = (uint *)((int)param_1 + 1);
      if (uVar8 < 3) {
        puVar4 = (uint *)((int)param_1 + 2);
        *(byte *)((int)param_1 + 1) = (byte)uVar9;
      }
      puVar2 = puVar4;
      if (uVar8 < 2) {
        puVar2 = (uint *)((int)puVar4 + 1);
        *(byte *)puVar4 = bVar6;
      }
    }
    param_4 = (uint)param_2 & 3;
    if (param_4 == 0) {
      uVar9 = 0;
      while (uVar8 = param_3 - 0x20, 0x1f < param_3) {
        uVar9 = param_2[1];
        uVar10 = param_2[2];
        uVar11 = param_2[3];
        *puVar2 = *param_2;
        puVar2[1] = uVar9;
        puVar2[2] = uVar10;
        puVar2[3] = uVar11;
        uVar9 = param_2[4];
        uVar10 = param_2[5];
        uVar11 = param_2[6];
        uVar12 = param_2[7];
        param_2 = param_2 + 8;
        puVar2[4] = uVar9;
        puVar2[5] = uVar10;
        puVar2[6] = uVar11;
        puVar2[7] = uVar12;
        puVar2 = puVar2 + 8;
        param_3 = uVar8;
      }
      if ((uVar8 & 0x10) != 0) {
        uVar9 = *param_2;
        uVar10 = param_2[1];
        uVar11 = param_2[2];
        uVar12 = param_2[3];
        param_2 = param_2 + 4;
        *puVar2 = uVar9;
        puVar2[1] = uVar10;
        puVar2[2] = uVar11;
        puVar2[3] = uVar12;
        puVar2 = puVar2 + 4;
      }
      if ((int)(param_3 << 0x1c) < 0) {
        uVar9 = *param_2;
        uVar10 = param_2[1];
        param_2 = param_2 + 2;
        *puVar2 = uVar9;
        puVar2[1] = uVar10;
        puVar2 = puVar2 + 2;
      }
      puVar3 = puVar2;
      puVar4 = param_2;
      if ((uVar8 & 4) != 0) {
        puVar4 = param_2 + 1;
        uVar9 = *param_2;
        puVar3 = puVar2 + 1;
        *puVar2 = uVar9;
      }
      uVar7 = (undefined2)uVar9;
      if ((uVar8 & 3) == 0) {
        return CONCAT44(puVar4,puVar3);
      }
      bVar1 = (uVar8 & 2) != 0;
      param_3 = param_3 << 0x1f;
      bVar13 = (int)param_3 < 0;
      puVar2 = puVar4;
      if (bVar1) {
        puVar2 = (uint *)((int)puVar4 + 2);
        uVar7 = (undefined2)*puVar4;
      }
      puVar4 = puVar2;
      if (bVar13) {
        puVar4 = (uint *)((int)puVar2 + 1);
        param_3 = (uint)(byte)*puVar2;
      }
      puVar2 = puVar3;
      if (bVar1) {
        puVar2 = (uint *)((int)puVar3 + 2);
        *(undefined2 *)puVar3 = uVar7;
      }
      puVar3 = puVar2;
      if (bVar13) {
        puVar3 = (uint *)((int)puVar2 + 1);
        *(byte *)puVar2 = (byte)param_3;
      }
      return CONCAT44(puVar4,puVar3);
    }
    while( true ) {
      in_r12 = (byte)uVar9;
      if (param_3 < 8) break;
      puVar4 = param_2 + 1;
      param_4 = *param_2;
      param_2 = param_2 + 2;
      uVar9 = *puVar4;
      *puVar2 = param_4;
      puVar2[1] = uVar9;
      puVar2 = puVar2 + 2;
      param_3 = param_3 - 8;
    }
    param_3 = param_3 - 4;
    param_1 = puVar2;
    puVar4 = param_2;
    if (-1 < (int)param_3) {
      puVar4 = param_2 + 1;
      param_4 = *param_2;
      param_1 = puVar2 + 1;
      *puVar2 = param_4;
    }
  }
  bVar6 = (byte)param_4;
  bVar1 = (param_3 & 2) != 0;
  param_3 = param_3 << 0x1f;
  bVar13 = (int)param_3 < 0;
  if (bVar1) {
    pbVar5 = (byte *)((int)puVar4 + 1);
    bVar6 = (byte)*puVar4;
    puVar4 = (uint *)((int)puVar4 + 2);
    in_r12 = *pbVar5;
  }
  puVar2 = puVar4;
  if (bVar13) {
    puVar2 = (uint *)((int)puVar4 + 1);
    param_3 = (uint)(byte)*puVar4;
  }
  if (bVar1) {
    pbVar5 = (byte *)((int)param_1 + 1);
    *(byte *)param_1 = bVar6;
    param_1 = (uint *)((int)param_1 + 2);
    *pbVar5 = in_r12;
  }
  puVar4 = param_1;
  if (bVar13) {
    puVar4 = (uint *)((int)param_1 + 1);
    *(byte *)param_1 = (byte)param_3;
  }
  return CONCAT44(puVar2,puVar4);
}



/* ==== 08004678 FUN_08004678 ==== */

undefined8 FUN_08004678(undefined4 *param_1,byte *param_2,uint param_3,undefined4 param_4)

{
  bool bVar1;
  uint uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined2 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  bool bVar11;
  
  while (uVar2 = param_3 - 0x20, 0x1f < param_3) {
    uVar8 = *(undefined4 *)(param_2 + 4);
    uVar9 = *(undefined4 *)(param_2 + 8);
    uVar10 = *(undefined4 *)(param_2 + 0xc);
    *param_1 = *(undefined4 *)param_2;
    param_1[1] = uVar8;
    param_1[2] = uVar9;
    param_1[3] = uVar10;
    param_4 = *(undefined4 *)(param_2 + 0x10);
    uVar8 = *(undefined4 *)(param_2 + 0x14);
    uVar9 = *(undefined4 *)(param_2 + 0x18);
    uVar10 = *(undefined4 *)(param_2 + 0x1c);
    param_2 = param_2 + 0x20;
    param_1[4] = param_4;
    param_1[5] = uVar8;
    param_1[6] = uVar9;
    param_1[7] = uVar10;
    param_1 = param_1 + 8;
    param_3 = uVar2;
  }
  if ((uVar2 & 0x10) != 0) {
    param_4 = *(undefined4 *)param_2;
    uVar8 = *(undefined4 *)(param_2 + 4);
    uVar9 = *(undefined4 *)(param_2 + 8);
    uVar10 = *(undefined4 *)(param_2 + 0xc);
    param_2 = param_2 + 0x10;
    *param_1 = param_4;
    param_1[1] = uVar8;
    param_1[2] = uVar9;
    param_1[3] = uVar10;
    param_1 = param_1 + 4;
  }
  if ((int)(param_3 << 0x1c) < 0) {
    param_4 = *(undefined4 *)param_2;
    uVar8 = *(undefined4 *)(param_2 + 4);
    param_2 = param_2 + 8;
    *param_1 = param_4;
    param_1[1] = uVar8;
    param_1 = param_1 + 2;
  }
  puVar4 = param_1;
  pbVar5 = param_2;
  if ((uVar2 & 4) != 0) {
    pbVar5 = param_2 + 4;
    param_4 = *(undefined4 *)param_2;
    puVar4 = param_1 + 1;
    *param_1 = param_4;
  }
  uVar7 = (undefined2)param_4;
  if ((uVar2 & 3) == 0) {
    return CONCAT44(pbVar5,puVar4);
  }
  bVar1 = (uVar2 & 2) != 0;
  param_3 = param_3 << 0x1f;
  bVar11 = (int)param_3 < 0;
  pbVar6 = pbVar5;
  if (bVar1) {
    pbVar6 = pbVar5 + 2;
    uVar7 = *(undefined2 *)pbVar5;
  }
  pbVar5 = pbVar6;
  if (bVar11) {
    pbVar5 = pbVar6 + 1;
    param_3 = (uint)*pbVar6;
  }
  puVar3 = puVar4;
  if (bVar1) {
    puVar3 = (undefined4 *)((int)puVar4 + 2);
    *(undefined2 *)puVar4 = uVar7;
  }
  puVar4 = puVar3;
  if (bVar11) {
    puVar4 = (undefined4 *)((int)puVar3 + 1);
    *(char *)puVar3 = (char)param_3;
  }
  return CONCAT44(pbVar5,puVar4);
}



/* ==== 080046dc FUN_080046dc ==== */

undefined4 FUN_080046dc(void)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_080042f8();
  return *puVar1;
}



/* ==== 080046e6 FUN_080046e6 ==== */

void FUN_080046e6(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_080042f8();
  *puVar1 = param_1;
  return;
}



/* ==== 080046f4 FUN_080046f4 ==== */

undefined * FUN_080046f4(void)

{
  return &DAT_20004100;
}



/* ==== 080046fc FUN_080046fc ==== */

void FUN_080046fc(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 unaff_lr;
  uint *puVar3;
  
  uVar1 = FUN_080046f4();
  *(undefined4 *)((uVar1 & 0xfffffff8) + 0x5c) = unaff_lr;
  puVar3 = (uint *)((uVar1 & 0xfffffff8) + 0x58);
  *puVar3 = uVar1;
  FUN_08004228();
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



/* ==== 08004746 FUN_08004746 ==== */

/* WARNING: Removing unreachable block (ram,0x0800414a) */
/* WARNING: Removing unreachable block (ram,0x0800415c) */

void FUN_08004746(undefined4 param_1,undefined4 param_2)

{
  FUN_080041e8();
  FUN_08004758(param_1,param_2);
  FUN_0800658c();
  FUN_08004138();
  FUN_080041ec();
                    /* WARNING: Could not recover jumptable at 0x08004162. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x800416c)(&DAT_0800ad14,0x20000000,0x650);
  return;
}



/* ==== 08004758 FUN_08004758 ==== */

void FUN_08004758(void)

{
  software_bkpt(0xab);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08004768 FUN_08004768 ==== */

void FUN_08004768(void)

{
  int iVar1;
  undefined *local_58;
  undefined2 *local_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 local_48;
  undefined4 uStack_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 uStack_30;
  undefined4 local_2c;
  undefined1 local_28;
  undefined1 local_27;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 local_1c;
  undefined2 local_18;
  undefined1 local_15;
  
  FUN_0800636c(4,1);
  local_18 = 8;
  local_15 = 0;
  FUN_080055a8(&DAT_40010800,&local_18);
  FUN_08006328(0x8000);
  FUN_080048a8(&DAT_40012400);
  FUN_0800636c(0x200);
  FUN_0800633c(1);
  FUN_080052fc(&DAT_40020008);
  local_58 = &DAT_4001244c;
  local_54 = &DAT_2000010e;
  uStack_50 = 0;
  uStack_4c = 1;
  local_48 = 0;
  uStack_44 = 0x80;
  local_40 = 0x100;
  local_3c = 0x400;
  local_38 = 0x20;
  local_34 = 0x2000;
  uStack_30 = 0;
  FUN_08005430(&DAT_40020008,&local_58);
  FUN_080052e8(&DAT_40020008,1);
  FUN_080048a8(&DAT_40012400);
  FUN_08004884(&DAT_40012400,1);
  FUN_08004a44(&local_2c);
  local_24 = 0xe0000;
  local_28 = 1;
  local_20 = 0x800;
  local_2c = 0;
  local_27 = 1;
  local_1c = 1;
  FUN_08004940(&DAT_40012400,&local_2c);
  FUN_0800498c(&DAT_40012400,3,1,7);
  FUN_08004a58(1);
  FUN_08004896(&DAT_40012400,1);
  FUN_08004a1e(&DAT_40012400);
  do {
    iVar1 = FUN_0800492e(&DAT_40012400);
  } while (iVar1 != 0);
  FUN_08004a3a(&DAT_40012400);
  do {
    iVar1 = FUN_0800491e(&DAT_40012400);
  } while (iVar1 != 0);
  FUN_0800490c(&DAT_40012400,1);
  FUN_08004a28(&DAT_40012400,1);
  return;
}



/* ==== 08004884 FUN_08004884 ==== */

void FUN_08004884(int param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint *)(param_1 + 8) & 0xfffffffe;
  }
  else {
    uVar1 = *(uint *)(param_1 + 8) | 1;
  }
  *(uint *)(param_1 + 8) = uVar1;
  return;
}



/* ==== 08004896 FUN_08004896 ==== */

void FUN_08004896(int param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint *)(param_1 + 8) & 0xfffffeff;
  }
  else {
    uVar1 = *(uint *)(param_1 + 8) | 0x100;
  }
  *(uint *)(param_1 + 8) = uVar1;
  return;
}



/* ==== 080048a8 FUN_080048a8 ==== */

void FUN_080048a8(undefined *param_1)

{
  if (param_1 == &DAT_40012400) {
    FUN_08006384(0x200);
    FUN_08006384(0x200,0);
    return;
  }
  if (param_1 == &UNK_40012800) {
    FUN_08006384(0x400);
    FUN_08006384(0x400,0);
    return;
  }
  if (param_1 == &UNK_40013c00) {
    FUN_08006384(0x8000);
    FUN_08006384(0x8000,0);
    return;
  }
  return;
}



/* ==== 0800490c FUN_0800490c ==== */

void FUN_0800490c(int param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint *)(param_1 + 8) & 0xffefffff;
  }
  else {
    uVar1 = *(uint *)(param_1 + 8) | 0x100000;
  }
  *(uint *)(param_1 + 8) = uVar1;
  return;
}



/* ==== 0800491e FUN_0800491e ==== */

bool FUN_0800491e(int param_1)

{
  return (*(uint *)(param_1 + 8) & 4) != 0;
}



/* ==== 0800492e FUN_0800492e ==== */

bool FUN_0800492e(int param_1)

{
  return (*(uint *)(param_1 + 8) & 8) != 0;
}



/* ==== 08004940 FUN_08004940 ==== */

void FUN_08004940(int param_1,uint *param_2)

{
  *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xfff0feff | (uint)(byte)param_2[1] << 8 | *param_2;
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & 0xfff1f7fd | (uint)*(byte *)((int)param_2 + 5) << 1 | param_2[3] | param_2[2];
  *(uint *)(param_1 + 0x2c) = *(uint *)(param_1 + 0x2c) & 0xff0fffff | (uint)(byte)((char)param_2[4] - 1) << 0x14;
  return;
}



/* ==== 0800498c FUN_0800498c ==== */

void FUN_0800498c(int param_1,uint param_2,uint param_3,int param_4)

{
  uint uVar1;
  
  if (param_2 < 10) {
    *(uint *)(param_1 + 0x10) = param_4 << (param_2 * 3 & 0xff) | *(uint *)(param_1 + 0x10) & ~(7 << (param_2 * 3 & 0xff));
  }
  else {
    uVar1 = (param_2 - 10) * 3;
    *(uint *)(param_1 + 0xc) = param_4 << (uVar1 & 0xff) | *(uint *)(param_1 + 0xc) & ~(7 << (uVar1 & 0xff));
  }
  if (param_3 < 7) {
    uVar1 = (param_3 - 1) * 5;
    *(uint *)(param_1 + 0x34) = param_2 << (uVar1 & 0xff) | *(uint *)(param_1 + 0x34) & ~(0x1f << (uVar1 & 0xff));
    return;
  }
  if (param_3 < 0xd) {
    uVar1 = (param_3 - 7) * 5;
    *(uint *)(param_1 + 0x30) = param_2 << (uVar1 & 0xff) | *(uint *)(param_1 + 0x30) & ~(0x1f << (uVar1 & 0xff));
    return;
  }
  uVar1 = (param_3 - 0xd) * 5;
  *(uint *)(param_1 + 0x2c) = param_2 << (uVar1 & 0xff) | *(uint *)(param_1 + 0x2c) & ~(0x1f << (uVar1 & 0xff));
  return;
}



/* ==== 08004a1e FUN_08004a1e ==== */

void FUN_08004a1e(int param_1)

{
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 8;
  return;
}



/* ==== 08004a28 FUN_08004a28 ==== */

void FUN_08004a28(int param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(uint *)(param_1 + 8) & 0xffafffff;
  }
  else {
    uVar1 = *(uint *)(param_1 + 8) | 0x500000;
  }
  *(uint *)(param_1 + 8) = uVar1;
  return;
}



/* ==== 08004a3a FUN_08004a3a ==== */

void FUN_08004a3a(int param_1)

{
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 4;
  return;
}



/* ==== 08004a44 FUN_08004a44 ==== */

void FUN_08004a44(undefined4 *param_1)

{
  *param_1 = 0;
  *(undefined1 *)(param_1 + 1) = 0;
  *(undefined1 *)((int)param_1 + 5) = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  *(undefined1 *)(param_1 + 4) = 1;
  return;
}



/* ==== 08004a58 FUN_08004a58 ==== */

void FUN_08004a58(int param_1)

{
  uint uVar1;
  
  uVar1 = DAT_40012408;
  if (param_1 == 0) {
    uVar1 = uVar1 & 0xff7fffff;
  }
  else {
    uVar1 = uVar1 | 0x800000;
  }
  DAT_40012408 = uVar1;
  return;
}



/* ==== 08004b54 FUN_08004b54 ==== */

void FUN_08004b54(undefined4 param_1)

{
  DAT_420d8600 = param_1;
  return;
}



/* ==== 08004b60 FUN_08004b60 ==== */

bool FUN_08004b60(void)

{
  bool bVar1;
  int local_18 [5];
  
  FUN_0800639c(local_18);
  bVar1 = local_18[0] == DAT_20000000;
  if (bVar1) {
    FUN_08009080();
    FUN_0800921c();
    FUN_0800868c(7);
    FUN_08004768();
    FUN_080098fc();
    FUN_08006f80();
    FUN_0800704c();
  }
  return bVar1;
}



/* ==== 08004ba0 FUN_08004ba0 ==== */

void FUN_08004ba0(void)

{
  undefined4 in_r3;
  undefined4 uStack_8;
  
  uStack_8 = in_r3;
  DAT_20000058 = FUN_080058b0(0);
  func_0x08004bc4();
  do {
    FUN_08004bd4();
    FUN_080058f0(DAT_20000058,100,&uStack_8);
  } while( true );
}



/* ==== 08004bd4 FUN_08004bd4 ==== */

void FUN_08004bd4(undefined4 param_1,uint param_2,uint param_3,uint param_4)

{
  ushort uVar1;
  undefined1 uVar2;
  uint uVar3;
  uint uVar4;
  short sVar5;
  byte bVar6;
  bool bVar7;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  
  DAT_20001a1c = DAT_20001a1c + 1;
  if (DAT_20001a44 != '\0') {
    DAT_20001a44 = DAT_20001a44 + -1;
  }
  switch(DAT_20001a46) {
  case 0:
    DAT_20001a46 = 1;
    break;
  case 1:
    DAT_20001a44 = -6;
    DAT_20001a46 = 2;
    break;
  case 2:
    DAT_20001a46 = 3;
  }
  local_30 = param_2;
  local_2c = param_3;
  local_28 = param_4;
  if (DAT_2000009c != '\0') {
    local_30 = 0x3020100;
    local_2c = 0x7060504;
    local_28 = 0x908;
    sVar5 = 0;
    uVar4 = 0;
    do {
      sVar5 = sVar5 + (ushort)(&DAT_20001a94)[uVar4];
      uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < 0xf);
    if (DAT_20001aa3 == sVar5) {
      DAT_2000006a = DAT_2000006a + '\x01';
      if (DAT_20001a94 == 0x23) {
        local_30 = 0x13000223;
        local_2c = 0x7060501;
LAB_08004dfc:
        local_2c._0_3_ = (uint3)(byte)local_2c;
        local_28 = local_28 & 0xffff0000;
      }
      else if (DAT_20001a94 < 0x24) {
        bVar6 = DAT_20001a95 & 0xf;
        switch(DAT_20001a94) {
        case 1:
          DAT_20001a22 = (ushort)DAT_20001a96;
          DAT_20001a29 = DAT_20001a97 >> 7;
          DAT_20001a28 = DAT_20001a98 >> 7;
          DAT_20001a3b = DAT_20001a99;
          DAT_20001a34 = DAT_20001a9a;
          DAT_20001a35 = -((char)DAT_20001a9b >> 7);
          DAT_20001a36 = (undefined1)(DAT_20001a9b & 0x7f);
          if ((DAT_20001a9b & 0x7f) != 0) {
            DAT_20000114 = DAT_20001a9b & 0x7f;
          }
          if (DAT_20001a35 == '\0') {
            DAT_42210188 = 0;
          }
          else {
            DAT_42210188 = 1;
          }
          DAT_20001a37 = DAT_20001a9c;
          DAT_20001a3a = DAT_20001a9d;
          DAT_20001a39 = DAT_20001a9e;
          DAT_20001a26 = DAT_20001a97 & 0x7f;
          DAT_20001a27 = DAT_20001a98 & 0x7f;
          DAT_20001a45 = bVar6;
          FUN_08006d0c(~DAT_20001aa0);
          DAT_20001a38 = DAT_20001aa1;
          DAT_20001a2c = 0;
          local_30 = 1;
          local_2c = local_2c & 0xff000000;
          local_28 = local_28 & 0xffffff00;
          if (DAT_20001a3e == '\x01') {
            uVar2 = 200;
          }
          else {
            uVar2 = 0;
          }
LAB_08004d6c:
          local_28._0_2_ = CONCAT11(uVar2,(undefined1)local_28);
          break;
        case 2:
          DAT_20001a2a = DAT_20001a99;
          DAT_20001a30 = DAT_20001a9a;
          DAT_20001a32 = 600;
          DAT_20001a2e = DAT_20001a97 & 0x7f;
          DAT_20001a2f = DAT_20001a98 & 0x7f;
          DAT_20001a45 = bVar6;
          goto LAB_08004eb4;
        case 9:
          if (DAT_20001a96 == 0) {
            uVar4 = 0;
            DAT_20001a45 = bVar6;
            do {
              uVar3 = uVar4 + 1 & 0xff;
              (&DAT_2000061d)[uVar4] = (&DAT_20001a97)[uVar4];
              uVar4 = uVar3;
            } while (uVar3 < 10);
          }
          else if (DAT_20001a96 == 1) {
            DAT_2000013e = -6;
            DAT_2000013f = DAT_20001a97;
            DAT_20000140 = DAT_20001a98;
            DAT_20001a45 = bVar6;
          }
          else if (DAT_20001a96 == 3) {
            uVar4 = 0;
            DAT_20001a45 = bVar6;
            do {
              (&DAT_200040a3)[uVar4] = (&DAT_20001a97)[uVar4];
              uVar4 = uVar4 + 1 & 0xff;
            } while (uVar4 < 8);
          }
          else {
            DAT_20001a45 = bVar6;
            if (DAT_20001a96 == 4) {
              uVar4 = 0;
              do {
                (&DAT_200040ab)[uVar4] = (&DAT_20001a97)[uVar4];
                uVar4 = uVar4 + 1 & 0xff;
              } while (uVar4 < 8);
            }
          }
          bVar6 = 9;
LAB_08004e50:
          local_30 = (uint)bVar6;
          local_2c = local_2c & 0xffffff00;
          goto LAB_08004dfc;
        }
switchD_08004c92_caseD_0:
      }
      else {
        if (DAT_20001a94 == 0xc2) {
LAB_08004ea0:
          local_30 = 0x30201c2;
        }
        else {
          if (DAT_20001a94 < 0xc3) {
            if (DAT_20001a94 == 0x5c) {
              if ((DAT_20001a95 == 0x46) && (DAT_20001a96 == 0x4d)) {
                if (DAT_20001a97 == 1) {
                  if ((DAT_20001a98 != 0) || (DAT_20001a99 != 0)) {
                    FUN_080082d0(DAT_20001a98 & 0xf);
                  }
                }
                else if (DAT_20001a97 == 2) {
                  FUN_080082e4();
                }
              }
              bVar6 = 0x5c;
              goto LAB_08004e50;
            }
            if (DAT_20001a94 == 0xb0) {
              FUN_08008398();
              uVar4 = local_2c;
              local_30._0_2_ = CONCAT11(DAT_20001a95,0xc0);
              local_30 = CONCAT13(DAT_20001a97,CONCAT12(DAT_20001a96,(undefined2)local_30));
              local_2c._3_1_ = SUB41(uVar4,3);
              local_2c._0_3_ = CONCAT12(DAT_20001a9a,CONCAT11(DAT_20001a99,DAT_20001a98));
              local_28 = CONCAT31(local_28._1_3_,DAT_20001aa1);
              uVar2 = DAT_20001aa2;
              goto LAB_08004d6c;
            }
            bVar7 = DAT_20001a94 == 0xc1;
LAB_08004cc2:
            if (!bVar7) goto switchD_08004c92_caseD_0;
            goto LAB_08004ea0;
          }
          if ((DAT_20001a94 != 0xd1) && (bVar7 = DAT_20001a94 == 0xd2, !bVar7)) goto LAB_08004cc2;
          local_30 = 0x30201d2;
        }
        local_30._0_2_ = CONCAT11(100,(undefined1)local_30);
        local_2c = 0x7060104;
        local_28 = 0xffff;
      }
LAB_08004eb4:
      DAT_20001a44 = '2';
    }
    FUN_08008028(&local_30);
    DAT_2000009c = '\0';
  }
  switch(DAT_20001a45) {
  case 0:
    if (299 < DAT_20001a1c) {
      if (DAT_20001a28 == 0) goto LAB_08004f7a;
LAB_08004ef0:
      FUN_0800721c(DAT_20001a28);
    }
    break;
  case 1:
    uVar4 = FUN_08007bdc(DAT_20001a1c);
    DAT_20001a40 = (ushort)uVar4;
    if ((300 < DAT_20001a1c) && (DAT_20001a28 == 0)) {
      DAT_42218184 = 0;
    }
    if (4 < uVar4) {
      if (DAT_20001a34 == '\0') goto LAB_08004ef0;
LAB_080050c0:
      FUN_08007588();
    }
    break;
  default:
    if (DAT_2000006c == '\x04') {
      DAT_20001a3c = 0;
      DAT_42218184 = 1;
    }
    uVar4 = 0;
    if (DAT_20001a45 != 0) {
      uVar4 = FUN_08007bdc(DAT_20001a1c);
    }
    DAT_20001a40 = (ushort)uVar4;
    if ((int)((uint)DAT_20001a38 << 0x1e) < 0) {
      if (DAT_20000128 < 0x65) {
        if (DAT_20000128 < 0x32) goto LAB_08004fb4;
      }
      else {
        DAT_20001a3e = '\x01';
      }
    }
    else {
LAB_08004fb4:
      DAT_20001a3e = '\0';
    }
    if (4 < uVar4) {
      if ((short)DAT_20001a22 < 0x15) {
        if (0 < (short)DAT_20001a22) {
          DAT_20001a24 = 600;
          goto LAB_08004fc4;
        }
        if (((DAT_20001a2e != 0) || (DAT_20001a2f != 0)) && (DAT_20001a32 != 0)) {
          func_0x08007318();
LAB_0800504a:
          if (DAT_20001a32 != 0) {
            DAT_20001a32 = DAT_20001a32 + -1;
          }
          break;
        }
        if ((DAT_20001a30 != '\0') && (DAT_20001a32 != 0)) {
          func_0x08007350();
          goto LAB_0800504a;
        }
        if (((int)((uint)DAT_20001a2a << 0x18) < 0) && (DAT_20001a32 != 0)) {
          func_0x080073a4();
          uVar1 = DAT_20001a2c + 1;
          bVar7 = 600 < DAT_20001a2c;
          DAT_20001a2c = uVar1;
          if (bVar7) {
            DAT_42218184 = 0;
          }
          goto LAB_0800504a;
        }
        if (DAT_20001a3e != '\0') {
          if (DAT_20001a24 == 0) {
            bVar6 = DAT_20000624;
            if (DAT_2000013e != '\0') {
              DAT_2000013e = DAT_2000013e + -1;
              bVar6 = DAT_20000140;
            }
            if (bVar6 == 1) {
LAB_080050b6:
              FUN_08007740();
            }
            else if (bVar6 == 2) {
LAB_080050aa:
              FUN_080077c4();
            }
            else {
              if (bVar6 != 3) goto LAB_080050b6;
LAB_080050b0:
              FUN_08007824();
            }
          }
          else {
            FUN_0800721c(DAT_20001a28);
            DAT_20001a24 = DAT_20001a24 + -1;
          }
          break;
        }
        if (DAT_20001a34 != '\0') goto LAB_080050c0;
        if ((DAT_2000013e != '\0') && (DAT_2000013f == 8)) {
          if ((DAT_20000140 != 9) || (DAT_20001a1c % 10 == 9)) {
            DAT_2000013e = DAT_2000013e + -1;
          }
          if (DAT_20000140 != 1) {
            if (DAT_20000140 == 2) goto LAB_080050aa;
            if (DAT_20000140 == 3) goto LAB_080050b0;
            if (DAT_20000140 == 9) {
              FUN_080078e8();
              break;
            }
          }
          goto LAB_080050b6;
        }
        if ((-1 < (int)((uint)DAT_20001a37 << 0x19)) || (DAT_20001a1c % 200 < 0x97)) goto LAB_08004ef0;
      }
      else {
LAB_08004fc4:
        if (-1 < (int)((uint)DAT_20001a37 << 0x19)) {
          FUN_08007acc();
          break;
        }
      }
      FUN_08007678();
    }
    break;
  case 4:
    if (DAT_20001a40 < 5) {
      DAT_20001a40 = FUN_08007bdc(DAT_20001a1c);
    }
    else {
      if ((int)((uint)DAT_20001a37 << 0x1a) < 0) {
        DAT_42218184 = 1;
        DAT_20001a3c = 0;
      }
      else {
        DAT_20001a3c = DAT_20001a3c + 1;
        if ((300 < DAT_20001a1c) && (6000 < DAT_20001a3c)) {
          DAT_42218184 = 0;
        }
      }
      FUN_080076dc();
    }
    break;
  case 7:
    if (300 < DAT_20001a1c) {
LAB_08004f7a:
      DAT_42218184 = 0;
    }
    break;
  case 9:
    uVar4 = FUN_080073f8(DAT_20001a1c);
    if (4 < uVar4) {
      DAT_42218184 = 0;
    }
    if (DAT_20001a42 == 0) {
      DAT_20001a42 = 1000;
    }
  }
  if ((100 < DAT_20001a1c) && (DAT_20001a44 == '\0')) {
    DAT_42218184 = 0;
  }
  DAT_2000006c = DAT_20001a45;
  FUN_08007da0();
  DAT_2000015c = DAT_2000015c + 1;
  DAT_20000164 = DAT_20000164 + 5;
  FUN_08008120(&local_28,DAT_20000141,local_2c,local_28);
  FUN_08004678(&DAT_200040b4,&local_28,0x14);
  if ((((DAT_20001a40 < 5) || ((DAT_2000013e != '\0' && (DAT_2000013f == 1)))) && (DAT_20001a45 != 0)) && ((DAT_20001a38 & 1) == 0)) {
    bVar6 = DAT_2000061d;
    if (DAT_2000013e != '\0') {
      bVar6 = DAT_20000140;
    }
    if ((bVar6 == 1) || (bVar6 != 2)) {
      FUN_08009354(DAT_20001a1c);
    }
    else {
      FUN_080093f0(DAT_20001a1c);
    }
    DAT_20000128 = 0;
    DAT_20001a3e = '\0';
    goto LAB_08008bdc;
  }
  if ((DAT_20001a42 == 0) && ((DAT_2000013e == '\0' || (DAT_2000013f != 2)))) {
    if ((DAT_20001a38 & 1) == 0) {
      if (DAT_20001a3e == '\0') {
        if (DAT_2000013e != '\0') goto LAB_08008a44;
LAB_08008a4a:
        if ((int)((uint)DAT_20001a37 << 0x1b) < 0) {
          if (DAT_2000013e != '\0') {
LAB_08008a74:
            if (DAT_2000013f != 9) goto LAB_08008a7a;
          }
          bVar6 = DAT_20000625;
          if (DAT_2000013e != '\0') {
            DAT_2000013e = DAT_2000013e + -1;
            bVar6 = DAT_20000140;
          }
          if ((bVar6 == 1) || (bVar6 != 2)) {
            FUN_08008cf8();
          }
          else {
            FUN_08008d58();
          }
        }
        else {
          if (DAT_2000013e != '\0') goto LAB_08008a74;
LAB_08008a7a:
          if ((short)DAT_20001a22 < 2) {
            if (DAT_2000013e != '\0') goto LAB_08008aa6;
LAB_08008aac:
            if (DAT_20001a34 == '\0') {
              if (DAT_2000013e != '\0') goto LAB_08008aec;
LAB_08008af2:
              if (DAT_20001a28 == 0) {
                if (DAT_2000013e != '\0') goto LAB_08008b1a;
LAB_08008b20:
                bVar6 = DAT_2000061f;
                if (DAT_2000013e != '\0') {
                  DAT_2000013e = DAT_2000013e + -1;
                  bVar6 = DAT_20000140;
                }
                if (bVar6 == 1) {
LAB_08008b3a:
                  FUN_080083c8();
                }
                else if (bVar6 == 2) {
                  FUN_08008420();
                }
                else if (bVar6 == 3) {
                  FUN_0800846c();
                }
                else {
                  if (bVar6 != 4) goto LAB_08008b3a;
                  FUN_080084ec();
                }
              }
              else {
                if (DAT_2000013e != '\0') {
LAB_08008b1a:
                  if (DAT_2000013f != 5) goto LAB_08008b20;
                }
                bVar6 = DAT_20000621;
                if (DAT_2000013e != '\0') {
                  DAT_2000013e = DAT_2000013e + -1;
                  bVar6 = DAT_20000140;
                }
                if ((bVar6 == 1) || (bVar6 != 2)) {
                  FUN_08007098();
                }
                else {
                  FUN_08007100();
                }
              }
            }
            else {
              if (DAT_2000013e != '\0') {
LAB_08008aec:
                if (DAT_2000013f != 10) goto LAB_08008af2;
              }
              bVar6 = DAT_20000626;
              if (DAT_2000013e != '\0') {
                DAT_2000013e = DAT_2000013e + -1;
                bVar6 = DAT_20000140;
              }
              if ((bVar6 == 1) || (bVar6 != 2)) {
                FUN_08009f74();
              }
              else {
                FUN_08009fd4();
              }
            }
          }
          else {
            if (DAT_2000013e != '\0') {
LAB_08008aa6:
              if (DAT_2000013f != 6) goto LAB_08008aac;
            }
            bVar6 = DAT_20000622;
            if (DAT_2000013e != '\0') {
              DAT_2000013e = DAT_2000013e + -1;
              bVar6 = DAT_20000140;
            }
            switch(bVar6) {
            default:
              FUN_08007dcc();
              break;
            case 2:
              FUN_08007e18();
              break;
            case 3:
              FUN_08007e74();
              break;
            case 4:
              FUN_08007f28();
              break;
            case 5:
              FUN_08007f7c();
            }
          }
        }
      }
      else {
        if (DAT_2000013e != '\0') {
LAB_08008a44:
          if (DAT_2000013f != 4) goto LAB_08008a4a;
        }
        bVar6 = DAT_20000620;
        if (DAT_2000013e != '\0') {
          DAT_2000013e = DAT_2000013e + -1;
          bVar6 = DAT_20000140;
        }
        if ((bVar6 == 1) || (bVar6 != 2)) {
          FUN_08009df0();
        }
        else {
          FUN_08009efc();
        }
      }
    }
  }
  else if ((DAT_20001a38 & 1) == 0) {
    bVar6 = DAT_2000061e;
    if (DAT_2000013e != '\0') {
      bVar6 = DAT_20000140;
    }
    if ((bVar6 == 1) || (bVar6 != 2)) {
      FUN_08008ea8(DAT_20001a1c);
    }
    else {
      FUN_08008f80(DAT_20001a1c);
    }
    goto LAB_08008bdc;
  }
  if ((DAT_20001a37 & 0xe) == 0) {
    if (DAT_2000013e != '\0') goto LAB_08008b7e;
LAB_08008b84:
    if ((DAT_20001a38 & 1) != 0) {
      FUN_08008e7c();
    }
  }
  else {
    if (DAT_2000013e != '\0') {
LAB_08008b7e:
      if (DAT_2000013f != 7) goto LAB_08008b84;
    }
    bVar6 = DAT_20000623;
    if (DAT_2000013e != '\0') {
      DAT_2000013e = DAT_2000013e + -1;
      bVar6 = DAT_20000140;
    }
    if ((bVar6 == 1) || (bVar6 != 2)) {
      FUN_08006d68();
    }
    else {
      FUN_08006e30();
    }
  }
  if (DAT_20001a45 == 4) {
    if ((int)((uint)DAT_20001a37 << 0x1a) < 0) {
      if ((DAT_20000626 == 1) || (DAT_20000626 != 2)) {
        FUN_08009f74();
      }
      else {
        FUN_08009fd4();
      }
      goto LAB_08008bdc;
    }
  }
  else if (DAT_20001a45 != 0) goto LAB_08008bdc;
  FUN_08008e7c();
LAB_08008bdc:
  FUN_080095b4(&DAT_2000034c);
  FUN_08009688(&DAT_2000025c);
  return;
}



/* ==== 08005158 vec12_08005158 ==== */

void vec12_08005158(void)

{
  int iVar1;
  
  iVar1 = FUN_08005400(0x20);
  if (iVar1 == 0) {
    return;
  }
  DAT_40012c38 = 0;
  DAT_40012c3c = 0;
  DAT_40012c40 = 0;
  DAT_2000012c = 0;
  FUN_080052d0(0x20);
  return;
}



/* ==== 0800518c vec14_0800518c ==== */

void vec14_0800518c(void)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  byte bVar5;
  
  iVar2 = FUN_08005400(0x2000);
  if (iVar2 == 0) {
    return;
  }
  uVar4 = DAT_20001aa9 << 0x18 | (DAT_20001aa9 >> 8 & 0xff) << 0x10 | (DAT_20001aa9 >> 0x10 & 0xff) << 8 | DAT_20001aa9 >> 0x18;
  bVar1 = 0;
  bVar5 = 0;
  do {
    if (uVar4 >> 0x10 == 0xa555) break;
    bVar1 = bVar1 + 1;
    bVar5 = bVar5 + 1;
    uVar4 = uVar4 << 1;
  } while (bVar5 < 0x1e);
  if (bVar1 < 0x1e) {
    uVar4 = 0;
    do {
      uVar3 = *(uint *)((int)&DAT_20001aa9 + uVar4 * 2 + 2);
      uVar3 = uVar3 << 0x18 | (uVar3 >> 8 & 0xff) << 0x10 | (uVar3 >> 0x10 & 0xff) << 8 | (uint)(byte)(&DAT_20001aae)[uVar4 * 2];
      (&DAT_20001a94)[uVar4 * 2] = (char)(uVar3 >> (uint)(byte)(0x18 - bVar1));
      iVar2 = uVar4 * 2;
      uVar4 = uVar4 + 1 & 0xff;
      (&DAT_20001a95)[iVar2] = (char)(uVar3 >> (uint)(byte)(0x10 - bVar1));
    } while (uVar4 < 9);
    DAT_2000009c = 1;
  }
  if (((uint)DAT_2000009d == (uint)DAT_2000009e) && (DAT_2000009f != '\x01')) {
    DAT_200000f8 = 0;
    DAT_200000f9 = 0;
    DAT_200000fa = 0;
    DAT_200000fb = 0;
    DAT_200000fc = 0;
    DAT_200000fd = 0;
    DAT_20000102 = 0;
    DAT_20000103 = 0;
  }
  else {
    uVar4 = DAT_2000009e & 3;
    FUN_080045ee(&DAT_200000f8,&DAT_200000a4 + uVar4 * 0x15,0x12);
    DAT_2000009e = (char)uVar4 + 1U & 3;
    DAT_2000009f = '\0';
  }
  FUN_0800975c();
  FUN_080052d0(0x2000);
  return;
}



/* ==== 08005278 vec15_08005278 ==== */

void vec15_08005278(void)

{
  int iVar1;
  
  iVar1 = FUN_08005400(0x20000);
  if (iVar1 == 0) {
    return;
  }
  DAT_200000a0 = DAT_200000a0 + '\x01';
  FUN_080052d0(0x20000);
  return;
}



/* ==== 080052a0 vec16_080052a0 ==== */

void vec16_080052a0(void)

{
  int iVar1;
  
  iVar1 = FUN_08005400(0x200000);
  if (iVar1 == 0) {
    return;
  }
  DAT_4000043c = 0;
  DAT_2000010d = 0;
  FUN_080052d0(0x200000);
  return;
}



/* ==== 080052d0 FUN_080052d0 ==== */

void FUN_080052d0(uint param_1)

{
  undefined4 *puVar1;
  bool bVar2;
  
  bVar2 = (param_1 & 0x10000000) != 0;
  if (bVar2) {
    puVar1 = &DAT_40020404;
    DAT_40020404 = param_1;
  }
  else {
    puVar1 = &DAT_40020000;
  }
  if (!bVar2) {
    puVar1[1] = param_1;
  }
  return;
}



/* ==== 080052e8 FUN_080052e8 ==== */

void FUN_080052e8(uint *param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 == 0) {
    uVar1 = *param_1 & 0xfffe;
  }
  else {
    uVar1 = *param_1 | 1;
  }
  *param_1 = uVar1;
  return;
}



/* ==== 080052fc FUN_080052fc ==== */

void FUN_080052fc(uint *param_1)

{
  uint uVar1;
  
  *param_1 = *param_1 & 0xfffe;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  if (param_1 == (uint *)&DAT_40020008) {
    uVar1 = DAT_40020004;
    uVar1 = uVar1 | 0xf;
  }
  else if (param_1 == (uint *)&DAT_4002001c) {
    uVar1 = DAT_40020004;
    uVar1 = uVar1 | 0xf0;
  }
  else if (param_1 == (uint *)&UNK_40020030) {
    uVar1 = DAT_40020004;
    uVar1 = uVar1 | 0xf00;
  }
  else if (param_1 == (uint *)&DAT_40020044) {
    uVar1 = DAT_40020004;
    uVar1 = uVar1 | 0xf000;
  }
  else if (param_1 == (uint *)&DAT_40020058) {
    uVar1 = DAT_40020004;
    uVar1 = uVar1 | 0xf0000;
  }
  else {
    if (param_1 != (uint *)&DAT_4002006c) {
      if (param_1 == (uint *)&UNK_40020080) {
        uVar1 = DAT_40020004;
        DAT_40020004 = uVar1 | 0xf000000;
        return;
      }
      if (param_1 == &DAT_40020408) {
        uVar1 = DAT_40020404;
        uVar1 = uVar1 | 0xf;
      }
      else if (param_1 == (uint *)&UNK_4002041c) {
        uVar1 = DAT_40020404;
        uVar1 = uVar1 | 0xf0;
      }
      else if (param_1 == (uint *)&UNK_40020430) {
        uVar1 = DAT_40020404;
        uVar1 = uVar1 | 0xf00;
      }
      else {
        if (param_1 != (uint *)&UNK_40020444) {
          if (param_1 == (uint *)&UNK_40020458) {
            uVar1 = DAT_40020404;
            DAT_40020404 = uVar1 | 0xf0000;
            return;
          }
          return;
        }
        uVar1 = DAT_40020404;
        uVar1 = uVar1 | 0xf000;
      }
      DAT_40020404 = uVar1;
      return;
    }
    uVar1 = DAT_40020004;
    uVar1 = uVar1 | 0xf00000;
  }
  DAT_40020004 = uVar1;
  return;
}



/* ==== 08005400 FUN_08005400 ==== */

bool FUN_08005400(uint param_1)

{
  uint *puVar1;
  
  if ((param_1 & 0x10000000) == 0) {
    puVar1 = &DAT_40020000;
  }
  else {
    puVar1 = &DAT_40020400;
  }
  return (*puVar1 & param_1) != 0;
}



/* ==== 08005420 FUN_08005420 ==== */

void FUN_08005420(uint *param_1,uint param_2,int param_3)

{
  if (param_3 == 0) {
    param_2 = *param_1 & ~param_2;
  }
  else {
    param_2 = param_2 | *param_1;
  }
  *param_1 = param_2;
  return;
}



/* ==== 08005430 FUN_08005430 ==== */

void FUN_08005430(uint *param_1,uint *param_2)

{
  *param_1 = *param_1 & 0xffff800f | param_2[2] | param_2[8] | param_2[4] | param_2[5] | param_2[6] | param_2[7] | param_2[9] | param_2[10];
  param_1[1] = param_2[3];
  param_1[2] = *param_2;
  param_1[3] = param_2[1];
  return;
}



/* ==== 08005482 FUN_08005482 ==== */

void FUN_08005482(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 4) = param_2;
  return;
}



/* ==== 08005488 FUN_08005488 ==== */

void FUN_08005488(undefined4 param_1)

{
  DAT_4002200c = param_1;
  return;
}



/* ==== 08005494 FUN_08005494 ==== */

void FUN_08005494(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = FUN_08005544(0xb0000);
  if (iVar2 == 4) {
    uVar1 = DAT_40022010;
    DAT_40022010 = uVar1 | 2;
    DAT_40022014 = param_1;
    uVar1 = DAT_40022010;
    DAT_40022010 = uVar1 | 0x40;
    FUN_08005544(0xb0000);
    uVar1 = DAT_40022010;
    DAT_40022010 = uVar1 & 0x1ffd;
    return;
  }
  return;
}



/* ==== 080054d4 FUN_080054d4 ==== */

void FUN_080054d4(void)

{
  uint uVar1;
  
  uVar1 = DAT_40022010;
  DAT_40022010 = uVar1 | 0x80;
  return;
}



/* ==== 080054e4 FUN_080054e4 ==== */

void FUN_080054e4(undefined2 *param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = FUN_08005544(0x2000);
  if (iVar2 != 4) {
    return;
  }
  uVar1 = DAT_40022010;
  DAT_40022010 = uVar1 | 1;
  *param_1 = (short)param_2;
  iVar2 = FUN_08005544(0x2000);
  if (iVar2 == 4) {
    param_1[1] = (short)((uint)param_2 >> 0x10);
    FUN_08005544(0x2000);
  }
  uVar1 = DAT_40022010;
  DAT_40022010 = uVar1 & 0x1ffe;
  return;
}



/* ==== 0800552c FUN_0800552c ==== */

void FUN_0800552c(void)

{
  DAT_40022004 = 0x45670123;
  DAT_40022004 = 0xcdef89ab;
  return;
}



/* ==== 08005544 FUN_08005544 ==== */

int FUN_08005544(int param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 4;
  uVar1 = DAT_4002200c;
  if ((uVar1 & 1) == 0) {
    uVar1 = DAT_4002200c;
    if ((uVar1 & 4) == 0) {
      uVar1 = DAT_4002200c;
      if ((uVar1 & 0x10) != 0) {
        iVar2 = 3;
      }
    }
    else {
      iVar2 = 2;
    }
  }
  else {
    do {
      if (param_1 == 0) {
        return 5;
      }
      uVar1 = DAT_4002200c;
      iVar2 = 4;
      if ((uVar1 & 1) == 0) {
        uVar1 = DAT_4002200c;
        if ((uVar1 & 4) == 0) {
          uVar1 = DAT_4002200c;
          if ((uVar1 & 0x10) != 0) {
            iVar2 = 3;
          }
        }
        else {
          iVar2 = 2;
        }
      }
      else {
        iVar2 = 1;
      }
      param_1 = param_1 + -1;
    } while (iVar2 == 1);
  }
  if (param_1 == 0) {
    return 5;
  }
  return iVar2;
}



/* ==== 080055a8 FUN_080055a8 ==== */

void FUN_080055a8(uint *param_1,ushort *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar1 = 0;
  uVar4 = *(byte *)((int)param_2 + 3) & 0xf;
  if ((*(byte *)((int)param_2 + 3) & 0x10) != 0) {
    uVar4 = (byte)param_2[1] | uVar4;
  }
  if ((*param_2 & 0xff) != 0) {
    uVar3 = *param_1;
    do {
      uVar2 = 1 << (uVar1 & 0xff);
      if ((*param_2 & uVar2) == uVar2) {
        uVar3 = uVar3 & ~(0xf << (uVar1 << 2 & 0xff)) | uVar4 << (uVar1 << 2 & 0xff);
        if (*(char *)((int)param_2 + 3) == '(') {
          param_1[5] = uVar2;
        }
        else if (*(char *)((int)param_2 + 3) == 'H') {
          param_1[4] = uVar2;
        }
      }
      uVar1 = uVar1 + 1;
    } while (uVar1 < 8);
    *param_1 = uVar3;
  }
  if (*param_2 < 0x100) {
    return;
  }
  uVar3 = param_1[1];
  uVar1 = 0;
  do {
    uVar2 = 1 << (uVar1 + 8 & 0xff);
    if ((*param_2 & uVar2) == uVar2) {
      uVar3 = uVar3 & ~(0xf << (uVar1 << 2 & 0xff)) | uVar4 << (uVar1 << 2 & 0xff);
      if (*(char *)((int)param_2 + 3) == '(') {
        param_1[5] = uVar2;
      }
      if (*(char *)((int)param_2 + 3) == 'H') {
        param_1[4] = uVar2;
      }
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 8);
  param_1[1] = uVar3;
  return;
}



/* ==== 08005658 FUN_08005658 ==== */

void FUN_08005658(uint param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  if ((param_1 & 0x80000000) == 0) {
    uVar2 = DAT_40010004;
  }
  else {
    uVar2 = DAT_4001001c;
  }
  uVar3 = (param_1 & 0xffff) << ((param_1 >> 0x15 & 0xf) << 4);
  if ((~param_1 & 0x300000) == 0) {
    uVar1 = DAT_40010004;
    uVar2 = uVar2 & 0xf0ffffff;
    DAT_40010004 = uVar1 & 0xf0ffffff;
  }
  else {
    uVar1 = uVar3;
    if ((param_1 & 0x100000) != 0) {
      uVar1 = 3 << ((param_1 & 0xfffff) >> 0x10);
    }
    uVar2 = uVar2 & ~uVar1 | 0xf000000;
  }
  if (param_2 != 0) {
    uVar2 = uVar3 | uVar2;
  }
  if ((param_1 & 0x80000000) == 0) {
    DAT_40010004 = uVar2;
  }
  else {
    DAT_4001001c = uVar2;
  }
  return;
}



/* ==== 080056c4 FUN_080056c4 ==== */

void FUN_080056c4(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x14) = param_2;
  return;
}



/* ==== 080056c8 FUN_080056c8 ==== */

void FUN_080056c8(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x10) = param_2;
  return;
}



/* ==== 080056cc FUN_080056cc ==== */

void FUN_080056cc(undefined2 *param_1)

{
  *param_1 = 0xffff;
  *(undefined1 *)(param_1 + 1) = 2;
  *(undefined1 *)((int)param_1 + 3) = 4;
  return;
}



/* ==== 080056dc vec-13_080056dc ==== */

void vec_13_080056dc(void)

{
  uint uVar1;
  
  uVar1 = DAT_e000edf0;
  if ((uVar1 & 1) != 0) {
    software_bkpt(0);
  }
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 080056ec FUN_080056ec ==== */

void FUN_080056ec(byte *param_1)

{
  byte bVar1;
  uint uVar2;
  
  bVar1 = *param_1;
  if (param_1[3] == 0) {
    *(int *)(&DAT_e000e180 + (uint)(bVar1 >> 5) * 4) = 1 << (bVar1 & 0x1f);
    return;
  }
  uVar2 = DAT_e000ed0c;
  uVar2 = 0x700 - (uVar2 & 0x700) >> 8;
  (&DAT_e000e400)[bVar1] = (char)((0xfU >> (uVar2 & 0xff) & (uint)param_1[2] | (uint)param_1[1] << (4 - uVar2 & 0xff)) << 4);
  *(int *)(&DAT_e000e100 + (uint)(*param_1 >> 5) * 4) = 1 << (*param_1 & 0x1f);
  return;
}



/* ==== 0800575c FUN_0800575c ==== */

void FUN_0800575c(uint param_1)

{
  DAT_e000ed0c = param_1 | 0x5fa0000;
  return;
}



/* ==== 08005770 FUN_08005770 ==== */

void FUN_08005770(uint param_1,uint param_2)

{
  DAT_e000ed08 = param_1 | param_2 & 0x1fffff80;
  return;
}



/* ==== 08005788 FUN_08005788 ==== */

void FUN_08005788(void)

{
  uint uVar1;
  
  FUN_08005838();
  DAT_2000004c = 0;
  DAT_20000016 = 0;
  DAT_20000017 = 0;
  DAT_2000001c = 0;
  DAT_2000001b = 0;
  DAT_20000020 = 0;
  DAT_20000030 = 0;
  DAT_2000002c = 0;
  DAT_20000028 = 0;
  DAT_20000015 = 0;
  DAT_2000001a = 0;
  uVar1 = 0;
  do {
    (&DAT_20000050)[uVar1] = 0;
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 6);
  DAT_20000018 = 0;
  DAT_20000019 = 0;
  DAT_2000003c = 0;
  DAT_20000034 = 0;
  FUN_08006018();
  FUN_08005fc0();
  FUN_0800608c();
  FUN_080060cc();
  FUN_08005bbc(&LAB_08006254_1,0,&DAT_20000d1c,0x2b,0xffff,&DAT_20000b20,0x80,0,3);
  FUN_08005bbc(&LAB_08006270_1,0,&DAT_20000b1c,0x2a,0xfffe,&DAT_20000920,0x80,0,3);
  FUN_0800583a();
  return;
}



/* ==== 08005838 FUN_08005838 ==== */

void FUN_08005838(void)

{
  return;
}



/* ==== 0800583a FUN_0800583a ==== */

void FUN_0800583a(void)

{
  return;
}



/* ==== 0800583c FUN_0800583c ==== */

void FUN_0800583c(void)

{
  if ((DAT_2000001b == '\x01') && (DAT_20000016 != -1)) {
    DAT_20000016 = DAT_20000016 + '\x01';
  }
  return;
}



/* ==== 080058b0 FUN_080058b0 ==== */

undefined1 * FUN_080058b0(undefined4 param_1)

{
  undefined1 *puVar1;
  
  if (DAT_20000016 != '\0') {
    return (undefined1 *)0x0;
  }
  FUN_0800424c();
  puVar1 = DAT_20000024;
  if (DAT_20000024 != (undefined1 *)0x0) {
    DAT_20000024 = *(undefined1 **)(DAT_20000024 + 4);
  }
  FUN_08004254();
  if (puVar1 != (undefined1 *)0x0) {
    *puVar1 = 1;
    *(undefined2 *)(puVar1 + 8) = 0;
    *(undefined4 *)(puVar1 + 4) = param_1;
    *(undefined1 **)(puVar1 + 0x14) = &LAB_080058ec;
    FUN_08005fac(puVar1);
  }
  return puVar1;
}



/* ==== 080058f0 FUN_080058f0 ==== */

int FUN_080058f0(char *param_1,undefined4 param_2,undefined1 *param_3)

{
  int iVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  int iVar4;
  
  if (*param_1 == '\x01') {
    if (DAT_20000016 == '\0') {
      if (DAT_20000017 == '\0') {
        uVar3 = FUN_0800424c();
        iVar1 = DAT_20000034;
        iVar4 = *(int *)(param_1 + 4);
        if (iVar4 == 0) {
          *(byte *)(DAT_20000034 + 0x2c) = *(byte *)(DAT_20000034 + 0x2c) | 2;
          *(undefined1 *)(iVar1 + 0x2d) = 0;
          *(undefined4 *)(iVar1 + 0x28) = param_2;
          FUN_08005f64(param_1);
          FUN_08004254(uVar3);
          FUN_0800610c();
          uVar3 = FUN_0800424c();
          if (*(char *)(DAT_20000034 + 0x2d) == '\0') {
            iVar4 = *(int *)(DAT_20000034 + 0x24);
            *param_3 = 0;
          }
          else {
            if (*(char *)(DAT_20000034 + 0x2d) == '\x02') {
              uVar2 = 0xe;
            }
            else {
              FUN_08005f1c(DAT_20000034,param_1);
              uVar2 = 10;
            }
            *param_3 = uVar2;
          }
          iVar1 = DAT_20000034;
          *(undefined1 *)(DAT_20000034 + 0x2c) = 0;
          *(undefined1 *)(iVar1 + 0x2d) = 0;
          *(undefined4 *)(iVar1 + 0x1c) = 0;
          *(undefined4 *)(iVar1 + 0x20) = 0;
          *(undefined4 *)(iVar1 + 0x24) = 0;
          FUN_08004254(uVar3);
        }
        else {
          param_1[4] = '\0';
          param_1[5] = '\0';
          param_1[6] = '\0';
          param_1[7] = '\0';
          FUN_08004254(uVar3);
          *param_3 = 0;
        }
        return iVar4;
      }
      uVar2 = 0xd;
    }
    else {
      uVar2 = 2;
    }
  }
  else {
    uVar2 = 1;
  }
  *param_3 = uVar2;
  return 0;
}



/* ==== 080059b4 FUN_080059b4 ==== */

undefined4 FUN_080059b4(char *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  if (*param_1 != '\x01') {
    return 1;
  }
  uVar1 = FUN_0800424c();
  if (param_1[10] == '\0') {
    if (*(int *)(param_1 + 4) != 0) {
      FUN_08004254(uVar1);
      return 0x14;
    }
    *(undefined4 *)(param_1 + 4) = param_2;
    FUN_08004254(uVar1);
  }
  else {
    FUN_08005eac(param_1,param_2,2,0);
    FUN_08004254(uVar1);
    FUN_0800610c();
  }
  return 0;
}



/* ==== 08005a00 FUN_08005a00 ==== */

void FUN_08005a00(void)

{
  bool bVar1;
  
  if (DAT_2000001b != '\0') {
    return;
  }
  FUN_08006154();
  DAT_e000ed22 = 0xff;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setProcessStackPointer(0);
  }
  DAT_e000ed04 = 0x10000000;
  enableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 08005a30 FUN_08005a30 ==== */

void FUN_08005a30(void)

{
  FUN_08005d48(2);
  FUN_0800424c();
  DAT_20000030 = 0;
  FUN_08004254();
  FUN_08005d48(10);
  FUN_0800424c();
  DAT_20000028 = DAT_20000030;
  DAT_20000015 = 1;
  FUN_08004254();
  return;
}



/* ==== 08005a64 FUN_08005a64 ==== */

void FUN_08005a64(void)

{
  return;
}



/* ==== 08005a68 FUN_08005a68 ==== */

undefined4 FUN_08005a68(uint param_1,uint param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int *piVar9;
  uint uVar10;
  byte bVar11;
  
  uVar5 = FUN_0800424c();
  if ((&DAT_20000d20)[param_2] == 0) {
    if (param_1 == 0xff) {
      param_1 = (uint)*(byte *)(DAT_20000034 + 0x2e);
    }
    iVar8 = (&DAT_20000d20)[param_1];
    if (iVar8 == 0) {
      FUN_08004254(uVar5);
      uVar5 = 0x29;
    }
    else if (iVar8 == 1) {
      FUN_08004254(uVar5);
      uVar5 = 0x43;
    }
    else {
      uVar7 = param_2 >> 3;
      bVar4 = (byte)(1 << (param_2 & 7));
      (&DAT_20000d20)[param_1] = 0;
      (&DAT_20000d20)[param_2] = iVar8;
      uVar10 = (uint)*(byte *)(iVar8 + 0x30);
      bVar1 = *(byte *)(iVar8 + 0x31);
      bVar2 = *(byte *)(iVar8 + 0x32);
      bVar3 = (byte)(1 << (uVar7 & 0xff));
      if (((&DAT_20000050)[uVar10] & bVar1) != 0) {
        bVar11 = (&DAT_20000050)[uVar10] & ~bVar1;
        (&DAT_20000050)[uVar10] = bVar11;
        if (bVar11 == 0) {
          DAT_2000001a = DAT_2000001a & ~bVar2;
        }
        DAT_2000001a = DAT_2000001a | bVar3;
        (&DAT_20000050)[uVar7] = (&DAT_20000050)[uVar7] | bVar4;
      }
      iVar6 = *(int *)(iVar8 + 0x1c);
      if (iVar6 != 0) {
        bVar11 = *(byte *)(iVar6 + uVar10 + 0xb) & ~bVar1;
        *(byte *)(iVar6 + uVar10 + 0xb) = bVar11;
        if (bVar11 == 0) {
          *(byte *)(iVar6 + 10) = *(byte *)(iVar6 + 10) & ~bVar2;
        }
        *(byte *)(iVar6 + 10) = *(byte *)(iVar6 + 10) | bVar3;
        *(byte *)(iVar6 + uVar7 + 0xb) = *(byte *)(iVar6 + uVar7 + 0xb) | bVar4;
      }
      piVar9 = *(int **)(iVar8 + 0x20);
      if (piVar9 != (int *)0x0) {
        iVar6 = *piVar9;
        while (iVar6 != 0) {
          bVar11 = *(byte *)(iVar6 + uVar10 + 0xb) & ~bVar1;
          *(byte *)(iVar6 + uVar10 + 0xb) = bVar11;
          if (bVar11 == 0) {
            *(byte *)(iVar6 + 10) = *(byte *)(iVar6 + 10) & ~bVar2;
          }
          *(byte *)(iVar6 + 10) = *(byte *)(iVar6 + 10) | bVar3;
          *(byte *)(iVar6 + uVar7 + 0xb) = *(byte *)(iVar6 + uVar7 + 0xb) | bVar4;
          piVar9 = piVar9 + 1;
          iVar6 = *piVar9;
        }
      }
      *(char *)(iVar8 + 0x2e) = (char)param_2;
      *(char *)(iVar8 + 0x30) = (char)uVar7;
      *(char *)(iVar8 + 0x2f) = (char)(param_2 & 7);
      *(byte *)(iVar8 + 0x32) = bVar3;
      *(byte *)(iVar8 + 0x31) = bVar4;
      FUN_08004254(uVar5);
      if (DAT_2000001b == '\x01') {
        FUN_0800610c();
      }
      uVar5 = 0;
    }
  }
  else {
    FUN_08004254(uVar5);
    uVar5 = 0x28;
  }
  return uVar5;
}



/* ==== 08005bbc FUN_08005bbc ==== */

int FUN_08005bbc(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,undefined4 param_5,undefined4 param_6,undefined4 param_7,
                undefined4 param_8,undefined4 param_9)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  uVar3 = param_3;
  iVar1 = param_4;
  FUN_0800424c();
  if (DAT_20000016 == '\0') {
    if ((&DAT_20000d20)[param_4] == 0) {
      (&DAT_20000d20)[param_4] = 1;
      FUN_08004254();
      FUN_08006304(param_6,param_7,param_9);
      uVar2 = FUN_08005cd0(param_1,param_2,param_3,param_9);
      iVar1 = FUN_08006174(param_4,uVar2,param_6,param_5,param_7,param_8,param_9,param_1,param_2,uVar3,iVar1);
      if (iVar1 == 0) {
        if (DAT_2000001b == '\x01') {
          FUN_0800610c();
        }
      }
      else {
        FUN_0800424c();
        (&DAT_20000d20)[param_4] = 0;
        FUN_08004254();
      }
    }
    else {
      FUN_08004254();
      iVar1 = 0x28;
    }
  }
  else {
    FUN_08004254();
    iVar1 = 0x3c;
  }
  return iVar1;
}



/* ==== 08005c54 FUN_08005c54 ==== */

void FUN_08005c54(void)

{
  return;
}



/* ==== 08005c56 FUN_08005c56 ==== */

void FUN_08005c56(void)

{
  return;
}



/* ==== 08005c58 FUN_08005c58 ==== */

void FUN_08005c58(void)

{
  return;
}



/* ==== 08005c5c FUN_08005c5c ==== */

undefined4 FUN_08005c5c(uint param_1,int *param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  
  *param_2 = 0;
  param_2[1] = 0;
  uVar1 = FUN_0800424c();
  if (param_1 == 0xff) {
    param_1 = (uint)*(byte *)(DAT_20000034 + 0x2e);
  }
  iVar2 = (&DAT_20000d20)[param_1];
  if ((iVar2 == 0) || (iVar2 == 1)) {
    FUN_08004254(uVar1);
    uVar1 = 0x43;
  }
  else if ((*(byte *)(iVar2 + 0x10) & 1) == 0) {
    FUN_08004254(uVar1);
    uVar1 = 0x45;
  }
  else {
    piVar5 = *(int **)(iVar2 + 8);
    iVar4 = *(int *)(iVar2 + 0xc);
    iVar2 = 0;
    FUN_08004254(uVar1);
    while (iVar3 = *piVar5, piVar5 = piVar5 + 1, iVar3 == 0) {
      iVar2 = iVar2 + 1;
    }
    *param_2 = iVar2 << 2;
    param_2[1] = (iVar4 - iVar2) * 4;
    uVar1 = 0;
  }
  return uVar1;
}



/* ==== 08005cd0 FUN_08005cd0 ==== */

undefined4 * FUN_08005cd0(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

{
  *param_3 = 0x1000000;
  param_3[-1] = param_1;
  param_3[-2] = 0xfffffffe;
  param_3[-3] = 0x12121212;
  param_3[-4] = 0x3030303;
  param_3[-5] = 0x2020202;
  param_3[-6] = 0x1010101;
  param_3[-7] = param_2;
  param_3[-8] = 0x11111111;
  param_3[-9] = 0x10101010;
  param_3[-10] = 0x9090909;
  param_3[-0xb] = 0x8080808;
  param_3[-0xc] = 0x7070707;
  param_3[-0xd] = 0x6060606;
  param_3[-0xe] = 0x5050505;
  param_3[-0xf] = 0x4040404;
  return param_3 + -0xf;
}



/* ==== 08005d44 FUN_08005d44 ==== */

void FUN_08005d44(void)

{
  return;
}



/* ==== 08005d48 FUN_08005d48 ==== */

void FUN_08005d48(int param_1)

{
  int iVar1;
  byte bVar2;
  undefined4 uVar3;
  
  if (((DAT_20000016 != '\0') || (DAT_20000017 != '\0')) || (param_1 == 0)) {
    return;
  }
  uVar3 = FUN_0800424c();
  iVar1 = DAT_20000034;
  bVar2 = (&DAT_20000050)[*(byte *)(DAT_20000034 + 0x30)] & ~*(byte *)(DAT_20000034 + 0x31);
  (&DAT_20000050)[*(byte *)(DAT_20000034 + 0x30)] = bVar2;
  if (bVar2 == 0) {
    DAT_2000001a = DAT_2000001a & ~*(byte *)(iVar1 + 0x32);
  }
  *(int *)(iVar1 + 0x28) = param_1;
  FUN_08004254(uVar3);
  FUN_0800610c();
  return;
}



/* ==== 08005da0 FUN_08005da0 ==== */

void FUN_08005da0(undefined4 param_1)

{
  FUN_0800424c();
  DAT_2000004c = param_1;
  FUN_08004254();
  return;
}



/* ==== 08005db8 FUN_08005db8 ==== */

void FUN_08005db8(void)

{
  int iVar1;
  int iVar2;
  
  FUN_0800424c();
  DAT_2000004c = DAT_2000004c + 1;
  FUN_08004254();
  if (DAT_2000001b == '\x01') {
    if (DAT_2000001d != '\0') {
      if (DAT_2000001d == '\x01') {
        return;
      }
      if (DAT_2000001d == '\x02') {
        DAT_2000001d = '\x01';
      }
      else {
        DAT_2000001d = '\0';
      }
    }
    iVar2 = DAT_20000040;
    while (*(char *)(iVar2 + 0x2e) != '+') {
      FUN_0800424c();
      if ((*(int *)(iVar2 + 0x28) != 0) && (iVar1 = *(int *)(iVar2 + 0x28) + -1, *(int *)(iVar2 + 0x28) = iVar1, iVar1 == 0)) {
        if ((*(byte *)(iVar2 + 0x2c) & 0x37) == 0) {
          *(undefined1 *)(iVar2 + 0x2d) = 0;
        }
        else {
          *(byte *)(iVar2 + 0x2c) = *(byte *)(iVar2 + 0x2c) & 200;
          *(undefined1 *)(iVar2 + 0x2d) = 1;
        }
        if (-1 < (int)((uint)*(byte *)(iVar2 + 0x2c) << 0x1c)) {
          DAT_2000001a = *(byte *)(iVar2 + 0x32) | DAT_2000001a;
          (&DAT_20000050)[*(byte *)(iVar2 + 0x30)] = (&DAT_20000050)[*(byte *)(iVar2 + 0x30)] | *(byte *)(iVar2 + 0x31);
        }
      }
      iVar2 = *(int *)(iVar2 + 0x14);
      FUN_08004254();
    }
  }
  return;
}



/* ==== 08005e54 FUN_08005e54 ==== */

undefined4 FUN_08005e54(void)

{
  return DAT_20000000;
}



/* ==== 08005e60 vec-1_08005e60 ==== */

void vec_1_08005e60(void)

{
  char cVar1;
  undefined4 uVar2;
  bool bVar3;
  
  FUN_0800424c();
  DAT_20000016 = DAT_20000016 + '\x01';
  FUN_08004254();
  FUN_08005db8();
  if (DAT_2000001b != '\x01') {
    return;
  }
  uVar2 = FUN_0800424c();
  if (((DAT_20000016 == '\0') || (cVar1 = DAT_20000016 + -1, bVar3 = DAT_20000016 == '\x01', DAT_20000016 = cVar1, bVar3)) && (DAT_20000017 == '\0'))
  {
    FUN_08006154();
    DAT_2000003c = (&DAT_20000d20)[DAT_20000019];
    if ((uint)DAT_20000019 != (uint)DAT_20000018) {
      *(int *)(DAT_2000003c + 0x34) = *(int *)(DAT_2000003c + 0x34) + 1;
      DAT_20000020 = DAT_20000020 + 1;
      FUN_08004284();
    }
  }
  FUN_08004254(uVar2);
  return;
}



/* ==== 08005e84 FUN_08005e84 ==== */

void FUN_08005e84(void)

{
  uint uVar1;
  
  uVar1 = FUN_08005e54();
  DAT_e000e014 = uVar1 / 100 - 1;
  uVar1 = DAT_e000e010;
  DAT_e000e010 = uVar1 | 5;
  uVar1 = DAT_e000e010;
  DAT_e000e010 = uVar1 | 2;
  return;
}



/* ==== 08005eac FUN_08005eac ==== */

uint FUN_08005eac(int param_1,undefined4 param_2,uint param_3,undefined1 param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar1 = (uint)(byte)(&DAT_0800aade)[*(byte *)(param_1 + 10)];
  uVar4 = (uint)(byte)(&DAT_0800aade)[*(byte *)(param_1 + uVar1 + 0xb)] + uVar1 * 8 & 0xff;
  iVar3 = (&DAT_20000d20)[uVar4];
  *(undefined4 *)(iVar3 + 0x24) = param_2;
  *(undefined4 *)(iVar3 + 0x28) = 0;
  uVar2 = (uint)*(byte *)(iVar3 + 0x2c) & ~param_3;
  *(char *)(iVar3 + 0x2c) = (char)uVar2;
  *(undefined1 *)(iVar3 + 0x2d) = param_4;
  if (-1 < (int)(uVar2 << 0x1c)) {
    DAT_2000001a = *(byte *)(iVar3 + 0x32) | DAT_2000001a;
    (&DAT_20000050)[uVar1] = (&DAT_20000050)[uVar1] | *(byte *)(iVar3 + 0x31);
  }
  FUN_08005f1c(iVar3,param_1);
  if (*(int *)(iVar3 + 0x20) != 0) {
    FUN_08005f3c(iVar3);
    *(int *)(iVar3 + 0x1c) = param_1;
  }
  return uVar4;
}



/* ==== 08005f1c FUN_08005f1c ==== */

void FUN_08005f1c(int param_1,int param_2)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = param_2 + (uint)*(byte *)(param_1 + 0x30);
  bVar1 = *(byte *)(iVar2 + 0xb) & ~*(byte *)(param_1 + 0x31);
  *(byte *)(iVar2 + 0xb) = bVar1;
  if (bVar1 == 0) {
    *(byte *)(param_2 + 10) = *(byte *)(param_2 + 10) & ~*(byte *)(param_1 + 0x32);
  }
  return;
}



/* ==== 08005f3c FUN_08005f3c ==== */

void FUN_08005f3c(int param_1,int *param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  byte bVar5;
  int iVar6;
  
  bVar3 = *(byte *)(param_1 + 0x30);
  bVar1 = *(byte *)(param_1 + 0x32);
  bVar2 = *(byte *)(param_1 + 0x31);
  iVar4 = *param_2;
  while (iVar4 != 0) {
    iVar6 = iVar4 + (uint)bVar3;
    bVar5 = *(byte *)(iVar6 + 0xb) & ~bVar2;
    *(byte *)(iVar6 + 0xb) = bVar5;
    if (bVar5 == 0) {
      *(byte *)(iVar4 + 10) = *(byte *)(iVar4 + 10) & ~bVar1;
    }
    param_2 = param_2 + 1;
    iVar4 = *param_2;
  }
  return;
}



/* ==== 08005f64 FUN_08005f64 ==== */

void FUN_08005f64(int param_1)

{
  int iVar1;
  byte bVar2;
  uint uVar3;
  
  iVar1 = DAT_20000034;
  *(int *)(DAT_20000034 + 0x1c) = param_1;
  uVar3 = (uint)*(byte *)(iVar1 + 0x30);
  *(byte *)(uVar3 + param_1 + 0xb) = *(byte *)(uVar3 + param_1 + 0xb) | *(byte *)(iVar1 + 0x31);
  iVar1 = DAT_20000034;
  *(byte *)(param_1 + 10) = *(byte *)(param_1 + 10) | *(byte *)(DAT_20000034 + 0x32);
  bVar2 = (&DAT_20000050)[*(byte *)(iVar1 + 0x30)] & ~*(byte *)(iVar1 + 0x31);
  (&DAT_20000050)[*(byte *)(iVar1 + 0x30)] = bVar2;
  if (bVar2 == 0) {
    DAT_2000001a = DAT_2000001a & ~*(byte *)(iVar1 + 0x32);
  }
  return;
}



/* ==== 08005fac FUN_08005fac ==== */

void FUN_08005fac(int param_1)

{
  uint uVar1;
  int iVar2;
  
  *(undefined1 *)(param_1 + 10) = 0;
  uVar1 = 0;
  do {
    iVar2 = param_1 + uVar1;
    uVar1 = uVar1 + 1 & 0xff;
    *(undefined1 *)(iVar2 + 0xb) = 0;
  } while (uVar1 < 6);
  return;
}



/* ==== 08005fc0 FUN_08005fc0 ==== */

void FUN_08005fc0(void)

{
  ushort uVar1;
  uint uVar2;
  
  FUN_08006078(&DAT_20000650,0x2d0);
  uVar2 = 0;
  do {
    uVar1 = (short)uVar2 + 1;
    (&DAT_20000650)[uVar2 * 0x18] = 0;
    (&DAT_20000654)[uVar2 * 6] = &DAT_20000650 + (uint)uVar1 * 0x18;
    (&DAT_20000664)[uVar2 * 6] = &DAT_08006010;
    uVar2 = (uint)uVar1;
  } while (uVar2 < 0x1d);
  (&DAT_20000650)[uVar2 * 0x18] = 0;
  (&DAT_20000654)[uVar2 * 6] = 0;
  (&DAT_20000664)[uVar2 * 6] = &DAT_08006010;
  DAT_20000024 = &DAT_20000650;
  return;
}



/* ==== 08006018 FUN_08006018 ==== */

void FUN_08006018(void)

{
  byte bVar1;
  uint uVar2;
  
  FUN_08006078(&DAT_20000dd0,0x390);
  FUN_08006078(&DAT_20000d20,0xb0);
  uVar2 = 0;
  do {
    bVar1 = (char)uVar2 + 1;
    (&DAT_20000de4)[uVar2 * 0x13] = &DAT_20000dd0 + (uint)bVar1 * 0x4c;
    uVar2 = (uint)bVar1;
  } while (uVar2 < 0xb);
  (&DAT_20000de4)[uVar2 * 0x13] = 0;
  DAT_20000038 = &DAT_20000dd0;
  DAT_20000040 = 0;
  return;
}



/* ==== 08006078 FUN_08006078 ==== */

void FUN_08006078(undefined1 *param_1,uint param_2)

{
  for (; param_2 != 0; param_2 = param_2 - 1 & 0xffff) {
    *param_1 = 0;
    param_1 = param_1 + 1;
  }
  return;
}



/* ==== 0800608c FUN_0800608c ==== */

void FUN_0800608c(void)

{
  uint uVar1;
  uint uVar2;
  
  FUN_08006078(&DAT_20001160,200);
  uVar1 = 0;
  do {
    uVar2 = uVar1 + 1 & 0xffff;
    (&DAT_20001164)[uVar1 * 5] = &DAT_20001174 + uVar1 * 0x14;
    uVar1 = uVar2;
  } while (uVar2 < 9);
  (&DAT_20001164)[uVar2 * 5] = 0;
  DAT_20000044 = &DAT_20001160;
  return;
}



/* ==== 080060cc FUN_080060cc ==== */

void FUN_080060cc(void)

{
  ushort uVar1;
  uint uVar2;
  
  FUN_08006078(&DAT_20001228,0xf0);
  uVar2 = 0;
  do {
    uVar1 = (short)uVar2 + 1;
    (&DAT_20001228)[uVar2 * 6] = &DAT_20001228 + (uint)uVar1 * 6;
    uVar2 = (uint)uVar1;
  } while (uVar2 < 9);
  (&DAT_20001228)[uVar2 * 6] = 0;
  DAT_20000048 = &DAT_20001228;
  return;
}



/* ==== 0800610c FUN_0800610c ==== */

void FUN_0800610c(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_0800424c();
  if ((DAT_20000016 == '\0') && (DAT_20000017 == '\0')) {
    FUN_08006154();
    DAT_2000003c = (&DAT_20000d20)[DAT_20000019];
    if ((uint)DAT_20000019 != (uint)DAT_20000018) {
      *(int *)(DAT_2000003c + 0x34) = *(int *)(DAT_2000003c + 0x34) + 1;
      DAT_20000020 = DAT_20000020 + 1;
      FUN_0800427a();
    }
  }
  FUN_08004254(uVar1);
  return;
}



/* ==== 08006154 FUN_08006154 ==== */

void FUN_08006154(void)

{
  DAT_20000019 = (&DAT_0800aade)[(byte)(&DAT_20000050)[(byte)(&DAT_0800aade)[DAT_2000001a]]] + (&DAT_0800aade)[DAT_2000001a] * '\b';
  return;
}



/* ==== 08006174 FUN_08006174 ==== */

undefined4
FUN_08006174(uint param_1,undefined4 param_2,undefined4 param_3,undefined2 param_4,undefined4 param_5,undefined4 param_6,undefined2 param_7)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  FUN_0800424c();
  puVar2 = DAT_20000038;
  if (DAT_20000038 == (undefined4 *)0x0) {
    FUN_08004254();
    uVar3 = 0x42;
  }
  else {
    piVar1 = DAT_20000038 + 5;
    DAT_20000038 = (undefined4 *)*piVar1;
    FUN_08004254();
    *puVar2 = param_2;
    *(char *)((int)puVar2 + 0x2e) = (char)param_1;
    *(undefined1 *)(puVar2 + 0xb) = 0;
    *(undefined1 *)((int)puVar2 + 0x2d) = 0;
    puVar2[10] = 0;
    puVar2[3] = param_5;
    puVar2[1] = param_6;
    puVar2[2] = param_3;
    *(undefined2 *)(puVar2 + 4) = param_7;
    *(undefined2 *)((int)puVar2 + 0x12) = param_4;
    *(char *)(puVar2 + 0xc) = (char)(param_1 >> 3);
    *(char *)((int)puVar2 + 0x2f) = (char)(param_1 & 7);
    *(char *)((int)puVar2 + 0x32) = (char)(1 << (param_1 >> 3 & 0xff));
    *(char *)((int)puVar2 + 0x31) = (char)(1 << (param_1 & 7));
    puVar2[7] = 0;
    puVar2[8] = 0;
    puVar2[9] = 0;
    puVar2[0xd] = 0;
    puVar2[0xf] = 0;
    puVar2[0xe] = 0;
    puVar2[0x10] = 0;
    puVar2[0x11] = 0;
    puVar2[0x12] = 0;
    FUN_08005a64(puVar2);
    FUN_08005c54(puVar2);
    uVar3 = FUN_0800424c();
    (&DAT_20000d20)[param_1] = puVar2;
    *piVar1 = (int)DAT_20000040;
    puVar2[6] = 0;
    if (DAT_20000040 != (undefined4 *)0x0) {
      DAT_20000040[6] = puVar2;
    }
    DAT_20000040 = puVar2;
    DAT_2000001a = *(byte *)((int)puVar2 + 0x32) | DAT_2000001a;
    (&DAT_20000050)[*(byte *)(puVar2 + 0xc)] = (&DAT_20000050)[*(byte *)(puVar2 + 0xc)] | *(byte *)((int)puVar2 + 0x31);
    DAT_2000001c = DAT_2000001c + '\x01';
    FUN_08004254(uVar3);
    uVar3 = 0;
  }
  return uVar3;
}



/* ==== 080062cc FUN_080062cc ==== */

void FUN_080062cc(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  undefined4 uStack_18;
  undefined4 local_14;
  
  uVar2 = 0;
  uStack_18 = param_3;
  local_14 = param_4;
  do {
    iVar1 = FUN_08005c5c(uVar2,&uStack_18);
    if (((iVar1 == 0) && (iVar1 = (&DAT_20000d20)[uVar2], iVar1 != 0)) && (iVar1 != 1)) {
      *(int *)(iVar1 + 0x40) = *(int *)(iVar1 + 8) + *(int *)(iVar1 + 0xc) * 4;
      *(undefined4 *)(iVar1 + 0x44) = local_14;
    }
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0x2c);
  return;
}



/* ==== 08006304 FUN_08006304 ==== */

void FUN_08006304(undefined4 *param_1,int param_2,uint param_3)

{
  if (((param_3 & 1) != 0) && ((int)(param_3 << 0x1e) < 0)) {
    for (; param_2 != 0; param_2 = param_2 + -1) {
      *param_1 = 0;
      param_1 = param_1 + 1;
    }
  }
  return;
}



/* ==== 0800631c FUN_0800631c ==== */

void FUN_0800631c(undefined4 param_1)

{
  DAT_420e0020 = param_1;
  return;
}



/* ==== 08006328 FUN_08006328 ==== */

void FUN_08006328(uint param_1)

{
  uint uVar1;
  
  uVar1 = DAT_40021004;
  DAT_40021004 = param_1 | uVar1 & 0xffff3fff;
  return;
}



/* ==== 0800633c FUN_0800633c ==== */

void FUN_0800633c(uint param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = DAT_40021014;
  if (param_2 == 0) {
    param_1 = uVar1 & ~param_1;
  }
  else {
    param_1 = param_1 | uVar1;
  }
  DAT_40021014 = param_1;
  return;
}



/* ==== 08006354 FUN_08006354 ==== */

void FUN_08006354(uint param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = DAT_4002101c;
  if (param_2 == 0) {
    param_1 = uVar1 & ~param_1;
  }
  else {
    param_1 = param_1 | uVar1;
  }
  DAT_4002101c = param_1;
  return;
}



/* ==== 0800636c FUN_0800636c ==== */

void FUN_0800636c(uint param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = DAT_40021018;
  if (param_2 == 0) {
    param_1 = uVar1 & ~param_1;
  }
  else {
    param_1 = param_1 | uVar1;
  }
  DAT_40021018 = param_1;
  return;
}



/* ==== 08006384 FUN_08006384 ==== */

void FUN_08006384(uint param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = DAT_4002100c;
  if (param_2 == 0) {
    param_1 = uVar1 & ~param_1;
  }
  else {
    param_1 = param_1 | uVar1;
  }
  DAT_4002100c = param_1;
  return;
}



/* ==== 0800639c FUN_0800639c ==== */

void FUN_0800639c(uint *param_1)

{
  sbyte sVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = DAT_40021004;
  uVar4 = uVar4 & 0xc;
  if ((uVar4 == 0 || uVar4 == 4) || (uVar4 != 8)) {
    *param_1 = 8000000;
  }
  else {
    uVar4 = DAT_40021004;
    uVar3 = DAT_40021004;
    iVar2 = ((uVar4 & 0x3c0000) >> 0x12) + 2;
    if (((uVar3 & 0x10000) == 0) || (uVar4 = DAT_40021004, (uVar4 & 0x20000) != 0)) {
      *param_1 = iVar2 * 4000000;
    }
    else {
      *param_1 = iVar2 * 8000000;
    }
  }
  uVar4 = DAT_40021004;
  uVar3 = *param_1 >> (&DAT_20000640)[(uVar4 & 0xf0) >> 4];
  param_1[1] = uVar3;
  uVar4 = DAT_40021004;
  param_1[2] = uVar3 >> (&DAT_20000640)[(uVar4 & 0x700) >> 8];
  uVar4 = DAT_40021004;
  sVar1 = (&DAT_20000640)[(uVar4 & 0x3800) >> 0xb];
  param_1[3] = uVar3 >> sVar1;
  uVar4 = DAT_40021004;
  param_1[4] = (uVar3 >> sVar1) / (uint)(byte)(&DAT_2000063c)[(uVar4 & 0xc000) >> 0xe];
  return;
}



/* ==== 0800644c FUN_0800644c ==== */

void FUN_0800644c(int param_1)

{
  undefined1 uVar1;
  
  DAT_40021020 = 0;
  DAT_40021020 = 0;
  uVar1 = 1;
  if (param_1 != 1) {
    if (param_1 != 4) {
      return;
    }
    uVar1 = 5;
  }
  DAT_40021020 = uVar1;
  return;
}



/* ==== 08006470 FUN_08006470 ==== */

void FUN_08006470(ushort *param_1,int param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = *param_1 & 0xffbf;
  }
  else {
    uVar1 = *param_1 | 0x40;
  }
  *param_1 = uVar1;
  return;
}



/* ==== 08006482 FUN_08006482 ==== */

void FUN_08006482(int param_1,ushort param_2,int param_3)

{
  if (param_3 == 0) {
    param_2 = *(ushort *)(param_1 + 4) & ~param_2;
  }
  else {
    param_2 = param_2 | *(ushort *)(param_1 + 4);
  }
  *(ushort *)(param_1 + 4) = param_2;
  return;
}



/* ==== 08006492 FUN_08006492 ==== */

void FUN_08006492(ushort *param_1,ushort *param_2)

{
  *param_1 = *param_1 & 0x3040 | *param_2 | param_2[1] | param_2[2] | param_2[3] | param_2[4] | param_2[5] | param_2[6] | param_2[7];
  param_1[0xe] = param_1[0xe] & 0xf7ff;
  param_1[8] = param_2[8];
  return;
}



/* ==== 080064e8 FUN_080064e8 ==== */

void FUN_080064e8(void)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int local_8;
  
  local_8 = 0;
  uVar1 = DAT_40021000;
  DAT_40021000 = uVar1 | 1;
  do {
    uVar1 = DAT_40021000;
    local_8 = local_8 + 1;
    if ((uVar1 & 2) != 0) break;
  } while (local_8 != 0x500);
  iVar2 = DAT_40021000;
  if (-1 < iVar2 << 0x1e) {
    return;
  }
  uVar3 = DAT_40021004;
  DAT_40021004 = uVar3;
  uVar1 = DAT_40021004;
  DAT_40021004 = uVar1 | 0x380000;
  uVar1 = DAT_40022000;
  DAT_40022000 = uVar1 | 0x10;
  uVar1 = DAT_40022000;
  DAT_40022000 = uVar1 & 0xfffffffc;
  uVar1 = DAT_40022000;
  DAT_40022000 = uVar1 | 2;
  uVar3 = DAT_40021004;
  DAT_40021004 = uVar3;
  uVar3 = DAT_40021004;
  DAT_40021004 = uVar3;
  uVar1 = DAT_40021004;
  DAT_40021004 = uVar1 | 0x400;
  uVar1 = DAT_40021000;
  DAT_40021000 = uVar1 | 0x1000000;
  do {
    iVar2 = DAT_40021000;
  } while (-1 < iVar2 << 6);
  uVar1 = DAT_40021004;
  DAT_40021004 = uVar1 & 0xfffffffc;
  uVar1 = DAT_40021004;
  DAT_40021004 = uVar1 | 2;
  do {
    uVar1 = DAT_40021004;
  } while ((uVar1 & 0xf) >> 2 != 2);
  return;
}



/* ==== 0800658c FUN_0800658c ==== */

void FUN_0800658c(void)

{
  uint uVar1;
  
  uVar1 = DAT_40021000;
  DAT_40021000 = uVar1 | 1;
  uVar1 = DAT_40021004;
  DAT_40021004 = uVar1 & 0xf8ff0000;
  uVar1 = DAT_40021000;
  DAT_40021000 = uVar1 & 0xfef6ffff;
  uVar1 = DAT_40021000;
  DAT_40021000 = uVar1 & 0xfffbffff;
  uVar1 = DAT_40021004;
  DAT_40021004 = uVar1 & 0xff80ffff;
  DAT_40021008 = 0x9f0000;
  FUN_080064e8();
  DAT_e000ed08 = 0x8000000;
  return;
}



/* ==== 080065dc vec28_080065dc ==== */

void vec28_080065dc(void)

{
  ushort uVar1;
  
  uVar1 = DAT_40000010;
  if ((uVar1 & 1) == 0) {
    return;
  }
  DAT_40000010 = 0xfffe;
  if (DAT_2000011c < 0x40) {
    *(uint *)((DAT_20000119 & 1) * 0x100 + 0x200025c8 + DAT_2000011c * 4) = (uint)(DAT_2000010e >> 4) << 0x10;
    DAT_2000011c = DAT_2000011c + 1;
    return;
  }
  DAT_20000119 = DAT_20000119 + 1;
  DAT_2000011c = 0;
  DAT_20000118 = 1;
  return;
}



/* ==== 080065f4 vec54_080065f4 ==== */

void vec54_080065f4(void)

{
  ushort uVar1;
  char cVar2;
  undefined4 uVar3;
  bool bVar4;
  
  uVar1 = DAT_40001010;
  if ((uVar1 & 1) == 0) {
    return;
  }
  FUN_0800583c();
  DAT_40001010 = 0xfffe;
  DAT_20000064 = DAT_20000064 + 1;
  if (0x13 < DAT_20000064) {
    DAT_20000064 = 1;
    if (DAT_20000058 != 0) {
      FUN_080059b4(DAT_20000058,1);
    }
  }
  DAT_20000068 = DAT_20000068 + 1;
  if (4 < DAT_20000068) {
    DAT_20000068 = 1;
    if (DAT_2000005c != 0) {
      FUN_080059b4(DAT_2000005c,1);
    }
  }
  DAT_20000066 = DAT_20000066 + 1;
  if (200 < DAT_20000066) {
    DAT_20000066 = 1;
    if (DAT_20000060 != 0) {
      FUN_080059b4(DAT_20000060,1);
    }
  }
  if (DAT_2000001b != '\x01') {
    return;
  }
  uVar3 = FUN_0800424c();
  if (((DAT_20000016 == '\0') || (cVar2 = DAT_20000016 + -1, bVar4 = DAT_20000016 == '\x01', DAT_20000016 = cVar2, bVar4)) && (DAT_20000017 == '\0'))
  {
    FUN_08006154();
    DAT_2000003c = (&DAT_20000d20)[DAT_20000019];
    if ((uint)DAT_20000019 != (uint)DAT_20000018) {
      *(int *)(DAT_2000003c + 0x34) = *(int *)(DAT_2000003c + 0x34) + 1;
      DAT_20000020 = DAT_20000020 + 1;
      FUN_08004284();
    }
  }
  FUN_08004254(uVar3);
  return;
}



/* ==== 08006678 FUN_08006678 ==== */

void FUN_08006678(ushort *param_1,int param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = *param_1 & 0xff7f;
  }
  else {
    uVar1 = *param_1 | 0x80;
  }
  *param_1 = uVar1;
  return;
}



/* ==== 0800668a FUN_0800668a ==== */

void FUN_0800668a(int param_1,ushort *param_2)

{
  *(ushort *)(param_1 + 0x44) = param_2[6] | *param_2 | param_2[1] | param_2[2] | param_2[3] | param_2[4] | param_2[5];
  return;
}



/* ==== 080066ae FUN_080066ae ==== */

void FUN_080066ae(int param_1,ushort param_2)

{
  *(ushort *)(param_1 + 0x10) = ~param_2;
  return;
}



/* ==== 080066b4 FUN_080066b4 ==== */

void FUN_080066b4(ushort *param_1,int param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = *param_1 & 0xfffe;
  }
  else {
    uVar1 = *param_1 | 1;
  }
  *param_1 = uVar1;
  return;
}



/* ==== 080066c6 FUN_080066c6 ==== */

void FUN_080066c6(int param_1,int param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = *(ushort *)(param_1 + 0x44) & 0x7fff;
  }
  else {
    uVar1 = *(ushort *)(param_1 + 0x44) | 0x8000;
  }
  *(ushort *)(param_1 + 0x44) = uVar1;
  return;
}



/* ==== 080066dc FUN_080066dc ==== */

void FUN_080066dc(int param_1,ushort param_2,int param_3)

{
  if (param_3 == 0) {
    param_2 = *(ushort *)(param_1 + 0xc) & ~param_2;
  }
  else {
    param_2 = param_2 | *(ushort *)(param_1 + 0xc);
  }
  *(ushort *)(param_1 + 0xc) = param_2;
  return;
}



/* ==== 080066ec FUN_080066ec ==== */

void FUN_080066ec(int param_1,ushort param_2,ushort param_3)

{
  *(ushort *)(param_1 + 0x48) = param_2 | param_3;
  return;
}



/* ==== 080066f4 FUN_080066f4 ==== */

void FUN_080066f4(int param_1,ushort param_2,int param_3)

{
  if (param_3 == 0) {
    param_2 = *(ushort *)(param_1 + 0xc) & ~param_2;
  }
  else {
    param_2 = param_2 | *(ushort *)(param_1 + 0xc);
  }
  *(ushort *)(param_1 + 0xc) = param_2;
  return;
}



/* ==== 08006704 FUN_08006704 ==== */

void FUN_08006704(undefined *param_1,ushort *param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined *puVar4;
  bool bVar5;
  
  *(ushort *)(param_1 + 0x20) = *(ushort *)(param_1 + 0x20) & 0xfffe;
  uVar3 = *(ushort *)(param_1 + 4);
  uVar1 = *param_2;
  uVar2 = *(ushort *)(param_1 + 0x20) & 0xfffd | param_2[4] | param_2[1];
  puVar4 = (undefined *)0x0;
  if (param_1 != &DAT_40012c00) {
    puVar4 = param_1 + -0x40000000;
  }
  if (param_1 != &DAT_40012c00 && puVar4 != (undefined *)0x13400) {
    bVar5 = param_1 == &UNK_40014000 || param_1 == &UNK_40014400;
    if (param_1 != &UNK_40014000 && param_1 != &UNK_40014400) {
      bVar5 = param_1 == &UNK_40014800;
    }
    if (!bVar5) goto LAB_08006778;
  }
  uVar2 = (uVar2 & 0xfff7 | param_2[5]) & 0xfffb | param_2[2];
  uVar3 = uVar3 & 0xfcff | param_2[6] | param_2[7];
LAB_08006778:
  *(ushort *)(param_1 + 4) = uVar3;
  *(ushort *)(param_1 + 0x18) = uVar1 | *(ushort *)(param_1 + 0x18) & 0xff8c;
  *(ushort *)(param_1 + 0x34) = param_2[3];
  *(ushort *)(param_1 + 0x20) = uVar2;
  return;
}



/* ==== 08006788 FUN_08006788 ==== */

void FUN_08006788(int param_1,ushort param_2)

{
  *(ushort *)(param_1 + 0x18) = param_2 | *(ushort *)(param_1 + 0x18) & 0xfff7;
  return;
}



/* ==== 08006794 FUN_08006794 ==== */

void FUN_08006794(undefined *param_1,short *param_2)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  undefined *puVar4;
  
  *(ushort *)(param_1 + 0x20) = *(ushort *)(param_1 + 0x20) & 0xffef;
  uVar3 = *(ushort *)(param_1 + 4);
  sVar1 = *param_2;
  uVar2 = *(ushort *)(param_1 + 0x20) & 0xffdf | param_2[4] << 4 | param_2[1] << 4;
  puVar4 = (undefined *)0x0;
  if (param_1 != &DAT_40012c00) {
    puVar4 = param_1 + -0x40000000;
  }
  if (param_1 == &DAT_40012c00 || puVar4 == (undefined *)0x13400) {
    uVar2 = (uVar2 & 0xff7f | param_2[5] << 4) & 0xffbf | param_2[2] << 4;
    uVar3 = uVar3 & 0xf3ff | param_2[6] << 2 | param_2[7] << 2;
  }
  *(ushort *)(param_1 + 4) = uVar3;
  *(ushort *)(param_1 + 0x18) = *(ushort *)(param_1 + 0x18) & 0x8cff | sVar1 << 8;
  *(short *)(param_1 + 0x38) = param_2[3];
  *(ushort *)(param_1 + 0x20) = uVar2;
  return;
}



/* ==== 08006816 FUN_08006816 ==== */

void FUN_08006816(int param_1,short param_2)

{
  *(ushort *)(param_1 + 0x18) = *(ushort *)(param_1 + 0x18) & 0xf7ff | param_2 << 8;
  return;
}



/* ==== 08006824 FUN_08006824 ==== */

void FUN_08006824(undefined *param_1,ushort *param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined *puVar4;
  
  *(ushort *)(param_1 + 0x20) = *(ushort *)(param_1 + 0x20) & 0xfeff;
  uVar3 = *(ushort *)(param_1 + 4);
  uVar1 = *param_2;
  uVar2 = *(ushort *)(param_1 + 0x20) & 0xfdff | param_2[4] << 8 | param_2[1] << 8;
  puVar4 = (undefined *)0x0;
  if (param_1 != &DAT_40012c00) {
    puVar4 = param_1 + -0x40000000;
  }
  if (param_1 == &DAT_40012c00 || puVar4 == (undefined *)0x13400) {
    uVar2 = (uVar2 & 0xf7ff | param_2[5] << 8) & 0xfbff | param_2[2] << 8;
    uVar3 = uVar3 & 0xcfff | param_2[6] << 4 | param_2[7] << 4;
  }
  *(ushort *)(param_1 + 4) = uVar3;
  *(ushort *)(param_1 + 0x1c) = uVar1 | *(ushort *)(param_1 + 0x1c) & 0xff8c;
  *(ushort *)(param_1 + 0x3c) = param_2[3];
  *(ushort *)(param_1 + 0x20) = uVar2;
  return;
}



/* ==== 080068a4 FUN_080068a4 ==== */

void FUN_080068a4(int param_1,ushort param_2)

{
  *(ushort *)(param_1 + 0x1c) = param_2 | *(ushort *)(param_1 + 0x1c) & 0xfff7;
  return;
}



/* ==== 080068b0 FUN_080068b0 ==== */

void FUN_080068b0(undefined *param_1,short *param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  undefined *puVar5;
  
  *(ushort *)(param_1 + 0x20) = *(ushort *)(param_1 + 0x20) & 0xefff;
  uVar4 = *(ushort *)(param_1 + 4);
  sVar1 = *param_2;
  sVar2 = param_2[4];
  sVar3 = param_2[1];
  puVar5 = (undefined *)0x0;
  if (param_1 != &DAT_40012c00) {
    puVar5 = param_1 + -0x40000000;
  }
  if (param_1 == &DAT_40012c00 || puVar5 == (undefined *)0x13400) {
    uVar4 = uVar4 & 0xbfff | param_2[6] << 6;
  }
  *(ushort *)(param_1 + 4) = uVar4;
  *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) & 0x8cff | sVar1 << 8;
  *(short *)(param_1 + 0x40) = param_2[3];
  *(ushort *)(param_1 + 0x20) = *(ushort *)(param_1 + 0x20) & 0xdfff | sVar2 << 0xc | sVar3 << 0xc;
  return;
}



/* ==== 08006914 FUN_08006914 ==== */

void FUN_08006914(int param_1,short param_2)

{
  *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) & 0xf7ff | param_2 << 8;
  return;
}



/* ==== 08006922 FUN_08006922 ==== */

void FUN_08006922(undefined2 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  return;
}



/* ==== 08006938 FUN_08006938 ==== */

void FUN_08006938(ushort *param_1,ushort *param_2)

{
  ushort uVar1;
  ushort *unaff_r4;
  ushort *puVar2;
  bool bVar3;
  
  uVar1 = *param_1;
  if (param_1 == (ushort *)&DAT_40012c00 || param_1 == (ushort *)&UNK_40013400) {
LAB_0800696e:
    uVar1 = uVar1 & 0xff8f | param_2[1];
  }
  else {
    if (param_1 != (ushort *)&DAT_40000000) {
      unaff_r4 = param_1 + -0x20000000;
    }
    if (param_1 == (ushort *)&DAT_40000000 || unaff_r4 == (ushort *)0x400) goto LAB_0800696e;
    puVar2 = (ushort *)0x0;
    if (param_1 != (ushort *)&UNK_40000800) {
      puVar2 = param_1 + -0x20000000;
    }
    if (param_1 == (ushort *)&UNK_40000800 || puVar2 == (ushort *)0xc00) goto LAB_0800696e;
  }
  puVar2 = (ushort *)0x0;
  if (param_1 != (ushort *)&DAT_40001000) {
    puVar2 = param_1 + -0x20000000;
  }
  if (param_1 != (ushort *)&DAT_40001000 && puVar2 != (ushort *)0x1400) {
    uVar1 = uVar1 & 0xfcff | param_2[3];
  }
  *param_1 = uVar1;
  param_1[0x16] = param_2[2];
  param_1[0x14] = *param_2;
  if (param_1 != (ushort *)&DAT_40012c00 && param_1 != (ushort *)&UNK_40013400) {
    bVar3 = param_1 == (ushort *)&UNK_40014000 || param_1 == (ushort *)&UNK_40014400;
    if (param_1 != (ushort *)&UNK_40014000 && param_1 != (ushort *)&UNK_40014400) {
      bVar3 = param_1 == (ushort *)&UNK_40014800;
    }
    if (!bVar3) goto LAB_080069c4;
  }
  param_1[0x18] = (ushort)(byte)param_2[4];
LAB_080069c4:
  param_1[10] = 1;
  return;
}



/* ==== 080069d4 FUN_080069d4 ==== */

void FUN_080069d4(ushort *param_1,int param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = *param_1 & 0xfffd;
  }
  else {
    uVar1 = *param_1 | 2;
  }
  *param_1 = uVar1;
  return;
}



/* ==== 080069e8 FUN_080069e8 ==== */

void FUN_080069e8(uint param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    FUN_080056c4(&DAT_40010800,0x20);
    if ((param_1 & 1) == 0) {
      FUN_080056c4(&DAT_40010800,0x40);
    }
    else {
      FUN_080056c8();
    }
    param_1 = param_1 >> 1;
    FUN_080056c8(&DAT_40010800,0x20);
    bVar1 = bVar1 + 1;
  } while (bVar1 < 8);
  return;
}



/* ==== 08006a24 FUN_08006a24 ==== */

void FUN_08006a24(uint param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    FUN_080056c4(&DAT_40010c00,0x400);
    if ((param_1 & 1) == 0) {
      FUN_080056c4(&DAT_40010c00,0x800);
    }
    else {
      FUN_080056c8();
    }
    param_1 = param_1 >> 1;
    FUN_080056c8(&DAT_40010c00,0x400);
    bVar1 = bVar1 + 1;
  } while (bVar1 < 8);
  return;
}



/* ==== 08006a6c FUN_08006a6c ==== */

void FUN_08006a6c(uint param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    FUN_080056c4(&DAT_40010c00,0x40);
    if ((param_1 & 1) == 0) {
      FUN_080056c4(&DAT_40010c00,0x80);
    }
    else {
      FUN_080056c8();
    }
    param_1 = param_1 >> 1;
    FUN_080056c8(&DAT_40010c00,0x40);
    bVar1 = bVar1 + 1;
  } while (bVar1 < 8);
  return;
}



/* ==== 08006aa8 FUN_08006aa8 ==== */

void FUN_08006aa8(uint param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    FUN_080056c4(&DAT_40010c00,8);
    if ((param_1 & 1) == 0) {
      FUN_080056c4(&DAT_40010c00,0x10);
    }
    else {
      FUN_080056c8();
    }
    param_1 = param_1 >> 1;
    FUN_080056c8(&DAT_40010c00,8);
    bVar1 = bVar1 + 1;
  } while (bVar1 < 8);
  return;
}



/* ==== 08006ae4 FUN_08006ae4 ==== */

void FUN_08006ae4(void)

{
  FUN_080056c4(&DAT_40010800,0x10);
  return;
}



/* ==== 08006af0 FUN_08006af0 ==== */

void FUN_08006af0(void)

{
  FUN_080056c4(&DAT_40010c00,4);
  return;
}



/* ==== 08006afc FUN_08006afc ==== */

void FUN_08006afc(void)

{
  FUN_080056c4(&DAT_40010c00,0x20);
  return;
}



/* ==== 08006b08 FUN_08006b08 ==== */

void FUN_08006b08(void)

{
  FUN_080056c4(&DAT_40010800,0x8000);
  return;
}



/* ==== 08006b18 FUN_08006b18 ==== */

void FUN_08006b18(void)

{
  FUN_080056c8(&DAT_40010800,0x10);
  return;
}



/* ==== 08006b24 FUN_08006b24 ==== */

void FUN_08006b24(void)

{
  FUN_080056c8(&DAT_40010c00,4);
  return;
}



/* ==== 08006b30 FUN_08006b30 ==== */

void FUN_08006b30(void)

{
  FUN_080056c8(&DAT_40010c00,0x20);
  return;
}



/* ==== 08006b3c FUN_08006b3c ==== */

void FUN_08006b3c(void)

{
  FUN_080056c8(&DAT_40010800,0x8000);
  return;
}



/* ==== 08006b4c FUN_08006b4c ==== */

undefined8 FUN_08006b4c(int param_1)

{
  int iVar1;
  byte bVar2;
  uint uVar3;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  uVar3 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  do {
    bVar2 = *(byte *)(param_1 + uVar3);
    *(byte *)((int)&local_20 + uVar3 * 2) = bVar2;
    iVar1 = uVar3 * 2;
    uVar3 = uVar3 + 1 & 0xff;
    *(byte *)((int)&local_20 + iVar1 + 1) = bVar2 >> 4;
  } while (uVar3 < 8);
  FUN_08006b08();
  FUN_08006aa8(0x40);
  FUN_08006b3c();
  FUN_08006b08();
  FUN_08006aa8(0xc0);
  uVar3 = 0;
  do {
    FUN_08006aa8(*(undefined1 *)((int)&local_20 + uVar3));
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x10);
  FUN_08006b3c();
  FUN_08006b08();
  FUN_08006aa8((DAT_20000084 & 7) + 0x88);
  FUN_08006b3c();
  return CONCAT44(local_1c,local_20);
}



/* ==== 08006bbc FUN_08006bbc ==== */

undefined8 FUN_08006bbc(int param_1)

{
  int iVar1;
  byte bVar2;
  uint uVar3;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  uVar3 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  do {
    bVar2 = *(byte *)(param_1 + uVar3);
    *(byte *)((int)&local_20 + uVar3 * 2) = bVar2;
    iVar1 = uVar3 * 2;
    uVar3 = uVar3 + 1 & 0xff;
    *(byte *)((int)&local_20 + iVar1 + 1) = bVar2 >> 4;
  } while (uVar3 < 8);
  FUN_08006afc();
  FUN_08006a6c(0x40);
  FUN_08006b30();
  FUN_08006afc();
  FUN_08006a6c(0xc0);
  uVar3 = 0;
  do {
    FUN_08006a6c(*(undefined1 *)((int)&local_20 + uVar3));
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x10);
  FUN_08006b30();
  FUN_08006afc();
  FUN_08006a6c((DAT_20000084 & 7) + 0x88);
  FUN_08006b30();
  return CONCAT44(local_1c,local_20);
}



/* ==== 08006c2c FUN_08006c2c ==== */

undefined8 FUN_08006c2c(int param_1)

{
  int iVar1;
  byte bVar2;
  uint uVar3;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  uVar3 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  do {
    bVar2 = *(byte *)(param_1 + uVar3);
    *(byte *)((int)&local_20 + uVar3 * 2) = bVar2;
    iVar1 = uVar3 * 2;
    uVar3 = uVar3 + 1 & 0xff;
    *(byte *)((int)&local_20 + iVar1 + 1) = bVar2 >> 4;
  } while (uVar3 < 8);
  FUN_08006af0();
  FUN_08006a24(0x40);
  FUN_08006b24();
  FUN_08006af0();
  FUN_08006a24(0xc0);
  uVar3 = 0;
  do {
    FUN_08006a24(*(undefined1 *)((int)&local_20 + uVar3));
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x10);
  FUN_08006b24();
  FUN_08006af0();
  FUN_08006a24((DAT_20000084 & 7) + 0x88);
  FUN_08006b24();
  return CONCAT44(local_1c,local_20);
}



/* ==== 08006d0c FUN_08006d0c ==== */

void FUN_08006d0c(byte param_1)

{
  DAT_20000084 = param_1 & 7;
  return;
}



/* ==== 08006d1c FUN_08006d1c ==== */

/* WARNING: Removing unreachable block (ram,0x08006d40) */
/* WARNING: Removing unreachable block (ram,0x08006d44) */
/* WARNING: Removing unreachable block (ram,0x08006d48) */

undefined4 FUN_08006d1c(void)

{
  return 1;
}



/* ==== 08006d68 FUN_08006d68 ==== */

void FUN_08006d68(void)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  
  if (((int)((uint)DAT_20001a37 << 0x1e) < 0) || (0x96 < DAT_2000013e)) {
    iVar1 = FUN_08008968((DAT_2000015c & 0x3fff) << 2);
    FUN_08009988(&DAT_2000025c,0,0x17,0x1c2,200);
    uVar4 = (uint)(iVar1 * 0xfd) / 18000 & 0xff;
    FUN_08009988(&DAT_2000052c,0x18,0x10,0x208,uVar4);
    FUN_08009988(&DAT_2000034c,0,0x10,0x208,uVar4);
    uVar3 = 0x1cc;
    uVar5 = 200;
  }
  else {
    if (DAT_2000015c % 0x3c < 0x1f) {
      uVar5 = 200;
    }
    else {
      uVar5 = 2;
    }
    if (-1 < (int)((uint)DAT_20001a37 << 0x1d)) {
      uVar3 = 0x1cc;
      puVar2 = &DAT_2000025c;
      goto LAB_08006dfc;
    }
    uVar3 = 0x1c2;
  }
  puVar2 = &DAT_2000043c;
LAB_08006dfc:
  FUN_08009988(puVar2,0,0x17,uVar3,uVar5);
  return;
}



/* ==== 08006e30 FUN_08006e30 ==== */

void FUN_08006e30(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  char local_1c [4];
  undefined1 auStack_18 [4];
  
  if (((int)((uint)DAT_20001a37 << 0x1e) < 0) || (0x96 < DAT_2000013e)) {
    iVar1 = FUN_08008968((DAT_2000015c & 0x3fff) << 2);
    FUN_08009988(&DAT_2000025c,0,0x17,0x1c2,200);
    uVar3 = (uint)(iVar1 * 0xfd) / 18000 & 0xff;
    FUN_08009988(&DAT_2000052c,0x18,0x10,0x208,uVar3);
    FUN_08009988(&DAT_2000034c,0,0x10,0x208,uVar3);
    FUN_08009988(&DAT_2000043c,0,0x17,0x1cc,200);
  }
  else {
    FUN_08008c10(auStack_18,0x1cc);
    if ((int)((uint)DAT_20001a37 << 0x1d) < 0) {
      uVar4 = 0xfffffffe;
    }
    else {
      uVar4 = 2;
    }
    iVar1 = FUN_08009d60(local_1c,uVar4,0x20);
    if (iVar1 == 1) {
      FUN_08009c64(&DAT_200040c8,0,0x10,auStack_18,uVar4,(int)local_1c[0],0);
    }
    uVar3 = 0;
    do {
      uVar2 = uVar3 + 1 & 0xff;
      (&DAT_20000571)[uVar3] = (&DAT_200040c8)[uVar3];
      uVar3 = uVar2;
    } while (uVar2 < 0x30);
  }
  return;
}



/* ==== 08006f24 FUN_08006f24 ==== */

void FUN_08006f24(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  iVar1 = DAT_20000114;
  DAT_20000114 = 0;
  if (iVar1 != 0) {
    DAT_20000110 = (byte)(iVar1 << 1);
    DAT_42210184 = 1;
    DAT_42210180 = 0;
  }
  uVar2 = (uint)DAT_20000110;
  if (uVar2 == 0) {
    DAT_20000111 = 0;
    return;
  }
  uVar3 = (uint)DAT_20000111;
  if (uVar3 < uVar2 * 3) {
    if (uVar3 - uVar2 * (uVar3 / uVar2) < (uint)(DAT_20000110 >> 1)) {
      DAT_42210180 = 1;
      goto LAB_08006f6e;
    }
  }
  else {
    DAT_20000110 = 0;
    DAT_42210184 = 0;
  }
  DAT_42210180 = 0;
LAB_08006f6e:
  DAT_20000111 = DAT_20000111 + 1;
  return;
}



/* ==== 08006f80 FUN_08006f80 ==== */

void FUN_08006f80(void)

{
  undefined4 in_r3;
  undefined4 local_20;
  
  local_20 = in_r3;
  FUN_0800636c(4,1);
  FUN_08006354(0x8000000);
  FUN_0800631c(1);
  FUN_0800644c(0);
  FUN_08004b54(0);
  FUN_0800631c(0);
  local_20 = 0x10030001;
  FUN_080055a8(&DAT_40010800,&local_20);
  local_20 = 0x10030002;
  FUN_080055a8(&DAT_40010800,&local_20);
  local_20 = 0x10030004;
  FUN_080055a8(&DAT_40010800,&local_20);
  local_20 = 0x10030002;
  FUN_080055a8(&DAT_40010c00,&local_20);
  DAT_42218184 = 1;
  DAT_42210188 = 1;
  return;
}



/* ==== 0800702c FUN_0800702c ==== */

void FUN_0800702c(void)

{
  undefined4 in_r3;
  undefined4 uStack_8;
  
  uStack_8 = in_r3;
  DAT_20000060 = FUN_080058b0(0);
  do {
    FUN_08007198();
    FUN_080058f0(DAT_20000060,100,&uStack_8);
  } while( true );
}



/* ==== 0800704c FUN_0800704c ==== */

void FUN_0800704c(void)

{
  undefined4 in_r3;
  undefined4 local_10;
  
  local_10 = in_r3;
  FUN_0800636c(4,1);
  local_10 = 0x10030180;
  FUN_080055a8(&DAT_40010800,&local_10);
  FUN_080056c4(&DAT_40010800,0x80);
  FUN_080056c8(&DAT_40010800,0x100);
  FUN_08008374();
  FUN_080080b4(20000);
  return;
}



/* ==== 08007098 FUN_08007098 ==== */

void FUN_08007098(void)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  ushort uVar4;
  
  uVar4 = ((ushort)DAT_20001a27 + (ushort)DAT_20001a26) * 2;
  iVar2 = FUN_08008938();
  if (200 < uVar4) {
    uVar4 = 200;
  }
  FUN_08009988(&DAT_2000025c,0,0x50,500 - uVar4,(uint)(iVar2 * 0xfa) / 18000 & 0xff);
  uVar3 = 0;
  do {
    uVar1 = (&DAT_2000025c)[uVar3];
    (&DAT_2000034c)[uVar3] = uVar1;
    (&DAT_2000043c)[uVar3] = uVar1;
    (&DAT_2000052c)[uVar3] = uVar1;
    uVar3 = uVar3 + 1 & 0xffff;
  } while (uVar3 < 0xe4);
  return;
}



/* ==== 08007100 FUN_08007100 ==== */

void FUN_08007100(void)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  char local_1c [4];
  undefined1 auStack_18 [8];
  
  uVar1 = ((ushort)DAT_20001a27 + (ushort)DAT_20001a26) * 2;
  if (200 < uVar1) {
    uVar1 = 200;
  }
  iVar2 = FUN_08008938();
  iVar3 = FUN_08009d60(local_1c,0xffffffff,0x20);
  if (iVar3 != 0) {
    FUN_08009988(&DAT_2000025c,0,0x50,500 - uVar1,(uint)(iVar2 * 0xfa) / 18000 & 0xff);
    FUN_08008c10(auStack_18,500 - uVar1);
    uVar4 = 0;
    do {
      (&DAT_2000034c)[uVar4] = (&DAT_2000025c)[uVar4];
      (&DAT_2000043c)[uVar4] = (&DAT_2000025c)[uVar4];
      uVar4 = uVar4 + 1 & 0xffff;
    } while (uVar4 < 0xe4);
    FUN_08009c64(&DAT_2000025c,0,0x40,auStack_18,0xffffffff,(int)local_1c[0],6);
  }
  return;
}



/* ==== 08007198 FUN_08007198 ==== */

void FUN_08007198(void)

{
  FUN_08009934();
  for (; DAT_2000013a != 0; DAT_2000013a = DAT_2000013a + -1) {
    FUN_080056c8(&DAT_40010800,0x80);
    FUN_08005d48(DAT_20000138);
    FUN_080056c4(&DAT_40010800,0x80);
    FUN_08005d48(DAT_20000138);
  }
  if (DAT_20000136 != 0) {
    FUN_080056c8(&DAT_40010800,0x80);
    FUN_08005d48(DAT_20000136);
    FUN_080056c4(&DAT_40010800,0x80);
    DAT_20000136 = 0;
  }
  if (DAT_20000134 != 0) {
    FUN_080056c4(&DAT_40010800,0x100);
    FUN_08005d48(DAT_20000134);
    FUN_080056c8(&DAT_40010800,0x100);
    DAT_20000134 = 0;
  }
  return;
}



/* ==== 0800721c FUN_0800721c ==== */

void FUN_0800721c(int param_1)

{
  ushort uVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  
  uVar6 = (uint)DAT_20001a26 + (uint)DAT_20001a27 >> 1;
  uVar2 = 0;
  do {
    (&DAT_20001a54)[uVar2] = 0;
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0xc);
  if (DAT_20001a29 == '\0') {
    FUN_08007918(DAT_20001a39,1);
    uVar5 = 0xc;
    uVar3 = 0x15;
LAB_0800726c:
    FUN_08008c9c(uVar3,uVar5,2,0);
  }
  else {
    FUN_08007918(uVar6,1);
    if (param_1 == 0) {
      FUN_08008c9c(0x13,8,2,0);
      goto LAB_080072be;
    }
    if (0x28 < DAT_20001a1c % 0x50) {
      uVar5 = 0xb;
      uVar3 = 0x14;
      goto LAB_0800726c;
    }
  }
  if (param_1 == 1) {
    iVar4 = (int)(short)((short)(DAT_20001a1c - (0xf0 - uVar6) * (DAT_20001a1c / (0xf0 - uVar6)) >> 1) + -10);
    if (iVar4 < 0) {
      iVar4 = 0;
    }
    uVar6 = iVar4 + uVar6 & 0xffff;
  }
LAB_080072be:
  DAT_20001a6c = 0x1ffc;
  DAT_20001a72 = 0x1ffc;
  uVar1 = 0x1ff8;
  if (uVar6 < 100) {
    uVar1 = ~(ushort)(0x1ff8 << (uVar6 / 10) % 10) & 0x1ff8;
  }
  DAT_20001a70 = uVar1 | 0x2004;
  if (((int)((uint)DAT_20001a37 << 0x18) < 0) && (100 < DAT_20001a1c % 200)) {
    DAT_20001a6c = 0;
    DAT_20001a70 = 0;
    DAT_20001a72 = 0;
  }
  DAT_20001a6e = DAT_20001a70;
  return;
}



/* ==== 080073f8 FUN_080073f8 ==== */

char FUN_080073f8(uint param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  if (param_1 % 6 != 0) {
    return DAT_20000086;
  }
  cVar1 = DAT_20000086 + '\x01';
  uVar3 = 0;
  if (DAT_20000086 == '\0') {
    do {
      (&DAT_20001a54)[uVar3] = 0;
      uVar3 = uVar3 + 1 & 0xff;
    } while (uVar3 < 0x10);
    DAT_20000086 = cVar1;
    DAT_2000008e = 0x12;
    return '\x01';
  }
  if (DAT_20000086 == '\x01') {
    DAT_2000008e = DAT_2000008e + -1;
    uVar3 = (uint)DAT_2000008e;
    uVar4 = 0;
    if ((int)uVar3 < 0) {
      do {
        (&DAT_20001a54)[uVar4] = (ushort)(&DAT_0800acd2)[uVar4] >> (-uVar3 & 0xff);
        uVar4 = uVar4 + 1 & 0xff;
      } while (uVar4 < 0x10);
    }
    else {
      do {
        (&DAT_20001a54)[uVar4] = (&DAT_0800acd2)[uVar4] << (uVar3 & 0xff);
        uVar4 = uVar4 + 1 & 0xff;
      } while (uVar4 < 0x10);
    }
    if (-1 < (int)uVar3) {
      return DAT_20000086;
    }
  }
  else {
    uVar3 = DAT_20000094 + 1;
    if (DAT_20000086 == '\x02') {
      if (uVar3 < 4) {
        DAT_20000094 = uVar3;
        return '\x02';
      }
      DAT_2000008c = -0x12;
      cVar1 = '\x03';
    }
    else if (DAT_20000086 == '\x03') {
      DAT_2000008e = DAT_2000008e + 1;
      DAT_2000008c = DAT_2000008c + 1;
      uVar3 = (uint)DAT_2000008c;
      uVar4 = (uint)DAT_2000008e;
      if ((int)uVar3 < 0) {
        uVar2 = 0;
        if ((int)uVar4 < 0) {
          do {
            (&DAT_20001a54)[uVar2] = (ushort)(&DAT_0800acb2)[uVar2] >> (-uVar3 & 0xff) | (ushort)(&DAT_0800acd2)[uVar2] >> (-uVar4 & 0xff);
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 0x10);
        }
        else {
          do {
            (&DAT_20001a54)[uVar2] = (ushort)(&DAT_0800acb2)[uVar2] >> (-uVar3 & 0xff) | (&DAT_0800acd2)[uVar2] << (uVar4 & 0xff);
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 0x10);
        }
      }
      else {
        uVar2 = 0;
        if ((int)uVar4 < 0) {
          do {
            (&DAT_20001a54)[uVar2] = (&DAT_0800acb2)[uVar2] << (uVar3 & 0xff) | (ushort)(&DAT_0800acd2)[uVar2] >> (-uVar4 & 0xff);
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 0x10);
        }
        else {
          do {
            (&DAT_20001a54)[uVar2] = (&DAT_0800acb2)[uVar2] << (uVar3 & 0xff) | (&DAT_0800acd2)[uVar2] << (uVar4 & 0xff);
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 0x10);
        }
      }
      if ((int)uVar3 < 0) {
        return DAT_20000086;
      }
    }
    else {
      if (DAT_20000086 != '\x04') {
        return DAT_20000086;
      }
      if (uVar3 < 4) {
        DAT_20000094 = uVar3;
        return '\x04';
      }
      cVar1 = '\x05';
    }
  }
  DAT_20000086 = cVar1;
  DAT_20000094 = 0;
  return DAT_20000086;
}



/* ==== 08007588 FUN_08007588 ==== */

void FUN_08007588(void)

{
  ushort uVar1;
  uint uVar2;
  ushort uVar3;
  
  uVar2 = 0;
  do {
    (&DAT_20001a54)[uVar2] = 0;
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0xc);
  DAT_20001a6c = 0xfe7f;
  DAT_20001a72 = 0xfe7f;
  if (DAT_20001a26 < 0x5a) {
    if (DAT_20001a26 < 0x46) {
      if (DAT_20001a26 < 0x32) {
        if (DAT_20001a26 < 0x1e) {
          if (DAT_20001a26 < 10) {
            uVar1 = 0x8000;
          }
          else {
            uVar1 = 3;
          }
        }
        else {
          uVar1 = 0xf;
        }
      }
      else {
        uVar1 = 0x1f;
      }
    }
    else {
      uVar1 = 0x3f;
    }
  }
  else {
    uVar1 = 0xfe;
  }
  if (DAT_20001a27 < 0x5a) {
    if (DAT_20001a27 < 0x46) {
      if (DAT_20001a27 < 0x32) {
        if (DAT_20001a27 < 0x1e) {
          if (DAT_20001a27 < 10) {
            uVar3 = 1;
          }
          else {
            uVar3 = 0xc000;
          }
        }
        else {
          uVar3 = 0xe000;
        }
      }
      else {
        uVar3 = 0xf800;
      }
    }
    else {
      uVar3 = 0xfc00;
    }
  }
  else {
    uVar3 = 0x7f;
  }
  DAT_20001a6e = uVar1 | uVar3 | 0x8181;
  DAT_20001a70 = DAT_20001a6e;
  if (DAT_20001a1c % 500 < 0x28) {
    FUN_08008c9c(0xc,4,4,1);
    FUN_08008c9c(0xd,8,4,1);
  }
  else {
    FUN_080079a0(DAT_20001a34,4);
  }
  if (((int)((uint)DAT_20001a37 << 0x18) < 0) && (100 < DAT_20001a1c % 200)) {
    DAT_20001a6c = 0;
    DAT_20001a6e = 0;
    DAT_20001a70 = 0;
    DAT_20001a72 = 0;
  }
  return;
}



/* ==== 08007678 FUN_08007678 ==== */

void FUN_08007678(void)

{
  uint uVar1;
  
  uVar1 = 0;
  if (-1 < (int)((uint)DAT_20001a37 << 0x19)) {
    do {
      (&DAT_20001a54)[uVar1] = 0;
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 0x10);
    return;
  }
  do {
    (&DAT_20001a54)[uVar1] = 0;
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 6);
  uVar1 = 6;
  do {
    (&DAT_20001a54)[uVar1] = *(undefined2 *)(&UNK_0800abd2 + uVar1 * 2);
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 10);
  uVar1 = 10;
  do {
    (&DAT_20001a54)[uVar1] = 0;
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x10);
  return;
}



/* ==== 080076dc FUN_080076dc ==== */

void FUN_080076dc(void)

{
  uint uVar1;
  
  uVar1 = 0;
  if (-1 < (int)((uint)DAT_20001a37 << 0x1a)) {
    do {
      (&DAT_20001a54)[uVar1] = 0;
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 0x10);
    return;
  }
  do {
    (&DAT_20001a54)[uVar1] = 0;
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 3);
  uVar1 = 3;
  do {
    (&DAT_20001a54)[uVar1] = *(undefined2 *)(&UNK_0800ac98 + uVar1 * 2);
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0xd);
  uVar1 = 0xd;
  do {
    (&DAT_20001a54)[uVar1] = 0;
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x10);
  return;
}



/* ==== 08007740 FUN_08007740 ==== */

void FUN_08007740(void)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  ushort uVar7;
  
  uVar4 = 0;
  do {
    iVar5 = (&DAT_20002310)[uVar4 * 5];
    iVar2 = (&DAT_20002314)[uVar4 * 5];
    uVar1 = (ushort)(1 << uVar4);
    uVar3 = 0;
    do {
      if ((((uint)(iVar5 * 0xf) / 1000 & 0xff) < uVar3) && (((uint)(iVar2 * 0xf) / 1000 & 0xff) != uVar3)) {
        iVar6 = 0xf - uVar3;
        uVar7 = (&DAT_20001a54)[iVar6] & ~uVar1;
      }
      else {
        iVar6 = 0xf - uVar3;
        uVar7 = (&DAT_20001a54)[iVar6] | uVar1;
      }
      uVar3 = uVar3 + 1 & 0xff;
      (&DAT_20001a54)[iVar6] = uVar7;
    } while (uVar3 < 0x10);
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 0x10);
  return;
}



/* ==== 080077c4 FUN_080077c4 ==== */

void FUN_080077c4(void)

{
  uint uVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  ushort uVar5;
  
  uVar1 = DAT_20002324 * 0xf;
  uVar2 = (ushort)(1 << ((byte)DAT_20001a1c & 0xf));
  uVar3 = 0;
  do {
    iVar4 = 0xf - uVar3;
    if (uVar3 == (uVar1 / 1000 & 0xff)) {
      uVar5 = (&DAT_20001a54)[iVar4] | uVar2;
    }
    else {
      uVar5 = (&DAT_20001a54)[iVar4] & ~uVar2;
    }
    uVar3 = uVar3 + 1 & 0xff;
    (&DAT_20001a54)[iVar4] = uVar5;
  } while (uVar3 < 0x10);
  return;
}



/* ==== 08007824 FUN_08007824 ==== */

void FUN_08007824(void)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = DAT_20002324 * 7;
  uVar3 = 0;
  do {
    if ((uVar2 / 1000 & 0xff) < uVar3) {
      (&DAT_20001a64)[uVar3] = 0;
      (&DAT_20001a54)[7 - uVar3] = 0;
    }
    else {
      uVar1 = (ushort)(0x100 << uVar3) | (ushort)(0x80 >> uVar3);
      (&DAT_20001a64)[uVar3] = uVar1;
      (&DAT_20001a54)[7 - uVar3] = uVar1;
    }
    if (4 < uVar3) {
      (&DAT_20001a54)[8 - uVar3] = (&DAT_20001a54)[8 - uVar3] | 0x180;
      (&DAT_20001a62)[uVar3] = (&DAT_20001a62)[uVar3] | 0x180;
    }
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 8);
  DAT_20001a54 = DAT_20001a54 | 0x80;
  DAT_20001a5c = DAT_20001a5c | 0x80;
  DAT_20001a62 = DAT_20001a62 | 0xf80e;
  DAT_20001a64 = DAT_20001a64 | 0x701f;
  DAT_20001a6a = DAT_20001a6a | 0x100;
  DAT_20001a72 = DAT_20001a72 | 0x100;
  return;
}



/* ==== 080078e8 FUN_080078e8 ==== */

void FUN_080078e8(void)

{
  byte bVar1;
  uint uVar2;
  
  bVar1 = DAT_2000013e;
  uVar2 = 0;
  do {
    if (bVar1 < 0x51) {
      (&DAT_20001a54)[uVar2] = 0;
    }
    else {
      (&DAT_20001a54)[uVar2] = 0xffff;
    }
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0x10);
  return;
}



/* ==== 08007918 FUN_08007918 ==== */

void FUN_08007918(uint param_1,byte param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  
  if (param_1 < 100) {
    FUN_080079a0();
    return;
  }
  uVar1 = 0;
  do {
    uVar2 = param_3 + uVar1;
    if (uVar2 < 0x10) {
      (&DAT_20001a54)[uVar2] = (&DAT_20001a54)[uVar2] & ~(ushort)(3 << (uint)param_2) | (ushort)((byte)(&DAT_0800abee)[uVar1] >> 2) << (uint)param_2;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 8);
  FUN_08008c9c((param_1 / 10) % 10,param_2 + 2,param_3,1);
  FUN_08008c9c(param_1 % 10,param_2 + 6,param_3,1);
  return;
}



/* ==== 080079a0 FUN_080079a0 ==== */

void FUN_080079a0(uint param_1,int param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = (param_1 / 10) % 10;
  if (uVar1 == 0) {
    uVar1 = 0xb;
  }
  FUN_08008c9c(uVar1,param_2,param_3,1);
  FUN_08008c9c(param_1 % 10,param_2 + 4U & 0xff,param_3,1);
  return;
}



/* ==== 080079dc FUN_080079dc ==== */

void FUN_080079dc(int param_1,int param_2,undefined4 param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  bool bVar4;
  
  if (param_1 < 0) {
    FUN_08008c9c(10,param_2,param_3,1);
    param_1 = -param_1;
    iVar3 = 4;
    uVar1 = (param_1 / 100) % 10 & 0xff;
    if (uVar1 != 0) {
      FUN_08008c9c(uVar1,param_2 + 4U & 0xff,param_3,1);
      iVar3 = 8;
    }
    uVar2 = (param_1 / 10) % 10 & 0xff;
    if ((uVar2 != 0) || (uVar1 != 0)) goto LAB_08007aa2;
  }
  else {
    uVar1 = (param_1 / 1000) % 10 & 0xff;
    bVar4 = uVar1 == 0;
    if (bVar4) {
      iVar3 = 2;
    }
    else {
      FUN_08008c9c(uVar1,param_2,param_3,1);
      iVar3 = 4;
    }
    uVar1 = (param_1 / 100) % 10 & 0xff;
    if (uVar1 == 0 && bVar4) {
      iVar3 = 4;
    }
    else {
      FUN_08008c9c(uVar1,param_2 + iVar3 & 0xff,param_3,1);
      iVar3 = iVar3 + 4;
    }
    uVar2 = (param_1 / 10) % 10 & 0xff;
    if (uVar2 == 0 && ((uVar1 == 0 && bVar4) && bVar4)) {
      iVar3 = 8;
      goto LAB_08007ab0;
    }
LAB_08007aa2:
    FUN_08008c9c(uVar2,param_2 + iVar3 & 0xff,param_3,1);
  }
  iVar3 = iVar3 + 4;
LAB_08007ab0:
  FUN_08008c9c(param_1 % 10 & 0xff,param_2 + iVar3 & 0xff,param_3,1);
  return;
}



/* ==== 08007acc FUN_08007acc ==== */

void FUN_08007acc(void)

{
  int iVar1;
  undefined4 uVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  bool bVar6;
  
  uVar4 = (uint)DAT_20001a3b;
  iVar1 = (int)DAT_20001a22;
  bVar6 = (int)((uint)DAT_20001a38 << 0x1b) < 0;
  if (bVar6) {
    iVar1 = (iVar1 * 0x3e) / 100;
  }
  uVar5 = 0;
  do {
    (&DAT_20001a54)[uVar5] = 0;
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 0x10);
  if (uVar4 % 3 == 0) {
    uVar4 = 0;
    do {
      uVar5 = DAT_20000098 / 10 + uVar4;
      if (bVar6) {
        if ((uVar5 & 3) == 0) goto LAB_08007b98;
LAB_08007b9e:
        (&DAT_20001a54)[uVar4] = 0;
      }
      else {
        if ((uVar5 & 0xf) < 7) goto LAB_08007b9e;
LAB_08007b98:
        (&DAT_20001a54)[uVar4] = 0x8001;
      }
      uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < 0xc);
    DAT_20000098 = DAT_20000098 + 1;
    FUN_080079dc(iVar1,0,1);
  }
  else {
    if (uVar4 % 3 == 1) {
      FUN_08007918(DAT_20001a39,1);
      uVar2 = 0x15;
    }
    else {
      FUN_08007918(DAT_20001a3a,1);
      uVar2 = 0x12;
    }
    FUN_08008c9c(uVar2,0xc,2,0);
  }
  uVar4 = (uint)DAT_20001a26 + (uint)DAT_20001a27 >> 1;
  DAT_20001a6c = 0x1ffc;
  DAT_20001a72 = 0x1ffc;
  uVar3 = 0x1ff8;
  if (uVar4 < 100) {
    uVar3 = ~(ushort)(0x1ff8 << (uVar4 / 10) % 10) & 0x1ff8;
  }
  DAT_20001a6e = uVar3 | 0x2004;
  DAT_20001a70 = uVar3 | 0x2004;
  return;
}



/* ==== 08007bdc FUN_08007bdc ==== */

char FUN_08007bdc(uint param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  if (param_1 % 6 != 0) {
    return DAT_20000085;
  }
  cVar1 = DAT_20000085 + '\x01';
  uVar3 = 0;
  if (DAT_20000085 == '\0') {
    do {
      (&DAT_20001a54)[uVar3] = 0;
      uVar3 = uVar3 + 1 & 0xff;
    } while (uVar3 < 0x10);
    DAT_20000085 = cVar1;
    DAT_20000088 = 0xffee;
    return '\x01';
  }
  if (DAT_20000085 == '\x01') {
    DAT_20000088 = DAT_20000088 + 1;
    uVar3 = (uint)DAT_20000088;
    uVar4 = 0;
    if ((int)uVar3 < 0) {
      do {
        (&DAT_20001a54)[uVar4] = (ushort)(&DAT_0800acb2)[uVar4] >> (-uVar3 & 0xff);
        uVar4 = uVar4 + 1 & 0xff;
      } while (uVar4 < 0x10);
    }
    else {
      do {
        (&DAT_20001a54)[uVar4] = (&DAT_0800acb2)[uVar4] << (uVar3 & 0xff);
        uVar4 = uVar4 + 1 & 0xff;
      } while (uVar4 < 0x10);
    }
    if ((int)uVar3 < 1) {
      return DAT_20000085;
    }
  }
  else {
    uVar3 = DAT_20000090 + 1;
    if (DAT_20000085 == '\x02') {
      if (uVar3 < 4) {
        DAT_20000090 = uVar3;
        return '\x02';
      }
      DAT_2000008a = 0x12;
      cVar1 = '\x03';
    }
    else if (DAT_20000085 == '\x03') {
      DAT_20000088 = DAT_20000088 + -1;
      uVar4 = (uint)DAT_20000088;
      DAT_2000008a = DAT_2000008a + -1;
      uVar3 = (uint)DAT_2000008a;
      if ((int)uVar4 < 0) {
        uVar2 = 0;
        if ((int)uVar3 < 0) {
          do {
            (&DAT_20001a54)[uVar2] = (ushort)(&DAT_0800acb2)[uVar2] >> (-uVar4 & 0xff) | (ushort)(&DAT_0800acd2)[uVar2] >> (-uVar3 & 0xff);
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 0x10);
        }
        else {
          do {
            (&DAT_20001a54)[uVar2] = (ushort)(&DAT_0800acb2)[uVar2] >> (-uVar4 & 0xff) | (&DAT_0800acd2)[uVar2] << (uVar3 & 0xff);
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 0x10);
        }
      }
      else {
        uVar2 = 0;
        if ((int)uVar3 < 0) {
          do {
            (&DAT_20001a54)[uVar2] = (&DAT_0800acb2)[uVar2] << (uVar4 & 0xff) | (ushort)(&DAT_0800acd2)[uVar2] >> (-uVar3 & 0xff);
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 0x10);
        }
        else {
          do {
            (&DAT_20001a54)[uVar2] = (&DAT_0800acb2)[uVar2] << (uVar4 & 0xff) | (&DAT_0800acd2)[uVar2] << (uVar3 & 0xff);
            uVar2 = uVar2 + 1 & 0xff;
          } while (uVar2 < 0x10);
        }
      }
      if (0 < (int)uVar3) {
        return DAT_20000085;
      }
    }
    else {
      if (DAT_20000085 != '\x04') {
        return DAT_20000085;
      }
      if (uVar3 < 4) {
        DAT_20000090 = uVar3;
        return '\x04';
      }
      cVar1 = '\x05';
    }
  }
  DAT_20000085 = cVar1;
  DAT_20000090 = 0;
  return DAT_20000085;
}



/* ==== 08007d6c FUN_08007d6c ==== */

void FUN_08007d6c(void)

{
  undefined2 uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0;
  do {
    uVar1 = (&DAT_20001a54)[uVar2];
    (&DAT_20001a74)[uVar2] = (char)uVar1;
    (&DAT_20001a7c)[uVar2] = (char)((ushort)uVar1 >> 8);
    uVar1 = (&DAT_20001a64)[uVar2];
    (&DAT_20001a84)[uVar2] = (char)uVar1;
    uVar3 = uVar2 + 1 & 0xff;
    (&DAT_20001a8c)[uVar2] = (char)((ushort)uVar1 >> 8);
    uVar2 = uVar3;
  } while (uVar3 < 8);
  return;
}



/* ==== 08007da0 FUN_08007da0 ==== */

undefined8 FUN_08007da0(void)

{
  int iVar1;
  byte bVar2;
  uint uVar3;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  FUN_08007d6c();
  FUN_08006b4c(&DAT_20001a74);
  FUN_08006bbc(&DAT_20001a7c);
  FUN_08006c2c(&DAT_20001a84);
  uVar3 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  do {
    bVar2 = (&DAT_20001a8c)[uVar3];
    *(byte *)((int)&local_20 + uVar3 * 2) = bVar2;
    iVar1 = uVar3 * 2;
    uVar3 = uVar3 + 1 & 0xff;
    *(byte *)((int)&local_20 + iVar1 + 1) = bVar2 >> 4;
  } while (uVar3 < 8);
  FUN_08006ae4();
  FUN_080069e8(0x40);
  FUN_08006b18();
  FUN_08006ae4();
  FUN_080069e8(0xc0);
  uVar3 = 0;
  do {
    FUN_080069e8(*(undefined1 *)((int)&local_20 + uVar3));
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x10);
  FUN_08006b18();
  FUN_08006ae4();
  FUN_080069e8((DAT_20000084 & 7) + 0x88);
  FUN_08006b18();
  return CONCAT44(local_1c,local_20);
}



/* ==== 08007dcc FUN_08007dcc ==== */

void FUN_08007dcc(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  FUN_080099d8(&DAT_2000025c,0,0x50,(short)DAT_2000015c * 3,0xfa);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_2000025c)[uVar2];
    (&DAT_2000034c)[uVar2] = uVar1;
    (&DAT_2000043c)[uVar2] = uVar1;
    (&DAT_2000052c)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 08007e18 FUN_08007e18 ==== */

void FUN_08007e18(void)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = FUN_08008938();
  FUN_08009988(&DAT_2000025c,0,0x50,(short)DAT_2000015c * 3,(uint)(iVar2 * 0xfa) / 18000 & 0xff);
  uVar3 = 0;
  do {
    uVar1 = (&DAT_2000025c)[uVar3];
    (&DAT_2000034c)[uVar3] = uVar1;
    (&DAT_2000043c)[uVar3] = uVar1;
    (&DAT_2000052c)[uVar3] = uVar1;
    uVar3 = uVar3 + 1 & 0xffff;
  } while (uVar3 < 0xe4);
  return;
}



/* ==== 08007e74 FUN_08007e74 ==== */

void FUN_08007e74(void)

{
  undefined1 *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  char local_14 [4];
  undefined1 auStack_10 [4];
  
  iVar4 = (-(int)DAT_20001a22 - (-(int)DAT_20001a22 >> 0x1f)) * 0x800000 >> 0x18;
  if (iVar4 < 0xb) {
    if (iVar4 < -10) {
      iVar4 = -10;
    }
  }
  else {
    iVar4 = 10;
  }
  iVar2 = FUN_08009d60(local_14,iVar4,0x40);
  if (iVar2 != 0) {
    FUN_080099d8(&DAT_2000025c,0,0x50,(short)DAT_2000015c * 3,0xfa);
    FUN_08008c10(auStack_10,(short)DAT_2000015c);
    uVar3 = 0;
    do {
      (&DAT_2000034c)[uVar3] = (&DAT_2000025c)[uVar3];
      (&DAT_2000043c)[uVar3] = (&DAT_2000025c)[uVar3];
      uVar3 = uVar3 + 1 & 0xffff;
    } while (uVar3 < 0xe4);
    FUN_08009c64(&DAT_2000052c,0,0x20,auStack_10,iVar4,(int)local_14[0],6);
    uVar3 = 0;
    do {
      iVar4 = -uVar3;
      puVar1 = &DAT_2000052c + uVar3;
      uVar3 = uVar3 + 1 & 0xffff;
      (&DAT_200005eb)[iVar4] = *puVar1;
    } while (uVar3 < 0x60);
  }
  return;
}



/* ==== 08007f28 FUN_08007f28 ==== */

void FUN_08007f28(void)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = FUN_08008938();
  FUN_08009a38(&DAT_2000025c,0,0x50,DAT_200040af,(uint)(iVar2 * 0xfa) / 18000 & 0xff);
  uVar3 = 0;
  do {
    uVar1 = (&DAT_2000025c)[uVar3];
    (&DAT_2000034c)[uVar3] = uVar1;
    (&DAT_2000043c)[uVar3] = uVar1;
    (&DAT_2000052c)[uVar3] = uVar1;
    uVar3 = uVar3 + 1 & 0xffff;
  } while (uVar3 < 0xe4);
  return;
}



/* ==== 08007f7c FUN_08007f7c ==== */

void FUN_08007f7c(void)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  
  if (DAT_2000015c % 0xf0 < 0x79) {
    uVar2 = 0xfa0000;
    uVar3 = 0xfa;
  }
  else {
    uVar2 = 0xfa;
    uVar3 = 0xfa0000;
  }
  uVar1 = DAT_2000015c % 0x1e - 0xf;
  iVar4 = (DAT_2000015c + 0xf) % 0x1e - 0xf;
  if ((int)uVar1 < 0) {
    uVar1 = -uVar1;
  }
  FUN_08009a38(&DAT_2000043c,0,0x19,uVar2,(uVar1 & 0xf) << 4);
  uVar1 = iVar4 * 0x10;
  if ((int)uVar1 < 0) {
    uVar1 = iVar4 * -0x10;
  }
  FUN_08009a38(&DAT_2000043c,0x19,0x19,uVar3,uVar1 & 0xff);
  FUN_08009a38(&DAT_2000025c,0,0xd,uVar2,0xfa);
  uVar1 = 0;
  do {
    (&DAT_2000034c)[uVar1] = (&DAT_2000025c)[uVar1];
    (&DAT_2000052c)[uVar1] = (&DAT_2000025c)[uVar1];
    uVar1 = uVar1 + 1 & 0xffff;
  } while (uVar1 < 0xf0);
  return;
}



/* ==== 08008028 FUN_08008028 ==== */

uint FUN_08008028(int param_1)

{
  byte *pbVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  if (DAT_2000009f == '\0') {
    uVar4 = 0;
    iVar2 = (DAT_2000009d & 3) * 0x15;
    (&DAT_200000a4)[iVar2] = 0;
    (&DAT_200000a5)[iVar2] = 0xa5;
    (&DAT_200000a6)[iVar2] = 0x55;
    uVar3 = 0;
    do {
      (&DAT_200000a7)[iVar2 + uVar3] = *(undefined1 *)(param_1 + uVar3);
      pbVar1 = (byte *)(param_1 + uVar3);
      uVar3 = uVar3 + 1 & 0xff;
      uVar4 = uVar4 + *pbVar1 & 0xffff;
    } while (uVar3 < 10);
    (&DAT_200000b1)[iVar2] = (char)uVar4;
    (&DAT_200000b2)[iVar2] = (char)(uVar4 >> 8);
    uVar3 = (DAT_2000009d & 3) + 1 & 3;
    DAT_2000009d = (byte)uVar3;
    if (uVar3 == DAT_2000009e) {
      DAT_2000009f = 1;
      return 1;
    }
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}



/* ==== 08008088 FUN_08008088 ==== */

void FUN_08008088(void)

{
  FUN_0800552c();
  FUN_08005488(0x35);
  FUN_080054e4(&DAT_08004300,0);
  FUN_080054d4();
  return;
}



/* ==== 080080b4 FUN_080080b4 ==== */

undefined8 FUN_080080b4(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  undefined4 uStack_18;
  undefined4 local_14;
  
  local_1c = (undefined2)param_2;
  local_1a = (undefined2)((uint)param_2 >> 0x10);
  local_20 = (undefined2)param_1;
  local_1e = (undefined2)(param_1 >> 0x10);
  uStack_18 = param_3;
  local_14 = param_4;
  FUN_08006354(1);
  local_20 = 1;
  local_1c = (undefined2)(DAT_20000000 / param_1);
  local_1a = 0;
  local_1e = 0;
  FUN_08006938(0x40000000,&local_20);
  FUN_080069d4(0x40000000,0);
  local_14 = 0x100041c;
  FUN_080056ec(&local_14);
  FUN_080066b4(0x40000000,1);
  FUN_080066f4(0x40000000,1);
  return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
}



/* ==== 08008120 FUN_08008120 ==== */

void FUN_08008120(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  ushort uVar3;
  uint uVar4;
  ushort uVar5;
  uint uVar6;
  
  if (DAT_20000118 == '\0') goto LAB_08008262;
  uVar3 = 0;
  uVar6 = 0;
  uVar5 = 0;
  FUN_08004320(&DAT_200024c8,(~(uint)DAT_20000119 & 1) * 0x100 + 0x200025c8,0x40,param_4,param_1,param_2);
  FUN_08008db8(0x40);
  uVar1 = DAT_20000124;
  if (0xf < param_2) {
    param_2 = 0xf;
  }
  uVar2 = 0;
  do {
    uVar4 = (&DAT_20002318)[uVar2 * 5];
    if (uVar4 / 10 <= (uint)(&DAT_20002314)[uVar2 * 5]) {
      (&DAT_20002314)[uVar2 * 5] = (&DAT_20002314)[uVar2 * 5] - uVar4 / 10;
    }
    if (uVar4 < 0x3c) {
      (&DAT_20002318)[uVar2 * 5] = uVar4 + 1;
    }
    uVar4 = (uint)((&DAT_20002448)[uVar2 + param_2] * 1000) / uVar1;
    (&DAT_20002308)[uVar2 * 5] = uVar4;
    uVar4 = (&DAT_2000230c)[uVar2 * 5] + uVar4 * 10 >> 1;
    (&DAT_2000230c)[uVar2 * 5] = uVar4;
    uVar4 = uVar4 / 10;
    (&DAT_20002310)[uVar2 * 5] = uVar4;
    if (1000 < uVar4) {
      (&DAT_20002310)[uVar2 * 5] = 1000;
    }
    if ((uint)(&DAT_20002314)[uVar2 * 5] <= (uint)(&DAT_20002310)[uVar2 * 5]) {
      (&DAT_20002314)[uVar2 * 5] = (&DAT_20002310)[uVar2 * 5];
      (&DAT_20002318)[uVar2 * 5] = 0;
    }
    if (10 < (int)(&DAT_2000244c)[uVar2]) {
      uVar6 = uVar6 + 1 & 0xffff;
    }
    if ((uint)(&DAT_20002314)[uVar2 * 5] < 400) {
      uVar3 = uVar3 + 1;
    }
    if (900 < (uint)(&DAT_20002314)[uVar2 * 5]) {
      uVar5 = uVar5 + 1;
    }
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0x10);
  DAT_20000128 = (DAT_20000128 * 99 + uVar6 * 100) / 100;
  if (uVar3 < 0xd) {
    if ((4 < uVar5) && (uVar1 < 0x4b0)) {
      uVar6 = uVar1 / 0x14;
      goto LAB_0800825a;
    }
  }
  else if (0x28 < uVar1) {
    uVar6 = -(uVar1 / 0x14);
LAB_0800825a:
    DAT_20000124 = uVar1 + uVar6;
  }
  DAT_20000118 = '\0';
LAB_08008262:
  FUN_08004678(param_1,&DAT_20002308 + param_2 * 5,0x14);
  return;
}



/* ==== 080082d0 FUN_080082d0 ==== */

void FUN_080082d0(undefined2 param_1,short param_2)

{
  DAT_2000013a = param_1;
  DAT_20000136 = param_2 * 0x14;
  return;
}



/* ==== 080082e4 FUN_080082e4 ==== */

void FUN_080082e4(void)

{
  DAT_20000134 = 100;
  return;
}



/* ==== 080082f0 FUN_080082f0 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort FUN_080082f0(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  ushort uVar4;
  uint uVar5;
  
  uVar3 = _DAT_1ffff7f0;
  uVar2 = _DAT_1ffff7ec;
  iVar1 = _DAT_1ffff7e8;
  uVar5 = 0;
  uVar4 = 0;
  DAT_20000078 = _DAT_1ffff7e8;
  DAT_2000007c = _DAT_1ffff7ec;
  DAT_20000080 = _DAT_1ffff7f0;
  do {
    (&DAT_20001a48)[uVar5] = 0;
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 0xc);
  if (iVar1 != 0) {
    DAT_20001a48 = (undefined1)iVar1;
    DAT_20001a49 = (undefined1)((uint)iVar1 >> 8);
    DAT_20001a4a = (undefined1)((uint)iVar1 >> 0x10);
    DAT_20001a4b = (undefined1)((uint)iVar1 >> 0x18);
    DAT_20001a4c = (undefined1)uVar2;
    DAT_20001a4d = (undefined1)((uint)uVar2 >> 8);
    DAT_20001a4e = (undefined1)((uint)uVar2 >> 0x10);
    DAT_20001a4f = (undefined1)((uint)uVar2 >> 0x18);
    DAT_20001a50 = (undefined1)uVar3;
    DAT_20001a51 = (undefined1)((uint)uVar3 >> 8);
    DAT_20001a52 = (undefined1)((uint)uVar3 >> 0x10);
    DAT_20001a53 = (undefined1)((uint)uVar3 >> 0x18);
  }
  uVar5 = 0;
  do {
    uVar4 = uVar4 + (byte)(&DAT_20001a48)[uVar5] ^ 0x3692;
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 0xc);
  return uVar4;
}



/* ==== 08008374 FUN_08008374 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08008374(void)

{
  if (_DAT_0803d000 == -1) {
    return;
  }
  FUN_0800552c();
  FUN_08005494(&DAT_0803d000);
  FUN_080054d4();
  return;
}



/* ==== 08008398 FUN_08008398 ==== */

void FUN_08008398(void)

{
  FUN_0800552c();
  FUN_08005494(&DAT_0803d000);
  FUN_080054e4(&DAT_0803d000,0x55aaaa55);
  FUN_080054d4();
  DAT_2000006b = 1;
  return;
}



/* ==== 080083c8 FUN_080083c8 ==== */

void FUN_080083c8(void)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = FUN_08008938();
  FUN_08009988(&DAT_2000025c,0,0x50,(undefined2)DAT_2000015c,(uint)(iVar2 * 0xfa) / 18000 & 0xff);
  uVar3 = 0;
  do {
    uVar1 = (&DAT_2000025c)[uVar3];
    (&DAT_2000034c)[uVar3] = uVar1;
    (&DAT_2000043c)[uVar3] = uVar1;
    (&DAT_2000052c)[uVar3] = uVar1;
    uVar3 = uVar3 + 1 & 0xffff;
  } while (uVar3 < 0xe4);
  return;
}



/* ==== 08008420 FUN_08008420 ==== */

void FUN_08008420(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  FUN_080099d8(&DAT_2000025c,0,0x50,(short)DAT_2000015c * 3,0xfa);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_2000025c)[uVar2];
    (&DAT_2000034c)[uVar2] = uVar1;
    (&DAT_2000043c)[uVar2] = uVar1;
    (&DAT_2000052c)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 0800846c FUN_0800846c ==== */

void FUN_0800846c(void)

{
  int iVar1;
  uint uVar2;
  char local_14 [4];
  undefined1 auStack_10 [4];
  
  iVar1 = FUN_08009d60(local_14,0xffffffff,0x20);
  if (iVar1 != 0) {
    FUN_080099d8(&DAT_2000025c,0,0x50,(short)DAT_2000015c * 3,0xfa);
    FUN_08008c10(auStack_10,(short)DAT_2000015c);
    uVar2 = 0;
    do {
      (&DAT_2000034c)[uVar2] = (&DAT_2000025c)[uVar2];
      (&DAT_2000043c)[uVar2] = (&DAT_2000025c)[uVar2];
      uVar2 = uVar2 + 1 & 0xffff;
    } while (uVar2 < 0xe4);
    FUN_08009c64(&DAT_2000052c,0,0x40,auStack_10,0xffffffff,(int)local_14[0],6);
  }
  return;
}



/* ==== 080084ec FUN_080084ec ==== */

void FUN_080084ec(void)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = FUN_08008938();
  FUN_08009a38(&DAT_2000025c,0,0x50,DAT_200040af,(uint)(iVar2 * 0xfa) / 18000 & 0xff);
  uVar3 = 0;
  do {
    uVar1 = (&DAT_2000025c)[uVar3];
    (&DAT_2000034c)[uVar3] = uVar1;
    (&DAT_2000043c)[uVar3] = uVar1;
    (&DAT_2000052c)[uVar3] = uVar1;
    uVar3 = uVar3 + 1 & 0xffff;
  } while (uVar3 < 0xe4);
  return;
}



/* ==== 0800868c FUN_0800868c ==== */

void FUN_0800868c(undefined4 param_1)

{
  undefined *local_68;
  undefined4 *local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined2 local_3c;
  undefined2 local_3a;
  undefined2 local_38;
  undefined2 local_36;
  undefined2 local_34;
  undefined2 local_32;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  undefined1 local_28;
  undefined1 local_27;
  undefined1 local_26;
  undefined1 local_25;
  undefined2 local_24;
  undefined1 local_22;
  undefined1 local_21;
  
  FUN_080086b0();
  FUN_08008754(param_1);
  FUN_080087f4(param_1);
  FUN_08008898(param_1);
  FUN_0800636c(8,1);
  FUN_08006354(0x4000);
  local_24 = 0xf000;
  local_21 = 0x18;
  local_22 = 3;
  FUN_080055a8(&DAT_40010c00,&local_24);
  FUN_0800636c(1);
  FUN_0800633c(1);
  FUN_080052fc(&DAT_40020044);
  local_68 = &DAT_4000380c;
  local_64 = &DAT_20001aa9;
  local_60 = 0;
  local_5c = 0x15;
  local_58 = 0;
  local_54 = 0x80;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  FUN_08005430(&DAT_40020044,&local_68);
  local_28 = 0xe;
  local_27 = 3;
  local_26 = 3;
  local_25 = 1;
  FUN_080056ec(&local_28);
  FUN_08005420(&DAT_40020044,2,1);
  FUN_080052e8(&DAT_40020044,1);
  FUN_0800633c(1);
  FUN_080052fc(&DAT_40020058);
  local_68 = &DAT_4000380c;
  local_64 = (undefined4 *)&DAT_200000f8;
  local_60 = 0x10;
  local_5c = 0x15;
  local_58 = 0;
  local_54 = 0x80;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  FUN_08005430(&DAT_40020058,&local_68);
  FUN_080052e8(&DAT_40020058,1);
  local_38 = 0;
  local_3c = 0;
  local_34 = 1;
  local_30 = 0;
  local_3a = 0;
  local_32 = 0;
  local_2e = 0;
  local_36 = 2;
  local_2c = 7;
  FUN_08006492(&DAT_40003800,&local_3c);
  FUN_08006482(&DAT_40003800,1);
  FUN_08006482(&DAT_40003800,2,1);
  FUN_08006470(&DAT_40003800,1);
  return;
}



/* ==== 080086b0 FUN_080086b0 ==== */

void FUN_080086b0(void)

{
  char cVar1;
  char cVar2;
  undefined4 in_r3;
  byte bVar3;
  undefined4 local_10;
  
  local_10 = in_r3;
  FUN_0800636c(0xc,1);
  local_10 = 0x10030018;
  FUN_080055a8(&DAT_40010c00,&local_10);
  local_10 = 0x10038000;
  FUN_080055a8(&DAT_40010800,&local_10);
  cVar2 = '\n';
  do {
    cVar1 = 'n';
    do {
      cVar1 = cVar1 + -1;
    } while (cVar1 != '\0');
    cVar2 = cVar2 + -1;
  } while (cVar2 != '\0');
  FUN_08006b08();
  FUN_08006aa8(0x40);
  FUN_08006b3c();
  FUN_08006b08();
  FUN_08006aa8(0xc0);
  bVar3 = 0;
  do {
    FUN_08006aa8(0);
    bVar3 = bVar3 + 1;
  } while (bVar3 < 0x10);
  FUN_08006b3c();
  FUN_08006b08();
  FUN_08006aa8((DAT_20000084 & 7) + 0x88);
  FUN_08006b3c();
  return;
}



/* ==== 08008754 FUN_08008754 ==== */

void FUN_08008754(void)

{
  char cVar1;
  char cVar2;
  undefined4 in_r3;
  byte bVar3;
  undefined4 local_18;
  
  local_18 = in_r3;
  FUN_0800633c(8,1);
  local_18 = 0x100300c0;
  FUN_080055a8(&DAT_40010c00,&local_18);
  local_18 = 0x10030020;
  FUN_080055a8(&DAT_40010c00,&local_18);
  cVar2 = '\n';
  do {
    cVar1 = 'n';
    do {
      cVar1 = cVar1 + -1;
    } while (cVar1 != '\0');
    cVar2 = cVar2 + -1;
  } while (cVar2 != '\0');
  FUN_08006afc();
  FUN_08006a6c(0x40);
  FUN_08006b30();
  FUN_08006afc();
  FUN_08006a6c(0xc0);
  bVar3 = 0;
  do {
    FUN_08006a6c(0);
    bVar3 = bVar3 + 1;
  } while (bVar3 < 0x10);
  FUN_08006b30();
  FUN_08006afc();
  FUN_08006a6c((DAT_20000084 & 7) + 0x88);
  FUN_08006b30();
  return;
}



/* ==== 080087f4 FUN_080087f4 ==== */

void FUN_080087f4(void)

{
  char cVar1;
  char cVar2;
  undefined4 in_r3;
  byte bVar3;
  undefined4 local_18;
  
  local_18 = in_r3;
  FUN_0800633c(8,1);
  local_18 = 0x10030c00;
  FUN_080055a8(&DAT_40010c00,&local_18);
  local_18 = 0x10030004;
  FUN_080055a8(&DAT_40010c00,&local_18);
  cVar2 = '\n';
  do {
    cVar1 = 'n';
    do {
      cVar1 = cVar1 + -1;
    } while (cVar1 != '\0');
    cVar2 = cVar2 + -1;
  } while (cVar2 != '\0');
  FUN_08006af0();
  FUN_08006a24(0x40);
  FUN_08006b24();
  FUN_08006af0();
  FUN_08006a24(0xc0);
  bVar3 = 0;
  do {
    FUN_08006a24(0);
    bVar3 = bVar3 + 1;
  } while (bVar3 < 0x10);
  FUN_08006b24();
  FUN_08006af0();
  FUN_08006a24((DAT_20000084 & 7) + 0x88);
  FUN_08006b24();
  return;
}



/* ==== 08008898 FUN_08008898 ==== */

void FUN_08008898(void)

{
  char cVar1;
  char cVar2;
  undefined4 in_r3;
  byte bVar3;
  undefined4 local_18;
  
  local_18 = in_r3;
  FUN_0800633c(4,1);
  local_18 = 0x10030060;
  FUN_080055a8(&DAT_40010800,&local_18);
  local_18 = 0x10030010;
  FUN_080055a8(&DAT_40010800,&local_18);
  cVar2 = '\n';
  do {
    cVar1 = 'n';
    do {
      cVar1 = cVar1 + -1;
    } while (cVar1 != '\0');
    cVar2 = cVar2 + -1;
  } while (cVar2 != '\0');
  FUN_08006ae4();
  FUN_080069e8(0x40);
  FUN_08006b18();
  FUN_08006ae4();
  FUN_080069e8(0xc0);
  bVar3 = 0;
  do {
    FUN_080069e8(0);
    bVar3 = bVar3 + 1;
  } while (bVar3 < 0x10);
  FUN_08006b18();
  FUN_08006ae4();
  FUN_080069e8((DAT_20000084 & 7) + 0x88);
  FUN_08006b18();
  return;
}



/* ==== 08008938 FUN_08008938 ==== */

undefined2 FUN_08008938(void)

{
  DAT_20000158 = DAT_20000158 + 1;
  if ((uint)DAT_20000152 * 3 <= (uint)DAT_20000158) {
    DAT_20000158 = 0;
  }
  return (&DAT_2000016c)[DAT_20000158 / 3];
}



/* ==== 08008968 FUN_08008968 ==== */

undefined2 FUN_08008968(uint param_1)

{
  return (&DAT_2000016c)[param_1 - (uint)DAT_20000152 * (param_1 / DAT_20000152)];
}



/* ==== 08008c10 FUN_08008c10 ==== */

void FUN_08008c10(int param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_2 >> 8;
  *(undefined1 *)(param_1 + (uVar1 + 1) % 3) = 0;
  *(char *)(param_1 + (uVar1 + 2) % 3) = -1 - (char)param_2;
  *(char *)(param_1 + uVar1 % 3) = (char)param_2;
  return;
}



/* ==== 08008c44 FUN_08008c44 ==== */

undefined4 FUN_08008c44(void)

{
  FUN_08005770(0x8000000);
  FUN_0800575c(0x300);
  FUN_08005788();
  FUN_08005bbc(&LAB_08004a70_1,0,&DAT_20001414,2,2,&DAT_20001318,0x40,0,3);
  FUN_08005da0(0);
  FUN_08005a00();
  return 0;
}



/* ==== 08008c9c FUN_08008c9c ==== */

void FUN_08008c9c(uint param_1,uint param_2,int param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  do {
    uVar2 = param_3 + uVar1;
    if (uVar2 < 0x10) {
      if (param_4 != 0) {
        (&DAT_20001a54)[uVar2] = (&DAT_20001a54)[uVar2] & ~(ushort)(0xf << (param_2 & 0xff));
      }
      (&DAT_20001a54)[uVar2] = (ushort)(byte)(&DAT_0800abe6)[uVar1 + (param_1 % 0x17) * 8] << (param_2 & 0xff) | (&DAT_20001a54)[uVar2];
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 8);
  return;
}



/* ==== 08008cf8 FUN_08008cf8 ==== */

void FUN_08008cf8(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  uVar2 = (uint)(short)((short)DAT_20000164 + (short)(DAT_20000164 / 0xb4) * -0xb4 + -0x5a);
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  FUN_08009988(&DAT_2000025c,0,0x50,0x208,(uVar2 & 0x7f) << 1);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_2000025c)[uVar2];
    (&DAT_2000034c)[uVar2] = uVar1;
    (&DAT_2000043c)[uVar2] = uVar1;
    (&DAT_2000052c)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 08008d58 FUN_08008d58 ==== */

void FUN_08008d58(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  uVar2 = (uint)(short)((short)DAT_20000164 + (short)(DAT_20000164 / 0xb4) * -0xb4 + -0x5a);
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  FUN_08009988(&DAT_2000025c,0,0x50,0x1cc,(uVar2 & 0x7f) << 1);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_2000025c)[uVar2];
    (&DAT_2000034c)[uVar2] = uVar1;
    (&DAT_2000043c)[uVar2] = uVar1;
    (&DAT_2000052c)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 08008db8 FUN_08008db8 ==== */

uint FUN_08008db8(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  
  iVar5 = 0;
  for (uVar4 = 0; uVar4 < (uint)(param_1 / 2); uVar4 = uVar4 + 1) {
    iVar3 = (&DAT_200024c8)[uVar4];
    uVar1 = FUN_0800a74c((int)(short)iVar3);
    uVar1 = FUN_0800aa62(uVar1,6);
    uVar1 = FUN_0800aa62(uVar1,0xfffffff1);
    uVar2 = FUN_0800a74c(iVar3 >> 0x10);
    uVar2 = FUN_0800aa62(uVar2,6);
    uVar2 = FUN_0800aa62(uVar2,0xfffffff1);
    uVar6 = FUN_0800a348(param_1);
    uVar2 = FUN_0800a77c(uVar2);
    uVar1 = FUN_0800a77c(uVar1);
    FUN_0800a644(uVar1,uVar2);
    FUN_0800a5ec();
    uVar7 = FUN_08009840();
    FUN_0800a098((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)uVar6,(int)((ulonglong)uVar6 >> 0x20));
    uVar1 = FUN_0800a034();
    if (uVar4 == 0) {
      FUN_0800aa62(uVar1,0x10);
      DAT_20000120 = FUN_0800a714();
    }
    else {
      FUN_0800aa62(uVar1,0x10);
      iVar3 = FUN_0800a714();
      iVar5 = iVar5 + iVar3;
      (&DAT_20002448)[uVar4] = iVar3;
    }
  }
  DAT_20002448 = DAT_2000244c;
  return (uint)(DAT_2000244c + iVar5) / (uint)(param_1 / 2);
}



/* ==== 08008e7c FUN_08008e7c ==== */

void FUN_08008e7c(void)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    (&DAT_2000025c)[uVar1] = 0;
    (&DAT_2000034c)[uVar1] = 0;
    (&DAT_2000043c)[uVar1] = 0;
    (&DAT_2000052c)[uVar1] = 0;
    uVar1 = uVar1 + 1 & 0xffff;
  } while (uVar1 < 0xf0);
  return;
}



/* ==== 08008ea8 FUN_08008ea8 ==== */

void FUN_08008ea8(void)

{
  uint uVar1;
  int iVar2;
  
  if (DAT_2000013e == -6) {
    DAT_20000634 = 0;
    DAT_2000013e = -7;
  }
  else {
    if (DAT_2000013e == '\0') {
      if (0x13f < DAT_20000634) goto LAB_08008edc;
    }
    else {
      DAT_2000013e = DAT_2000013e + -1;
      if (0xef < DAT_20000634) {
        DAT_2000013e = '\0';
        goto LAB_08008edc;
      }
    }
    DAT_20000634 = DAT_20000634 + 1;
  }
LAB_08008edc:
  uVar1 = DAT_20000634;
  if (0x5a < DAT_20000634) {
    uVar1 = 0x5a;
  }
  iVar2 = FUN_08008968(uVar1 & 0xffff);
  if (DAT_20000634 < 0x140) {
    uVar1 = (uint)(iVar2 * 0xfa) / 18000 & 0xff;
    FUN_08009988(&DAT_2000025c,0,0x50,0,uVar1);
    FUN_08009988(&DAT_2000034c,0,0x50,0,uVar1);
    FUN_08009988(&DAT_2000043c,0,0x50,0,uVar1);
  }
  else {
    FUN_08009988(&DAT_2000025c,0,0x50,0,0);
    FUN_08009988(&DAT_2000034c,0,0x50,0,0);
    FUN_08009988(&DAT_2000043c,0,0x50,0,0);
    uVar1 = 0;
  }
  FUN_08009988(&DAT_2000052c,0,0x50,0,uVar1);
  return;
}



/* ==== 08008f80 FUN_08008f80 ==== */

void FUN_08008f80(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  
  if (DAT_2000013e == -6) {
    DAT_20000638 = 0;
    DAT_2000013e = -7;
    FUN_08009dc0(&DAT_2000025c,0x1cc,&DAT_2000013e,param_4,param_3,param_4);
    FUN_08009dc0(&DAT_2000034c,0x1cc);
    FUN_08009dc0(&DAT_2000043c,0x1cc);
    FUN_08009dc0(&DAT_2000052c,0x1cc);
    goto LAB_08008fd6;
  }
  if (DAT_2000013e == '\0') {
    if (DAT_20000638 == 0) {
      FUN_08009dc0(&DAT_2000025c,0x1cc,&DAT_2000013e,1,param_3,param_4);
      FUN_08009dc0(&DAT_2000034c,0x1cc);
      FUN_08009dc0(&DAT_2000043c,0x1cc);
      FUN_08009dc0(&DAT_2000052c,0x1cc);
      DAT_20000638 = DAT_20000638 + 1;
      goto LAB_08008fd6;
    }
    if (0xb3 < DAT_20000638) goto LAB_08008fd6;
  }
  else {
    DAT_2000013e = DAT_2000013e + -1;
    if (0xef < DAT_20000638) {
      DAT_2000013e = '\0';
      goto LAB_08008fd6;
    }
  }
  DAT_20000638 = DAT_20000638 + 1;
LAB_08008fd6:
  FUN_08009584(&DAT_2000034c,DAT_20000638 & 0xffff,100,0xb4,5,0x10);
  FUN_08009556(&DAT_2000052c,DAT_20000638 & 0xffff,0x53,0xb4,3,0x20);
  FUN_08009584(&DAT_2000052c,DAT_20000638 & 0xffff,0x53,0xb4,3,0x1f);
  FUN_08009584(&DAT_2000025c,DAT_20000638 & 0xffff,0,0x53,3,0x17);
  uVar1 = 0;
  do {
    (&DAT_2000043c)[uVar1] = (&DAT_2000025c)[uVar1];
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0xf0);
  return;
}



/* ==== 08009080 FUN_08009080 ==== */

void FUN_08009080(void)

{
  undefined *local_78;
  undefined *local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 uStack_68;
  undefined4 local_64;
  undefined4 uStack_60;
  undefined4 local_5c;
  undefined4 uStack_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined2 local_4c;
  undefined2 local_4a;
  undefined2 local_46;
  undefined2 local_44;
  undefined2 local_3c;
  undefined2 local_3a;
  undefined2 local_38;
  undefined2 local_36;
  undefined2 local_34;
  undefined2 local_32;
  undefined2 local_30;
  undefined2 local_2c;
  undefined2 local_2a;
  undefined2 local_28;
  undefined2 local_26;
  undefined1 local_24;
  undefined2 local_20;
  undefined1 local_1e;
  undefined1 local_1d;
  undefined1 local_1c;
  undefined1 local_1b;
  undefined1 local_1a;
  undefined1 local_19;
  
  FUN_0800636c(5,1);
  FUN_080056cc(&local_20);
  local_20 = 0xe00;
  local_1e = 3;
  local_1d = 0x18;
  FUN_080055a8(&DAT_40010800,&local_20);
  FUN_0800633c(1);
  FUN_080052fc(&DAT_4002001c);
  local_78 = &DAT_40012c4c;
  local_74 = &DAT_200027c8;
  local_70 = 0x10;
  local_6c = 0x18db;
  uStack_68 = 0;
  local_64 = 0x80;
  uStack_60 = 0x100;
  local_5c = 0;
  uStack_58 = 0x20;
  local_54 = 0;
  local_50 = 0;
  FUN_08005430(&DAT_4002001c,&local_78);
  local_1c = 0xc;
  local_1b = 3;
  local_1a = 3;
  local_19 = 1;
  FUN_080056ec(&local_1c);
  FUN_08005420(&DAT_4002001c,2,1);
  FUN_080052e8(&DAT_4002001c,1);
  FUN_0800636c(0x800);
  local_28 = 0x58;
  local_2c = 0;
  local_26 = 0;
  local_2a = 0;
  local_24 = 0;
  FUN_08006938(&DAT_40012c00,&local_2c);
  FUN_08006922(&local_4c);
  local_4c = 0x60;
  local_44 = 2;
  local_4a = 1;
  local_46 = 0;
  FUN_08006704(&DAT_40012c00,&local_4c);
  FUN_08006794(&DAT_40012c00,&local_4c);
  FUN_08006824(&DAT_40012c00,&local_4c);
  FUN_080068b0(&DAT_40012c00,&local_4c);
  FUN_08006788(&DAT_40012c00,8);
  FUN_08006816(&DAT_40012c00,8);
  FUN_080068a4(&DAT_40012c00,8);
  FUN_08006914(&DAT_40012c00,8);
  local_3c = 0x800;
  local_3a = 0x400;
  local_34 = 0;
  local_38 = 0x100;
  local_32 = 0x2000;
  local_36 = 0;
  local_30 = 0;
  FUN_0800668a(&DAT_40012c00,&local_3c);
  FUN_080066ae(&DAT_40012c00,0x80);
  FUN_08006678(&DAT_40012c00,1);
  FUN_080066ec(&DAT_40012c00,0xe,0x200);
  FUN_080066dc(&DAT_40012c00,0x200,1);
  FUN_080066c6(&DAT_40012c00,1);
  FUN_080066b4(&DAT_40012c00,1);
  return;
}



/* ==== 0800921c FUN_0800921c ==== */

void FUN_0800921c(void)

{
  undefined2 *local_68;
  undefined *local_64;
  undefined4 uStack_60;
  undefined4 local_5c;
  undefined4 uStack_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 uStack_4c;
  undefined4 local_48;
  undefined4 uStack_44;
  undefined4 local_40;
  undefined2 local_3c;
  undefined2 local_3a;
  undefined2 local_36;
  undefined2 local_34;
  undefined2 local_2c;
  undefined2 local_2a;
  undefined2 local_28;
  undefined2 local_26;
  undefined1 local_24;
  undefined2 local_20;
  undefined1 local_1e;
  undefined1 local_1d;
  undefined1 local_1c;
  undefined1 local_1b;
  undefined1 local_1a;
  undefined1 local_19;
  
  FUN_0800636c(9,1);
  FUN_080056cc(&local_20);
  local_20 = 1;
  local_1e = 3;
  local_1d = 0x18;
  FUN_080055a8(&DAT_40010c00,&local_20);
  FUN_0800633c(1);
  FUN_080052fc(&DAT_4002006c);
  local_68 = &DAT_4000043c;
  local_64 = &DAT_20001abe;
  uStack_60 = 0x10;
  local_5c = 0x849;
  uStack_58 = 0;
  local_54 = 0x80;
  local_50 = 0x100;
  uStack_4c = 0;
  local_48 = 0x20;
  uStack_44 = 0;
  local_40 = 0;
  FUN_08005430(&DAT_4002006c,&local_68);
  local_1c = 0x10;
  local_1b = 3;
  local_1a = 3;
  local_19 = 1;
  FUN_080056ec(&local_1c);
  FUN_08005420(&DAT_4002006c,2,1);
  FUN_080052e8(&DAT_4002006c,1);
  FUN_08006354(2,1);
  local_28 = 0x58;
  local_2c = 0;
  local_26 = 0;
  local_2a = 0;
  local_24 = 0;
  FUN_08006938(&DAT_40000400,&local_2c);
  FUN_08006922(&local_3c);
  local_3c = 0x60;
  local_34 = 2;
  local_3a = 1;
  local_36 = 0;
  FUN_08006704(&DAT_40000400,&local_3c);
  FUN_08006824(&DAT_40000400,&local_3c);
  FUN_08006788(&DAT_40012c00,8);
  FUN_080068a4(&DAT_40000400,8);
  FUN_08006678(&DAT_40000400,1);
  FUN_080066dc(&DAT_40000400,0x200);
  FUN_080066c6(&DAT_40000400,1);
  FUN_080066b4(&DAT_40000400,1);
  return;
}



/* ==== 08009354 FUN_08009354 ==== */

void FUN_08009354(void)

{
  int iVar1;
  uint uVar2;
  
  if (DAT_2000013e == -6) {
    DAT_2000062c = 0;
    DAT_2000013e = -7;
  }
  else {
    if (DAT_2000013e == '\0') {
      if (0xb3 < DAT_2000062c) goto LAB_08009384;
    }
    else {
      DAT_2000013e = DAT_2000013e + -1;
      if (0xef < DAT_2000062c) {
        DAT_2000013e = '\0';
        goto LAB_08009384;
      }
    }
    DAT_2000062c = DAT_2000062c + 1;
  }
LAB_08009384:
  iVar1 = FUN_08008968(DAT_2000062c & 0xffff);
  uVar2 = (uint)(iVar1 * 0xfa) / 18000 & 0xff;
  FUN_08009988(&DAT_2000025c,0,0x50,0x1cc,uVar2);
  FUN_08009988(&DAT_2000034c,0,0x50,0x1cc,uVar2);
  FUN_08009988(&DAT_2000043c,0,0x50,0x1cc,uVar2);
  FUN_08009988(&DAT_2000052c,0,0x50,0x1cc,uVar2);
  return;
}



/* ==== 080093f0 FUN_080093f0 ==== */

void FUN_080093f0(void)

{
  uint uVar1;
  
  if (DAT_2000013e == -6) {
    DAT_20000630 = 0;
    DAT_2000013e = -7;
    FUN_08008e7c();
    goto LAB_08009426;
  }
  if (DAT_2000013e == '\0') {
    if (DAT_20000630 == 0) {
      FUN_08008e7c();
      DAT_20000630 = DAT_20000630 + 1;
      goto LAB_08009426;
    }
    if (0xb3 < DAT_20000630) goto LAB_08009426;
  }
  else {
    DAT_2000013e = DAT_2000013e + -1;
    if (0xef < DAT_20000630) {
      DAT_2000013e = '\0';
      goto LAB_08009426;
    }
  }
  DAT_20000630 = DAT_20000630 + 1;
LAB_08009426:
  FUN_080094b8(&DAT_2000034c,DAT_20000630 & 0xffff,0,0x50,5,0,0x1cc);
  FUN_080094b8(&DAT_2000052c,DAT_20000630 & 0xffff,0,0x60,3,0,0x1cc);
  FUN_08009508(&DAT_2000052c,DAT_20000630 & 0xffff,0,0x60,3,0x40,0x1cc);
  FUN_080094b8(&DAT_2000025c,DAT_20000630 & 0xffff,0x60,0xb4,3,0,0x1cc);
  uVar1 = 0;
  do {
    (&DAT_2000043c)[uVar1] = (&DAT_2000025c)[uVar1];
    uVar1 = uVar1 + 1 & 0xffff;
  } while (uVar1 < 0xf0);
  return;
}



/* ==== 080094b8 FUN_080094b8 ==== */

void FUN_080094b8(int param_1,uint param_2,uint param_3,uint param_4,int param_5,int param_6,undefined4 param_7)

{
  uint uVar1;
  undefined4 local_20;
  
  local_20 = param_4;
  FUN_08008c10(&local_20,param_7);
  if ((param_3 <= param_2) && (param_2 <= param_4)) {
    uVar1 = (int)(param_2 - param_3) / param_5 + param_6 & 0xffff;
    if (0x4f < uVar1) {
      uVar1 = 0x4f;
    }
    *(undefined1 *)(param_1 + uVar1 * 3) = (undefined1)local_20;
    param_1 = uVar1 * 3 + param_1;
    *(undefined1 *)(param_1 + 1) = local_20._1_1_;
    *(undefined1 *)(param_1 + 2) = local_20._2_1_;
  }
  return;
}



/* ==== 08009508 FUN_08009508 ==== */

void FUN_08009508(int param_1,uint param_2,uint param_3,uint param_4,int param_5,short param_6,undefined4 param_7)

{
  int iVar1;
  undefined4 local_20;
  
  local_20 = param_4;
  FUN_08008c10(&local_20,param_7);
  if ((param_3 <= param_2) && (param_2 <= param_4)) {
    iVar1 = (int)(short)(param_6 - (short)((int)(param_2 - param_3) / param_5));
    if (iVar1 < 0) {
      iVar1 = 0;
    }
    *(undefined1 *)(param_1 + iVar1 * 3) = (undefined1)local_20;
    param_1 = iVar1 * 3 + param_1;
    *(undefined1 *)(param_1 + 1) = local_20._1_1_;
    *(undefined1 *)(param_1 + 2) = local_20._2_1_;
  }
  return;
}



/* ==== 08009556 FUN_08009556 ==== */

void FUN_08009556(int param_1,uint param_2,uint param_3,uint param_4,int param_5,int param_6)

{
  uint uVar1;
  
  if ((param_3 <= param_2) && (param_2 <= param_4)) {
    uVar1 = (int)(param_2 - param_3) / param_5 + param_6 & 0xffff;
    if (0x4f < uVar1) {
      uVar1 = 0x4f;
    }
    *(undefined1 *)(param_1 + uVar1 * 3) = 0;
    param_1 = param_1 + uVar1 * 3;
    *(undefined1 *)(param_1 + 1) = 0;
    *(undefined1 *)(param_1 + 2) = 0;
  }
  return;
}



/* ==== 08009584 FUN_08009584 ==== */

void FUN_08009584(int param_1,uint param_2,uint param_3,uint param_4,int param_5,short param_6)

{
  int iVar1;
  
  if ((param_3 <= param_2) && (param_2 <= param_4)) {
    iVar1 = (int)(short)(param_6 - (short)((int)(param_2 - param_3) / param_5));
    if (iVar1 < 0) {
      iVar1 = 0;
    }
    *(undefined1 *)(param_1 + iVar1 * 3) = 0;
    param_1 = param_1 + iVar1 * 3;
    *(undefined1 *)(param_1 + 1) = 0;
    *(undefined1 *)(param_1 + 2) = 0;
  }
  return;
}



/* ==== 080095b4 FUN_080095b4 ==== */

void FUN_080095b4(int param_1,int param_2,int param_3)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  
  uVar5 = 0;
  if (DAT_2000012c == '\0') {
    do {
      uVar4 = 0;
      do {
        uVar3 = 0;
        iVar6 = uVar5 * 3 + uVar4;
        do {
          uVar7 = 7 - uVar3;
          bVar1 = *(byte *)(param_1 + iVar6) >> (uVar7 & 0xff);
          iVar2 = (uVar5 * 0x18 + uVar4 * 8 + uVar3) * 3;
          (&DAT_20002a20)[iVar2] = (bVar1 & 1) * 'B' + (~bVar1 & 1) * '\x16';
          bVar1 = *(byte *)(param_2 + iVar6) >> (uVar7 & 0xff);
          (&DAT_20002a21)[iVar2] = (bVar1 & 1) * 'B' + (~bVar1 & 1) * '\x16';
          bVar1 = *(byte *)(param_3 + iVar6) >> (uVar7 & 0xff);
          uVar3 = uVar3 + 1 & 0xff;
          (&DAT_20002a22)[iVar2] = (bVar1 & 1) * 'B' + (~bVar1 & 1) * '\x16';
        } while (uVar3 < 8);
        uVar4 = uVar4 + 1 & 0xff;
      } while (uVar4 < 3);
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 0x50);
    DAT_2000012c = '\x01';
  }
  return;
}



/* ==== 08009688 FUN_08009688 ==== */

void FUN_08009688(int param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = 0;
  if (DAT_2000010d == '\0') {
    do {
      uVar3 = 0;
      do {
        uVar2 = 0;
        do {
          bVar1 = *(byte *)(param_1 + uVar4 * 3 + uVar3) >> (7 - uVar2 & 0xff);
          iVar5 = uVar4 * 0x18 + uVar3 * 8 + uVar2;
          uVar2 = uVar2 + 1 & 0xff;
          (&DAT_20001b86)[iVar5] = (bVar1 & 1) * 'B' + (~bVar1 & 1) * '\x16';
        } while (uVar2 < 8);
        uVar3 = uVar3 + 1 & 0xff;
      } while (uVar3 < 3);
      uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < 0x50);
    DAT_2000010d = '\x01';
  }
  return;
}



/* ==== 08009714 FUN_08009714 ==== */

void FUN_08009714(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined8 uVar3;
  
  uVar1 = FUN_080082f0();
  FUN_0800552c();
  FUN_08005488(0x35);
  FUN_080054e4(&DAT_08004304,uVar1);
  iVar2 = FUN_080082f0();
  if (iVar2 == -1) {
    uVar3 = FUN_08008088();
    FUN_080054d4((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),0x127b7bb9,&DAT_08004304);
    return;
  }
  FUN_080054d4();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800975c FUN_0800975c ==== */

void FUN_0800975c(void)

{
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  undefined2 local_2a;
  undefined2 local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined2 local_20;
  
  FUN_080052e8(&DAT_40020044,0);
  FUN_080052e8(&DAT_40020058,0);
  if ((DAT_20001a44 == '\0') || (DAT_200000a2 != 0)) {
    if (DAT_200000a2 < 10) {
      DAT_200000a2 = DAT_200000a2 + 1;
    }
    FUN_08006470(&DAT_40003800,0);
    local_30 = 0;
    local_2e = 0x104;
    local_2c = 0;
    local_2a = 2;
    local_28 = 1;
    local_26 = 0x200;
    local_24 = 0;
    local_20 = 7;
    local_22 = 0;
    FUN_08006492(&DAT_40003800,&local_30);
    local_2e = 0;
    local_26 = 0;
    FUN_08006492(&DAT_40003800,&local_30);
  }
  FUN_08005482(&DAT_40020044,0x15);
  FUN_08005482(&DAT_40020058,0x15);
  FUN_080052d0(0x20000);
  FUN_080052e8(&DAT_40020044,1);
  FUN_080052e8(&DAT_40020058,1);
  if ((DAT_20001a44 == '\0') || (DAT_200000a2 != 0)) {
    FUN_08006470(&DAT_40003800,1);
  }
  return;
}



/* ==== 08009840 FUN_08009840 ==== */

undefined8 FUN_08009840(int param_1,uint param_2)

{
  undefined8 uVar1;
  
  uVar1 = FUN_0800a420();
  if (((int)(0x7ff00000 - ((uint)((int)uVar1 != 0) | (uint)((ulonglong)uVar1 >> 0x20) & 0x7fffffff)) < 0) &&
     (-1 < (int)(0x7ff00000 - ((uint)(param_1 != 0) | param_2 & 0x7fffffff)))) {
    FUN_080046e6(1);
  }
  return uVar1;
}



/* ==== 0800988c FUN_0800988c ==== */

undefined8 FUN_0800988c(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  undefined4 uStack_18;
  undefined4 local_14;
  
  local_1c = (undefined2)param_2;
  local_1a = (undefined2)((uint)param_2 >> 0x10);
  local_20 = (undefined2)param_1;
  local_1e = (undefined2)(param_1 >> 0x10);
  uStack_18 = param_3;
  local_14 = param_4;
  FUN_08006354(0x10,1);
  local_20 = 1;
  local_1c = (undefined2)(DAT_20000000 / param_1);
  local_1a = 0;
  local_1e = 0;
  FUN_08006938(&DAT_40001000,&local_20);
  FUN_080069d4(&DAT_40001000,0);
  local_14 = 0x1000436;
  FUN_080056ec(&local_14);
  FUN_080066b4(&DAT_40001000,1);
  FUN_080066f4(&DAT_40001000,1);
  return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
}



/* ==== 080098fc FUN_080098fc ==== */

void FUN_080098fc(void)

{
  FUN_0800988c(4000);
  return;
}



/* ==== 08009904 FUN_08009904 ==== */

void FUN_08009904(void)

{
  FUN_08006f24();
  DAT_20000130 = DAT_20000130 + 1;
  return;
}



/* ==== 08009914 FUN_08009914 ==== */

void FUN_08009914(void)

{
  undefined4 in_r3;
  undefined4 uStack_8;
  
  uStack_8 = in_r3;
  DAT_2000005c = FUN_080058b0(0);
  do {
    FUN_08009904();
    FUN_080058f0(DAT_2000005c,100,&uStack_8);
  } while( true );
}



/* ==== 08009934 FUN_08009934 ==== */

void FUN_08009934(void)

{
  if (DAT_2000013c < 0x14) {
    DAT_2000013c = DAT_2000013c + 1;
    DAT_20000160 = (uint)(DAT_2000010e >> 4) * 100;
  }
  else {
    DAT_20000160 = (DAT_20000160 * 99 + (uint)(DAT_2000010e >> 4) * 100) / 100;
  }
  return;
}



/* ==== 08009988 FUN_08009988 ==== */

void FUN_08009988(int param_1,int param_2,uint param_3,uint param_4,int param_5)

{
  uint uVar1;
  int iVar2;
  uint local_18;
  
  local_18 = param_4;
  FUN_08008c10(&local_18,param_4);
  for (uVar1 = 0; uVar1 < param_3; uVar1 = uVar1 + 1 & 0xff) {
    iVar2 = (uVar1 + param_2) * 3;
    *(char *)(param_1 + iVar2) = (char)((param_5 * (local_18 & 0xff)) / 0xfa);
    iVar2 = iVar2 + param_1;
    *(char *)(iVar2 + 1) = (char)((param_5 * (local_18 >> 8 & 0xff)) / 0xfa);
    *(char *)(iVar2 + 2) = (char)((param_5 * (local_18 >> 0x10 & 0xff)) / 0xfa);
  }
  return;
}



/* ==== 080099d8 FUN_080099d8 ==== */

void FUN_080099d8(int param_1,int param_2,uint param_3,uint param_4,int param_5)

{
  int iVar1;
  uint uVar2;
  uint local_20;
  
  local_20 = param_4;
  for (uVar2 = 0; uVar2 < param_3; uVar2 = uVar2 + 1 & 0xff) {
    FUN_08008c10(&local_20,param_4 + uVar2 * 0x1e & 0xffff);
    iVar1 = (uVar2 + param_2) * 3;
    *(char *)(param_1 + iVar1) = (char)((param_5 * (local_20 & 0xff)) / 0xfa);
    iVar1 = iVar1 + param_1;
    *(char *)(iVar1 + 1) = (char)((param_5 * (local_20 >> 8 & 0xff)) / 0xfa);
    *(char *)(iVar1 + 2) = (char)((param_5 * (local_20 >> 0x10 & 0xff)) / 0xfa);
  }
  return;
}



/* ==== 08009a38 FUN_08009a38 ==== */

void FUN_08009a38(int param_1,int param_2,uint param_3,uint param_4,int param_5)

{
  uint uVar1;
  int iVar2;
  
  for (uVar1 = 0; uVar1 < param_3; uVar1 = uVar1 + 1 & 0xff) {
    iVar2 = (uVar1 + param_2) * 3;
    *(char *)(param_1 + iVar2) = (char)((((param_4 & 0xffff) >> 8) * param_5) / 0xfa);
    iVar2 = iVar2 + param_1;
    *(char *)(iVar2 + 1) = (char)(((param_4 & 0xff) * param_5) / 0xfa);
    *(char *)(iVar2 + 2) = (char)((((param_4 & 0xffffff) >> 0x10) * param_5) / 0xfa);
  }
  return;
}



/* ==== 08009a88 FUN_08009a88 ==== */

void FUN_08009a88(int param_1,int param_2,uint param_3,uint param_4,uint param_5,int param_6,int param_7)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined4 local_28;
  
  uVar3 = param_4;
  if (param_3 < param_4) {
    uVar3 = param_3;
  }
  local_28 = param_4;
  for (uVar2 = 0; uVar2 < param_3; uVar2 = uVar2 + 1 & 0xff) {
    if (uVar2 < uVar3) {
      FUN_08008c10(&local_28,param_3 * param_7 + param_6 & 0xffff);
      iVar1 = (uVar2 + param_2) * 3;
      *(undefined1 *)(param_1 + iVar1) = (undefined1)local_28;
      iVar1 = iVar1 + param_1;
      *(undefined1 *)(iVar1 + 1) = local_28._1_1_;
      *(undefined1 *)(iVar1 + 2) = local_28._2_1_;
    }
    else {
      iVar1 = (uVar2 + param_2) * 3;
      *(undefined1 *)(param_1 + iVar1) = 0;
      iVar1 = iVar1 + param_1;
      *(undefined1 *)(iVar1 + 1) = 0;
      *(undefined1 *)(iVar1 + 2) = 0;
    }
  }
  FUN_08008c10(&local_28,param_3 * param_7 + param_6 + 300 & 0xffff);
  if (param_3 < param_5) {
    param_5 = param_3;
  }
  iVar1 = (param_5 + param_2) * 3;
  *(undefined1 *)(param_1 + iVar1) = (undefined1)local_28;
  iVar1 = iVar1 + param_1;
  *(undefined1 *)(iVar1 + 1) = local_28._1_1_;
  *(undefined1 *)(iVar1 + 2) = local_28._2_1_;
  return;
}



/* ==== 08009b22 FUN_08009b22 ==== */

void FUN_08009b22(int param_1,int param_2,uint param_3,uint param_4,uint param_5,int param_6,int param_7)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 local_28;
  
  uVar3 = param_4;
  if (param_3 < param_4) {
    uVar3 = param_3;
  }
  local_28 = param_4;
  for (uVar2 = 0; uVar2 < param_3; uVar2 = uVar2 + 1 & 0xff) {
    uVar4 = (param_3 - uVar2) - 1 & 0xff;
    if (uVar2 < uVar3) {
      FUN_08008c10(&local_28,param_3 * param_7 + param_6 & 0xffff);
      iVar1 = (uVar4 + param_2) * 3;
      *(undefined1 *)(param_1 + iVar1) = (undefined1)local_28;
      iVar1 = iVar1 + param_1;
      *(undefined1 *)(iVar1 + 1) = local_28._1_1_;
      *(undefined1 *)(iVar1 + 2) = local_28._2_1_;
    }
    else {
      iVar1 = (uVar4 + param_2) * 3;
      *(undefined1 *)(param_1 + iVar1) = 0;
      iVar1 = iVar1 + param_1;
      *(undefined1 *)(iVar1 + 1) = 0;
      *(undefined1 *)(iVar1 + 2) = 0;
    }
  }
  FUN_08008c10(&local_28,param_3 * param_7 + param_6 + 300 & 0xffff);
  if (param_3 < param_5) {
    param_5 = param_3;
  }
  param_1 = ((param_3 - param_5) + param_2) * 3 + param_1;
  *(undefined1 *)(param_1 + -3) = (undefined1)local_28;
  *(undefined1 *)(param_1 + -2) = local_28._1_1_;
  *(undefined1 *)(param_1 + -1) = local_28._2_1_;
  return;
}



/* ==== 08009bcc FUN_08009bcc ==== */

void FUN_08009bcc(int param_1,int param_2,int param_3,uint param_4,undefined4 param_5,int param_6,int param_7)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 local_28;
  
  uVar3 = param_3 + 1;
  uVar4 = param_4;
  if (uVar3 < param_4) {
    uVar4 = uVar3 & 0xff;
  }
  local_28 = param_4;
  for (uVar2 = 0; uVar2 < uVar3; uVar2 = uVar2 + 1 & 0xff) {
    if (uVar2 < uVar4) {
      FUN_08008c10(&local_28,param_3 * param_7 + param_6 & 0xffff);
      iVar1 = (uVar2 + param_2) * 3 + param_1;
      *(undefined1 *)(iVar1 + -3) = (undefined1)local_28;
      *(undefined1 *)(iVar1 + -2) = local_28._1_1_;
      *(undefined1 *)(iVar1 + -1) = local_28._2_1_;
      iVar1 = (param_2 - uVar2) * 3;
      *(undefined1 *)(param_1 + iVar1) = (undefined1)local_28;
      iVar1 = iVar1 + param_1;
      *(undefined1 *)(iVar1 + 1) = local_28._1_1_;
      *(undefined1 *)(iVar1 + 2) = local_28._2_1_;
    }
    else {
      iVar1 = (uVar2 + param_2) * 3 + param_1;
      *(undefined1 *)(iVar1 + -3) = 0;
      *(undefined1 *)(iVar1 + -2) = 0;
      *(undefined1 *)(iVar1 + -1) = 0;
      iVar1 = (param_2 - uVar2) * 3;
      *(undefined1 *)(param_1 + iVar1) = 0;
      iVar1 = iVar1 + param_1;
      *(undefined1 *)(iVar1 + 1) = 0;
      *(undefined1 *)(iVar1 + 2) = 0;
    }
  }
  return;
}



/* ==== 08009c64 FUN_08009c64 ==== */

void FUN_08009c64(int param_1,int param_2,uint param_3,byte *param_4,int param_5,int param_6,int param_7)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  uVar5 = param_6 + param_3 & 0xff;
  iVar6 = uVar5 - param_3 * (uVar5 / param_3);
  uVar5 = (uint)param_4[2];
  param_7 = param_7 + 10;
  uVar1 = (uint)*param_4 | (uint)param_4[1] << 0x10;
  uVar2 = 0;
  if (param_5 < 0) {
    for (; uVar2 < param_3; uVar2 = uVar2 + 1 & 0xff) {
      uVar3 = uVar2 + iVar6;
      iVar4 = ((uVar3 - param_3 * (uVar3 / param_3) & 0xff) + param_2) * 3;
      *(char *)(param_1 + iVar4) = (char)(uVar1 & 0xffff);
      iVar4 = iVar4 + param_1;
      *(char *)(iVar4 + 1) = (char)(uVar1 >> 0x10);
      *(char *)(iVar4 + 2) = (char)uVar5;
      uVar1 = ((uVar1 & 0xffff) * param_7) / 0x14 & 0xffff | ((uVar1 >> 0x10) * param_7) / 0x14 << 0x10;
      uVar5 = (uVar5 * param_7) / 0x14 & 0xffff;
    }
  }
  else {
    for (; uVar2 < param_3; uVar2 = uVar2 + 1 & 0xff) {
      iVar4 = (param_3 - uVar2) + iVar6;
      iVar4 = ((iVar4 - param_3 * (iVar4 / (int)param_3) & 0xff) + param_2) * 3;
      *(char *)(param_1 + iVar4) = (char)(uVar1 & 0xffff);
      iVar4 = iVar4 + param_1;
      *(char *)(iVar4 + 1) = (char)(uVar1 >> 0x10);
      *(char *)(iVar4 + 2) = (char)uVar5;
      uVar1 = (param_7 * (uVar1 & 0xffff)) / 0x14 & 0xffff | ((uVar1 >> 0x10) * param_7) / 0x14 << 0x10;
      uVar5 = (uVar5 * param_7) / 0x14 & 0xffff;
    }
  }
  return;
}



/* ==== 08009d60 FUN_08009d60 ==== */

undefined4 FUN_08009d60(undefined1 *param_1,int param_2,int param_3)

{
  uint uVar1;
  short sVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  uVar1 = DAT_20000168;
  if (param_2 < 0) {
    uVar3 = -param_2 - 9;
    if ((int)uVar3 < 0) goto LAB_08009d7e;
    uVar3 = 0xffffffff;
LAB_08009d86:
    uVar5 = -uVar3;
  }
  else {
    uVar3 = 8 - param_2;
    if ((int)uVar3 < 1) {
      uVar3 = 1;
    }
    else {
LAB_08009d7e:
      if ((int)uVar3 < 0) goto LAB_08009d86;
    }
    uVar5 = uVar3;
  }
  uVar6 = DAT_20000168 / uVar5;
  DAT_20000168 = DAT_20000168 + 1;
  if (uVar1 != uVar5 * uVar6) {
    return 0;
  }
  if ((int)uVar3 < 0) {
    sVar2 = DAT_2000015a + -1;
  }
  else {
    sVar2 = DAT_2000015a + 1;
  }
  iVar4 = (int)sVar2 - param_3 * ((int)sVar2 / param_3);
  DAT_2000015a = (short)iVar4;
  *param_1 = (char)iVar4;
  return 1;
}



/* ==== 08009dc0 FUN_08009dc0 ==== */

void FUN_08009dc0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  undefined4 local_10;
  
  uVar2 = 0;
  local_10 = param_4;
  FUN_08008c10(&local_10);
  do {
    *(undefined1 *)(param_1 + uVar2 * 3) = (undefined1)local_10;
    iVar1 = uVar2 * 3 + param_1;
    *(undefined1 *)(iVar1 + 1) = local_10._1_1_;
    uVar2 = uVar2 + 1 & 0xff;
    *(undefined1 *)(iVar1 + 2) = local_10._2_1_;
  } while (uVar2 < 0x50);
  return;
}



/* ==== 08009df0 FUN_08009df0 ==== */

void FUN_08009df0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  
  if (DAT_200040bc == DAT_200040c0) {
    FUN_08009988(&DAT_2000034c,0,0x10,(undefined2)DAT_20000164,0x50,param_3,param_4);
  }
  DAT_20000628 = (ushort)(((uint)DAT_20000628 * 9 + DAT_200040c0) / 10);
  uVar2 = (uint)(DAT_200040bc * 6) / 1000 & 0xff;
  if (6 < uVar2) {
    uVar2 = 6;
  }
  uVar1 = (uint)(DAT_200040c0 * 6) / 1000 & 0xff;
  if (6 < uVar1) {
    uVar1 = 6;
  }
  FUN_08009bcc(&DAT_2000052c,0x20,8,uVar2,uVar1,(undefined2)DAT_20000164,0x28);
  uVar2 = (uint)(DAT_200040bc * 0x22) / 1000 & 0xff;
  if (0x22 < uVar2) {
    uVar2 = 0x22;
  }
  uVar1 = (uint)(DAT_200040c0 * 0x22) / 1000 & 0xff;
  if (0x22 < uVar1) {
    uVar1 = 0x22;
  }
  FUN_08009b22(&DAT_2000052c,0,0x17,uVar2,uVar1,(undefined2)DAT_20000164,0x28);
  FUN_08009a88(&DAT_2000052c,0x29,0x17,uVar2,uVar1,(undefined2)DAT_20000164,0x28);
  uVar2 = 0;
  do {
    (&DAT_2000043c)[uVar2] = (&DAT_2000052c)[uVar2];
    (&DAT_2000025c)[uVar2] = (&DAT_2000052c)[uVar2];
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0x45);
  return;
}



/* ==== 08009efc FUN_08009efc ==== */

void FUN_08009efc(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  FUN_08009988(&DAT_2000025c,0,0x4b,(DAT_20000164 & 0x7ffff) >> 3,((uint)(DAT_200040c0 * DAT_200040c0 * DAT_200040c0) / 1000000 & 0x3ff) >> 2);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_2000025c)[uVar2];
    (&DAT_2000034c)[uVar2] = uVar1;
    (&DAT_2000043c)[uVar2] = uVar1;
    (&DAT_2000052c)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 08009f74 FUN_08009f74 ==== */

void FUN_08009f74(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  uVar2 = (uint)(short)((short)DAT_20000164 + (short)(DAT_20000164 / 0xb4) * -0xb4 + -0x5a);
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  FUN_08009988(&DAT_2000025c,0,0x50,0x208,(uVar2 & 0x7f) << 1);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_2000025c)[uVar2];
    (&DAT_2000034c)[uVar2] = uVar1;
    (&DAT_2000043c)[uVar2] = uVar1;
    (&DAT_2000052c)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 08009fd4 FUN_08009fd4 ==== */

void FUN_08009fd4(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  uVar2 = (uint)(short)((short)DAT_20000164 + (short)(DAT_20000164 / 0xb4) * -0xb4 + -0x5a);
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  FUN_08009988(&DAT_2000025c,0,0x50,0x1cc,(uVar2 & 0x7f) << 1);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_2000025c)[uVar2];
    (&DAT_2000034c)[uVar2] = uVar1;
    (&DAT_2000043c)[uVar2] = uVar1;
    (&DAT_2000052c)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 0800a034 FUN_0800a034 ==== */

uint FUN_0800a034(uint param_1,uint param_2)

{
  uint extraout_r1;
  uint uVar1;
  bool bVar2;
  
  uVar1 = (param_2 & 0x7fffffff) + 0xc8000000;
  bVar2 = uVar1 == 0x100000;
  if (0xfffff < uVar1) {
    bVar2 = uVar1 == 0xff00000;
  }
  if ((0xfffff >= uVar1 || 0xff00000 < uVar1) || bVar2) {
    if ((int)uVar1 < 0x100000) {
      return param_2 & 0x80000000;
    }
    if (0xffdfffff < param_2 << 1) {
      FUN_0800a376(param_1);
      param_2 = extraout_r1;
    }
    return (param_2 >> 0x17 | 0xff) << 0x17;
  }
  bVar2 = (param_1 & 0x10000000) != 0;
  uVar1 = (param_2 & 0x80000000 | uVar1 * 8) + (param_1 >> 0x1d) + (uint)bVar2;
  if ((param_1 & 0xfffffff) != 0) {
    return uVar1;
  }
  if (bVar2) {
    uVar1 = uVar1 & 0xfffffffe;
  }
  return uVar1;
}



/* ==== 0800a098 FUN_0800a098 ==== */

longlong FUN_0800a098(uint param_1,uint param_2,uint param_3,uint param_4)

{
  longlong lVar1;
  ulonglong uVar2;
  uint uVar3;
  uint extraout_r3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  uint unaff_lr;
  uint uVar12;
  bool bVar13;
  
  if ((~(param_2 >> 4) & 0x7ff0000) == 0 || (~(param_4 >> 4) & 0x7ff0000) == 0) {
    FUN_0800a376();
    param_2 = extraout_r3;
  }
  else {
    uVar7 = param_2 ^ param_4;
    uVar4 = param_2 >> 4 & 0x7ff0000;
    bVar13 = uVar4 == 0;
    uVar6 = uVar7 >> 0x1f;
    if (!bVar13) {
      uVar7 = param_4 >> 4 & 0x7ff0000;
      bVar13 = uVar7 == 0;
    }
    if (bVar13) {
      if ((param_2 & 0x7ff00000) == 0) {
        if ((param_4 & 0x7ff00000) == 0) {
          return 0x7ff8000000000000;
        }
        return (ulonglong)((param_2 ^ param_4) & 0x80000000) << 0x20;
      }
      param_2 = param_2 ^ param_4;
    }
    else {
      iVar5 = (uVar4 | uVar6) - uVar7;
      uVar7 = param_4 << 0xb | 0x80000000;
      uVar4 = param_2 << 0xb | 0x80000000 | param_1 >> 0x15;
      uVar3 = uVar7 | param_3 >> 0x15;
      uVar6 = iVar5 + 0x3fe0000;
      if (uVar4 == uVar3 && param_1 * 0x800 == param_3 * 0x800) {
        uVar4 = 0x100000;
        uVar3 = 0;
      }
      else {
        uVar9 = (uint)*(byte *)((uVar7 >> 0x18) + 0x800a240);
        uVar9 = uVar9 * (0x1000000 - uVar9 * (uVar7 >> 0x10)) >> 0xf;
        iVar10 = (int)((ulonglong)uVar9 * (ulonglong)uVar3);
        iVar8 = -(int)((ulonglong)uVar9 * (ulonglong)uVar3 >> 0x20);
        iVar11 = iVar8 + 0x10000;
        if (iVar10 != 0) {
          iVar11 = iVar8 + 0xffff;
        }
        uVar9 = uVar9 * iVar11 + (int)((ulonglong)uVar9 * (ulonglong)(uint)-iVar10 >> 0x20);
        lVar1 = (ulonglong)uVar9 * (ulonglong)uVar3 + ((ulonglong)uVar9 * (ulonglong)(param_3 * 0x800) >> 0x20);
        iVar10 = (int)lVar1;
        iVar8 = -(int)((ulonglong)lVar1 >> 0x20);
        uVar3 = iVar8 + 0x80000000;
        if (iVar10 != 0) {
          uVar3 = iVar8 + 0x7fffffff;
        }
        uVar2 = (ulonglong)uVar9 * (ulonglong)uVar3 + ((ulonglong)uVar9 * (ulonglong)(uint)-iVar10 >> 0x20);
        uVar9 = (uint)(uVar2 >> 0x20);
        uVar3 = (uint)((ulonglong)uVar4 * (uVar2 & 0xffffffff) >> 0x20);
        uVar12 = (uint)((ulonglong)(param_1 * 0x800) * (ulonglong)uVar9 >> 0x20);
        uVar2 = (ulonglong)uVar4 * (ulonglong)uVar9 + (ulonglong)CONCAT14(CARRY4(uVar3,uVar12),uVar3 + uVar12);
        iVar8 = (int)(uVar2 >> 0x20);
        unaff_lr = iVar8 + 0x70000000;
        if (!SCARRY4(iVar8,0x70000000)) {
          uVar6 = iVar5 + 0x3fd0000;
          uVar2 = CONCAT44(iVar8 * 2 + (uint)((uVar2 & 0x80000000) != 0),(int)uVar2 << 1);
        }
        uVar4 = (uint)(uVar2 + 0x80 >> 0x20);
        uVar3 = (uint)(uVar2 + 0x80) >> 8 | uVar4 * 0x1000000;
        uVar4 = uVar4 >> 8;
        if ((int)uVar2 * 0x1000000 + 0x91000000U < 0x10000001) {
          uVar9 = param_3 & 0x1fffff | (param_3 >> 0x15) << 0x15;
          iVar5 = uVar4 * uVar9 + uVar3 * (uVar7 >> 0xb) + (int)((ulonglong)uVar3 * (ulonglong)uVar9 >> 0x20);
          if (-1 < (int)unaff_lr) {
            iVar5 = iVar5 + param_1 * -0x100000;
          }
          unaff_lr = iVar5 + param_1 * -0x100000 +
                     (uVar7 >> 0xc) + (uint)CARRY4((uint)((ulonglong)uVar3 * (ulonglong)uVar9),uVar9 >> 1 | (uVar7 >> 0xb) << 0x1f);
          if ((int)unaff_lr < 0) {
            bVar13 = 0xfffffffe < uVar3;
            uVar3 = uVar3 + 1;
            uVar4 = uVar4 + bVar13;
          }
        }
      }
      iVar5 = uVar4 + uVar6 * -0x80000000 + (uVar6 & 0xfffffffe) * 0x10;
      if ((uVar6 & 0xfffffffe) < 0x7f00001) {
        return CONCAT44(iVar5,uVar3);
      }
      if (-1 < (int)uVar6) {
        unaff_lr = iVar5 + 0x100000;
      }
      if (-1 < (int)uVar6 && -1 < (int)(unaff_lr ^ uVar6 << 0x1f)) {
        return CONCAT44(iVar5,uVar3);
      }
      if ((int)uVar6 < 0) {
        return (ulonglong)(iVar5 + 0x60000000U & 0x80000000) << 0x20;
      }
      param_2 = iVar5 + 0xa0000000;
    }
  }
  return (ulonglong)((uint)((int)param_2 < 0) << 0x1f | 0x7ff00000) << 0x20;
}



/* ==== 0800a348 FUN_0800a348 ==== */

undefined8 FUN_0800a348(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = param_1 & 0x80000000;
  if ((int)uVar2 < 0) {
    param_1 = -param_1;
  }
  uVar1 = param_1 << LZCOUNT(param_1);
  if (uVar1 == 0) {
    return 0;
  }
  return CONCAT44(uVar2 + (0x41d - LZCOUNT(param_1)) * 0x100000 + (uVar1 >> 0xb),uVar1 << 0x15);
}



/* ==== 0800a376 FUN_0800a376 ==== */

int FUN_0800a376(int param_1,uint param_2,int param_3,uint param_4)

{
  int iVar1;
  uint unaff_r5;
  uint uVar2;
  uint uVar3;
  int unaff_lr;
  uint *puVar4;
  bool bVar5;
  
  puVar4 = (uint *)(unaff_lr + 2U & 0xfffffffc);
  uVar2 = *puVar4;
  if ((((int)uVar2 < 0) || (unaff_r5 = param_4 * 2 + (uint)(param_3 != 0), unaff_r5 < 0xffe00001)) &&
     (uVar3 = param_2 * 2 + (uint)(param_1 != 0), uVar3 < 0xffe00001)) {
    if (uVar3 == 0xffe00000) {
      uVar3 = ((int)param_2 >> 0x1f) * -3 + 2;
      if (unaff_r5 == 0xffe00000) {
        uVar3 = uVar3 + (1 - ((int)param_4 >> 0x1f));
      }
    }
    else {
      uVar3 = param_4 >> 0x1f;
    }
  }
  else {
    uVar3 = 8;
  }
  uVar2 = uVar2 >> (uVar3 * 3 & 0xff) & 7;
  switch(uVar2) {
  case 4:
    param_1 = param_3;
    param_2 = param_4;
switchD_0800a3e2_caseD_5:
    bVar5 = CARRY4(param_2,param_2) || CARRY4(param_2 * 2,(uint)(param_1 != 0));
    uVar2 = param_2 * 2 + (uint)(param_1 != 0);
    if (uVar2 != 0) {
      bVar5 = uVar2 < 0x200001;
    }
    if (bVar5 && (uVar2 != 0 && uVar2 != 0x200000)) {
      param_1 = 0;
    }
    return param_1;
  case 5:
    goto switchD_0800a3e2_caseD_5;
  case 6:
  case 7:
    return 0;
  default:
                    /* WARNING: Could not recover jumptable at 0x0800a3e0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = (*(code *)(puVar4 + uVar2 + 1))();
    return iVar1;
  }
}



/* ==== 0800a420 FUN_0800a420 ==== */

longlong FUN_0800a420(uint param_1,uint param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  longlong lVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  uint extraout_r12;
  char cVar14;
  bool bVar15;
  char cVar16;
  
  uVar12 = param_2 + 0x100000;
  cVar16 = SBORROW4(uVar12,0x200000);
  if (0x1fffff < (int)uVar12) {
    uVar13 = (param_2 >> 0x14) + 0xfd;
    uVar12 = param_2 & ~((param_2 >> 0x14) << 0x14) | 0x100000;
    if ((uVar13 & 1) != 0) {
      uVar5 = param_1 & 0x80000000;
      param_1 = param_1 << 1;
      uVar12 = uVar12 * 2 + (uint)(uVar5 != 0);
    }
    uVar5 = uVar12 << 10 | param_1 >> 0x16;
    uVar10 = param_1 << 10;
    uVar7 = (uint)*(byte *)(((uVar12 & 0x3fffff) >> 0x10) + 0x800a544);
    lVar1 = (ulonglong)uVar7 * (ulonglong)(0xc0000000 - ((uVar12 & 0x3fffff) >> 6) * uVar7 * uVar7);
    uVar7 = (uint)lVar1 >> 0x17 | (int)((ulonglong)lVar1 >> 0x20) << 9;
    lVar1 = (ulonglong)(uVar7 * uVar7) * (ulonglong)uVar5;
    iVar6 = (int)lVar1;
    iVar11 = -(int)((ulonglong)lVar1 >> 0x20);
    uVar12 = iVar11 + 0xc0000000;
    if (iVar6 != 0) {
      uVar12 = iVar11 + 0xbfffffff;
    }
    lVar1 = (ulonglong)uVar7 * (ulonglong)uVar12 + ((ulonglong)uVar7 * (ulonglong)(uint)-iVar6 >> 0x20);
    uVar9 = (uint)lVar1 >> 0xf | (int)((ulonglong)lVar1 >> 0x20) << 0x11;
    uVar7 = (uint)((ulonglong)uVar9 * (ulonglong)uVar9 >> 0x20);
    uVar12 = (uint)((ulonglong)uVar5 * ((ulonglong)uVar9 * (ulonglong)uVar9 & 0xffffffff) >> 0x20);
    uVar8 = (uint)((ulonglong)uVar7 * (ulonglong)uVar10 >> 0x20);
    lVar1 = (ulonglong)uVar7 * (ulonglong)uVar5 + (ulonglong)CONCAT14(CARRY4(uVar8,uVar12),uVar8 + uVar12);
    iVar6 = (int)lVar1;
    iVar11 = -(int)((ulonglong)lVar1 >> 0x20);
    uVar12 = iVar11 + 0xc0000000;
    if (iVar6 != 0) {
      uVar12 = iVar11 + 0xbfffffff;
    }
    uVar2 = (ulonglong)uVar9 * (ulonglong)uVar12 + ((ulonglong)uVar9 * (ulonglong)(uint)-iVar6 >> 0x20);
    uVar12 = (uint)(uVar2 >> 0x20);
    uVar7 = (uint)((ulonglong)uVar12 * (uVar2 & 0xffffffff) >> 0x20);
    uVar3 = (ulonglong)uVar12 * (ulonglong)uVar12 + (ulonglong)CONCAT14(CARRY4(uVar7,uVar7),uVar7 * 2);
    uVar7 = (uint)(uVar3 >> 0x20);
    uVar8 = (uint)((ulonglong)uVar5 * (uVar3 & 0xffffffff) >> 0x20);
    uVar9 = (uint)((ulonglong)uVar7 * (ulonglong)uVar10 >> 0x20);
    lVar1 = (ulonglong)uVar7 * (ulonglong)uVar5 + (ulonglong)CONCAT14(CARRY4(uVar8,uVar9),uVar8 + uVar9);
    iVar6 = (int)lVar1;
    iVar11 = -(int)((ulonglong)lVar1 >> 0x20);
    uVar7 = iVar11 + 0x30000000;
    if (iVar6 != 0) {
      uVar7 = iVar11 + 0x2fffffff;
    }
    uVar8 = (uint)((ulonglong)uVar12 * (ulonglong)(uint)-iVar6 >> 0x20);
    uVar9 = (uint)((uVar2 & 0xffffffff) * (ulonglong)uVar7 >> 0x20);
    uVar2 = (ulonglong)uVar12 * (ulonglong)uVar7 + (ulonglong)CONCAT14(CARRY4(uVar9,uVar8),uVar9 + uVar8);
    uVar12 = (uint)(uVar2 >> 0x20);
    uVar7 = (uint)((ulonglong)uVar5 * (uVar2 & 0xffffffff) >> 0x20);
    uVar10 = (uint)((ulonglong)uVar10 * (ulonglong)uVar12 >> 0x20);
    lVar1 = (ulonglong)uVar5 * (ulonglong)uVar12 + (ulonglong)CONCAT14(CARRY4(uVar10,uVar7),uVar10 + uVar7);
    lVar4 = lVar1 + 0x20;
    uVar12 = (uint)((ulonglong)lVar4 >> 0x20);
    uVar5 = uVar12 >> 6;
    uVar12 = (uint)lVar4 >> 6 | uVar12 * 0x4000000;
    if (((int)lVar1 - 0x1bU & 0x3f) < 0xb) {
      uVar7 = (uint)((ulonglong)uVar12 * (ulonglong)uVar12);
      iVar11 = (int)((ulonglong)uVar12 * (ulonglong)uVar12 >> 0x20) + uVar12 * uVar5 * 2 + param_1 * -0x100000;
      if (iVar11 < 0) {
        if ((int)(iVar11 + uVar5 + CARRY4(uVar7,uVar12)) < 0) {
          bVar15 = 0xfffffffe < uVar12;
          uVar12 = uVar12 + 1;
          uVar5 = uVar5 + bVar15;
        }
      }
      else if (-1 < (int)((iVar11 - uVar5) - (uint)(uVar7 < uVar12))) {
        bVar15 = uVar12 == 0;
        uVar12 = uVar12 - 1;
        uVar5 = uVar5 - bVar15;
      }
    }
    return CONCAT44(uVar5 + ((uVar13 >> 1) + 0x180) * 0x100000,uVar12);
  }
  cVar14 = '\0';
  if ((uVar12 & 0x7fffffff) >> 0x15 == 0) {
    if (((uVar12 & 0x7fffffff) >> 0x14 & 1) != 0) {
      return (ulonglong)(param_2 & 0x80000000) << 0x20;
    }
    iVar11 = FUN_0800a376();
    while (cVar14 != cVar16) {
      cVar16 = SBORROW4(extraout_r12,-0x1000000);
      cVar14 = (int)(extraout_r12 + 0x1000000) < 0;
      if (0xfeffffff < extraout_r12) {
        return CONCAT44(0xff,(iVar11 + 0xa0000000U >> 0x17 | 0xff) << 0x17);
      }
    }
    software_bkpt(0xff);
  }
  return 0x7ff8000000000000;
}



/* ==== 0800a5ec FUN_0800a5ec ==== */

longlong FUN_0800a5ec(uint param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar1 = (uint)((param_1 & 0x80000000) != 0) << 0x1f;
  uVar2 = (param_1 & 0x7fffffff) >> 3;
  uVar4 = param_1 << 1 ^ param_1;
  if (uVar4 != 0) {
    param_1 = param_1 << 0x1d;
    param_2 = (uVar1 | uVar2) + 0x38000000;
  }
  if (uVar4 != 0 && (uVar4 & 0x7f000000) != 0) {
    return CONCAT44(param_2,param_1);
  }
  if ((uVar2 & 0x8000000) == 0) {
    return (ulonglong)uVar1 << 0x20;
  }
  iVar3 = FUN_0800a87e(uVar1 | param_1 >> 0x1d | uVar2 << 3,param_2);
  return (ulonglong)((uint)(iVar3 < 0) << 0x1f | 0x7ff00000) << 0x20;
}



/* ==== 0800a644 FUN_0800a644 ==== */

/* WARNING: Control flow encountered bad instruction data */

uint FUN_0800a644(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  code *UNRECOVERED_JUMPTABLE;
  bool bVar8;
  
  if ((int)(param_1 ^ param_2) < 0) {
    param_2 = param_2 ^ 0x80000000;
    if (param_1 < param_2 || param_1 - param_2 == 0) {
      uVar4 = param_1 - param_2 ^ 0x80000000;
      param_1 = param_1 - uVar4;
      param_2 = param_2 + uVar4;
    }
    uVar4 = param_1 >> 0x17;
    uVar5 = uVar4 - (param_2 >> 0x17);
    if ((param_2 & 0x7f800000) == 0 || (uVar4 & 0xff) == 0xff) {
      if ((uVar4 & 0xff) == 0xff) {
        FUN_0800a87e();
        do {
          software_interrupt(0x40);
        } while( true );
      }
      if ((param_1 & 0x7f800000) == 0) {
        param_1 = 0;
      }
      return param_1;
    }
    uVar1 = param_2 << 8 | 0x80000000;
    uVar2 = (param_1 << 8 | 0x80000000) - (uVar1 >> (uVar5 & 0xff));
    if ((int)uVar2 < 0) {
      bVar8 = (uVar2 >> 7 & 1) != 0;
      uVar4 = (uVar2 >> 8) + (uVar4 - 1) * 0x800000 + (uint)bVar8;
      if (!bVar8) {
        return uVar4;
      }
      if ((uVar2 & 0x7f) != 0) {
        return uVar4;
      }
LAB_0800a996:
      if (uVar1 << (0x20 - uVar5 & 0xff) == 0) {
        uVar4 = uVar4 & 0xfffffffe;
      }
      else {
        uVar4 = uVar4 - 1;
      }
      return uVar4;
    }
    if ((uVar4 & 0xfe) == 0) {
      if (uVar2 >> 7 == 0) {
        return 0;
      }
    }
    else {
      iVar3 = uVar2 * 2;
      if (iVar3 < 0) {
        bVar8 = (iVar3 >> 7 & 1U) != 0;
        uVar4 = (iVar3 >> 8) + uVar4 * 0x800000 + (uint)bVar8;
        if (!bVar8) {
          return uVar4;
        }
        if ((uVar2 & 0x3f) != 0) {
          return uVar4;
        }
        goto LAB_0800a996;
      }
      uVar5 = (uVar2 & 0x7fffffff) >> 1;
      if (uVar5 == 0) {
        return 0;
      }
      uVar4 = uVar4 - LZCOUNT(uVar5);
      uVar1 = 0x28U - LZCOUNT(uVar5) & 0x1f;
      if (param_1 >> 0x1f == uVar4 >> 8) {
        return (uVar5 >> uVar1 | uVar5 << 0x20 - uVar1) + uVar4 * 0x800000;
      }
    }
    return param_1 & 0x80000000;
  }
  iVar3 = param_1 - param_2;
  if (param_1 < param_2) {
    param_1 = param_1 - iVar3;
    param_2 = param_2 + iVar3;
  }
  uVar4 = param_1 >> 0x17;
  uVar5 = uVar4 - (param_2 >> 0x17);
  if ((param_2 & 0x7f800000) == 0 || (uVar4 & 0xff) == 0xff) {
    if ((uVar4 & 0xff) == 0xff) {
      FUN_0800a87e();
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    if ((param_1 & 0x7f800000) == 0) {
      param_1 = param_1 & 0x80000000;
    }
    return param_1;
  }
  uVar1 = param_1 << 8 | 0x80000000;
  uVar2 = param_2 << 8 | 0x80000000;
  uVar6 = uVar2 >> (uVar5 & 0xff);
  uVar7 = uVar1 + uVar6;
  if (CARRY4(uVar1,uVar6)) {
    bVar8 = (uVar7 >> 1 & 0x80) != 0;
    uVar1 = (uVar7 >> 1 | 0x80000000) >> 8;
    uVar4 = uVar1 + uVar4 * 0x800000 + (uint)bVar8;
    if (bVar8) {
      uVar1 = uVar7 & 0xff;
    }
    uVar6 = uVar4 * 2;
    if (uVar1 != 0) {
      if (uVar6 < 0xff000000) {
        return uVar4;
      }
      goto LAB_0800a6c0;
    }
  }
  else {
    bVar8 = (uVar7 >> 7 & 1) != 0;
    uVar4 = (uVar7 >> 8) + (uVar4 - 1) * 0x800000 + (uint)bVar8;
    if (!bVar8) {
      return uVar4;
    }
    uVar6 = uVar4 * 2;
    if ((uVar7 & 0x7f) != 0) {
      bVar8 = 0xfeffffff < uVar6;
    }
    if (!bVar8) {
      return uVar4;
    }
  }
  uVar4 = uVar4 & 0xfffffffe;
                    /* WARNING: Could not recover jumptable at 0x0800a6be. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (uVar6 < 0xff000000) {
    uVar4 = (*UNRECOVERED_JUMPTABLE)(uVar4,uVar2 << (0x20 - uVar5 & 0xff));
    return uVar4;
  }
LAB_0800a6c0:
  return (uVar4 + 0xa0000000 >> 0x17 | 0xff) << 0x17;
}



/* ==== 0800a714 FUN_0800a714 ==== */

uint FUN_0800a714(uint param_1)

{
  uint uVar1;
  uint uVar2;
  undefined2 *unaff_r4;
  
  uVar2 = (param_1 & 0x7fffffff) >> 0x17;
  uVar1 = 0x9e - uVar2;
  if (0x9e < uVar2 || uVar1 == 0) {
    FUN_0800a87e();
    do {
      *unaff_r4 = (short)unaff_r4;
    } while( true );
  }
  uVar1 = ((param_1 | 0x800000) << 8) >> (uVar1 & 0xff);
  if ((int)(param_1 | 0x800000) < 0) {
    uVar1 = -uVar1;
  }
  return uVar1;
}



/* ==== 0800a74c FUN_0800a74c ==== */

uint FUN_0800a74c(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = param_1 & 0x80000000;
  if ((int)uVar1 < 0) {
    param_1 = -param_1;
  }
  uVar2 = param_1 << LZCOUNT(param_1);
  if (uVar2 != 0) {
    param_1 = (uVar1 | (0x9d - LZCOUNT(param_1)) * 0x800000) + (uVar2 >> 8);
    if ((uVar2 & 0x80) == 0) {
      return param_1;
    }
    param_1 = param_1 + 1;
    if ((uVar2 & 0x7f) == 0) {
      param_1 = param_1 & 0xfffffffe;
    }
  }
  return param_1;
}



/* ==== 0800a77c FUN_0800a77c ==== */

uint FUN_0800a77c(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  longlong lVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  undefined8 uVar10;
  
  uVar2 = param_1 >> 7 & 0xff0000;
  bVar7 = uVar2 == 0;
  if (!bVar7) {
    param_4 = param_2 >> 7 & 0xff0000;
    bVar7 = param_4 == 0;
  }
  if (!bVar7) {
    bVar7 = uVar2 == 0xff0000;
  }
  if (!bVar7) {
    bVar7 = param_4 == 0xff0000;
  }
  if (bVar7) {
    if ((int)(param_1 ^ param_2) < 0) {
      uVar2 = uVar2 | 0x100;
    }
    if (uVar2 < 0xff0000 && (param_2 >> 7 & 0xff0000) < 0xff0000) {
      return (param_1 ^ param_2) & 0x80000000;
    }
    uVar10 = FUN_0800a87e();
    uVar2 = (uint)uVar10 ^ (int)((ulonglong)uVar10 >> 0x20) << 2;
  }
  else {
    if ((int)(param_1 ^ param_2) < 0) {
      uVar2 = uVar2 | 0x100;
    }
    lVar1 = (ulonglong)(param_1 << 8 | 0x80000000) * (ulonglong)(param_2 << 8 | 0x80000000);
    uVar4 = (uint)((ulonglong)lVar1 >> 0x20);
    iVar3 = uVar2 + param_4 + -0x800000;
    if ((int)lVar1 != 0) {
      uVar4 = uVar4 | 1;
    }
    bVar7 = (uVar4 & 0x80000000) != 0;
    uVar5 = uVar4 << 1;
    if (bVar7) {
      uVar5 = uVar4 & 0x7fffffff | 0x80000000;
    }
    uVar4 = iVar3 + (iVar3 >> 0x10) + (uint)bVar7;
    bVar7 = (uVar5 >> 7 & 1) != 0;
    uVar6 = uVar5 >> 8;
    uVar2 = uVar6 + uVar4 * 0x800000 + (uint)bVar7;
    bVar8 = uVar5 << 0x19 <= uVar6;
    bVar9 = bVar7 && bVar8;
    if (!bVar7 || !bVar8) {
      bVar9 = 0xfbffff < uVar4;
    }
    if (!bVar9) {
      return uVar2;
    }
    if ((uVar5 & 0xff) == 0x80) {
      uVar2 = uVar2 & 0xfffffffe;
    }
    if (uVar4 < 0xfc0000) {
      return uVar2;
    }
    if ((int)(uVar4 - 0xfc0000) < 0) {
      if (-0x10000 < (int)(uVar4 ^ 0xff)) {
        return uVar2;
      }
      uVar2 = uVar2 + 0x60000000;
      if ((int)(uVar4 ^ 0xff) < -0xffff) {
        uVar2 = uVar2 & 0x80000000;
      }
      return uVar2;
    }
    if ((int)((uVar2 + 0x800000) * 2) < 0) {
      return uVar2;
    }
    uVar2 = uVar2 + 0xa0000000;
  }
  return (uVar2 >> 0x17 | 0xff) << 0x17;
}



/* ==== 0800a87e FUN_0800a87e ==== */

uint FUN_0800a87e(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  int unaff_lr;
  uint *puVar3;
  bool bVar4;
  
  puVar3 = (uint *)(unaff_lr + 2U & 0xfffffffc);
  uVar1 = *puVar3;
  if ((((int)uVar1 < 0) || (param_3 = param_2 * 2, param_3 < 0xff000001)) && (param_1 * 2 < 0xff000001)) {
    if (param_1 * 2 == 0xff000000) {
      uVar2 = ((int)param_1 >> 0x1f) * -3 + 2;
      if (param_3 == 0xff000000) {
        uVar2 = uVar2 + (1 - ((int)param_2 >> 0x1f));
      }
    }
    else {
      uVar2 = param_2 >> 0x1f;
    }
  }
  else {
    uVar2 = 8;
  }
  uVar1 = uVar1 >> (uVar2 * 3 & 0xff) & 7;
  switch(uVar1) {
  case 4:
    param_1 = param_2;
switchD_0800a8e6_caseD_5:
    bVar4 = (param_1 & 0x80000000) != 0;
    uVar1 = param_1 * 2;
    if (uVar1 != 0) {
      bVar4 = uVar1 < 0x1000001;
    }
    if (bVar4 && (uVar1 != 0 && param_1 * -2 != -0x1000000)) {
      param_1 = param_1 & 0x80000000;
    }
    return param_1;
  case 5:
    goto switchD_0800a8e6_caseD_5;
  case 6:
  case 7:
    return 0x7fc00000;
  default:
                    /* WARNING: Could not recover jumptable at 0x0800a8e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (*(code *)(puVar3 + uVar1 + 1))();
    return uVar1;
  }
}



/* ==== 0800aa62 FUN_0800aa62 ==== */

/* WARNING: Removing unreachable block (ram,0x0800aab4) */
/* WARNING: Removing unreachable block (ram,0x0800aac2) */
/* WARNING: Removing unreachable block (ram,0x0800aa3a) */
/* WARNING: Removing unreachable block (ram,0x0800aa2e) */
/* WARNING: Removing unreachable block (ram,0x0800aaba) */
/* WARNING: Removing unreachable block (ram,0x0800aa28) */
/* WARNING: Removing unreachable block (ram,0x0800aa1e) */
/* WARNING: Removing unreachable block (ram,0x0800aa16) */
/* WARNING: Removing unreachable block (ram,0x0800aa18) */
/* WARNING: Removing unreachable block (ram,0x0800aa1c) */
/* WARNING: Removing unreachable block (ram,0x0800aa34) */
/* WARNING: Removing unreachable block (ram,0x0800aa06) */

ulonglong FUN_0800aa62(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  char in_OV;
  bool bVar2;
  bool bVar3;
  
  uVar1 = param_1 >> 0x17 & 0xff;
  bVar2 = uVar1 == 0;
  if (!bVar2) {
    param_4 = uVar1 ^ 0xff;
    bVar2 = param_4 == 0;
  }
  bVar3 = bVar2;
  if (!bVar2) {
    in_OV = SBORROW4(param_4,param_2);
    bVar3 = param_4 == param_2;
  }
  bVar2 = !bVar2 && (int)(param_4 - param_2) < 0;
  if (!bVar3 && bVar2 == (bool)in_OV) {
    in_OV = SCARRY4(param_2,uVar1);
    bVar2 = (int)(param_2 + uVar1) < 0;
    bVar3 = param_2 + uVar1 == 0;
  }
  if (!bVar3 && bVar2 == (bool)in_OV) {
    return CONCAT44(param_2,param_1 + param_2 * 0x800000);
  }
  if (uVar1 == 0) {
    return CONCAT44(param_2,param_1) & 0xffffffff80000000;
  }
  if (param_4 == 0) {
    if ((param_1 & 0x7fffff) == 0) {
      return CONCAT44(param_2,param_1);
    }
    return CONCAT44(param_2,0x7fc00000);
  }
  param_1 = param_1 & 0x80000000;
  if (-1 < (int)param_2) {
    param_1 = param_1 | 0x7f800000;
  }
  return CONCAT44(param_2,param_1);
}


