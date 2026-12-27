#include <nitro/fs_inner.h>

typedef struct Node Node;
typedef struct Context Context;
struct Node {
    Node *prev, *next;
    Context *ctx;
    unsigned flags;
    int type, result;
    int queue[2];
    int f20, f24;
    int end, pos;
    int buffer, requested, count;
};

typedef struct {
    char pad[0xc];
    unsigned int flags;
    char pad2[4];
    int f14;
    int queue[2];
} Dev;

extern int FS_WaitAsync(Dev *dev);

int FSi_ReadFileCore(Node *self, int buffer, int size, int async) {
    int old = self->pos;
    int requested = size;

    if (size > self->end - old) {
        size = self->end - old;
    }
    if (size < 0) {
        size = 0;
    }
    self->buffer = buffer;
    self->requested = requested;
    self->count = size;
    if (async == 0) {
        self->flags |= 4;
    }
    FSi_SendCommand(self, 0);
    if (async == 0) {
        if (FS_WaitAsync((Dev *)self) != 0) {
            size = self->pos - old;
        } else {
            size = -1;
        }
    }
    return size;
}
