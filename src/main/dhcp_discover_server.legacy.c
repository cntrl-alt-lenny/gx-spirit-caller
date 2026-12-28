#include <nitro/cps_soc.h>

extern void Cps_SetSocketEndpoints(int a, int b, int c);
extern int dhcp_send_discover(void);
extern int dhcp_analyze_response(unsigned int transactionId, int attempt);

int dhcp_discover_server(void) {
    int r5;
    int i;

    CPS_SocUse();
    CPS_SocDatagramMode();
    Cps_SetSocketEndpoints(0x44, 0x43, -1);
    i = 0;
    do {
        r5 = dhcp_analyze_response(dhcp_send_discover(), i);
        if (r5 == 1) {
            break;
        }
        i++;
    } while (i < 4);
    CPS_SocRelease();
    return r5 == 1 ? 1 : 0;
}
