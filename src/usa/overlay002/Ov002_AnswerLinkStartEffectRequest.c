#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern int Ov002_StartEffect(void *effect, int previous);
extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);

int Ov002_AnswerLinkStartEffectRequest(void) {
    int index = EFFECTS.current;
    Ov002Effect *current = &LINKS[index];
    Ov002Effect *previous = index > 0 ? current - 1 : 0;

    switch (data_ov002_022cdb88.first.start) {
    case 0: {
        unsigned short next = data_ov002_022cdb88.first.start + 1;
        EFFECTS.startState = 0;
        EFFECTS.handlerState = 0;
        data_ov002_022cdb88.first.start = next;
    }
    case 1: {
        int result;
        EFFECTS.effect = current;
        result = Ov002_StartEffect(current, (int)previous);
        if (result != 0) {
            unsigned short done = result > 0 ? 1 : 0;
            current->startOK = done;
            data_ov002_022cdb94.start++;
        }
        return 0;
    }
    case 2:
        Ov002_SendLinkMessage(LINK_STARTED, -1, current, sizeof(Ov002Effect));
        return 1;
    }
    return 1;
}
