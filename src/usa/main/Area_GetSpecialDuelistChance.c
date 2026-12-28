#include "../game/system_work.h"

extern int Spirit_GetEffect(int id);
struct Settings {
    char pad[0x52];
    unsigned short level;
};
extern struct Settings data_0210586c;

static inline unsigned int getBase(void) {
    return data_0210586c.level >> 1;
}

unsigned int Area_GetSpecialDuelistChance(void) {
    SavedSystem *system = GetSystemWork();
    int effect = Spirit_GetEffect(5);

    return ((getBase() + (system->duelsSinceSpirit << 1) +
        (system->day - system->spiritDuelDay) * 2 + 1) * 50 * effect / 100) >> 12;
}
