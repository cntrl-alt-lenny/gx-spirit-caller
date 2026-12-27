#include <nitro/cps_soc.h>

extern void func_02070f78(int a0, int a1, int a2);
extern int dhcp_send_request(int mode);
extern int dhcp_analyze_response(int id, int timeout);
extern int data_0219eeec;
extern unsigned int data_0219ef18;
extern unsigned int data_0219ef04;

int dhcp_request_server(unsigned int *out, int mode) {
    int result;
    int i;
    unsigned int value;

    CPS_SocUse();
    CPS_SocDatagramMode();
    if (mode == 1) {
        func_02070f78(0x44, 0x43, data_0219eeec);
    } else {
        func_02070f78(0x44, 0x43, -1);
    }
    i = 0;
    do {
        result = dhcp_analyze_response(dhcp_send_request(mode), i);
        if (result != 0) {
            break;
        }
        i++;
    } while (i < 4);
    CPS_SocRelease();
    if (result == 2) {
        *out = data_0219ef18 >> 1;
        data_0219ef04 = (data_0219ef18 * 3) >> 3;
        return 1;
    }
    *out = data_0219ef04 = value = data_0219ef04 >> 1;
    switch (mode) {
    case 1:
        if (value < 60) {
            *out = 1;
            data_0219ef04 = data_0219ef18 >> 3;
        }
        break;
    case 2:
        if (value < 60) {
            *out = 1;
        }
        break;
    }
    return 0;
}
