/* Wifi_EnsureUserData: tail-call Wifi_EnsureUserRecord(&gSave_DwcUserData, 0x4159584a).
 *
 *     ldr ip, .L_02034a78    ; Wifi_EnsureUserRecord
 *     ldr r0, .L_02034a7c    ; gSave_DwcUserData
 *     ldr r1, .L_02034a80    ; 0x4159584a — 'JXYA' (game code, little-endian)
 *     bx  ip
 *
 * 0x4159584a is "AYXJ" / "JXYA" as packed ASCII — the JPN game code per
 * CLAUDE.md. (Decompiled in the EUR region; the constant flagging is
 * still 'AYXJ' here, suggesting a region-detection helper.)
 */

struct DwcUserData;
extern int Wifi_EnsureUserRecord(struct DwcUserData *userData, int gameCode);

extern struct DwcUserData gSave_DwcUserData;

int Wifi_EnsureUserData(void) {
    return Wifi_EnsureUserRecord(&gSave_DwcUserData, 0x4159584a);
}
