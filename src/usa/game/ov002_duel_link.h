/* Exchange duel messages and replies between players. */
#ifndef GAME_OV002_DUEL_LINK_H_
#define GAME_OV002_DUEL_LINK_H_

#include "ov002_effect.h"

void Ov002_AdjustLinkMessageBalance(int message, int sending);
int Ov002_AnswerLinkChooseTargetsRequest(void);
int Ov002_AnswerLinkReplyRequest(void);
int Ov002_AnswerLinkResolveEffectRequest(void);
int Ov002_AnswerLinkStartEffectRequest(void);
int Ov002_IsAdjustedLinkBalancePositive(void);
int Ov002_IsDuelLinkConnected(void);
int Ov002_IsRemoteEffect(Ov002Effect *self);
int Ov002_ReceiveDuelLinkData(void *buffer);
int Ov002_ReceiveLinkMessage(void);
int Ov002_SendDuelLinkData(void *packet, int byteCount);
void Ov002_SendLinkEvents(int askForReply);
void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);
void Ov002_SendShortLinkMessage(int message, int first, int second, int third);

#endif /* GAME_OV002_DUEL_LINK_H_ */
