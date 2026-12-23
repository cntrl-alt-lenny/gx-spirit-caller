#include "../game/ov004_core.h"

extern char data_021058a9[];
struct Input { char pad[0xa3c]; unsigned char kind:3; unsigned char rest:5; char gap[0x27]; int value; };
extern char data_02104e6c[];
extern char *func_020aad04(char *dst, const char *src);
extern int func_0201cf4c(void);
extern int func_ov004_021cc210(void);
extern int func_ov004_021cc2e0(void);
extern void func_ov004_021cc3bc(void);
void func_ov004_021cc55c(void) {
    Ov004Scene *s = &data_ov004_0220b2a0;
    int i;
    s->unk9c = 0;
    s->unka0 = 0;
    s->action = -1;
    if (s->slide <= 0x100) return;
    s->list[0].kind = 5;
    s->list[0].lang = ((struct Input *)data_02104e6c)->kind;
    s->list[0].word.packed = ((struct Input *)data_02104e6c)->value;
    func_020aad04(s->list[0].name.chars, data_021058a9);
    for (i = 1; i < 5; i++) s->list[i].kind = 0;
    s->scroll = 0;
    switch (s->step) {
    case 2:
        if (s->unk74 != 0) { ++s->step; return; }
        if (s->slide != 0x200) return;
        s->unk9c = func_ov004_021cc210();
        s->unka0 = func_ov004_021cc2e0();
        return;
    case 3:
        if (func_0201cf4c() == 0) {
            s->unk74 = 0;
            --s->step;
            return;
        }
        if (s->slide == 0x200 && s->unk94 == 5) func_ov004_021cc3bc();
        return;
    }
}
