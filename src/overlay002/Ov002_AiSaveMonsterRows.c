#include "game/ov002_prediction.h"

extern void Ov002_CopyDuelBytes(void *destination, void *source, int size);
extern char data_ov002_022cf19c[];
extern char data_ov002_022cfa04[];

void Ov002_AiSaveMonsterRows(void *backup, int unusedPlayer) {
    Ov002_CopyDuelBytes(backup, data_ov002_022cf19c, sizeof(Ov002MonsterRow));
    Ov002_CopyDuelBytes((char *)backup + sizeof(Ov002MonsterRow), data_ov002_022cfa04,
            sizeof(Ov002MonsterRow));
}
