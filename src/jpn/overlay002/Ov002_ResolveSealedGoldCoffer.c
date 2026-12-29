#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ResolveSealedGoldCoffer(Ov002Effect *self) {
    Ov002CardWord *card;
    unsigned int copy;
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_ListCards(self->player, self->id, 0) == 0) {
            return 0;
        }
        Ov002_ShowPrompt(self->player, MSG_LIST_TARGET);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(self->player, LIST_CHOOSE_ONE, self->id, 0);
        return 0x7e;
    case 0x7e:
        card = Ov002_GetChosenListCard();
        copy = (Ov002_GetChosenListCard())->index * 2 + card->player;
        Ov002_QueueRemoveFromPlayByDeckCopy(self->player, copy, 0);
        Ov002_QueueAddPlayerEffect(self->player, self->id, 0x41, (unsigned short)copy);
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    default:
        return 0;
    }
}
