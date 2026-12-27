extern int data_ov002_022ce870[];
extern int data_ov002_022cd664[];
extern char data_ov002_022d008c[];
extern int data_ov002_022cd65c[];
struct B968 { char pad[0x300]; unsigned f0 : 1; };
extern struct B968 data_ov002_022cd888;
extern int Ov002_IsScreenCommandBusy(int screen);
extern int func_ov002_021b1c10(void);

int func_ov002_021ca618(int idx) {
    int a = data_ov002_022ce870[0x80c / 4];
    if (a != 0 || data_ov002_022ce870[0x808 / 4] != 0) {
        return 0;
    }
    if (data_ov002_022cd664[idx] == 1) {
        if (*(int *)(data_ov002_022d008c + 0xcec) == idx
            && *(int *)(data_ov002_022d008c + 0xd14) != 0
            && *(int *)(data_ov002_022d008c + 0xd1c) == 3) {
            return 1;
        }
        return 0;
    }
    if (idx == data_ov002_022cd65c[1]) {
        if (*(int *)(data_ov002_022d008c + 0xd48) != 0
            || Ov002_IsScreenCommandBusy(0x31) != 0
            || Ov002_IsScreenCommandBusy(0x32) != 0) {
            return 1;
        }
        return 0;
    }
    if (data_ov002_022cd888.f0 == 0 && a == 0) {
        if (func_ov002_021b1c10() != 0) {
            return 1;
        }
    }
    return 0;
}
