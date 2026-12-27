#include "game/ov002_choice_ids.h"

typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
    unsigned short low6 : 6;
    unsigned short value : 9;
    unsigned short top : 1;
} S021ff400;
extern int Ov002_CanActivateSpecialSummonFromList(S021ff400 *effect, int unused1);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing);
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce288;
int Ov002_StartKingOfTheSkullServants(S021ff400 *p, int arg) {
    switch (data_ov002_022ce288.state) {
    case 0:
        if (Ov002_CanRemoveFromGrave(p->bit0, p->bit0) == 0) return -1;
        if (Ov002_CanActivateSpecialSummonFromList(p, arg) == 0) return -1;
        Ov002_ShowPrompt(p->bit0, MSG_REMOVE_FROM_GRAVE);
        data_ov002_022ce288.state++;
        return 0;
    case 1:
        Ov002_OpenCardList(p->bit0, LIST_CHOOSE_ONE, p->w0, p->value);
        data_ov002_022ce288.state++;
        return 0;
    case 2:
        Ov002_QueueRemoveFromPlayByGraveCopy(p->bit0, Ov002_GetChosenListCard(), 0);
        data_ov002_022ce288.state++;
        return 0;
    default:
        return 1;
    }
}
