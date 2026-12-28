typedef struct {
    int cur, end, base, unk_0x0c;
    short slot_index, unk_0x12;
    int unk_0x14;
} GfdTexVramRegion;

extern GfdTexVramRegion gGfdFrmTexVramRegions;
extern void *gGfdNormalTextureSearchOrder[5];

void NNSi_GfdSetTexNrmSearchArray(int a, int b, int c, int d, int e) {
    gGfdNormalTextureSearchOrder[0] = &gGfdFrmTexVramRegions + a;
    gGfdNormalTextureSearchOrder[1] = &gGfdFrmTexVramRegions + b;
    gGfdNormalTextureSearchOrder[2] = &gGfdFrmTexVramRegions + c;
    gGfdNormalTextureSearchOrder[3] = &gGfdFrmTexVramRegions + d;
    gGfdNormalTextureSearchOrder[4] = &gGfdFrmTexVramRegions + e;
}
