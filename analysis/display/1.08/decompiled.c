/* Automatic Ghidra output, not original source. Types, names and control flow may be wrong. */

/* ==== 08004138 FUN_08004138 ==== */

/* WARNING: Removing unreachable block (ram,0x0800414a) */
/* WARNING: Removing unreachable block (ram,0x0800415c) */

void FUN_08004138(void)

{
                    /* WARNING: Could not recover jumptable at 0x08004162. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x800416c)(&DAT_0800a7b4,0x20000000,0x648);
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
  FUN_08008744();
  uVar2 = FUN_08004746();
  FUN_080041e8();
  FUN_08004758((int)uVar2,(int)((ulonglong)uVar2 >> 0x20));
  FUN_080064b4();
  FUN_08004138();
  FUN_080041ec();
                    /* WARNING: Could not recover jumptable at 0x08004162. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x800416c)(&DAT_0800a7b4,0x20000000,0x648);
  return;
}



/* ==== 0800420c Reset ==== */

/* WARNING: Removing unreachable block (ram,0x0800414a) */
/* WARNING: Removing unreachable block (ram,0x0800415c) */

void Reset(void)

{
  FUN_080064b4();
  FUN_08004138();
  FUN_080041ec();
                    /* WARNING: Could not recover jumptable at 0x08004162. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x800416c)(&DAT_0800a7b4,0x20000000,0x648);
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
  return 0x2000554820004148;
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
  FUN_08005c6c();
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
  return &DAT_200040e8;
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
  return &DAT_200040e8;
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
  FUN_080064b4();
  FUN_08004138();
  FUN_080041ec();
                    /* WARNING: Could not recover jumptable at 0x08004162. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)0x800416c)(&DAT_0800a7b4,0x20000000,0x648);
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
  
  FUN_08006294(4,1);
  local_18 = 8;
  local_15 = 0;
  FUN_080054d0(&DAT_40010800,&local_18);
  FUN_08006250(0x8000);
  FUN_080048a8(&DAT_40012400);
  FUN_08006294(0x200);
  FUN_08006264(1);
  FUN_08005224(&DAT_40020008);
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
  FUN_08005358(&DAT_40020008,&local_58);
  FUN_08005210(&DAT_40020008,1);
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
    FUN_080062ac(0x200);
    FUN_080062ac(0x200,0);
    return;
  }
  if (param_1 == &UNK_40012800) {
    FUN_080062ac(0x400);
    FUN_080062ac(0x400,0);
    return;
  }
  if (param_1 == &UNK_40013c00) {
    FUN_080062ac(0x8000);
    FUN_080062ac(0x8000,0);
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
  
  FUN_080062c4(local_18);
  bVar1 = local_18[0] == DAT_20000000;
  if (bVar1) {
    FUN_08008b80();
    FUN_08008d1c();
    FUN_080081ec(7);
    FUN_08004768();
    FUN_080093fc();
    FUN_08006e48();
    FUN_08006f14();
  }
  return bVar1;
}



/* ==== 08004ba0 FUN_08004ba0 ==== */

void FUN_08004ba0(void)

{
  undefined4 in_r3;
  undefined4 uStack_8;
  
  uStack_8 = in_r3;
  DAT_20000058 = FUN_080057d8(0);
  func_0x08004bc4();
  do {
    FUN_08004bd4();
    FUN_08005818(DAT_20000058,100,&uStack_8);
  } while( true );
}



/* ==== 08004bd4 FUN_08004bd4 ==== */

void FUN_08004bd4(undefined4 param_1,undefined *param_2,undefined4 param_3,undefined4 param_4)

{
  bool bVar1;
  ushort uVar2;
  undefined4 uVar3;
  undefined1 uVar4;
  uint uVar5;
  uint uVar6;
  short sVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  undefined4 local_30;
  undefined1 local_2c [2];
  char local_2a;
  undefined1 uStack_29;
  undefined4 local_28;
  
  DAT_20001a14 = DAT_20001a14 + 1;
  if (DAT_20001a3c != '\0') {
    DAT_20001a3c = DAT_20001a3c + -1;
  }
  switch(DAT_20001a3e) {
  case 0:
    DAT_20001a3e = 1;
    break;
  case 1:
    DAT_20001a3c = -6;
    DAT_20001a3e = 2;
    break;
  case 2:
    DAT_20001a3e = 3;
  }
  local_30 = param_2;
  _local_2c = param_3;
  local_28 = param_4;
  if (DAT_2000009c != '\0') {
    local_30 = (undefined *)0x3020100;
    _local_2c = 0x7060504;
    local_28 = 0x908;
    sVar7 = 0;
    uVar5 = 0;
    do {
      sVar7 = sVar7 + (ushort)(&DAT_20001a8c)[uVar5];
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 0xf);
    if (DAT_20001a9b == sVar7) {
      DAT_2000006a = DAT_2000006a + '\x01';
      bVar8 = DAT_20001a8d & 0xf;
      if (DAT_20001a8c == 9) {
        if (DAT_20001a8e == 0) {
          uVar5 = 0;
          DAT_20001a3d = bVar8;
          do {
            uVar6 = uVar5 + 1 & 0xff;
            (&DAT_20000615)[uVar5] = (&DAT_20001a8f)[uVar5];
            uVar5 = uVar6;
          } while (uVar6 < 10);
        }
        else {
          DAT_20001a3d = bVar8;
          if (DAT_20001a8e == 1) {
            DAT_20000136 = -6;
            DAT_20000137 = DAT_20001a8f;
            DAT_20000138 = DAT_20001a90;
          }
        }
        local_30 = (undefined *)0x9;
        _local_2c = 0x7060500;
LAB_08004dac:
        _local_2c = (uint3)local_2c[0];
        local_28 = 0;
        goto switchD_08004c86_caseD_0;
      }
      if (DAT_20001a8c < 10) {
        bVar9 = DAT_20001a8f & 0x7f;
        bVar10 = DAT_20001a90 & 0x7f;
        switch(DAT_20001a8c) {
        case 1:
          DAT_20001a1a = (ushort)DAT_20001a8e;
          DAT_20001a21 = DAT_20001a8f >> 7;
          DAT_20001a20 = DAT_20001a90 >> 7;
          DAT_20001a33 = DAT_20001a91;
          DAT_20001a2c = DAT_20001a92;
          DAT_20001a2d = -((char)DAT_20001a93 >> 7);
          DAT_20001a2e = (undefined1)(DAT_20001a93 & 0x7f);
          if ((DAT_20001a93 & 0x7f) != 0) {
            DAT_20000114 = DAT_20001a93 & 0x7f;
          }
          if (DAT_20001a2d == '\0') {
            DAT_42210188 = 0;
          }
          else {
            DAT_42210188 = 1;
          }
          DAT_20001a2f = DAT_20001a94;
          DAT_20001a32 = DAT_20001a95;
          DAT_20001a31 = DAT_20001a96;
          DAT_20001a30 = DAT_20001a99;
          DAT_20001a24 = 0;
          local_30 = (undefined *)0x1;
          _local_2c = 0x7000000;
          local_28 = 0;
          DAT_20001a1e = bVar9;
          DAT_20001a1f = bVar10;
          if (DAT_20001a36 == '\x01') {
            uVar4 = 200;
            DAT_20001a3d = bVar8;
          }
          else {
            uVar4 = 0;
            DAT_20001a3d = bVar8;
          }
          goto LAB_08004d38;
        case 2:
          DAT_20001a22 = DAT_20001a91;
          DAT_20001a28 = DAT_20001a92;
          DAT_20001a2a = 600;
          DAT_20001a26 = bVar9;
          DAT_20001a27 = bVar10;
          DAT_20001a3d = bVar8;
        }
      }
      else {
        if (DAT_20001a8c == 0x23) {
          local_30 = &UNK_08000223;
          _local_2c = 0x7060501;
          goto LAB_08004dac;
        }
        if (DAT_20001a8c == 0xb0) {
          FUN_08007f50();
          uVar3 = _local_2c;
          local_30 = (undefined *)CONCAT13(DAT_20001a8f,CONCAT12(DAT_20001a8e,CONCAT11(DAT_20001a8d,0xc0)));
          uStack_29 = SUB41(uVar3,3);
          _local_2c = CONCAT12(DAT_20001a92,CONCAT11(DAT_20001a91,DAT_20001a90));
          local_28 = CONCAT31(local_28._1_3_,DAT_20001a99);
          uVar4 = DAT_20001a9a;
        }
        else {
          if ((DAT_20001a8c != 0xc1) && (DAT_20001a8c != 0xc2)) goto switchD_08004c86_caseD_0;
          local_30 = (undefined *)0x30264c2;
          _local_2c = 0x7060104;
          local_28 = 0x9ff;
          uVar4 = 0xff;
        }
LAB_08004d38:
        local_28._0_2_ = CONCAT11(uVar4,(undefined1)local_28);
      }
switchD_08004c86_caseD_0:
      DAT_20001a3c = '2';
    }
    FUN_08007c00(&local_30);
    DAT_2000009c = '\0';
  }
  switch(DAT_20001a3d) {
  case 0:
    if (299 < DAT_20001a14) {
      if (DAT_20001a20 == 0) goto LAB_08004ee4;
LAB_08004e58:
      FUN_08007028(DAT_20001a20);
    }
    break;
  case 1:
    uVar5 = FUN_0800796c(DAT_20001a14);
    DAT_20001a38 = (ushort)uVar5;
    if ((300 < DAT_20001a14) && (DAT_20001a20 == 0)) {
      DAT_42218184 = 0;
    }
    if (4 < uVar5) {
      if (DAT_20001a2c == '\0') goto LAB_08004e58;
LAB_0800501c:
      FUN_08007394();
    }
    break;
  default:
    if (DAT_2000006c == '\x04') {
      DAT_20001a34 = 0;
      DAT_42218184 = 1;
    }
    uVar5 = 0;
    if (DAT_20001a3d != 0) {
      uVar5 = FUN_0800796c(DAT_20001a14);
    }
    DAT_20001a38 = (ushort)uVar5;
    if ((int)((uint)DAT_20001a30 << 0x1e) < 0) {
      if (DAT_20000128 < 0x65) {
        if (DAT_20000128 < 0x32) goto LAB_08004f1e;
      }
      else {
        DAT_20001a36 = '\x01';
      }
    }
    else {
LAB_08004f1e:
      DAT_20001a36 = '\0';
    }
    if (4 < uVar5) {
      if ((short)DAT_20001a1a < 0x15) {
        if ((short)DAT_20001a1a < 1) {
          if (((DAT_20001a26 == 0) && (DAT_20001a27 == 0)) || (DAT_20001a2a == 0)) {
            if ((DAT_20001a28 == '\0') || (DAT_20001a2a == 0)) {
              if ((-1 < (int)((uint)DAT_20001a22 << 0x18)) || (DAT_20001a2a == 0)) {
                if (DAT_20001a36 == '\0') {
                  if (DAT_20001a2c != '\0') goto LAB_0800501c;
                  if ((DAT_20000136 == '\0') || (DAT_20000137 != 8)) goto LAB_08004e58;
                  DAT_20000136 = DAT_20000136 + -1;
                  if (DAT_20000138 != 1) {
                    if (DAT_20000138 == 2) goto LAB_08005006;
                    if (DAT_20000138 == 3) goto LAB_0800500c;
                  }
LAB_08005012:
                  FUN_080074e8();
                }
                else if (DAT_20001a1c == 0) {
                  bVar8 = DAT_2000061c;
                  if (DAT_20000136 != '\0') {
                    DAT_20000136 = DAT_20000136 + -1;
                    bVar8 = DAT_20000138;
                  }
                  if (bVar8 == 1) goto LAB_08005012;
                  if (bVar8 == 2) {
LAB_08005006:
                    FUN_0800756c();
                  }
                  else {
                    if (bVar8 != 3) goto LAB_08005012;
LAB_0800500c:
                    FUN_080075cc();
                  }
                }
                else {
                  FUN_08007028(DAT_20001a20);
                  DAT_20001a1c = DAT_20001a1c + -1;
                }
                break;
              }
              func_0x080071b0();
              uVar2 = DAT_20001a24 + 1;
              bVar1 = 600 < DAT_20001a24;
              DAT_20001a24 = uVar2;
              if (bVar1) {
                DAT_42218184 = 0;
              }
            }
            else {
              func_0x0800715c();
            }
          }
          else {
            func_0x08007124();
          }
          if (DAT_20001a2a != 0) {
            DAT_20001a2a = DAT_20001a2a + -1;
          }
          break;
        }
        DAT_20001a1c = 600;
      }
      FUN_08007844();
    }
    break;
  case 4:
    if (DAT_20001a38 < 5) {
      DAT_20001a38 = FUN_0800796c(DAT_20001a14);
    }
    else {
      if ((int)((uint)DAT_20001a2f << 0x1a) < 0) {
        DAT_42218184 = 1;
        DAT_20001a34 = 0;
      }
      else {
        DAT_20001a34 = DAT_20001a34 + 1;
        if ((300 < DAT_20001a14) && (6000 < DAT_20001a34)) {
          DAT_42218184 = 0;
        }
      }
      FUN_08007484();
    }
    break;
  case 7:
    if (300 < DAT_20001a14) {
LAB_08004ee4:
      DAT_42218184 = 0;
    }
    break;
  case 9:
    uVar5 = FUN_08007204(DAT_20001a14);
    if (4 < uVar5) {
      DAT_42218184 = 0;
    }
    if (DAT_20001a3a == 0) {
      DAT_20001a3a = 1000;
    }
  }
  if ((100 < DAT_20001a14) && (DAT_20001a3c == '\0')) {
    DAT_42218184 = 0;
  }
  DAT_2000006c = DAT_20001a3d;
  FUN_08007b2c();
  DAT_20000154 = DAT_20000154 + 1;
  DAT_2000015c = DAT_2000015c + 5;
  FUN_08007cf8(&local_28,DAT_20000139,_local_2c,local_28);
  FUN_08004678(&DAT_2000409c,&local_28,0x14);
  if ((((DAT_20001a38 < 5) || ((DAT_20000136 != '\0' && (DAT_20000137 == 1)))) && (DAT_20001a3d != 0)) && ((DAT_20001a30 & 1) == 0)) {
    bVar8 = DAT_20000615;
    if (DAT_20000136 != '\0') {
      bVar8 = DAT_20000138;
    }
    if ((bVar8 == 1) || (bVar8 != 2)) {
      FUN_08008e54(DAT_20001a14);
    }
    else {
      FUN_08008ef0(DAT_20001a14);
    }
    DAT_20000128 = 0;
    DAT_20001a36 = '\0';
    goto LAB_080086de;
  }
  if ((DAT_20001a3a == 0) && ((DAT_20000136 == '\0' || (DAT_20000137 != 2)))) {
    if ((DAT_20001a30 & 1) == 0) {
      if (DAT_20001a36 == '\0') {
        if (DAT_20000136 != '\0') goto LAB_08008568;
LAB_0800856e:
        if ((int)((uint)DAT_20001a2f << 0x1b) < 0) {
          if (DAT_20000136 != '\0') {
LAB_08008598:
            if (DAT_20000137 != 9) goto LAB_0800859e;
          }
          bVar8 = DAT_2000061d;
          if (DAT_20000136 != '\0') {
            DAT_20000136 = DAT_20000136 + -1;
            bVar8 = DAT_20000138;
          }
          if ((bVar8 == 1) || (bVar8 != 2)) {
            FUN_080087f8();
          }
          else {
            FUN_08008858();
          }
        }
        else {
          if (DAT_20000136 != '\0') goto LAB_08008598;
LAB_0800859e:
          if ((short)DAT_20001a1a < 2) {
            if (DAT_20000136 != '\0') goto LAB_080085ca;
LAB_080085d0:
            if (DAT_20001a2c == '\0') {
              if (DAT_20000136 != '\0') goto LAB_080085f8;
LAB_080085fe:
              if (DAT_20001a20 == 0) {
                if (DAT_20000136 != '\0') goto LAB_08008626;
LAB_0800862c:
                bVar8 = DAT_20000617;
                if (DAT_20000136 != '\0') {
                  DAT_20000136 = DAT_20000136 + -1;
                  bVar8 = DAT_20000138;
                }
                if (bVar8 == 1) {
LAB_08008642:
                  FUN_08007f80();
                }
                else if (bVar8 == 2) {
                  FUN_08007fd8();
                }
                else {
                  if (bVar8 != 3) goto LAB_08008642;
                  FUN_08008024();
                }
              }
              else {
                if (DAT_20000136 != '\0') {
LAB_08008626:
                  if (DAT_20000137 != 5) goto LAB_0800862c;
                }
                bVar8 = DAT_20000619;
                if (DAT_20000136 != '\0') {
                  DAT_20000136 = DAT_20000136 + -1;
                  bVar8 = DAT_20000138;
                }
                if ((bVar8 == 1) || (bVar8 != 2)) {
                  FUN_08006f28();
                }
                else {
                  FUN_08006f90();
                }
              }
            }
            else {
              if (DAT_20000136 != '\0') {
LAB_080085f8:
                if (DAT_20000137 != 10) goto LAB_080085fe;
              }
              bVar8 = DAT_2000061e;
              if (DAT_20000136 != '\0') {
                DAT_20000136 = DAT_20000136 + -1;
                bVar8 = DAT_20000138;
              }
              if ((bVar8 == 1) || (bVar8 != 2)) {
                FUN_080099fc();
              }
              else {
                FUN_08009a5c();
              }
            }
          }
          else {
            if (DAT_20000136 != '\0') {
LAB_080085ca:
              if (DAT_20000137 != 6) goto LAB_080085d0;
            }
            bVar8 = DAT_2000061a;
            if (DAT_20000136 != '\0') {
              DAT_20000136 = DAT_20000136 + -1;
              bVar8 = DAT_20000138;
            }
            if ((bVar8 == 1) || (bVar8 != 2)) {
              FUN_08007b58();
            }
            else {
              FUN_08007ba4();
            }
          }
        }
      }
      else {
        if (DAT_20000136 != '\0') {
LAB_08008568:
          if (DAT_20000137 != 4) goto LAB_0800856e;
        }
        bVar8 = DAT_20000618;
        if (DAT_20000136 != '\0') {
          DAT_20000136 = DAT_20000136 + -1;
          bVar8 = DAT_20000138;
        }
        if ((bVar8 == 1) || (bVar8 != 2)) {
          FUN_08009878();
        }
        else {
          FUN_08009984();
        }
      }
    }
  }
  else if ((DAT_20001a30 & 1) == 0) {
    bVar8 = DAT_20000616;
    if (DAT_20000136 != '\0') {
      bVar8 = DAT_20000138;
    }
    if ((bVar8 == 1) || (bVar8 != 2)) {
      FUN_080089a8(DAT_20001a14);
    }
    else {
      FUN_08008a80(DAT_20001a14);
    }
    goto LAB_080086de;
  }
  if ((DAT_20001a2f & 0xe) == 0) {
    if (DAT_20000136 != '\0') goto LAB_08008680;
LAB_08008686:
    if ((DAT_20001a30 & 1) != 0) {
      FUN_0800897c();
    }
  }
  else {
    if (DAT_20000136 != '\0') {
LAB_08008680:
      if (DAT_20000137 != 7) goto LAB_08008686;
    }
    bVar8 = DAT_2000061b;
    if (DAT_20000136 != '\0') {
      DAT_20000136 = DAT_20000136 + -1;
      bVar8 = DAT_20000138;
    }
    if ((bVar8 == 1) || (bVar8 != 2)) {
      FUN_08006c40();
    }
    else {
      FUN_08006d08();
    }
  }
  if (DAT_20001a3d == 4) {
    if ((int)((uint)DAT_20001a2f << 0x1a) < 0) {
      if ((DAT_2000061e == 1) || (DAT_2000061e != 2)) {
        FUN_080099fc();
      }
      else {
        FUN_08009a5c();
      }
      goto LAB_080086de;
    }
  }
  else if (DAT_20001a3d != 0) goto LAB_080086de;
  FUN_0800897c();
LAB_080086de:
  FUN_080090b4(&DAT_20000344);
  FUN_08009188(&DAT_20000254);
  return;
}



/* ==== 08005080 vec12_08005080 ==== */

void vec12_08005080(void)

{
  int iVar1;
  
  iVar1 = FUN_08005328(0x20);
  if (iVar1 == 0) {
    return;
  }
  DAT_40012c38 = 0;
  DAT_40012c3c = 0;
  DAT_40012c40 = 0;
  DAT_2000012c = 0;
  FUN_080051f8(0x20);
  return;
}



/* ==== 080050b4 vec14_080050b4 ==== */

void vec14_080050b4(void)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  byte bVar5;
  
  iVar2 = FUN_08005328(0x2000);
  if (iVar2 == 0) {
    return;
  }
  uVar4 = DAT_20001aa1 << 0x18 | (DAT_20001aa1 >> 8 & 0xff) << 0x10 | (DAT_20001aa1 >> 0x10 & 0xff) << 8 | DAT_20001aa1 >> 0x18;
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
      uVar3 = *(uint *)((int)&DAT_20001aa1 + uVar4 * 2 + 2);
      uVar3 = uVar3 << 0x18 | (uVar3 >> 8 & 0xff) << 0x10 | (uVar3 >> 0x10 & 0xff) << 8 | (uint)(byte)(&DAT_20001aa6)[uVar4 * 2];
      (&DAT_20001a8c)[uVar4 * 2] = (char)(uVar3 >> (uint)(byte)(0x18 - bVar1));
      iVar2 = uVar4 * 2;
      uVar4 = uVar4 + 1 & 0xff;
      (&DAT_20001a8d)[iVar2] = (char)(uVar3 >> (uint)(byte)(0x10 - bVar1));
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
  FUN_0800925c();
  FUN_080051f8(0x2000);
  return;
}



/* ==== 080051a0 vec15_080051a0 ==== */

void vec15_080051a0(void)

{
  int iVar1;
  
  iVar1 = FUN_08005328(0x20000);
  if (iVar1 == 0) {
    return;
  }
  DAT_200000a0 = DAT_200000a0 + '\x01';
  FUN_080051f8(0x20000);
  return;
}



/* ==== 080051c8 vec16_080051c8 ==== */

void vec16_080051c8(void)

{
  int iVar1;
  
  iVar1 = FUN_08005328(0x200000);
  if (iVar1 == 0) {
    return;
  }
  DAT_4000043c = 0;
  DAT_2000010d = 0;
  FUN_080051f8(0x200000);
  return;
}



/* ==== 080051f8 FUN_080051f8 ==== */

void FUN_080051f8(uint param_1)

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



/* ==== 08005210 FUN_08005210 ==== */

void FUN_08005210(uint *param_1,int param_2)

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



/* ==== 08005224 FUN_08005224 ==== */

void FUN_08005224(uint *param_1)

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



/* ==== 08005328 FUN_08005328 ==== */

bool FUN_08005328(uint param_1)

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



/* ==== 08005348 FUN_08005348 ==== */

void FUN_08005348(uint *param_1,uint param_2,int param_3)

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



/* ==== 08005358 FUN_08005358 ==== */

void FUN_08005358(uint *param_1,uint *param_2)

{
  *param_1 = *param_1 & 0xffff800f | param_2[2] | param_2[8] | param_2[4] | param_2[5] | param_2[6] | param_2[7] | param_2[9] | param_2[10];
  param_1[1] = param_2[3];
  param_1[2] = *param_2;
  param_1[3] = param_2[1];
  return;
}



/* ==== 080053aa FUN_080053aa ==== */

void FUN_080053aa(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 4) = param_2;
  return;
}



