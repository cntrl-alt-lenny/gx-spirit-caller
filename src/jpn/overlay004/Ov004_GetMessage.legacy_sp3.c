#include "ov004_wifi.h"

u16 *Ov004_GetMessage(MessageFile *file, u32 message) {
    return (u16 *)(file->texts + file->offsets[message & 0xffff]);
}
