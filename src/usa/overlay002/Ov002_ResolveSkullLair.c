#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Arg {
    u16 f0;
    u16 player:1; u16 kind:5; u16 pad2:10;
    u16 a:1; u16 b:1; u16 c:1; u16 pad4:3; u16 key:9; u16 pad5:1;
    u16 f6; u16 f8;
};
struct State { char pad[0x5a8]; int state; };

extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_DestroySlot(int arg0, int arg1, int arg2);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_CountFittingSlots(void *effect);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
int Ov002_ResolveSkullLair(struct Arg *p) {
    int key;
    Ov002CardWord *row;
    if (p->c) return 0;
    key = p->key;
    row = &data_ov002_022cf08c.players[p->player & 1].slots[p->kind].card;
    if (key != row->index * 2 + row->player) return 0;
    if (p->f8 == 0) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_CountFittingSlots(p) == 0) return 0;
        if (data_ov002_022cd664[p->player] == 1) {
            int j;
            int i;
            for (i=0; i<2; i++) {
                int player = p->player ^ (i == 0 ? 1 : 0);

                for (j=0; j<=4; j++) {
                    if (Ov002_EffectStillFitsSlot((int)p,player,j)) {
                        Ov002_DestroySlot((int)p,player,j);
                        return 0;
                    }
                }
            }
            return 0;
        }
        Ov002_ShowPrompt(p->player,MSG_DESTROY_MONSTER);
        Ov002_StartSlotSelection(p->player,p->f0,(int)Ov002_EffectStillFitsSlot);
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked() == 0) return 0x80;
        Ov002_DestroySlot((int)p,data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
        return 0;
    default: return 0;
    }
}
