#include "../game/system_calls.h"

extern int Duelist_ListClosetItems(int duelist, u8 *items);
extern u32 Duelist_GetMissingItems(int duelist);
extern int Spirit_GetEffect(int id);
extern int Duelist_GetDuelCount(int duelist);
extern const CharParam gDuelistParams[];

/* Disks are items from 16 on, but no duelist gives number 16: the player starts with it. */
#define FIRST_REWARD_DISK 17

/* The item comes when a roll of 0 to 100 is below the result. Every ten duels against the duelist
 * add one; the spirit's effect depends on whether the first missing item is a duel disk or
 * clothes. */
int Duelist_GetClosetItemChance(int duelist) {
    u8 items[4];
    int missing;
    int i;
    int bit;
    int effect;
    int duelBonus;
    const CharParam *param;

    GetSystemWork();
    effect = 0;
    Duelist_ListClosetItems(duelist, items);
    missing = Duelist_GetMissingItems(duelist);
    for (bit = 1, i = effect; i < 2; i++, bit <<= 1) {
        if (missing & bit) {
            if (items[i] >= FIRST_REWARD_DISK) {
                effect = Spirit_GetEffect(14);
            } else {
                effect = Spirit_GetEffect(15);
            }
            break;
        }
    }
    param = &gDuelistParams[duelist];
    duelBonus = Duelist_GetDuelCount(duelist) / 10;
    return duelBonus + param->closetItemChance + effect;
}
