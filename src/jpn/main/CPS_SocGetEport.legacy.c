typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Entry {
    u32 active;
    u8 pad04[6];
    u16 id;
} Entry;

typedef struct Node {
    u8 pad00[0x68];
    struct Node *next;
    u8 pad6c[0x38];
    Entry *entry;
} Node;

typedef struct State {
    u8 pad00[8];
    Node *head;
} State;

extern State gOsThreadInfo;
extern u16 gCpsLastLocalPort;

u16 CPS_SocGetEport(void) {
    int found;
    Node *node;
    u16 id;
    Node *head = gOsThreadInfo.head;

    do {
        gCpsLastLocalPort++;
        found = 0;
        if (gCpsLastLocalPort < 0x400 || gCpsLastLocalPort >= 0x1388) {
            gCpsLastLocalPort = 0x400;
        }
        node = head;
        if (node) {
            id = gCpsLastLocalPort;
            do {
                Entry *entry = node->entry;

                if (entry && entry->active && entry->id == id) {
                    found = 1;
                    break;
                }
                node = node->next;
            } while (node);
        }
    } while (found);
    return gCpsLastLocalPort;
}
