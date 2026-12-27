#include <nitro/os_cache.h>
#include <nitro/os_sync.h>

typedef struct Context Context;
typedef struct {
    Context *owner;
    int size;
    int offset;
    char *first;
    char *second;
} Entry;
struct Context {
    int pad0[2];
    int arg;
    char *first;
    char *second;
    int pad14;
    int size;
    int index;
    int pad20[4];
    int count;
    void (*callback)(char *, char *, int, int, int);
    int extra;
};
extern int data_021a5124;
extern int data_021a5128;
extern char data_021a512c[];
extern Entry data_021a51c0[];

void AlarmCallback_capture(void *arg) {
    Context *p = arg;
    char *first;
    char *second;
    int size = p->size;
    int offset = size * p->index;

    first = p->first + offset;
    second = p->second + offset;
    if (data_021a5124) {
        Entry *entry = &data_021a51c0[data_021a5128];

        entry->owner = p;
        entry->size = size;
        entry->offset = offset;
        entry->first = first;
        entry->second = second;
        OS_SendMessage(data_021a512c, entry, 0);
        if (++data_021a5128 >= 8) {
            data_021a5128 = 0;
        }
    } else {
        DC_InvalidateRange(first, size);
        DC_InvalidateRange(second, size);
        p->callback(first, second, size, p->arg, p->extra);
    }
    p->index++;
    if (p->index >= p->count) {
        p->index = 0;
    }
}
