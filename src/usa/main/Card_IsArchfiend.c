int Card_IsArchfiend(int x) {
    switch (x) {
    case 0xfbc:
    case 0x1070:
    case 0x107f:
    case 0x10ab:
    case 0x10d6:
    case 0x127f:
    case 0x12b5:
    case 0x13e3:
    case 0x1441:
    case 0x14b7:
    case 0x14cd:
    case 0x14da:
    case 0x165a:
    case 0x1682:
    case 0x168c:
    case 0x168d:
    case 0x168e:
    case 0x168f:
    case 0x1690:
    case 0x1691:
    case 0x1692:
    case 0x169d:
    case 0x16a4:
    case 0x1911:
        return 1;
    }
    return 0;
}
