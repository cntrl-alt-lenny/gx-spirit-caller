typedef struct { unsigned int unk_00; unsigned int mode:3; unsigned int rest:29; } GlobalState;
extern GlobalState data_02104f4c;
typedef struct { char pad0[8]; unsigned int type; char pad1[0x1c]; unsigned short cursor; char pad2[0x1e]; char text[0x20]; unsigned char attrs[0x20]; } State;
extern unsigned char data_ov005_021b1c8c[2];
extern int func_020aaddc(const char *s);
extern void func_ov005_021aef74(State *p);
static inline int limit(State *p) {
    int small=0;
    if(p->type <= 4 && ((1U << p->type) & 0x19)) small=1;
    return small ? 10 : 12;
}
#define pair(p) ((((const unsigned char *)(p))[0] << 8) + ((const unsigned char *)(p))[1])
int func_ov005_021af2dc(State *p) {
    int found=0;
    int first,last,i;
    if(p->text[0]==0) return 0;
    if(data_02104f4c.mode==0) {

        for(i=0; i<limit(p); i++) {
            if(p->text[i*2]!=0 && pair(data_ov005_021b1c8c)!=pair(&p->text[i*2])) {
                found=1; break;
            }
        }
        first=i;
        for(i=limit(p)-1; i>=0; i--) {
            if(p->text[i*2]!=0 && pair((const char *)data_ov005_021b1c8c)!=pair(&p->text[i*2])) {
                found=1; break;
            }
        }
        last=i;
        if(first<=last) {
            for(i=0;i<limit(p);i++) {
                if(i<last+1-first) { p->text[i*2]=p->text[(i+first)*2]; p->text[i*2+1]=p->text[(i+first)*2+1]; }
                else { p->text[i*2]=0; p->text[i*2+1]=0; }
            }
        }
        { int len=(unsigned int)func_020aaddc(p->text)/2; if(p->cursor>len) p->cursor=len; }
        if(p->cursor>=limit(p)) p->cursor=limit(p)-1;
    } else {
        for(first=0;first<limit(p)*2;first++) {
            if(p->text[first]!=0 && p->text[first]!=0x20) { found=1; break; }
        }
        for(last=limit(p)*2-1;last>=0;last--) {
            if(p->text[last]!=0 && p->text[last]!=0x20) { found=1; break; }
        }
        if(first<=last) {
            for(i=0;i<limit(p)*2;i++) {
                if(i<last+1-first) { p->text[i]=p->text[i+first]; p->attrs[i]=p->attrs[i+first]; }
                else { p->text[i]=0; p->attrs[i]=0; }
            }
        }
        { int len=func_020aaddc(p->text); if(p->cursor>len) p->cursor=len; }
        if(p->cursor>=limit(p)*2) p->cursor=limit(p)*2-1;
    }
    func_ov005_021aef74(p);
    return found;
}
