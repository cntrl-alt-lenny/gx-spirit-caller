int Card_IsUsableByEitherPlayer(int x) {
    switch (x) {
    case 0x1232:
    case 0x149c:
    case 0x1517:
    case 0x1a67:
        return 1;
    }
    return 0;
}
