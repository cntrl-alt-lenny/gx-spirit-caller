#ifndef GAME_CARD_TESTS_H_
#define GAME_CARD_TESTS_H_

typedef int (*CardTest)(int cardId);
enum { TEST_COUNT = 35 };
extern const CardTest gCardLinkGroupTests[TEST_COUNT];

extern int Card_HasToonName(int id);
extern int Card_IsAmazoness(int id);
extern int Card_IsAncientGear(int id);
extern int Card_IsArchfiend(int id);
extern int Card_IsBackRowSettableMonster(int x);
extern int Card_IsBatteryman(int card);
extern int Card_IsBubblemanOrNeoBubbleman(int id);
extern int Card_IsChrysalis(int card);
extern int Card_IsCyberDragonOrProto(int id);
extern int Card_IsDarkScorpion(int id);
extern int Card_IsDestinyHero(int id);
extern int Card_IsEffectMonster(int id);
extern int Card_IsElementalHero(int id);
extern int Card_IsElementalOrDestinyHero(int id);
extern int Card_IsFusion(int id);
extern int Card_IsFusionSubstitute(int card);
extern int Card_IsGadget(int id);
extern int Card_IsGravekeeper(int id);
extern int Card_IsGuardian(int card);
extern int Card_IsHarpie(int id);
extern int Card_IsInCard6826Group(int card);
extern int Card_IsInNeosGroup(int card);
extern int Card_IsInSet1A90(int card);
extern int Card_IsInSet1AD6_1AD7_1AD8(int card);
extern int Card_IsInSet152E_17C7_17C8_17C9_18B1_18B2(int card);
extern int Card_IsInSet1837_1913_1962_19BF(int card);
extern int Card_IsInSet1961(int card);
extern int Card_IsLvMonster(int id);
extern int Card_IsNeoSpacian(int card);
extern int Card_IsNinja(int id);
extern int Card_IsNormalMonster(int id);
extern int Card_IsOjama(int id);
extern int Card_IsPhantomBeast(int card);
extern int Card_IsPlacedByEffectOnly(int card);
extern int Card_IsResponseTargetFor12DA(int x);
extern int Card_IsRitualMonster(int id);
extern int Card_IsRoid(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Card_IsSpirit(int id);
extern int Card_IsThreePartMonsterGroup(int card);
extern int Card_IsToken(int id);
extern int Card_IsToon(int id);
extern int Card_IsUnion(int id);
extern int Card_IsUsableByEitherPlayer(int x);
extern int Card_IsVehicroid(int id);
extern int Card_MatchesBlueEyesWhiteDragon(int card);
extern int Card_MatchesDarkMagician(int card);
extern int Card_MatchesHarpieLady(int card);
extern int Card_MatchesPolymerization(int card);
extern int Card_MatchesUmi(int card);
extern int Card_IsNegationException12D3Or147E(int card);

#endif
