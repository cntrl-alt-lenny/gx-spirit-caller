/* func_ov002_021e2e18: may this card stand in the effect list twice for the same copy? All but
 * card 0x18ec may. */
int func_ov002_021e2e18(int id) {
    switch (id) {
    case 0x18ec:
        return 0;
    default:
        return 1;
    }
}
