/* gDuelSelectPuzzleFormat (16 bytes, 4-aligned): Shift-JIS OS_SPrintf format string
 * "詰めデュエル:%s" ("Puzzle Duel: %s"). Consumer:
 * src/main/Duel_RunSelectScene.s:703 (_LIT26; relocs.txt from:0x02013898). The
 * %s argument comes from Puzzle_GetFile(SysWork(gSharedState)+0xb8c),
 * itself a one-line wrapper (src/main/Puzzle_GetFile.c) returning
 * gPuzzleFilePaths[idx] -- an already-carved 50-entry char* lookup table
 * (src/main/gPuzzleFilePaths.c).
 * Kept as a plain byte array, not a string literal -- project convention
 * (gOv004_FriendCodeFormat.c).
 */
unsigned char gDuelSelectPuzzleFormat[16] = {
    0x8b, 0x6c, 0x82, 0xdf, 0x83, 0x66, 0x83, 0x85, 0x83, 0x47, 0x83, 0x8b,
    0x3a, 0x25, 0x73, 0x00,
};
