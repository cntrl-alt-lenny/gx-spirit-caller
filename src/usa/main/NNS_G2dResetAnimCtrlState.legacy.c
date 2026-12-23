/* NNS_G2dResetAnimCtrlState: position the cursor at the first or last 8-byte record of
 * the segment (by direction), clear fc and continue with NNS_G2dTickAnimCtrl. */
typedef struct {
    unsigned short first;
    unsigned short last;
    int _pad_04;
    int _pad_08;
    int *recs;
} Seg;
typedef struct {
    int *cur;
    int dir;
    int _pad_08;
    int fc;
    int len;
    int _pad_14;
    Seg *seg;
} Obj;
extern int NNS_G2dTickAnimCtrl(Obj *o, int arg);

int NNS_G2dResetAnimCtrlState(Obj *o, int unused) {
    if ((o->len > 0) ^ o->dir) {
        o->cur = (int *)((char *)o->seg->recs + (o->seg->last << 3));
    } else {
        o->cur = (int *)((char *)o->seg->recs + (o->seg->first << 3) - 8);
    }
    o->fc = 0;
    return NNS_G2dTickAnimCtrl(o, 0);
}
