#include "../game/ov002_ai.h"

extern int Ov002_AiGetTributeCount(int player, int copy, int checkSet);
extern int Ov002_AiPickNextTribute(int player, int cardId, int mode, int chosenCount, u16 *chosen);
extern Ov002CardRecord gOv002_DuelCardRecords[];

int Ov002_AiCanPickTributes(int player, int copy, int mode) {
    u16 tributes[4];
    Ov002CardRecord *record = &gOv002_DuelCardRecords[copy];
    int id = record->id;
    int count = Ov002_AiGetTributeCount(player, copy, 0);
    int chosen;

    for (chosen = 0; chosen < count; chosen++) {
        int tribute = Ov002_AiPickNextTribute(player, id, mode, chosen, tributes);
        if (tribute == -1) {
            return 0;
        }
        tributes[chosen] = (u16)tribute;
    }
    return 1;
}
