#include <nitro/fs_inner.h>
#include "../game/file_system.h"

typedef FSArchive Node;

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

extern FSArchive *FS_FindArchive(const char *name, int length);
extern Path gFsCurrentDir;

static inline int has_flag(Node *node) {
    return (node->flags & 2) ? 1 : 0;
}

int FSi_FindPath(FsFile *file, const unsigned char *name, void *fileId, FsDirPosition *dir) {
    Context *ctx = (Context *)file;
    Path path;
    int i;
    Node *node;

    if (*name == '/' || *name == '\\') {
        path.node = gFsCurrentDir.node;
        path.a = 0;
        path.c = 0;
        path.b = 0;
        name++;
    } else {
        path = gFsCurrentDir;
        for (i = 0; i <= 3; i++) {
            if (name[i] == 0 || name[i] == '/' || name[i] == '\\') {
                break;
            }
            if (name[i] == ':') {
                node = FS_FindArchive((const char *)name, i);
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
    if (dir != 0) {
        ctx->mode = 1;
        ctx->value = (int)dir;
    } else {
        ctx->mode = 0;
        ctx->value = (int)fileId;
    }
    return FSi_SendCommand(file, 4);
}
