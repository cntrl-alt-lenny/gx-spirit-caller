#include "../game/ov002_field.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_summon.h"

int Ov002_ResolveAmazonessArchers(Ov002Effect *effect) {
    unsigned int id;
    int i;
    int player;
    Ov002Player *row;
    for (i = 0; i < MONSTER_SLOTS; i++) {
        player = 1 - effect->player;
        row = &gOv002_Duel.players[player & 1];
        id = row->slots[i].card.id;
        if (id != 0) {
            if (row->slots[i].battlePosition != 0) {
                Ov002_TryChangePosition(effect, player, i, row->slots[i].faceUp == 0, 2);
            } else if (row->slots[i].faceUp == 0) {
                Ov002_FlipCardByEffect(effect, player, i, 2);
            }
            Ov002_TryAddSlotEffect(effect, 1 - effect->player, i, effect->id, 3, 500);
        }
    }
    Ov002_QueueAddPlayerEffect(1 - effect->player, effect->id, 1, 0);
    return 0;
}
