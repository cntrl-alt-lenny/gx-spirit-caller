/* NNS_G3dGetResDataByName: look an entry up by its 16-byte name in a resource
 * dictionary. Small dictionaries are scanned; larger ones walk the
 * Patricia tree and then confirm the name. Returns the entry's data or 0.
 */
#include "../game/model_resources.h"
#include "../game/library_objects.h"

static inline G3dResName *nameAt(const G3dDictionary *dict, unsigned int index) {
    G3dDictEntries *entries = (G3dDictEntries *)((char *)dict + dict->entriesOffset);

    return (G3dResName *)((char *)entries + entries->namesOffset) + index;
}

static inline void *dataAt(const G3dDictionary *dict, unsigned int index) {
    G3dDictEntries *entries = (G3dDictEntries *)((char *)dict + dict->entriesOffset);

    return &entries->data[entries->entrySize * index];
}

void *NNS_G3dGetResDataByName(const G3dDictionary *dict, const G3dResName *name) {
    if (dict->entryCount < 16) {
        unsigned int i;
        unsigned int word0 = name->words[0];
        unsigned int word1 = name->words[1];
        unsigned int word2 = name->words[2];
        unsigned int word3 = name->words[3];

        for (i = 0; i < dict->entryCount; i++) {
            const G3dResName *found = nameAt(dict, i);

            if (found->words[0] == word0 && found->words[1] == word1 && found->words[2] == word2 &&
                found->words[3] == word3) {
                return dataAt(dict, i);
            }
        }
    } else {
        const G3dDictNode *nodes = &dict->nodes[0];
        const G3dDictNode *above = nodes;
        const G3dDictNode *below;

        if (above->child[0] != 0) {
            below = nodes + above->child[0];
            /* Bit numbers fall on the way down; a step upwards ends the walk. */
            while (above->testBit > below->testBit) {
                unsigned int bit =
                    (name->words[below->testBit >> 5] >> (below->testBit & 31)) & 1;

                above = below;
                below = nodes + below->child[bit];
            }
            {
                const G3dResName *found = nameAt(dict, below->entryIndex);

                if (found->words[0] == name->words[0] && found->words[1] == name->words[1] &&
                    found->words[2] == name->words[2] && found->words[3] == name->words[3]) {
                    return dataAt(dict, below->entryIndex);
                }
            }
        }
    }
    return 0;
}
