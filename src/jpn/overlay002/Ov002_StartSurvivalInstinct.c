#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

typedef struct {
    char pad0[2];
    unsigned short bit0 : 1;
    unsigned short pad1 : 15;
    char pad4[4];
    unsigned short field8;
} S021fbd90;

typedef struct {
    char pad[0x5b4];
    int state;
} D022ce288;

extern D022ce288 data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int Ov002_GetListCardByOrder(int order);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player, int card, int opposing);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);

int Ov002_StartSurvivalInstinct(S021fbd90 *p) {
    unsigned int i;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        Ov002_ShowPrompt(p->bit0, MSG_REMOVE_FROM_GRAVE);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        Ov002_OpenCardList(p->bit0, LIST_ADJUSTED_ALL, *(unsigned short *)p, 0);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        func_ov002_021e2a4c();
        for (i = 0; i < data_ov002_022cf08c.dialogResult; i++) {
            Ov002_QueueRemoveFromPlayByGraveCopy(p->bit0, Ov002_GetListCardByOrder(i + 1), 0);
        }
        func_ov002_021e2b6c();
        p->field8 = data_ov002_022cf08c.dialogResult;
        return 1;
    }
    return 1;
}
