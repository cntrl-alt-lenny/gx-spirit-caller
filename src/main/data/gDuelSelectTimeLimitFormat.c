/* gDuelSelectTimeLimitFormat (12 bytes, 4-aligned): Shift-JIS OS_SPrintf format string
 * "制限時間:%s" ("Time limit: %s"). Consumer: src/main/Duel_RunSelectScene.s:629
 * (_LIT18; relocs.txt from:0x02013878). The %s argument is one of
 * gDuelSelectTimeLimitOnText ("あり") / gDuelSelectNoText ("なし") depending on
 * SysWork(gSharedState)+0xbb0.
 * Kept as a plain byte array, not a string literal -- project convention
 * (gOv004_FriendCodeFormat.c).
 */
unsigned char gDuelSelectTimeLimitFormat[12] = {
    0x90, 0xa7, 0x8c, 0xc0, 0x8e, 0x9e, 0x8a, 0xd4, 0x3a, 0x25, 0x73, 0x00,
};
