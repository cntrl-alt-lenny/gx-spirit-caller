#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern int Ov002_ResolveEffect(Ov002Effect *effect, int previous);
extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);

int Ov002_AnswerLinkResolveEffectRequest(void) {
    int index = EFFECTS.current;
    Ov002Effect *current = &LINKS[index];
    Ov002Effect *previous = index > 0 ? current - 1 : 0;

    switch (data_ov002_022cdb88.second.resolve) {
    case 0: {
        unsigned short next = data_ov002_022cdb88.second.resolve + 1;
        EFFECTS.resolveResult = 0x80;
        EFFECTS.targetIndex = 0;
        EFFECTS.dieAttempt = 0;
        data_ov002_022cdb88.second.resolve = next;
    }
    case 1:
        EFFECTS.effect = current;
        EFFECTS.resolveResult = Ov002_ResolveEffect(current, (int)previous);
        if (EFFECTS.resolveResult == 0) {
            data_ov002_022cdb96.resolve++;
        }
        return 0;
    case 2:
        Ov002_SendLinkMessage(LINK_RESOLVED, -1, previous ? previous : current,
                previous ? 2 * sizeof(Ov002Effect) : sizeof(Ov002Effect));
        return 1;
    }
    return 1;
}
