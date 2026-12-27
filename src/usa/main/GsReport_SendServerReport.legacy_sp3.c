#include <runtime/stdio.h>

typedef struct { unsigned char b[0x800]; int len; } Buffer;
typedef struct {
 int sock; char text[0x80]; unsigned char id[0x24];
 int f_a8; int f_ac; int f_b0; int f_b4; char pad_b8[8];
 int f_c0; int f_c4; int f_c8; char addr[8]; char pad_d4[0x30];
 int f_104; unsigned short f_108;
} Conn;
extern int data_0219ea8c;
typedef struct { int addr; } InAddr;
extern InAddr data_0219ea90[];
extern char data_02101614[], data_02101620[], data_0210162c[], data_02101634[], data_02101638[], data_0210163c[], data_0210164c[], data_02101658[], data_02101664[];
extern void func_02066e2c(Buffer *dst, unsigned char tag, const unsigned char *src);
extern void GsReport_AppendString(Buffer *, char *);
extern void GsReport_AppendInt(Buffer *, int);
extern void func_02066a14(int, int, int, unsigned char *, int, unsigned char *, int, unsigned char *);
extern int Gs_SendDatagram(int sock, void *buf, int len, int flags, void *to, int tolen);
extern int Gs_GetMilliseconds(void);
extern void *SOC_InetNtoA(InAddr address);
void GsReport_SendServerReport(Conn *c, int mode) {
 Buffer b;
 char tmp[20];
 int i;
 b.len = 0;
 func_02066e2c(&b, 3, c->id);
 for (i=0; i<data_0219ea8c; i++) {
  sprintf(tmp, data_02101614, i);
  GsReport_AppendString(&b, tmp);
  GsReport_AppendString(&b, SOC_InetNtoA(data_0219ea90[i]));
 }
 GsReport_AppendString(&b, data_02101620);
 GsReport_AppendInt(&b, c->f_c0);
 GsReport_AppendString(&b, data_0210162c);
 GsReport_AppendString(&b, c->f_c8 ? data_02101634 : data_02101638);
 if (mode != 0) {
  GsReport_AppendString(&b, data_0210163c);
  GsReport_AppendInt(&b, mode);
 }
 GsReport_AppendString(&b, data_0210164c);
 GsReport_AppendString(&b, c->text);
 if(c->f_a8 != 0) {
  GsReport_AppendString(&b, data_02101658);
  GsReport_AppendInt(&b, c->f_104);
  GsReport_AppendString(&b, data_02101664);
  GsReport_AppendInt(&b, c->f_108);
 }
 if(mode != 2) {
  func_02066a14((int)c, (int)(unsigned long)&b, 255, 0, 255, 0, 255, 0);
 } else {
  if(0x800-b.len >= 1) b.b[b.len++] = 0;
 }
 Gs_SendDatagram(c->sock, &b, b.len, 0, c->addr, 8);
 c->f_ac = Gs_GetMilliseconds();
 c->f_b0 = c->f_ac;
 if(mode != 0) c->f_b4 = 0;
}
