extern char data_ov002_022d008c[];
extern int func_0202e1e0(int x);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern void func_ov002_02258080(int a);
extern void func_ov002_022581cc(int arg);
extern void func_ov002_0225829c(void);
extern void func_ov002_022582cc(int a, int b, int c);
extern void func_ov002_022583c4(int a);
extern void func_ov002_02258418(int a, int b, int c);
extern void func_ov002_022584f4(void);
extern int func_ov002_02271988(int arg0, int arg1, int arg2);

void func_ov002_021b11dc(void)
{
    int state = *(int *)(data_ov002_022d008c + 0xd64);
    switch (state) {
    case 8:
    case 9:
        func_ov002_022583c4((unsigned short)state);
        return;
    case 5:
        func_ov002_0225829c();
        return;
    case 6:
        func_ov002_02271988(0, 0, 1);
        return;
    case 7:
        func_ov002_022582cc(0, 0, 0);
        return;
    case 4:
        func_ov002_02271988(1, 0, 1);
        return;
    case 2:
        func_ov002_02271988(1, 1, 0);
        return;
    case 3:
        {
            int kind = *(int *)(data_ov002_022d008c + 0xd74);
            switch (kind) {
            case 11:
                if (func_0202e1e0(*(int *)(data_ov002_022d008c + 0xd5c))) {
                    func_ov002_022581cc(0);
                    return;
                }
                func_ov002_022582cc(1, 0, 0);
                return;
            case 12:
            case 13:
            case 14:
            case 15:
                func_ov002_02258418(0, *(int *)(data_ov002_022d008c + 0xd70), kind);
                return;
            default:
                func_ov002_02258080(0);
                return;
            }
        }
    case 10:
        func_ov002_022584f4();
        return;
    case 1:
        func_ov002_021af8f0(*(int *)(data_ov002_022d008c + 0xd70), *(int *)(data_ov002_022d008c + 0xd74) - 11, -1, *(int *)(data_ov002_022d008c + 0xd74));
        *(int *)(data_ov002_022d008c + 0xd50) = 0;
        return;
    default:
        *(int *)(data_ov002_022d008c + 0xd50) = 0;
        return;
    }
}
