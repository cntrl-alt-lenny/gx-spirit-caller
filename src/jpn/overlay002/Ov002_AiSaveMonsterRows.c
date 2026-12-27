#include "../game/ov002_prediction.h"

extern void Ov002_CopyDuelBytes(void *destination, void *source, int size);
extern char data_ov002_022cf0bc[];
extern char data_ov002_022cf924[];

void Ov002_AiSaveMonsterRows(void *backup, int unusedPlayer) {
    Ov002_CopyDuelBytes(backup, data_ov002_022cf0bc, sizeof(Ov002MonsterRow));
    Ov002_CopyDuelBytes((char *)backup + sizeof(Ov002MonsterRow), data_ov002_022cf924,
            sizeof(Ov002MonsterRow));
}
