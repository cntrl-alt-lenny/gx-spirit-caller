/* NNS_G3dGetResDataByName: look an entry up by its 16-byte name in a resource
 * dictionary. Small dictionaries are scanned; larger ones walk the
 * Patricia tree and then confirm the name. Returns the entry's data or 0.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u32 words[4];
} EntryName;

typedef struct {
    u8 testBit;
    u8 child[2];
    u8 entryIndex;
} TreeNode;

typedef struct {
    u8 unk0;
    u8 entryCount;
    u16 unk2;
    u16 unk4;
    u16 entriesOffset;
    TreeNode nodes[1];
} Dictionary;

typedef struct {
    u16 entrySize;
    u16 namesOffset;
    u8 data[4];
} EntryTable;

static inline EntryName *nameAt(const Dictionary *dict, u32 index) {
    EntryTable *table = (EntryTable *)((u8 *)dict + dict->entriesOffset);

    return (EntryName *)((u8 *)table + table->namesOffset) + index;
}

static inline void *dataAt(const Dictionary *dict, u32 index) {
    EntryTable *table = (EntryTable *)((u8 *)dict + dict->entriesOffset);

    return &table->data[table->entrySize * index];
}

void *NNS_G3dGetResDataByName(const Dictionary *dict, const EntryName *name) {
    if (dict->entryCount < 16) {
        u32 i;
        u32 word0 = name->words[0];
        u32 word1 = name->words[1];
        u32 word2 = name->words[2];
        u32 word3 = name->words[3];

        for (i = 0; i < dict->entryCount; i++) {
            const EntryName *found = nameAt(dict, i);

            if (found->words[0] == word0 && found->words[1] == word1 && found->words[2] == word2 &&
                found->words[3] == word3) {
                return dataAt(dict, i);
            }
        }
    } else {
        const TreeNode *nodes = &dict->nodes[0];
        const TreeNode *above = nodes;
        const TreeNode *below;

        if (above->child[0] != 0) {
            below = nodes + above->child[0];
            while (above->testBit > below->testBit) {
                u32 bit = (name->words[below->testBit >> 5] >> (below->testBit & 31)) & 1;

                above = below;
                below = nodes + below->child[bit];
            }
            {
                const EntryName *found = nameAt(dict, below->entryIndex);

                if (found->words[0] == name->words[0] && found->words[1] == name->words[1] &&
                    found->words[2] == name->words[2] && found->words[3] == name->words[3]) {
                    return dataAt(dict, below->entryIndex);
                }
            }
        }
    }
    return 0;
}
