#include "ov004_wifi.h"

#define PACKET_PORT 13
#define CONSOLE_MASK 0x7
#define BYTES_PER_CONSOLE 0x44

/* "DWCi_MOV_WH_StateInStartParentKeyShare failed\n" */
extern const char gOv004_WhKeyShareFailedText[];

struct WmDataSharing;
extern int WM_StartDataSharing(struct WmDataSharing *info, u32 id, u32 mask, int stride, BOOL mode);

/* Once packets can travel, start the exchange selected by the host. */
void Ov004_HandleWhMpEvent(ExchangeNotice *notice) {
    if (notice->failure != RADIO_OK) {
        Ov004_SetWhError(notice->failure);
        Ov004_SetWhState(RADIO_FAILED);
        return;
    }
    switch (notice->event) {
    case EXCHANGE_READY:
        if (gOv004_WhWork->linkMode == HOST_WITH_KEYS) {
            if (gOv004_WhWork->phase == RADIO_LINKED) {
                if (!Ov004_StartWhKeySharing()) {
                    if (gOv004_WhTrace) {
                        gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhKeyShareFailedText);
                    }
                    Ov004_SetWhState(RADIO_FAILED);
                }
                return;
            }
            if (gOv004_WhWork->phase == RADIO_KEYS) {
                return;
            }
        } else if (gOv004_WhWork->linkMode == HOST_WITH_PACKETS) {
            int result = WM_StartDataSharing(&gOv004_WhWork->packets, PACKET_PORT,
                                             CONSOLE_MASK, BYTES_PER_CONSOLE, 1);

            if (result != RADIO_OK) {
                Ov004_SetWhError(result);
                Ov004_SetWhState(RADIO_FAILED);
                return;
            }
            Ov004_SetWhState(RADIO_PACKETS);
            return;
        }
        Ov004_SetWhState(RADIO_LINKED);
        break;
    case EXCHANGE_IGNORED_11:
        break;
    case EXCHANGE_UNKNOWN_12:
    case EXCHANGE_UNKNOWN_13:
    default:
        if (gOv004_WhTrace) {
            gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhUnknownIndicateText, notice->event);
        }
        break;
    }
}
