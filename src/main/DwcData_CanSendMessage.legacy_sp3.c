extern int Dwc_HasError(void);
extern int Dwc_IsPlayerConnected(int a0);
extern int Dwc_HasPlayerConnection(int key);
extern unsigned char DwcData_GetSendState(int playerId);
extern int DwcData_GetSendSpace(int playerId);
extern int DwcData_GetRequiredSendSpace(int kind);

int DwcData_CanSendMessage(int a0, int a1) {
    if (Dwc_HasError() != 0) {
        goto fail;
    }
    if (a1 == 1 && Dwc_IsPlayerConnected(a0) == 0) {
        goto fail;
    }
    if (Dwc_HasPlayerConnection(a0) != 0) {
        goto success;
    }

fail:
    return 0;

success:
    if (DwcData_GetSendState(a0) == 1) {
        return 0;
    }
    return DwcData_GetSendSpace(a0) >= DwcData_GetRequiredSendSpace(a1);
}
