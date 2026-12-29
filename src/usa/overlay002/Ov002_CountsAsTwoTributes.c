#include "../game/ov002_battle.h"
#include "game/ov002_decision_cards.h"
#include "../game/card_data.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

/* Whether the monster in a slot is worth two tributes for summoning `id`: six cards are, for a
 * monster of their own attribute. An opposing one must be face-up. */
int Ov002_CountsAsTwoTributes(int summoner, int id, int player, int slot) {
    u32 flags = FLAGS(PLAYER_OFFSET(player), slot);
    if (!((flags >> 6) & 1)) {
        if (player == summoner || ACTIVE(PLAYER_OFFSET(player), slot) != 0) {
            switch (Ov002_GetSlotCardId(player, slot)) {
            case 0x1521:
            case DOUBLE_COSTON:
            case 0x17e8:
            case 0x17e9:
            case 0x1873:
            case 0x1874:
                return Card_GetAttribute(id) ==
                        Card_GetAttribute(Ov002_GetSlotCardId(player, slot));
            }
        }
    }
    return 0;
}
