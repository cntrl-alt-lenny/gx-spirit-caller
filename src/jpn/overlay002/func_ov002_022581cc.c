extern char data_ov002_022d008c[];
struct S { char pad[0x5d8]; int f; };
extern struct S data_ov002_022ce1a8;

extern void func_ov002_022582cc(int a, int b, int c);
extern void func_ov002_02254944(int a);
extern void func_ov002_021e3264(unsigned int a, unsigned int b, int c);
extern void func_ov002_021e302c(unsigned int a, unsigned int b);

void func_ov002_022581cc(int arg)
{
    if (*(unsigned int *)(data_ov002_022d008c + 0xd5c) == 0xfee) {
        func_ov002_022582cc(1, 0, 0);
        return;
    }
    data_ov002_022ce1a8.f = 1;
    func_ov002_02254944(*(int *)(data_ov002_022d008c + 0xd70));
    if (arg != 0) {
        func_ov002_021e3264(
            ((*(unsigned int *)(data_ov002_022d008c + 0xd70) << 31) & 0x80000000) | 0x4e0000
                | (*(unsigned int *)(data_ov002_022d008c + 0xd5c) & 0xffff),
            *(unsigned int *)(data_ov002_022d008c + 0xd60) & 0xffff, arg);
    } else {
        func_ov002_021e302c(
            ((*(unsigned int *)(data_ov002_022d008c + 0xd70) << 31) & 0x80000000) | 0x4e0000
                | (*(unsigned int *)(data_ov002_022d008c + 0xd5c) & 0xffff),
            *(unsigned int *)(data_ov002_022d008c + 0xd60) & 0xffff);
    }
    *(int *)(data_ov002_022d008c + 0xd50) = 0;
}
