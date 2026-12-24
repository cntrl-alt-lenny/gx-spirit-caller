#include "../game/ov002_duel.h"

extern char gOv002_Battle[];

extern unsigned int gOv002_SavedTargetCopies[];
extern unsigned int gOv002_SavedTargetCounts[];

int Ov002_HaveBattleParticipantsChanged(void) {
    unsigned int rowVal;
    unsigned int computed;
    unsigned int tableVal;
    int index;
    Ov002Slot *row;
    row = &data_ov002_022cf08c.players[*(int *)gOv002_Battle & 1].slots[*(int *)(gOv002_Battle + 0x1c)];
    computed = row->card.index * 2 + row->card.player;
    if (*(unsigned int *)(gOv002_Battle + 0xec) != computed ||
        *(unsigned int *)(gOv002_Battle + 0xf0) != ((unsigned int)*(u16 *)&data_ov002_022cf08c.records[*(unsigned int *)(gOv002_Battle + 0xec)] << 17) >> 30)
        return 1;
    if (*(int *)(gOv002_Battle + 8) == 0) {
        index = *(int *)(gOv002_Battle + 0x20);
        row = &data_ov002_022cf08c.players[*(int *)(gOv002_Battle + 4) & 1].slots[index];
        if (gOv002_SavedTargetCopies[index] != row->card.index * 2 + row->card.player ||
            gOv002_SavedTargetCounts[index] != ((unsigned int)*(u16 *)&data_ov002_022cf08c.records[gOv002_SavedTargetCopies[index]] << 17) >> 30)
            return 1;
    }
    return 0;
}
