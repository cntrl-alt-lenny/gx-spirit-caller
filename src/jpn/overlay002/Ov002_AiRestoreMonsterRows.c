#include "../game/ov002_prediction.h"

extern char data_ov002_022cf0bc[];
extern char data_ov002_022cf924[];
extern void Ov002_CopyDuelBytes(void *destination, void *source, int size);

void Ov002_AiRestoreMonsterRows(void *backup, int unusedPlayer) {
    Ov002_CopyDuelBytes(data_ov002_022cf0bc, backup, sizeof(Ov002MonsterRow));
    Ov002_CopyDuelBytes(data_ov002_022cf924, (char *)backup + sizeof(Ov002MonsterRow),
            sizeof(Ov002MonsterRow));
}
