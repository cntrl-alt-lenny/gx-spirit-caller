#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern int Ov002_RunEffectChoice(void *effect, int previous);
extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);

int Ov002_AnswerLinkChooseTargetsRequest(void) {
    int index = EFFECTS.current;
    Ov002Effect *current = &LINKS[index];
    Ov002Effect *previous = index > 0 ? current - 1 : 0;

    if (previous && previous->id == 0) {
        previous = 0;
    }
    switch (data_ov002_022cdb88.second.choose) {
    case 0: {
        unsigned short next = data_ov002_022cdb88.second.choose + 1;
        EFFECTS.choiceState = 0;
        EFFECTS.handlerState = 0;
        data_ov002_022cdb88.second.choose = next;
    }
    case 1: {
        int result;
        EFFECTS.effect = current;
        result = Ov002_RunEffectChoice(current, (int)previous);
        if (result != 0) {
            unsigned short done = result > 0 ? 1 : 0;
            current->choiceOK = done;
            data_ov002_022cdb96.choose++;
        }
        return 0;
    }
    case 2:
        Ov002_SendLinkMessage(LINK_CHOSEN, -1, current, sizeof(Ov002Effect));
        return 1;
    }
    return 1;
}
