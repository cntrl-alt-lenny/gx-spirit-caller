#include <nitro/os_time.h>
#include <nitro/rtc.h>

typedef struct {
    unsigned long long a;
    unsigned long long b;
    unsigned short info;
    unsigned short counter;
} Record;
extern void DWCi_BM_GetWiFiInfo(Record *rec);
extern unsigned int func_020931e8(void);
extern void func_02093a20(unsigned char *out);
extern unsigned long long func_020450d0(unsigned int, unsigned int, unsigned int, unsigned int);
int func_02044cb8(Record *rec) {
    unsigned char mac[6] = {0, 0, 0, 0, 0, 0};
    int date[4];
    int time[4];
    long long seconds;
    int seed;
    unsigned int multiplier;
    unsigned int addend;
    int address;
    unsigned char flag;
    DWCi_BM_GetWiFiInfo(rec);
    RTC_Init();
    if (RTC_GetDate(date) != 0) return 0;
    if (RTC_GetTime(time) != 0) return 0;
    seconds = RTC_ConvertDateTimeToSecond(date, time);
    if (seconds < 0) return 0;
    /* The original adds the address of OS_GetTick to the time without calling it. */
    if (func_020931e8() != 0) seconds += (unsigned int)OS_GetTick;
    multiplier = 0x5d588b65;
    addend = 0x269ec3;
    func_02093a20(mac);
    seed = (unsigned int)seconds;
    flag = ((mac[0] << 16) | (mac[1] << 8) | mac[2]) != 0x9bf;
    address = (mac[3] << 16) | (mac[4] << 8) | mac[5];
    seed = seed * multiplier + addend;
    rec->info = (((unsigned int)seed >> 16) * 1000) >> 16;
    rec->b = 0;
    while (rec->b == 0) {
        seed = seed * multiplier + addend;
        while (seed == 0 || rec->counter == (unsigned short)seed)
            seed = seed * multiplier + addend;
        rec->counter = seed;
        rec->b = func_020450d0(rec->counter, address, flag, 0);
    }
    return 1;
}
