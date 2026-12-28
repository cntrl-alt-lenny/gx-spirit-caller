/* SND_DestroyWaveArc: walks the linked list at obj->f_18, clearing each
 * node's first two fields and handing it to DC_StoreRange(node, 8)
 * before advancing (next is saved before the node is cleared).
 */
#include <nitro/os_cache.h>

extern void Snd_LockMutex(void);
extern void Snd_UnlockMutex(void);

typedef struct func_02096060_Node {
    int f_0;
    struct func_02096060_Node *next;
} func_02096060_Node;

typedef struct {
    unsigned char pad[0x18];
    func_02096060_Node *head;
} func_02096060_Obj;

void SND_DestroyWaveArc(func_02096060_Obj *obj) {
    func_02096060_Node *node;

    Snd_LockMutex();
    node = obj->head;

    if (node != 0) {
        do {
            func_02096060_Node *next = node->next;
            node->f_0 = 0;
            node->next = 0;
            DC_StoreRange(node, 8);
            node = next;
        } while (node != 0);
    }

    Snd_UnlockMutex();
}
