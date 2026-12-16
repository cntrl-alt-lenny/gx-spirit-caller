typedef struct { int a,b; } Pair;
typedef struct { char pad[0x1a0]; int val; char pad2[0x274]; int mode; } Owner;
typedef struct { int type, x4, x8; Pair key; int x14,x18,value; } Src;
extern int func_020453e8(int a);
extern int func_0205ffc0(void *p, char *msg);
extern void func_020a6d54(const char *expr, const char *file, const char *func, int line);
extern int func_020a73d4(int x,int unused1,int unused2);
extern int func_02058528(Owner **pp, Pair key, int a3, Src *src, int a5);
extern char data_02100ad4[],data_02100ad8[],data_02100b08[],data_02100b18[],data_02100b2c[],data_02100b40[];
int func_0205bf18(Owner **pp, Src *src) {
 Owner *o=*pp; Pair key; int *p; int result;
 if (!pp) func_020a6d54(data_02100b18,data_02100ad8,0,0x22);
 if (!*pp) func_020a6d54(data_02100b2c,data_02100ad8,0,0x23);
 if (!src) func_020a6d54(data_02100b40,data_02100ad8,0,0x24);
 key=src->key;
 if (key.a) {
 switch(src->type) {
 case 0:
 p=(int *)func_020453e8(0x20);
 if (!p) { func_0205ffc0(pp,data_02100b08); return 1; }
 func_020a73d4((int)p,0,0x20); p[0]=src->value;
 if (o->mode==0x201) { p[1]=o->val; o->val=0; }
 result=func_02058528(pp,key,(int)p,src,0); if(result) return result; break;
 case 1:
 p=(int *)func_020453e8(8);
 if (!p) { func_0205ffc0(pp,data_02100b08); return 1; }
 ((char *)p)[0]=0; ((char *)p)[1]=0; ((char *)p)[2]=0; ((char *)p)[3]=0; ((char *)p)[4]=0; ((char *)p)[5]=0; ((char *)p)[6]=0; ((char *)p)[7]=0;
 p[0]=src->value;
 result=func_02058528(pp,key,(int)p,src,0); if(result) return result; break;
 case 2:
 p=(int *)func_020453e8(0x204);
 if (!p) { func_0205ffc0(pp,data_02100b08); return 1; }
 func_020a73d4((int)p,0,0x204); p[0]=src->value;
 result=func_02058528(pp,key,(int)p,src,0); if(result) return result; break;
 case 3:
 p=(int *)func_020453e8(0x10);
 if (!p) { func_0205ffc0(pp,data_02100b08); return 1; }
 __builtin__clear(p,0x10);
 p[0]=src->value; p[3]=0;
 result=func_02058528(pp,key,(int)p,src,0); if(result) return result; break;
 case 4:
 p=(int *)func_020453e8(4);
 if (!p) { func_0205ffc0(pp,data_02100b08); return 1; }
 ((char *)p)[0]=0; ((char *)p)[1]=0; ((char *)p)[2]=0; ((char *)p)[3]=0;
 p[0]=src->value;
 result=func_02058528(pp,key,(int)p,src,0); if(result) return result; break;
 default: func_020a6d54(data_02100ad4,data_02100ad8,0,0x6b); break;
 }
 }
 return 0;
}
