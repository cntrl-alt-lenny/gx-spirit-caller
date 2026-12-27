#include "../game/ov002_summon.h"

extern int Ov002_CountActiveCards(int id);

void Ov002_PrepareSummonChoice(int player, int copy, int choice, int options) {
    SUMMON.player = player;
    SUMMON.card = DUEL.records[copy].id;
    SUMMON.copy = copy;
    SUMMON.savedCard = 0;
    SUMMON.flag2 = (unsigned short)(options > 0);
    SUMMON.option = (unsigned short)(options > 1 ? options - 1 : 0);
    SUMMON.faceUp = 1;
    SUMMON.position = ASK_POSITION;
    SUMMON.specialSummon = 0;
    SUMMON.choiceFailed = 0;
    switch (choice) {
    case CHOOSE_SET:
        SUMMON.position = SUMMON_DEFENCE;
        SUMMON.faceUp = Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) > 0;
        break;
    case CHOOSE_NORMAL_SUMMON:
        SUMMON.position = SUMMON_ATTACK;
        break;
    case CHOOSE_SPECIAL_SUMMON:
        SUMMON.specialSummon = 1;
        break;
    }
    SUMMON.choosingSummon = 1;
    SUMMON.count = 0;
    SUMMON.phase = 0;
    SUMMON.part1 = 0;
    SUMMON.part2 = 0;
    SUMMON.part3 = 0;
}
