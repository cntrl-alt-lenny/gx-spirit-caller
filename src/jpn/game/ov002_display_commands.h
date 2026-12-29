/* Queue and handle commands for showing cards, notices and duel results. */
#ifndef GAME_OV002_DISPLAY_COMMANDS_H_
#define GAME_OV002_DISPLAY_COMMANDS_H_

void Ov002_CommandFlipDeckTopDisplay(void);
void Ov002_CommandHighlightCard(void);
void Ov002_CommandMarkPosition(void);
void Ov002_CommandSendCardId(void);
void Ov002_CommandSendChainSide(void);
void Ov002_CommandSendFlipNotice(void);
void Ov002_CommandSendScreen21(void);
void Ov002_CommandSendScreen3E(void);
void Ov002_CommandSendSummonNotice(void);
void Ov002_CommandShowActiveCardEffects(void);
void Ov002_CommandShowAttackSelection(void);
void Ov002_CommandShowBattleDamage(void);
void Ov002_CommandShowCardEffect(void);
void Ov002_CommandShowChainLink(void);
void Ov002_CommandShowCoinTosses(void);
void Ov002_CommandShowDestinyBoardLetter(void);
void Ov002_CommandShowDestinyBoardWin(void);
void Ov002_CommandShowDieRoll(void);
void Ov002_CommandShowDuelResult(void);
void Ov002_CommandShowExodiaWin(void);
void Ov002_CommandShowFinalCountdownWin(void);
void Ov002_CommandShowFriendshipScreen(void);
void Ov002_CommandShowFusion(void);
void Ov002_CommandShowFusionMaterial(void);
void Ov002_CommandShowHandCard(void);
void Ov002_CommandShowPrompt(void);
void Ov002_CommandShowResolvingLink(void);
void Ov002_CommandShowSummon(void);
void Ov002_CommandShowTarget(void);
void Ov002_CommandShowTimeUp(void);
void Ov002_CommandShowTributeSlot(void);
void Ov002_CommandWait(void);
void Ov002_CommandWaitForTurnDisplay(void);
void Ov002_QueueSendCardId(int player, int cardId);
void Ov002_QueueShowActiveCardEffects(int player, int cardId);
void Ov002_QueueShowCardEffect(int player, int cardId);
void Ov002_QueueShowHandCard(int player, int copy);
void Ov002_QueueShowTarget(int player, int area, int copy, int index);
void Ov002_QueueShowTargetAtDeckTop(int player);
void Ov002_QueueShowTargetCopy(int player, int area, int copy);
void Ov002_QueueShowTargetSlot(int player, int area);
void Ov002_QueueShowTargetZone(int player, int area);
void Ov002_QueueWait(int threshold);

#endif /* GAME_OV002_DISPLAY_COMMANDS_H_ */
