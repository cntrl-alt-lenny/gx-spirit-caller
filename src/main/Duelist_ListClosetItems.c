#include "game/duelist.h"

int Duelist_ListClosetItems(int duelist, unsigned char *items) {
    int count;

    GetSystemWork();
    count = 0;
    switch (duelist) {
    case 27:
        items[count++] = 1;
        break;
    case 63:
        items[count++] = 2;
        break;
    case 28:
        items[count++] = 3;
        break;
    case 94:
        items[count++] = 4;
        break;
    case 25:
        items[count++] = 5;
        break;
    case 62:
        items[count++] = 9;
        break;
    case 57:
        items[count++] = 10;
        break;
    case 41:
        items[count++] = 17;
        break;
    case 54:
        items[count++] = 19;
        break;
    case 56:
        items[count++] = 20;
        break;
    case 53:
        items[count++] = 21;
        break;
    case 58:
    case 72:
        items[count++] = 22;
        break;
    case 49:
        items[count++] = 6;
        items[count++] = 18;
        break;
    case 5:
    case 75:
        items[count++] = 8;
        items[count++] = 7;
        break;
    }
    return count;
}
