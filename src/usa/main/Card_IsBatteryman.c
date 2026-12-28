int Card_IsBatteryman(int card) {
    switch (card) {
    case 0x18C3:
    case 0x191C:
    case 0x1A2F:
        return 1;
    }
    return 0;
}
