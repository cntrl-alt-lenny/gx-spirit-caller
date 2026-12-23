extern char data_ov002_022cf0a0[];
extern unsigned int func_0202b824(int id);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int player, int kind, int idx);

typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Ent;
typedef struct {
    char pad0[0x14];
    unsigned int count;
    char pad1[0x400];
    Ent ents[1];
    char pad2[0x44c];
} Side;
extern Side data_ov002_022cf08c[];

void func_ov002_0224baf0(int arg0, int arg1) {
    unsigned int i = 0;
    Ent *p;
    Side *s;
    if (i < *(unsigned int *)(data_ov002_022cf0a0 + (arg0 & 1) * 0x868)) {
        s = data_ov002_022cf08c + (arg0 & 1);
        p = s->ents;
        do {
            if (func_0202b824(p->id) == func_0202b824(arg1)) {
                if (func_ov002_021c3304(arg0, arg0, i) != 0) {
                    func_ov002_02253370(arg0, 14, i);
                }
            }
            i++;
            p++;
        } while (i < s->count);
    }
}
