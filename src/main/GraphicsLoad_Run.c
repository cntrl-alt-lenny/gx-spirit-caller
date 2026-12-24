/* GraphicsLoad_Run: walk the block list of a resource and dispatch each block by tag. */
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

extern int GraphicsLoad_LoadPalette(Ctx *ctx, char *block);
extern int GraphicsLoad_LoadBackground(Ctx *ctx, Block *block);
extern int GraphicsLoad_LoadSprites(Ctx *ctx, Block *block);
extern void DC_StoreAll(void);

int GraphicsLoad_Run(Ctx *ctx) {
    Header *header = ctx->header;
    int count = header->count;
    Block *block = (Block *)((char *)header + header->headerSize);
    int i;

    for (i = 0; i < count; i++) {
        switch (block->tag) {
        case 0x544c4150:
            if (ctx->field10 != -1) {
                GraphicsLoad_LoadPalette(ctx, (char *)block);
            }
            break;
        case 0x54444742:
            GraphicsLoad_LoadBackground(ctx, block);
            break;
        case 0x444a424f:
            GraphicsLoad_LoadSprites(ctx, block);
            break;
        }
        block = (Block *)((char *)block + block->size);
    }
    DC_StoreAll();
    return 0;
}
