extern int Dwc_HasError(void);
extern int func_02046964(int a0);
extern int func_020466ac(int key);
extern unsigned char func_020522dc(int idx);
extern int DwcData_GetSendSpace(int a0);
extern int func_02052690(int kind);

int DwcData_CanSendMessage(int a0, int a1) {
    if (Dwc_HasError() != 0) {
        goto fail;
    }
    if (a1 == 1 && func_02046964(a0) == 0) {
        goto fail;
    }
    if (func_020466ac(a0) != 0) {
        goto success;
    }

fail:
    return 0;

success:
    if (func_020522dc(a0) == 1) {
        return 0;
    }
    return DwcData_GetSendSpace(a0) >= func_02052690(a1);
}
