extern unsigned char data_0219b2e0[];

int func_020384e8(int id, int mode) {
    int count;
    int key;
    int value;
    unsigned char *p;
    int i;
    int sum;
    p = *(unsigned char **)(data_0219b2e0 + 0x4c);
    if (p == 0) return -1;
    key = (unsigned short)id;
    count = 0;
    for (;;) {
        count += 32;
        value = *(int *)p;
        p += 4;
        if (count >= key) break;
        if (value >= 0) p += 64;
    }
    if (value < 0) return -1;
    if (mode != 0) {
        int result = ((unsigned short *)p)[key & 31];
        return result == 0xffff ? -1 : result;
    }
    sum = 0;
    i = 0;
    key &= 31;
    do {
        int item = ((unsigned short *)p)[i];
        i++;
        if (item != 0xffff) sum += item;
    } while (i < key);
    return value + sum;
}


