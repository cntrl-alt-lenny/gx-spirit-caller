#include <nitro/mi.h>

typedef struct {
    char *name;
    char **aliases;
    unsigned short addrtype;
    unsigned short length;
    unsigned int **addr_list;
} hostent_0206ebe8_t;

extern char gSocHostEntryName[];
extern hostent_0206ebe8_t gSocHostEntry;
extern unsigned int *gSocHostAddressList[2];
extern unsigned int gSocHostAddress;
extern unsigned int SOCL_Resolve(char *name);
extern int STD_CopyLString(void *dst, void *src, int size);

hostent_0206ebe8_t *SOC_GetHostByName(char *name) {
    unsigned int addr = SOCL_Resolve(name);
    unsigned int net;

    if (addr == 0) {
        return 0;
    }
    MI_CpuFill8(gSocHostEntryName, 0, 0x101);
    STD_CopyLString(gSocHostEntryName, name, 0x101);
    net = ((addr >> 24) & 0xff) | ((addr >> 8) & 0xff00) | ((addr << 8) & 0xff0000) | ((addr <<
        24) & 0xff000000);
    gSocHostEntry.name = gSocHostEntryName;
    gSocHostEntry.aliases = 0;
    gSocHostEntry.addrtype = 2;
    gSocHostEntry.length = 4;
    gSocHostEntry.addr_list = gSocHostAddressList;
    gSocHostAddressList[0] = &gSocHostAddress;
    gSocHostAddressList[1] = 0;
    gSocHostAddress = net;
    return &gSocHostEntry;
}
