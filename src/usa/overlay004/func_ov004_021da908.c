#include "../game/ov004_core.h"

typedef struct {
    char pad[0xa3c];
    unsigned char kind : 3;
    unsigned char rest : 5;
    char pad2[0x27];
    int value;
} State;
extern char data_02104e6c[];
extern char data_021058a9[];
extern char *func_020aad04(char *dst, const char *src);
extern int func_ov004_021da764(void);
extern int func_ov004_021da834(void);
void func_ov004_021da908(void) {
    Ov004Scene *b = &data_ov004_0220b2a0;
    int i;
    b->unk9c = 0;
    b->unka0 = 0;
    b->action = -1;
    if (b->slide > 0x100) {
        b->list[0].kind = 5;
        b->list[0].lang = ((State *)data_02104e6c)->kind;
        b->list[0].word.packed = ((State *)data_02104e6c)->value;
        func_020aad04(b->list[0].name.chars, data_021058a9);
        for (i = 1; i < 5; i++) {
            b->list[i].kind = 0;
        }
        b->scroll = 0;
        if (b->slide == 0x200) {
            b->unk9c = func_ov004_021da764();
            b->unka0 = func_ov004_021da834();
        }
    }
}
