/* Wifi_EnsureUserData: tail-call Wifi_EnsureUserRecord(&gSave_DwcUserData, 0x4159584a).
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
