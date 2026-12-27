extern int Dwc_HasError(void);
extern int func_020469d0(int a0);
extern int func_02046718(int key);
extern unsigned char func_02052350(int idx);
extern int DwcData_GetSendSpace(int a0);
extern int func_02052704(int kind);

int DwcData_CanSendMessage(int a0, int a1) {
    if (Dwc_HasError() != 0) {
        goto fail;
    }
    if (a1 == 1 && func_020469d0(a0) == 0) {
        goto fail;
    }
    if (func_02046718(a0) != 0) {
        goto success;
    }

fail:
    return 0;

success:
    if (func_02052350(a0) == 1) {
        return 0;
    }
    return DwcData_GetSendSpace(a0) >= func_02052704(a1);
}
