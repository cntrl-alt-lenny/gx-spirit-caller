typedef struct {
    char pad[0xc];
    int a;
    short b;
    short pad12;
    unsigned short mode : 4;
    unsigned short flag : 1;
} Sub;

typedef struct {
    int type;
    signed char name[0x20];
    int a, b;
    Sub *sub;
    void (*callback)(int);
    int arg;
    void *data;
} Entry;

typedef struct {
    char pad[0x74];
    short end, start;
} Queue;

extern char gScriptShared[];
extern void Task_Invoke(void *block);

int LoadQueue_AddOrReplace(Entry *entry) {
    char *base = gScriptShared;
    Entry *e;
    int i, found;

    if (!entry->name[0]) {
        return 0;
    }
    if (((Queue *)(base + 0x3400))->start != ((Queue *)(base + 0x3400))->end) {
        i = ((Queue *)(base + 0x3400))->start;
        found = 0;
        while (i != ((Queue *)(base + 0x3400))->end) {
            e = &((Entry *)(base + 0x12b4))[i];
            switch (e->type) {
            case 0:
                found = e->type == entry->type && e->a == entry->a && e->b == entry->b;
                break;
            case 1:
            case 2:
                found = e->type == entry->type && e->sub->mode == entry->sub->mode &&
                    e->sub->a == entry->sub->a && e->sub->b == entry->sub->b &&
                    e->sub->flag == entry->sub->flag;
                break;
            }
            if (found) {
                if (e->data) {
                    Task_Invoke(e->data);
                }
                *e = *entry;
                return 1;
            }
            i++;
            if (i >= 0x90) {
                i = 0;
            }
        }
    }
    if (((Queue *)(base + 0x3400))->end == ((Queue *)(base + 0x3400))->start - 1 ||
        (((Queue *)(base + 0x3400))->end == 0x8f && ((Queue *)(base + 0x3400))->start == 0)) {
        return 0;
    }
    e = &((Entry *)(base + 0x12b4))[((Queue *)(base + 0x3400))->end];
    *e = *entry;
    ((Queue *)(base + 0x3400))->end++;
    if (((Queue *)(base + 0x3400))->end >= 0x90) {
        ((Queue *)(base + 0x3400))->end = 0;
    }
    return 1;
}
