#include <nitro/os_cache.h>

extern void Snd_UnlockMutex(void);
extern void Snd_LockMutex(void);

typedef struct Node {
    int f0;
    struct Node *next;
    char pad[0x10];
    struct Node *link;
} Node;

typedef struct {
    Node *head;
    Node *tail;
} Slot;

typedef struct {
    char pad[0x18];
    Slot slot[4];
} Obj;

void SND_DestroyBank(Obj *o) {
    int i;
    Slot *slot;
    Node *head;
    Node *n;

    Snd_LockMutex();
    slot = &o->slot[0];
    for (i = 0; i < 4; i++, slot++) {
        head = o->slot[i].head;
        if (head != 0) {
            n = head->link;
            if ((Node *)slot == n) {
                head->link = o->slot[i].tail;
                DC_StoreRange(head, 0x3c);
            } else {
                if (n != 0) {
                    do {
                        Node *nx = n->next;

                        if ((Node *)slot == nx) {
                            break;
                        }
                        n = nx;
                    } while (n != 0);
                }
                n->next = o->slot[i].tail;
                DC_StoreRange(n, 8);
            }
        }
    }
    Snd_UnlockMutex();
}