/* ==== 080053b0 FUN_080053b0 ==== */

void FUN_080053b0(undefined4 param_1)

{
  DAT_4002200c = param_1;
  return;
}



/* ==== 080053bc FUN_080053bc ==== */

void FUN_080053bc(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = FUN_0800546c(0xb0000);
  if (iVar2 == 4) {
    uVar1 = DAT_40022010;
    DAT_40022010 = uVar1 | 2;
    DAT_40022014 = param_1;
    uVar1 = DAT_40022010;
    DAT_40022010 = uVar1 | 0x40;
    FUN_0800546c(0xb0000);
    uVar1 = DAT_40022010;
    DAT_40022010 = uVar1 & 0x1ffd;
    return;
  }
  return;
}



/* ==== 080053fc FUN_080053fc ==== */

void FUN_080053fc(void)

{
  uint uVar1;
  
  uVar1 = DAT_40022010;
  DAT_40022010 = uVar1 | 0x80;
  return;
}



/* ==== 0800540c FUN_0800540c ==== */

void FUN_0800540c(undefined2 *param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = FUN_0800546c(0x2000);
  if (iVar2 != 4) {
    return;
  }
  uVar1 = DAT_40022010;
  DAT_40022010 = uVar1 | 1;
  *param_1 = (short)param_2;
  iVar2 = FUN_0800546c(0x2000);
  if (iVar2 == 4) {
    param_1[1] = (short)((uint)param_2 >> 0x10);
    FUN_0800546c(0x2000);
  }
  uVar1 = DAT_40022010;
  DAT_40022010 = uVar1 & 0x1ffe;
  return;
}



/* ==== 08005454 FUN_08005454 ==== */

void FUN_08005454(void)

{
  DAT_40022004 = 0x45670123;
  DAT_40022004 = 0xcdef89ab;
  return;
}



/* ==== 0800546c FUN_0800546c ==== */

int FUN_0800546c(int param_1)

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



/* ==== 080054d0 FUN_080054d0 ==== */

void FUN_080054d0(uint *param_1,ushort *param_2)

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



/* ==== 08005580 FUN_08005580 ==== */

void FUN_08005580(uint param_1,int param_2)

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



/* ==== 080055ec FUN_080055ec ==== */

void FUN_080055ec(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x14) = param_2;
  return;
}



/* ==== 080055f0 FUN_080055f0 ==== */

void FUN_080055f0(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x10) = param_2;
  return;
}



/* ==== 080055f4 FUN_080055f4 ==== */

void FUN_080055f4(undefined2 *param_1)

{
  *param_1 = 0xffff;
  *(undefined1 *)(param_1 + 1) = 2;
  *(undefined1 *)((int)param_1 + 3) = 4;
  return;
}



/* ==== 08005604 vec-13_08005604 ==== */

void vec_13_08005604(void)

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



/* ==== 08005614 FUN_08005614 ==== */

void FUN_08005614(byte *param_1)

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



/* ==== 08005684 FUN_08005684 ==== */

void FUN_08005684(uint param_1)

{
  DAT_e000ed0c = param_1 | 0x5fa0000;
  return;
}



/* ==== 08005698 FUN_08005698 ==== */

void FUN_08005698(uint param_1,uint param_2)

{
  DAT_e000ed08 = param_1 | param_2 & 0x1fffff80;
  return;
}



/* ==== 080056b0 FUN_080056b0 ==== */

void FUN_080056b0(void)

{
  uint uVar1;
  
  FUN_08005760();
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
  FUN_08005f40();
  FUN_08005ee8();
  FUN_08005fb4();
  FUN_08005ff4();
  FUN_08005ae4(&LAB_0800617c_1,0,&DAT_20000d14,0x2b,0xffff,&DAT_20000b18,0x80,0,3);
  FUN_08005ae4(&LAB_08006198_1,0,&DAT_20000b14,0x2a,0xfffe,&DAT_20000918,0x80,0,3);
  FUN_08005762();
  return;
}



/* ==== 08005760 FUN_08005760 ==== */

void FUN_08005760(void)

{
  return;
}



/* ==== 08005762 FUN_08005762 ==== */

void FUN_08005762(void)

{
  return;
}



/* ==== 08005764 FUN_08005764 ==== */

void FUN_08005764(void)

{
  if ((DAT_2000001b == '\x01') && (DAT_20000016 != -1)) {
    DAT_20000016 = DAT_20000016 + '\x01';
  }
  return;
}



/* ==== 080057d8 FUN_080057d8 ==== */

undefined1 * FUN_080057d8(undefined4 param_1)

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
    *(undefined1 **)(puVar1 + 0x14) = &LAB_08005814;
    FUN_08005ed4(puVar1);
  }
  return puVar1;
}



/* ==== 08005818 FUN_08005818 ==== */

int FUN_08005818(char *param_1,undefined4 param_2,undefined1 *param_3)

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
          FUN_08005e8c(param_1);
          FUN_08004254(uVar3);
          FUN_08006034();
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
              FUN_08005e44(DAT_20000034,param_1);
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



/* ==== 080058dc FUN_080058dc ==== */

undefined4 FUN_080058dc(char *param_1,undefined4 param_2)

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
    FUN_08005dd4(param_1,param_2,2,0);
    FUN_08004254(uVar1);
    FUN_08006034();
  }
  return 0;
}



/* ==== 08005928 FUN_08005928 ==== */

void FUN_08005928(void)

