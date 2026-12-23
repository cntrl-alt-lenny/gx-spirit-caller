/* set_fixed_ip: poll loop; waits up to 0x17 ticks (48-bit timer >> 16)
 * while the callback at data_0219ef14 stays non-zero. */
#include <nitro/os_time.h>

extern int (*data_0219eee4)(void);
extern int (*data_0219ef14)(void);
extern int data_0219ef1c;
extern unsigned char data_0219eec4;
extern void send_arprequest(int a);
extern void func_02091768(int n);
extern void reset_network_vars(int n);

void set_fixed_ip(void) {
    unsigned int t0;

    data_0219eee4();
    if (data_0219ef1c == 0) {
        return;
    }
    send_arprequest(data_0219ef1c);
    func_02091768(100);
    send_arprequest(data_0219ef1c);
    t0 = (unsigned int)(OS_GetTick() >> 16);
    while (data_0219ef14() != 0 && (int)((unsigned int)(OS_GetTick() >> 16) - t0) < 0x17) {
        if (data_0219eec4 != 0) {
            reset_network_vars(4);
            return;
        }
        func_02091768(100);
    }
}
