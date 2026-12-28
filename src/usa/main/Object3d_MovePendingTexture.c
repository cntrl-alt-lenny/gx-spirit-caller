#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

typedef struct Node_0200fa90 Node_0200fa90;
struct Node_0200fa90 {
    Node_0200fa90 *next, *prev;
    int f8;
    unsigned int key;
};

typedef struct list_node {
    struct list_node *prev, *next;
} list_node_t;

typedef struct Node_0200fc78 Node_0200fc78;
struct Node_0200fc78 {
    Node_0200fc78 *next;
    int f4;
    int f8;
    unsigned int key;
};

typedef struct {
    signed char type;
    char pad[0x17];
    int f18;
} Query_0200fc78;

struct VramBlock;                   /* Node_0200fa74 in game/object3d.h */
extern struct VramBlock *TextureVram_InsertByAddress(struct VramBlock *block,
                                                     struct VramBlock *after);
extern int List_Unlink(list_node_t *node);
extern Node_0200fc78 *TextureVram_FindTextureByAddress(Query_0200fc78 *query);

typedef struct {
    signed char type;
    char pad[7];
    const void *source;
    unsigned int size;
    const void *source2;
    unsigned int size2;
    unsigned int key;
    int unused;
} Entry;

typedef struct {
    char pad0[0x18];
    Entry *entries;
    char pad1c[0x44];
    struct {
        unsigned int active : 1;
        unsigned int disabled : 1;
        unsigned int ready : 1;
        unsigned int rest : 29;
    } flags;
    char pad64[0x18];
    union {
        unsigned int value;
        struct {
            unsigned int low : 26;
            unsigned int pending : 1;
            unsigned int high : 5;
        } bits;
    } status;
    char pad80[0x1dc];
    unsigned int key;
    int index;
    char pad264[0x18];
    int busy;
    int end;
} Object;

extern struct {
    char pad[0xc];
    int count;
    int unused;
    Object *objects;
} gObject3dState;

int Object3d_MovePendingTexture(void) {
    unsigned int key;
    Entry *entry;
    Node_0200fa90 *node;
    Node_0200fa90 *tail;
    Object *object = gObject3dState.objects;
    int i;

    if (!object) {
        return 0;
    }
    for (i = 0; i < gObject3dState.count; i++, object++) {
        if (!object->busy && !object->flags.disabled && object->flags.active &&
            object->flags.ready && object->status.bits.pending) {
            Entry *base = object->entries;

            entry = &base[object->index];
            key = object->key;
            DC_FlushRange(entry->source, entry->size);
            GX_BeginLoadTex();
            GX_LoadTex(entry->source, key, entry->size);
            if (entry->type == 5) {
                GX_LoadTex(entry->source2, (key >> 1) + 0x20000, entry->size2);
            }
            GX_EndLoadTex();
            node = (Node_0200fa90 *)TextureVram_FindTextureByAddress((Query_0200fc78 *)entry);
            node->key = (node->key & 0xfff) | (key << 12);
            entry->key = key;
            if (!node->prev) {
                tail = 0;
            } else {
                tail = node;
                while (tail->prev) {
                    tail = tail->prev;
                }
            }
            List_Unlink((list_node_t *)node);
            TextureVram_InsertByAddress((struct VramBlock *)node, (struct VramBlock *)tail);
            object->status.value &= ~0x4000000;
            return 1;
        }
    }
    return 0;
}
