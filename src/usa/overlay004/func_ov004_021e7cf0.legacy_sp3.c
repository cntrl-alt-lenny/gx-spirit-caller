#include "ov004_wifi.h"

u16 *func_ov004_021e7cf0(MessageFile *table, u32 index)
{
    return (u16 *)(table->texts + table->offsets[index & 0xffff]);
}
