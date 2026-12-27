#include "../game/ov002_chain.h"

extern int func_ov002_021b4a84(int);
extern void Ov002_CopyDuelBytes(int destination, int source, int size);

/* A summon takes only the first eligible pending effect. */
int Ov002_StartSummonResponseChain(void) {
    unsigned int i;

    i = 0;
    EFFECTS.count = 0;
    for (; i < EFFECTS.pendingCount; i++) {
        if (func_ov002_021b4a84(EFFECTS.pending[i].id)) {
            Ov002_CopyDuelBytes(
                    (int)&LINKS[EFFECTS.count++], (int)&EFFECTS.pending[i], sizeof(Ov002Effect));
            for (; i < EFFECTS.pendingCount - 1; i++) {
                Ov002_CopyDuelBytes((int)&EFFECTS.pending[i], (int)&EFFECTS.pending[i + 1],
                        sizeof(Ov002Effect));
            }
            EFFECTS.pendingCount--;
            break;
        }
    }
    EFFECTS.building = EFFECTS.count > 0 ? 1 : 0;
    EFFECTS.buildState = 0;
    return 1;
}
