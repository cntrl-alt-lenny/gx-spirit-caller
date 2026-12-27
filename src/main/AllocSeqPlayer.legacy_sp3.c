#include <nnsys/fnd.h>

typedef struct {
    char pad[0x3d];
    unsigned char lvl;
} Node;

extern char data_021a485c[];
extern char data_021a4868[];
extern void ForceStopSeq(Node *n);
extern void InsertPrioList(Node *n);

Node *AllocSeqPlayer(int lvl) {
    Node *n = NNS_FndGetNextListObject(data_021a485c, 0);

    if (n == 0) {
        n = NNS_FndGetNextListObject(data_021a4868, 0);
        if (lvl < n->lvl) {
            return 0;
        }
        ForceStopSeq(n);
    }
    NNS_FndRemoveListObject(data_021a485c, n);
    n->lvl = lvl;
    InsertPrioList(n);
    return n;
}
