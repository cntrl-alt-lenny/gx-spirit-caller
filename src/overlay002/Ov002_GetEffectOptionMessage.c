int Ov002_GetEffectOptionMessage(int id, int index)
{
    switch (id) {
    case 0x10f8:
        switch (index) {
        case 0: return 0x196;
        case 1: return 0x197;
        }
        break;
    case 0x1298:
        switch (index) {
        case 0: return 0x1c6;
        case 1: return 0x1c7;
        }
        break;
    case 0x12c6:
    case 0x153d:
    case 0x175a:
        switch (index) {
        case 0: return 0x198;
        case 1: return 0x199;
        }
        break;
    case 0x1388:
        switch (index) {
        case 0: return 0x1ad;
        case 1: return 0x1ae;
        }
        break;
    case 0x14e0:
        switch (index) {
        case 0: return 0x1a4;
        case 1: return 0x1ad;
        }
        break;
    case 0x14fd:
        switch (index) {
        case 0: return 0x1b6;
        case 1: return 0x1b7;
        }
        break;
    case 0x1519:
    case 0x1522:
    case 0x153f:
    case 0x15a5:
    case 0x1746:
        switch (index) {
        case 0: return 0x1b8;
        case 1: return 0x1b9;
        case 2: return 0x1ba;
        }
        break;
    case 0x1532:
        switch (index) {
        case 0: return 0x1a6;
        case 1: return 0x1a7;
        }
        break;
    case 0x1544:
        switch (index) {
        case 0: return 0x1aa;
        case 1: return 0x1ab;
        }
        break;
    case 0x1581:
        switch (index) {
        case 0: return 0x1be;
        case 1: return 0x1bf;
        }
        break;
    case 0x1599:
        switch (index) {
        case 0: return 0x1a8;
        case 1: return 0x1a9;
        }
        break;
    case 0x15cf:
        switch (index) {
        case 0: return 0x1c5;
        case 1: return 0x1cd;
        }
        break;
    case 0x15d3:
    case 0x1916:
        switch (index) {
        case 0: return 0x1c5;
        case 1: return 0x1cc;
        }
        break;
    case 0x15e7:
        switch (index) {
        case 0: return 0x196;
        case 1: return 0x1a4;
        }
        break;
    case 0x15f1:
        switch (index) {
        case 0: return 0x1c2;
        case 1: return 0x1c3;
        }
        break;
    case 0x15f7:
        switch (index) {
        case 0: return 0x1c4;
        case 1: return 0x1c5;
        }
        break;
    case 0x161e:
        switch (index) {
        case 0: return 0x1af;
        case 1: return 0x1a7;
        }
        break;
    case 0x1656:
        switch (index) {
        case 0: return 0x1b0;
        case 1: return 0x1b1;
        case 3: return 0x1b6;
        case 4: return 0x1b7;
        }
        break;
    case 0x1679:
        switch (index) {
        case 0: return 0x1c8;
        case 1: return 0x1c9;
        }
        break;
    case 0x1685:
        switch (index) {
        case 0: return 0x1b2;
        case 1: return 0x1b3;
        }
        break;
    case 0x1686:
        switch (index) {
        case 0: return 0x1b4;
        case 1: return 0x1b5;
        }
        break;
    case 0x1776:
        switch (index) {
        case 0: return 0x1c0;
        case 1: return 0x1c1;
        }
        break;
    case 0x1841:
        switch (index) {
        case 0: return 0x1c0;
        case 1: return 0x1a6;
        }
        break;
    case 0x184e:
        switch (index) {
        case 0: return 0x1ca;
        case 1: return 0x1cb;
        case 2: return 0x1a5;
        case 3: return 0x1c1;
        }
        break;
    case 0x1885:
        switch (index) {
        case 0: return 0x1d1;
        case 1: return 0x1d2;
        }
        break;
    case 0x19d3:
        switch (index) {
        case 0: return 0x1ce;
        case 1: return 0x1cf;
        case 2: return 0x1d0;
        }
        break;
    case 0x1a1c:
    case 0x1a32:
        switch (index) {
        case 0: return 0x1d3;
        case 1: return 0x1d4;
        case 2: return 0x1d5;
        }
        break;
    case 0x1a80:
        switch (index) {
        case 0: return 0x1d6;
        case 1: return 0x1d7;
        }
        break;
    }
    return 0x1ac;
}
