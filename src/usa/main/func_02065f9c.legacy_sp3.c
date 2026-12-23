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
extern void func_02066e2c(Buffer *, unsigned char, const unsigned char *);
extern void func_02067220(Buffer *, char *);
extern void func_02067280(Buffer *, int);
extern void func_02066a14(int, int, int, unsigned char *, int, unsigned char *, int, unsigned char *);
extern int func_02054c34(int, void *, int, int, void *, int);
extern int func_020552bc(void);
extern int func_020a9698(char *, const char *, ...);
/* This call supplies only r0 although the definition saves four argument words. */
extern void *func_0206e704();
void func_02065f9c(Conn *c, int mode) {
 Buffer b;
 char tmp[20];
 int i;
 b.len = 0;
 func_02066e2c(&b, 3, c->id);
 for (i=0; i<data_0219ea8c; i++) {
  func_020a9698(tmp, data_02101614, i);
  func_02067220(&b, tmp);
  func_02067220(&b, func_0206e704(data_0219ea90[i]));
 }
 func_02067220(&b, data_02101620);
 func_02067280(&b, c->f_c0);
 func_02067220(&b, data_0210162c);
 func_02067220(&b, c->f_c8 ? data_02101634 : data_02101638);
 if (mode != 0) {
  func_02067220(&b, data_0210163c);
  func_02067280(&b, mode);
 }
 func_02067220(&b, data_0210164c);
 func_02067220(&b, c->text);
 if(c->f_a8 != 0) {
  func_02067220(&b, data_02101658);
  func_02067280(&b, c->f_104);
  func_02067220(&b, data_02101664);
  func_02067280(&b, c->f_108);
 }
 if(mode != 2) {
  func_02066a14((int)c, (int)(unsigned long)&b, 255, 0, 255, 0, 255, 0);
 } else {
  if(0x800-b.len >= 1) b.b[b.len++] = 0;
 }
 func_02054c34(c->sock, &b, b.len, 0, c->addr, 8);
 c->f_ac = func_020552bc();
 c->f_b0 = c->f_ac;
 if(mode != 0) c->f_b4 = 0;
}








