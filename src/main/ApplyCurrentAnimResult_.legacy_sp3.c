typedef struct {
    int field0;
    int field4;
    int field8;
    char pad[6];
    unsigned short field12;
} T_0207f8d8;

typedef struct {
    int field0;
    char pad[12];
    unsigned short field10;
    unsigned short field12;
} T_0207f8f8;

typedef struct {
    int field0;
    char pad1[8];
    unsigned short field0xc;
    unsigned short field0xe;
    char pad2[2];
    unsigned short field12;
} T_0207f914;

#include <nnsys/g2d.h>
extern void *NNS_G2dGetAnimCtrlCurrentElement(void *p);
extern void NNSi_G2dSrtcInitControl(int *p, int x);
extern void NNSi_G2dSrtcSetSRTScale(T_0207f8d8 *state, int scaleX, int scaleY);
extern void NNSi_G2dSrtcSetSRTRotZ(T_0207f8f8 *p, unsigned short value);
/* `int` here: the caller sign-extends the coordinates, while the definition takes them as
 * unsigned short. */
extern void NNSi_G2dSrtcSetTrans(void *state, int a1, int a2);
extern void NNS_G2dSetCellTransferStateRequested(int handle, int a1, int a2);

typedef struct {
    unsigned short id, value;
    union {
        struct {
            int x, y;
            short a, b;
        } full;
        struct {
            short x, y;
        } small;
    } u;
} Item;

typedef struct {
    int a, b;
} Pair;

typedef struct {
    int x;
    Pair *pairs;
} Extra;

typedef struct {
    int a, b, c;
    Extra *extra;
} Resource;

typedef struct {
    void *items;
    unsigned short count;
} Header;

typedef struct {
    int a;
    unsigned flags;
} Config;

typedef struct {
    Header *header;
    int pad[5];
    Config *config;
    int pad2[4];
    void *result;
    Resource *resource;
    int handle;
    int state[5];
} Context;

static inline int has_handle(const Context *p) {
    return p->handle != -1 ? 1 : 0;
}

void ApplyCurrentAnimResult_(Context *p) {
    Item *item;
    Resource *resource;
    unsigned mode;

    if (p->header->count == 0) {
        return;
    }
    item = NNS_G2dGetAnimCtrlCurrentElement(p);
    resource = p->resource;
    p->result = NNS_G2dGetCellDataByIdx(resource, item->id);
    mode = p->config->flags & 0xff;
    NNSi_G2dSrtcInitControl(p->state, 1);
    if (mode != 0) {
        if (mode == 2) {
            NNSi_G2dSrtcSetTrans((T_0207f914 *)p->state, item->u.small.x, item->u.small.y);
        } else {
            NNSi_G2dSrtcSetSRTScale((T_0207f8d8 *)p->state, item->u.full.x, item->u.full.y);
            NNSi_G2dSrtcSetSRTRotZ((T_0207f8f8 *)p->state, item->value);
            NNSi_G2dSrtcSetTrans((T_0207f914 *)p->state, item->u.full.a, item->u.full.b);
        }
    }
    switch (resource->extra != 0) {
    case 0:
        return;
    }
    switch (has_handle(p)) {
    case 0:
        return;
    }
    {
        Pair *pair = &resource->extra->pairs[item->id];

        NNS_G2dSetCellTransferStateRequested(p->handle, pair->a, pair->b);
    }
}
