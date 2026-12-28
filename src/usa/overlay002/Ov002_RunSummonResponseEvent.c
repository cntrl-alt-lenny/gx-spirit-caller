#include "../game/ov002_summon.h"
#include "../game/ov002_chain.h"

typedef union {
    Ov002SummonEvent fields;
    u32 value;
} SummonMessage;
extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);
extern void Ov002_RecordEvent(int event, u32 details);
extern int Ov002_RunSummonResponses(void);

int Ov002_RunSummonResponseEvent(int event) {
    SummonMessage message;

    switch (SUMMON.phase) {
    case 3:
        if (EFFECTS.count > 1) {
            SUMMON.phase = 8;
            return 0;
        }
        if (SLOT(SUMMON.player, SUMMON.slot).card.id == 0) {
            return 1;
        }
        SUMMON.part1 = 0;
        SUMMON.part2 = 0;
        gOv002_Summon_Phase.phase++;
        if (DUEL.linked != 0 && PLAYER_TYPE[DUEL.turnPlayer] == REMOTE_PLAYER) {
            Ov002_SendLinkMessage(LINK_SELECTION, -1, &SUMMON, sizeof(SUMMON));
            SUMMON.choosingSummon = 0;
            SUMMON.placingSummon = 0;
            return 0;
        }
    case 4:
        EFFECTS.eventCount = 0;
        message.fields.player = SUMMON.player;
        message.fields.slot = SUMMON.slot;
        message.fields.copy = COPY(SLOT(message.fields.player, message.fields.slot).card);
        message.fields.faceUp = SLOT(message.fields.player, message.fields.slot).faceUp & 1;
        message.fields.position =
                SLOT(message.fields.player, message.fields.slot).battlePosition & 1;
        message.fields.opposingSide = (SUMMON.flags & OPPOSING_SIDE) > 0;
        message.fields.flag17 = (SUMMON.flags & SUMMON_FLAG_0) > 0;
        message.fields.distinct = SUMMON.distinct;
        Ov002_RecordEvent((u16)event, message.value);
        SUMMON.phase = 7;
    case 7:
        if (Ov002_RunSummonResponses() == 0) {
            SUMMON.phase = 8;
        }
        return 0;
    }
    return 1;
}
