#include "../game/ov002_turn.h"
#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern u32 Card_GetType(int id);
extern int Card_GetMaxCounters(int card);

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotSpellCounterCount(int player, int slot);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountFaceUpSlotMatches(int player, int cardId);
extern int Ov002_CountSlotMatches(int player, int cardId);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountMonstersByFaceAndPosition(int player, u16 faceUp, u16 battlePosition);
extern int Ov002_CountMonstersByFace(int player, int faceUp);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CountSpellsInGraveByIcon(int player, int icon);
extern int Ov002_IsFieldSpell(int cardId);
extern int Ov002_CountInHandByType(int player, int type);
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_AiPrefersDefenceWhenFaceDown(int id);
extern int Ov002_AiIsCreatureSwapCandidate(int cardId);
extern int Ov002_AiFindWeakestMonster(int viewer, int player, int exclude, int useAttack,
        int useDefence);
extern int Ov002_AiHasCardInHandOrField(int player, int cardId);
extern int Ov002_AiHasDiscardCandidate(int player);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);

/* The position that the computer wants for a monster because of what the card does;
 * AI_UNDECIDED when that does not settle it. */
int Ov002_AiGetCardPositionPreference(int player, int id, int faceUp, int specialSummon) {
    int i;

    if (TURN.phase == BATTLE_PHASE) {
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, STAUNCH_DEFENDER) != 0) {
            return AI_DEFENCE_POSITION;
        }
    }
    if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) > 0) {
        faceUp = 1;
    }
    switch (id) {
    case KURIBOH:
        if (faceUp != 0 && Ov002_CountFreeMonsterZones(player) >= 2 &&
                Ov002_CountSlotMatches(player, MULTIPLY) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case DRAGON_SEEKER:
    case INVITATION_TO_A_DARK_SLEEP:
    case HANNIBAL_NECROMANCER:
    case BERFOMET:
    case 0x1334:
    case 0x1341:
    case MARAUDING_CAPTAIN:
    case BREAKER_THE_MAGICAL_WARRIOR:
    case MANJU_OF_THE_TEN_THOUSAND_HANDS:
    case DES_FROG:
    case 0x19c6:
        if (specialSummon == 0 && faceUp == 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case TIME_WIZARD:
    case DREAM_CLOWN:
    case CANNON_SOLDIER:
    case PATRICIAN_OF_DARKNESS:
    case SLATE_WARRIOR:
    case FIRE_PRINCESS:
    case 0x148c:
    case EXILED_FORCE:
    case 0x156b:
    case 0x158b:
    case SPELL_CANCELLER:
    case 0x172e:
    case GREEN_GADGET:
    case RED_GADGET:
    case YELLOW_GADGET:
    case 0x183a:
    case 0x1868:
    case PROTO_CYBER_DRAGON:
    case 0x1a1e:
    case ELEMENTAL_HERO_AIRMAN:
        if (faceUp == 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case BLAST_ASMODIAN:
    case BARRIER_STATUE_OF_THE_ABYSS:
    case BARRIER_STATUE_OF_THE_TORRENT:
    case BARRIER_STATUE_OF_THE_INFERNO:
    case BARRIER_STATUE_OF_THE_STORMWINDS:
    case BARRIER_STATUE_OF_THE_DROUGHT:
    case BARRIER_STATUE_OF_THE_HEAVENS:
        if (faceUp == 0 && DUEL.players[player & 1].lifePoints >= 3000) {
            return AI_ATTACK_POSITION;
        }
        break;
    case CYBERDARK_HORN:
    case CYBERDARK_EDGE:
    case CYBERDARK_KEEL:
        if (specialSummon == 0 && faceUp == 0 && Ov002_CountListableCards(player, id, 0) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case CYBERDARK_DRAGON:
        if (Ov002_CountListableCards(player, id, 0) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case COPYCAT:
        if (faceUp == 0 && Ov002_CountMonstersByFace(1 - player, 1) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case TSUKUYOMI:
        if (faceUp == 0) {
            int count = Ov002_CountMonsters(0);

            return count + Ov002_CountMonsters(1) > 0;
        }
        break;
    case RELINQUISHED:
    case THOUSAND_EYES_RESTRICT:
        if (Ov002_CountMonsters(1 - player) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case 0x12a8:
    case THE_LEGENDARY_FISHERMAN:
    case TORPEDO_FISH:
    case CANNONBALL_SPEAR_SHELLFISH:
        if (faceUp == 0 && Ov002_IsFieldSpell(UMI) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case INJECTION_FAIRY_LILY:
        if (DUEL.players[player & 1].lifePoints > 2000) {
            return AI_ATTACK_POSITION;
        }
        break;
    case 0x14d7:
        if (Ov002_CountInHandByType(player, 1) > 1) {
            return AI_ATTACK_POSITION;
        }
        break;
    case MYSTICAL_BEAST_SERKET:
        if (Ov002_CountFaceUpCardsOf(player, CATHEDRAL_OF_NOBLES) == 0) {
            return AI_DEFENCE_POSITION;
        }
        break;
    case AMEBA:
        if (Ov002_AiHasCardInHandOrField(player, CREATURE_SWAP) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case VISER_DES:
        if (specialSummon == 0 && Ov002_CountMonsters(1 - player) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case APPRENTICE_MAGICIAN:
        for (i = 0; i < FIELD_SLOT; i++) {
            int limit = Card_GetMaxCounters(Ov002_GetSlotCardId(player, i));

            if (limit != 0 && Ov002_GetSlotSpellCounterCount(player, i) < limit) {
                return AI_ATTACK_POSITION;
            }
        }
        break;
    case TRIBE_INFECTING_VIRUS:
        if (faceUp == 0 && Ov002_AiHasDiscardCandidate(player) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case COMMAND_KNIGHT:
        if (faceUp == 0) {
            int count = Ov002_CountMonsters(player);

            if (count >= Ov002_CountMonsters(1 - player)) {
                return AI_ATTACK_POSITION;
            }
        }
        break;
    case 0x1744:
    case GOBLIN_KING:
    case 0x1756:
    case 0x1863:
        if (faceUp == 0) {
            int count = Ov002_CountFaceUpMonstersOfType(player, Card_GetType(id));

            if (count >= Ov002_CountMonsters(1 - player)) {
                return AI_ATTACK_POSITION;
            }
        }
        break;
    case RED_EYES_B_CHICK:
        if (faceUp == 0 && Ov002_CountInHand(player, RED_EYES_B_DRAGON) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case 0x1836:
        if (faceUp == 0 && DUEL.players[player & 1].lifePoints >= 4000) {
            return AI_ATTACK_POSITION;
        }
        break;
    case 0x1523:
        if (faceUp == 0) {
            /* The weakest slot is -1 to 4, so the first comparison always passes. */
            int weakestSlot = Ov002_AiFindWeakestMonster(player, 1 - player, -1, 1, 0);

            if (weakestSlot <= 1100 || weakestSlot >= 1900) {
                return AI_ATTACK_POSITION;
            }
        }
        break;
    case KAIBAMAN:
        if (faceUp == 0 && Ov002_CountInHand(player, BLUE_EYES_WHITE_DRAGON_0FA7) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case 0x1821:
        if (faceUp == 0 && Ov002_CountInHand(player, 0x1820) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case HAND_OF_NEPHTHYS:
        if (faceUp == 0 && Ov002_CountMonsters(player) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case 0x18b6:
        if (faceUp == 0 && Ov002_CountMonstersByFaceAndPosition(player, 0, 1) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case 0x16bc:
        if (faceUp == 0 && Ov002_CountSpellsInGraveByIcon(player, 3) != 0) {
            return AI_DEFENCE_POSITION;
        }
        break;
    case 0x17de:
        if (faceUp == 0 && Ov002_AiHasCardInHandOrField(player, ECTOPLASMER) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case 0x1813:
    case TRICKY_TOKEN:
    case PHANTASM_TOKEN:
        return AI_DEFENCE_POSITION;
        break;
    case REFLECT_BOUNDER:
    case 0x1439:
    case 0x1621:
    case METAL_FIEND_TOKEN:
    case THE_UNHAPPY_GIRL:
    case SASUKE_SAMURAI_4:
    case 0x18c3:
    case 0x1a07:
        return AI_ATTACK_POSITION;
        break;
    case BATTERYMAN_C:
        if (Ov002_CountFaceUpMonstersOfType(player, 7) != 0) {
            return AI_ATTACK_POSITION;
        }
        if (Ov002_CountActiveCardsOf(player, DNA_SURGERY, -1) != 0 &&
                Ov002_AiHasCardInHandOrField(player, INFERNO_RECKLESS_SUMMON) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case RAGING_FLAME_SPRITE:
        if (Ov002_CountActiveCards(GRAVITY_BIND) != 0 ||
                Ov002_CountActiveCards(LEVEL_LIMIT_AREA_B) != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    case 0x1914:
        if (faceUp == 0) {
            if (Ov002_CountFaceUpSlotMatches(0, 0x1784) == 0 && Ov002_CountFaceUpSlotMatches(1,
                    0x1784) == 0) {
                return AI_DEFENCE_POSITION;
            }
            return AI_ATTACK_POSITION;
        }
        break;
    case BERSERK_GORILLA:
        if (faceUp != 0) {
            return AI_ATTACK_POSITION;
        }
        break;
    }
    if (Ov002_CanStillEnterBattlePhase(player) != 0 && Ov002_AiHasCardInHandOrField(player,
            CREATURE_SWAP) != 0 && Ov002_AiIsCreatureSwapCandidate(id) != 0) {
        return AI_ATTACK_POSITION;
    }
    if (faceUp == 0 && Ov002_AiPrefersDefenceWhenFaceDown(id) != 0) {
        return AI_DEFENCE_POSITION;
    }
    return AI_UNDECIDED;
}
