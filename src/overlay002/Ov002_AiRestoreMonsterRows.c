#include "game/ov002_prediction.h"

extern char data_ov002_022cf19c[];
extern char data_ov002_022cfa04[];
extern void Ov002_CopyDuelBytes(void *destination, void *source, int size);

void Ov002_AiRestoreMonsterRows(void *backup, int unusedPlayer) {
    Ov002_CopyDuelBytes(data_ov002_022cf19c, backup, sizeof(Ov002MonsterRow));
    Ov002_CopyDuelBytes(data_ov002_022cfa04, (char *)backup + sizeof(Ov002MonsterRow),
            sizeof(Ov002MonsterRow));
}
