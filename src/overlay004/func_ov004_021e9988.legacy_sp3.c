#include "ov004_setup_ui.h"

#define MAC_LENGTH 6
#define TEXT_MAX 20
#define TEXT_COLOR 2
#define TEXT_FLAGS 0x480
#define ID_GROUPS 4

/* The console's Wi-Fi identity. */
typedef struct {
    u64 id;
    u64 firstId;
    u16 password;
    u8 check[2];
} WifiIdentity;

extern const UiArea data_ov004_02209430;    /* where the MAC address goes */
extern const UiArea data_ov004_02209438;    /* where the identity goes */
extern const u16 data_ov004_0220aa94[];     /* L"%02X-%02X-%02X-%02X-%02X-%02X" */
extern const u16 data_ov004_0220aad0[];     /* L"%04d-%04d-%04d-%04d" */
extern const u16 data_ov004_0220aaf8[];     /* L"-------------------" */

extern void func_02093a20(u8 *mac);
extern void func_02044610(WifiIdentity *identity);
/* swprintf */
extern void func_020aeda4(u16 *out, u32 size, const u16 *format, ...);

/* Shows the console's MAC address and Wi-Fi identity on the lower screen. */
void func_ov004_021e9988(void) {
    u8 mac[MAC_LENGTH];
    WifiIdentity identity;
    int groups[ID_GROUPS];
    u16 text[TEXT_MAX + 1];
    UiCanvas *canvas = func_ov004_021ff18c(0, 0);
    u64 id;
    int i;

    func_02093a20(mac);
    func_020aeda4(text, TEXT_MAX, data_ov004_0220aa94, mac[0], mac[1], mac[2], mac[3], mac[4],
                  mac[5]);
    func_ov004_021fee8c(canvas, data_ov004_02209430.x, data_ov004_02209430.y,
                        data_ov004_02209430.width, data_ov004_02209430.height, TEXT_COLOR,
                        TEXT_FLAGS, text);
    func_02044610(&identity);
    id = identity.id;
    if (id != 0) {
        groups[3] = id % 10 * 1000;
        id /= 10;
        for (i = 0; i < 3; i++) {
            groups[2 - i] = id % 10000;
            id /= 10000;
        }
        func_020aeda4(text, TEXT_MAX, data_ov004_0220aad0, groups[0], groups[1], groups[2],
                      groups[3]);
    } else {
        func_020aeda4(text, TEXT_MAX, data_ov004_0220aaf8);
    }
    func_ov004_021fee8c(canvas, data_ov004_02209438.x, data_ov004_02209438.y,
                        data_ov004_02209438.width, data_ov004_02209438.height, TEXT_COLOR,
                        TEXT_FLAGS, text);
    func_ov004_021fedac(canvas);
}
