int Ov002_GetEffectDrawSides(int id)
{
    switch (id) {
    case 0x12cc:
    case 0x12ec:
    case 0x131f:
    case 0x1420:
    case 0x145a:
    case 0x14e2:
    case 0x1548:
    case 0x1567:
    case 0x161a:
    case 0x162a:
    case 0x16c1:
    case 0x16d2:
    case 0x16d9:
    case 0x1748:
    case 0x1774:
    case 0x1776:
    case 0x1790:
    case 0x1888:
    case 0x196f:
    case 0x198d:
    case 0x19b7:
    case 0x1a5b:
    case 0x1b04:
    case 0x1b26:
    case 0x1b59:
        return 1;
    case 0x15aa:
    case 0x17f3:
    case 0x1801:
    case 0x1944:
        return 2;
    case 0x12d5:
    case 0x14e8:
    case 0x1b23:
    case 0x1b5a:
        return 3;
    case 0x1403:
    case 0x16cd:
    case 0x17a5:
    case 0x1841:
    case 0x1847:
    case 0x184e:
    case 0x18f9:
    case 0x191a:
        break;
    }
    return 0;
}
