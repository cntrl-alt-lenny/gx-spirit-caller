#include <nitro/fs_inner.h>

typedef struct Node {
    int key;
    struct Node *next;
    int pad[5];
    unsigned flags;
} Node;

typedef struct Path {
    Node *node;
    unsigned short a, b;
    int c;
} Path;

typedef struct Context {
    int pad[2];
    Node *node;
    int pad2[9];
    Path path;
    const unsigned char *name;
    int mode;
    int value;
} Context;

extern Node *FS_FindArchive(const unsigned char *name, int length);
extern Path data_021a830c;

static inline int has_flag(Node *node) {
    return (node->flags & 2) ? 1 : 0;
}

int FSi_FindPath(Context *ctx, const unsigned char *name, int a2, int out) {
    Path path;
    int i;
    Node *node;

    if (*name == '/' || *name == '\\') {
        path.node = data_021a830c.node;
        path.a = 0;
        path.c = 0;
        path.b = 0;
        name++;
    } else {
        path = data_021a830c;
        for (i = 0; i <= 3; i++) {
            if (name[i] == 0 || name[i] == '/' || name[i] == '\\') {
                break;
            }
            if (name[i] == ':') {
                node = FS_FindArchive(name, i);
                if (node == 0) {
                    return 0;
                }
                if (has_flag(node) == 0) {
                    return 0;
                }
                path.node = node;
                path.c = 0;
                path.b = 0;
                path.a = 0;
                name += i + 1;
                if (*name == '/' || *name == '\\') {
                    name++;
                }
                break;
            }
        }
    }
    ctx->node = path.node;
    ctx->name = name;
    ctx->path = path;
    if (out != 0) {
        ctx->mode = 1;
        ctx->value = out;
    } else {
        ctx->mode = 0;
        ctx->value = a2;
    }
    return FSi_SendCommand(ctx, 4);
}
