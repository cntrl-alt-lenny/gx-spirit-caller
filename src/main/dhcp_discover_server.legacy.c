/* dhcp_discover_server: init sequence (CPS_SocUse/CPS_SocDatagramMode/
 * func_02070f78 -- same shape as resolve_sub.legacy.c's sibling),
 * then a 4-iteration loop calling dhcp_analyze_response(dhcp_send_discover(), i)
 * until it returns 1 or the loop is exhausted, then CPS_SocRelease();
 * returns 1 iff the loop broke on a match.
 */

#include <nitro/cps_soc.h>

extern void func_02070f78(int a, int b, int c);
extern int dhcp_send_discover(void);
extern int dhcp_analyze_response(int a, int b);

int dhcp_discover_server(void) {
    int r5;
    int i;

    CPS_SocUse();
    CPS_SocDatagramMode();
    func_02070f78(0x44, 0x43, -1);

    i = 0;
    do {
        r5 = dhcp_analyze_response(dhcp_send_discover(), i);
        if (r5 == 1) break;
        i++;
    } while (i < 4);

    CPS_SocRelease();
    return r5 == 1 ? 1 : 0;
}
