#include <nitro/os_irq.h>
#include <nitro/pxi.h>

extern unsigned char *data_021a9818, *data_021a981c;
extern unsigned int data_021a9814;
/* The IRQ primitive returns the previous CPSR IRQ mask in r0. */
extern void MIi_CpuClear16(int, int, int);
extern void MI_CpuFill8(void *, int, int);
extern void func_020a1d48(void *);
extern void func_020a5c80(int);
extern void MBi_SetParentPieceBuffer(int);
extern void MB_InitSendGameInfoStatus(void);
extern int func_020a3c40(void);
extern void func_020a1600(int, void *);
extern void func_020a4a78(int, void *);
int func_020a3a2c(int arg) {
 int saved, old, i, result;
 saved = OS_DisableIrq();
 *(unsigned short *)(data_021a9818+0x32) = arg;
 data_021a9814 = ((unsigned int)data_021a981c+0x7d1f)&~0x1f;
 old = *(int *)(data_021a981c+0x14e4);
 MIi_CpuClear16(0, (int)(data_021a981c+0x1340), 0x69c0);
 func_020a1d48((void *)old);
 *(int *)(data_021a981c+0x1318) = *(unsigned short *)(data_021a9818+0x500)-6;
 func_020a5c80(*(unsigned short *)(data_021a9818+0x502));
 MBi_SetParentPieceBuffer((int)(data_021a981c+0x1538));
 for(i=0;i<15;i++) {
  ((int *)(data_021a981c+0x14e8))[i]=0;
  *(signed char *)(data_021a981c+0x1526+i)=-1;
 }
 data_021a981c[0x1524]=0;
 MIi_CpuClear16(0,(int)(data_021a981c+0x1788),0x5d40);
 MI_CpuFill8(data_021a981c+0x1754,0,30);
 *(unsigned short *)(data_021a9818+0x524)=1;
 *(void (**)(int,void *))(data_021a9818+0x51c)=func_020a1600;
 *(void (**)(int,void *))(data_021a9818+0x508)=func_020a4a78;
 *(unsigned short *)(data_021a9818+0x34)=*(unsigned short *)(data_021a9818+0x500);
 *(unsigned short *)(data_021a9818+0x518)=(*(unsigned short *)(data_021a9818+0x34)+0x23)&~0x1f;
 *(unsigned short *)(data_021a9818+0x36)=*(unsigned short *)(data_021a9818+0x502);
 *(unsigned short *)(data_021a9818+0x51a)=(((*(unsigned short *)(data_021a9818+0x36)+14)*15+0x29)&~0x1f)*2;
 MB_InitSendGameInfoStatus();
 result=func_020a3c40();
 OS_RestoreIrq(saved);
 *(int *)(data_021a981c+0x74c8)=PXI_IsCallbackReady(15,1);
 return result;
}

