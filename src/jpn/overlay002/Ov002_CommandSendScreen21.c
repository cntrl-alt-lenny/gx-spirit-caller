#include "../game/ov002_command.h"
#include "game/card_ids.h"

extern unsigned int Ov002_FindCard(unsigned int copy);
extern void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* Screen 0x21 skips the hand. Its use for negation is inferred from the callers. */
void Ov002_CommandSendScreen21(void) {
    int player = COMMAND_PLAYER;
    int area;
    int copy;

    copy = COMMAND.b;
    area = COMMAND.a;
    int location = Ov002_FindCard(copy);
    int index = 0;
    switch (COMMAND_QUEUE.step) {
    case 0:
        if (area == HAND || area >= 16) {
            COMMAND_QUEUE.active = 0;
            return;
        }
        if (player == (location & 0xff) && area == (((int)(u16)location >> 8) & 0xff)) {
            index = (u16)((unsigned int)location >> 16);
        } else if (area <= FIELD_SLOT) {
            if (SLOT(player, area).card.id == 0) {
                COMMAND_QUEUE.active = 0;
                return;
            }
        }
        if (area == GRAVE && DUEL.records[copy].id == HELPOEMER) {
            unsigned int *p = Ov002_GetCardWordByCopy(copy);
            *p &= ~0x20000;
        }
        Ov002_StartScreenCommand(0x21, player, area, index);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x21) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
