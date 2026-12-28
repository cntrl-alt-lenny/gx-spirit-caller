#include <nnsys/fnd.h>

typedef struct {
    char _pad0[8];
    unsigned short count;   /* offset 0x8 */
    char _pad1[0xc];
    unsigned int max;       /* offset 0x18 */
    char _pad2[8];          /* pad struct to full stride 0x24 */
} Entry_t;

typedef struct {
    void *head;              /* offset 0x0 */
} List_t;

extern Entry_t gNNSi_SndPlayers[];

extern void NNS_SndHandleReleaseSeq(List_t *pp);
struct SndSeqPlayer;
extern void ForceStopSeq(struct SndSeqPlayer *player);
extern struct SndSeqPlayer *AllocSeqPlayer(int lvl);
extern void InsertPlayerList(Entry_t *e, void *node);

void *NNSi_SndPlayerAllocSeqPlayer(List_t *a, int idx, int id) {
    Entry_t *e = &gNNSi_SndPlayers[idx];
    void *node;

    if (a->head != 0) {
        NNS_SndHandleReleaseSeq(a);
    }
    if (e->count >= e->max) {
        void *result = NNS_FndGetNextListObject(e, 0);
        if (result == 0) {
            return 0;
        }
        if (id < ((unsigned char *)result)[0x3d]) {
            return 0;
        }
        ForceStopSeq(result);
    }
    node = AllocSeqPlayer(id);
    if (node == 0) {
        return 0;
    }
    InsertPlayerList(e, node);
    *(void **)node = a;
    a->head = node;
    return node;
}
