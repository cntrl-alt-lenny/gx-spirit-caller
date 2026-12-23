typedef struct { unsigned int a, b; unsigned char pad8[0x14]; struct { unsigned int low8:8; unsigned int :24; }; unsigned char pad20[4]; struct { unsigned int :17; unsigned int mid4:4; unsigned int :11; }; } state_t;
extern state_t data_02102bb0[];
typedef struct { unsigned int value; unsigned int mode:3; unsigned int :29; } Settings;
extern Settings data_02104e6c;
extern char data_ov016_021b92f4[];
extern void func_02001d48(int);
extern void func_02001cec(state_t *, int, int);
extern void func_0200506c(void *, char *, int, int, int, int);
extern char *func_0202c06c(int id);
extern char *func_0208de24(void);
extern void func_02094410(int, void *, int);
extern int func_02005488(char *, int);
extern int func_020a9698(unsigned char *, const char *, ...);
void func_ov016_021b8234(char *self, char *entry) {
 unsigned short out[16]; unsigned char a[16], b[16];
 int j, i, m, y, n, x;
 char *buffer;
 unsigned short *w, *v;
 char *u, *t, *s;
 func_02001d48(*(unsigned char *)(entry+0x10));
 func_02001cec(data_02102bb0, 0x10, 2);
 if (*(signed char *)(entry+0x11) == 0) s = func_0202c06c(0); else s = entry+0x11;
 func_02094410(0, func_0208de24()+0x4080, 0x400);
 buffer = func_0208de24();
 func_0200506c(data_02102bb0, s, (int)(buffer+0x4080), 2, 1, 12);
 x=0;
 func_02001d48(*(unsigned char *)(entry+0x26));
 func_02001cec(data_02102bb0, 0x14, 2);
 if (*(signed char *)(entry+0x27)) t = entry+0x27; else t = func_0202c06c(0);
 n=func_02005488(t,12);
 if (0x90-n >= 0x14) x+=0x14; else x+=0x8e - n;
 func_02094410(0, func_0208de24()+0x4480, 0x500);
 buffer = func_0208de24();
 func_0200506c(data_02102bb0, t, (int)(buffer+0x4480),x+6,1,12);
 y=0;
 func_02001d48(data_02104e6c.mode);
 func_02001cec(data_02102bb0,0x14,2);
 if (*(int *)(entry+0x44)) u=func_0202c06c(*(int *)(self+0x1d4)+0x76c); else u=func_0202c06c(0);
 m=func_02005488(u,12);
 if (0x90-m >= 0x14) y+=0x14; else y+=0x8e - m;
 func_02094410(0,func_0208de24()+0x4980,0x500);
 buffer = func_0208de24();
 func_0200506c(data_02102bb0, u, (int)(buffer+0x4980),y+6,1,12);
 func_02001d48(0);
 func_02001cec(data_02102bb0,4,2);
 func_02094410(0,func_0208de24()+0x5500,0x100);
 if (!*(int *)(entry+0x44)) v=(unsigned short *)func_0202c06c(0); else {
   i=0;
   func_020a9698(a,data_ov016_021b92f4,*(unsigned short *)(entry+0x40));
   while (a[i]) {
       out[i] = ((a[i] + 0x1f) << 8) | 0x82;
       i++;
   }
   out[i]=0; v=out;
 }
 n=func_02005488((char *)v,12);
 buffer = func_0208de24();
 func_0200506c(data_02102bb0, (char *)v, (int)(buffer+0x5500),(0x20-n)/2,3,12);
 func_02001cec(data_02102bb0,4,2);
 func_02094410(0,func_0208de24()+0x5600,0x100);
 if (!*(int *)(entry+0x44)) w=(unsigned short *)func_0202c06c(0); else {
   j=0;
   func_020a9698(b,data_ov016_021b92f4,*(unsigned short *)(entry+0x42));
   while (b[j]) {
       out[j] = ((b[j] + 0x1f) << 8) | 0x82;
       j++;
   }
   out[j]=0; w=out;
 }
 n=func_02005488((char *)w,12);
 buffer = func_0208de24();
 func_0200506c(data_02102bb0, (char *)w, (int)(buffer+0x5600),(0x20-n)/2,3,12);
 func_02001d48(data_02104e6c.mode);
}
