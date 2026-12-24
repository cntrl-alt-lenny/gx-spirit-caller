int Layer_GetPlaneBit(int sel)
{
    switch (sel) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 4;
    case 3: return 8;
    case 5: return 1;
    case 6: return 2;
    case 7: return 4;
    case 8: return 8;
    default: return 0;
    }
}
