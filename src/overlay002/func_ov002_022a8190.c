typedef unsigned short u16;
typedef struct {
    void *file;
    int unk4, unk8;
    int dest;
    short size;
    u16 unk12;
    u16 kind : 4;
    u16 rest : 12;
    char pad16[6];
    unsigned int a : 8;
    unsigned int b : 8;
    unsigned int : 16;
    int unk20, unk24;
} Obj;
extern char data_ov002_022cc310[];
extern void *func_02006c0c(void *a, int b, int c);
extern int func_0201d47c(Obj *o);
extern int func_0201e5b8(Obj *o);
extern void Task_Invoke(void *p);
extern int func_02037208(int a0, int r1, int r2, int r3);
void func_ov002_022a8190(char *self, int count) {
    Obj obj;
    void *h;
    if (count != *(int *)(self + 0x5e4)) return;
    (*(int *)(self + 0x5e4))--;
    *(int *)(self + 0x5e8) = -0x10;
    h = func_02006c0c(data_ov002_022cc310, 4, 0);
    func_0201d47c(&obj);
    obj.kind = 9;
    obj.file = h;
    obj.dest = 0xb980;
    obj.size = -1;
    func_0201e5b8(&obj);
    Task_Invoke(h);
    func_02037208(0x36, -1, 0, 1);
}
