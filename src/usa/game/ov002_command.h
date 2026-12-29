/* The local queue and link message 7 carry the same eight bytes. */
#ifndef GAME_OV002_COMMAND_H_
#define GAME_OV002_COMMAND_H_

#include "game/ov002_command_ids.h"
#include "ov002_field.h"

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 10;                 /* Copy or index, depending on the move. */
} Ov002MoveLocation;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov002CardLocation;

/* P holds the command number and the player in bit 15. A, B and C depend on the handler. */
typedef struct Ov002Command {
    u16 p;
    union {
        u16 a;
        Ov002MoveLocation source;
        Ov002CardLocation placement;
    };
    union {
        u16 b;
        short delta;
        Ov002MoveLocation destination;
        Ov002CardLocation handPlacement;
    };
    u16 c;
} Ov002Command;

#define DUEL_QUEUE_CAPACITY 256
typedef struct {
    Ov002Command current;
    Ov002Command entries[DUEL_QUEUE_CAPACITY];
    u32 count;                      /* 0x808 */
    int active;                     /* 0x80c: dispatch again while set */
    union {
        int step;
        u32 ticks;
    };
    union {
        int remaining;
        int sourceArea;
        int scratch;
        u32 delay;
    };
    Ov002CardWord card;             /* 0x818: copy being moved, also labelled at 022cf088 */
} Ov002CommandQueue;              /* 0x81c bytes, cleared together at duel setup */

extern Ov002CommandQueue gOv002_CommandQueue;
#define COMMAND_QUEUE gOv002_CommandQueue
#define COMMAND COMMAND_QUEUE.current
#define COMMAND_PLAYER ((COMMAND.p & DUEL_CMD_PLAYER_BIT) != 0)

void Ov002_AppendStoredCommand(u16 command, u16 a, u16 b, u16 c);
void Ov002_CommandAddSlotEffect(void);
void Ov002_CommandAttackDirectly(void);
void Ov002_CommandAttackMonster(void);
void Ov002_CommandCalculateBattleDamage(void);
void Ov002_CommandCancelBattleDamage(void);
void Ov002_CommandCardActivation(void);
void Ov002_CommandChangeCounters(void);
void Ov002_CommandChangePosition(void);
void Ov002_CommandChangeTurn(void);
void Ov002_CommandClearPendingActivation(void);
void Ov002_CommandClearTurnFlags(void);
void Ov002_CommandCycleHandHighlight(void);
void Ov002_CommandEndBattleCalculation(void);
void Ov002_CommandEndBattlePhase(void);
void Ov002_CommandEnterBattlePhase(void);
void Ov002_CommandEnterDrawPhase(void);
void Ov002_CommandEnterEndPhase(void);
void Ov002_CommandEnterMainPhaseOne(void);
void Ov002_CommandEnterMainPhaseTwo(void);
void Ov002_CommandEnterStandbyPhase(void);
void Ov002_CommandFlipCard(void);
void Ov002_CommandGainLifePoints(void);
void Ov002_CommandLinkSlots(void);
void Ov002_CommandLoseDuel(void);
void Ov002_CommandLoseLifePoints(void);
void Ov002_CommandNegateAttack(void);
void Ov002_CommandRecordFusionMaterial(void);
void Ov002_CommandRemoveSlotEffect(void);
void Ov002_CommandResetAttacks(void);
void Ov002_CommandResumeBattleAtStepNine(void);
void Ov002_CommandSaveBattleSlot(void);
void Ov002_CommandSeekMarker(void);
void Ov002_CommandSeekMarkerOnReply(void);
void Ov002_CommandSetAttackUsed(void);
void Ov002_CommandSetDuelFlag(void);
void Ov002_CommandSetFieldSpell(void);
void Ov002_CommandSetHandOpen(void);
void Ov002_CommandSetLifePoints(void);
void Ov002_CommandSetPlayerFlag(void);
void Ov002_CommandSetSlotCounter(void);
void Ov002_CommandSetSlotFlag(void);
void Ov002_CommandSetSteelScorpionCount(void);
void Ov002_CommandSetUpCard(void);
void Ov002_CommandStartBattleCalculation(void);
void Ov002_CommandStartDuel(void);
void Ov002_CommandUpdateCounter(void);
void Ov002_CommandUpdateEffectNode(void);
void Ov002_CommandUpdateSummonFlags(void);
void Ov002_DispatchCommand(void);
Ov002Command *Ov002_GetStoredCommandStub(void);
int Ov002_IsAtEndOfStoredCommandsStub(void);
void Ov002_QueueStoredCommands(int allCommands);
void Ov002_ReceiveCommand(u16 command, u16 a, u16 b, u16 c);
int Ov002_RunCommandQueue(void);
int Ov002_RunReceivedCommand(void);

extern Ov002Command gOv002_CommandQueue_Entries[DUEL_QUEUE_CAPACITY];

#endif /* GAME_OV002_COMMAND_H_ */
