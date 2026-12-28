#include "../game/ov002_summon.h"

/* Interior label for the flags of the player effect slot. */
extern char gOv002_Duel_PlayerFlags[];
enum { MASK_OF_RESTRICT = 0x13f2 };

extern int Ov002_CountActiveCards(int id);
extern int Ov002_FilterLowLevelOpposingTribute(int player, int area, int index);

int Ov002_HasLowLevelOpposingTribute(int player) {
    int slot;
    int opponent;
    int offset;
    Ov002Selection *choice;

    if ((*(u32 *)(gOv002_Duel_PlayerFlags + (player & 1) * sizeof(Ov002Player)) >> 17) & 1) {
        return 0;
    }
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    choice = &SUMMON;
    choice->player = player;
    opponent = 1 - player;
    slot = 0;
    offset = slot;
    choice->specialSummon = 1;
    choice->count = 0;
    for (; slot <= LAST_MONSTER_SLOT; slot++) {
        if (Ov002_FilterLowLevelOpposingTribute(opponent, slot, offset) != 0) {
            return 1;
        }
    }
    return 0;
}
