/* SpriteSet_Load: request dispatch (ten arguments). r points at four flags;
 * each non-zero flag runs one helper pair, the helpers take (arg, flag). */
#include <nnsys/g2d_load.h>

typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
} Req;

typedef struct {
    int f0;
    int f4;
} Out;

extern int SpriteFile_LoadCells(int arg0, int arg1);
extern int SpriteFile_LoadAnimations(int arg0, int arg1);
extern int SpriteFile_LoadPicture(int arg0, int arg1);
extern int SpriteFile_LoadPalette(int arg0, int arg1);
extern void CellAnimation_CreateAll(int *p, int a1, int *arr);
extern void SpriteFile_SendPalette(int *a, int b, int c, int *d, int e);
extern void Task_InvokeLocked(int h);

void SpriteSet_Load(int *a0, int *a1, int *a2, int a3, int s0, int s1, Req *r,
                   int s3, int s4, Out *out) {
    int x8;
    int x4;
    int t20[9];
    int t0c[5];
    int h;

    NNS_G2dInitImageProxy(t20);
    NNS_G2dInitImagePaletteProxy(t0c);
    if (r->f0 != 0 && r->f4 != 0) {
        out->f0 = SpriteFile_LoadCells((int)a1, r->f0);
        out->f4 = SpriteFile_LoadAnimations((int)a0, r->f4);
        CellAnimation_CreateAll((int *)*a0, *a1, a2);
    }
    if (r->f8 != 0) {
        h = SpriteFile_LoadPicture((int)&x8, r->f8);
        NNS_G2dLoadImage1DMapping(x8, a3, s1, t20);
        Task_InvokeLocked(h);
    }
    if (r->fc != 0) {
        h = SpriteFile_LoadPalette((int)&x4, r->fc);
        *(int *)(x4 + 4) = s3;
        if (s4 > 0) {
            SpriteFile_SendPalette((int *)x4, s0, s1, t0c, s4);
        }
        Task_InvokeLocked(h);
    }
}
