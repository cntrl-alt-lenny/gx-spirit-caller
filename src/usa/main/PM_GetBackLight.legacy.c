extern int Pm_ReadRegister(int index, unsigned short *value);

int PM_GetBackLight(int *p8, int *p4) {
    unsigned short status;
    int r;
    r = Pm_ReadRegister(0, &status);
    if (r != 0) {
        return r;
    }
    if (p8 != 0) {
        *p8 = (status & 8) ? 1 : 0;
    }
    if (p4 != 0) {
        *p4 = (status & 4) ? 1 : 0;
    }
    return r;
}

