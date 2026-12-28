#include "../game/scene2d.h"

static inline int GetScrOffset(void) {
    return (REG_DISPCNT & 0x38000000) >> 27;
}

u16 *G2_GetBG0ScrPtr(void) {
    u16 control = REG_BG0CNT;

    return (u16 *)(0x06000000 + 0x10000 * GetScrOffset() + (((control & BG_MAP(31)) >> 8) << 11));
}
