extern int Card_IsSpirit(int id);
extern int Card_GetSpecialSummonOnlyKind(int a);

int Card_CanSpecialSummonByEffect(int a) {
    int result;
    if (Card_IsSpirit(a)) return 0;
    switch (a) {
    case 0x157d:
    case 0x157e:
    case 0x15fc:
    case 0x16ec:
    case 0x1725:
    case 0x1729:
    case 0x1771:
    case 0x17bc:
    case 0x18ab:
    case 0x18ac:
    case 0x18c8:
    case 0x18c9:
    case 0x18e0:
    case 0x1905:
    case 0x1938:
    case 0x193b:
    case 0x1943:
    case 0x1956:
    case 0x1957:
    case 0x1958:
    case 0x1981:
    case 0x1985:
    case 0x1986:
    case 0x1987:
    case 0x19a8:
    case 0x19a9:
    case 0x19cd:
    case 0x19ce:
    case 0x19ef:
    case 0x19f3:
    case 0x19f4:
    case 0x19ff:
    case 0x1a00:
    case 0x1a01:
    case 0x1a40:
    case 0x1a4e:
    case 0x1a58:
    case 0x1a62:
    case 0x1ab1:
    case 0x1ae1:
    case 0x1ae8:
    case 0x1b1a:
    case 0x1b2e:
    case 0x1b2f:
        return 0;
    }
    result = Card_GetSpecialSummonOnlyKind(a);
    switch (result) { case 2: case 4: return 0; }
    return 1;
}