{
  bool bVar1;
  
  if (DAT_2000001b != '\0') {
    return;
  }
  FUN_0800607c();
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



/* ==== 08005958 FUN_08005958 ==== */

void FUN_08005958(void)

{
  FUN_08005c70(2);
  FUN_0800424c();
  DAT_20000030 = 0;
  FUN_08004254();
  FUN_08005c70(10);
  FUN_0800424c();
  DAT_20000028 = DAT_20000030;
  DAT_20000015 = 1;
  FUN_08004254();
  return;
}



/* ==== 0800598c FUN_0800598c ==== */

void FUN_0800598c(void)

{
  return;
}



/* ==== 08005990 FUN_08005990 ==== */

undefined4 FUN_08005990(uint param_1,uint param_2)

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
  if ((&DAT_20000d18)[param_2] == 0) {
    if (param_1 == 0xff) {
      param_1 = (uint)*(byte *)(DAT_20000034 + 0x2e);
    }
    iVar8 = (&DAT_20000d18)[param_1];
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
      (&DAT_20000d18)[param_1] = 0;
      (&DAT_20000d18)[param_2] = iVar8;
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
        FUN_08006034();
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



/* ==== 08005ae4 FUN_08005ae4 ==== */

int FUN_08005ae4(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,undefined4 param_5,undefined4 param_6,undefined4 param_7,
                undefined4 param_8,undefined4 param_9)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  uVar3 = param_3;
  iVar1 = param_4;
  FUN_0800424c();
  if (DAT_20000016 == '\0') {
    if ((&DAT_20000d18)[param_4] == 0) {
      (&DAT_20000d18)[param_4] = 1;
      FUN_08004254();
      FUN_0800622c(param_6,param_7,param_9);
      uVar2 = FUN_08005bf8(param_1,param_2,param_3,param_9);
      iVar1 = FUN_0800609c(param_4,uVar2,param_6,param_5,param_7,param_8,param_9,param_1,param_2,uVar3,iVar1);
      if (iVar1 == 0) {
        if (DAT_2000001b == '\x01') {
          FUN_08006034();
        }
      }
      else {
        FUN_0800424c();
        (&DAT_20000d18)[param_4] = 0;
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



/* ==== 08005b7c FUN_08005b7c ==== */

void FUN_08005b7c(void)

{
  return;
}



/* ==== 08005b7e FUN_08005b7e ==== */

void FUN_08005b7e(void)

{
  return;
}



/* ==== 08005b80 FUN_08005b80 ==== */

void FUN_08005b80(void)

{
  return;
}



/* ==== 08005b84 FUN_08005b84 ==== */

undefined4 FUN_08005b84(uint param_1,int *param_2)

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
  iVar2 = (&DAT_20000d18)[param_1];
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



/* ==== 08005bf8 FUN_08005bf8 ==== */

undefined4 * FUN_08005bf8(undefined4 param_1,undefined4 param_2,undefined4 *param_3)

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



/* ==== 08005c6c FUN_08005c6c ==== */

void FUN_08005c6c(void)

{
  return;
}



/* ==== 08005c70 FUN_08005c70 ==== */

void FUN_08005c70(int param_1)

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
  FUN_08006034();
  return;
}



/* ==== 08005cc8 FUN_08005cc8 ==== */

void FUN_08005cc8(undefined4 param_1)

{
  FUN_0800424c();
  DAT_2000004c = param_1;
  FUN_08004254();
  return;
}



/* ==== 08005ce0 FUN_08005ce0 ==== */

void FUN_08005ce0(void)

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



/* ==== 08005d7c FUN_08005d7c ==== */

undefined4 FUN_08005d7c(void)

{
  return DAT_20000000;
}



/* ==== 08005d88 vec-1_08005d88 ==== */

void vec_1_08005d88(void)

{
  char cVar1;
  undefined4 uVar2;
  bool bVar3;
  
  FUN_0800424c();
  DAT_20000016 = DAT_20000016 + '\x01';
  FUN_08004254();
  FUN_08005ce0();
  if (DAT_2000001b != '\x01') {
    return;
  }
  uVar2 = FUN_0800424c();
  if (((DAT_20000016 == '\0') || (cVar1 = DAT_20000016 + -1, bVar3 = DAT_20000016 == '\x01', DAT_20000016 = cVar1, bVar3)) && (DAT_20000017 == '\0'))
  {
    FUN_0800607c();
    DAT_2000003c = (&DAT_20000d18)[DAT_20000019];
    if ((uint)DAT_20000019 != (uint)DAT_20000018) {
      *(int *)(DAT_2000003c + 0x34) = *(int *)(DAT_2000003c + 0x34) + 1;
      DAT_20000020 = DAT_20000020 + 1;
      FUN_08004284();
    }
  }
  FUN_08004254(uVar2);
  return;
}



/* ==== 08005dac FUN_08005dac ==== */

void FUN_08005dac(void)

{
  uint uVar1;
  
  uVar1 = FUN_08005d7c();
  DAT_e000e014 = uVar1 / 100 - 1;
  uVar1 = DAT_e000e010;
  DAT_e000e010 = uVar1 | 5;
  uVar1 = DAT_e000e010;
  DAT_e000e010 = uVar1 | 2;
  return;
}



/* ==== 08005dd4 FUN_08005dd4 ==== */

uint FUN_08005dd4(int param_1,undefined4 param_2,uint param_3,undefined1 param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  
  uVar1 = (uint)(byte)(&DAT_0800a566)[*(byte *)(param_1 + 10)];
  uVar4 = (uint)(byte)(&DAT_0800a566)[*(byte *)(param_1 + uVar1 + 0xb)] + uVar1 * 8 & 0xff;
  iVar3 = (&DAT_20000d18)[uVar4];
  *(undefined4 *)(iVar3 + 0x24) = param_2;
  *(undefined4 *)(iVar3 + 0x28) = 0;
  uVar2 = (uint)*(byte *)(iVar3 + 0x2c) & ~param_3;
  *(char *)(iVar3 + 0x2c) = (char)uVar2;
  *(undefined1 *)(iVar3 + 0x2d) = param_4;
  if (-1 < (int)(uVar2 << 0x1c)) {
    DAT_2000001a = *(byte *)(iVar3 + 0x32) | DAT_2000001a;
    (&DAT_20000050)[uVar1] = (&DAT_20000050)[uVar1] | *(byte *)(iVar3 + 0x31);
  }
  FUN_08005e44(iVar3,param_1);
  if (*(int *)(iVar3 + 0x20) != 0) {
    FUN_08005e64(iVar3);
    *(int *)(iVar3 + 0x1c) = param_1;
  }
  return uVar4;
}



/* ==== 08005e44 FUN_08005e44 ==== */

void FUN_08005e44(int param_1,int param_2)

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



/* ==== 08005e64 FUN_08005e64 ==== */

void FUN_08005e64(int param_1,int *param_2)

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



/* ==== 08005e8c FUN_08005e8c ==== */

void FUN_08005e8c(int param_1)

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



/* ==== 08005ed4 FUN_08005ed4 ==== */

void FUN_08005ed4(int param_1)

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



/* ==== 08005ee8 FUN_08005ee8 ==== */

void FUN_08005ee8(void)

{
  ushort uVar1;
  uint uVar2;
  
  FUN_08005fa0(&DAT_20000648,0x2d0);
  uVar2 = 0;
  do {
    uVar1 = (short)uVar2 + 1;
    (&DAT_20000648)[uVar2 * 0x18] = 0;
    (&DAT_2000064c)[uVar2 * 6] = &DAT_20000648 + (uint)uVar1 * 0x18;
    (&DAT_2000065c)[uVar2 * 6] = &DAT_08005f38;
    uVar2 = (uint)uVar1;
  } while (uVar2 < 0x1d);
  (&DAT_20000648)[uVar2 * 0x18] = 0;
  (&DAT_2000064c)[uVar2 * 6] = 0;
  (&DAT_2000065c)[uVar2 * 6] = &DAT_08005f38;
  DAT_20000024 = &DAT_20000648;
  return;
}



/* ==== 08005f40 FUN_08005f40 ==== */

void FUN_08005f40(void)

{
  byte bVar1;
  uint uVar2;
  
  FUN_08005fa0(&DAT_20000dc8,0x390);
  FUN_08005fa0(&DAT_20000d18,0xb0);
  uVar2 = 0;
  do {
    bVar1 = (char)uVar2 + 1;
    (&DAT_20000ddc)[uVar2 * 0x13] = &DAT_20000dc8 + (uint)bVar1 * 0x4c;
    uVar2 = (uint)bVar1;
  } while (uVar2 < 0xb);
  (&DAT_20000ddc)[uVar2 * 0x13] = 0;
  DAT_20000038 = &DAT_20000dc8;
  DAT_20000040 = 0;
  return;
}



/* ==== 08005fa0 FUN_08005fa0 ==== */

void FUN_08005fa0(undefined1 *param_1,uint param_2)

{
  for (; param_2 != 0; param_2 = param_2 - 1 & 0xffff) {
    *param_1 = 0;
    param_1 = param_1 + 1;
  }
  return;
}



/* ==== 08005fb4 FUN_08005fb4 ==== */

void FUN_08005fb4(void)

{
  uint uVar1;
  uint uVar2;
  
  FUN_08005fa0(&DAT_20001158,200);
  uVar1 = 0;
  do {
    uVar2 = uVar1 + 1 & 0xffff;
    (&DAT_2000115c)[uVar1 * 5] = &DAT_2000116c + uVar1 * 0x14;
    uVar1 = uVar2;
  } while (uVar2 < 9);
  (&DAT_2000115c)[uVar2 * 5] = 0;
  DAT_20000044 = &DAT_20001158;
  return;
}



/* ==== 08005ff4 FUN_08005ff4 ==== */

void FUN_08005ff4(void)

{
  ushort uVar1;
  uint uVar2;
  
  FUN_08005fa0(&DAT_20001220,0xf0);
  uVar2 = 0;
  do {
    uVar1 = (short)uVar2 + 1;
    (&DAT_20001220)[uVar2 * 6] = &DAT_20001220 + (uint)uVar1 * 6;
    uVar2 = (uint)uVar1;
  } while (uVar2 < 9);
  (&DAT_20001220)[uVar2 * 6] = 0;
  DAT_20000048 = &DAT_20001220;
  return;
}



/* ==== 08006034 FUN_08006034 ==== */

void FUN_08006034(void)

{
  undefined4 uVar1;
  
  uVar1 = FUN_0800424c();
  if ((DAT_20000016 == '\0') && (DAT_20000017 == '\0')) {
    FUN_0800607c();
    DAT_2000003c = (&DAT_20000d18)[DAT_20000019];
    if ((uint)DAT_20000019 != (uint)DAT_20000018) {
      *(int *)(DAT_2000003c + 0x34) = *(int *)(DAT_2000003c + 0x34) + 1;
      DAT_20000020 = DAT_20000020 + 1;
      FUN_0800427a();
    }
  }
  FUN_08004254(uVar1);
  return;
}



/* ==== 0800607c FUN_0800607c ==== */

void FUN_0800607c(void)

{
  DAT_20000019 = (&DAT_0800a566)[(byte)(&DAT_20000050)[(byte)(&DAT_0800a566)[DAT_2000001a]]] + (&DAT_0800a566)[DAT_2000001a] * '\b';
  return;
}



/* ==== 0800609c FUN_0800609c ==== */

undefined4
FUN_0800609c(uint param_1,undefined4 param_2,undefined4 param_3,undefined2 param_4,undefined4 param_5,undefined4 param_6,undefined2 param_7)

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
    FUN_0800598c(puVar2);
    FUN_08005b7c(puVar2);
    uVar3 = FUN_0800424c();
    (&DAT_20000d18)[param_1] = puVar2;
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



/* ==== 080061f4 FUN_080061f4 ==== */

void FUN_080061f4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  undefined4 uStack_18;
  undefined4 local_14;
  
  uVar2 = 0;
  uStack_18 = param_3;
  local_14 = param_4;
  do {
    iVar1 = FUN_08005b84(uVar2,&uStack_18);
    if (((iVar1 == 0) && (iVar1 = (&DAT_20000d18)[uVar2], iVar1 != 0)) && (iVar1 != 1)) {
      *(int *)(iVar1 + 0x40) = *(int *)(iVar1 + 8) + *(int *)(iVar1 + 0xc) * 4;
      *(undefined4 *)(iVar1 + 0x44) = local_14;
    }
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0x2c);
  return;
}



/* ==== 0800622c FUN_0800622c ==== */

void FUN_0800622c(undefined4 *param_1,int param_2,uint param_3)

{
  if (((param_3 & 1) != 0) && ((int)(param_3 << 0x1e) < 0)) {
    for (; param_2 != 0; param_2 = param_2 + -1) {
      *param_1 = 0;
      param_1 = param_1 + 1;
    }
  }
  return;
}



/* ==== 08006244 FUN_08006244 ==== */

void FUN_08006244(undefined4 param_1)

{
  DAT_420e0020 = param_1;
  return;
}



/* ==== 08006250 FUN_08006250 ==== */

void FUN_08006250(uint param_1)

{
  uint uVar1;
  
  uVar1 = DAT_40021004;
  DAT_40021004 = param_1 | uVar1 & 0xffff3fff;
  return;
}



/* ==== 08006264 FUN_08006264 ==== */

void FUN_08006264(uint param_1,int param_2)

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



/* ==== 0800627c FUN_0800627c ==== */

void FUN_0800627c(uint param_1,int param_2)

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



/* ==== 08006294 FUN_08006294 ==== */

void FUN_08006294(uint param_1,int param_2)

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



/* ==== 080062ac FUN_080062ac ==== */

void FUN_080062ac(uint param_1,int param_2)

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



/* ==== 080062c4 FUN_080062c4 ==== */

void FUN_080062c4(uint *param_1)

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
  uVar3 = *param_1 >> (&DAT_20000638)[(uVar4 & 0xf0) >> 4];
  param_1[1] = uVar3;
  uVar4 = DAT_40021004;
  param_1[2] = uVar3 >> (&DAT_20000638)[(uVar4 & 0x700) >> 8];
  uVar4 = DAT_40021004;
  sVar1 = (&DAT_20000638)[(uVar4 & 0x3800) >> 0xb];
  param_1[3] = uVar3 >> sVar1;
  uVar4 = DAT_40021004;
  param_1[4] = (uVar3 >> sVar1) / (uint)(byte)(&DAT_20000634)[(uVar4 & 0xc000) >> 0xe];
  return;
}



/* ==== 08006374 FUN_08006374 ==== */

void FUN_08006374(int param_1)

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



/* ==== 08006398 FUN_08006398 ==== */

void FUN_08006398(ushort *param_1,int param_2)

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



/* ==== 080063aa FUN_080063aa ==== */

void FUN_080063aa(int param_1,ushort param_2,int param_3)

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



/* ==== 080063ba FUN_080063ba ==== */

void FUN_080063ba(ushort *param_1,ushort *param_2)

{
  *param_1 = *param_1 & 0x3040 | *param_2 | param_2[1] | param_2[2] | param_2[3] | param_2[4] | param_2[5] | param_2[6] | param_2[7];
  param_1[0xe] = param_1[0xe] & 0xf7ff;
  param_1[8] = param_2[8];
  return;
}



/* ==== 08006410 FUN_08006410 ==== */

void FUN_08006410(void)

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



/* ==== 080064b4 FUN_080064b4 ==== */

void FUN_080064b4(void)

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
  FUN_08006410();
  DAT_e000ed08 = 0x8000000;
  return;
}



/* ==== 08006504 vec28_08006504 ==== */

void vec28_08006504(void)

{
  ushort uVar1;
  
  uVar1 = DAT_40000010;
  if ((uVar1 & 1) == 0) {
    return;
  }
  DAT_40000010 = 0xfffe;
  if (DAT_2000011c < 0x40) {
    *(uint *)((DAT_20000119 & 1) * 0x100 + 0x200025c0 + DAT_2000011c * 4) = (uint)(DAT_2000010e >> 4) << 0x10;
    DAT_2000011c = DAT_2000011c + 1;
    return;
  }
  DAT_20000119 = DAT_20000119 + 1;
  DAT_2000011c = 0;
  DAT_20000118 = 1;
  return;
}



/* ==== 0800651c vec54_0800651c ==== */

void vec54_0800651c(void)

{
  ushort uVar1;
  char cVar2;
  undefined4 uVar3;
  bool bVar4;
  
  uVar1 = DAT_40001010;
  if ((uVar1 & 1) == 0) {
    return;
  }
  FUN_08005764();
  DAT_40001010 = 0xfffe;
  DAT_20000064 = DAT_20000064 + 1;
  if (0x13 < DAT_20000064) {
    DAT_20000064 = 1;
    if (DAT_20000058 != 0) {
      FUN_080058dc(DAT_20000058,1);
    }
  }
  DAT_20000068 = DAT_20000068 + 1;
  if (4 < DAT_20000068) {
    DAT_20000068 = 1;
    if (DAT_2000005c != 0) {
      FUN_080058dc(DAT_2000005c,1);
    }
  }
  DAT_20000066 = DAT_20000066 + 1;
  if (200 < DAT_20000066) {
    DAT_20000066 = 1;
    if (DAT_20000060 != 0) {
      FUN_080058dc(DAT_20000060,1);
    }
  }
  if (DAT_2000001b != '\x01') {
    return;
  }
  uVar3 = FUN_0800424c();
  if (((DAT_20000016 == '\0') || (cVar2 = DAT_20000016 + -1, bVar4 = DAT_20000016 == '\x01', DAT_20000016 = cVar2, bVar4)) && (DAT_20000017 == '\0'))
  {
    FUN_0800607c();
    DAT_2000003c = (&DAT_20000d18)[DAT_20000019];
    if ((uint)DAT_20000019 != (uint)DAT_20000018) {
      *(int *)(DAT_2000003c + 0x34) = *(int *)(DAT_2000003c + 0x34) + 1;
      DAT_20000020 = DAT_20000020 + 1;
      FUN_08004284();
    }
  }
  FUN_08004254(uVar3);
  return;
}



/* ==== 080065a0 FUN_080065a0 ==== */

void FUN_080065a0(ushort *param_1,int param_2)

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



/* ==== 080065b2 FUN_080065b2 ==== */

void FUN_080065b2(int param_1,ushort *param_2)

{
  *(ushort *)(param_1 + 0x44) = param_2[6] | *param_2 | param_2[1] | param_2[2] | param_2[3] | param_2[4] | param_2[5];
  return;
}



/* ==== 080065d6 FUN_080065d6 ==== */

void FUN_080065d6(int param_1,ushort param_2)

{
  *(ushort *)(param_1 + 0x10) = ~param_2;
  return;
}



/* ==== 080065dc FUN_080065dc ==== */

void FUN_080065dc(ushort *param_1,int param_2)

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



/* ==== 080065ee FUN_080065ee ==== */

void FUN_080065ee(int param_1,int param_2)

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



/* ==== 08006604 FUN_08006604 ==== */

void FUN_08006604(int param_1,ushort param_2,int param_3)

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



/* ==== 08006614 FUN_08006614 ==== */

void FUN_08006614(int param_1,ushort param_2,ushort param_3)

{
  *(ushort *)(param_1 + 0x48) = param_2 | param_3;
  return;
}



/* ==== 0800661c FUN_0800661c ==== */

void FUN_0800661c(int param_1,ushort param_2,int param_3)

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



/* ==== 0800662c FUN_0800662c ==== */

void FUN_0800662c(undefined *param_1,ushort *param_2)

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
    if (!bVar5) goto LAB_080066a0;
  }
  uVar2 = (uVar2 & 0xfff7 | param_2[5]) & 0xfffb | param_2[2];
  uVar3 = uVar3 & 0xfcff | param_2[6] | param_2[7];
LAB_080066a0:
  *(ushort *)(param_1 + 4) = uVar3;
  *(ushort *)(param_1 + 0x18) = uVar1 | *(ushort *)(param_1 + 0x18) & 0xff8c;
  *(ushort *)(param_1 + 0x34) = param_2[3];
  *(ushort *)(param_1 + 0x20) = uVar2;
  return;
}



/* ==== 080066b0 FUN_080066b0 ==== */

void FUN_080066b0(int param_1,ushort param_2)

{
  *(ushort *)(param_1 + 0x18) = param_2 | *(ushort *)(param_1 + 0x18) & 0xfff7;
  return;
}



/* ==== 080066bc FUN_080066bc ==== */

void FUN_080066bc(undefined *param_1,short *param_2)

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



/* ==== 0800673e FUN_0800673e ==== */

void FUN_0800673e(int param_1,short param_2)

{
  *(ushort *)(param_1 + 0x18) = *(ushort *)(param_1 + 0x18) & 0xf7ff | param_2 << 8;
  return;
}



/* ==== 0800674c FUN_0800674c ==== */

void FUN_0800674c(undefined *param_1,ushort *param_2)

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



/* ==== 080067cc FUN_080067cc ==== */

void FUN_080067cc(int param_1,ushort param_2)

{
  *(ushort *)(param_1 + 0x1c) = param_2 | *(ushort *)(param_1 + 0x1c) & 0xfff7;
  return;
}



/* ==== 080067d8 FUN_080067d8 ==== */

void FUN_080067d8(undefined *param_1,short *param_2)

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



/* ==== 0800683c FUN_0800683c ==== */

void FUN_0800683c(int param_1,short param_2)

{
  *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) & 0xf7ff | param_2 << 8;
  return;
}



/* ==== 0800684a FUN_0800684a ==== */

void FUN_0800684a(undefined2 *param_1)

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



/* ==== 08006860 FUN_08006860 ==== */

void FUN_08006860(ushort *param_1,ushort *param_2)

{
  ushort uVar1;
  ushort *unaff_r4;
  ushort *puVar2;
  bool bVar3;
  
  uVar1 = *param_1;
  if (param_1 == (ushort *)&DAT_40012c00 || param_1 == (ushort *)&UNK_40013400) {
LAB_08006896:
    uVar1 = uVar1 & 0xff8f | param_2[1];
  }
  else {
    if (param_1 != (ushort *)&DAT_40000000) {
      unaff_r4 = param_1 + -0x20000000;
    }
    if (param_1 == (ushort *)&DAT_40000000 || unaff_r4 == (ushort *)0x400) goto LAB_08006896;
    puVar2 = (ushort *)0x0;
    if (param_1 != (ushort *)&UNK_40000800) {
      puVar2 = param_1 + -0x20000000;
    }
    if (param_1 == (ushort *)&UNK_40000800 || puVar2 == (ushort *)0xc00) goto LAB_08006896;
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
    if (!bVar3) goto LAB_080068ec;
  }
  param_1[0x18] = (ushort)(byte)param_2[4];
LAB_080068ec:
  param_1[10] = 1;
  return;
}



