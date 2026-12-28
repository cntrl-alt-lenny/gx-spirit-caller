#include "../game/ov002_prediction.h"

extern char gOv002_Duel_Slots[];
extern char gOv002_Duel_Player1Monsters[];
extern void Ov002_CopyDuelBytes(void *destination, void *source, int size);

void Ov002_AiRestoreMonsterRows(void *backup, int unusedPlayer) {
    Ov002_CopyDuelBytes(gOv002_Duel_Slots, backup, sizeof(Ov002MonsterRow));
    Ov002_CopyDuelBytes(gOv002_Duel_Player1Monsters, (char *)backup + sizeof(Ov002MonsterRow),
            sizeof(Ov002MonsterRow));
}
