/* gDuelSelectRandomFormat (12 bytes, 4-aligned): Shift-JIS OS_SPrintf format string
 * "乱数:%05d" ("Random(seed): %05d"), zero-padded 5-digit decimal.
 * Consumer: src/main/Duel_RunSelectScene.s:650 (_LIT21; relocs.txt
 * from:0x02013884). Argument is the raw int at
 * SysWork(gSharedState)+0xc38.
 * Kept as a plain byte array, not a string literal -- project convention
 * (gOv004_FriendCodeFormat.c).
 */
unsigned char gDuelSelectRandomFormat[12] = {
    0x97, 0x90, 0x90, 0x94, 0x3a, 0x25, 0x30, 0x35, 0x64, 0x00, 0x00, 0x00,
};
