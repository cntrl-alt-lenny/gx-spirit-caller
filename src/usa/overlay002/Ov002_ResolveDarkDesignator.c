#include "../game/ov002_duel.h"
#include "../game/ov002_chain_state.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"

typedef unsigned short u16;
struct Self { u16 f0; u16 bit0:1; u16 rest:15; u16 f4; u16 f6; u16 f8; };
int Ov002_ResolveDarkDesignator(struct Self *self) {
    int index;
    int id = self->f8;
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        index = Ov002_FindInDeckById(1 - self->bit0, id);
        if (index < 0) {
            Ov002_ShowPrompt(self->bit0, MSG_NO_DECK_TARGET);
            return 0x78;
        }
        Ov002_AddDeckCardToHand(1 - self->bit0,
                &gOv002_Duel.players[(1 - self->bit0) & 1].deck[index]);
        return 0x64;
    case 0x78:
        Ov002_RequestShowOtherDeck(self->bit0);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(1 - self->bit0);
        return 0;
    }
    return 0;
}
