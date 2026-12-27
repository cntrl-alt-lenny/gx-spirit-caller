#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short side : 1;
    unsigned short rest : 15;
    unsigned short unk4, unk6;
    unsigned short bits, count;
    unsigned short masks[2];
} Entry;
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern unsigned int Ov002_GetSlotAttributeMask(unsigned int a, unsigned int b);
extern unsigned int Ov002_CountSetBits(unsigned int bits);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
extern int Ov002_IsUnselectedStatTribute(void *a, int b, int c);
extern int Ov002_StartScreenCommand(int command, int args, int c, int d);
int Ov002_StartElementalBurst(Entry *p) {
    int side, index;
    unsigned int bits;
    Ov002Slot *slot;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        p->bits = 0;
        p->count = 0;
        p->masks[1] = 0;
        p->masks[0] = 0;
        Ov002_ShowPrompt(p->side, MSG_CHOOSE_TRIBUTE);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        Ov002_StartSlotSelection(p->side, p->id, (int)Ov002_IsUnselectedStatTribute);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            side = data_ov002_022cf08c.selectedPlayer;
            index = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            bits = Ov002_GetSlotAttributeMask(side, index);
            (&p->bits)[side + 2] |= 1 << index;
            slot = data_ov002_022cf08c.players[side & 1].slots;
            Ov002_StartScreenCommand(0x28, side, index, slot[index].card.index * 2 + slot[index].card.player);
            if ((int)Ov002_CountSetBits(bits) > 1) p->count++;
            else p->bits |= bits;
            if ((int)(p->count + Ov002_CountSetBits(p->bits)) >= 4) {
                Ov002_TributeOwnSlots(p->side, p->masks[0] | (p->masks[1] << 16));
                return 1;
            }
            data_ov002_022ce1a8.state--;
            return 0;
        }
        Ov002_StartScreenCommand(0x29, 0, 0, 0);
        data_ov002_022ce1a8.state = 0;
        return 0;
    default:
        return 0;
    }
}
