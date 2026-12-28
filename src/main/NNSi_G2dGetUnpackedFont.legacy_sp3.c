#include <nnsys/g2d_load.h>

typedef unsigned short u16;
typedef unsigned int u32;
#include "game/text_canvas.h"
struct G2dBinaryFile {
    u32 tag;
    u16 endian;
    u16 version;
    char pad[4];
    u16 blockOff;
    u16 blockCount;
};
extern void NNSi_G2dUnpackNFT(struct G2dBinaryFile *f);
extern void OS_HaltForever(void);

static inline int signature(struct G2dBinaryFile *f) {
    if (f != 0 && f->tag == 0x4e465452) {
        return 1;
    }
    return 0;
}

static inline int version(struct G2dBinaryFile *f, unsigned int v) {
    if (f != 0 && f->version >= v) {
        return 1;
    }
    return 0;
}

static inline int checkSignature(struct G2dBinaryFile *f) {
    return signature(f) != 0;
}

static inline int valid(struct G2dBinaryFile *f, unsigned int v) {
    if (f != 0) {
        return signature(f) && version(f, v);
    }
    return 0;
}

int NNSi_G2dGetUnpackedFont(struct G2dBinaryFile *f, G2dFontInfo **out) {
    int old;
    void *block;

    if (valid(f, 0x100)) {
        old = 0;
    } else if (valid(f, 1)) {
        old = 1;
    } else {
        OS_HaltForever();
    }
    NNSi_G2dUnpackNFT(f);
    block = NNS_G2dFindBinaryBlock(f, 0x46494e46);
    if (block == 0) {
        *out = 0;
        return 0;
    }
    *out = (G2dFontInfo *)((char *)block + 8);
    if (old) {
        (*out)->current = (*out)->old;
        (*out)->old = 0;
    }
    return old + 1;
}
