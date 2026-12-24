#include "../game/ov002_duel.h"

typedef struct {
    unsigned short flags;
    char pad[0x80a];
    int state;
    int count;
} State;
extern State data_ov002_022ce870;

extern int data_ov002_022bdffc[];
extern int func_ov002_0229acd0(int, int, int, int);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandShowDestinyBoardWin(void)
{
    int flag = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
    if (data_ov002_022ce870.count == 0) {
        Ov002Player *bank = &data_ov002_022cf08c.players[flag & 1];
        int i;
        for (i = 0; i < 5; i++) {
            int id = data_ov002_022bdffc[i];
            int j;
            Ov002Slot *entry = &bank->slots[5];
            for (j = 5; j < 10; j++, entry++) {
                if (id == entry->card.id) {
                    func_ov002_0229acd0(0x3b, flag, j, (unsigned short)((i & 0xff) | 0x100));
                    break;
                }
            }
        }
        data_ov002_022ce870.count++;
    } else {
        if (Ov002_IsScreenCommandBusy(0x3b) == 0)
            data_ov002_022ce870.state = 0;
    }
}
