#include "ov004_wifi.h"

#define MAC_LENGTH 6
#define LINE_LENGTH 20
#define ID_GROUPS 4

extern const UiArea gOv004_MacAddressArea;    /* where the MAC address goes */
extern const UiArea gOv004_WifiIdArea;    /* where the identity goes */
extern const u16 gOv004_MacAddressFormat[];     /* L"%02X-%02X-%02X-%02X-%02X-%02X" */
extern const u16 gOv004_WifiIdFormat[];     /* L"%04d-%04d-%04d-%04d" */
extern const u16 gOv004_NoWifiId[];     /* L"-------------------" */

extern void OS_GetMacAddress(u8 *dst);
struct DwcConsoleId;
extern void DWCi_BM_GetWiFiInfo(struct DwcConsoleId *rec);
/* Shows the console's MAC address and Wi-Fi identity on the lower screen. */
void Ov004_ShowSystemInfo(void) {
    u8 mac[MAC_LENGTH];
    ConsoleIdentity identity;
    int groups[ID_GROUPS];
    u16 text[LINE_LENGTH + 1];
    UiCanvas *canvas = Ov004_CreateDisplayCanvas(UI_BOTTOM, UI_FONT_M);
    u64 id;
    int i;

    OS_GetMacAddress(mac);
    swprintf(text, LINE_LENGTH, gOv004_MacAddressFormat, mac[0], mac[1], mac[2], mac[3], mac[4],
             mac[5]);
    Ov004_DrawTextInBox(canvas, gOv004_MacAddressArea.x, gOv004_MacAddressArea.y,
                        gOv004_MacAddressArea.width, gOv004_MacAddressArea.height, UI_TEXT_COLOR,
                        UI_TEXT_CENTRED, text);
    DWCi_BM_GetWiFiInfo(&identity);
    id = identity.userId;
    if (id != 0) {
        groups[3] = id % 10 * 1000;
        id /= 10;
        for (i = 0; i < 3; i++) {
            groups[2 - i] = id % 10000;
            id /= 10000;
        }
        swprintf(text, LINE_LENGTH, gOv004_WifiIdFormat, groups[0], groups[1], groups[2],
                 groups[3]);
    } else {
        swprintf(text, LINE_LENGTH, gOv004_NoWifiId);
    }
    Ov004_DrawTextInBox(canvas, gOv004_WifiIdArea.x, gOv004_WifiIdArea.y, gOv004_WifiIdArea.width,
                        gOv004_WifiIdArea.height, UI_TEXT_COLOR, UI_TEXT_CENTRED, text);
    Ov004_MarkCanvasDirty(canvas);
}
