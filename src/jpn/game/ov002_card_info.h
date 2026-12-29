#ifndef GAME_OV002_CARD_INFO_H_
#define GAME_OV002_CARD_INFO_H_

#include "game/ov002_core.h"

typedef struct Ov002CardInfo {
    int name;                   /* low half is the ID, high half selects the colour */
    int attributeIcon, typeOrSpellTrapIcon, unkC;
    int nameTiles, scrollTicks, firstTile, availableTiles;
    int dirty;                  /* 0x20 */
    Ov002CardStats stats;       /* unk08 is attribute and unk10 is level in this view. */
    int baseLevel;
} Ov002CardInfo;
extern Ov002CardInfo gOv002_CardInfo;

#endif /* GAME_OV002_CARD_INFO_H_ */
