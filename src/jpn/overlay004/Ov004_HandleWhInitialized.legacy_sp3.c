#include "ov004_wifi.h"

extern int WM_SetIndCallback(WmCallback callback);

void Ov004_HandleWhInitialized(WirelessReply *result) {
    int error;

    if (result->error != 0) {
        Ov004_SetWhError(result->error);
        Ov004_SetWhState(0xa);
        return;
    }
    error = WM_SetIndCallback(Ov004_HandleWhIndication);
    if (error != 0) {
        Ov004_SetWhError(error);
        Ov004_SetWhState(0xa);
        return;
    }
    Ov004_SetWhState(1);
}
