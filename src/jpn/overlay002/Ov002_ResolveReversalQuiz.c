#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_slot_stats.h"

extern unsigned int Card_GetType(int id);
int Ov002_ResolveReversalQuiz(Ov002Effect *self) {
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (gOv002_Duel.players[self->player & 1].deckCount == 0) {
            return 0;
        }
        if (gOv002_PlayerTypes[self->player] == 1) {
            gOv002_Duel.dialogResult = 0;
        } else {
            Ov002_AskFromFourOptions(0x104, 0x1b8, 0x1b9, 0x1ba, 0, 15);
        }
        return 0x7f;
    case 0x7f:
        gOv002_Chain.resolveValue = gOv002_Duel.dialogResult;
        Ov002_RequestShowSelection(1 - self->player, self->id, gOv002_Duel.dialogResult);
        return 0x7e;
    case 0x7e:
        if (Ov002_IsCardVisible(self->player, DECK, 0) == 0) {
            Ov002_QueueFlipDeckTopDisplay(self->player);
            Ov002_QueueShowTargetAtDeckTop(self->player);
            Ov002_QueueFlipDeckTopDisplay(self->player);
        }
        return 0x7d;
    case 0x7d: {
        int id = gOv002_Duel.players[self->player & 1].deck[0].id;
        switch (gOv002_Chain.resolveValue) {
        case 0:
            if (!Card_IsMonster(id)) {
                return 0x64;
            }
            break;
        case 1:
            if (Card_GetType(id) != 0x16) {
                return 0x64;
            }
            break;
        case 2:
            if (Card_GetType(id) != 0x17) {
                return 0x64;
            }
            break;
        }
        Ov002_QueueSetLifePoints(self->player,
                                 gOv002_Duel.players[(1 - self->player) & 1].lifePoints);
        Ov002_QueueSetLifePoints(1 - self->player,
                                 gOv002_Duel.players[self->player & 1].lifePoints);
        return 0x64;
    }
    case 0x64:
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    }
    return 0;
}
