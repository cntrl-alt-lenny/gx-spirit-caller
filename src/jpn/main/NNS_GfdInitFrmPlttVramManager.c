typedef struct {
    int cur;   /* +0x0 */
    int end;   /* +0x4 */
    int base;  /* +0x8 */
} Heap0207e370;

extern Heap0207e370 data_021a0804;
extern void *data_0210201c;
extern void *data_02102020;
extern void  NNS_GfdResetFrmPlttVramState(void);
extern int   NNS_GfdAllocFrmPlttVram(unsigned int size, int flag, int direction);
extern int   NNS_GfdFreeFrmPlttVram(void);

void NNS_GfdInitFrmPlttVramManager(int size, int flag) {
    data_021a0804.base = size;
    NNS_GfdResetFrmPlttVramState();
    if (flag != 0) {
        data_0210201c = (void *)NNS_GfdAllocFrmPlttVram;
        data_02102020 = (void *)NNS_GfdFreeFrmPlttVram;
    }
}
