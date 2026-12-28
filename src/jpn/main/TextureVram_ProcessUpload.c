#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

typedef unsigned int u32;
typedef struct Node Node;
typedef struct Node_0200fb18 Node_0200fb18;
typedef struct Node_0200fd1c Node_0200fd1c;
typedef struct {
    signed char type;
    char pad[7];
    int f8;
} Query_0200fb18;

typedef struct {
    int f0, f4, f8;
} Query_0200fd1c;

typedef struct {
    signed char type;
    char pad[11];
    u32 size;
} Query;

typedef struct {
    char pad[0x18];
    u32 addr;
    char pad2[4];
} Item;

typedef struct Context {
    char pad[0x18];
    Item *items;
    Query_0200fd1c *others;
    char pad2[0x40];
    u32 unused : 1;
    u32 active : 1;
    u32 mid : 23;
    u32 refs : 5;
    u32 upper : 2;
    char pad3[0x18];
    u32 low : 26;
    u32 cached : 1;
    u32 cached2 : 1;
    u32 high : 4;
    char pad4[0x1dc];
    u32 addr;
    int index;
    u32 addr2;
    int index2;
} Context;

typedef struct {
    void *item;
    int kind;
    Context *ctx;
    u32 skip : 1;
    u32 offset : 22;
    u32 middle : 6;
    u32 clear : 1;
    u32 mode : 1;
    u32 alloc : 1;
    const void *source;
    u32 size;
} Entry;

typedef struct {
    char pad[0x40];
    unsigned short head, tail, count;
} Queue;

typedef struct {
    char pad[0x1940];
    union {
        Entry entries[256];
        struct {
            char pad[0x17c0];
            Queue q;
        } ring;
    } u;
} Globals;

extern Globals gTextureVram;
extern Queue data_0218fbe8;
extern Node_0200fb18 *TextureVram_FindReusableTexture(Query_0200fb18 *query);
extern Node_0200fd1c *TextureVram_FindReusablePalette(Query_0200fd1c *query);
extern int TextureVram_AcquireBlock(void *arg, Node *node, int kind, int locked, int skip);
extern u32 TextureVram_FindTextureSpace(Query *q);
extern u32 TextureVram_FindPaletteSpace(Query_0200fd1c *q);
extern void TextureVram_FatalErrorStub(void);

int TextureVram_ProcessUpload(void) {
    Globals *g = &gTextureVram;
    Entry *e;

    if (data_0218fbe8.count == 0) {
        return 0;
    }
    if (g->u.ring.q.tail == g->u.ring.q.head) {
        return 0;
    }
    e = &g->u.entries[g->u.ring.q.head];
    if (e->ctx != 0) {
        switch (e->kind) {
            case 0: {
                Item *item = e->item;

                if (!e->skip) {
                    Node_0200fb18 *n = TextureVram_FindReusableTexture((Query_0200fb18 *)item);

                    if (n != 0) {
                        if (e->alloc) {
                            if (!TextureVram_AcquireBlock(item, (Node *)n, 0, 0, 0)) {
                                return 0;
                            }
                        }
                        break;
                    } else {
                        u32 addr;
                        Context *ctx = e->ctx;

                        if (ctx->cached && ctx->index == item - ctx->items) {
                            addr = ctx->addr;
                            if (e->clear) {
                                ctx->cached = 0;
                            }
                        } else {
                            addr = TextureVram_FindTextureSpace((Query *)item);
                        }
                        if (addr == 0x80000) {
                            TextureVram_FatalErrorStub();
                            for (;;) {
                            }
                        }
                        item->addr = addr;
                        if (e->alloc) {
                            if (!TextureVram_AcquireBlock(item, 0, 0, 0, 0)) {
                                return 0;
                            }
                        }
                    }
                }
                DC_FlushRange(e->source, e->size);
                GX_BeginLoadTex();
                if (e->mode) {
                    if (item->addr < 0x20000) {
                        GX_LoadTex(e->source, (item->addr >> 1) + 0x20000, e->size);
                    } else {
                        GX_LoadTex(e->source, ((item->addr - 0x40000) >> 1) + 0x30000, e->size);
                    }
                } else {
                    GX_LoadTex(e->source, item->addr + e->offset, e->size);
                }
                GX_EndLoadTex();
                break;
            }
            case 1: {
                Query_0200fd1c *item = e->item;

                if (!e->skip) {
                    Node_0200fd1c *n = TextureVram_FindReusablePalette(item);

                    if (n != 0) {
                        if (e->alloc) {
                            if (!TextureVram_AcquireBlock(item, (Node *)n, 1, 0, 0)) {
                                return 0;
                            }
                        }
                        break;
                    } else {
                        u32 addr;
                        Context *ctx = e->ctx;

                        if (ctx->cached2 && ctx->index2 == item - ctx->others) {
                            addr = ctx->addr2;
                            if (e->clear) {
                                ctx->cached2 = 0;
                            }
                        } else {
                            addr = TextureVram_FindPaletteSpace(item);
                        }
                        if (addr == 0x80000) {
                            TextureVram_FatalErrorStub();
                            for (;;) {
                            }
                        }
                        item->f8 = addr;
                        if (e->alloc) {
                            if (!TextureVram_AcquireBlock(item, 0, 1, 0, 0)) {
                                return 0;
                            }
                        }
                    }
                }
                DC_FlushRange(e->source, e->size);
                GX_BeginLoadTexPltt();
                GX_LoadTexPltt(e->source, item->f8 + e->offset, e->size);
                GX_EndLoadTexPltt();
                break;
            }
        default:
            return 0;
        }
    }
    g->u.ring.q.count--;
    if (e->ctx != 0) {
        e->ctx->refs--;
        if (e->ctx->refs == 0) {
            e->ctx->active = 0;
        }
    }
    g->u.ring.q.head++;
    if (g->u.ring.q.head >= 0x100) {
        g->u.ring.q.head = 0;
    }
    return 1;
}
