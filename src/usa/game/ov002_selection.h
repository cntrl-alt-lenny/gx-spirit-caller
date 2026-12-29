/* game/ov002_selection.h: the state of the duel's current selection or prompt. */
#ifndef GAME_OV002_SELECTION_H_
#define GAME_OV002_SELECTION_H_

#include "game/types.h"
#include "ov002_effect.h"

/* gOv002_Selection is one object: Ov002_ResetDuelState clears all 0x1c bytes
 * of it with one call, and 32 functions reach its last word through its start.
 *
 * Proven: the size, and the offset and width of every named member (each is read
 * or written there by matched code). Guessed: the names. A member called flagN or
 * partN is used, but its meaning is not known. Each prompt sets the fields it
 * needs, so not every field is valid all the time. */
/* The alternate names apply during summon choice and placement only. */
typedef struct {
    union {
        struct {
            u32 player : 1;             /* 0x00 */
            u32 slot : 4;
            u32 active : 1;
            u32 mode : 2;
            u32 card : 15;
            u32 index : 9;
        };
        struct {
            u32 : 5;
            u32 faceUp : 1;
            u32 position : 2;
            u32 : 15;
            u32 copy : 9;
        };
    };
    u16 flags;                  /* 0x04 */
    u16 savedCard;              /* 0x06 */
    u8 count;                   /* 0x08: entries used in list */
    u8 distinct;
    u16 refs[3];                /* 0x0a */
    u16 list[3];                /* 0x10: player in the low byte, slot in the high */
    union {
        struct {
            u16 flag0 : 1;              /* 0x16 */
            u16 flag1 : 1;
            u16 flag2 : 1;
            u16 flag3 : 1;
            u16 option : 2;
            u16 flag6 : 1;
            u16 flag7 : 1;
            u16 state : 3;
            u16 unused : 5;
        };
        struct {
            u16 choosingSummon : 1;
            u16 specialSummon : 1;
            u16 : 1;
            u16 choiceFailed : 1;
            u16 : 2;
            u16 placingSummon : 1;
            u16 linkedPlacement : 1;
            u16 placementKind : 3;
            u16 : 5;
        };
    };
    u32 phase : 8;              /* 0x18: step of the prompt's handler */
    u32 part1 : 8;
    u32 part2 : 8;
    u32 part3 : 8;
} Ov002Selection;               /* 0x1c bytes */

extern Ov002Selection gOv002_Selection;

int Ov002_CanPlayHandCardById(int side, int handIndex, int id);
int Ov002_CanPlayHandOrSetCard(Ov002Effect *self, Ov002Effect *other);
int Ov002_CanPlaySetSlotById(int side, int slot, int id);
int Ov002_CanUseFaceUpEffect(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_CanUseFaceUpSlotById(int side, int slot, u16 id);
void Ov002_ChangeSelectedBattlePosition(int action);
void Ov002_DispatchSelectedAction(void);
int Ov002_FilterAncientGearCastle(int player, int area, int index);
int Ov002_FilterBubbleCrashCard(int player, int area, int index);
int Ov002_FilterControlExchangeMonster(int player, int area, int index);
int Ov002_FilterFengshengMirrorSpirit(int player, int area, int index);
int Ov002_FilterHandDiscardOrSend(int player, int area, int index);
int Ov002_FilterHandMonsterByTargetAttack(int player, int kind, int idx);
unsigned int Ov002_FilterMovableSlots(Ov002Effect *a, unsigned int mask, int b, int c);
int Ov002_FilterOtherHandCard(int player, int area, int unusedIndex);
int Ov002_FilterOtherHandMonster(int player, int area, int index);
int Ov002_FilterPatricianOfDarknessTarget(int player, int area, int index);
int Ov002_FilterRequestPlayerMonster(int player, int area, int index);
int Ov002_FilterRequestedHandCard(int player, int area, int index);
int Ov002_FilterSpatialCollapseCard(int player, int area, int index);
int Ov002_FilterStandbySpellCounter(int player, int area, int index);
int Ov002_FilterStandbyTribute(int player, int area, int index);
int Ov002_FilterTheTrickyDiscard(int player, int area, int handIndex);
int Ov002_GetEventActionMask(int player, int area, u32 index);
int Ov002_GetHandActionByCardKind(int player, int area, int index);
int Ov002_GetHandActionMask(int id, int player, int handIndex);
int Ov002_GetOpponentHandAction(int player, int area, int unusedIndex);
int Ov002_GetOpponentHandOrSlotAction(int player, int area, int index);
int Ov002_GetOwnHandAction(int player, int area, int unusedIndex);
int Ov002_GetUnusedDarkScorpionAction(int player, int area, int index);

#endif /* GAME_OV002_SELECTION_H_ */
