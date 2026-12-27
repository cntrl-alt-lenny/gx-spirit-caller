/* func_0203a6f4 - resolve a1 (a0 unused), gate, return func_020394ec(...)!=0 */

typedef struct {
    int f0;
} Node;

extern Node *NNS_SndArcGetSeqArcInfo(int idx);
extern void *func_020394ec(int x, int mode, int a2);

int func_0203a6f4(int a0, int a1, int a2)
{
    Node *p = NNS_SndArcGetSeqArcInfo(a1);
    if (p == 0)
        return 0;
    return func_020394ec(p->f0, 3, a2) != 0;
}
