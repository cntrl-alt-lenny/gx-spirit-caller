extern int data_021a8304;
extern int OS_GetProcMode(void);
extern void PXIi_HandlerRecvFifoNotEmpty(void);

void PMi_WaitBusy(void) {
    while (data_021a8304 != 0) {
        if (OS_GetProcMode() == 0x12) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    }
}
