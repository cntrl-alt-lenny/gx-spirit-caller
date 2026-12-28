#include "../game/ov002_dialog.h"

typedef struct {
    char _pad00[0xd4];
    int inputDelay;
} StateA;
typedef struct {
    char _pad00[0x52];
    unsigned short held;
} InputState;
extern StateA gOv002_DuelScene;
extern InputState gKeys;
extern int Ov002_IsDialogBlocking(Ov002Dialog *dialog);
extern int Ov002_HitTestDialog(Ov002Dialog *dialog, int currentPoint);
extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);

static inline int state_active(void) {
    return (gOv002_DuelScene.inputDelay > 0);
}

int Ov002_DoesDialogCaptureInput(Ov002Dialog *dialog) {
    if (!Ov002_IsDialogBlocking(dialog)) {
        return 0;
    }
    switch (state_active()) {
    case 0:
        if (Touch_IsHeld() || Touch_IsReleased()) {
            if (!Ov002_HitTestDialog(dialog, 0)) {
                return 0;
            }
        }
        if (gKeys.held & 0x300) {
            return 0;
        }
    }
    return 1;
}
