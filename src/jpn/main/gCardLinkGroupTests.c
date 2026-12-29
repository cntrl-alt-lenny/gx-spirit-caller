#include "../game/card_tests.h"
/* One test for each of the 35 groups of linked cards. Card_ListLinked calls them all with one card. */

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
