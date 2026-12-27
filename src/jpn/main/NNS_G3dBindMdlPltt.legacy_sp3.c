typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern void *NNS_G3dGetResDataByName(void *dict, void *name);
extern void bindMdlPltt_Internal_(void *hdr, void *blk, void *ctx, void *found);

int NNS_G3dBindMdlPltt(char *a, char *ctx) {
    char *hdr = a + *(u32 *)(a + 8);
    char *blk = hdr + *(u16 *)(hdr + 2);
    u32 i;
    int ok = 1;

    for (i = 0; i < *(u8 *)(blk + 1); i++) {
        char *t = blk + *(u16 *)(blk + 6);
        void *found = NNS_G3dGetResDataByName(ctx + *(u16 *)(ctx + 0x34), t + *(u16 *)(t + 2) + i *
            16);
        if (found != 0) {
            u16 off = *(u16 *)(blk + 6);
            u16 stride = *(u16 *)(blk + off);
            char *entry = blk + off + 4 + stride * i;

            if (!(*(u8 *)(entry + 3) & 1)) {
                bindMdlPltt_Internal_(hdr, entry, ctx, found);
            }
        } else {
            ok = 0;
        }
    }
    return ok;
}
