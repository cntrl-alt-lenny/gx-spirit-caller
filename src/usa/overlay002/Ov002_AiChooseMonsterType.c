#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern u16 data_ov002_022cf0c4[];
extern Ov002CardRecord data_ov002_022d0174[];
extern unsigned int Card_GetType(int id);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_AiFindStrongestMonster(int viewer, int player, int exclude, int useAttack,
        int useDefence);

int Ov002_AiChooseMonsterType(int player, int effectId) {
    int monsterType = 0;
    int i, opponent, index;
    int recordId;
    Ov002CardRecord *record;
    Ov002Slot *ids;
    char *row;

    switch (effectId) {
    case DNA_SURGERY:
        for (i = 1, record = data_ov002_022d0174; i < 256; i++) {
            if ((i & 1) == player) {
                recordId = record->id;
                switch (recordId) {
                case DRAGON_SEEKER:
                case LORD_OF_D:
                case BUSTER_BLADER:
                case 0x14ce:
                case THE_DRAGONS_BEAD:
                case A_WINGBEAT_OF_GIANT_DRAGON:
                case DRAGONS_GUNFIRE:
                case STAMPING_DESTRUCTION:
                case SUPER_REJUVENATION:
                case DRAGONS_RAGE:
                case BURST_BREATH:
                case 0x157e:
                case DARK_PALADIN:
                case VICTORY_DRAGON:
                case 0x1879:
                case DRAGONS_MIRROR:
                    return 1;
                case CASTLE_OF_DARK_ILLUSIONS:
                case VIOLET_CRYSTAL:
                case TUTAN_MASK:
                case 0x1744:
                case OVERPOWERING_EYE:
                    return 2;
                case 0x14b5:
                case 0x14b9:
                case 0x14bc:
                case BARK_OF_DARK_RULER:
                case THE_PUPPET_MAGIC_OF_DARK_RULER:
                case SOUL_DEMOLITION:
                case 0x14cd:
                case GETSU_FUHMA:
                case GOBLIN_KING:
                case 0x1985:
                case RAVIEL_LORD_OF_PHANTASMS:
                    return 3;
                case 0x1756:
                case 0x1835:
                case OXYGEDDON:
                    return 4;
                case MACHINE_CONVERSION_FACTORY:
                case MACHINE_KING:
                case CARD_7_COMPLETED:
                case ELECTROMAGNETIC_BAGWORM:
                case LIMITER_REMOVAL:
                case MACHINE_DUPLICATION:
                case 0x16ac:
                case HEAVY_MECH_SUPPORT_PLATFORM:
                case RARE_METALMORPH:
                case POWER_BOND:
                case BATTERYMAN_C:
                case 0x19be:
                case 0x1a07:
                case CHIMERATECH_OVERDRAGON:
                case CYBER_SUMMON_BLASTER:
                case SUPERCHARGE:
                case OVERLOAD_FUSION:
                    return 7;
                case RAISE_BODY_HEAT:
                case BIG_EVOLUTION_PILL:
                case TAIL_SWIPE:
                    return 9;
                case LASER_CANNON_ARMOR:
                case INSECT_ARMOR_WITH_LASER_CANNON:
                case INSECT_BARRIER:
                case ARSENAL_BUG:
                case MULTIPLICATION_OF_ANTS:
                case 0x1702:
                case 0x1703:
                case 0x1704:
                case 0x1941:
                    return 10;
                case BEAST_FANGS:
                case WILD_NATURE_S_RELEASE:
                case MANTICORE_OF_DARKNESS:
                case ENRAGED_BATTLE_OX:
                case MAJI_GIRE_PANDA:
                case POISON_FANGS:
                case THE_BIG_MARCH_OF_ANIMALS:
                case BEAST_SOUL_SWAP:
                    return 11;
                case MYSTICAL_MOON:
                case 0x1729:
                    return 12;
                case 0x1091:
                case VILE_GERMS:
                case FAIRY_KING_TRUESDALE:
                case 0x1753:
                    return 13;
                case POWER_OF_KAISHIN:
                    return 14;
                case LEGENDARY_SWORD:
                case COMMAND_KNIGHT:
                case KINETIC_SOLDIER:
                case LIGHTNING_BLADE:
                case DRAGONIC_ATTACK:
                case 0x14c5:
                case MARAUDING_CAPTAIN:
                case 0x14c9:
                case 0x14ca:
                case THE_A_FORCES:
                case READY_FOR_INTERCEPTING:
                case FUSION_SWORD_MURASAME_BLADE:
                case RYU_KOKKI:
                case WEAPON_CHANGE:
                case UFOROID_FIGHTER:
                case 0x1938:
                case DIVINE_SWORD_PHOENIX_BLADE:
                case HERO_RING:
                    return 15;
                case FOLLOW_WIND:
                case 0x1725:
                case HARPIES_HUNTING_GROUND:
                case ICARUS_ATTACK:
                    return 16;
                case SILVER_BOW_AND_ARROW:
                case CESTUS_OF_DAGLA:
                case THE_SANCTUARY_IN_THE_SKY:
                case 0x1986:
                case 0x1a28:
                    return 17;
                case BOOK_OF_SECRET_ARTS:
                case DIFFUSION_WAVE_MOTION:
                case MAGICAL_DIMENSION:
                case MAGICIANS_VALKYRIA:
                case 0x17c6:
                case MAGICIANS_CIRCLE:
                case MAGICIANS_UNITE:
                case MAGICAL_BLAST:
                    return 18;
                case ELECTRO_WHIP:
                case MAKIU:
                case BATTERYMAN_D:
                    return 19;
                case ULTRA_EVOLUTION_PILL:
                    return 20;
                }
            }
            record++;
        }
        break;
    case THE_REGULATION_OF_TRIBE:
        opponent = 1 - player;
        index = Ov002_AiFindStrongestMonster(player, opponent, -1, 1, 0);
        if (index >= 0) {
            row = (char *)&DUEL.players[opponent & 1] + index * sizeof(Ov002Slot);
            monsterType = Card_GetType(((Ov002Slot *)(row + 0x30))->card.id);
        }
        break;
    case TRIBE_INFECTING_VIRUS:
        opponent = 1 - player;
        index = Ov002_AiFindStrongestMonster(player, opponent, -1, 1, 1);
        if (index >= 0 && *(u16 *)((char *)data_ov002_022cf0c4 + (opponent & 1) * 0x868 + index *
                0x14) != 0) {
            monsterType = Ov002_GetSlotType(opponent, index);
        }
        if (monsterType == 0) {
            row = (char *)&DUEL.players[opponent & 1];
            ids = (Ov002Slot *)(row + 0x30);
            for (i = 0; i <= LAST_MONSTER_SLOT; i++, ids++, row += sizeof(Ov002Slot)) {
                if (ids->card.id != 0 && *(u16 *)(row + 0x38) != 0) {
                    monsterType = Ov002_GetSlotType(opponent, i);
                    break;
                }
            }
        }
        if (monsterType == 0) {
            Ov002Slot *ids2;
            char *row2;
            row2 = (char *)&DUEL.players[player & 1];
            ids2 = (Ov002Slot *)(row2 + 0x30);
            for (i = 0; i <= LAST_MONSTER_SLOT; i++, ids2++, row2 += sizeof(Ov002Slot)) {
                if (ids2->card.id != 0 && *(u16 *)(row2 + 0x38) != 0) {
                    monsterType = Ov002_GetSlotType(player, i);
                    break;
                }
            }
        }
        break;
    }
    if (monsterType == 0 || monsterType > 20) {
        monsterType = Ov002_Random(20) + 1;
    }
    return monsterType;
}
