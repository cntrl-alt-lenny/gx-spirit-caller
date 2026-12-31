/* Soul Exchange has a text of its own here (0x96). In the European version it shares text 0x64. */
#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_effect.h"
#include "../game/card_data.h"
#include "../game/card_text.h"
#include "../game/ov002_dialog_text.h"
#include "../game/ov002_prompt.h"

void Ov002_ShowFieldTargetPrompt(Ov002Effect *self, Ov002Effect *unused1) {
    char buf[256];
    char tmp[256];
    int message;
    switch (self->id) {
    case 0x13e9:
        Ov002_FormatText(buf, 0x45, Card_GetName(0x13ea));
        message = (int)buf;
        break;
    case CYBER_RAIDER:
        message = self->targets[2] == 2 ? 0x8b : 0x119;
        break;
    case COPYCAT:
        message = 0x44;
        break;
    case SHIFT:
    case 0x148a:
        message = 0xf;
        break;
    case ANCIENT_LAMP:
        message = 0x10;
        break;
    case 0x1485:
    case 0x1487:
    case 0x1503:
    case GRAVEKEEPERS_ASSAILANT:
    case 0x1913:
        message = 0x57;
        break;
    case CRASS_CLOWN:
    case 0x16ba:
    case 0x186e:
    case 0x18ba:
    case 0x1b4e:
        message = 0x61;
        break;
    case REAPER_OF_THE_CARDS:
    case TRAP_MASTER:
    case HANNIBAL_NECROMANCER:
    case REMOVE_TRAP:
    case CRIMSON_NINJA:
        message = 0x5f;
        break;
    case DREAM_CLOWN:
    case BARREL_DRAGON:
    case KRYUEL:
    case THOUSAND_KNIVES:
    case SWARM_OF_SCARABS:
    case YZ_TANK_DRAGON:
    case 0x1613:
    case 0x164b:
    case SOUL_TAKER:
    case NIGHT_ASSAILANT:
    case ARMED_DRAGON_LV5:
    case 0x1868:
    case 0x186b:
    case 0x18bb:
    case 0x19f4:
    case 0x1a09:
    case EDGE_HAMMER:
        message = 0x62;
        break;
    case RELINQUISHED:
    case THOUSAND_EYES_RESTRICT:
        message = 0x63;
        break;
    case SPELLBINDING_CIRCLE:
    case SHADOW_SPELL:
    case INVITATION_TO_A_DARK_SLEEP:
    case VISER_DES:
    case NIGHTMARE_WHEEL:
    case ENEMY_CONTROLLER:
    case 0x15d8:
    case 0x15f5:
    case 0x160e:
    case DARK_SCORPION_GORG_THE_STRONG:
    case DORA_OF_FATE:
    case 0x1863:
    case A_RIVAL_APPEARS:
    case 0x1953:
    case 0x19b4:
    case KARMA_CUT:
    case 0x1a02:
    case MISFORTUNE:
    case 0x1a74:
    case 0x1a90:
    case 0x1a96:
    case 0x1ad6:
    case 0x1ad7:
    case 0x1ad8:
    case 0x1af2:
        message = 0x64;
        break;
    case ARCHFIEND_OF_GILFER:
    case FLINT:
        message = 0x65;
        break;
    case STOP_DEFENSE:
        message = 0x66;
        break;
    case ARMED_NINJA:
    case DE_SPELL:
        message = 0x6b;
        break;
    case DRAGON_SEEKER:
    case MAN_EATER_BUG:
    case TRIBUTE_TO_THE_DOOMED:
    case MICHIZURE:
    case RING_OF_DESTRUCTION:
    case OFFERINGS_TO_THE_DOOMED:
    case 0x14c5:
    case EXILED_FORCE:
    case DRAGONS_GUNFIRE:
    case NEWDORIA:
    case 0x1615:
    case 0x16c0:
    case ZABORG_THE_THUNDER_MONARCH:
    case SHIELD_CRASH:
    case 0x186a:
    case 0x18be:
    case ELEMENTAL_HERO_THUNDER_GIANT:
    case CYBER_LASER_DRAGON:
    case 0x1b3e:
    case 0x1b63:
    case 0x1b64:
        message = 0x6d;
        break;
    case HANE_HANE:
    case 0x14e9:
    case MONSTER_RELIEF:
    case 0x1587:
    case COMPULSORY_EVACUATION_DEVICE:
    case BEAST_SOUL_SWAP:
        message = 0x6e;
        break;
    case 0x1280:
    case 0x12a9:
    case THE_WINGED_DRAGON_OF_RA:
    case COLLECTED_POWER:
    case 0x14b9:
    case 0x14bb:
    case SHRINK:
    case THE_SECRET_OF_THE_BANDIT:
    case BOOK_OF_TAIYOU:
    case DARK_JEROID:
    case COMBINATION_ATTACK:
    case DIFFUSION_WAVE_MOTION:
    case MICRO_RAY:
    case BACK_TO_SQUARE_ONE:
    case RARE_METALMORPH:
    case SPARK_BLASTER:
    case 0x190e:
    case OJAMUSCLE:
    case 0x19f1:
    case 0x1a6d:
    case LEVEL_DOWN:
        message = 0x6f;
        break;
    case 0x11ea:
    case 0x158e:
    case 0x18f0:
        message = 0x70;
        break;
    case 0x1227:
        message = 0x76;
        break;
    case MIND_CONTROL:
    case CHANGE_OF_HEART:
    case JOWLS_OF_DARK_DEMISE:
    case 0x17e0:
    case 0x18bf:
    case 0x18c0:
    case 0x18c1:
    case 0x18c2:
    case 0x18c6:
    case 0x1a9c:
    case 0x1b41:
    case 0x1b42:
    case 0x1b43:
        message = 0x77;
        break;
    case BRAIN_CONTROL:
    case SNATCH_STEAL:
    case DARK_NECROFEAR:
    case FALLING_DOWN:
        message = 0x78;
        break;
    case ACID_TRAP_HOLE:
        message = 0x7a;
        break;
    case DESTRUCTION_RING:
    case GENERATION_SHIFT:
        message = 0x7b;
        break;
    case MAGICAL_HATS:
    case MONSTER_RECOVERY:
    case MACHINE_DUPLICATION:
    case STAUNCH_DEFENDER:
    case UNITY:
    case 0x169b:
    case BATTLE_SCARRED:
    case ENERGY_DRAIN:
    case WEAPON_CHANGE:
    case ORDER_TO_CHARGE:
    case ORDER_TO_SMASH:
    case TAUNT:
    case NINJITSU_ART_OF_DECOY:
    case MAGICIANS_UNITE:
    case COVERING_FIRE:
    case ASSAULT_ON_GHQ:
    case OVERPOWERING_EYE:
    case DOUBLE_ATTACK:
    case IMPENETRABLE_FORMATION:
    case ELEMENTAL_HERO_TEMPEST:
    case FEATHER_SHOT:
    case THE_LEAGUE_OF_UNIFORM_NOMENCLATURE:
    case HERO_HEART:
    case NEXT_TO_BE_LOST:
    case H_HEATED_HEART:
    case 0x1a32:
    case TAIL_SWIPE:
    case ANCIENT_GEAR_EXPLOSIVE:
    case 0x1afd:
    case MERCILESS_CROSSOUT:
        message = 0x7c;
        break;
    case DIMENSIONHOLE:
    case INTERDIMENSIONAL_MATTER_TRANSPORTER:
        message = 0x7e;
        break;
    case MAGICAL_ARM_SHIELD:
        message = 0x80;
        break;
    case REINFORCEMENTS:
    case RUSH_RECKLESSLY:
    case DEAL_OF_PHANTOM:
    case 0x1690:
    case WILD_NATURE_S_RELEASE:
    case UNION_ATTACK:
    case GIFT_OF_THE_MARTYR:
    case RISING_ENERGY:
        message = 0x85;
        break;
    case CASTLE_WALLS:
    case THE_RELIABLE_GUARDIAN:
        message = 0x86;
        break;
    case SNAKE_FANG:
        message = 0x87;
        break;
    case BLOCK_ATTACK:
        message = 0x88;
        break;
    case DARKNESS_APPROACHES:
        message = 0x89;
        break;
    case MYSTICAL_SPACE_TYPHOON:
    case GUST:
    case DRIVING_SNOW:
    case STAMPING_DESTRUCTION:
    case SWARM_OF_LOCUSTS:
    case 0x15d6:
    case 0x15d7:
    case BREAKER_THE_MAGICAL_WARRIOR:
    case CLIFF_THE_TRAP_REMOVER:
    case 0x1753:
    case HARPIES_HUNTING_GROUND:
    case 0x1962:
    case 0x19f3:
    case 0x1a1c:
    case 0x1a9a:
    case CYCLONE_BLADE:
    case MYSTICAL_WIND_TYPHOON:
    case 0x1b3f:
    case 0x1b57:
        message = 0x8d;
        break;
    case DUST_TORNADO:
    case XY_DRAGON_CANNON:
    case XZ_TANK_CANNON:
    case CHIRON_THE_MAGE:
    case URIA_LORD_OF_SEARING_FLAMES:
    case 0x19c8:
    case ANCIENT_GEAR_ENGINEER:
        message = 0x8e;
        break;
    case NOBLEMAN_OF_CROSSOUT:
        message = 0x8f;
        break;
    case NOBLEMAN_OF_EXTERMINATION:
        message = 0x90;
        break;
    case SOUL_EXCHANGE:
        message = 0x96;
        break;
    case MAKIU:
        Ov002_FormatText(tmp, 0x97, Card_GetName(SUMMONED_SKULL));
        Ov002_FormatText(buf, (int)tmp, Card_GetTypeName(0x13));
        message = (int)buf;
        break;
    case ELECTROMAGNETIC_BAGWORM:
        Ov002_FormatText(buf, 0x98, Card_GetTypeName(7));
        message = (int)buf;
        break;
    case 0x14cd:
        Ov002_FormatText(buf, 0x98, Card_GetTypeName(3));
        message = (int)buf;
        break;
    case 0x14ce:
        Ov002_FormatText(buf, 0x98, Card_GetTypeName(1));
        message = (int)buf;
        break;
    case JAM_DEFENDER:
        Ov002_FormatText(buf, 0x99, Card_GetName(REVIVAL_JAM));
        message = (int)buf;
        break;
    case 0x143b:
        Ov002_FormatText(buf, 0x99, Card_GetName(0x1439));
        message = (int)buf;
        break;
    case GRADIUS_OPTION:
        Ov002_FormatText(buf, 0x127, Card_GetName(GRADIUS));
        message = (int)buf;
        break;
    case INFERNO_FIRE_BLAST:
        Ov002_FormatText(buf, 0x127, Card_GetName(RED_EYES_B_DRAGON));
        message = (int)buf;
        break;
    case 0x1412:
        message = 0x9d;
        break;
    case MASK_OF_DISPEL:
        message = 0x9e;
        break;
    case DARK_SPIRIT_OF_THE_SILENT:
        message = 0xa3;
        break;
    case SPIRITUALISM:
        message = 0xa6;
        break;
    case BAIT_DOLL:
        message = 0xa7;
        break;
    case DE_FUSION:
        message = 0xa8;
        break;
    case DOUBLE_SNARE:
    case BLAST_WITH_CHAIN:
    case RAIGEKI_BREAK:
    case XYZ_DRAGON_CANNON:
    case 0x167c:
    case ORCA_MEGA_FORTRESS_OF_DARKNESS:
    case BLOWBACK_DRAGON:
    case GRANMARG_THE_ROCK_MONARCH:
    case 0x1a1e:
    case ICARUS_ATTACK:
    case 0x1adf:
    case 0x1aea:
        message = 0x119;
        break;
    case READY_FOR_INTERCEPTING:
    case BOOK_OF_MOON:
    case TSUKUYOMI:
    case 0x172a:
    case 0x178e:
        message = 0x11a;
        break;
    case DARK_CORE:
    case CHAOS_SORCERER:
    case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
        message = 0x125;
        break;
    case SHIEN_S_SPY:
        message = 0x95;
        break;
    default:
        message = 0x112;
        break;
    }
    Ov002_ShowPrompt(self->player ^ self->swapPlayer, message);
}
