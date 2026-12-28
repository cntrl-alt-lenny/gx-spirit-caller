int Ov002_IsDoubleSnareTargetId(int id)
{
    switch (id) {
    case 0x1296:
    case 0x1302:
    case 0x14c7:
    case 0x14d5:
    case 0x14da:
    case 0x14de:
    case 0x1529:
    case 0x1534:
    case 0x159d:
    case 0x172e:
    case 0x1760:
    case 0x17b9:
    case 0x17c2:
    case 0x17c6:
    case 0x183a:
    case 0x1936:
    case 0x1955:
    case 0x19c6:
    case 0x1a07:
    case 0x1a1d:
    case 0x1a24:
    case 0x1ab9:
        return 1;
    default:
        return 0;
    }
}
