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
extern const unsigned int data_ov001_021ca268[2][6];
extern int data_02103fcc[];
extern const u8 data_ov001_021ca324[];
extern int func_020aae4c(const u8 *a, const u8 *b);
extern int func_0201d428(Obj *o);
extern void *func_02006bf0(const u8 *name, int align, int flags);
extern int func_0201e564(Obj *o);
extern void Task_Invoke(void *p);
void func_ov001_021c9e44(int index) {
    const Table table = *(const Table *)data_ov001_021ca268;
    Obj first;
    Obj second;
    int row = data_02103fcc[13] != 0;
    const u8 *name = table.rows[row][index].second;
    if (func_020aae4c(name, data_ov001_021ca324) != 0) {
        func_0201d428(&first);
        first.resource = func_02006bf0(name, 4, 0);
        first.f14 = 0;
        first.px = 0;
        first.py = 0;
        first.unk8 = 0;
        first.unkc = 0;
        first.flag14 = 0;
        first.unk10 = 0;
        func_0201e564(&first);
        Task_Invoke(first.resource);
    }
    func_0201d428(&second);
    second.resource = func_02006bf0(table.rows[row][index].first, 4, 0);
    second.f14 = 5;
    second.px = 0;
    second.py = 0;
    second.unk8 = 0;
    second.unkc = 0;
    second.flag14 = 0;
    second.unk10 = 0;
    func_0201e564(&second);
    Task_Invoke(second.resource);
}
