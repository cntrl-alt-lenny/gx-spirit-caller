#include "../game/ov002_chain.h"
#include "../game/ov002_summon.h"

extern int Ov002_RunEventReplies(void);
extern int Ov002_ResolveChain(void);
extern int Ov002_BuildChain(void);
extern int Ov002_StartSummonResponseChain(void);

int Ov002_RunSummonResponses(void) {
    switch (SUMMON.part1) {
    case 0:
        if (EFFECTS.awaitingReply != 0) {
            return Ov002_RunEventReplies();
        }
        SUMMON.part1++;
    case 1:
        if (EFFECTS.resolving != 0) {
            return Ov002_ResolveChain();
        }
        gOv002_Summon_Phase.responseStep++;
    case 2:
        if (EFFECTS.building == 0 && EFFECTS.pendingCount != 0) {
            Ov002_StartSummonResponseChain();
        }
        gOv002_Summon_Phase.responseStep++;
    case 3:
        if (EFFECTS.building != 0) {
            return Ov002_BuildChain();
        }
        gOv002_Summon_Phase.responseStep++;
    case 4:
        if (EFFECTS.resolving != 0) {
            return Ov002_ResolveChain();
        }
        gOv002_Summon_Phase.responseStep++;
    }
    return 0;
}
