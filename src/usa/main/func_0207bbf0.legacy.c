typedef unsigned char u8;
typedef struct { int f0; unsigned short f4,f6,f8; unsigned char bytes[6]; unsigned short mode,len; unsigned char data[32]; unsigned short extra; } ScanParam;
typedef struct { u8 pad[0x2260]; int state; u8 pad2[0x1c]; unsigned short result; u8 pad3[2]; int count; ScanParam msg; } Context;
typedef struct { unsigned short pad0,state,pad4,pad6,kind,mask,padc,count; char *items[16]; unsigned short ids[16]; } ScanCallback;
extern Context *data_021a07ac;
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);
extern void func_0207b168(void *a, void *b, unsigned int c);
extern void func_020927e4(void *p, unsigned int size);
extern void func_0207af50(int a0);
extern void func_0207a780(ScanCallback *self);
extern int func_0209ea54(void (*callback)(ScanCallback *), ScanParam *msg);
int func_0207bbf0(void *a, void *b, unsigned int c) {
 int mask = OS_DisableIrq();
 Context *ctx = data_021a07ac;
 if (ctx == 0) { OS_RestoreIrq(mask); return 1; }
 switch (ctx->state) {
 case 5: func_0207b168(a,b,c); OS_RestoreIrq(mask); return 2;
 case 6: func_0207b168(a,b,c); OS_RestoreIrq(mask); return 0;
 default: OS_RestoreIrq(mask); return 1;
 case 3: func_0207b168(a,b,c); break;
 }
 func_020927e4((void *)data_021a07ac->msg.f0, data_021a07ac->msg.f4);
 data_021a07ac->count++;
 switch (func_0209ea54(func_0207a780, &data_021a07ac->msg)) {
 case 2: func_0207af50(5); data_021a07ac->result=3; break;
 case 8: OS_RestoreIrq(mask); return 4;
 case 3: default: func_0207af50(11); OS_RestoreIrq(mask); return 7;
 }
 OS_RestoreIrq(mask); return 3;
}


