#include "../game/ov002_duel.h"

struct S0223dad0 {
    u16 id;
    u16 side:1;
    u16 rest:15;
    u16 pad;
    u16 lo:8;
    u16 hi:8;
    u16 arr[1];
};
struct Ov002Self;
struct State { char pad[0x5b8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_FitsUnusedOpponentMonsterZone(struct Ov002Self *self, int player, int idx);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, int filter);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_021d8680(int player, int area);
extern void Ov002_AppendEffectChoice(struct S0223dad0 *self, unsigned short val);
int Ov002_ChooseOjamaKing(struct S0223dad0 *self) {
    int a, b;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (Ov002_CountSlotsWhere(self, Ov002_FitsUnusedOpponentMonsterZone) == 0)
            return -1;
        Ov002_ShowPrompt(self->side, 0x9b);
        Ov002_StartKind10SlotSelection(self->side, self->id, (int)Ov002_FitsUnusedOpponentMonsterZone);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
    case 4:
        Ov002_StartSlotSelection(self->side, self->id, (int)Ov002_FitsUnusedOpponentMonsterZone);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (Ov002_IsTargetPicked() != 0) {
            a = data_ov002_022cf08c.selectedPlayer;
            b = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            func_ov002_021d8680(a, b);
            Ov002_AppendEffectChoice(self, (u16)((unsigned char)a | ((unsigned char)b << 8)));
            if (Ov002_CountSlotsWhere(self, Ov002_FitsUnusedOpponentMonsterZone) == 0)
                return 1;
            data_ov002_022ce1a8.state++;
            return 0;
        }
        if (self->hi != 0)
            return 1;
        data_ov002_022ce1a8.state--;
        return 0;
    }
    return 1;
}
