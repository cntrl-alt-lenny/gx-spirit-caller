/* data_020be794 -- 35-entry function-pointer dispatch table (140 bytes).
 *
 * Sole consumer Card_ListLinked.s ("Card_SearchSlot"): a runtime loop with a
 * hard `cmp r5,#0x23` (35) bound,
 * computed-stride `[r4, r5, lsl #0x2]` indexing, `blx`-calling each
 * entry with the caller's own card handle and collecting results into
 * a 35-slot stack array. Identical loop confirmed in all 3 regions
 * (src/usa/main/func_0202b4a0.s, src/jpn/main/func_0202b4a0.s). Every
 * one of the 35 entries is independently confirmed by its own
 * relocation in config/eur/arm9/relocs.txt (0x020be794-0x020be81c,
 * kind:load, one per 4-byte slot) -- the strongest class of evidence
 * available in this project. Carved from a previously-unclaimed
 * delinks.txt gap; first 7 entries already named
 * Card_GetAttrA..Card_GetAttrG.
 */

extern int func_0202b43c(void *card);
extern int func_0202b454(void *card);
extern int func_0202b46c(void *card);
extern int func_0202b484(void *card);
extern int func_0202b49c(void *card);
extern int func_0202b4b4(void *card);
extern int func_0202b4d4(void *card);
extern int Card_HasToonName(void *card);
extern int Card_IsArchfiend(void *card);
extern int Card_IsGravekeeper(void *card);
extern int func_0202e60c(void *card);
extern int Card_IsDarkScorpion(void *card);
extern int Card_IsAmazoness(void *card);
extern int Card_IsNinja(void *card);
extern int Card_IsLvMonster(void *card);
extern int Card_IsElementalHero(void *card);
extern int Card_IsDestinyHero(void *card);
extern int func_0202ed04(void *card);
extern int Card_IsOjama(void *card);
extern int func_0202ef08(void *card);
extern int func_0202ef38(void *card);
extern int func_0202effc(void *card);
extern int Card_IsAncientGear(void *card);
extern int func_0202f164(void *card);
extern int func_0202f1d8(void *card);
extern int Card_IsHarpie(void *card);
extern int Card_IsRoid(void *card);
extern int Card_IsVehicroid(void *card);
extern int func_0202f430(void *card);
extern int func_0202f410(void *card);
extern int func_0202f46c(void *card);
extern int func_0202f500(void *card);
extern int Card_IsElementalOrDestinyHero(void *card);
extern int func_0202f59c(void *card);
extern int Card_IsGadget(void *card);

int (*const data_020be794[35])(void *card) = {
    func_0202b43c, func_0202b454, func_0202b46c, func_0202b484,
    func_0202b49c, func_0202b4b4, func_0202b4d4, Card_HasToonName,
    Card_IsArchfiend, Card_IsGravekeeper, func_0202e60c, Card_IsDarkScorpion,
    Card_IsAmazoness, Card_IsNinja, Card_IsLvMonster, Card_IsElementalHero,
    Card_IsDestinyHero, func_0202ed04, Card_IsOjama, func_0202ef08,
    func_0202ef38, func_0202effc, Card_IsAncientGear, func_0202f164,
    func_0202f1d8, Card_IsHarpie, Card_IsRoid, Card_IsVehicroid,
    func_0202f430, func_0202f410, func_0202f46c, func_0202f500,
    Card_IsElementalOrDestinyHero, func_0202f59c, Card_IsGadget,
};
