#include "../game/ov002_chain.h"

extern int Ov002_IsSummonResponseCard(int a);
extern void Ov002_CopyDuelBytes(void *destination, const void *source, int size);

/* A summon takes only the first eligible pending effect. */
int Ov002_StartSummonResponseChain(void) {
    unsigned int i;

    i = 0;
    EFFECTS.count = 0;
    for (; i < EFFECTS.pendingCount; i++) {
        if (Ov002_IsSummonResponseCard(EFFECTS.pending[i].id)) {
            Ov002_CopyDuelBytes(&LINKS[EFFECTS.count++], &EFFECTS.pending[i], sizeof(Ov002Effect));
            for (; i < EFFECTS.pendingCount - 1; i++) {
                Ov002_CopyDuelBytes(&EFFECTS.pending[i], &EFFECTS.pending[i + 1],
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
