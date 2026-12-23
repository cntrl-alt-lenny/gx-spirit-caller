typedef struct { int f0, f4, f8, fc; } Req;
extern void func_0201e78c();
extern int OS_SPrintf(signed char *, const signed char *, ...);
extern void func_ov003_021cd21c(char *, int, int, Req *);
extern int func_ov003_021ccd1c(int, int);
extern struct { char pad[0xba8]; unsigned value; char pad2[0x90]; int selector; } data_02103fcc;
extern int data_02104b88[];
extern struct { int w0; unsigned chan:3; } data_02104e6c;
extern signed char data_ov003_021cf248[];
extern signed char data_ov003_021cf268[];
extern signed char data_ov003_021cf288[];
extern signed char data_ov003_021cf2a8[];
extern signed char data_ov003_021cf2c8[];
extern signed char data_ov003_021cf2e8[];
extern signed char data_ov003_021cf308[];
extern signed char data_ov003_021cf328[];
extern signed char data_ov003_021cf348[];
extern signed char data_ov003_021cf368[];
extern signed char data_ov003_021cf388[];
extern signed char data_ov003_021cf3a8[];
extern signed char data_ov003_021cf3c8[];
extern signed char data_ov003_021cf3e8[];
extern signed char data_ov003_021cf408[];
extern signed char data_ov003_021cf428[];
extern signed char data_ov003_021cf448[];
extern signed char data_ov003_021cf460[];
extern signed char data_ov003_021cf478[];
extern signed char data_ov003_021cf490[];
extern signed char data_ov003_021cf4a8[];
extern signed char data_ov003_021cf4c0[];
extern signed char data_ov003_021cf4d8[];
extern signed char data_ov003_021cf4f0[];
extern signed char data_ov003_021cf508[];
extern signed char data_ov003_021cf520[];
extern signed char data_ov003_021cf538[];
extern signed char data_ov003_021cf550[];
void func_ov003_021ccd68(char *base, int side) {
 signed char buffers[4][64];
 signed char *paths[4];
 unsigned value;
 int index;
 unsigned part;


 index = data_02103fcc.selector ^ side;
 paths[0]=buffers[0];
 paths[1]=buffers[1]; paths[2]=buffers[2]; paths[3]=buffers[3];
 func_0201e78c();
 if (data_02104b88[index] == 0) {
 if (side != 0) value=data_02103fcc.value; else value=*(unsigned *)((char *)&data_02104e6c+0xa64);
 part=(value & 0x1f) >> 0;
 OS_SPrintf(paths[0], data_ov003_021cf248, part);
 OS_SPrintf(paths[1], data_ov003_021cf268, part);
 OS_SPrintf(paths[2], data_ov003_021cf288, part);
 OS_SPrintf(paths[3], data_ov003_021cf2a8, part);
 func_ov003_021cd21c(base,side,0,(Req *)paths);
 part=(value & 0x3e0) >> 5;
 OS_SPrintf(paths[0], data_ov003_021cf2c8, part);
 OS_SPrintf(paths[1], data_ov003_021cf2e8, part);
 OS_SPrintf(paths[2], data_ov003_021cf308, part);
 OS_SPrintf(paths[3], data_ov003_021cf328, part);
 func_ov003_021cd21c(base,side,1,(Req *)paths);
 part=(value & 0x7c00) >> 10;
 OS_SPrintf(paths[0], data_ov003_021cf348, part);
 OS_SPrintf(paths[1], data_ov003_021cf368, part);
 OS_SPrintf(paths[2], data_ov003_021cf388, part);
 OS_SPrintf(paths[3], data_ov003_021cf3a8, part);
 func_ov003_021cd21c(base,side,2,(Req *)paths);
 if (part != 6 && part != 11) {
 part=(value & 0xf8000) >> 15;
 OS_SPrintf(paths[0], data_ov003_021cf3c8, part);
 OS_SPrintf(paths[1], data_ov003_021cf3e8, part);
 OS_SPrintf(paths[2], data_ov003_021cf408, part);
 OS_SPrintf(paths[3], data_ov003_021cf428, part);
 func_ov003_021cd21c(base,side,3,(Req *)paths);
 }
 part=(value & 0x1f00000) >> 20;
 if (part == 0) return;
 OS_SPrintf(paths[0], data_ov003_021cf448, part+0x4b);
 OS_SPrintf(paths[1], data_ov003_021cf460, part+0x4b);
 OS_SPrintf(paths[2], data_ov003_021cf478, part+0x4b);
 OS_SPrintf(paths[3], data_ov003_021cf490, part+0x4b);
 func_ov003_021cd21c(base,side,4,(Req *)paths);
 } else {
 if (data_02104b88[index] == 0x37) {
 if (data_02104e6c.chan == 0) {
 OS_SPrintf(paths[0], data_ov003_021cf4a8, 0x37);
 OS_SPrintf(paths[1], data_ov003_021cf4c0, 0x37);
 OS_SPrintf(paths[2], data_ov003_021cf4d8, 0x37);
 OS_SPrintf(paths[3], data_ov003_021cf4f0, 0x37);
 } else {
 OS_SPrintf(paths[0], data_ov003_021cf508, 0x37);
 OS_SPrintf(paths[1], data_ov003_021cf520, 0x37);
 OS_SPrintf(paths[2], data_ov003_021cf538, 0x37);
 OS_SPrintf(paths[3], data_ov003_021cf550, 0x37);
 }
 } else {
 OS_SPrintf(paths[0], data_ov003_021cf448, data_02104b88[index]);
 OS_SPrintf(paths[1], data_ov003_021cf460, data_02104b88[index]);
 OS_SPrintf(paths[2], data_ov003_021cf478, data_02104b88[index]);
 OS_SPrintf(paths[3], data_ov003_021cf490, data_02104b88[index]);
 }
 func_ov003_021cd21c(base,side,0,(Req *)paths);
 if (!func_ov003_021ccd1c((int)base,data_02104b88[index])) return;
 switch (data_02104b88[index]) {
 case 1:
 OS_SPrintf(paths[0], data_ov003_021cf448, 0x5c);
 OS_SPrintf(paths[1], data_ov003_021cf460, 0x5c);
 OS_SPrintf(paths[2], data_ov003_021cf478, 0x5c);
 OS_SPrintf(paths[3], data_ov003_021cf490, 0x5c);
 func_ov003_021cd21c(base,side,4,(Req *)paths);
 break;
 case 0x4b:
 OS_SPrintf(paths[0], data_ov003_021cf448, 0x5d);
 OS_SPrintf(paths[1], data_ov003_021cf460, 0x5d);
 OS_SPrintf(paths[2], data_ov003_021cf478, 0x5d);
 OS_SPrintf(paths[3], data_ov003_021cf490, 0x5d);
 func_ov003_021cd21c(base,side,4,(Req *)paths);
 break;
 }
 }
}











