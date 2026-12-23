/* func_0203cd38: create the wireless access point search. Allocates its five
 * blocks through the caller's functions, clears them, copies the settings and
 * starts the wireless manager. Returns 1, or 0 when that did not start. */
typedef int (*AllocFn)(int block, int size);
typedef void (*FreeFn)(int block, void *p, int size);

/* The caller's settings. */
typedef struct {
    AllocFn alloc;
    FreeFn free;
    unsigned char dmaNumber;
    unsigned char mode;
    unsigned char unkA;
    unsigned char unkB;
} Settings;

typedef struct {
    AllocFn alloc;
    FreeFn free;
    unsigned char allocated;        /* one bit for each block */
    unsigned char unk9;
    unsigned char padA[12];
    unsigned char unk16;
    unsigned char pad17;
} Context;

typedef struct {
    unsigned char pad0[0xd0a];
    unsigned char dmaNumber;
    unsigned char mode : 2;
    unsigned char modeRest : 6;
    unsigned char unkC : 4;
    unsigned char unkC4 : 2;
    unsigned char unkCRest : 2;
    unsigned char padD[0xb];
} Search;

typedef struct {
    AllocFn alloc;
    FreeFn free;
    int unk8;
} Callbacks;

extern Search *data_0219d9b8;
extern void *data_0219d9bc;         /* the wireless manager's work memory */
extern void *data_0219d9c0;
extern Callbacks *data_0219d9c4;
extern Context *data_0219d9c8;

/* Hand-written assembly that takes these three arguments. */
extern void Fill32(int value, void *dest, int size);
extern void func_0203c968(void);                    /* frees the blocks */
extern int func_0203cac0(int block, int size);      /* allocates one */
extern int func_020446f0(int search);
extern int func_0207c280(void *buffer, unsigned int size);

int func_0203cd38(Settings *settings, int unused) {
    Context *ctx;
    Search *search;
    Callbacks *callbacks;
    int result;

    data_0219d9c8 = (Context *)settings->alloc(1, 0x18);
    Fill32(0, data_0219d9c8, 0x18);
    ctx = data_0219d9c8;
    ctx->alloc = settings->alloc;
    ctx->free = settings->free;
    ctx->unk9 = 1;
    ctx->unk16 = 1;
    ctx->allocated = 1;

    data_0219d9b8 = (Search *)func_0203cac0(0x10, 0xd18);
    data_0219d9bc = (void *)func_0203cac0(2, 0x2300);
    data_0219d9c0 = (void *)func_0203cac0(4, 0x58);
    data_0219d9c4 = (Callbacks *)func_0203cac0(8, 0xc);
    Fill32(0, data_0219d9b8, 0xd18);
    Fill32(0, data_0219d9bc, 0x2300);
    Fill32(0, data_0219d9c0, 0x58);
    Fill32(0, data_0219d9c4, 0xc);

    search = data_0219d9b8;
    search->dmaNumber = settings->dmaNumber;
    search->mode = settings->mode;
    callbacks = data_0219d9c4;
    callbacks->alloc = settings->alloc;
    callbacks->free = settings->free;
    callbacks->unk8 = 0;
    search->unkC = settings->unkA;
    search->unkC4 = settings->unkB;
    func_020446f0((int)search);

    result = func_0207c280(data_0219d9bc, 0x2300);
    if (result == 1 || result >= 4) {
        func_0203c968();
        return 0;
    }
    return 1;
}
