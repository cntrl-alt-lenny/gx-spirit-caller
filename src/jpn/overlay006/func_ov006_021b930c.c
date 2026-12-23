extern int func_0202bacc(int), func_0202de48(int), func_0202b8fc(int), func_0202b92c(int), func_0202bb24(int);
extern unsigned short func_0202b2e8(int), func_0202b060(int);
extern unsigned int func_0202b83c(int), func_0202b824(int), func_0202b854(int), func_0202b86c(int);
extern unsigned short data_ov006_0224f2c0[];
extern int data_ov006_021cb23c[], data_ov006_021cb264[], data_ov006_021cb1cc[], data_ov006_021cb1e8[];
extern unsigned char data_ov006_0225bdc0[];
#define CATEGORY() u=func_0202de48(x); v=func_0202de48(y); p=u==7?254:u==8?255:0; q=v==7?254:v==8?255:0; if(p!=q)return p-q
#define SCORE(mask,fn) if(data_ov006_0224f2c0[0] & mask) { CATEGORY(); if(p==0) { u=vx?(short)fn(x):-2; v=vy?(short)fn(y):-2; if(u!=v)return v-u; } }
#define TABLE(mask,fn,t) if(data_ov006_0224f2c0[0] & mask) { CATEGORY(); if(p==0) { u=fn(x); v=fn(y); p=vx?t[u]:255; q=vy?t[v]:255; if(p!=q)return p-q; } }
int func_ov006_021b930c(unsigned short *a, unsigned short *b) {
 int vx, vy, x, y, u, v, p, q; x=*a; y=*b; vx=func_0202bacc(x); vy=func_0202bacc(y);
 if(data_ov006_0224f2c0[0]&1){u=func_0202b2e8(x);v=func_0202b2e8(y);if(u!=v)return u-v;}
 if(data_ov006_0224f2c0[0]&2){u=func_0202de48(x);v=func_0202de48(y);if(u!=v)return u-v;}
 SCORE(4,func_0202b8fc)
 SCORE(8,func_0202b92c)
 TABLE(16,func_0202b83c,data_ov006_021cb23c)
 TABLE(32,func_0202b824,data_ov006_021cb264)
 if(data_ov006_0224f2c0[0]&64){CATEGORY();if(p==0){u=vx?func_0202b854(x):-1;v=vy?func_0202b854(y):-1;if(u!=v)return v-u;}}
 if(data_ov006_0224f2c0[0]&128){u=func_0202de48(x);v=func_0202de48(y);p=u==7?-2:u==8?-1:u;q=v==7?-2:v==8?-1:v;if(p!=q)return p-q;
 if(u==7){u=func_0202b86c(x);v=func_0202b86c(y);p=vx?data_ov006_021cb1cc[u]:255;q=vy?data_ov006_021cb1cc[v]:255;if(p!=q)return p-q;}
 else if(u==8){u=func_0202b86c(x);v=func_0202b86c(y);p=vx?data_ov006_021cb1e8[u]:255;q=vy?data_ov006_021cb1e8[v]:255;if(p!=q)return p-q;}}
 if(data_ov006_0224f2c0[0]&256){u=vx?data_ov006_0225bdc0[func_0202b060(x)]:255;v=vy?data_ov006_0225bdc0[func_0202b060(y)]:255;if(u!=v)return u-v;}
 if(data_ov006_0224f2c0[0]&512){u=vx?(func_0202bb24(x)!=0):-1;v=vy?(func_0202bb24(y)!=0):-1;if(u!=v)return v-u;}
 if(data_ov006_0224f2c0[0]&0x4000){u=func_0202de48(x);v=func_0202de48(y);if(u!=v)return u-v;}
 if(data_ov006_0224f2c0[0]&0x8000){u=func_0202b2e8(x);v=func_0202b2e8(y);if(u!=v)return u-v;}
 return x-y;
}

