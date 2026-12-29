#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_chain_state.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"

typedef unsigned short u16;

int Ov002_ResolveDarkDesignator(Ov002Effect *self) {
    int index;
    int id = self->targets[0];
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        index = Ov002_FindInDeckByName(1 - self->player, id);
        if (index < 0) {
            Ov002_ShowPrompt(self->player, MSG_NO_DECK_TARGET);
            return 0x78;
        }
        Ov002_AddDeckCardToHand(1 - self->player,
                &gOv002_Duel.players[(1 - self->player) & 1].deck[index]);
        return 0x64;
    case 0x78:
        Ov002_RequestShowOtherDeck(self->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(1 - self->player);
        return 0;
    }
    return 0;
}
