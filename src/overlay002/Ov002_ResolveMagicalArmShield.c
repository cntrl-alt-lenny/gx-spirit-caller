#include "game/ov002_command_ids.h"

typedef unsigned short u16;
typedef unsigned char u8;
struct node;
struct Node;
struct Obj { u16 id; u16 side:1; u16 rest:15; u16 a:2; u16 skip:1; u16 b:13; };
extern char data_ov002_022ce288[];
extern char data_ov002_022d016c[];
extern char data_ov002_022d0e6c[];
extern int gOv002_Battle[];
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_CanActivateOnOpposingAttack(void *effect, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_RequestChangeControl(int player, int slot);
extern int func_ov002_021be384(int a0, int a1, int a2);
extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);
extern void Ov002_RequestDamageStep(unsigned int markAttackUsed);
int Ov002_ResolveMagicalArmShield(struct Obj *p, int arg1) {
    int x, y;
    int pair = Ov002_GetTargetSlot((struct node *)p, 0);
    x = (u8)pair;
    y = (u8)((u16)pair >> 8);
    if (p->skip) return 0;
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 0x80:
        if (Ov002_CanActivateOnOpposingAttack(p, arg1) == 0) return 0;
        if (*(unsigned int *)(data_ov002_022d016c + 0xd0) & 1) return 0;
        if (!((*(unsigned int *)(data_ov002_022d016c + 0xd0) >> 1) & 1)) return 0;
        if (Ov002_IsTargetStillThere((struct Node *)p, 0, 0) == 0) return 0;
        if (Ov002_EffectStillFitsSlot((int)p, x, y) == 0) return 0;
        Ov002_QueueAddSlotEffect(x, y, p->id, 1, p->side);
        Ov002_RequestChangeControl(x, y);
        return 0x7f;
    case 0x7f:
        if (*(u16 *)(data_ov002_022d0e6c + 0xb0) == 0xffff) return 0;
        if (func_ov002_021be384(gOv002_Battle[0], gOv002_Battle[7], 0) == 0) return 0;
        Ov002_QueueCommand((u16)((1 - p->side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_ATTACK_MONSTER),
                (u16)gOv002_Battle[7], *(u16 *)(data_ov002_022d0e6c + 0xb0), p->side);
        return 0x7e;
    case 0x7e:
        Ov002_RequestDamageStep(1);
        return 0;
    }
    return 0;
}


