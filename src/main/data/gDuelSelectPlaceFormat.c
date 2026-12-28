/* gDuelSelectPlaceFormat (8 bytes, 4-aligned): Shift-JIS OS_SPrintf format string
 * "場所:%s" ("Location: %s"). Consumer: src/main/Duel_RunSelectScene.s:684
 * (_LIT25; relocs.txt from:0x02013894). The %s argument is
 * gDuelSelectPlaceNames[SysWork(gSharedState)+0xb84] -- an already-carved
 * 65-entry char* lookup table (src/main/gDuelSelectPlaceNames.c).
 * Kept as a plain byte array, not a string literal -- project convention
 * (gOv004_FriendCodeFormat.c).
 */
unsigned char gDuelSelectPlaceFormat[8] = {
    0x8f, 0xea, 0x8f, 0x8a, 0x3a, 0x25, 0x73, 0x00,
};
