#include "../game/ov002_chain_state.h"
#include "../game/ov002_request.h"
#include "../game/ov002_start_effect.h"

typedef unsigned short u16;
int Ov002_StartAxeOfDespair(Ov002Effect *self, Ov002Effect *arg) {
    switch (gOv002_Chain.startState) {
    default: {
        int result = Ov002_StartOptionalActivation(self, arg);
        if (result != 1) {
            return result;
        }
        gOv002_Chain.startState = 10;
        return 0;
    }
    case 10:
        Ov002_RequestTributeChoice(self->player, 0xffff, 1);
        ++gOv002_Chain.startState;
        return 0;
    case 11:
        return 1;
    }
}
