/* gDuelSelectCpuVsHumanText (20 bytes, 4-aligned): Shift-JIS "操作: CPU vs 人間"
 * (mode 2: CPU vs Human). Sibling of gDuelSelectYouName, gDuelSelectHumanVsCpuText and
 * gDuelSelectCpuVsCpuText (same 3-way switch in Duel_RunSelectScene on
 * data_020c4ee8[0xc40]). Reader: Duel_RunSelectScene.s:590 (_LIT15). relocs.txt:
 * 1564 from:... kind:load to:0x020c5918.
 * Shift-JIS byte array, not a string literal -- project convention
 * (gOv004_FriendCodeFormat.c).
 * Not const: original section is .data (delinks.txt line 4), not .rodata.
 */
unsigned char gDuelSelectCpuVsHumanText[20] = {
    0x91, 0x80, 0x8d, 0xec, 0x3a, 0x20, 0x43, 0x50, 0x55, 0x20, 0x76, 0x73,
    0x20, 0x90, 0x6c, 0x8a, 0xd4, 0x00, 0x00, 0x00,
};
