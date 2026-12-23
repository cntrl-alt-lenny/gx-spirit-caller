/* func_0203a698 - resolve a1, two gated calls, return func_0203a644(...)!=0 */

typedef struct {
    int            f0;
    unsigned short f4;
} Node;

extern Node *func_020892a4(int a1);
extern int   func_020394ec(int x, int mode, int a2);
extern int   func_0203a644(int a0, int a1, int a2);

int func_0203a698(int a0, int a1, int a2)
{
    Node *p = func_020892a4(a1);
    if (p == 0)
        return 0;
    if (func_020394ec(p->f0, 0, a2) == 0)
        return 0;
    return func_0203a644(a0, p->f4, a2) != 0;
}
