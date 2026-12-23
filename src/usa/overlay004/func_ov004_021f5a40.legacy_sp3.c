#include "ov004_wifi.h"

extern char data_ov004_0220ad3c[];
extern char data_ov004_0220ad54[];
extern char data_ov004_0220ad6c[];

void func_ov004_021f5a40(void)
{
    func_ov004_021e38fc(data_ov004_0220ad3c, func_0208f700);
    func_ov004_021e38fc(data_ov004_0220ad54, func_0208ff04);
    func_ov004_021e38fc(data_ov004_0220ad6c, func_0208fa40);

    *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & ~3) | 3;
    *(volatile unsigned short *)0x0400100a = (*(volatile unsigned short *)0x0400100a & ~3) | 3;
    *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & ~3) | 3;
    *(volatile unsigned short *)0x0400000a = (*(volatile unsigned short *)0x0400000a & ~3) | 3;
    *(volatile unsigned short *)0x0400000c = (*(volatile unsigned short *)0x0400000c & ~3) | 3;
}
