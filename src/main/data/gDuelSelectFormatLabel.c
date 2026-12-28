/* gDuelSelectFormatLabel (8 bytes, 4-aligned): Shift-JIS OS_SPrintf format string
 * "形式:%s" ("Format/Rule: %s"). Consumer: src/main/Duel_RunSelectScene.s:666
 * (_LIT23; relocs.txt from:0x0201388c). The %s argument is
 * data_020c4ee8[SysWork(gSharedState)+0xb88] -- an already-carved
 * 14-entry char* lookup table (src/main/data_020c4ee8.c).
 * Kept as a plain byte array, not a string literal -- project convention
 * (gOv004_FriendCodeFormat.c).
 */
unsigned char gDuelSelectFormatLabel[8] = {
    0x8c, 0x60, 0x8e, 0xae, 0x3a, 0x25, 0x73, 0x00,
};
