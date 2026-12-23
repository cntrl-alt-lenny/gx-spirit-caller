extern unsigned short data_02104acc[];
extern unsigned short data_ov009_021ad9e0[], data_ov009_021ad9b0[], data_ov009_021ad9bc[], data_ov009_021ad9ec[];
extern int data_ov009_021adaec[], data_ov009_021adb20[];
extern unsigned int func_02006148(void), func_02006160(void);
extern void *func_02006190(void);
extern int func_020221e0(unsigned int, unsigned int);
extern int func_020221f8(int);
extern int func_0202cda4(void);
extern void func_0202cdd0(void);
extern int func_020371b8(int,int,int,int);
extern int func_ov009_021aa3c8(int *, unsigned int);
/* The original passes the dialog pointer; the current C callee declares void. */
extern int func_ov009_021aa4bc(int *);
extern int func_ov009_021aa4f8(int *);
extern int func_ov009_021aaa0c(int *);
extern int func_ov009_021ab66c(int *,int,int);
extern int func_ov009_021ab6d4(int *,int);
extern int func_ov009_021ac378(int, unsigned short *);
extern void func_ov009_021acd80(int *);
extern int func_ov009_021ace3c(void *);
extern int func_ov009_021acf18(int *);
int func_ov009_021ac3f0(int *s) {
 unsigned short keys = data_02104acc[0x2b];
 switch(s[10]) {
 case 0:
 if(data_02104acc[0x29] != 0) {
 unsigned short pressed = data_02104acc[0x2a];
 if(pressed & 1) {
 s[15]=0;
 
switch(s[14]) {
case 3:
 if(s[13]>0) { func_020371b8(0x3a, -1, 0, 1); 
    s[6] &= ~(0xf << (s[7] * 4));
    s[6] |= func_ov009_021ace3c(s) << (s[7] * 4);
    if (s[7] > 0) s[7]--;
 }
 else { func_020371b8(0x43, -1, 0, 1); }
 break;
case 2:
 func_020371b8(0x3a, -1, 0, 1);
 if(s[13]>0) { 
    s[6] &= ~(0xf << (s[7] * 4));
    s[6] |= func_ov009_021ace3c(s) << (s[7] * 4);
    if (s[7] > 0) s[7]--;
 }
 else { s[6]=-1; s[7]=7; }
 break;
case 1:
 if(s[13]>0) { func_020371b8(0x3a, -1, 0, 1); 
    s[6] &= ~(0xf << (s[7] * 4));
    s[6] |= func_ov009_021ace3c(s) << (s[7] * 4);
    if (s[7] > 0) s[7]--;
 }
 else return func_ov009_021acf18(s);
 break;
case 0:
 switch(s[13]) {
 case 1: func_020371b8(0x3a, -1, 0, 1); 
    s[6] &= ~(0xf << (s[7] * 4));
    s[6] |= func_ov009_021ace3c(s) << (s[7] * 4);
    if (s[7] > 0) s[7]--;
 break;
 case 2: func_020371b8(0x38, -1, 0, 1); if(s[7]<7) s[7]++; break;
 case 3: func_020371b8(0x38, -1, 0, 1); if(s[7]>0) s[7]--; break;
 case 0: return func_ov009_021acf18(s);
 } break;
}

 } else if(keys & 0x200) {
 if(s[7]<7) { s[7]++; func_020371b8(0x38, -1, 0, 1); }
 } else if(keys & 0x100) {
 if(s[7]>0) { s[7]--; func_020371b8(0x38, -1, 0, 1); }
 } else if(pressed & 2) {
 if(s[7]==7) { func_020371b8(0x42, -1, 0, 1); func_020221e0(0,func_020221f8(0)|1); return 1; }
 else { func_020371b8(0x43, -1, 0, 1); s[7]++; }
 } else if(keys & 0x20) { func_020371b8(0x38, -1, 0, 1); if(--s[13]<0) s[13]=3; }
 else if(keys & 0x10) { func_020371b8(0x38, -1, 0, 1); if(++s[13]>=4) s[13]=0; }
 else if(keys & 0x40) { func_020371b8(0x38, -1, 0, 1); if(++s[14]>=4) s[14]=0; }
 else if(keys & 0x80) { func_020371b8(0x38, -1, 0, 1); if(--s[14]<0) s[14]=3; }
 } else {
 if(func_02006190()!=0) func_ov009_021acd80(s);
 if(func_ov009_021ac378((int)s,data_ov009_021ad9e0)!=0 && func_02006148()!=0) {
 func_020371b8(0x42, -1, 0, 1); func_020221e0(0,func_020221f8(0)|1); return 1;
 }
 if(func_ov009_021ac378((int)s,data_ov009_021ad9b0)!=0) {
 s[12]++;
 if(s[12]>=20) {
 s[12]-=6;
 if(s[7]<7) { s[7]++; func_020371b8(0x38, -1, 0, 1); }
 }
 }
 if(func_ov009_021ac378((int)s,data_ov009_021ad9bc)!=0) {
 s[12]++;
 if(s[12]>=20) {
 s[12]-=6;
 if(s[7]>0) { s[7]--; func_020371b8(0x38, -1, 0, 1); }
 }
 }
 if(func_02006160()!=0 && s[15]==0) {
 s[12]=0;
 
switch(s[14]) {
case 3:
 if(s[13]>0) { func_020371b8(0x3a, -1, 0, 1); 
    s[6] &= ~(0xf << (s[7] * 4));
    s[6] |= func_ov009_021ace3c(s) << (s[7] * 4);
    if (s[7] > 0) s[7]--;
 }
 else { func_020371b8(0x43, -1, 0, 1); }
 break;
case 2:
 func_020371b8(0x3a, -1, 0, 1);
 if(s[13]>0) { 
    s[6] &= ~(0xf << (s[7] * 4));
    s[6] |= func_ov009_021ace3c(s) << (s[7] * 4);
    if (s[7] > 0) s[7]--;
 }
 else { s[6]=-1; s[7]=7; }
 break;
case 1:
 if(s[13]>0) { func_020371b8(0x3a, -1, 0, 1); 
    s[6] &= ~(0xf << (s[7] * 4));
    s[6] |= func_ov009_021ace3c(s) << (s[7] * 4);
    if (s[7] > 0) s[7]--;
 }
 else return func_ov009_021acf18(s);
 break;
case 0:
 switch(s[13]) {
 case 1: func_020371b8(0x3a, -1, 0, 1); 
    s[6] &= ~(0xf << (s[7] * 4));
    s[6] |= func_ov009_021ace3c(s) << (s[7] * 4);
    if (s[7] > 0) s[7]--;
 break;
 case 2: func_020371b8(0x38, -1, 0, 1); if(s[7]<7) s[7]++; break;
 case 3: func_020371b8(0x38, -1, 0, 1); if(s[7]>0) s[7]--; break;
 case 0: return func_ov009_021acf18(s);
 } break;
}

 }
 } break;
 case 1: {
 int ready=func_ov009_021aa4f8(data_ov009_021adaec);
 if(data_ov009_021adb20[1]==0x80) { func_020371b8(0x98, -1, 0, 1); }
 if(data_ov009_021adb20[1]==0x100) {
 if(s[0]>0) { data_ov009_021adb20[0]=2; func_020371b8(0x99, -1, 0, 1); }
 else { data_ov009_021adb20[0]=3; func_020371b8(0x9a, -1, 0, 1); }
 }
 if(data_ov009_021adb20[1]==0x178) data_ov009_021adaec[1]=1;
 if(data_ov009_021adb20[1]>0x180 && ready!=0) {
 if(s[0]>0) {
 func_ov009_021ab6d4(data_ov009_021adb20,1);
 func_ov009_021ab66c(data_ov009_021adb20,s[8],1);
 func_ov009_021aa3c8(data_ov009_021adaec,0);
 func_020371b8(0x5f, -1, 0, 1);
 } else func_ov009_021aa3c8(data_ov009_021adaec,1);
 s[10]=2;
 }
 } break;
 case 2:
 if(func_0202cda4()!=0 && func_ov009_021ac378((int)s,data_ov009_021ad9ec)!=0 && func_02006148()!=0) func_0202cdd0();
 if(func_ov009_021aa4f8(data_ov009_021adaec)!=0) s[10]=3;
 func_ov009_021aaa0c(data_ov009_021adaec);
 break;
 case 3:
 if(func_ov009_021aa4bc(data_ov009_021adaec)!=0) {
 data_ov009_021adb20[1]=0;
 data_ov009_021adb20[0]=0;
 func_ov009_021ab6d4(data_ov009_021adb20,0);
 if(data_ov009_021adaec[0]!=0) s[7]=7;
 s[10]=0;
 }
 break;
 }
 return 0;
}

