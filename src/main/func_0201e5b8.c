/* func_0201e5b8: walk the block list of a resource and dispatch each block by tag. */
typedef struct {
    char pad0[0xc];
    unsigned short headerSize;
    unsigned short count;
} Header;

typedef struct {
    unsigned int tag;
    int size;
} Block;

typedef struct {
    Header *header;
    char pad4[0xc];
    short field10;
} Ctx;

extern int func_0201d778(Ctx *ctx, char *block);
extern int func_0201de34(Ctx *ctx, Block *block);
extern int func_0201e4cc(Ctx *ctx, Block *block);
extern void func_0209286c(void);

int func_0201e5b8(Ctx *ctx) {
    Header *header = ctx->header;
    int count = header->count;
    Block *block = (Block *)((char *)header + header->headerSize);
    int i;

    for (i = 0; i < count; i++) {
        switch (block->tag) {
        case 0x544c4150:
            if (ctx->field10 != -1) {
                func_0201d778(ctx, (char *)block);
            }
            break;
        case 0x54444742:
            func_0201de34(ctx, block);
            break;
        case 0x444a424f:
            func_0201e4cc(ctx, block);
            break;
        }
        block = (Block *)((char *)block + block->size);
    }
    func_0209286c();
    return 0;
}
