typedef struct {
    int cur;   /* +0x0 */
    int end;   /* +0x4 */
    int base;  /* +0x8 */
} Heap0207e370;

extern Heap0207e370 gGfdFrmPlttVramState;
extern void *gGfdPlttVramAlloc;
extern void *gGfdFreePlttVram;
extern void  NNS_GfdResetFrmPlttVramState(void);
extern unsigned int NNS_GfdAllocFrmPlttVram(unsigned int size, int flag, int direction);
extern int   NNS_GfdFreeFrmPlttVram(void);

void NNS_GfdInitFrmPlttVramManager(int size, int flag) {
    gGfdFrmPlttVramState.base = size;
    NNS_GfdResetFrmPlttVramState();
    if (flag != 0) {
        gGfdPlttVramAlloc = (void *)NNS_GfdAllocFrmPlttVram;
        gGfdFreePlttVram = (void *)NNS_GfdFreeFrmPlttVram;
    }
}
