/* func_020830ac: scene command that blends several joint matrices into one
 * (position 4x3 and normal 3x3), each with its own weight, and loads the
 * result into the geometry engine. The products of joint matrix and inverse
 * bind matrix are cached per joint, with one "already computed" bit each. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef long long s64;

typedef struct {
    s32 m[4][4];
} Mtx44;

typedef struct {
    s32 m[4][3];
} Mtx43;

typedef struct {
    s32 m[3][3];
} Mtx33;

/* One cache record is a Mtx44 followed by a Mtx33 (0x64 bytes, 64 records from
 * data_021a2f20 to data_021a4820). data_021a2f60 is the Mtx33 of record 0, so
 * indexing it walks the same records from there. */
typedef struct {
    Mtx44 pos;
    Mtx33 nrm;
} CachedMtx;

typedef struct {
    Mtx33 nrm;
    Mtx44 nextPos;
} CachedNrm;

typedef struct {
    Mtx43 invPos;
    Mtx33 invNrm;
} EnvelopeMtx;

struct Resource {
    char pad[0x10];
    int offset;
};

struct Link {
    int pad;
    struct Resource *resource;
};

struct Context {
    u8 *pc;
    struct Link *link;
    char pad[0xc4];
    u32 cached[2];
};

extern CachedMtx data_021a2f20[];
extern CachedNrm data_021a2f60[];

extern void func_02084fe0(void);
extern int func_0208e3e8(int x);
extern int func_0208e404(int x);
extern void func_0208e420(void *m);
extern int func_0208e61c(int *out);
extern int func_0208e664(int *out);
extern void func_02094504(int value, void *dst, int size);

#define REG_MTX_MODE (*(volatile u32 *)0x04000440)
#define REG_MTX_STORE (*(volatile u32 *)0x0400044c)
#define REG_MTX_RESTORE (*(volatile u32 *)0x04000450)
#define REG_MTX_IDENTITY (*(volatile u32 *)0x04000454)

static inline int isBitSet(const u32 *bits, u32 n) {
    return bits[n >> 5] & (1 << (n & 31));
}

static inline void setBit(u32 *bits, u32 n) {
    bits[n >> 5] |= 1 << (n & 31);
}

static inline void addNormal(Mtx33 *sum, const Mtx33 *src, s64 weight) {
    sum->m[0][0] += (weight * src->m[0][0]) >> 12;
    sum->m[0][1] += (weight * src->m[0][1]) >> 12;
    sum->m[0][2] += (weight * src->m[0][2]) >> 12;
    sum->m[1][0] += (weight * src->m[1][0]) >> 12;
    sum->m[1][1] += (weight * src->m[1][1]) >> 12;
    sum->m[1][2] += (weight * src->m[1][2]) >> 12;
    sum->m[2][0] += (weight * src->m[2][0]) >> 12;
    sum->m[2][1] += (weight * src->m[2][1]) >> 12;
    sum->m[2][2] += (weight * src->m[2][2]) >> 12;
}

void func_020830ac(struct Context *ctx) {
    struct Resource *res = ctx->link->resource;
    u8 *pc = ctx->pc;
    EnvelopeMtx *envelope = (EnvelopeMtx *)((u8 *)res + res->offset);
    u32 count = pc[2];
    s64 weight = 0;
    u8 *entry = pc + 3;
    struct {
        Mtx43 pos;
        Mtx33 nrm;
    } sum;
    u32 i;
    Mtx44 *mtx;
    Mtx33 *nrm;

    func_02094504(0, &sum, sizeof(sum));
    func_02084fe0();
    REG_MTX_MODE = 0;
    REG_MTX_STORE = 1;
    REG_MTX_IDENTITY = 0;
    REG_MTX_MODE = 2;

    for (i = 0; i < count; i++) {
        u32 id = entry[1];
        int cached = isBitSet(ctx->cached, id);

        mtx = &data_021a2f20[id].pos;
        if (!cached) {
            setBit(ctx->cached, id);
            REG_MTX_RESTORE = entry[0];
            REG_MTX_MODE = 1;
            func_0208e404((int)&envelope[id].invPos);
        }
        /* The normal matrix of the previous joint is ready by now. */
        if (i != 0) addNormal(&sum.nrm, nrm, weight);
        if (!cached) {
            while (func_0208e664(&mtx->m[0][0]) != 0) {}
            REG_MTX_MODE = 2;
            func_0208e3e8((int)&envelope[id].invNrm);
        }
        weight = entry[2] << 4;
        sum.pos.m[0][0] += (weight * mtx->m[0][0]) >> 12;
        sum.pos.m[0][1] += (weight * mtx->m[0][1]) >> 12;
        sum.pos.m[0][2] += (weight * mtx->m[0][2]) >> 12;
        sum.pos.m[1][0] += (weight * mtx->m[1][0]) >> 12;
        sum.pos.m[1][1] += (weight * mtx->m[1][1]) >> 12;
        sum.pos.m[1][2] += (weight * mtx->m[1][2]) >> 12;
        sum.pos.m[2][0] += (weight * mtx->m[2][0]) >> 12;
        sum.pos.m[2][1] += (weight * mtx->m[2][1]) >> 12;
        sum.pos.m[2][2] += (weight * mtx->m[2][2]) >> 12;
        sum.pos.m[3][0] += (weight * mtx->m[3][0]) >> 12;
        sum.pos.m[3][1] += (weight * mtx->m[3][1]) >> 12;
        sum.pos.m[3][2] += (weight * mtx->m[3][2]) >> 12;
        nrm = &data_021a2f60[id].nrm;
        entry += 3;
        if (!cached) {
            while (func_0208e61c(&nrm->m[0][0]) != 0) {}
        }
    }
    addNormal(&sum.nrm, nrm, weight);

    func_0208e420(&sum.nrm);
    REG_MTX_MODE = 1;
    func_0208e420(&sum.pos);
    REG_MTX_MODE = 0;
    REG_MTX_RESTORE = 1;
    REG_MTX_MODE = 2;
    REG_MTX_STORE = ctx->pc[1];
    ctx->pc += (ctx->pc[2] + 1) * 3;
}
