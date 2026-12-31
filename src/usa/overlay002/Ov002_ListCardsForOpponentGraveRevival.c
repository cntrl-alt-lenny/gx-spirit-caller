#include "../game/ov002_player_fields.h"
#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_rules.h"

void Ov002_ListCardsForOpponentGraveRevival(int player, int unusedCard, int unusedArg) {
    u32 i;
    Ov002CardWord *graveCard;
    Ov002Player *row;
    int other = 1 - player;

    i = 0;
    if (gOv002_Duel_GraveCount[other & 1].value <= i) {
        return;
    }
    row = &DUEL.players[other & 1];
    graveCard = row->grave;
    do {
        if (Card_IsMonster(graveCard->id) != 0 &&
                Ov002_CanSpecialSummonFromGrave(player, other, i) != 0) {
            Ov002_AddToCardList(other, GRAVE, i);
        }
        i++;
        graveCard++;
    } while (i < row->graveCount);
}