/* ==== 080068fc FUN_080068fc ==== */

void FUN_080068fc(ushort *param_1,int param_2)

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



/* ==== 08006910 FUN_08006910 ==== */

void FUN_08006910(uint param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    FUN_080055ec(&DAT_40010800,0x20);
    if ((param_1 & 1) == 0) {
      FUN_080055ec(&DAT_40010800,0x40);
    }
    else {
      FUN_080055f0();
    }
    param_1 = param_1 >> 1;
    FUN_080055f0(&DAT_40010800,0x20);
    bVar1 = bVar1 + 1;
  } while (bVar1 < 8);
  return;
}



/* ==== 0800694c FUN_0800694c ==== */

void FUN_0800694c(uint param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    FUN_080055ec(&DAT_40010c00,0x400);
    if ((param_1 & 1) == 0) {
      FUN_080055ec(&DAT_40010c00,0x800);
    }
    else {
      FUN_080055f0();
    }
    param_1 = param_1 >> 1;
    FUN_080055f0(&DAT_40010c00,0x400);
    bVar1 = bVar1 + 1;
  } while (bVar1 < 8);
  return;
}



/* ==== 08006994 FUN_08006994 ==== */

void FUN_08006994(uint param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    FUN_080055ec(&DAT_40010c00,0x40);
    if ((param_1 & 1) == 0) {
      FUN_080055ec(&DAT_40010c00,0x80);
    }
    else {
      FUN_080055f0();
    }
    param_1 = param_1 >> 1;
    FUN_080055f0(&DAT_40010c00,0x40);
    bVar1 = bVar1 + 1;
  } while (bVar1 < 8);
  return;
}



/* ==== 080069d0 FUN_080069d0 ==== */

void FUN_080069d0(uint param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    FUN_080055ec(&DAT_40010c00,8);
    if ((param_1 & 1) == 0) {
      FUN_080055ec(&DAT_40010c00,0x10);
    }
    else {
      FUN_080055f0();
    }
    param_1 = param_1 >> 1;
    FUN_080055f0(&DAT_40010c00,8);
    bVar1 = bVar1 + 1;
  } while (bVar1 < 8);
  return;
}



/* ==== 08006a0c FUN_08006a0c ==== */

void FUN_08006a0c(void)

{
  FUN_080055ec(&DAT_40010800,0x10);
  return;
}



/* ==== 08006a18 FUN_08006a18 ==== */

void FUN_08006a18(void)

{
  FUN_080055ec(&DAT_40010c00,4);
  return;
}



/* ==== 08006a24 FUN_08006a24 ==== */

void FUN_08006a24(void)

{
  FUN_080055ec(&DAT_40010c00,0x20);
  return;
}



/* ==== 08006a30 FUN_08006a30 ==== */

void FUN_08006a30(void)

{
  FUN_080055ec(&DAT_40010800,0x8000);
  return;
}



/* ==== 08006a40 FUN_08006a40 ==== */

void FUN_08006a40(void)

{
  FUN_080055f0(&DAT_40010800,0x10);
  return;
}



/* ==== 08006a4c FUN_08006a4c ==== */

void FUN_08006a4c(void)

{
  FUN_080055f0(&DAT_40010c00,4);
  return;
}



/* ==== 08006a58 FUN_08006a58 ==== */

void FUN_08006a58(void)

{
  FUN_080055f0(&DAT_40010c00,0x20);
  return;
}



/* ==== 08006a64 FUN_08006a64 ==== */

void FUN_08006a64(void)

{
  FUN_080055f0(&DAT_40010800,0x8000);
  return;
}



/* ==== 08006a74 FUN_08006a74 ==== */

undefined8 FUN_08006a74(int param_1)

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
  FUN_08006a30();
  FUN_080069d0(0x40);
  FUN_08006a64();
  FUN_08006a30();
  FUN_080069d0(0xc0);
  uVar3 = 0;
  do {
    FUN_080069d0(*(undefined1 *)((int)&local_20 + uVar3));
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x10);
  FUN_08006a64();
  FUN_08006a30();
  FUN_080069d0(0x8f);
  FUN_08006a64();
  return CONCAT44(local_1c,local_20);
}



/* ==== 08006ad4 FUN_08006ad4 ==== */

undefined8 FUN_08006ad4(int param_1)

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
  FUN_08006a24();
  FUN_08006994(0x40);
  FUN_08006a58();
  FUN_08006a24();
  FUN_08006994(0xc0);
  uVar3 = 0;
  do {
    FUN_08006994(*(undefined1 *)((int)&local_20 + uVar3));
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x10);
  FUN_08006a58();
  FUN_08006a24();
  FUN_08006994(0x8f);
  FUN_08006a58();
  return CONCAT44(local_1c,local_20);
}



/* ==== 08006b34 FUN_08006b34 ==== */

undefined8 FUN_08006b34(int param_1)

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
  FUN_08006a18();
  FUN_0800694c(0x40);
  FUN_08006a4c();
  FUN_08006a18();
  FUN_0800694c(0xc0);
  uVar3 = 0;
  do {
    FUN_0800694c(*(undefined1 *)((int)&local_20 + uVar3));
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x10);
  FUN_08006a4c();
  FUN_08006a18();
  FUN_0800694c(0x8f);
  FUN_08006a4c();
  return CONCAT44(local_1c,local_20);
}



/* ==== 08006bf4 FUN_08006bf4 ==== */

/* WARNING: Removing unreachable block (ram,0x08006c18) */
/* WARNING: Removing unreachable block (ram,0x08006c1c) */
/* WARNING: Removing unreachable block (ram,0x08006c20) */

undefined4 FUN_08006bf4(void)

{
  return 1;
}



/* ==== 08006c40 FUN_08006c40 ==== */

void FUN_08006c40(void)

{
  int iVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  
  if (((int)((uint)DAT_20001a2f << 0x1e) < 0) || (0x96 < DAT_20000136)) {
    iVar1 = FUN_0800848c((DAT_20000154 & 0x3fff) << 2);
    FUN_08009488(&DAT_20000254,0,0x17,0x1c2,200);
    uVar4 = (uint)(iVar1 * 0xfd) / 18000 & 0xff;
    FUN_08009488(&DAT_20000524,0x18,0x10,0x208,uVar4);
    FUN_08009488(&DAT_20000344,0,0x10,0x208,uVar4);
    uVar3 = 0x1cc;
    uVar5 = 200;
  }
  else {
    if (DAT_20000154 % 0x3c < 0x1f) {
      uVar5 = 200;
    }
    else {
      uVar5 = 2;
    }
    if (-1 < (int)((uint)DAT_20001a2f << 0x1d)) {
      uVar3 = 0x1cc;
      puVar2 = &DAT_20000254;
      goto LAB_08006cd4;
    }
    uVar3 = 0x1c2;
  }
  puVar2 = &DAT_20000434;
LAB_08006cd4:
  FUN_08009488(puVar2,0,0x17,uVar3,uVar5);
  return;
}



/* ==== 08006d08 FUN_08006d08 ==== */

void FUN_08006d08(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined1 local_1c [4];
  undefined1 auStack_18 [4];
  
  if (((int)((uint)DAT_20001a2f << 0x1e) < 0) || (0x96 < DAT_20000136)) {
    iVar1 = FUN_0800848c((DAT_20000154 & 0x3fff) << 2);
    FUN_08009488(&DAT_20000254,0,0x17,0x1c2,200);
    uVar3 = (uint)(iVar1 * 0xfd) / 18000 & 0xff;
    FUN_08009488(&DAT_20000524,0x18,0x10,0x208,uVar3);
    FUN_08009488(&DAT_20000344,0,0x10,0x208,uVar3);
    FUN_08009488(&DAT_20000434,0,0x17,0x1cc,200);
  }
  else {
    FUN_08008710(auStack_18,0x1cc);
    iVar1 = FUN_08009810(local_1c);
    if (iVar1 == 1) {
      FUN_08009714(&DAT_200040b0,0,0x10,auStack_18);
    }
    uVar3 = 0;
    do {
      uVar2 = uVar3 + 1 & 0xff;
      (&DAT_20000569)[uVar3] = (&DAT_200040b0)[uVar3];
      uVar3 = uVar2;
    } while (uVar2 < 0x30);
  }
  return;
}



/* ==== 08006dec FUN_08006dec ==== */

void FUN_08006dec(void)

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
      goto LAB_08006e36;
    }
  }
  else {
    DAT_20000110 = 0;
    DAT_42210184 = 0;
  }
  DAT_42210180 = 0;
LAB_08006e36:
  DAT_20000111 = DAT_20000111 + 1;
  return;
}



/* ==== 08006e48 FUN_08006e48 ==== */

void FUN_08006e48(void)

{
  undefined4 in_r3;
  undefined4 local_20;
  
  local_20 = in_r3;
  FUN_08006294(4,1);
  FUN_0800627c(0x8000000);
  FUN_08006244(1);
  FUN_08006374(0);
  FUN_08004b54(0);
  FUN_08006244(0);
  local_20 = 0x10030001;
  FUN_080054d0(&DAT_40010800,&local_20);
  local_20 = 0x10030002;
  FUN_080054d0(&DAT_40010800,&local_20);
  local_20 = 0x10030004;
  FUN_080054d0(&DAT_40010800,&local_20);
  local_20 = 0x10030002;
  FUN_080054d0(&DAT_40010c00,&local_20);
  DAT_42218184 = 1;
  DAT_42210188 = 1;
  return;
}



/* ==== 08006ef4 FUN_08006ef4 ==== */

void FUN_08006ef4(void)

{
  undefined4 in_r3;
  undefined4 uStack_8;
  
  uStack_8 = in_r3;
  DAT_20000060 = FUN_080057d8(0);
  do {
    thunk_FUN_08009434();
    FUN_08005818(DAT_20000060,100,&uStack_8);
  } while( true );
}



/* ==== 08006f14 FUN_08006f14 ==== */

undefined8 FUN_08006f14(void)

{
  undefined4 extraout_r1;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  undefined4 local_14 [2];
  
  FUN_08007f2c();
  local_1c = (undefined2)extraout_r1;
  local_1a = (undefined2)((uint)extraout_r1 >> 0x10);
  local_20 = 20000;
  local_1e = 0;
  FUN_0800627c(1);
  local_20 = 1;
  local_1c = (undefined2)(DAT_20000000 / 20000);
  local_1a = 0;
  local_1e = 0;
  FUN_08006860(0x40000000,&local_20);
  FUN_080068fc(0x40000000,0);
  local_14[0] = 0x100041c;
  FUN_08005614(local_14);
  FUN_080065dc(0x40000000,1);
  FUN_0800661c(0x40000000,1);
  return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
}



/* ==== 08006f28 FUN_08006f28 ==== */

void FUN_08006f28(void)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  ushort uVar4;
  
  uVar4 = ((ushort)DAT_20001a1f + (ushort)DAT_20001a1e) * 2;
  iVar2 = FUN_0800845c();
  if (200 < uVar4) {
    uVar4 = 200;
  }
  FUN_08009488(&DAT_20000254,0,0x50,500 - uVar4,(uint)(iVar2 * 0xfa) / 18000 & 0xff);
  uVar3 = 0;
  do {
    uVar1 = (&DAT_20000254)[uVar3];
    (&DAT_20000344)[uVar3] = uVar1;
    (&DAT_20000434)[uVar3] = uVar1;
    (&DAT_20000524)[uVar3] = uVar1;
    uVar3 = uVar3 + 1 & 0xffff;
  } while (uVar3 < 0xe4);
  return;
}



/* ==== 08006f90 FUN_08006f90 ==== */

void FUN_08006f90(void)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  char local_1c [4];
  undefined1 auStack_18 [8];
  
  uVar1 = ((ushort)DAT_20001a1f + (ushort)DAT_20001a1e) * 2;
  if (200 < uVar1) {
    uVar1 = 200;
  }
  iVar2 = FUN_0800845c();
  iVar3 = FUN_08009810(local_1c,0xffffffff);
  if (iVar3 != 0) {
    FUN_08009488(&DAT_20000254,0,0x50,500 - uVar1,(uint)(iVar2 * 0xfa) / 18000 & 0xff);
    FUN_08008710(auStack_18,500 - uVar1);
    uVar4 = 0;
    do {
      (&DAT_20000344)[uVar4] = (&DAT_20000254)[uVar4];
      (&DAT_20000434)[uVar4] = (&DAT_20000254)[uVar4];
      uVar4 = uVar4 + 1 & 0xffff;
    } while (uVar4 < 0xe4);
    FUN_08009714(&DAT_20000254,0,0x40,auStack_18,0xffffffff,(int)local_1c[0],6);
  }
  return;
}



/* ==== 08007024 thunk_FUN_08009434 ==== */

void thunk_FUN_08009434(void)

{
  if (DAT_20000134 < 0x14) {
    DAT_20000134 = DAT_20000134 + 1;
    DAT_20000158 = (uint)(DAT_2000010e >> 4) * 100;
  }
  else {
    DAT_20000158 = (DAT_20000158 * 99 + (uint)(DAT_2000010e >> 4) * 100) / 100;
  }
  return;
}



/* ==== 08007028 FUN_08007028 ==== */

void FUN_08007028(int param_1)

{
  ushort uVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  
  uVar6 = (uint)DAT_20001a1e + (uint)DAT_20001a1f >> 1;
  uVar2 = 0;
  do {
    (&DAT_20001a4c)[uVar2] = 0;
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0xc);
  if (DAT_20001a21 == '\0') {
    FUN_08007690(DAT_20001a31,1);
    uVar5 = 0xc;
    uVar3 = 0x15;
LAB_08007078:
    FUN_0800879c(uVar3,uVar5,2,0);
  }
  else {
    FUN_08007690(uVar6,1);
    if (param_1 == 0) {
      FUN_0800879c(0x13,8,2,0);
      goto LAB_080070ca;
    }
    if (0x28 < DAT_20001a14 % 0x50) {
      uVar5 = 0xb;
      uVar3 = 0x14;
      goto LAB_08007078;
    }
  }
  if (param_1 == 1) {
    iVar4 = (int)(short)((short)(DAT_20001a14 - (0xf0 - uVar6) * (DAT_20001a14 / (0xf0 - uVar6)) >> 1) + -10);
    if (iVar4 < 0) {
      iVar4 = 0;
    }
    uVar6 = iVar4 + uVar6 & 0xffff;
  }
LAB_080070ca:
  DAT_20001a64 = 0x1ffc;
  DAT_20001a6a = 0x1ffc;
  uVar1 = 0x1ff8;
  if (uVar6 < 100) {
    uVar1 = ~(ushort)(0x1ff8 << (uVar6 / 10) % 10) & 0x1ff8;
  }
  DAT_20001a68 = uVar1 | 0x2004;
  if (((int)((uint)DAT_20001a2f << 0x18) < 0) && (100 < DAT_20001a14 % 200)) {
    DAT_20001a64 = 0;
    DAT_20001a68 = 0;
    DAT_20001a6a = 0;
  }
  DAT_20001a66 = DAT_20001a68;
  return;
}



/* ==== 08007204 FUN_08007204 ==== */

