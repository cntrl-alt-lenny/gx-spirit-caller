/* Queue and handle commands that move, create, reorder or display cards. */
#ifndef GAME_OV002_QUEUE_MOVES_H_
#define GAME_OV002_QUEUE_MOVES_H_

#include "ov002_card_word.h"
#include "ov002_effect.h"

void Ov002_CommandCreateMonster(void);
void Ov002_CommandDeckShuffle(void);
void Ov002_CommandDestroyCard(void);
void Ov002_CommandDestroyInBattle(void);
void Ov002_CommandDrawCards(void);
void Ov002_CommandHandShuffle(void);
void Ov002_CommandMoveCardFromSlot(void);
void Ov002_CommandMoveCopy(void);
void Ov002_CommandMoveCopyAndSetSummonFlags(void);
void Ov002_CommandMoveCopyToSlot(void);
void Ov002_CommandMoveSlot(void);
void Ov002_CommandPlaceMonsterFromHand(void);
void Ov002_CommandPlaceSpellOrTrap(void);
void Ov002_CommandRemoveFromPlay(void);
void Ov002_CommandReorderDeckCard(void);
void Ov002_CommandReturnGraveToDeck(void);
void Ov002_CommandReverseDecks(void);
void Ov002_CommandSendDeckTop(void);
void Ov002_CommandShuffleMonsterSlots(void);
void Ov002_CommandSwapDecksAndGraves(void);
void Ov002_CommandSwapSlots(void);
void Ov002_CommandTributeCard(void);
/* Send both halves of the random seed with the shuffle command. */
void Ov002_QueueDeckShuffle(int player);
int Ov002_QueueDestroyCardInBattleBuffer(Ov002Effect *effect, int battleSide);
void Ov002_QueueDestroyCardOutsideField(
        int player, int area, int unused, const Ov002CardWord *card, int opposing);
int Ov002_QueueDrawCards(int player, int count, int reason);
void Ov002_QueueFlipDeckTopDisplay(int player);
int Ov002_QueueGraveToOtherHandOrExtra(Ov002Effect *self, u32 player, Ov002CardWord *card);
void Ov002_QueueHandCardDeparture(
        int player, Ov002CardWord *card, int flags, int destination, int discard, int reason);
void Ov002_QueueHandShuffle(int player);
int Ov002_QueueMoveCardFromSlotToDeckInBattle(Ov002Effect *effect, int combatant);
void Ov002_QueueMoveCopyDeckToGrave(int player, int copy, int opposingEffect);
int Ov002_QueueMoveCopyDeckToHand(int player, Ov002CardWord *card, int show);
int Ov002_QueueMoveCopyGraveToDeck(int player, int copy, int flag);
void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int onTop);
int Ov002_QueueMoveCopyRemovedToDeck(u32 player, u32 copy);
void Ov002_QueueMoveCopyRemovedToGrave(u32 player, u32 copy);
int Ov002_QueueMoveCopyRemovedToHandOrExtra(Ov002Effect *effect, u32 player, Ov002CardWord *card);
void Ov002_QueueMoveCopyToSlot(
        int sourcePlayer, int area, int copy, int targetPlayer, int slot, int faceUp,
        int battlePosition);
void Ov002_QueueMoveCopyToSlotWithEffects(
        int sourcePlayer, int area, int copy, int targetPlayer, int slot, int faceUp,
        int battlePosition);
void Ov002_QueueMoveSlot(u16 source, u16 destination);
int Ov002_QueuePlaceSpellOrTrap(int player, int idx, int flag);
void Ov002_QueueRemoveFromPlayByDeckCopy(int player, int copy, int flags);
void Ov002_QueueRemoveFromPlayByNameInDecks(int player, int cardId, int all, int opposing);
void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
void Ov002_QueueRemoveFromPlayByGraveCopyWithFlags(int player, void *card, int flags);
void Ov002_QueueRemoveFromPlayByHandCopy(int player, Ov002CardWord *card, int flags);
int Ov002_QueueRemoveFromPlayInBattleBuffer(Ov002Effect *effect, int combatant, int flags);
void Ov002_QueueRemoveFromPlayOrSendToGrave(int player, int copy, int opposingEffect);
void Ov002_QueueRemoveHandCardAndCheckPenalty(int player, int handIndex);
void Ov002_QueueReorderDeckCardFromList(int player);
void Ov002_QueueReverseDecks(int reversed);
void Ov002_QueueSendDeckTop(int player, int count, int opposingEffect, int flags);
void Ov002_QueueShuffleMonsterSlots(unsigned int player, unsigned int mask);
int Ov002_QueueSlotDeparture(int side, int slot, int kind, int flags, int cause);
void Ov002_QueueSwapDecksAndGraves(void);
void Ov002_QueueSwapSlots(int player, u16 first, u16 second);
int Ov002_QueueTributeCardInBattleBuffer(int combatant);

#endif /* GAME_OV002_QUEUE_MOVES_H_ */
