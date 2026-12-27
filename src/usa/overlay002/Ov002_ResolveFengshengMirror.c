#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int Card_IsSpirit(unsigned int id);
extern void Ov002_ShowPrompt(int player, int text);
/* This call uses a numeric side selector in r0. */
extern void Ov002_DiscardHandCard(int arg0, int arg1, int arg2);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);
int Ov002_ResolveFengshengMirror(struct Self *self) {
    unsigned int i;
    unsigned int count;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        count = data_ov002_022cf08c.players[(1-self->side)&1].handCount;
        if (count == 0) return 0;
        for (i=0; i < count; i++) {
            if (Card_IsSpirit(data_ov002_022cf08c.players[(1-self->side)&1].hand[i].id) != 0) {
                Ov002_RequestChooseOtherHandCard(self->side,self->id,1);
                return 0x7f;
            }
            count = data_ov002_022cf08c.players[(1-self->side)&1].handCount;
        }
        return 0x64;
    case 0x7f:
        Ov002_DiscardHandCard(1-self->side,data_ov002_022cf08c.replyValues[0],1);
        return 0;
    case 0x64:
        Ov002_QueueSetHandOpen(1-self->side,1);
        return 0x63;
    case 0x63:
        Ov002_ShowPrompt(self->side,MSG_NO_HAND_TARGET);
        return 0x62;
    case 0x62:
        Ov002_QueueSetHandOpen(1-self->side,0);
        return 0;
    }
    return 0;
}
