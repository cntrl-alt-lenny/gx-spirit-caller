/* set_fixed_ip: poll loop; waits up to 0x17 ticks (48-bit timer >> 16)
 * while the callback at data_0219ee34 stays non-zero. */
#include <nitro/os_time.h>

extern int (*data_0219ee04)(void);
extern int (*data_0219ee34)(void);
extern int data_0219ee3c;
extern unsigned char data_0219ede4;
extern void send_arprequest(int a);
extern void func_02091680(int n);
extern void reset_network_vars(int n);

void set_fixed_ip(void) {
    unsigned int t0;

    data_0219ee04();
    if (data_0219ee3c == 0) {
        return;
    }
    send_arprequest(data_0219ee3c);
    func_02091680(100);
    send_arprequest(data_0219ee3c);
    t0 = (unsigned int)(OS_GetTick() >> 16);
    while (data_0219ee34() != 0 && (int)((unsigned int)(OS_GetTick() >> 16) - t0) < 0x17) {
        if (data_0219ede4 != 0) {
            reset_network_vars(4);
            return;
        }
        func_02091680(100);
    }
}
