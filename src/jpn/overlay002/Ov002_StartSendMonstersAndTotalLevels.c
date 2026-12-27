#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short bit0:1;
    unsigned short rest:15;
    char pad4[4];
    unsigned short masks[2];
    unsigned short total;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
extern State data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_GetSlotLevel(int player, int slot);
extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);
extern int Ov002_EffectFitsUnmarkedSlot(void *effect, int player, int slot);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
int Ov002_StartSendMonstersAndTotalLevels(Self *p) {
    int slot, bit;
    switch(data_ov002_022ce1a8.state) {
    case 0:
        p->masks[1] = 0;
        p->masks[0] = 0;
        p->total = 0;
        Ov002_ShowPrompt(p->bit0, MSG_SEND_TO_GRAVE);
        data_ov002_022ce1a8.state++;
    case 1:
        Ov002_StartSlotSelection(p->bit0, p->f0, (int)Ov002_EffectFitsUnmarkedSlot);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        if(Ov002_IsTargetPicked()) {
            slot = data_ov002_022cf08c.selectedPlayer;
            bit = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            p->total += Ov002_GetSlotLevel(slot, bit);
            p->masks[slot] |= 1 << bit;
            if(Ov002_CountSlotsWhere(p, Ov002_EffectFitsUnmarkedSlot) == 0) {
                data_ov002_022ce1a8.state++;
                return 0;
            } else {
                data_ov002_022ce1a8.state--;
                return 0;
            }
        } else {
            if(p->total == 0) { data_ov002_022ce1a8.state = 0; return 0; }
            data_ov002_022ce1a8.state++;
            return 0;
        }
    case 3:
        Ov002_SendSlotsWithoutSourceId((unsigned short *)p, p->masks[0] | (p->masks[1] << 16));
        data_ov002_022ce1a8.state++;
        return 0;
    }
    return 1;
}
