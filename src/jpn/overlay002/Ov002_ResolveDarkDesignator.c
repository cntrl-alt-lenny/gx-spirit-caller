#include "game/ov002_choice_ids.h"

typedef unsigned short u16;
struct Self { u16 f0; u16 bit0:1; u16 rest:15; u16 f4; u16 f6; u16 f8; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_FindInDeckById(int player, int arg1);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_0226af64(int player);
int Ov002_ResolveDarkDesignator(struct Self *self) {
    int index;
    int id = self->f8;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        index = Ov002_FindInDeckById(1 - self->bit0, id);
        if (index < 0) {
            Ov002_ShowPrompt(self->bit0, MSG_NO_DECK_TARGET);
            return 0x78;
        }
        Ov002_AddDeckCardToHand(1 - self->bit0, data_ov002_022cf08c + ((1 - self->bit0) & 1) * 0x868 + 0x260 + index * 4);
        return 0x64;
    case 0x78:
        func_ov002_0226af64(self->bit0);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(1 - self->bit0);
        return 0;
    }
    return 0;
}
