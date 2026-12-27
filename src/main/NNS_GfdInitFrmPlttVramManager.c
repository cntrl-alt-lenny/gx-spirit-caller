typedef struct {
    int cur;   /* +0x0 */
    int end;   /* +0x4 */
    int base;  /* +0x8 */
} Heap0207e370;

extern Heap0207e370 data_021a08e4;
extern void *data_021020fc;
extern void *data_02102100;
extern void  NNS_GfdResetFrmPlttVramState(void);
extern int   NNS_GfdAllocFrmPlttVram(unsigned int size, int flag, int direction);
extern int   NNS_GfdFreeFrmPlttVram(void);

void NNS_GfdInitFrmPlttVramManager(int size, int flag) {
    data_021a08e4.base = size;
    NNS_GfdResetFrmPlttVramState();
    if (flag != 0) {
        data_021020fc = (void *)NNS_GfdAllocFrmPlttVram;
        data_02102100 = (void *)NNS_GfdFreeFrmPlttVram;
    }
}
