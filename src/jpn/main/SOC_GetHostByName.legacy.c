#include <nitro/mi.h>

typedef struct {
    char          *name;
    char         **aliases;
    unsigned short addrtype;
    unsigned short length;
    unsigned int **addr_list;
} hostent_0206ebe8_t;

extern char data_0219ecdc[];
extern hostent_0206ebe8_t data_0219ec84;
extern unsigned int *data_0219ec7c[2];
extern unsigned int data_0219ec70;
extern unsigned int SOCL_Resolve(void *arg0);
extern void STD_CopyLString(void *dst, void *src, int n);

hostent_0206ebe8_t *SOC_GetHostByName(char *name) {
    unsigned int addr = SOCL_Resolve(name);
    unsigned int net;

    if (addr == 0) {
        return 0;
    }
    MI_CpuFill8(data_0219ecdc, 0, 0x101);
    STD_CopyLString(data_0219ecdc, name, 0x101);
    net = ((addr >> 24) & 0xff) | ((addr >> 8) & 0xff00) | ((addr << 8) & 0xff0000) | ((addr << 24) & 0xff000000);
    data_0219ec84.name = data_0219ecdc;
    data_0219ec84.aliases = 0;
    data_0219ec84.addrtype = 2;
    data_0219ec84.length = 4;
    data_0219ec84.addr_list = data_0219ec7c;
    data_0219ec7c[0] = &data_0219ec70;
    data_0219ec7c[1] = 0;
    data_0219ec70 = net;
    return &data_0219ec84;
}
