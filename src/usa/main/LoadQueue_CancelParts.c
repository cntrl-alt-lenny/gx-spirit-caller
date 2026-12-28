typedef struct {
    char pad[0xc];
    int a;
    short b;
} Sub;

typedef struct {
    int type;
    char pad[0x20];
    int a, b;
    Sub *sub;
    int c;
    void *d;
    int tail;
} Entry;

/* As in game/script_objects.h. */
typedef struct ScriptLoadCancel {
    int match;
    void *owner;
    int parts;
} ScriptLoadCancel;

typedef struct {
    char pad0[0x12b4];
    Entry entries[0x90];
    short end, start;
} Block;

extern Block gScriptShared;

int LoadQueue_CancelParts(ScriptLoadCancel *cancel) {
    Block *block = &gScriptShared;
    int i;
    Entry *e;
    int kind;
    int end;
    int found;

    if (gScriptShared.start != gScriptShared.end) {
        i = block->start;
        end = block->end;
        if (i != end) {
            kind = cancel->match;
            do {
                e = &block->entries[i];
                found = 0;
                switch (kind) {
                case 0:
                    if (e->d == cancel->owner) {
                        found = 1;
                    }
                    break;
                }
                if (found) {
                    switch (e->type) {
                    case 0:
                        switch (cancel->parts) {
                        case 0:
                            e->a = -1;
                            e->b = -1;
                            e->c = 0;
                            e->d = 0;
                            break;
                        case 1:
                            e->a = -1;
                            break;
                        case 2:
                            e->b = -1;
                            break;
                        case 3:
                            e->c = 0;
                            e->d = 0;
                            break;
                        }
                        break;
                    case 1:
                    case 2:
                        switch (cancel->parts) {
                        case 0:
                            e->sub->a = -1;
                            e->sub->b = -1;
                            e->c = 0;
                            e->d = 0;
                            break;
                        case 1:
                            e->sub->a = -1;
                            break;
                        case 2:
                            e->sub->b = -1;
                            break;
                        case 3:
                            e->c = 0;
                            e->d = 0;
                            break;
                        }
                        break;
                    }
                    return 1;
                }
                i++;
                if (i >= 0x90) {
                    i = 0;
                }
            } while (i != end);
        }
    }
    return 0;
}
