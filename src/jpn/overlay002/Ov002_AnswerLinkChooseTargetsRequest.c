#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern int Ov002_RunEffectChoice(Ov002Effect *effect, Ov002Effect *previous);
extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);

int Ov002_AnswerLinkChooseTargetsRequest(void) {
    int index = EFFECTS.current;
    Ov002Effect *current = &LINKS[index];
    Ov002Effect *previous = index > 0 ? current - 1 : 0;

    if (previous && previous->id == 0) {
        previous = 0;
    }
    switch (gOv002_LinkState.second.choose) {
    case 0: {
        unsigned short next = gOv002_LinkState.second.choose + 1;
        EFFECTS.choiceState = 0;
        EFFECTS.handlerState = 0;
        gOv002_LinkState.second.choose = next;
    }
    case 1: {
        int result;
        EFFECTS.effect = current;
        result = Ov002_RunEffectChoice(current, previous);
        if (result != 0) {
            unsigned short done = result > 0 ? 1 : 0;
            current->choiceOK = done;
            gOv002_LinkAnswerSteps.choose++;
        }
        return 0;
    }
    case 2:
        Ov002_SendLinkMessage(LINK_CHOSEN, -1, current, sizeof(Ov002Effect));
        return 1;
    }
    return 1;
}
