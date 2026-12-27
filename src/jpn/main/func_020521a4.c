extern char *data_0219e30c;

extern int func_02046804(int arg0);
extern unsigned char DwcData_GetReceiveState(int idx);
extern unsigned int DwcData_GetMessageType(int self);
extern void DwcData_HandleMessageHeader(int idx, int msg, int len);
extern void func_02051f24(int idx, int src, int len);
extern void func_02051ed4(int idx, int arg1, int arg2);
extern void Dwc_SetError(int a0, int a1);

/* func_020521a4: idx = func_02046804(arg0); dispatches on
 * DwcData_GetReceiveState(idx) (the record's byte-0x1d flag, values 0..4) into
 * one of 5 per-mode handlers, default arms a (6, 0xfffe82b6) latch.
 */
void func_020521a4(int arg0, int arg1, int arg2) {
    int idx = func_02046804(arg0);

    switch (DwcData_GetReceiveState(idx)) {
    case 0: {
        unsigned int r = DwcData_GetMessageType(arg1);
        if (r < 2 || r > 4) {
            return;
        }
        DwcData_HandleMessageHeader(idx, arg1, arg2);
        return;
    }
    case 1:
        DwcData_HandleMessageHeader(idx, arg1, arg2);
        return;
    case 2:
        func_02051f24(idx, arg1, arg2);
        return;
    case 3:
        func_02051ed4(idx, arg1, arg2);
        return;
    case 4:
        *(unsigned char *)(data_0219e30c + idx * 0x30 + 0x1d) = 1;
        *(int *)(data_0219e30c + idx * 0x30 + 0x10) = 0;
        *(int *)(data_0219e30c + idx * 0x30 + 0x18) = 0;
        return;
    default:
        Dwc_SetError(6, (int)0xfffe82b6);
        return;
    }
}
