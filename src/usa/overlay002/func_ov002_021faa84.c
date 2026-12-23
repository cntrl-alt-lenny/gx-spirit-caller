typedef unsigned int u32;
typedef struct { unsigned short opcode; unsigned short side:1; unsigned short slot:5; unsigned short rest:10; } Command;
struct State { char pad[0x5b4]; int step; };
struct List { char pad[0xd44]; u32 count; };
extern struct State data_ov002_022ce1a8;
extern struct List data_ov002_022d008c;
extern char data_ov002_022cf0c8[];
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int a, int b, int c, int d);
extern u32 *func_ov002_021aff6c(int id);
extern void func_ov002_021d8038(int arg0, void *arg1, int arg2);
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
int func_ov002_021faa84(Command *p) {
    u32 i;
    int n = 2;
    int op = p->opcode;
    if (op == 0x18f8) {
        n = *(int *)(data_ov002_022cf0c8 + (p->side & 1) * 0x868 + p->slot * 20);
    }
    switch (data_ov002_022ce1a8.step) {
    case 0:
        func_ov002_021ae320(p->side, 0x56);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        if (n >= 32) n = 32;
        func_ov002_021af8f0(p->side, n + 6, op, 0);
        data_ov002_022ce1a8.step++;
        return 0;
    case 2:
        func_ov002_021e2a4c();
        for (i = 0; i < data_ov002_022d008c.count; i++) {
            u32 *entry = func_ov002_021aff6c(i + 1);
            func_ov002_021d8038(p->side, entry, 0);
        }
        func_ov002_021e2b6c();
        return 1;
    default:
        return 1;
    }
}

