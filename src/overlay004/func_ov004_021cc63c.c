struct Record { int type, value; unsigned char kind; char text[23]; };
struct State { char pad[0x54]; int state; char p58[0x1c]; int flag; char p78[0x14]; int mode; int selection; int extra; int p98; int a, b, offset; char pa8[8]; int action; int pb4; struct Record records[5]; };
extern struct State data_ov004_0220b500;
extern char data_02105989[];
struct Input { char pad[0xa3c]; unsigned char kind:3; unsigned char rest:5; char gap[0x27]; int value; };
extern char data_02104f4c[];
extern char *func_020aadf8(char *dst, const char *src);
extern int func_0201cfa0(void);
extern int func_ov004_021cc2f0(void);
extern int func_ov004_021cc3c0(void);
extern void func_ov004_021cc49c(void);
void func_ov004_021cc63c(void) {
    struct State *s = &data_ov004_0220b500;
    int i;
    s->a = 0;
    s->b = 0;
    s->action = -1;
    if (s->mode <= 0x100) return;
    s->records[0].type = 5;
    s->records[0].kind = ((struct Input *)data_02104f4c)->kind;
    s->records[0].value = ((struct Input *)data_02104f4c)->value;
    func_020aadf8(s->records[0].text, data_02105989);
    for (i = 1; i < 5; i++) s->records[i].type = 0;
    s->offset = 0;
    switch (s->state) {
    case 2:
        if (s->flag != 0) { ++s->state; return; }
        if (s->mode != 0x200) return;
        s->a = func_ov004_021cc2f0();
        s->b = func_ov004_021cc3c0();
        return;
    case 3:
        if (func_0201cfa0() == 0) {
            s->flag = 0;
            --s->state;
            return;
        }
        if (s->mode == 0x200 && s->extra == 5) func_ov004_021cc49c();
        return;
    }
}
