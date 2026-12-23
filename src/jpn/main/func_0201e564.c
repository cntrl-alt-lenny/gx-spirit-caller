/* func_0201e564: walk the block list of a resource and dispatch each block by tag. */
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

extern int func_0201d724(Ctx *ctx, char *block);
extern int func_0201dde0(Ctx *ctx, Block *block);
extern int func_0201e478(Ctx *ctx, Block *block);
extern void func_02092784(void);

int func_0201e564(Ctx *ctx) {
    Header *header = ctx->header;
    int count = header->count;
    Block *block = (Block *)((char *)header + header->headerSize);
    int i;

    for (i = 0; i < count; i++) {
        switch (block->tag) {
        case 0x544c4150:
            if (ctx->field10 != -1) {
                func_0201d724(ctx, (char *)block);
            }
            break;
        case 0x54444742:
            func_0201dde0(ctx, block);
            break;
        case 0x444a424f:
            func_0201e478(ctx, block);
            break;
        }
        block = (Block *)((char *)block + block->size);
    }
    func_02092784();
    return 0;
}
