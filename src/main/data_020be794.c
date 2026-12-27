/* data_020be794 -- 35-entry function-pointer dispatch table (140 bytes).
 *
 * Sole consumer Card_ListLinked ("Card_SearchSlot"): a runtime loop with a
 * hard `cmp r5,#0x23` (35) bound,
 * computed-stride `[r4, r5, lsl #0x2]` indexing, `blx`-calling each
 * entry with the caller's own card ID and collecting results into
 * a 35-slot stack array. Identical loop confirmed in all 3 regions
 * (src/usa/main/func_0202b4a0.s, src/jpn/main/func_0202b4a0.s). Every
 * one of the 35 entries is independently confirmed by its own
 * relocation in config/eur/arm9/relocs.txt (0x020be794-0x020be81c,
 * kind:load, one per 4-byte slot) -- the strongest class of evidence
 * available in this project. Carved from a previously-unclaimed
 * delinks.txt gap; first 7 entries already named
 * Card_GetAttrA..Card_GetAttrG.
 */

extern int Card_MatchesBlueEyesWhiteDragon(int card);
extern int func_0202b454(int card);
extern int func_0202b46c(int card);
extern int func_0202b484(int card);
extern int func_0202b49c(int card);
extern int func_0202b4b4(int id);
extern int func_0202b4d4(int id);
extern int Card_HasToonName(int id);
extern int Card_IsArchfiend(int id);
extern int Card_IsGravekeeper(int id);
extern int func_0202e60c(int card);
extern int Card_IsDarkScorpion(int id);
extern int Card_IsAmazoness(int id);
extern int Card_IsNinja(int id);
extern int Card_IsLvMonster(int id);
extern int Card_IsElementalHero(int id);
extern int Card_IsDestinyHero(int id);
extern int func_0202ed04(int card);
extern int Card_IsOjama(int id);
extern int func_0202ef08(int card);
extern int func_0202ef38(int card);
extern int func_0202effc(int card);
extern int Card_IsAncientGear(int id);
extern int func_0202f164(int card);
extern int func_0202f1d8(int card);
extern int Card_IsHarpie(int id);
extern int Card_IsRoid(int id);
extern int Card_IsVehicroid(int id);
extern int func_0202f430(int card);
extern int func_0202f410(int card);
extern int func_0202f46c(int card);
extern int func_0202f500(int card);
extern int Card_IsElementalOrDestinyHero(int id);
extern int func_0202f59c(int card);
extern int Card_IsGadget(int id);

int (*const data_020be794[35])(int card) = {
    Card_MatchesBlueEyesWhiteDragon, func_0202b454, func_0202b46c, func_0202b484,
    func_0202b49c, func_0202b4b4, func_0202b4d4, Card_HasToonName,
    Card_IsArchfiend, Card_IsGravekeeper, func_0202e60c, Card_IsDarkScorpion,
    Card_IsAmazoness, Card_IsNinja, Card_IsLvMonster, Card_IsElementalHero,
    Card_IsDestinyHero, func_0202ed04, Card_IsOjama, func_0202ef08,
    func_0202ef38, func_0202effc, Card_IsAncientGear, func_0202f164,
    func_0202f1d8, Card_IsHarpie, Card_IsRoid, Card_IsVehicroid,
    func_0202f430, func_0202f410, func_0202f46c, func_0202f500,
    Card_IsElementalOrDestinyHero, func_0202f59c, Card_IsGadget,
};
