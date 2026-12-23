/* PXI_Init: only calls PXI_InitFifo. */
extern void PXI_InitFifo(void);

void PXI_Init(void) {
    PXI_InitFifo();
}
