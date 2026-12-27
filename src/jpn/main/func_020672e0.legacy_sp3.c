typedef struct {
 int sock; char text[0x80]; unsigned char id[0x24];
 int f_a8; int f_ac; int f_b0; int f_b4; int f_b8; int f_bc;
 int f_c0; int f_c4; int f_c8; char addr[8]; char pad_d4[0x30];
 int f_104; unsigned short f_108;
} Conn;
extern Conn *data_02101500;
extern Conn data_02101504;
extern void GsReport_SendServerReport(Conn *c, int mode);
extern int Gs_CloseSocket(int socket);
extern void func_020552a8(void);
extern void GsMem_Free(void *block);
void func_020672e0(Conn *c) {
 if (c == 0) c = data_02101500;
 if (c->f_bc != 0) GsReport_SendServerReport(c, 2);
 if (c->sock != -1) {
  if (c->f_c4 != 0) Gs_CloseSocket(c->sock);
 }
 c->sock = -1;
 c->f_ac = 0;
 if (c->f_c4 != 0) func_020552a8();
 if (c != &data_02101504) GsMem_Free(c);
}

