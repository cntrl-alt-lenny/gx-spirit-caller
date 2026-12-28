struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);

int Duelist_ListClosetItems(int duelist, unsigned char *items) {
    int count;

    GetSystemWork();
    count = 0;
    switch (duelist) {
    case 0x1b:
        items[count++] = 1;
        break;
    case 0x3f:
        items[count++] = 2;
        break;
    case 0x1c:
        items[count++] = 3;
        break;
    case 0x5e:
        items[count++] = 4;
        break;
    case 0x19:
        items[count++] = 5;
        break;
    case 0x3e:
        items[count++] = 9;
        break;
    case 0x39:
        items[count++] = 0xa;
        break;
    case 0x29:
        items[count++] = 0x11;
        break;
    case 0x36:
        items[count++] = 0x13;
        break;
    case 0x38:
        items[count++] = 0x14;
        break;
    case 0x35:
        items[count++] = 0x15;
        break;
    case 0x3a:
    case 0x48:
        items[count++] = 0x16;
        break;
    case 0x31:
        items[count++] = 6;
        items[count++] = 0x12;
        break;
    case 5:
    case 0x4b:
        items[count++] = 8;
        items[count++] = 7;
        break;
    }
    return count;
}