char FUN_08007204(uint param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  cVar1 = DAT_20000085;
  if (param_1 % 6 != 0) {
    return DAT_20000085;
  }
  if (DAT_20000085 == '\0') {
    uVar2 = 0;
    do {
      (&DAT_20001a4c)[uVar2] = 0;
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < 0x10);
    DAT_2000008c = 0x12;
  }
  else {
    if (DAT_20000085 == '\x01') {
      uVar4 = 0;
      DAT_2000008c = DAT_2000008c + -1;
      uVar2 = (uint)DAT_2000008c;
      if ((int)uVar2 < 0) {
        do {
          (&DAT_20001a4c)[uVar4] = (ushort)(&DAT_0800a772)[uVar4] >> (-uVar2 & 0xff);
          uVar4 = uVar4 + 1 & 0xff;
        } while (uVar4 < 0x10);
      }
      else {
        do {
          (&DAT_20001a4c)[uVar4] = (&DAT_0800a772)[uVar4] << (uVar2 & 0xff);
          uVar4 = uVar4 + 1 & 0xff;
        } while (uVar4 < 0x10);
      }
      if (-1 < (int)uVar2) {
        return DAT_20000085;
      }
    }
    else {
      if (DAT_20000085 == '\x02') {
        if (DAT_20000094 + 1 < 4) {
          DAT_20000094 = DAT_20000094 + 1;
          return '\x02';
        }
        DAT_20000085 = 3;
        DAT_2000008a = 0xffee;
        DAT_20000094 = 0;
        return '\x03';
      }
      if (DAT_20000085 != '\x03') {
        if (DAT_20000085 != '\x04') {
          return DAT_20000085;
        }
        if (DAT_20000094 + 1 < 4) {
          DAT_20000094 = DAT_20000094 + 1;
          return '\x04';
        }
        DAT_20000085 = 5;
        DAT_20000094 = 0;
        return '\x05';
      }
      DAT_2000008a = DAT_2000008a + 1;
      uVar4 = (uint)DAT_2000008a;
      DAT_2000008c = DAT_2000008c + 1;
      uVar2 = (uint)DAT_2000008c;
      if ((int)uVar4 < 0) {
        uVar3 = 0;
        if ((int)uVar2 < 0) {
          do {
            (&DAT_20001a4c)[uVar3] = (ushort)(&DAT_0800a73e)[uVar3] >> (-uVar4 & 0xff) | (ushort)(&DAT_0800a772)[uVar3] >> (-uVar2 & 0xff);
            uVar3 = uVar3 + 1 & 0xff;
          } while (uVar3 < 0x10);
        }
        else {
          do {
            (&DAT_20001a4c)[uVar3] = (ushort)(&DAT_0800a73e)[uVar3] >> (-uVar4 & 0xff) | (&DAT_0800a772)[uVar3] << (uVar2 & 0xff);
            uVar3 = uVar3 + 1 & 0xff;
          } while (uVar3 < 0x10);
        }
      }
      else {
        uVar3 = 0;
        if ((int)uVar2 < 0) {
          do {
            (&DAT_20001a4c)[uVar3] = (&DAT_0800a73e)[uVar3] << (uVar4 & 0xff) | (ushort)(&DAT_0800a772)[uVar3] >> (-uVar2 & 0xff);
            uVar3 = uVar3 + 1 & 0xff;
          } while (uVar3 < 0x10);
        }
        else {
          do {
            (&DAT_20001a4c)[uVar3] = (&DAT_0800a73e)[uVar3] << (uVar4 & 0xff) | (&DAT_0800a772)[uVar3] << (uVar2 & 0xff);
            uVar3 = uVar3 + 1 & 0xff;
          } while (uVar3 < 0x10);
        }
      }
      if ((int)uVar4 < 0) {
        return DAT_20000085;
      }
    }
    DAT_20000094 = 0;
  }
  DAT_20000085 = cVar1 + '\x01';
  return cVar1 + '\x01';
}



/* ==== 08007394 FUN_08007394 ==== */

void FUN_08007394(void)

