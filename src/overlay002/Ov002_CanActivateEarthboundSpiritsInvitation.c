#include "ov002_core.h"

extern int Ov002_CanActivateOnOpposingAttack(void *effect, int);
extern int Ov002_CountAttackTargets(int a, int b);
extern int func_ov002_021c034c(int a, int b, int c);

int Ov002_CanActivateEarthboundSpiritsInvitation(void *arg0, int arg1) {
    if (Ov002_CanActivateOnOpposingAttack(arg0, arg1) == 0)
        goto fail;
    {
        int r = Ov002_CountAttackTargets(*(int *)(gOv002_Battle), *(int *)(gOv002_Battle + 0x1c));
        if (r >= 2)
            return 1;
        if (r == 0)
            goto fail;
        if (func_ov002_021c034c(*(int *)(gOv002_Battle), *(int *)(gOv002_Battle + 0x1c), 1) == 1)
            return 1;
    }
fail:
    return 0;
}
