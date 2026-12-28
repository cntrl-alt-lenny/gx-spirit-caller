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
extern int gSndCaptureThreadCreated;
extern int gSndCaptureMessageIndex;
extern char gSndCaptureMessageQueue[];
extern Entry gSndCaptureMessages[];

void AlarmCallback_capture(void *arg) {
    Context *p = arg;
    char *first;
    char *second;
    int size = p->size;
    int offset = size * p->index;

    first = p->first + offset;
    second = p->second + offset;
    if (gSndCaptureThreadCreated) {
        Entry *entry = &gSndCaptureMessages[gSndCaptureMessageIndex];

        entry->owner = p;
        entry->size = size;
        entry->offset = offset;
        entry->first = first;
        entry->second = second;
        OS_SendMessage(gSndCaptureMessageQueue, entry, 0);
        if (++gSndCaptureMessageIndex >= 8) {
            gSndCaptureMessageIndex = 0;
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