{
  ushort uVar1;
  uint uVar2;
  ushort uVar3;
  
  uVar2 = 0;
  do {
    (&DAT_20001a4c)[uVar2] = 0;
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0xc);
  DAT_20001a64 = 0xfe7f;
  DAT_20001a6a = 0xfe7f;
  if (DAT_20001a1e < 0x5a) {
    if (DAT_20001a1e < 0x46) {
      if (DAT_20001a1e < 0x32) {
        if (DAT_20001a1e < 0x1e) {
          if (DAT_20001a1e < 10) {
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
  if (DAT_20001a1f < 0x5a) {
    if (DAT_20001a1f < 0x46) {
      if (DAT_20001a1f < 0x32) {
        if (DAT_20001a1f < 0x1e) {
          if (DAT_20001a1f < 10) {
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
  DAT_20001a66 = uVar1 | uVar3 | 0x8181;
  DAT_20001a68 = DAT_20001a66;
  if (DAT_20001a14 % 500 < 0x28) {
    FUN_0800879c(0xc,4,4,1);
    FUN_0800879c(0xd,8,4,1);
  }
  else {
    FUN_08007718(DAT_20001a2c,4);
  }
  if (((int)((uint)DAT_20001a2f << 0x18) < 0) && (100 < DAT_20001a14 % 200)) {
    DAT_20001a64 = 0;
    DAT_20001a66 = 0;
    DAT_20001a68 = 0;
    DAT_20001a6a = 0;
  }
  return;
}



/* ==== 08007484 FUN_08007484 ==== */

void FUN_08007484(void)

{
  uint uVar1;
  
  uVar1 = 0;
  if (-1 < (int)((uint)DAT_20001a2f << 0x1a)) {
    do {
      (&DAT_20001a4c)[uVar1] = 0;
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 0x10);
    return;
  }
  do {
    (&DAT_20001a4c)[uVar1] = 0;
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 3);
  uVar1 = 3;
  do {
    (&DAT_20001a4c)[uVar1] = *(undefined2 *)(&UNK_0800a758 + uVar1 * 2);
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0xd);
  uVar1 = 0xd;
  do {
    (&DAT_20001a4c)[uVar1] = 0;
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0x10);
  return;
}



/* ==== 080074e8 FUN_080074e8 ==== */

void FUN_080074e8(void)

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
    iVar5 = (&DAT_20002308)[uVar4 * 5];
    iVar2 = (&DAT_2000230c)[uVar4 * 5];
    uVar1 = (ushort)(1 << uVar4);
    uVar3 = 0;
    do {
      if ((((uint)(iVar5 * 0xf) / 1000 & 0xff) < uVar3) && (((uint)(iVar2 * 0xf) / 1000 & 0xff) != uVar3)) {
        iVar6 = 0xf - uVar3;
        uVar7 = (&DAT_20001a4c)[iVar6] & ~uVar1;
      }
      else {
        iVar6 = 0xf - uVar3;
        uVar7 = (&DAT_20001a4c)[iVar6] | uVar1;
      }
      uVar3 = uVar3 + 1 & 0xff;
      (&DAT_20001a4c)[iVar6] = uVar7;
    } while (uVar3 < 0x10);
    uVar4 = uVar4 + 1 & 0xff;
  } while (uVar4 < 0x10);
  return;
}



/* ==== 0800756c FUN_0800756c ==== */

void FUN_0800756c(void)

{
  uint uVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  ushort uVar5;
  
  uVar1 = DAT_2000231c * 0xf;
  uVar2 = (ushort)(1 << ((byte)DAT_20001a14 & 0xf));
  uVar3 = 0;
  do {
    iVar4 = 0xf - uVar3;
    if (uVar3 == (uVar1 / 1000 & 0xff)) {
      uVar5 = (&DAT_20001a4c)[iVar4] | uVar2;
    }
    else {
      uVar5 = (&DAT_20001a4c)[iVar4] & ~uVar2;
    }
    uVar3 = uVar3 + 1 & 0xff;
    (&DAT_20001a4c)[iVar4] = uVar5;
  } while (uVar3 < 0x10);
  return;
}



/* ==== 080075cc FUN_080075cc ==== */

void FUN_080075cc(void)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = DAT_2000231c * 7;
  uVar3 = 0;
  do {
    if ((uVar2 / 1000 & 0xff) < uVar3) {
      (&DAT_20001a5c)[uVar3] = 0;
      (&DAT_20001a4c)[7 - uVar3] = 0;
    }
    else {
      uVar1 = (ushort)(0x100 << uVar3) | (ushort)(0x80 >> uVar3);
      (&DAT_20001a5c)[uVar3] = uVar1;
      (&DAT_20001a4c)[7 - uVar3] = uVar1;
    }
    if (4 < uVar3) {
      (&DAT_20001a4c)[8 - uVar3] = (&DAT_20001a4c)[8 - uVar3] | 0x180;
      (&DAT_20001a5a)[uVar3] = (&DAT_20001a5a)[uVar3] | 0x180;
    }
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 8);
  DAT_20001a4c = DAT_20001a4c | 0x80;
  DAT_20001a54 = DAT_20001a54 | 0x80;
  DAT_20001a5a = DAT_20001a5a | 0xf80e;
  DAT_20001a5c = DAT_20001a5c | 0x701f;
  DAT_20001a62 = DAT_20001a62 | 0x100;
  DAT_20001a6a = DAT_20001a6a | 0x100;
  return;
}



/* ==== 08007690 FUN_08007690 ==== */

void FUN_08007690(uint param_1,byte param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  
  if (param_1 < 100) {
    FUN_08007718();
    return;
  }
  uVar1 = 0;
  do {
    uVar2 = param_3 + uVar1;
    if (uVar2 < 0x10) {
      (&DAT_20001a4c)[uVar2] = (&DAT_20001a4c)[uVar2] & ~(ushort)(3 << (uint)param_2) | (ushort)((byte)(&DAT_0800a66e)[uVar1] >> 2) << (uint)param_2;
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 8);
  FUN_0800879c((param_1 / 10) % 10,param_2 + 2,param_3,1);
  FUN_0800879c(param_1 % 10,param_2 + 6,param_3,1);
  return;
}



/* ==== 08007718 FUN_08007718 ==== */

void FUN_08007718(uint param_1,int param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = (param_1 / 10) % 10;
  if (uVar1 == 0) {
    uVar1 = 0xb;
  }
  FUN_0800879c(uVar1,param_2,param_3,1);
  FUN_0800879c(param_1 % 10,param_2 + 4U & 0xff,param_3,1);
  return;
}



/* ==== 08007754 FUN_08007754 ==== */

void FUN_08007754(int param_1,int param_2,undefined4 param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  bool bVar4;
  
  if (param_1 < 0) {
    FUN_0800879c(10,param_2,param_3,1);
    param_1 = -param_1;
    iVar3 = 4;
    uVar1 = (param_1 / 100) % 10 & 0xff;
    if (uVar1 != 0) {
      FUN_0800879c(uVar1,param_2 + 4U & 0xff,param_3,1);
      iVar3 = 8;
    }
    uVar2 = (param_1 / 10) % 10 & 0xff;
    if ((uVar2 != 0) || (uVar1 != 0)) goto LAB_0800781a;
  }
  else {
    uVar1 = (param_1 / 1000) % 10 & 0xff;
    bVar4 = uVar1 == 0;
    if (bVar4) {
      iVar3 = 2;
    }
    else {
      FUN_0800879c(uVar1,param_2,param_3,1);
      iVar3 = 4;
    }
    uVar1 = (param_1 / 100) % 10 & 0xff;
    if (uVar1 == 0 && bVar4) {
      iVar3 = 4;
    }
    else {
      FUN_0800879c(uVar1,param_2 + iVar3 & 0xff,param_3,1);
      iVar3 = iVar3 + 4;
    }
    uVar2 = (param_1 / 10) % 10 & 0xff;
    if (uVar2 == 0 && ((uVar1 == 0 && bVar4) && bVar4)) {
      iVar3 = 8;
      goto LAB_08007828;
    }
LAB_0800781a:
    FUN_0800879c(uVar2,param_2 + iVar3 & 0xff,param_3,1);
  }
  iVar3 = iVar3 + 4;
LAB_08007828:
  FUN_0800879c(param_1 % 10 & 0xff,param_2 + iVar3 & 0xff,param_3,1);
  return;
}



/* ==== 08007844 FUN_08007844 ==== */

void FUN_08007844(void)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  ushort uVar4;
  uint uVar5;
  uint uVar6;
  bool bVar7;
  
  uVar2 = DAT_20000098;
  iVar1 = (int)DAT_20001a1a;
  uVar5 = (uint)DAT_20001a33 % 3;
  bVar7 = -1 < (int)((uint)DAT_20001a30 << 0x1b);
  if (!bVar7) {
    iVar1 = (iVar1 * 0x3e) / 100;
  }
  if (uVar5 == 0) {
    uVar5 = 0;
    do {
      uVar6 = uVar2 / 10 + uVar5;
      if (bVar7) {
        if ((uVar6 & 0xf) < 7) goto LAB_0800790c;
LAB_08007906:
        (&DAT_20001a4c)[uVar5] = 0x8001;
      }
      else {
        if ((uVar6 & 3) == 0) goto LAB_08007906;
LAB_0800790c:
        (&DAT_20001a4c)[uVar5] = 0;
      }
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 0xc);
    uVar5 = 0;
    do {
      uVar6 = uVar5 + 1 & 0xff;
      (&DAT_20001a64)[uVar5] = *(undefined2 *)(&DAT_0800a71e + (uVar5 + (uVar2 >> 4) & 0xf) * 2);
      uVar5 = uVar6;
    } while (uVar6 < 4);
    FUN_08007754(iVar1,0,1);
    DAT_20000098 = DAT_20000098 + 1;
  }
  else {
    uVar2 = 0;
    do {
      (&DAT_20001a4c)[uVar2] = 0;
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < 0x10);
    if (uVar5 != 0) {
      if (uVar5 == 1) {
        FUN_08007690(DAT_20001a31,1);
        uVar3 = 0x15;
      }
      else {
        FUN_08007690(DAT_20001a32,1);
        uVar3 = 0x12;
      }
      FUN_0800879c(uVar3,0xc,2,0);
    }
    uVar2 = (uint)DAT_20001a1e + (uint)DAT_20001a1f >> 1;
    DAT_20001a64 = 0x1ffc;
    DAT_20001a6a = 0x1ffc;
    uVar4 = 0x1ff8;
    if (uVar2 < 100) {
      uVar4 = ~(ushort)(0x1ff8 << (uVar2 / 10) % 10) & 0x1ff8;
    }
    DAT_20001a66 = uVar4 | 0x2004;
    DAT_20001a68 = DAT_20001a66;
  }
  return;
}



/* ==== 0800796c FUN_0800796c ==== */

char FUN_0800796c(uint param_1)

{
  uint uVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  
  if (param_1 % 6 != 0) {
    return DAT_20000084;
  }
  cVar2 = DAT_20000084 + '\x01';
  uVar1 = 0;
  if (DAT_20000084 == '\0') {
    do {
      (&DAT_20001a4c)[uVar1] = 0;
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 0x10);
    DAT_20000084 = cVar2;
    DAT_20000086 = 0xffee;
    return '\x01';
  }
  if (DAT_20000084 == '\x01') {
    uVar4 = 0;
    DAT_20000086 = DAT_20000086 + 1;
    uVar1 = (uint)DAT_20000086;
    if ((int)uVar1 < 0) {
      do {
        (&DAT_20001a4c)[uVar4] = (ushort)(&DAT_0800a73e)[uVar4] >> (-uVar1 & 0xff);
        uVar4 = uVar4 + 1 & 0xff;
      } while (uVar4 < 0x10);
    }
    else {
      do {
        (&DAT_20001a4c)[uVar4] = (&DAT_0800a73e)[uVar4] << (uVar1 & 0xff);
        uVar4 = uVar4 + 1 & 0xff;
      } while (uVar4 < 0x10);
    }
    if ((int)uVar1 < 1) {
      return DAT_20000084;
    }
  }
  else if (DAT_20000084 == '\x02') {
    if (DAT_20000090 + 1 < 4) {
      DAT_20000090 = DAT_20000090 + 1;
      return '\x02';
    }
    DAT_20000088 = 0x12;
    cVar2 = '\x03';
  }
  else if (DAT_20000084 == '\x03') {
    DAT_20000086 = DAT_20000086 + -1;
    uVar4 = (uint)DAT_20000086;
    DAT_20000088 = DAT_20000088 + -1;
    uVar1 = (uint)DAT_20000088;
    if ((int)uVar4 < 0) {
      uVar3 = 0;
      if ((int)uVar1 < 0) {
        do {
          (&DAT_20001a4c)[uVar3] = (ushort)(&DAT_0800a73e)[uVar3] >> (-uVar4 & 0xff) | (ushort)(&DAT_0800a772)[uVar3] >> (-uVar1 & 0xff);
          uVar3 = uVar3 + 1 & 0xff;
        } while (uVar3 < 0x10);
      }
      else {
        do {
          (&DAT_20001a4c)[uVar3] = (ushort)(&DAT_0800a73e)[uVar3] >> (-uVar4 & 0xff) | (&DAT_0800a772)[uVar3] << (uVar1 & 0xff);
          uVar3 = uVar3 + 1 & 0xff;
        } while (uVar3 < 0x10);
      }
    }
    else {
      uVar3 = 0;
      if ((int)uVar1 < 0) {
        do {
          (&DAT_20001a4c)[uVar3] = (&DAT_0800a73e)[uVar3] << (uVar4 & 0xff) | (ushort)(&DAT_0800a772)[uVar3] >> (-uVar1 & 0xff);
          uVar3 = uVar3 + 1 & 0xff;
        } while (uVar3 < 0x10);
      }
      else {
        do {
          (&DAT_20001a4c)[uVar3] = (&DAT_0800a73e)[uVar3] << (uVar4 & 0xff) | (&DAT_0800a772)[uVar3] << (uVar1 & 0xff);
          uVar3 = uVar3 + 1 & 0xff;
        } while (uVar3 < 0x10);
      }
    }
    if (0 < (int)uVar1) {
      return DAT_20000084;
    }
  }
  else {
    if (DAT_20000084 != '\x04') {
      return DAT_20000084;
    }
    if (DAT_20000090 + 1 < 4) {
      DAT_20000090 = DAT_20000090 + 1;
      return '\x04';
    }
    cVar2 = '\x05';
  }
  DAT_20000084 = cVar2;
  DAT_20000090 = 0;
  return DAT_20000084;
}



/* ==== 08007af8 FUN_08007af8 ==== */

void FUN_08007af8(void)

{
  undefined2 uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0;
  do {
    uVar1 = (&DAT_20001a4c)[uVar2];
    (&DAT_20001a6c)[uVar2] = (char)uVar1;
    (&DAT_20001a74)[uVar2] = (char)((ushort)uVar1 >> 8);
    uVar1 = (&DAT_20001a5c)[uVar2];
    (&DAT_20001a7c)[uVar2] = (char)uVar1;
    uVar3 = uVar2 + 1 & 0xff;
    (&DAT_20001a84)[uVar2] = (char)((ushort)uVar1 >> 8);
    uVar2 = uVar3;
  } while (uVar3 < 8);
  return;
}



/* ==== 08007b2c FUN_08007b2c ==== */

undefined8 FUN_08007b2c(void)

{
  int iVar1;
  byte bVar2;
  uint uVar3;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  FUN_08007af8();
  FUN_08006a74(&DAT_20001a6c);
  FUN_08006ad4(&DAT_20001a74);
  FUN_08006b34(&DAT_20001a7c);
  uVar3 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  do {
    bVar2 = (&DAT_20001a84)[uVar3];
    *(byte *)((int)&local_20 + uVar3 * 2) = bVar2;
    iVar1 = uVar3 * 2;
    uVar3 = uVar3 + 1 & 0xff;
    *(byte *)((int)&local_20 + iVar1 + 1) = bVar2 >> 4;
  } while (uVar3 < 8);
  FUN_08006a0c();
  FUN_08006910(0x40);
  FUN_08006a40();
  FUN_08006a0c();
  FUN_08006910(0xc0);
  uVar3 = 0;
  do {
    FUN_08006910(*(undefined1 *)((int)&local_20 + uVar3));
    uVar3 = uVar3 + 1 & 0xff;
  } while (uVar3 < 0x10);
  FUN_08006a40();
  FUN_08006a0c();
  FUN_08006910(0x8f);
  FUN_08006a40();
  return CONCAT44(local_1c,local_20);
}



/* ==== 08007b58 FUN_08007b58 ==== */

void FUN_08007b58(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  FUN_080094d8(&DAT_20000254,0,0x50,(short)DAT_20000154 * 3,0xfa);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_20000254)[uVar2];
    (&DAT_20000344)[uVar2] = uVar1;
    (&DAT_20000434)[uVar2] = uVar1;
    (&DAT_20000524)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 08007ba4 FUN_08007ba4 ==== */

void FUN_08007ba4(void)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = FUN_0800845c();
  FUN_08009488(&DAT_20000254,0,0x50,(short)DAT_20000154 * 3,(uint)(iVar2 * 0xfa) / 18000 & 0xff);
  uVar3 = 0;
  do {
    uVar1 = (&DAT_20000254)[uVar3];
    (&DAT_20000344)[uVar3] = uVar1;
    (&DAT_20000434)[uVar3] = uVar1;
    (&DAT_20000524)[uVar3] = uVar1;
    uVar3 = uVar3 + 1 & 0xffff;
  } while (uVar3 < 0xe4);
  return;
}



/* ==== 08007c00 FUN_08007c00 ==== */

uint FUN_08007c00(int param_1)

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



/* ==== 08007c60 FUN_08007c60 ==== */

void FUN_08007c60(void)

{
  FUN_08005454();
  FUN_080053b0(0x35);
  FUN_0800540c(&DAT_08004300,0);
  FUN_080053fc();
  return;
}



/* ==== 08007cf8 FUN_08007cf8 ==== */

void FUN_08007cf8(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  ushort uVar3;
  uint uVar4;
  ushort uVar5;
  uint uVar6;
  
  if (DAT_20000118 == '\0') goto LAB_08007e3a;
  uVar3 = 0;
  uVar6 = 0;
  uVar5 = 0;
  FUN_08004320(&DAT_200024c0,(~(uint)DAT_20000119 & 1) * 0x100 + 0x200025c0,0x40,param_4,param_1,param_2);
  FUN_080088b8(0x40);
  uVar1 = DAT_20000124;
  if (0xf < param_2) {
    param_2 = 0xf;
  }
  uVar2 = 0;
  do {
    uVar4 = (&DAT_20002310)[uVar2 * 5];
    if (uVar4 / 10 <= (uint)(&DAT_2000230c)[uVar2 * 5]) {
      (&DAT_2000230c)[uVar2 * 5] = (&DAT_2000230c)[uVar2 * 5] - uVar4 / 10;
    }
    if (uVar4 < 0x3c) {
      (&DAT_20002310)[uVar2 * 5] = uVar4 + 1;
    }
    uVar4 = (uint)((&DAT_20002440)[uVar2 + param_2] * 1000) / uVar1;
    (&DAT_20002300)[uVar2 * 5] = uVar4;
    uVar4 = (&DAT_20002304)[uVar2 * 5] + uVar4 * 10 >> 1;
    (&DAT_20002304)[uVar2 * 5] = uVar4;
    uVar4 = uVar4 / 10;
    (&DAT_20002308)[uVar2 * 5] = uVar4;
    if (1000 < uVar4) {
      (&DAT_20002308)[uVar2 * 5] = 1000;
    }
    if ((uint)(&DAT_2000230c)[uVar2 * 5] <= (uint)(&DAT_20002308)[uVar2 * 5]) {
      (&DAT_2000230c)[uVar2 * 5] = (&DAT_20002308)[uVar2 * 5];
      (&DAT_20002310)[uVar2 * 5] = 0;
    }
    if (10 < (int)(&DAT_20002444)[uVar2]) {
      uVar6 = uVar6 + 1 & 0xffff;
    }
    if ((uint)(&DAT_2000230c)[uVar2 * 5] < 400) {
      uVar3 = uVar3 + 1;
    }
    if (900 < (uint)(&DAT_2000230c)[uVar2 * 5]) {
      uVar5 = uVar5 + 1;
    }
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 0x10);
  DAT_20000128 = (DAT_20000128 * 99 + uVar6 * 100) / 100;
  if (uVar3 < 0xd) {
    if ((4 < uVar5) && (uVar1 < 0x4b0)) {
      uVar6 = uVar1 / 0x14;
      goto LAB_08007e32;
    }
  }
  else if (0x28 < uVar1) {
    uVar6 = -(uVar1 / 0x14);
LAB_08007e32:
    DAT_20000124 = uVar1 + uVar6;
  }
  DAT_20000118 = '\0';
LAB_08007e3a:
  FUN_08004678(param_1,&DAT_20002300 + param_2 * 5,0x14);
  return;
}



/* ==== 08007ea8 FUN_08007ea8 ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort FUN_08007ea8(void)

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
    (&DAT_20001a40)[uVar5] = 0;
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 0xc);
  if (iVar1 != 0) {
    DAT_20001a40 = (undefined1)iVar1;
    DAT_20001a41 = (undefined1)((uint)iVar1 >> 8);
    DAT_20001a42 = (undefined1)((uint)iVar1 >> 0x10);
    DAT_20001a43 = (undefined1)((uint)iVar1 >> 0x18);
    DAT_20001a44 = (undefined1)uVar2;
    DAT_20001a45 = (undefined1)((uint)uVar2 >> 8);
    DAT_20001a46 = (undefined1)((uint)uVar2 >> 0x10);
    DAT_20001a47 = (undefined1)((uint)uVar2 >> 0x18);
    DAT_20001a48 = (undefined1)uVar3;
    DAT_20001a49 = (undefined1)((uint)uVar3 >> 8);
    DAT_20001a4a = (undefined1)((uint)uVar3 >> 0x10);
    DAT_20001a4b = (undefined1)((uint)uVar3 >> 0x18);
  }
  uVar5 = 0;
  do {
    uVar4 = uVar4 + (byte)(&DAT_20001a40)[uVar5] ^ 0x3692;
    uVar5 = uVar5 + 1 & 0xff;
  } while (uVar5 < 0xc);
  return uVar4;
}



/* ==== 08007f2c FUN_08007f2c ==== */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_08007f2c(void)

{
  if (_DAT_0803d000 == -1) {
    return;
  }
  FUN_08005454();
  FUN_080053bc(&DAT_0803d000);
  FUN_080053fc();
  return;
}



/* ==== 08007f50 FUN_08007f50 ==== */

void FUN_08007f50(void)

{
  FUN_08005454();
  FUN_080053bc(&DAT_0803d000);
  FUN_0800540c(&DAT_0803d000,0x55aaaa55);
  FUN_080053fc();
  DAT_2000006b = 1;
  return;
}



/* ==== 08007f80 FUN_08007f80 ==== */

void FUN_08007f80(void)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = FUN_0800845c();
  FUN_08009488(&DAT_20000254,0,0x50,(undefined2)DAT_20000154,(uint)(iVar2 * 0xfa) / 18000 & 0xff);
  uVar3 = 0;
  do {
    uVar1 = (&DAT_20000254)[uVar3];
    (&DAT_20000344)[uVar3] = uVar1;
    (&DAT_20000434)[uVar3] = uVar1;
    (&DAT_20000524)[uVar3] = uVar1;
    uVar3 = uVar3 + 1 & 0xffff;
  } while (uVar3 < 0xe4);
  return;
}



/* ==== 08007fd8 FUN_08007fd8 ==== */

void FUN_08007fd8(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  FUN_080094d8(&DAT_20000254,0,0x50,(short)DAT_20000154 * 3,0xfa);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_20000254)[uVar2];
    (&DAT_20000344)[uVar2] = uVar1;
    (&DAT_20000434)[uVar2] = uVar1;
    (&DAT_20000524)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 08008024 FUN_08008024 ==== */

void FUN_08008024(void)

{
  int iVar1;
  uint uVar2;
  char local_14 [4];
  undefined1 auStack_10 [4];
  
  iVar1 = FUN_08009810(local_14,0xffffffff);
  if (iVar1 != 0) {
    FUN_080094d8(&DAT_20000254,0,0x50,(short)DAT_20000154 * 3,0xfa);
    FUN_08008710(auStack_10,(short)DAT_20000154);
    uVar2 = 0;
    do {
      (&DAT_20000344)[uVar2] = (&DAT_20000254)[uVar2];
      (&DAT_20000434)[uVar2] = (&DAT_20000254)[uVar2];
      uVar2 = uVar2 + 1 & 0xffff;
    } while (uVar2 < 0xe4);
    FUN_08009714(&DAT_20000524,0,0x40,auStack_10,0xffffffff,(int)local_14[0],6);
  }
  return;
}



/* ==== 080081ec FUN_080081ec ==== */

void FUN_080081ec(undefined4 param_1)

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
  
  FUN_08008210();
  FUN_080082a4(param_1);
  FUN_08008338(param_1);
  FUN_080083cc(param_1);
  FUN_08006294(8,1);
  FUN_0800627c(0x4000);
  local_24 = 0xf000;
  local_21 = 0x18;
  local_22 = 3;
  FUN_080054d0(&DAT_40010c00,&local_24);
  FUN_08006294(1);
  FUN_08006264(1);
  FUN_08005224(&DAT_40020044);
  local_68 = &DAT_4000380c;
  local_64 = &DAT_20001aa1;
  local_60 = 0;
  local_5c = 0x15;
  local_58 = 0;
  local_54 = 0x80;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  FUN_08005358(&DAT_40020044,&local_68);
  local_28 = 0xe;
  local_27 = 3;
  local_26 = 3;
  local_25 = 1;
  FUN_08005614(&local_28);
  FUN_08005348(&DAT_40020044,2,1);
  FUN_08005210(&DAT_40020044,1);
  FUN_08006264(1);
  FUN_08005224(&DAT_40020058);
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
  FUN_08005358(&DAT_40020058,&local_68);
  FUN_08005210(&DAT_40020058,1);
  local_38 = 0;
  local_3c = 0;
  local_34 = 1;
  local_30 = 0;
  local_3a = 0;
  local_32 = 0;
  local_2e = 0;
  local_36 = 2;
  local_2c = 7;
  FUN_080063ba(&DAT_40003800,&local_3c);
  FUN_080063aa(&DAT_40003800,1);
  FUN_080063aa(&DAT_40003800,2,1);
  FUN_08006398(&DAT_40003800,1);
  return;
}



/* ==== 08008210 FUN_08008210 ==== */

void FUN_08008210(void)

{
  char cVar1;
  char cVar2;
  undefined4 in_r3;
  byte bVar3;
  undefined4 local_10;
  
  local_10 = in_r3;
  FUN_08006294(0xc,1);
  local_10 = 0x10030018;
  FUN_080054d0(&DAT_40010c00,&local_10);
  local_10 = 0x10038000;
  FUN_080054d0(&DAT_40010800,&local_10);
  cVar2 = '\n';
  do {
    cVar1 = 'n';
    do {
      cVar1 = cVar1 + -1;
    } while (cVar1 != '\0');
    cVar2 = cVar2 + -1;
  } while (cVar2 != '\0');
  FUN_08006a30();
  FUN_080069d0(0x40);
  FUN_08006a64();
  FUN_08006a30();
  FUN_080069d0(0xc0);
  bVar3 = 0;
  do {
    FUN_080069d0(0);
    bVar3 = bVar3 + 1;
  } while (bVar3 < 0x10);
  FUN_08006a64();
  FUN_08006a30();
  FUN_080069d0(0x8f);
  FUN_08006a64();
  return;
}



/* ==== 080082a4 FUN_080082a4 ==== */

void FUN_080082a4(void)

{
  char cVar1;
  char cVar2;
  undefined4 in_r3;
  byte bVar3;
  undefined4 local_18;
  
  local_18 = in_r3;
  FUN_08006264(8,1);
  local_18 = 0x100300c0;
  FUN_080054d0(&DAT_40010c00,&local_18);
  local_18 = 0x10030020;
  FUN_080054d0(&DAT_40010c00,&local_18);
  cVar2 = '\n';
  do {
    cVar1 = 'n';
    do {
      cVar1 = cVar1 + -1;
    } while (cVar1 != '\0');
    cVar2 = cVar2 + -1;
  } while (cVar2 != '\0');
  FUN_08006a24();
  FUN_08006994(0x40);
  FUN_08006a58();
  FUN_08006a24();
  FUN_08006994(0xc0);
  bVar3 = 0;
  do {
    FUN_08006994(0);
    bVar3 = bVar3 + 1;
  } while (bVar3 < 0x10);
  FUN_08006a58();
  FUN_08006a24();
  FUN_08006994(0x8f);
  FUN_08006a58();
  return;
}



/* ==== 08008338 FUN_08008338 ==== */

void FUN_08008338(void)

{
  char cVar1;
  char cVar2;
  undefined4 in_r3;
  byte bVar3;
  undefined4 local_18;
  
  local_18 = in_r3;
  FUN_08006264(8,1);
  local_18 = 0x10030c00;
  FUN_080054d0(&DAT_40010c00,&local_18);
  local_18 = 0x10030004;
  FUN_080054d0(&DAT_40010c00,&local_18);
  cVar2 = '\n';
  do {
    cVar1 = 'n';
    do {
      cVar1 = cVar1 + -1;
    } while (cVar1 != '\0');
    cVar2 = cVar2 + -1;
  } while (cVar2 != '\0');
  FUN_08006a18();
  FUN_0800694c(0x40);
  FUN_08006a4c();
  FUN_08006a18();
  FUN_0800694c(0xc0);
  bVar3 = 0;
  do {
    FUN_0800694c(0);
    bVar3 = bVar3 + 1;
  } while (bVar3 < 0x10);
  FUN_08006a4c();
  FUN_08006a18();
  FUN_0800694c(0x8f);
  FUN_08006a4c();
  return;
}



/* ==== 080083cc FUN_080083cc ==== */

void FUN_080083cc(void)

{
  char cVar1;
  char cVar2;
  undefined4 in_r3;
  byte bVar3;
  undefined4 local_18;
  
  local_18 = in_r3;
  FUN_08006264(4,1);
  local_18 = 0x10030060;
  FUN_080054d0(&DAT_40010800,&local_18);
  local_18 = 0x10030010;
  FUN_080054d0(&DAT_40010800,&local_18);
  cVar2 = '\n';
  do {
    cVar1 = 'n';
    do {
      cVar1 = cVar1 + -1;
    } while (cVar1 != '\0');
    cVar2 = cVar2 + -1;
  } while (cVar2 != '\0');
  FUN_08006a0c();
  FUN_08006910(0x40);
  FUN_08006a40();
  FUN_08006a0c();
  FUN_08006910(0xc0);
  bVar3 = 0;
  do {
    FUN_08006910(0);
    bVar3 = bVar3 + 1;
  } while (bVar3 < 0x10);
  FUN_08006a40();
  FUN_08006a0c();
  FUN_08006910(0x8f);
  FUN_08006a40();
  return;
}



/* ==== 0800845c FUN_0800845c ==== */

undefined2 FUN_0800845c(void)

{
  DAT_20000150 = DAT_20000150 + 1;
  if ((uint)DAT_2000014a * 3 <= (uint)DAT_20000150) {
    DAT_20000150 = 0;
  }
  return (&DAT_20000164)[DAT_20000150 / 3];
}



/* ==== 0800848c FUN_0800848c ==== */

undefined2 FUN_0800848c(uint param_1)

{
  return (&DAT_20000164)[param_1 - (uint)DAT_2000014a * (param_1 / DAT_2000014a)];
}



/* ==== 08008710 FUN_08008710 ==== */

void FUN_08008710(int param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = param_2 >> 8;
  *(undefined1 *)(param_1 + (uVar1 + 1) % 3) = 0;
  *(char *)(param_1 + (uVar1 + 2) % 3) = -1 - (char)param_2;
  *(char *)(param_1 + uVar1 % 3) = (char)param_2;
  return;
}



/* ==== 08008744 FUN_08008744 ==== */

undefined4 FUN_08008744(void)

{
  FUN_08005698(0x8000000);
  FUN_08005684(0x300);
  FUN_080056b0();
  FUN_08005ae4(&LAB_08004a70_1,0,&DAT_2000140c,2,2,&DAT_20001310,0x40,0,3);
  FUN_08005cc8(0);
  FUN_08005928();
  return 0;
}



/* ==== 0800879c FUN_0800879c ==== */

void FUN_0800879c(uint param_1,uint param_2,int param_3,int param_4)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  do {
    uVar2 = param_3 + uVar1;
    if (uVar2 < 0x10) {
      if (param_4 != 0) {
        (&DAT_20001a4c)[uVar2] = (&DAT_20001a4c)[uVar2] & ~(ushort)(0xf << (param_2 & 0xff));
      }
      (&DAT_20001a4c)[uVar2] = (ushort)(byte)(&DAT_0800a666)[uVar1 + (param_1 % 0x17) * 8] << (param_2 & 0xff) | (&DAT_20001a4c)[uVar2];
    }
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 8);
  return;
}



/* ==== 080087f8 FUN_080087f8 ==== */

void FUN_080087f8(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  uVar2 = (uint)(short)((short)DAT_2000015c + (short)(DAT_2000015c / 0xb4) * -0xb4 + -0x5a);
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  FUN_08009488(&DAT_20000254,0,0x50,0x208,(uVar2 & 0x7f) << 1);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_20000254)[uVar2];
    (&DAT_20000344)[uVar2] = uVar1;
    (&DAT_20000434)[uVar2] = uVar1;
    (&DAT_20000524)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 08008858 FUN_08008858 ==== */

void FUN_08008858(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  uVar2 = (uint)(short)((short)DAT_2000015c + (short)(DAT_2000015c / 0xb4) * -0xb4 + -0x5a);
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  FUN_08009488(&DAT_20000254,0,0x50,0x1cc,(uVar2 & 0x7f) << 1);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_20000254)[uVar2];
    (&DAT_20000344)[uVar2] = uVar1;
    (&DAT_20000434)[uVar2] = uVar1;
    (&DAT_20000524)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 080088b8 FUN_080088b8 ==== */

uint FUN_080088b8(int param_1)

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
    iVar3 = (&DAT_200024c0)[uVar4];
    uVar1 = FUN_0800a1d4((int)(short)iVar3);
    uVar1 = FUN_0800a4ea(uVar1,6);
    uVar1 = FUN_0800a4ea(uVar1,0xfffffff1);
    uVar2 = FUN_0800a1d4(iVar3 >> 0x10);
    uVar2 = FUN_0800a4ea(uVar2,6);
    uVar2 = FUN_0800a4ea(uVar2,0xfffffff1);
    uVar6 = FUN_08009dd0(param_1);
    uVar2 = FUN_0800a204(uVar2);
    uVar1 = FUN_0800a204(uVar1);
    FUN_0800a0cc(uVar1,uVar2);
    FUN_0800a074();
    uVar7 = FUN_08009340();
    FUN_08009b20((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)uVar6,(int)((ulonglong)uVar6 >> 0x20));
    uVar1 = FUN_08009abc();
    if (uVar4 == 0) {
      FUN_0800a4ea(uVar1,0x10);
      DAT_20000120 = FUN_0800a19c();
    }
    else {
      FUN_0800a4ea(uVar1,0x10);
      iVar3 = FUN_0800a19c();
      iVar5 = iVar5 + iVar3;
      (&DAT_20002440)[uVar4] = iVar3;
    }
  }
  DAT_20002440 = DAT_20002444;
  return (uint)(DAT_20002444 + iVar5) / (uint)(param_1 / 2);
}



/* ==== 0800897c FUN_0800897c ==== */

void FUN_0800897c(void)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    (&DAT_20000254)[uVar1] = 0;
    (&DAT_20000344)[uVar1] = 0;
    (&DAT_20000434)[uVar1] = 0;
    (&DAT_20000524)[uVar1] = 0;
    uVar1 = uVar1 + 1 & 0xffff;
  } while (uVar1 < 0xf0);
  return;
}



