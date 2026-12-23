extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern void func_0209281c(void *, int);
extern void func_02093720(int);
extern int func_020952f0(void);
typedef struct Node { struct Node *next; } Node;
extern Node *func_02095828(int);
extern int func_02096264(int, int, int);
extern Node *data_021a6674, *data_021a6678; extern int data_021a6684, data_021a6688, data_021a668c;
extern Node *data_021a6690[];
extern char data_021a6940[];

int func_02095584(int flags) {
    int saved = OS_DisableIrq();
    if (data_021a6674 == 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    if (data_021a6688 >= 8) {
        if (!(flags & 1)) {
            OS_RestoreIrq(saved);
            return 0;
        }
        do { func_02095828(1); } while (data_021a6688 >= 8);
    }
    func_0209281c(data_021a6940, 0x1800);
    if (func_02096264(7, (int)data_021a6674, 0) < 0) {
        if (!(flags & 1)) {
            OS_RestoreIrq(saved);
            return 0;
        }
        if (func_02096264(7, (int)data_021a6674, 0) < 0) {
            do {
                OS_RestoreIrq(saved);
                func_02093720(100);
                saved = OS_DisableIrq();
            } while (func_02096264(7, (int)data_021a6674, 0) < 0);
        }
    }
    if (flags & 2) func_020952f0();
    data_021a6690[data_021a6684] = data_021a6674; data_021a6684++; if (data_021a6684 > 8) data_021a6684 = 0;
    data_021a6674 = 0;
    data_021a6678 = 0;
    data_021a6688++;
    data_021a668c++;
    OS_RestoreIrq(saved);
    return 1;
}








