#ifndef GAME_OV002_TURN_H_
#define GAME_OV002_TURN_H_

#include "ov002_field.h"
#include "game/ov002_command_ids.h"

/* Some functions address the duel through a label 0x1000 bytes into it.
 * The offsets here are relative to that label, not the start of Ov002Duel. */
typedef struct {
    char pad0[0xd0];
    u32 flags;
    u32 leavingSlots;               /* 0xd4: DUEL.leavingSlots */
    char padd8[8];
    int over;
    char pade4[0xc00];
    u32 randomSeed;
    int serial;
    int turnPlayer;                 /* 0xcec */
    u32 turnCount;
    int timeUpTurn;
    int phase;
    int savedPhase;
    int winner;
    int duelKind;
    int lethalCard;
    int linked;                     /* 0xd0c */
    int linkEnded;
    int idle;
    int duelStep;
    int turnStep;
    u32 stepState;
    u32 phaseSubstep;
    u32 scanIndex;
    u32 battleStep;
    char padd30[12];
    int recheckField;
    int recheckCount;
    int dialogResult;
    union {
        char padd48[8];
        struct { int selectionKind, selectionActive; };
    };
    int selectionDone;
    int actionRunning;
    int selectionCard;
    int selectedId;
    int selectedCopy;
    int selectedAction;
    int actionState;
    int selectionPlayer;
    int selectedPlayer;
    u32 selectedArea;
    int selectedIndex;
    char padd7c[4];
    union { int unkd80, actionBlockReason; };
    char padd84[8];
    int requestRemote;              /* 0xd8c */
    int requestActive;
    int requestPlayer;
    u32 requestKind;
    int requestState;
    u16 requestValues[8];
    u16 replyValues[8];
} Ov002TurnView;

extern Ov002TurnView data_ov002_022d008c;
#define TURN data_ov002_022d008c

/* The label the original uses for a request's values and the reply to them. They are
 * TURN.requestValues and TURN.replyValues, reached from a base inside the same state. */
typedef struct {
    char pad0[0xa0];
    u16 values[8];
    u16 reply[8];
} Ov002RequestAndReply;
extern Ov002RequestAndReply gOv002_DuelRequestAndReply;
#define REQUEST gOv002_DuelRequestAndReply

typedef struct {
    union { int unk0, randomSeed; };
    int localPlayer;
    int playerType[2];
    int startingPlayer;             /* 0x10: as gSharedState.firstPlayer */
    char pad14[0x210];
    int winner;
    int result;
} Ov002DuelInfo;

extern Ov002DuelInfo gOv002_DuelInfo;
extern int gOv002_PlayerTypes[];
#define DUEL_INFO gOv002_DuelInfo
#define PLAYER_TYPE gOv002_PlayerTypes

enum { COMPUTER_PLAYER = 1, REMOTE_PLAYER = 2 };
enum { PUZZLE_DUEL = 3, PHASE_ACTION_BASE = 13 };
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
            u32 : 3;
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
#define LINK_BUFFER gOv002_LinkBuffer

/* Link requests reset one byte at a time. The handlers also address each
 * halfword through its own label. */
typedef struct {
    u16 : 8;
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
    char pad4[8];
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

#endif /* GAME_OV002_TURN_H_ */
