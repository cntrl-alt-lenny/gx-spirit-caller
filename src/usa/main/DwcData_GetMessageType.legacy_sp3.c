#include "../game/network_text.h"

#include <runtime/string.h>

extern void func_02094688(const void *src, void *dst, unsigned int size);

int DwcData_GetMessageType(void *message) {
    struct {
        int size;
        unsigned short type;
        char tag[2];
        int pad08;
    } header;

    func_02094688(message, &header, 8);
    if (memcmp(header.tag, gDwcDataMessageTag, sizeof(header.tag)) == 0) {
        return header.type;
    }
    return 0;
}
