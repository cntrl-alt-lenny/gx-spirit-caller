#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct F2 { u16 player:1; u16 idx:5; u16 rest:10; };
struct F4 { u16 pad:6; u16 field:9; u16 top:1; };
struct Node { u16 id; struct F2 f2; struct F4 f4; };

extern struct State { char pad[0x5a8]; int mode; } data_ov002_022ce1a8;
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern u32 *Ov002_GetListCardByOrder(int order);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern int Ov002_GetCardListArgument(struct Node *self);
extern int Ov002_ListCards(int player, int card, int filter);
int Ov002_ResolveRemoveGraveChoicesForSelfEffect(struct Node *self) {
    Ov002CardWord *slot;
    int idx, field, r;
    u32 i;
    idx = self->f2.idx;
    field = self->f4.field;
    slot = &data_ov002_022cf08c.players[self->f2.player & 1].slots[idx].card;
    if (field != slot->index * 2 + slot->player) return 0;
    if (data_ov002_022cf08c.players[self->f2.player & 1].slots[idx].active == 0) return 0;
    switch (data_ov002_022ce1a8.mode) {
    case 0x80:
        if (Ov002_CanRemoveFromGrave(self->f2.player, self->f2.player) == 0) return 0;
        r = Ov002_GetCardListArgument(self);
        if (Ov002_ListCards(self->f2.player, self->id, r) == 0) return 0;
        Ov002_ShowPrompt(self->f2.player, MSG_REMOVE_FROM_GRAVE);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(self->f2.player, 0x29, self->id, 0);
        return 0x7e;
    case 0x7e:
        for (i = 0; i < data_ov002_022cf08c.dialogResult; i++) {
            Ov002_QueueRemoveFromPlayByGraveCopy(self->f2.player, Ov002_GetListCardByOrder(i + 1), 0);
        }
        Ov002_QueueAddSlotEffect(self->f2.player, self->f2.idx, self->id, 0x12, (u16)(data_ov002_022cf08c.dialogResult * 0x12c));
        return 0;
    }
    return 0;
}
