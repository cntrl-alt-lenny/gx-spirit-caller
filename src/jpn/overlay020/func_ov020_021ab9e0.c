typedef struct {
    char _pad[0x96c];
    int  handle_src;
} Ov020Globals;

extern Ov020Globals gOv020_Allocator;
extern int  NNS_G2dGetCellDataByIdx(int a0, int a1);
extern void Ov020_AddCellSprites(int a0, int a1, int handle, int *info, int a4, int a5);

void Ov020_AddWrongBar(int idx, int a1, int a2) {
    int info[2];
    int handle;

    info[0] = 0x24000;
    info[1] = (idx * 0x28 + 0x1e) << 0xc;
    handle = NNS_G2dGetCellDataByIdx(gOv020_Allocator.handle_src, 7);
    Ov020_AddCellSprites(a1, a2, handle, info, 3, -1);
}
