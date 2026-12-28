/* gDuelSelectNoText (8 bytes, 4-aligned): Shift-JIS text literal "なし" ("no" /
 * "absent" / boolean-false display string), used as the %s argument to
 * gDuelSelectTimeLimitFormat's "制限時間:%s" format when SysWork(gSharedState)+0xbb0 == 0.
 * Consumer: src/main/Duel_RunSelectScene.s:634 (_LIT20; relocs.txt
 * from:0x02013880). Paired with gDuelSelectTimeLimitOnText ("あり") for the != 0 case.
 * Kept as a plain byte array, not a string literal -- project convention
 * (gOv004_FriendCodeFormat.c).
 */
unsigned char gDuelSelectNoText[8] = {
    0x82, 0xc8, 0x82, 0xb5, 0x00, 0x00, 0x00, 0x00,
};
