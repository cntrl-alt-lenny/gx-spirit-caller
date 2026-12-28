#include "../game/ov002_prediction.h"

extern void Ov002_CopyDuelBytes(void *destination, void *source, int size);
extern char gOv002_Duel_Slots[];
extern char gOv002_Duel_Player1Monsters[];

void Ov002_AiSaveMonsterRows(void *backup, int unusedPlayer) {
    Ov002_CopyDuelBytes(backup, gOv002_Duel_Slots, sizeof(Ov002MonsterRow));
    Ov002_CopyDuelBytes((char *)backup + sizeof(Ov002MonsterRow), gOv002_Duel_Player1Monsters,
            sizeof(Ov002MonsterRow));
}
