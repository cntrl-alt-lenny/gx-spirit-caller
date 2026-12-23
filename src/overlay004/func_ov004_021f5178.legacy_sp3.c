typedef struct {
    unsigned short id;
    unsigned short pad[3];
} Ov004Entry_021f5178;

extern signed char data_ov004_022097c8[][4][4];
extern Ov004Entry_021f5178 data_ov004_02209828[][4];
extern Ov004Entry_021f5178 data_ov004_0220982a[][4];
extern Ov004Entry_021f5178 data_ov004_0220982c[][4];
extern Ov004Entry_021f5178 data_ov004_0220982e[][4];
extern signed char data_ov004_02293bf8;
extern signed char data_ov004_02293bfc;
extern int func_ov004_021e7898(int mask);
extern void func_ov004_021f8be8(int a);
extern void func_ov004_021e3bf8(int a, int b, int c, int d);

void func_ov004_021f5178(int dir)
{
    int cur = data_ov004_02293bfc;
    int next = data_ov004_022097c8[func_ov004_021e7898(1)][cur][dir];

    if (next == -1) {
        return;
    }
    if (next == 0) {
        data_ov004_02293bf8 = cur;
    }
    if (next == -2) {
        data_ov004_02293bfc = data_ov004_02293bf8;
    } else {
        data_ov004_02293bfc = next;
    }
    func_ov004_021f8be8(8);
    func_ov004_021e3bf8(data_ov004_02209828[func_ov004_021e7898(1)][data_ov004_02293bfc].id,
                        data_ov004_0220982c[func_ov004_021e7898(1)][data_ov004_02293bfc].id,
                        data_ov004_0220982a[func_ov004_021e7898(1)][data_ov004_02293bfc].id,
                        data_ov004_0220982e[func_ov004_021e7898(1)][data_ov004_02293bfc].id);
}
