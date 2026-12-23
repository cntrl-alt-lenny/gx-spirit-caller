typedef unsigned int u32;
struct Global { char pad[0xd50]; int state; int d54; int d58; u32 id; u32 index; int d64; int phase; int d6c; u32 side; int d74; int slot; u32 result; };
extern struct Global data_ov002_022d008c;
extern int func_ov002_021e2500(int a, int b, int c);
extern void func_ov002_021e3264(u32 packed, int index, void *q);
extern void func_ov002_021e302c(u32 packed, int index);
extern unsigned int func_0202b824(int id);
extern void func_ov002_021e2c30(int arg0, int arg1, int arg2);

void func_ov002_022582cc(int a, int b, void *q)
{
    if (data_ov002_022d008c.phase == 0) {
        data_ov002_022d008c.result = func_ov002_021e2500(data_ov002_022d008c.side, data_ov002_022d008c.slot, a);
        (data_ov002_022d008c.phase)++;
        return;
    }
    if (a != 0) {
        if (b != 0) {
            func_ov002_021e3264(((data_ov002_022d008c.side << 31) & 0x80000000) | ((data_ov002_022d008c.result << 16) & 0x1f0000) | (data_ov002_022d008c.id & 0xffff), data_ov002_022d008c.index & 0xffff, q);
        } else {
            func_ov002_021e302c(((data_ov002_022d008c.side << 31) & 0x80000000) | ((data_ov002_022d008c.result << 16) & 0x1f0000) | (data_ov002_022d008c.id & 0xffff), data_ov002_022d008c.index & 0xffff);
        }
        if (func_0202b824(data_ov002_022d008c.id) == 0x16) {
            func_ov002_021e2c30(data_ov002_022d008c.side, 0x1a, 1);
        }
    }
    data_ov002_022d008c.state = 0;
}


