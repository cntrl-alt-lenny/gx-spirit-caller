typedef struct Node_0200fb18 Node_0200fb18;
typedef struct Node_0200fd1c Node_0200fd1c;
typedef struct {
    signed char type;
    char pad[7];
    int f8;
} Query_0200fb18;

typedef struct {
    int f0;
    int f4;
    int f8;
} Query_0200fd1c;

typedef struct {
    Query_0200fb18 q;
    char pad[20];
} Item;

typedef struct {
    char pad[0x18];
    Item *items;
    Query_0200fd1c *items2;
    int pad20;
    int count;
    int count2;
    char pad2[0x240];
    int mask;
    int mask2;
} Arg;

struct Object3d;
extern Node_0200fb18 *TextureVram_FindReusableTexture(Query_0200fb18 *query);
extern Node_0200fd1c *TextureVram_FindReusablePalette(Query_0200fd1c *query);
extern int TextureVram_AcquireBlock(void *item, void *node, int kind, int locked, int skip);
extern int TextureVram_QueueUpload(void *item, Arg *arg, int kind, int flag);

int Object3d_PrepareTextures(struct Object3d *object) {
    Arg *arg = (Arg *)object; /* the members this file reads */
    int i;
    Item *item;

    if (arg == 0) {
        return 0;
    }
    item = arg->items;
    if (item == 0) {
        return 0;
    }
    for (i = 0; i < arg->count; i++, item++) {
        if (item->q.f8 != 0 && !(arg->mask & (1 << i))) {
            Node_0200fb18 *n = TextureVram_FindReusableTexture(&item->q);

            if (n != 0) {
                if (!TextureVram_AcquireBlock(item, n, 0, 0, 0)) {
                    return 0;
                }
            } else {
                if (!TextureVram_QueueUpload(item, arg, 0, 0)) {
                    return 0;
                }
            }
        }
    }
    {
        Query_0200fd1c *item2 = arg->items2;

        if (item2 != 0) {
            int j;

            for (j = 0; j < arg->count2; j++, item2++) {
                if (item2->f0 != 0 && !(arg->mask2 & (1 << j))) {
                    Node_0200fd1c *n = TextureVram_FindReusablePalette(item2);

                    if (n != 0) {
                        if (!TextureVram_AcquireBlock(item2, n, 1, 0, 0)) {
                            return 0;
                        }
                    } else {
                        if (!TextureVram_QueueUpload(item2, arg, 1, 0)) {
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return 1;
}
