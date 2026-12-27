#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Entry { u16 id; u16 player:1; u16 rest:15; u16 pad[2]; u16 index; u16 count; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern u32 *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0226af64(int player);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveSummonTwoDeckChoices(struct Entry *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_CanSpecialSummon(self->player) == 0) return 0;
        if (Ov002_CountFreeMonsterZones(self->player) < 2) return 0;
        if (Ov002_ListCards(self->player, self->id, 0) < 2) {
            Ov002_ShowPrompt(self->player, MSG_NOTHING_TO_ADD);
            return 0x6e;
        } else {
            Ov002_ShowPrompt(self->player, MSG_SUMMON_MONSTERS);
            return 0x7f;
        }
    case 0x7f:
        Ov002_OpenCardList(self->player, 8, self->id, 0);
        return 0x7d;
    case 0x7d:
        self->index = 0;
        self->count = data_ov002_022cf08c.dialogResult;
        func_ov002_021e2a4c();
        return 0x7c;
    case 0x7c:
        if (self->index < self->count) {
            u32 *p = Ov002_GetListCardByOrder(self->index + 1);
            func_ov002_0227acc8(self->player, p, 1, self->id << 16);
            self->index++;
            return 0x7c;
        }
        func_ov002_021e2b6c();
        return 0x64;
    case 0x6e:
        func_ov002_0226af64(1 - self->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    }
    return 0;
}
