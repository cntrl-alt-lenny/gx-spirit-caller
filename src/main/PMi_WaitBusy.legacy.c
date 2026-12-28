extern int gPmiWork;
extern int OS_GetCpsrIrq(void);
extern void PXIi_HandlerRecvFifoNotEmpty(void);

void PMi_WaitBusy(void) {
    while (gPmiWork != 0) {
        if (OS_GetCpsrIrq() == 0x80) {
            PXIi_HandlerRecvFifoNotEmpty();
        }
    }
}
