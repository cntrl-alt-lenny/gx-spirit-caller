#ifndef GAME_OV002_CARD_INFO_H_
#define GAME_OV002_CARD_INFO_H_

#include "ov002_core.h"
#include "card_monster.h"
#include "ov002_board.h"

typedef struct Ov002CardInfo {
    int name;                   /* low half is the ID, high half selects the colour */
    int attributeIcon, typeOrSpellTrapIcon, unkC;
    int nameTiles, scrollTicks, firstTile, availableTiles;
    int dirty;                  /* 0x20 */
    Ov002CardStats stats;       /* unk08 is attribute and unk10 is level in this view. */
    int baseLevel;
} Ov002CardInfo;
extern Ov002CardInfo gOv002_CardInfo;

int Ov002_CompareCardViewIds(const void *left, const void *right);
void Ov002_DrawCardInfo(Ov002CardInfo *info);
void Ov002_DrawCardInfoName(Ov002CardInfo *info, unsigned int packedName);
void Ov002_DrawPileInfo(Ov002CardInfo *info, Ov002BoardLocation *location);
CardMonster *Ov002_FindCardViewInfo(int cardId);
CardMonster *Ov002_GetCardViewInfo(void *unused, int id, int allowFallback, int player, int slot);
void Ov002_InitCardInfoGraphics(void *unused0);
int Ov002_IsCardIdKnown(int id);
void Ov002_LoadCardAttributeIcon(Ov002CardInfo *info, int attribute);
void Ov002_LoadCardTypeIcon(Ov002CardInfo *info, int kind);
void Ov002_LoadCounterChoiceIcon(Ov002CardInfo *info, int choice);
void Ov002_LoadSpellTrapIcon(Ov002CardInfo *info, int icon);

#endif /* GAME_OV002_CARD_INFO_H_ */
