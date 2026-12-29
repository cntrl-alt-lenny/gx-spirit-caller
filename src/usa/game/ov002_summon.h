#ifndef GAME_OV002_SUMMON_H_
#define GAME_OV002_SUMMON_H_

#include "ov002_selection.h"
#include "ov002_event_detail.h"
#include "ov002_turn.h"
#include "game/card_ids.h"

#define SUMMON gOv002_Selection
enum { CHOOSE_SET, CHOOSE_NORMAL_SUMMON, CHOOSE_SPECIAL_SUMMON };
enum { PLACE_NORMAL_OR_SET = 1, PLACE_FLIP, PLACE_SPECIAL, PLACE_SELECTED_SPECIAL };
enum { SUMMON_ATTACK, SUMMON_DEFENCE, ASK_POSITION };
enum { SUMMON_FLAG_0 = 1, SPECIAL_SUMMON_FLAG = 4, OPPOSING_SIDE = 0x10, FROM_GRAVE = 0x20 };

/* The response window and the later notification use separate event numbers. */
enum {
    EVENT_NORMAL_SUMMON = 6, EVENT_FLIP_SUMMON, EVENT_SPECIAL_SUMMON, EVENT_SET_MONSTER,
    RESPOND_NORMAL_SUMMON = 31, RESPOND_FLIP_SUMMON, RESPOND_SPECIAL_SUMMON
};
/* The last word of SUMMON. Each handler uses the byte after phase for its own state. */
extern union {
    struct { u32 phase : 8, responseStep : 8, : 16; };
    struct { u32 : 8, shuffleMask : 8, : 16; };
    struct { u32 : 8, removalCount : 8, : 16; };
} gOv002_Summon_Phase;

void Ov002_BeginLinkedSummonPlacement(void);
void Ov002_BeginSummonPlacement(void);
int Ov002_CanChangeBattlePosition(int player, int slot);
int Ov002_CanUseAncientGearCastle(int player, int copy);
int Ov002_CanUseBigEvolutionPill(int player, int copy);
int Ov002_CanUseElementalHeroNecroshade(int player, int copy);
int Ov002_OfferAncientGearCastle(void);
int Ov002_OfferBigEvolutionPill(void);
int Ov002_OfferElementalHeroNecroshade(void);
int Ov002_OfferSingleTributeSummon(void);
int Ov002_OfferSummonWithoutTributes(void);
int Ov002_OfferThreeTributeSummon(void);
void Ov002_PlaceSelectedSpellOrTrap(int activate, int reply, void *previous);
int Ov002_PrepareSummonCard6570(void);
void Ov002_PrepareSummonChoice(int player, int copy, int choice, int options);
int Ov002_RunFlipSummon(void);
int Ov002_RunNormalSummonOrSet(void);
int Ov002_RunSelectedSpecialSummon(void);
int Ov002_RunSpecialSummonPlacement(void);
int Ov002_RunSummon(void);
int Ov002_RunSummonChoices(void);
int Ov002_RunSummonResponseEvent(int event);
int Ov002_RunSummonResponses(void);
void Ov002_StartFlipSummon(int player, int slot);
void Ov002_StartNormalSummonOrSet(
        int player, int copy, int slot, int tributeCount, int summonFaceUp);
void Ov002_StartSelectedFlipSummon(void);
int Ov002_StartSelectedSummon(int normalOrSet, int special, int options);
void Ov002_StartSpecialSummon(
        int player, Ov002CardWord *card, int faceUp, int position, u32 sourceAndFlags);
void Ov002_StartSpecialSummonAskPosition(
        int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
void Ov002_StartSpecialSummonInSlot(int player, int copy, int slot, int position, int tributeCount);
int Ov002_TryChangePosition(
        Ov002Effect *effect, int player, int slot, int toggleFace, int minFlipKind);
int Ov002_TrySummonSingleGraveTarget(Ov002Effect *effect);

#endif /* GAME_OV002_SUMMON_H_ */
