typedef unsigned char u8;
typedef struct Obj {
    void *resource;
    unsigned unk4, unk8, unkc;
    unsigned short unk10, unk12;
    unsigned short f14:4, flag14:1, rest14:11;
    unsigned short f16;
    unsigned px:7, py:7, mode:3, rest18:15;
    unsigned a:8, b:8, rest1c:16;
    unsigned unk20, unk24;
} Obj;
typedef struct Pair { const u8 *first, *second; } Pair;
typedef struct Table { Pair rows[2][3]; } Table;
extern const unsigned int data_ov001_021ca348[2][6];
extern int data_021040ac[];
extern const u8 data_ov001_021ca404[];
extern int func_020aaf40(const u8 *a, const u8 *b);
extern int func_0201d47c(Obj *o);
extern void *func_02006c0c(const u8 *name, int align, int flags);
extern int func_0201e5b8(Obj *o);
extern void Task_Invoke(void *p);
void func_ov001_021c9f24(int index) {
    const Table table = *(const Table *)data_ov001_021ca348;
    Obj first;
    Obj second;
    int row = data_021040ac[13] != 0;
    const u8 *name = table.rows[row][index].second;
    if (func_020aaf40(name, data_ov001_021ca404) != 0) {
        func_0201d47c(&first);
        first.resource = func_02006c0c(name, 4, 0);
        first.f14 = 0;
        first.px = 0;
        first.py = 0;
        first.unk8 = 0;
        first.unkc = 0;
        first.flag14 = 0;
        first.unk10 = 0;
        func_0201e5b8(&first);
        Task_Invoke(first.resource);
    }
    func_0201d47c(&second);
    second.resource = func_02006c0c(table.rows[row][index].first, 4, 0);
    second.f14 = 5;
    second.px = 0;
    second.py = 0;
    second.unk8 = 0;
    second.unkc = 0;
    second.flag14 = 0;
    second.unk10 = 0;
    func_0201e5b8(&second);
    Task_Invoke(second.resource);
}
