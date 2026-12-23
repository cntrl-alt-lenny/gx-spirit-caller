typedef struct {
 int sock; char text[0x80]; unsigned char id[0x24];
 int f_a8; int f_ac; int f_b0; int f_b4; int f_b8; int f_bc;
 int f_c0; int f_c4; int f_c8; char addr[8]; char pad_d4[0x30];
 int f_104; unsigned short f_108;
} Conn;
extern Conn *data_02101500;
extern Conn data_02101504;
extern void func_02065f9c(Conn *c, int mode);
extern int func_02054dfc(int unused0);
extern void func_020552a8(int);
/* The original supplies only r0 to this four-argument thunk. */
extern int func_02045364();
void func_020672e0(Conn *c) {
 if (c == 0) c = data_02101500;
 if (c->f_bc != 0) func_02065f9c(c, 2);
 if (c->sock != -1) {
  if (c->f_c4 != 0) func_02054dfc(c->sock);
 }
 c->sock = -1;
 c->f_ac = 0;
 if (c->f_c4 != 0) func_020552a8(c->f_c4);
 if (c != &data_02101504) func_02045364((int)c);
}

