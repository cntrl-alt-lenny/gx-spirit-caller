#include "../game/ov002_duel.h"

extern char data_ov002_022cd314[];

extern unsigned int data_ov002_022cd408[];
extern unsigned int data_ov002_022cd41c[];

int func_ov002_0225a78c(void) {
    unsigned int rowVal;
    unsigned int computed;
    unsigned int tableVal;
    int index;
    Ov002Slot *row;
    row = &data_ov002_022cf08c.players[*(int *)data_ov002_022cd314 & 1].slots[*(int *)(data_ov002_022cd314 + 0x1c)];
    computed = row->card.index * 2 + row->card.player;
    if (*(unsigned int *)(data_ov002_022cd314 + 0xec) != computed ||
        *(unsigned int *)(data_ov002_022cd314 + 0xf0) != ((unsigned int)*(u16 *)&data_ov002_022cf08c.records[*(unsigned int *)(data_ov002_022cd314 + 0xec)] << 17) >> 30)
        return 1;
    if (*(int *)(data_ov002_022cd314 + 8) == 0) {
        index = *(int *)(data_ov002_022cd314 + 0x20);
        row = &data_ov002_022cf08c.players[*(int *)(data_ov002_022cd314 + 4) & 1].slots[index];
        if (data_ov002_022cd408[index] != row->card.index * 2 + row->card.player ||
            data_ov002_022cd41c[index] != ((unsigned int)*(u16 *)&data_ov002_022cf08c.records[data_ov002_022cd408[index]] << 17) >> 30)
            return 1;
    }
    return 0;
}
