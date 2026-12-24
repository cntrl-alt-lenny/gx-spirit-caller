#include "../game/ov002_duel.h"

struct EventState {
    int player;
    char pad[0x10];
    int active;
    int pad2;
    int value;
};

extern struct EventState gOv002_Battle;
extern void Ov002_QueueSetDuelFlag(int bit, int val);
extern void Ov002_QueueSetPlayerFlag(int arg0, int arg1, int arg2);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern int Ov002_RunBattleStep(int a);

int Ov002_RunDamageStepRequest(int a, int b)
{
    switch (data_ov002_022cf08c.requestState) {
    case 0:
        data_ov002_022cf08c.battleStep = 6;
        data_ov002_022cf08c.battleStepState = 1;
        Ov002_QueueSetDuelFlag(0, 1);
        Ov002_QueueSetPlayerFlag(a, 0x13, 1);
        if (b != 0) {
            Ov002_QueueCommand((unsigned short)((gOv002_Battle.player != 0 ? 0x8000 : 0) | 0x1b), (unsigned short)gOv002_Battle.value, 1, 0);
        }
        gOv002_Battle.active = 1;
        data_ov002_022cf08c.requestState++;
        break;
    case 1:
        Ov002_RunBattleStep(a);
        return data_ov002_022cf08c.battleStep >= 9;
    }
    return 0;
}