/* ==== 080089a8 FUN_080089a8 ==== */

void FUN_080089a8(void)

{
  uint uVar1;
  int iVar2;
  
  if (DAT_20000136 == -6) {
    DAT_2000062c = 0;
    DAT_20000136 = -7;
  }
  else {
    if (DAT_20000136 == '\0') {
      if (0x13f < DAT_2000062c) goto LAB_080089dc;
    }
    else {
      DAT_20000136 = DAT_20000136 + -1;
      if (0xef < DAT_2000062c) {
        DAT_20000136 = '\0';
        goto LAB_080089dc;
      }
    }
    DAT_2000062c = DAT_2000062c + 1;
  }
LAB_080089dc:
  uVar1 = DAT_2000062c;
  if (0x5a < DAT_2000062c) {
    uVar1 = 0x5a;
  }
  iVar2 = FUN_0800848c(uVar1 & 0xffff);
  if (DAT_2000062c < 0x140) {
    uVar1 = (uint)(iVar2 * 0xfa) / 18000 & 0xff;
    FUN_08009488(&DAT_20000254,0,0x50,0,uVar1);
    FUN_08009488(&DAT_20000344,0,0x50,0,uVar1);
    FUN_08009488(&DAT_20000434,0,0x50,0,uVar1);
  }
  else {
    FUN_08009488(&DAT_20000254,0,0x50,0,0);
    FUN_08009488(&DAT_20000344,0,0x50,0,0);
    FUN_08009488(&DAT_20000434,0,0x50,0,0);
    uVar1 = 0;
  }
  FUN_08009488(&DAT_20000524,0,0x50,0,uVar1);
  return;
}



/* ==== 08008a80 FUN_08008a80 ==== */

void FUN_08008a80(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  
  if (DAT_20000136 == -6) {
    DAT_20000630 = 0;
    DAT_20000136 = -7;
    FUN_08009848(&DAT_20000254,0x1cc,&DAT_20000136,param_4,param_3,param_4);
    FUN_08009848(&DAT_20000344,0x1cc);
    FUN_08009848(&DAT_20000434,0x1cc);
    FUN_08009848(&DAT_20000524,0x1cc);
    goto LAB_08008ad6;
  }
  if (DAT_20000136 == '\0') {
    if (DAT_20000630 == 0) {
      FUN_08009848(&DAT_20000254,0x1cc,&DAT_20000136,1,param_3,param_4);
      FUN_08009848(&DAT_20000344,0x1cc);
      FUN_08009848(&DAT_20000434,0x1cc);
      FUN_08009848(&DAT_20000524,0x1cc);
      DAT_20000630 = DAT_20000630 + 1;
      goto LAB_08008ad6;
    }
    if (0xb3 < DAT_20000630) goto LAB_08008ad6;
  }
  else {
    DAT_20000136 = DAT_20000136 + -1;
    if (0xef < DAT_20000630) {
      DAT_20000136 = '\0';
      goto LAB_08008ad6;
    }
  }
  DAT_20000630 = DAT_20000630 + 1;
LAB_08008ad6:
  FUN_08009084(&DAT_20000344,DAT_20000630 & 0xffff,100,0xb4,5,0x10);
  FUN_08009056(&DAT_20000524,DAT_20000630 & 0xffff,0x53,0xb4,3,0x20);
  FUN_08009084(&DAT_20000524,DAT_20000630 & 0xffff,0x53,0xb4,3,0x1f);
  FUN_08009084(&DAT_20000254,DAT_20000630 & 0xffff,0,0x53,3,0x17);
  uVar1 = 0;
  do {
    (&DAT_20000434)[uVar1] = (&DAT_20000254)[uVar1];
    uVar1 = uVar1 + 1 & 0xff;
  } while (uVar1 < 0xf0);
  return;
}



/* ==== 08008b80 FUN_08008b80 ==== */

void FUN_08008b80(void)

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
  
  FUN_08006294(5,1);
  FUN_080055f4(&local_20);
  local_20 = 0xe00;
  local_1e = 3;
  local_1d = 0x18;
  FUN_080054d0(&DAT_40010800,&local_20);
  FUN_08006264(1);
  FUN_08005224(&DAT_4002001c);
  local_78 = &DAT_40012c4c;
  local_74 = &DAT_200027c0;
  local_70 = 0x10;
  local_6c = 0x18db;
  uStack_68 = 0;
  local_64 = 0x80;
  uStack_60 = 0x100;
  local_5c = 0;
  uStack_58 = 0x20;
  local_54 = 0;
  local_50 = 0;
  FUN_08005358(&DAT_4002001c,&local_78);
  local_1c = 0xc;
  local_1b = 3;
  local_1a = 3;
  local_19 = 1;
  FUN_08005614(&local_1c);
  FUN_08005348(&DAT_4002001c,2,1);
  FUN_08005210(&DAT_4002001c,1);
  FUN_08006294(0x800);
  local_28 = 0x58;
  local_2c = 0;
  local_26 = 0;
  local_2a = 0;
  local_24 = 0;
  FUN_08006860(&DAT_40012c00,&local_2c);
  FUN_0800684a(&local_4c);
  local_4c = 0x60;
  local_44 = 2;
  local_4a = 1;
  local_46 = 0;
  FUN_0800662c(&DAT_40012c00,&local_4c);
  FUN_080066bc(&DAT_40012c00,&local_4c);
  FUN_0800674c(&DAT_40012c00,&local_4c);
  FUN_080067d8(&DAT_40012c00,&local_4c);
  FUN_080066b0(&DAT_40012c00,8);
  FUN_0800673e(&DAT_40012c00,8);
  FUN_080067cc(&DAT_40012c00,8);
  FUN_0800683c(&DAT_40012c00,8);
  local_3c = 0x800;
  local_3a = 0x400;
  local_34 = 0;
  local_38 = 0x100;
  local_32 = 0x2000;
  local_36 = 0;
  local_30 = 0;
  FUN_080065b2(&DAT_40012c00,&local_3c);
  FUN_080065d6(&DAT_40012c00,0x80);
  FUN_080065a0(&DAT_40012c00,1);
  FUN_08006614(&DAT_40012c00,0xe,0x200);
  FUN_08006604(&DAT_40012c00,0x200,1);
  FUN_080065ee(&DAT_40012c00,1);
  FUN_080065dc(&DAT_40012c00,1);
  return;
}



/* ==== 08008d1c FUN_08008d1c ==== */

void FUN_08008d1c(void)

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
  
  FUN_08006294(9,1);
  FUN_080055f4(&local_20);
  local_20 = 1;
  local_1e = 3;
  local_1d = 0x18;
  FUN_080054d0(&DAT_40010c00,&local_20);
  FUN_08006264(1);
  FUN_08005224(&DAT_4002006c);
  local_68 = &DAT_4000043c;
  local_64 = &DAT_20001ab6;
  uStack_60 = 0x10;
  local_5c = 0x849;
  uStack_58 = 0;
  local_54 = 0x80;
  local_50 = 0x100;
  uStack_4c = 0;
  local_48 = 0x20;
  uStack_44 = 0;
  local_40 = 0;
  FUN_08005358(&DAT_4002006c,&local_68);
  local_1c = 0x10;
  local_1b = 3;
  local_1a = 3;
  local_19 = 1;
  FUN_08005614(&local_1c);
  FUN_08005348(&DAT_4002006c,2,1);
  FUN_08005210(&DAT_4002006c,1);
  FUN_0800627c(2,1);
  local_28 = 0x58;
  local_2c = 0;
  local_26 = 0;
  local_2a = 0;
  local_24 = 0;
  FUN_08006860(&DAT_40000400,&local_2c);
  FUN_0800684a(&local_3c);
  local_3c = 0x60;
  local_34 = 2;
  local_3a = 1;
  local_36 = 0;
  FUN_0800662c(&DAT_40000400,&local_3c);
  FUN_0800674c(&DAT_40000400,&local_3c);
  FUN_080066b0(&DAT_40012c00,8);
  FUN_080067cc(&DAT_40000400,8);
  FUN_080065a0(&DAT_40000400,1);
  FUN_08006604(&DAT_40000400,0x200);
  FUN_080065ee(&DAT_40000400,1);
  FUN_080065dc(&DAT_40000400,1);
  return;
}



/* ==== 08008e54 FUN_08008e54 ==== */

void FUN_08008e54(void)

{
  int iVar1;
  uint uVar2;
  
  if (DAT_20000136 == -6) {
    DAT_20000624 = 0;
    DAT_20000136 = -7;
  }
  else {
    if (DAT_20000136 == '\0') {
      if (0xb3 < DAT_20000624) goto LAB_08008e84;
    }
    else {
      DAT_20000136 = DAT_20000136 + -1;
      if (0xef < DAT_20000624) {
        DAT_20000136 = '\0';
        goto LAB_08008e84;
      }
    }
    DAT_20000624 = DAT_20000624 + 1;
  }
LAB_08008e84:
  iVar1 = FUN_0800848c(DAT_20000624 & 0xffff);
  uVar2 = (uint)(iVar1 * 0xfa) / 18000 & 0xff;
  FUN_08009488(&DAT_20000254,0,0x50,0x1cc,uVar2);
  FUN_08009488(&DAT_20000344,0,0x50,0x1cc,uVar2);
  FUN_08009488(&DAT_20000434,0,0x50,0x1cc,uVar2);
  FUN_08009488(&DAT_20000524,0,0x50,0x1cc,uVar2);
  return;
}



/* ==== 08008ef0 FUN_08008ef0 ==== */

void FUN_08008ef0(void)

{
  uint uVar1;
  
  if (DAT_20000136 == -6) {
    DAT_20000628 = 0;
    DAT_20000136 = -7;
    FUN_0800897c();
    goto LAB_08008f26;
  }
  if (DAT_20000136 == '\0') {
    if (DAT_20000628 == 0) {
      FUN_0800897c();
      DAT_20000628 = DAT_20000628 + 1;
      goto LAB_08008f26;
    }
    if (0xb3 < DAT_20000628) goto LAB_08008f26;
  }
  else {
    DAT_20000136 = DAT_20000136 + -1;
    if (0xef < DAT_20000628) {
      DAT_20000136 = '\0';
      goto LAB_08008f26;
    }
  }
  DAT_20000628 = DAT_20000628 + 1;
LAB_08008f26:
  FUN_08008fb8(&DAT_20000344,DAT_20000628 & 0xffff,0,0x50,5,0,0x1cc);
  FUN_08008fb8(&DAT_20000524,DAT_20000628 & 0xffff,0,0x60,3,0,0x1cc);
  FUN_08009008(&DAT_20000524,DAT_20000628 & 0xffff,0,0x60,3,0x40,0x1cc);
  FUN_08008fb8(&DAT_20000254,DAT_20000628 & 0xffff,0x60,0xb4,3,0,0x1cc);
  uVar1 = 0;
  do {
    (&DAT_20000434)[uVar1] = (&DAT_20000254)[uVar1];
    uVar1 = uVar1 + 1 & 0xffff;
  } while (uVar1 < 0xf0);
  return;
}



/* ==== 08008fb8 FUN_08008fb8 ==== */

void FUN_08008fb8(int param_1,uint param_2,uint param_3,uint param_4,int param_5,int param_6,undefined4 param_7)

{
  uint uVar1;
  undefined4 local_20;
  
  local_20 = param_4;
  FUN_08008710(&local_20,param_7);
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



/* ==== 08009008 FUN_08009008 ==== */

void FUN_08009008(int param_1,uint param_2,uint param_3,uint param_4,int param_5,short param_6,undefined4 param_7)

{
  int iVar1;
  undefined4 local_20;
  
  local_20 = param_4;
  FUN_08008710(&local_20,param_7);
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



/* ==== 08009056 FUN_08009056 ==== */

void FUN_08009056(int param_1,uint param_2,uint param_3,uint param_4,int param_5,int param_6)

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



/* ==== 08009084 FUN_08009084 ==== */

void FUN_08009084(int param_1,uint param_2,uint param_3,uint param_4,int param_5,short param_6)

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



/* ==== 080090b4 FUN_080090b4 ==== */

void FUN_080090b4(int param_1,int param_2,int param_3)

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
          (&DAT_20002a18)[iVar2] = (bVar1 & 1) * 'B' + (~bVar1 & 1) * '\x16';
          bVar1 = *(byte *)(param_2 + iVar6) >> (uVar7 & 0xff);
          (&DAT_20002a19)[iVar2] = (bVar1 & 1) * 'B' + (~bVar1 & 1) * '\x16';
          bVar1 = *(byte *)(param_3 + iVar6) >> (uVar7 & 0xff);
          uVar3 = uVar3 + 1 & 0xff;
          (&DAT_20002a1a)[iVar2] = (bVar1 & 1) * 'B' + (~bVar1 & 1) * '\x16';
        } while (uVar3 < 8);
        uVar4 = uVar4 + 1 & 0xff;
      } while (uVar4 < 3);
      uVar5 = uVar5 + 1 & 0xff;
    } while (uVar5 < 0x50);
    DAT_2000012c = '\x01';
  }
  return;
}



/* ==== 08009188 FUN_08009188 ==== */

