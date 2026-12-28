#include <nitro/g3.h>

typedef unsigned int u32;
struct Object3d;
struct M {
    int v[16];
};

typedef struct {
    u32 *words;
    u32 size;
} List;

typedef struct {
    char pad[0x41];
    signed char cb1, cb2, visible;
    short count, start;
    char tail[0x20];
} Node;

typedef struct {
    int count;
    int pad;
    unsigned char *values;
} Track;

typedef struct {
    int count;
    Track **tracks;
} Anim;

typedef struct {
    int pad;
    signed int frame : 10;
    signed int rest : 22;
} State;

typedef struct Obj {
    void *p0;
    List *lists;
    Node *nodes;
    void *p0c;
    char *matrices;
    signed char *indices;
    char pad18[0x3c];
    void (*callback)(struct Object3d *, int);
    char pad58[8];
    unsigned int low60 : 4;
    unsigned int flag60 : 1;
    unsigned int high60 : 27;
    char pad64[8];
    u32 mask;
    char pad70[12];
    unsigned int low7c : 30;
    unsigned int flag7c : 1;
    unsigned int high7c : 1;
    char pad80[0x24];
    Anim *anim;
    State *states;
    char padac[0x1d4];
    struct M * *transforms;
} Obj;

extern int Object3d_ApplyMaterial(Obj *object, int materialIndex);
extern void G3d_LoadTextureMatrix(struct M * m);
extern void MI_SendGXCommand(u32 dmaNo, void *src, u32 size);
extern signed char gObject3dCommandParamCounts[];
extern u32 gGxDmaChannel;
extern unsigned short gObject3dState[];

void Object3d_DrawNode(struct Object3d *object, int idx) {
    Obj *obj = (Obj *)object; /* the members this file reads */
    Node *node;
    int visible;
    int pos, next, i;
    int listidx;

    if (!obj) {
        return;
    }
    node = &obj->nodes[idx];
    if (!node) {
        return;
    }
    visible = node->visible;
    if (obj->flag60) {
        visible = 1;
        if (!(obj->mask & (1 << idx))) {
            visible = 0;
        }
    }
    if (obj->anim) {
        Track *track = obj->anim->tracks[idx];
        State *state = &obj->states[idx];

        if (track->count) {
            visible = track->values[state->frame];
        }
    }
    if (node->count > 0 && visible) {
        pos = node->start;
        i = 0;
        next = pos + 1;
        for (; i < node->count; i++, pos += 2, next += 2) {
            if (Object3d_ApplyMaterial(obj, obj->indices[pos])) {
                listidx = obj->indices[next];
                if (obj->flag7c) {
                    u32 *words;
                    int j;
                    int count = obj->lists[listidx].size >> 2;
                    unsigned short color = gObject3dState[2];

                    words = obj->lists[listidx].words;
                    j = 0;
                    for (; j < count;) {
                        int cmd = words[j];
                        int n = gObject3dCommandParamCounts[cmd];

                        if (cmd == 0x30) {
                            words[j + 1] = (unsigned short)words[j + 1] | (color << 16);
                        }
                        j += n + 1;
                    }
                }
                if (obj->transforms && obj->transforms[obj->indices[pos]]) {
                    G3d_LoadTextureMatrix(obj->transforms[obj->indices[pos]]);
                    *(volatile u32 *)0x04000440 = 2;
                }
                if (!obj->matrices) {
                    MI_SendGXCommand(gGxDmaChannel, obj->lists[listidx].words,
                        obj->lists[listidx].size);
                } else {
                    u32 *words;
                    int k;
                    int count = obj->lists[listidx].size >> 2;
                    int j = 0;

                    words = obj->lists[listidx].words;
                    for (; j < count;) {
                        int cmd = words[j];

                        if (cmd == 0x14) {
                            k = words[j + 1];
                            *(volatile u32 *)0x04000440 = 2;
                            G3_LoadMtx43(obj->matrices + (k * 2 + 1) * 0x30);
                            *(volatile u32 *)0x04000440 = 1;
                            G3_LoadMtx43(obj->matrices + k * 0x60);
                            j += gObject3dCommandParamCounts[cmd] + 1;
                        } else {
                            k = j;
                            for (; k < count;) {
                                int c = words[k];
                                int n = gObject3dCommandParamCounts[c];

                                if (c == 0x14) {
                                    break;
                                }
                                k += n + 1;
                            }
                            MI_SendGXCommand(gGxDmaChannel, &words[j], (k - j) * 4);
                            j = k;
                        }
                    }
                }
                *(volatile u32 *)0x04000480 = 0x7fff;
            }
        }
    }
    if (node->cb1 != -1) {
        obj->callback(object, node->cb1);
    }
    if (node->cb2 != -1) {
        obj->callback(object, node->cb2);
    }
}
