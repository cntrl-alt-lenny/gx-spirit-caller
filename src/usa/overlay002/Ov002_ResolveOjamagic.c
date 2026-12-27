#include "game/ov002_choice_ids.h"
#include "ov002_core.h"

typedef unsigned short u16;
typedef struct { u16 f0; u16 b0 : 1; } Self02233de8;

extern int Ov002_FindInDeckById(int player, int arg1);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void func_ov002_0226af64(int player);
extern void Ov002_QueueDeckShuffle(int player);

int Ov002_ResolveOjamagic(Self02233de8 *self) {
    int state = CE288->f_5a8;
    int a, b, c;

    if (state == 0x64) goto case_64;
    if (state == 0x6f) goto case_6f;
    if (state != 0x80) goto case_default;

    a = Ov002_FindInDeckById(self->b0, 0x1681);
    b = Ov002_FindInDeckById(self->b0, 0x16b3);
    c = Ov002_FindInDeckById(self->b0, 0x16b4);

    if (a < 0 || b < 0 || c < 0) goto case_error;

    func_ov002_021e2a4c();
    if (a >= 0) {
        Ov002_AddDeckCardToHand(self->b0, data_ov002_022cf08c + (self->b0 & 1) * 0x868 + 0x260 + a * 4);
    }
    if (b >= 0) {
        Ov002_AddDeckCardToHand(self->b0, data_ov002_022cf08c + (self->b0 & 1) * 0x868 + 0x260 + b * 4);
    }
    if (c >= 0) {
        Ov002_AddDeckCardToHand(self->b0, data_ov002_022cf08c + (self->b0 & 1) * 0x868 + 0x260 + c * 4);
    }
    func_ov002_021e2b6c();
    return 0x64;

case_error:
    Ov002_ShowPrompt(self->b0, MSG_NOTHING_TO_ADD);
    return 0x6f;

case_6f:
    func_ov002_0226af64(1 - self->b0);
    return 0x64;

case_64:
    Ov002_QueueDeckShuffle(self->b0);
    return 0;

case_default:
    return 0;
}
