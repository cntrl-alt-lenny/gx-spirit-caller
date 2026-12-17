/* func_020854f4: look an entry up by its 16-byte name in a resource
 * dictionary. Small dictionaries are scanned; larger ones walk the
 * Patricia tree and then confirm the name. Returns the entry's data or 0.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 val[4];
} ResName;

typedef struct {
    u8 refBit;
    u8 child[2];
    u8 idxEntry;
} ResDictNode;

typedef struct {
    u8 revision;
    u8 numEntry;
    u16 sizeDictBlk;
    u16 dummy;
    u16 ofsEntry;
    ResDictNode node[1];
} ResDict;

typedef struct {
    u16 sizeUnit;
    u16 ofsName;
    u8 data[4];
} ResDictEntryHeader;

static inline ResName *getNameByIdx(const ResDict *dict, u32 idx) {
    ResDictEntryHeader *hdr = (ResDictEntryHeader *)((u8 *)dict + dict->ofsEntry);
    return (ResName *)((u8 *)hdr + hdr->ofsName) + idx;
}

static inline void *getDataByIdx(const ResDict *dict, u32 idx) {
    ResDictEntryHeader *hdr = (ResDictEntryHeader *)((u8 *)dict + dict->ofsEntry);
    return &hdr->data[hdr->sizeUnit * idx];
}

void *func_020854f4(const ResDict *dict, const ResName *name) {
    if (dict->numEntry < 16) {
        u32 i;
        u32 val0 = name->val[0];
        u32 val1 = name->val[1];
        u32 val2 = name->val[2];
        u32 val3 = name->val[3];

        for (i = 0; i < dict->numEntry; i++) {
            const ResName *n = getNameByIdx(dict, i);
            if (n->val[0] == val0 && n->val[1] == val1 && n->val[2] == val2 && n->val[3] == val3) {
                return getDataByIdx(dict, i);
            }
        }
    } else {
        const ResDictNode *node = &dict->node[0];
        const ResDictNode *p = node;
        const ResDictNode *x;

        if (p->child[0] != 0) {
            x = node + p->child[0];
            while (p->refBit > x->refBit) {
                u32 bit = (name->val[x->refBit >> 5] >> (x->refBit & 31)) & 1;
                p = x;
                x = node + x->child[bit];
            }
            {
                const ResName *n = getNameByIdx(dict, x->idxEntry);
                if (n->val[0] == name->val[0] && n->val[1] == name->val[1] &&
                    n->val[2] == name->val[2] && n->val[3] == name->val[3]) {
                    return getDataByIdx(dict, x->idxEntry);
                }
            }
        }
    }
    return 0;
}
