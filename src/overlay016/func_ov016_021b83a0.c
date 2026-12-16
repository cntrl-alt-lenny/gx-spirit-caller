typedef struct { unsigned int a, b; unsigned char pad8[0x14]; struct { unsigned int low8:8; unsigned int :24; }; unsigned char pad20[4]; struct { unsigned int :17; unsigned int mid4:4; unsigned int :11; }; } state_t;
extern state_t data_02102c90[];
typedef struct { unsigned int value; unsigned int mode:3; unsigned int :29; } Settings;
extern Settings data_02104f4c;
extern char data_ov016_021b9454[];
extern void func_02001d68(int);
extern void func_02001d0c(state_t *, int, int);
extern void func_02005088(int, int, int, int, int, int);
extern unsigned short *func_0202c0c0(int);
extern char *func_0208df0c(void);
extern void func_02094504(int, void *, int);
extern int func_020054a4(void *, int);
extern int func_020a978c(unsigned char *, const char *, ...);
void func_ov016_021b83a0(char *self, char *entry) {
 unsigned short out[16]; unsigned char a[16], b[16];
 int j, i, m, y, n, x;
 char *buffer;
 unsigned short *w, *v, *u, *t, *s;
 func_02001d68(*(unsigned char *)(entry+0x10));
 func_02001d0c(data_02102c90, 0x10, 2);
 if (*(signed char *)(entry+0x11) == 0) s = func_0202c0c0(0); else s = (unsigned short *)(entry+0x11);
 func_02094504(0, func_0208df0c()+0x4080, 0x400);
 buffer = func_0208df0c();
 func_02005088((unsigned int)data_02102c90, (int)s, (int)(buffer+0x4080), 2, 1, 12);
 x=0;
 func_02001d68(*(unsigned char *)(entry+0x26));
 func_02001d0c(data_02102c90, 0x14, 2);
 if (*(signed char *)(entry+0x27)) t = (unsigned short *)(entry+0x27); else t = func_0202c0c0(0);
 n=func_020054a4(t,12);
 if (0x90-n >= 0x14) x+=0x14; else x+=0x8e - n;
 func_02094504(0, func_0208df0c()+0x4480, 0x500);
 buffer = func_0208df0c();
 func_02005088((int)(char *)data_02102c90, (int)t, (int)(buffer+0x4480),x+6,1,12);
 y=0;
 func_02001d68(data_02104f4c.mode);
 func_02001d0c(data_02102c90,0x14,2);
 if (*(int *)(entry+0x44)) u=func_0202c0c0(*(int *)(self+0x1d4)+0x76c); else u=func_0202c0c0(0);
 m=func_020054a4(u,12);
 if (0x90-m >= 0x14) y+=0x14; else y+=0x8e - m;
 func_02094504(0,func_0208df0c()+0x4980,0x500);
 buffer = func_0208df0c();
 func_02005088((unsigned int)(char *)data_02102c90, (int)u, (int)(buffer+0x4980),y+6,1,12);
 func_02001d68(0);
 func_02001d0c(data_02102c90,4,2);
 func_02094504(0,func_0208df0c()+0x5500,0x100);
 if (!*(int *)(entry+0x44)) v=func_0202c0c0(0); else {
   i=0;
   func_020a978c(a,data_ov016_021b9454,*(unsigned short *)(entry+0x40));
   while (a[i]) {
       out[i] = ((a[i] + 0x1f) << 8) | 0x82;
       i++;
   }
   out[i]=0; v=out;
 }
 n=func_020054a4(v,12);
 buffer = func_0208df0c();
 func_02005088((long long)data_02102c90, (int)v, (int)(buffer+0x5500),(0x20-n)/2,3,12);
 func_02001d0c(data_02102c90,4,2);
 func_02094504(0,func_0208df0c()+0x5600,0x100);
 if (!*(int *)(entry+0x44)) w=func_0202c0c0(0); else {
   j=0;
   func_020a978c(b,data_ov016_021b9454,*(unsigned short *)(entry+0x42));
   while (b[j]) {
       out[j] = ((b[j] + 0x1f) << 8) | 0x82;
       j++;
   }
   out[j]=0; w=out;
 }
 n=func_020054a4(w,12);
 buffer = func_0208df0c();
 func_02005088((int)data_02102c90, (int)w, (int)(buffer+0x5600),(0x20-n)/2,3,12);
 func_02001d68(data_02104f4c.mode);
}
