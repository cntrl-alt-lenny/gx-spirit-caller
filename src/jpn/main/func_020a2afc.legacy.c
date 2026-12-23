typedef struct { char pad[0x24]; int lo,hi,cur; } obj_t;
extern int func_02097db0(obj_t *,int,int);
extern int func_02097e1c(void *file, void *dst, int length);
unsigned int func_020a2afc(obj_t *file) {
 unsigned int header[24]; unsigned int *p=0; unsigned int result=0; int old;
 if(file) { old=file->cur-file->lo; if((unsigned int)func_02097e1c(file,header,0x60)>=0x60) p=header; func_02097db0(file,old,0); }
 else p=(unsigned int *)0x027ffe00;
 if(p) { result=p[0x2c/4]+0x268+p[0x3c/4]; if(result<0x10000) result=0x10000; }
 return result;
}
