#include "ov004_wifi.h"

u16 *func_ov004_021e7cb4(MessageFile *table, int index, int column, int value) {
    u16 *row = (u16 *)(table->texts + table->offsets[index & 0xffff]);
    if (column >= 0) {
        row[column] = value + 0x30;
    }
    return row;
}
