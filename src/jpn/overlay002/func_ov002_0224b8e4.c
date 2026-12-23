extern unsigned int func_0202b824(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int a, int b, int c);
extern char data_ov002_022cf0a0[];
typedef struct { unsigned int id:13; unsigned int rest:19; } Ent;
typedef struct {
    char pad0[0x14];
    unsigned int count;
    char pad1[0x400];
    Ent ents[1];
    char pad2[0x44c];
} Side;
extern Side data_ov002_022cf08c[];
void func_ov002_0224b8e4(int player, int arg1, int mode) {
    if (mode == 0) {
        unsigned int i = 0;
        Ent *p;
        Side *s;
        if (*(unsigned int *)(data_ov002_022cf0a0 + (player & 1) * 0x868) > i) {
            s = data_ov002_022cf08c + (player & 1);
            p = s->ents;
            do {
                if (func_0202b824(p->id) == 2 && func_ov002_021c3304(player, player, i) != 0) {
                    func_ov002_02253370(player, 14, i);
                }
                i++;
                p++;
            } while (i < s->count);
        }
    } else {
        Ent *p;
        Side *s;
        int other = 1 - player;
        unsigned int i = 0;
        int offset = (other & 1) * 0x868;
        if (*(unsigned int *)(data_ov002_022cf0a0 + offset) > i) {
            s = (Side *)((char *)data_ov002_022cf08c + offset);
            p = s->ents;
            do {
                if (func_0202e1e0(p->id) != 0) {
                    func_ov002_02253370(other, 14, i);
                }
                i++;
                p++;
            } while (i < s->count);
        }
    }
}



