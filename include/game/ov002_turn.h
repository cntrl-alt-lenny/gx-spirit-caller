#ifndef GAME_OV002_TURN_H_
#define GAME_OV002_TURN_H_

#include "ov002_field.h"
#include "ov002_command.h"
#include "ov002_duel_info.h"
#include "ov002_turn_view.h"
#include "ov002_command_ids.h"

#define TURN data_ov002_022d016c

/* The label the original uses for a request's values and the reply to them. They are
 * TURN.requestValues and TURN.replyValues, reached from a base inside the same state. */
typedef struct {
    char pad0[0xa0];
    u16 values[8];
    u16 reply[8];
} Ov002RequestAndReply;
extern Ov002RequestAndReply gOv002_DuelRequestAndReply;
#define REQUEST gOv002_DuelRequestAndReply

#include "ov002_player_types.h"
#define DUEL_INFO gOv002_DuelInfo
#define PLAYER_TYPE gOv002_PlayerTypes

/* Player types. A stored player's duel comes from Ov002_QueueStoredCommands. */
enum { HUMAN_PLAYER = 0, COMPUTER_PLAYER = 1, REMOTE_PLAYER = 2, STORED_PLAYER = 3 };
/* DUEL.selectedAction: the draw, then one action for each phase. ACTION_ACTIVATE is in
 * ov002_chain.h and PICK_TARGET in ov002_battle.h. */
enum { PUZZLE_DUEL = 3, ACTION_DRAW = 12, PHASE_ACTION_BASE = 13 };
enum { WIN_LOCAL = 1, WIN_OTHER = 2, WIN_DRAW = 3 };
enum { EVENT_DRAW = 1, EVENT_STANDBY, EVENT_TO_BATTLE, EVENT_TO_END, EVENT_END_PHASE };

/* Message numbers are independent of duel commands. Message 7 carries a command. */
enum {
    LINK_END = 1,
    LINK_RESULT,
    LINK_RESULT_ACK,
    LINK_COMMAND = 7,
    LINK_COMMAND_ACK,
    LINK_EVENT,
    LINK_EVENT_GROUP,
    LINK_EVENTS,
    LINK_ASK_EVENT_REPLY,
    LINK_PASS_EVENT,
    LINK_EVENT_REPLY,
    LINK_ASK_CHAIN_REPLY,
    LINK_PASS_CHAIN,
    LINK_CHAIN_REPLY,
    LINK_CHAIN_ENTRY,
    LINK_CURRENT_INDEX,
    LINK_QUEUE_EFFECT,
    LINK_BEGIN_PLACEMENT,
    LINK_SELECTION,
    LINK_PLACEMENT_ACK,
    LINK_RESOLVE,
    LINK_RESOLVED,
    LINK_CHOOSE,
    LINK_CHOSEN,
    LINK_START,
    LINK_STARTED,
    LINK_REQUEST,
    LINK_ANSWER
};

typedef struct {
    u16 message;
    u16 args[383];
    union {
        u32 flags;
        struct {
            u32 resultReady : 1;
            u32 placementDone : 1;
            u32 commandReceived : 1;
            u32 commandReady : 1;
            u32 : 1;
            u32 replyReady : 1;
            u32 : 3;
            u32 answerReady : 1;
            u32 : 1;
            u32 choiceDone : 1;
            u32 : 1;
            u32 startDone : 1;
            u32 : 1;
            signed int balance : 4;
            u32 : 13;
        };
    };
    char pad304[12];
} Ov002LinkBuffer;

extern Ov002LinkBuffer gOv002_LinkBuffer;
extern Ov002Command gOv002_ReceivedCommand;
#define LINK_BUFFER gOv002_LinkBuffer

/* Link requests reset one byte at a time. The handlers also address each
 * halfword through its own label. */
typedef struct {
    u16 commandStep : 8;
    u16 start : 8;
} Ov002LinkStart;
typedef struct {
    u16 choose : 8;
    u16 resolve : 8;
} Ov002LinkChoiceResolve;
extern struct {
    u32 : 15;
    signed int balance : 4;
    u32 : 13;
    Ov002Command command;
    Ov002LinkStart first;
    Ov002LinkChoiceResolve second;
} gOv002_LinkState;
extern Ov002LinkStart gOv002_LinkHandlerStep;
extern Ov002LinkChoiceResolve gOv002_LinkAnswerSteps;

enum {
    LINK_PLACEMENT_DONE = 2,
    LINK_COMMAND_DONE = 8,
    LINK_REPLY_REQUESTED = 0x10,
    LINK_REPLY_READY = 0x20,
    LINK_ANSWER_READY = 0x200,
    LINK_CHOICE_REQUESTED = 0x400,
    LINK_CHOICE_DONE = 0x800,
    LINK_START_REQUESTED = 0x1000,
    LINK_START_DONE = 0x2000,
    LINK_RESOLUTION_REQUESTED = 0x4000
};

void Ov002_ChooseAreaAction(int unused, int player, int area);
struct SoundEntry *Ov002_ConfirmPhaseChoice(void *menu, int phase);
void Ov002_ConfirmSurrender(void);
void Ov002_DiscardHandCardForHandLimit(int player, int handIndex);
int Ov002_EnforceEndPhaseHandLimit(int turnPlayer);
void Ov002_EnterPhase(int phase);
int Ov002_FinishTurn(void);
void Ov002_RunAreaAction(int player, int area, int cardId, int copy);
int Ov002_RunAttributeRequest(int player, int effectId, int options);
int Ov002_RunCardListChoiceRequest(int player, int effectId);
int Ov002_RunCardPromptRequest(int player, int effectId, int value);
int Ov002_RunChangeControlRequest(int recipient, int sourceSlot);
int Ov002_RunChooseHandCardRequest(int player, int effectId);
int Ov002_RunChooseOtherHandCardRequest(int player, int effectId, int reveal);
int Ov002_RunCoinTossRequest(void);
int Ov002_RunDamageStepRequest(int player, int setAttackUsed);
int Ov002_RunDiceRollRequest(void);
int Ov002_RunDrawPhase(void);
int Ov002_RunDuelPlayStep(void);
int Ov002_RunDuelResultStep(void);
int Ov002_RunDuelStep(void);
int Ov002_RunEffectTargetRequest(int player, int effectId, int argument);
int Ov002_RunEndPhase(void);
int Ov002_RunGraveCardChoiceRequest(int player, int effectId, int filter);
int Ov002_RunHandDiscardOrSendRequest(int side, int count, int flags);
int Ov002_RunLinkEffectRequests(void);
int Ov002_RunMainAndBattlePhases(void);
int Ov002_RunMonsterTypeRequest(int player, int effectId);
int Ov002_RunNumberRequest(int player, int effectId, int amount);
int Ov002_RunPlayerRequest(void);
int Ov002_RunRandomHandChoiceRequest(int side, int flag, int count);
int Ov002_RunRandomHandSendRequest(int side, int opposingEffect, int count, int discard);
int Ov002_RunRemoteTurn(void);
int Ov002_RunSelectedAction(void);
int Ov002_RunShowOtherDeckRequest(int player);
int Ov002_RunShowSelectionRequest(int player, int effectId, int selection);
int Ov002_RunStandbyPhase(void);
int Ov002_RunTributeChoiceRequest(int player, int excludedLocation, int count);
int Ov002_RunTurnStep(void);
int Ov002_RunVanitysCallRequest(int unusedPlayer, int linkCount);
void Ov002_SelectPhase(int phase);
int Ov002_StartTurn(void);

extern u16 gOv002_LinkBuffer_Args[383];

#endif /* GAME_OV002_TURN_H_ */
