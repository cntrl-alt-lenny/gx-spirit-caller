#include <nitro/cps_soc.h>
#include <nitro/os_time.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern int CPS_SocGetLength(void);
extern int CPS_SocRead(int *out);
extern int maccmp(const unsigned short *left, const unsigned short *right);
extern void func_0207445c(void);
extern u32 data_0219eee8, data_0219eeec, data_0219eef8, data_0219ef00, data_0219ef18, gOwnIpAddress;
extern u32 data_0219ef34[2];
extern u16 data_0219ef2c[];
extern int (*data_0219ef14)(void);
#define BE32(p) (((u32)(u16)(((p)[0] << 8) | (p)[1]) << 16) | (u16)(((p)[2] << 8) | (p)[3]))

int dhcp_analyze_response(u32 id, int timeout) {
    int len;
    int result;
    u32 start;
    int limit;

    limit = (timeout + 1) * 15;
    start = OS_GetTick() >> 16;
    result = 0;
    while (data_0219ef14() != 0 && result == 0 && (int)((u32)(OS_GetTick() >> 16) -
        start) < limit) {
        if (CPS_SocGetLength() == 0) {
            func_0207445c();
        } else {
            u8 *p = (u8 *)CPS_SocRead(&len);

            if ((u32)len > 0xf0 && p[0] == 2 && id == ((u32)(u16)((*(u16 *)(p + 4) >> 8) |
                (*(u16 *)(p + 4) << 8)) << 16 | (u16)((*(u16 *)(p + 6) >> 8) | (*(u16 *)(p + 6) <<
                8))) && maccmp((u16 *)(p + 0x1c), data_0219ef2c) == 0) {
                u8 *end;
                u32 value;

                value = BE32(p + 0x10);
                end = p + len;
                result = 3;
                if (p[0xec] == 0x63 && p[0xed] == 0x82 && p[0xee] == 0x53) {
                    u8 *base = p;

                    p += 0xf0;
                    if (base[0xef] == 0x63) {
                        u8 tag;
                        while (p < end && (tag = *p++) != 0xff) {
                            if (tag != 0) {
                                switch (tag) {
                                case 1:
                                    data_0219eee8 = BE32(p + 1);
                                    break;
                                case 3:
                                    data_0219eef8 = BE32(p + 1);
                                    break;
                                case 6:
                                    if (*p < 8) {
                                        data_0219ef34[1] = 0;
                                    } else {
                                        data_0219ef34[1] = BE32(p + 5);
                                    }
                                    data_0219ef34[0] = BE32(p + 1);
                                    break;
                                case 0x33:
                                    data_0219ef18 = BE32(p + 1);
                                    break;
                                case 0x35:
                                    switch (p[1]) {
                                    case 2:
                                        result = 1;
                                        data_0219ef00 = value;
                                        break;
                                    case 5:
                                        result = 2;
                                        gOwnIpAddress = value;
                                        break;
                                    }
                                    break;
                                case 0x36:
                                    data_0219eeec = BE32(p + 1);
                                    break;
                                }
                                p += *p + 1;
                            }
                        }
                    }
                }
            }
            CPS_SocConsume(len);
        }
    }
    return result;
}
