#include "../game/card_tests.h"
/* One test for each of the 35 groups of linked cards. Card_ListLinked calls them all with one card. */

extern int Card_MatchesBlueEyesWhiteDragon(int card);
extern int Card_MatchesDarkMagician(int card);
extern int Card_MatchesHarpieLady(int card);
extern int Card_MatchesUmi(int card);
extern int Card_MatchesPolymerization(int card);
extern int Card_IsCyberDragonOrProto(int id);
extern int Card_IsBubblemanOrNeoBubbleman(int id);
extern int Card_HasToonName(int id);
extern int Card_IsArchfiend(int id);
extern int Card_IsGravekeeper(int id);
extern int Card_IsGuardian(int card);
extern int Card_IsDarkScorpion(int id);
extern int Card_IsAmazoness(int id);
extern int Card_IsNinja(int id);
extern int Card_IsLvMonster(int id);
extern int Card_IsElementalHero(int id);
extern int Card_IsDestinyHero(int id);
extern int Card_IsInNeosGroup(int card);
extern int Card_IsOjama(int id);
extern int Card_IsBatteryman(int card);
extern int Card_IsInSet1961(int card);
extern int Card_IsInSet1837_1913_1962_19BF(int card);
extern int Card_IsAncientGear(int id);
extern int Card_IsInSet152E_17C7_17C8_17C9_18B1_18B2(int card);
extern int Card_IsThreePartMonsterGroup(int card);
extern int Card_IsHarpie(int id);
extern int Card_IsRoid(int id);
extern int Card_IsVehicroid(int id);
extern int Card_IsNeoSpacian(int card);
extern int Card_IsChrysalis(int card);
extern int Card_IsInSet1A90(int card);
extern int Card_IsPhantomBeast(int card);
extern int Card_IsElementalOrDestinyHero(int id);
extern int Card_IsInSet1AD6_1AD7_1AD8(int card);
extern int Card_IsGadget(int id);

const CardTest gCardLinkGroupTests[TEST_COUNT] = {
    Card_MatchesBlueEyesWhiteDragon, Card_MatchesDarkMagician, Card_MatchesHarpieLady, Card_MatchesUmi,
    Card_MatchesPolymerization, Card_IsCyberDragonOrProto, Card_IsBubblemanOrNeoBubbleman, Card_HasToonName,
    Card_IsArchfiend, Card_IsGravekeeper, Card_IsGuardian, Card_IsDarkScorpion,
    Card_IsAmazoness, Card_IsNinja, Card_IsLvMonster, Card_IsElementalHero,
    Card_IsDestinyHero, Card_IsInNeosGroup, Card_IsOjama, Card_IsBatteryman,
    Card_IsInSet1961, Card_IsInSet1837_1913_1962_19BF, Card_IsAncientGear, Card_IsInSet152E_17C7_17C8_17C9_18B1_18B2,
    Card_IsThreePartMonsterGroup, Card_IsHarpie, Card_IsRoid, Card_IsVehicroid,
    Card_IsNeoSpacian, Card_IsChrysalis, Card_IsInSet1A90, Card_IsPhantomBeast,
    Card_IsElementalOrDestinyHero, Card_IsInSet1AD6_1AD7_1AD8, Card_IsGadget,
};
