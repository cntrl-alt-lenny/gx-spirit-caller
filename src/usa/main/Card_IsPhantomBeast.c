int Card_IsPhantomBeast(int card) {
    switch (card) {
    case 0x1291:
    case 0x1294:
    case 0x1b2a:
    case 0x1b2b:
    case 0x1b2c:
    case 0x1b2d:
        return 1;
    }
    return 0;
}
