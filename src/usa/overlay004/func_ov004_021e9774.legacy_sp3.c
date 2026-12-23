#include "ov004_wifi.h"

#define MAC_LENGTH 6
#define LINE_LENGTH 20
#define TEXT_COLOR 2
#define TEXT_FLAGS 0x480
#define ID_GROUPS 4

extern const UiArea data_ov004_022091d0;    /* where the MAC address goes */
extern const UiArea data_ov004_022091d8;    /* where the identity goes */
extern const u16 data_ov004_0220a834[];     /* L"%02X-%02X-%02X-%02X-%02X-%02X" */
extern const u16 data_ov004_0220a870[];     /* L"%04d-%04d-%04d-%04d" */
extern const u16 data_ov004_0220a898[];     /* L"-------------------" */

extern void func_02093a20(u8 *mac);
extern void func_020445c0(ConsoleIdentity *identity);
/* Shows the console's MAC address and Wi-Fi identity on the lower screen. */
void func_ov004_021e9774(void) {
    u8 mac[MAC_LENGTH];
    ConsoleIdentity identity;
    int groups[ID_GROUPS];
    u16 text[LINE_LENGTH + 1];
    UiCanvas *canvas = func_ov004_021fef2c(0, 0);
    u64 id;
    int i;

    func_02093a20(mac);
    func_020aecb0(text, LINE_LENGTH, data_ov004_0220a834, mac[0], mac[1], mac[2], mac[3], mac[4],
                  mac[5]);
    func_ov004_021fec2c(canvas, data_ov004_022091d0.x, data_ov004_022091d0.y,
                        data_ov004_022091d0.width, data_ov004_022091d0.height, TEXT_COLOR,
                        TEXT_FLAGS, text);
    func_020445c0(&identity);
    id = identity.id;
    if (id != 0) {
        groups[3] = id % 10 * 1000;
        id /= 10;
        for (i = 0; i < 3; i++) {
            groups[2 - i] = id % 10000;
            id /= 10000;
        }
        func_020aecb0(text, LINE_LENGTH, data_ov004_0220a870, groups[0], groups[1], groups[2],
                      groups[3]);
    } else {
        func_020aecb0(text, LINE_LENGTH, data_ov004_0220a898);
    }
    func_ov004_021fec2c(canvas, data_ov004_022091d8.x, data_ov004_022091d8.y,
                        data_ov004_022091d8.width, data_ov004_022091d8.height, TEXT_COLOR,
                        TEXT_FLAGS, text);
    func_ov004_021feb4c(canvas);
}
