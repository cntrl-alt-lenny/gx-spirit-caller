#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f_0;
    unsigned short b0 : 1;
    unsigned short _rest2 : 15;
} Ov002Self_02244bb0;

typedef struct {
    char _pad0[0x5b8];
    int f_5b8;
} Ov002Ce288_02244bb0;
extern Ov002Ce288_02244bb0 data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_FitsUnusedOpponentSpellZone(void *self, int arg1, int arg2);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, int (*filter)(void *self,
        int arg1, int arg2));
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_021d8680(int player, int area);
extern void Ov002_AppendEffectChoice(Ov002Self_02244bb0 *self, unsigned short val);

int Ov002_ChooseSeismicShockwave(Ov002Self_02244bb0 *self) {
    switch (data_ov002_022ce1a8.f_5b8) {
    case 0:
        Ov002_ShowPrompt(self->b0, 0x144);
        /* fall through */
    case 2:
    case 4:
        Ov002_StartKind10SlotSelection(self->b0, self->f_0, Ov002_FitsUnusedOpponentSpellZone);
        data_ov002_022ce1a8.f_5b8++;
        return 0;

    case 1:
    case 3:
    case 5:
        if (Ov002_IsTargetPicked()) {
            int a = data_ov002_022cf08c.selectedPlayer;
            int b = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            func_ov002_021d8680(a, b);
            Ov002_AppendEffectChoice(self, (unsigned short)((unsigned char)a | ((unsigned char)b << 8)));
            data_ov002_022ce1a8.f_5b8++;
            return 0;
        } else {
            data_ov002_022ce1a8.f_5b8--;
            return 0;
        }

    default:
        return 1;
    }
}
