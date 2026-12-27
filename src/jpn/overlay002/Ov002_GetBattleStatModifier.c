#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_SlotHasAttribute(int player, int slot, int bit);

/* Usually a signed ATK change. Dark Artist and 0x1621 return a yes/no condition
 * for the caller to handle. Zero clears an old modifier, -1 leaves it alone. */
int Ov002_GetBattleStatModifier(int cardId, int attacking) {
    int player = BATTLE.player;
    int other = BATTLE.other;
    int opposingSide = attacking ? 1 - player : player;
    Ov002BattleCard *opponent = &gOv002_BattleSides[opposingSide];

    switch (cardId) {
    case 0x1184:
        return 1000 * (attacking && BATTLE.direct == 0 &&
                       Ov002_SlotHasAttribute(opponent->player, opponent->slot, ATTR_WIND));
    case LUMINOUS_SOLDIER:
        return 500 * (BATTLE.direct == 0 &&
                      Ov002_SlotHasAttribute(opponent->player, opponent->slot, ATTR_DARK));
    case 0x1507:
        return 1000 * BATTLE.direct;
    case ETOILE_CYBER:
        return 500 * BATTLE.direct;
    case 0x1508:
        return BATTLE.direct ? 0 : 1000;
    case 0x17ed:
        return 1000 * (BATTLE.direct == 0 &&
                       Ov002_SlotHasAttribute(opponent->player, opponent->slot, ATTR_LIGHT));
    case STEAMROID:
        return (attacking ? 500 : -500) * (BATTLE.direct == 0 && player != other);
    case 0x1a7a:
        return 200 * (BATTLE.direct == 0 && player != other) * opponent->level;
    case 0x1aef:
        return 500 * (attacking && player != other &&
                      opponent->slot == LAST_MONSTER_SLOT - BATTLE.slot);
    case DARK_ARTIST:
        return !attacking && Ov002_SlotHasAttribute(opponent->player, opponent->slot, ATTR_LIGHT);
    case 0x1621:
        return !attacking && player != other;
    default:
        return NO_MODIFIER_RULE;
    }
}