void FUN_08009188(int param_1)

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
          (&DAT_20001b7e)[iVar5] = (bVar1 & 1) * 'B' + (~bVar1 & 1) * '\x16';
        } while (uVar2 < 8);
        uVar3 = uVar3 + 1 & 0xff;
      } while (uVar3 < 3);
      uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < 0x50);
    DAT_2000010d = '\x01';
  }
  return;
}



/* ==== 08009214 FUN_08009214 ==== */

void FUN_08009214(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined8 uVar3;
  
  uVar1 = FUN_08007ea8();
  FUN_08005454();
  FUN_080053b0(0x35);
  FUN_0800540c(&DAT_08004304,uVar1);
  iVar2 = FUN_08007ea8();
  if (iVar2 == -1) {
    uVar3 = FUN_08007c60();
    FUN_080053fc((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),0x127b7bb9,&DAT_08004304);
    return;
  }
  FUN_080053fc();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* ==== 0800925c FUN_0800925c ==== */

void FUN_0800925c(void)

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
  
  FUN_08005210(&DAT_40020044,0);
  FUN_08005210(&DAT_40020058,0);
  if ((DAT_20001a3c == '\0') || (DAT_200000a2 != 0)) {
    if (DAT_200000a2 < 10) {
      DAT_200000a2 = DAT_200000a2 + 1;
    }
    FUN_08006398(&DAT_40003800,0);
    local_30 = 0;
    local_2e = 0x104;
    local_2c = 0;
    local_2a = 2;
    local_28 = 1;
    local_26 = 0x200;
    local_24 = 0;
    local_20 = 7;
    local_22 = 0;
    FUN_080063ba(&DAT_40003800,&local_30);
    local_2e = 0;
    local_26 = 0;
    FUN_080063ba(&DAT_40003800,&local_30);
  }
  FUN_080053aa(&DAT_40020044,0x15);
  FUN_080053aa(&DAT_40020058,0x15);
  FUN_080051f8(0x20000);
  FUN_08005210(&DAT_40020044,1);
  FUN_08005210(&DAT_40020058,1);
  if ((DAT_20001a3c == '\0') || (DAT_200000a2 != 0)) {
    FUN_08006398(&DAT_40003800,1);
  }
  return;
}



/* ==== 08009340 FUN_08009340 ==== */

undefined8 FUN_08009340(int param_1,uint param_2)

{
  undefined8 uVar1;
  
  uVar1 = FUN_08009ea8();
  if (((int)(0x7ff00000 - ((uint)((int)uVar1 != 0) | (uint)((ulonglong)uVar1 >> 0x20) & 0x7fffffff)) < 0) &&
     (-1 < (int)(0x7ff00000 - ((uint)(param_1 != 0) | param_2 & 0x7fffffff)))) {
    FUN_080046e6(1);
  }
  return uVar1;
}



/* ==== 0800938c FUN_0800938c ==== */

undefined8 FUN_0800938c(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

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
  FUN_0800627c(0x10,1);
  local_20 = 1;
  local_1c = (undefined2)(DAT_20000000 / param_1);
  local_1a = 0;
  local_1e = 0;
  FUN_08006860(&DAT_40001000,&local_20);
  FUN_080068fc(&DAT_40001000,0);
  local_14 = 0x1000436;
  FUN_08005614(&local_14);
  FUN_080065dc(&DAT_40001000,1);
  FUN_0800661c(&DAT_40001000,1);
  return CONCAT26(local_1a,CONCAT24(local_1c,CONCAT22(local_1e,local_20)));
}



/* ==== 080093fc FUN_080093fc ==== */

void FUN_080093fc(void)

{
  FUN_0800938c(4000);
  return;
}



/* ==== 08009404 FUN_08009404 ==== */

void FUN_08009404(void)

{
  FUN_08006dec();
  DAT_20000130 = DAT_20000130 + 1;
  return;
}



/* ==== 08009414 FUN_08009414 ==== */

void FUN_08009414(void)

{
  undefined4 in_r3;
  undefined4 uStack_8;
  
  uStack_8 = in_r3;
  DAT_2000005c = FUN_080057d8(0);
  do {
    FUN_08009404();
    FUN_08005818(DAT_2000005c,100,&uStack_8);
  } while( true );
}



/* ==== 08009434 FUN_08009434 ==== */

void FUN_08009434(void)

{
  if (DAT_20000134 < 0x14) {
    DAT_20000134 = DAT_20000134 + 1;
    DAT_20000158 = (uint)(DAT_2000010e >> 4) * 100;
  }
  else {
    DAT_20000158 = (DAT_20000158 * 99 + (uint)(DAT_2000010e >> 4) * 100) / 100;
  }
  return;
}



/* ==== 08009488 FUN_08009488 ==== */

void FUN_08009488(int param_1,int param_2,uint param_3,uint param_4,int param_5)

{
  uint uVar1;
  int iVar2;
  uint local_18;
  
  local_18 = param_4;
  FUN_08008710(&local_18,param_4);
  for (uVar1 = 0; uVar1 < param_3; uVar1 = uVar1 + 1 & 0xff) {
    iVar2 = (uVar1 + param_2) * 3;
    *(char *)(param_1 + iVar2) = (char)((param_5 * (local_18 & 0xff)) / 0xfa);
    iVar2 = iVar2 + param_1;
    *(char *)(iVar2 + 1) = (char)((param_5 * (local_18 >> 8 & 0xff)) / 0xfa);
    *(char *)(iVar2 + 2) = (char)((param_5 * (local_18 >> 0x10 & 0xff)) / 0xfa);
  }
  return;
}



/* ==== 080094d8 FUN_080094d8 ==== */

void FUN_080094d8(int param_1,int param_2,uint param_3,uint param_4,int param_5)

{
  int iVar1;
  uint uVar2;
  uint local_20;
  
  local_20 = param_4;
  for (uVar2 = 0; uVar2 < param_3; uVar2 = uVar2 + 1 & 0xff) {
    FUN_08008710(&local_20,param_4 + uVar2 * 0x1e & 0xffff);
    iVar1 = (uVar2 + param_2) * 3;
    *(char *)(param_1 + iVar1) = (char)((param_5 * (local_20 & 0xff)) / 0xfa);
    iVar1 = iVar1 + param_1;
    *(char *)(iVar1 + 1) = (char)((param_5 * (local_20 >> 8 & 0xff)) / 0xfa);
    *(char *)(iVar1 + 2) = (char)((param_5 * (local_20 >> 0x10 & 0xff)) / 0xfa);
  }
  return;
}



/* ==== 08009538 FUN_08009538 ==== */

void FUN_08009538(int param_1,int param_2,uint param_3,uint param_4,uint param_5,int param_6,int param_7)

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
      FUN_08008710(&local_28,param_3 * param_7 + param_6 & 0xffff);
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
  FUN_08008710(&local_28,param_3 * param_7 + param_6 + 300 & 0xffff);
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



/* ==== 080095d2 FUN_080095d2 ==== */

void FUN_080095d2(int param_1,int param_2,uint param_3,uint param_4,uint param_5,int param_6,int param_7)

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
      FUN_08008710(&local_28,param_3 * param_7 + param_6 & 0xffff);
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
  FUN_08008710(&local_28,param_3 * param_7 + param_6 + 300 & 0xffff);
  if (param_3 < param_5) {
    param_5 = param_3;
  }
  param_1 = ((param_3 - param_5) + param_2) * 3 + param_1;
  *(undefined1 *)(param_1 + -3) = (undefined1)local_28;
  *(undefined1 *)(param_1 + -2) = local_28._1_1_;
  *(undefined1 *)(param_1 + -1) = local_28._2_1_;
  return;
}



/* ==== 0800967c FUN_0800967c ==== */

void FUN_0800967c(int param_1,int param_2,int param_3,uint param_4,undefined4 param_5,int param_6,int param_7)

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
      FUN_08008710(&local_28,param_3 * param_7 + param_6 & 0xffff);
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



/* ==== 08009714 FUN_08009714 ==== */

void FUN_08009714(int param_1,int param_2,uint param_3,byte *param_4,int param_5,int param_6,int param_7)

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



/* ==== 08009810 FUN_08009810 ==== */

undefined4 FUN_08009810(undefined1 *param_1)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = DAT_20000160 % 8;
  DAT_20000160 = DAT_20000160 + 1;
  if (uVar2 == 0) {
    iVar1 = (int)(short)(DAT_20000152 + -1) % 0x20;
    DAT_20000152 = (short)iVar1;
    *param_1 = (char)iVar1;
    return 1;
  }
  return 0;
}



/* ==== 08009848 FUN_08009848 ==== */

void FUN_08009848(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  undefined4 local_10;
  
  uVar2 = 0;
  local_10 = param_4;
  FUN_08008710(&local_10);
  do {
    *(undefined1 *)(param_1 + uVar2 * 3) = (undefined1)local_10;
    iVar1 = uVar2 * 3 + param_1;
    *(undefined1 *)(iVar1 + 1) = local_10._1_1_;
    uVar2 = uVar2 + 1 & 0xff;
    *(undefined1 *)(iVar1 + 2) = local_10._2_1_;
  } while (uVar2 < 0x50);
  return;
}



/* ==== 08009878 FUN_08009878 ==== */

void FUN_08009878(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  
  if (DAT_200040a4 == DAT_200040a8) {
    FUN_08009488(&DAT_20000344,0,0x10,(undefined2)DAT_2000015c,0x50,param_3,param_4);
  }
  DAT_20000620 = (ushort)(((uint)DAT_20000620 * 9 + DAT_200040a8) / 10);
  uVar2 = (uint)(DAT_200040a4 * 6) / 1000 & 0xff;
  if (6 < uVar2) {
    uVar2 = 6;
  }
  uVar1 = (uint)(DAT_200040a8 * 6) / 1000 & 0xff;
  if (6 < uVar1) {
    uVar1 = 6;
  }
  FUN_0800967c(&DAT_20000524,0x20,8,uVar2,uVar1,(undefined2)DAT_2000015c,0x28);
  uVar2 = (uint)(DAT_200040a4 * 0x22) / 1000 & 0xff;
  if (0x22 < uVar2) {
    uVar2 = 0x22;
  }
  uVar1 = (uint)(DAT_200040a8 * 0x22) / 1000 & 0xff;
  if (0x22 < uVar1) {
    uVar1 = 0x22;
  }
  FUN_080095d2(&DAT_20000524,0,0x17,uVar2,uVar1,(undefined2)DAT_2000015c,0x28);
  FUN_08009538(&DAT_20000524,0x29,0x17,uVar2,uVar1,(undefined2)DAT_2000015c,0x28);
  uVar2 = 0;
  do {
    (&DAT_20000434)[uVar2] = (&DAT_20000524)[uVar2];
    (&DAT_20000254)[uVar2] = (&DAT_20000524)[uVar2];
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0x45);
  return;
}



/* ==== 08009984 FUN_08009984 ==== */

void FUN_08009984(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  FUN_08009488(&DAT_20000254,0,0x4b,(DAT_2000015c & 0x7ffff) >> 3,((uint)(DAT_200040a8 * DAT_200040a8 * DAT_200040a8) / 1000000 & 0x3ff) >> 2);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_20000254)[uVar2];
    (&DAT_20000344)[uVar2] = uVar1;
    (&DAT_20000434)[uVar2] = uVar1;
    (&DAT_20000524)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 080099fc FUN_080099fc ==== */

void FUN_080099fc(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  uVar2 = (uint)(short)((short)DAT_2000015c + (short)(DAT_2000015c / 0xb4) * -0xb4 + -0x5a);
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  FUN_08009488(&DAT_20000254,0,0x50,0x208,(uVar2 & 0x7f) << 1);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_20000254)[uVar2];
    (&DAT_20000344)[uVar2] = uVar1;
    (&DAT_20000434)[uVar2] = uVar1;
    (&DAT_20000524)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 08009a5c FUN_08009a5c ==== */

void FUN_08009a5c(void)

{
  undefined1 uVar1;
  uint uVar2;
  
  uVar2 = (uint)(short)((short)DAT_2000015c + (short)(DAT_2000015c / 0xb4) * -0xb4 + -0x5a);
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
  }
  FUN_08009488(&DAT_20000254,0,0x50,0x1cc,(uVar2 & 0x7f) << 1);
  uVar2 = 0;
  do {
    uVar1 = (&DAT_20000254)[uVar2];
    (&DAT_20000344)[uVar2] = uVar1;
    (&DAT_20000434)[uVar2] = uVar1;
    (&DAT_20000524)[uVar2] = uVar1;
    uVar2 = uVar2 + 1 & 0xffff;
  } while (uVar2 < 0xe4);
  return;
}



/* ==== 08009abc FUN_08009abc ==== */

uint FUN_08009abc(uint param_1,uint param_2)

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
      FUN_08009dfe(param_1);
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



/* ==== 08009b20 FUN_08009b20 ==== */

longlong FUN_08009b20(uint param_1,uint param_2,uint param_3,uint param_4)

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
    FUN_08009dfe();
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
        uVar9 = (uint)*(byte *)((uVar7 >> 0x18) + 0x8009cc8);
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



/* ==== 08009dd0 FUN_08009dd0 ==== */

undefined8 FUN_08009dd0(uint param_1)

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



/* ==== 08009dfe FUN_08009dfe ==== */

int FUN_08009dfe(int param_1,uint param_2,int param_3,uint param_4)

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
switchD_08009e6a_caseD_5:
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
    goto switchD_08009e6a_caseD_5;
  case 6:
  case 7:
    return 0;
  default:
                    /* WARNING: Could not recover jumptable at 0x08009e68. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = (*(code *)(puVar4 + uVar2 + 1))();
    return iVar1;
  }
}



/* ==== 08009ea8 FUN_08009ea8 ==== */

longlong FUN_08009ea8(uint param_1,uint param_2)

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
    uVar7 = (uint)*(byte *)(((uVar12 & 0x3fffff) >> 0x10) + 0x8009fcc);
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
    iVar11 = FUN_08009dfe();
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



/* ==== 0800a074 FUN_0800a074 ==== */

longlong FUN_0800a074(uint param_1,int param_2)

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
  iVar3 = FUN_0800a306(uVar1 | param_1 >> 0x1d | uVar2 << 3,param_2);
  return (ulonglong)((uint)(iVar3 < 0) << 0x1f | 0x7ff00000) << 0x20;
}



/* ==== 0800a0cc FUN_0800a0cc ==== */

/* WARNING: Control flow encountered bad instruction data */

uint FUN_0800a0cc(uint param_1,uint param_2)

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
        FUN_0800a306();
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
LAB_0800a41e:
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
        goto LAB_0800a41e;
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
      FUN_0800a306();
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
      goto LAB_0800a148;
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
                    /* WARNING: Could not recover jumptable at 0x0800a146. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (uVar6 < 0xff000000) {
    uVar4 = (*UNRECOVERED_JUMPTABLE)(uVar4,uVar2 << (0x20 - uVar5 & 0xff));
    return uVar4;
  }
LAB_0800a148:
  return (uVar4 + 0xa0000000 >> 0x17 | 0xff) << 0x17;
}



/* ==== 0800a19c FUN_0800a19c ==== */

uint FUN_0800a19c(uint param_1)

{
  uint uVar1;
  uint uVar2;
  undefined2 *unaff_r4;
  
  uVar2 = (param_1 & 0x7fffffff) >> 0x17;
  uVar1 = 0x9e - uVar2;
  if (0x9e < uVar2 || uVar1 == 0) {
    FUN_0800a306();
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



/* ==== 0800a1d4 FUN_0800a1d4 ==== */

uint FUN_0800a1d4(uint param_1)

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



/* ==== 0800a204 FUN_0800a204 ==== */

uint FUN_0800a204(uint param_1,uint param_2,undefined4 param_3,uint param_4)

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
    uVar10 = FUN_0800a306();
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



/* ==== 0800a306 FUN_0800a306 ==== */

uint FUN_0800a306(uint param_1,uint param_2,uint param_3)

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
switchD_0800a36e_caseD_5:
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
    goto switchD_0800a36e_caseD_5;
  case 6:
  case 7:
    return 0x7fc00000;
  default:
                    /* WARNING: Could not recover jumptable at 0x0800a36c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (*(code *)(puVar3 + uVar1 + 1))();
    return uVar1;
  }
}



/* ==== 0800a4ea FUN_0800a4ea ==== */

/* WARNING: Removing unreachable block (ram,0x0800a53c) */
/* WARNING: Removing unreachable block (ram,0x0800a54a) */
/* WARNING: Removing unreachable block (ram,0x0800a4c2) */
/* WARNING: Removing unreachable block (ram,0x0800a4b6) */
/* WARNING: Removing unreachable block (ram,0x0800a542) */
/* WARNING: Removing unreachable block (ram,0x0800a4b0) */
/* WARNING: Removing unreachable block (ram,0x0800a4a6) */
/* WARNING: Removing unreachable block (ram,0x0800a49e) */
/* WARNING: Removing unreachable block (ram,0x0800a4a0) */
/* WARNING: Removing unreachable block (ram,0x0800a4a4) */
/* WARNING: Removing unreachable block (ram,0x0800a4bc) */
/* WARNING: Removing unreachable block (ram,0x0800a48e) */

ulonglong FUN_0800a4ea(uint param_1,uint param_2,undefined4 param_3,uint param_4)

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


