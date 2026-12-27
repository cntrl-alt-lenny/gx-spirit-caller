#include <nitro/os_irq.h>

typedef signed char s8;
typedef unsigned short u16;
struct Inner0206 {
    char _pad0[0xf8];
    int f_f8;
    char _pad1[0xfe - 0xfc];
    s8 f_fe;
};
struct S0206cf {
    char _pad0[0x64];
    struct Inner0206 *f_64;
    char _pad1[0x70 - 0x68];
    short f_70;
    char _pad2[0x73 - 0x72];
    s8 f_73;
    u16 f_74;
};
extern int SOCLi_ReadCPSBuffer(struct S0206cf *a, int *out_delta, u16 *out_a, u16 *out_18,
        int *out_1c);
extern void func_02094688(int a, int b, int c);

int SOCLi_CopyCPSBuffer(struct S0206cf *socket, int buffer, int size, u16 *port,
    unsigned int *address) {
    int local8, localC;
    u16 local4, local6;
    int saved = OS_DisableIrq();
    int status = SOCLi_ReadCPSBuffer(socket, &local8, &local4, &local6, &localC);
    int r4;

    if (status != 0) {
        if (local8 == 0) {
            r4 = ~5;
        } else {
            int flag = 1;
            s8 byte73 = socket->f_73;

            r4 = local8;
            if (size > local8) {
                size = local8;
            }
            if (byte73 == 0) {
            } else if (byte73 != 4) {
                flag = 0;
            }
            if (flag != 0) {
                r4 = size;
            }
            func_02094688(status, buffer, size);
            if (socket->f_64->f_fe == 0) {
                socket->f_64->f_f8 += r4;
            }
        }
    } else {
        if (local8 == 0) {
            r4 = 0;
        } else {
            r4 = ~0x1b;
        }
        socket->f_70 &= ~6;
    }
    if (r4 >= 0) {
        if (port != 0) {
            if (address != 0) {
                *port = local6;
                *address = localC;
            }
        }
        if (socket->f_74 == 0) {
            socket->f_74 = local4;
        }
    }
    OS_RestoreIrq(saved);
    return r4;
}
