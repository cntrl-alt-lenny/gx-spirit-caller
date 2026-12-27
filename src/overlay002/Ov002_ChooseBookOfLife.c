#include "game/ov002_choice_ids.h"
#include "game/ov002_areas.h"

typedef unsigned short u16;
struct SelfDE04 {
    u16 f0;
    u16 side : 1;
    u16 rest : 15;
    u16 f4;
    union U6 { u16 raw; struct { u16 byte0:8; u16 byte1:8; } b; } f6;
};
struct State { char pad[0x5b8]; int state; };
extern struct State data_ov002_022ce288;
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_AddListTarget(struct SelfDE04 *self, int arg1, int arg2, int arg3);
extern int Ov002_CountListableCards(int player, int card, int filter);
int Ov002_ChooseBookOfLife(struct SelfDE04 *self) {
    switch (data_ov002_022ce288.state) {
    case 0:
        if (Ov002_CountListableCards(self->side, self->f0, 0) == 0) return -1;
        if (Ov002_CountListableCards(self->side, self->f0, 1) == 0) return -1;
        Ov002_ShowPrompt(self->side, MSG_LIST_TARGET);
        data_ov002_022ce288.state++;
        return 0;
    case 1:
        Ov002_OpenCardList(self->side, LIST_CHOOSE_ONE, self->f0, 0);
        data_ov002_022ce288.state++;
        return 0;
    case 2: {
        int *a = Ov002_GetChosenListCard();
        int *b = Ov002_GetChosenListCard();
        int *c = Ov002_GetChosenListCard();
        Ov002_AddListTarget(self, (unsigned)(*a << 18) >> 31, GRAVE,
            ((unsigned)(*c << 2) >> 24) * 2 + ((unsigned)(*b << 18) >> 31));
        data_ov002_022ce288.state++;
        return 0;
    }
    case 3:
        Ov002_ShowPrompt(self->side, MSG_REMOVE_FROM_GRAVE);
        data_ov002_022ce288.state++;
        return 0;
    case 4:
        Ov002_OpenCardList(self->side, LIST_CHOOSE_ONE, self->f0, 1);
        data_ov002_022ce288.state++;
        return 0;
    case 5: {
        int *a = Ov002_GetChosenListCard();
        int *b = Ov002_GetChosenListCard();
        int *c = Ov002_GetChosenListCard();
        Ov002_AddListTarget(self, (unsigned)(*a << 18) >> 31, GRAVE,
            ((unsigned)(*c << 2) >> 24) * 2 + ((unsigned)(*b << 18) >> 31));
        data_ov002_022ce288.state++;
        return 0;
    }
    default: return 1;
    }
}
