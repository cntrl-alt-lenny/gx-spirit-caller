/* Ov002_AllowsDuplicateTrigger: may this card stand in the effect list twice for the same copy? All but
 * card 0x18ec may. */
int Ov002_AllowsDuplicateTrigger(int id) {
    switch (id) {
    case 0x18ec:
        return 0;
    default:
        return 1;
    }
}
