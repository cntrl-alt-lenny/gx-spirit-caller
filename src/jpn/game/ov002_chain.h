/* Pending effects move into the chain in order. Replies join it directly.
 * Each link runs Start and Choose on the way in, then Resolve in reverse order. */
#ifndef GAME_OV002_CHAIN_H_
#define GAME_OV002_CHAIN_H_

#include "ov002_card_tables.h"
#include "ov002_field.h"
#include "game/ov002_command_ids.h"
#include "game/card_ids.h"
#include "ov002_chain_state.h"

/* Shared markers can use another card's ID, even if that card is absent. */
enum {
    EFFECT_KEY_ACTIVATION = ROYAL_MAGICAL_LIBRARY, /* value is the activating copy */
    EFFECT_KEY_CHAIN_LENGTH = BLAST_ASMODIAN,
    EFFECT_KEY_TARGETED = SPIRIT_REAPER
};

enum { CARD_TYPE_SPELL = 0x16, CARD_TYPE_TRAP = 0x17 };
enum { NO_EFFECT_SLOT = 16 };

enum { QUEUE_PENDING = 0, APPEND_REPLY = 1 };
enum { SELECT_EVENT_REPLY = 4, SELECT_CHAIN_REPLY = 5, ACTION_ACTIVATE = 3 };

extern Ov002Effect gOv002_ChainLinks[];
#define EFFECTS gOv002_Chain
#define LINKS gOv002_ChainLinks

/* This interior label keeps the original references to the second halfword. */
typedef struct {
    u16 player : 1;
    u16 slot : 5;
    u16 : 10;
    u16 pad2[11];
} Ov002LinkLocation;
extern Ov002LinkLocation gOv002_Chain_LinkLocations[];

typedef int (*Ov002EffectHandler)(Ov002Effect *effect, Ov002Effect *previous);
typedef int (*Ov002SlotTest)(Ov002Effect *effect, int player, int slot);

const CardEffect *Ov002_FindEffectRecord(Ov002Effect *effect);

void Ov002_AppendChainReply(u32 trigger, int copy, void *previous);
int Ov002_BuildChain(void);
int Ov002_CanReplyToChainLink(Ov002Effect *link);
int Ov002_CanResolveLink(Ov002Effect *card);
int Ov002_CountPlayerSlotsWhere(void *effect, int player, Ov002SlotTest test);
int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
int Ov002_CountSlotsWhereExcept(void *effect, Ov002SlotTest test, int exceptLocation);
int Ov002_GetChainReplyActionMask(Ov002Effect *previousLink, int player, int area, u32 index);
u32 Ov002_GetSlotMaskWhere(void *effect, Ov002SlotTest test);
int Ov002_HasChainReply(Ov002Effect *link, int player, int applyFilter);
int Ov002_HasChooseEffectHandler(Ov002Effect *effect);
int Ov002_HasEventReply(int player, int applyFilter);
int Ov002_HasPendingEffectForCopy(int copy);
int Ov002_HasResolveEffectHandler(Ov002Effect *effect);
int Ov002_HasStartEffectHandler(Ov002Effect *effect);
int Ov002_IsActivationTimingAllowed(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_IsChainReplyException(u16 *linkId, int replyId);
u32 Ov002_IsEffectCopyQueued(u32 player, u32 slot, u32 copy);
int Ov002_IsSummonResponseCard(int a);
void Ov002_RecordSpellTrapActivation(Ov002Effect *link, int index);
int Ov002_ResolveChain(void);
int Ov002_ResolveEffect(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_RunCanActivateTest(Ov002Effect *effect, Ov002Effect *context);
int Ov002_RunChainReply(Ov002Effect *link, int side);
int Ov002_RunChainsAndEvents(void);
int Ov002_RunEffectChoice(Ov002Effect *effect, Ov002Effect *previous);
int Ov002_RunEventReplies(void);
int Ov002_ShouldHighlightChainCard(Ov002Effect *effect);
int Ov002_ShouldSendToGraveAfterChain(Ov002Effect *link);
int Ov002_ShouldShowChainActivation(Ov002Effect *link);
void Ov002_StartKind10SlotSelection(int player, int selectionCard, Ov002SlotTest filter);
int Ov002_StartPendingChain(void);
int Ov002_StartSummonResponseChain(void);

/* This label starts at the copy flags of the first link. */
extern struct {
    u16 : 6, copy : 9, : 1;
    char rest[sizeof(Ov002Effect) - sizeof(u16)];
} gOv002_ChainLinks_CopyFlags[];

#endif /* GAME_OV002_CHAIN_H_ */
