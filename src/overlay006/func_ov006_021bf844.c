typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { char pad[0x18]; u32 f18; char pad1[4]; u32 f20; } state_02001d98_t;
typedef struct { int a,b,first,count,e,f,g; signed char marks[4]; unsigned int compact:1; unsigned int rest:31; } Row;
typedef struct { int a; int text[15]; int mode; char pad44[12]; int tab; char pad54[12]; int card; char pad64[32]; int refresh; char pad88[24]; Row rows[5]; } Screen;
extern void *func_0208dd9c(void);
extern int func_0208df94(void);
/* The assembly Fill32 entry consumes value, destination and byte count. */
extern void Fill32(int value, void *dest, int size);
extern void func_02094504(int,void*,int);
extern void func_02094688(const void*,void*,int);
extern void func_02001d68(int);
extern void func_02001d98(state_02001d98_t*,int);
extern void func_02005088(void*,int,int,int,int,int);
extern int func_02005554(int,int,int);
extern int func_0202b100(int);
extern unsigned int func_0202b878(int);
extern unsigned int func_0202b890(int);
extern unsigned int func_0202b8a8(int);
extern unsigned int func_0202b8c0(int);
extern int func_0202b8f0(int);
extern int func_0202b920(int);
extern int func_0202b950(int);
extern int func_0202b980(int);
extern unsigned short func_0202b9b0(int);
extern int func_0202bb20(int);
extern int func_0202bb78(int);
extern int func_0202e234(int);
/* Signed division returns the quotient in r0 and the remainder in r1. */
extern long long func_020b3870(int numerator, int denominator);
extern int func_020aaddc(const char*);
extern unsigned short func_ov006_021b6d1c(char*,int,int,int);
extern int func_ov006_021b6f50(char*,int,int);
extern int func_ov006_021cb0d8(int*,int*,int);
extern int func_ov006_021cb158(int*,int,int,int,int);
extern int func_ov006_021c12fc(void*,int,int);
extern int func_ov006_021c13c4(void*,int,int);
extern int func_ov006_021c148c(void*,int,int);
extern int data_ov006_0225e138[];
extern char data_ov006_0224f448[];
extern struct { int a; unsigned int language:3; unsigned int rest:29; } data_02104f4c;
#define TILE(row,off,val) (((u16 *)(func_0208df94() + ((row)<<8)))[off] = (val))
#define TILEINDEX(row,index,off,val) ((((u16 (*)[128])func_0208df94())[row] + (index))[off] = (val))
#define ICON(k,x,y) func_ov006_021cb158(data_ov006_0225e138,3,(k),(x),(y))
#define COUNT(kind) func_ov006_021b6f50(base,(kind),card)
#define TEXT(s,x,y) func_02005088(p->text,(int)(s),(int)(vram+0x40),(x),(y),12)
#define SETFONT(n) func_02001d98((state_02001d98_t*)p->text,(n))
int func_ov006_021bf844(Screen *p) {
    char *base;
    int *dst;
    char buf[36];
    char selectedBuf[36];
    char *vram;
    Row *entry;
    int col,n,i,j,k,card;
    vram=func_0208dd9c();
    entry=&p->rows[p->tab];
    if(p->tab==4 && p->refresh==0) {
        func_02094504(0,vram+0x2440,0x3000);
    } else {
        for(i=0;i<32;i++) Fill32(0,vram+0x1444+i*32,28);
        func_02094504(0,vram+0x1840,0x3c00);
    }
    { int band;
    for(band=0;band<4;band++) {
        if(entry->compact && !(p->tab==4 && band==0)) {
            int t0=((band*4+5)<<5)+2,t1=((band*4+6)<<5)+2,t2=((band*4+7)<<5)+2,t3=((band*4+8)<<5)+2;
            int cell;
            for(cell=0;cell<=28;cell++) {
                TILEINDEX(band,cell,0xa0,t0|0x4000);
                TILEINDEX(band,cell,0xc0,t1|0x4000);
                TILEINDEX(band,cell,0xe0,t2|0x1000);
                TILEINDEX(band,cell,0x100,t3|0x1000);
                t0++;t1++;t2++;t3++;
            }
        } else if(!(p->tab==4 && band==0 && p->refresh==0)) {
            int t0=((band*4+5)<<5)+2,t1=((band*4+6)<<5)+2;
            int cell;
            for(cell=0;cell<=28;cell++) {
                int pal;
                pal=cell<3?4:1;
                TILEINDEX(band,cell,0xa0,t0|(pal<<12));
                pal=cell<3?4:1;
                TILEINDEX(band,cell,0xc0,t1|(pal<<12));
                TILEINDEX(band,cell,0xe0,0);
                TILEINDEX(band,cell,0x100,0);
                t0++;t1++;
            }
        }
    }
    }
    func_ov006_021cb0d8(data_ov006_0225e138,p->text,(int)(vram+0x40));
    col=entry->compact?10:1;
    n=p->tab==4?3:4;
    base=data_ov006_0224f448;
    dst=data_ov006_0225e138;
    if(entry->compact) {
        int y;
        int kind,special,x,total;
        for(i=0;i<n;i++) {
            int xpos,column=0;
            if(column<col) {
                xpos=14;
                do {
                k=(entry->first+i)*col+column;
                if(k>=entry->count) break;
                card=func_ov006_021b6d1c(base,p->tab,k,entry->compact);
                kind=func_0202b9b0(card);
                special=func_0202bb78(card);
                total=COUNT(p->tab);
                if(p->tab==4) { y=89+i*32; x=xpos; }
                else { y=57+i*32; x=xpos; }
                if(kind<3 && p->mode!=6) ICON(kind,x-10,y-13);
                if(special && p->mode!=5) ICON(3,x+2,y-13);
                if(p->tab==0 && p->mode!=5 && p->mode!=6) func_ov006_021cb158(dst,2,total,x+5,y+6);
                xpos+=23;
                column++;
                } while(column<col);
            }
        }
    } else {
        func_02001d68(data_02104f4c.language);
        for(i=0;i<n;i++) {
            int maxWidth,maxChars,x,y,tx,ty,row;
            int kind,special,level,attack,defense,sattack,sdefense,type,attribute,other;
            char *name;
            k=entry->first+i;
            if(k>=entry->count) break;
            card=func_ov006_021b6d1c(data_ov006_0224f448,p->tab,k,entry->compact);
            kind=func_0202b9b0(card);
            special=func_0202bb78(card);
            level=func_0202b8a8(card);
            attack=func_0202b8f0(card);
            defense=func_0202b920(card);
            sattack=(short)func_0202b950(card);
            sdefense=(short)func_0202b980(card);
            type=func_0202b890(card);
            attribute=func_0202b878(card);
            other=func_0202b8c0(card);
            if(p->tab==4) { x=14;y=89+i*32;tx=28;ty=76+i*32;row=i+1; }
            else { x=14;y=57+i*32;tx=28;ty=44+i*32;row=i; }
            if(p->mode==0 && p->tab!=4) {
                if(entry->marks[i]>0) {maxChars=26;maxWidth=156;}
                else {maxChars=30;maxWidth=180;}
            } else {maxChars=32;maxWidth=192;}
            name=(char*)func_0202b100(card);
            if(data_02104f4c.language==0) {
                if(func_020aaddc(name)>maxChars) {
                    int length=maxChars-2;
                    func_02094688(name,buf,length);
                    name=buf;
                    name[length]='.';
                    name[length+1]='.';
                    name[length+2]=0;
                }
                TEXT(name,tx,ty);
            } else {
                int len,width;
                len=func_020aaddc(name);
                width=func_02005554((int)name,12,5);
                if(width>maxWidth || (len>0 && width<=0)) {
                    char *end;
                    if(len>=34) len=34;
                    end=buf+len;
                    do {
                        len--;
                        func_02094688(name,buf,len);
                        *--end=0;
                    } while(func_02005554((int)buf,12,5)>maxWidth-12);
                    name=buf;name[len]='.';name[len+1]='.';name[len+2]=0;
                }
                SETFONT(5);TEXT(name,tx,ty);SETFONT(-1);
            }
            if(kind<3 && p->mode!=6) ICON(kind,x-10,y-13);
            if(special && p->mode!=5) ICON(3,x+2,y-13);
            if(func_0202bb20(card)!=0 || p->mode!=6) {
                switch(p->mode) {
                case 2: TILE(row,0x105,0x2325);TILE(row,0x107,0x2328);break;
                case 1: case 4: TILE(row,0x105,0x2326);TILE(row,0x107,0x2327);break;
                case 5: case 6: break;
                case 0: case 3: default: TILE(row,0x103,0x2325);TILE(row,0x105,0x2326);TILE(row,0x107,0x2327);break;
                }
                if(func_0202e234(card)) {TILE(row,0x10f,0x2324);TILE(row,0x112,0x2322);TILE(row,0x118,0x2323);}
                switch(p->mode) {
                case 2:
                    k=COUNT(0);
                    TILE(row,0x106,(k+0x329)|0x3000);
                    k=COUNT(1);
                    TILE(row,0x108,(k+0x329)|0x3000);
                    break;
                case 1: case 4:
                    k=COUNT(1);k+=COUNT(3);TILE(row,0x106,(k+0x329)|0x3000);
                    k=COUNT(2);TILE(row,0x108,(k+0x329)|0x3000);break;
                case 5: case 6:break;
                case 0: case 3: default:
                    k=COUNT(0);TILE(row,0x104,(k+0x329)|0x3000);
                    k=COUNT(1);k+=COUNT(3);TILE(row,0x106,(k+0x329)|0x3000);
                    k=COUNT(2);TILE(row,0x108,(k+0x329)|0x3000);break;
                }
                if(func_0202e234(card)) {
                    TILE(row,0x110,(level+0x329)|0x3000);
                    if(sattack<0) TILE(row,0x116,0x3336);
                    else {
                        int j,divisor=1000,digit;
                        for(j=0;j<4;j++) {
                            if(attack>=divisor || (attack==0 && divisor==1)) digit=(int)func_020b3870((int)(func_020b3870(attack,divisor*10)>>32),divisor)+0x329;
                            else digit=0;
                            TILEINDEX(row,j,0x113,digit|0x3000);divisor/=10;
                        }
                    }
                    if(sdefense<0) TILE(row,0x11c,0x3336);
                    else {
                        int j,divisor=1000,digit;
                        for(j=0;j<4;j++) {
                            if(defense>=divisor || (defense==0 && divisor==1)) digit=(int)func_020b3870((int)(func_020b3870(defense,divisor*10)>>32),divisor)+0x329;
                            else digit=0;
                            TILEINDEX(row,j,0x119,digit|0x3000);divisor/=10;
                        }
                    }
                }
                func_ov006_021c12fc(p,type,i);
                k=829+i*4;
                TILE(row,0xea,(k)|((i+5)<<12));TILE(row,0xeb,(k+1)|((i+5)<<12));
                TILE(row,0x10a,(k+2)|((i+5)<<12));TILE(row,0x10b,(k+3)|((i+5)<<12));
                if(func_0202e234(card)) func_ov006_021c13c4(p,attribute,i);
                else func_ov006_021c148c(p,other,i);
                k=845+i*4;
                TILE(row,0xec,(k)|((i+9)<<12));TILE(row,0xed,(k+1)|((i+9)<<12));
                TILE(row,0x10c,(k+2)|((i+9)<<12));TILE(row,0x10d,(k+3)|((i+9)<<12));
            }
        }
    }
    if(p->tab==4 && p->refresh!=0) {
        char *name;
        int kind,special,level,attack,defense,sattack,sdefense,type,attribute,other;
        int atkDiv,atkCol,digit,defCol,defDiv;
        int x=14,y=57;
        int *icons=data_ov006_0225e138;
        func_02001d68(data_02104f4c.language);
        card=p->card;
        kind=func_0202b9b0(card);special=func_0202bb78(card);level=func_0202b8a8(card);
        attack=func_0202b8f0(card);defense=func_0202b920(card);
        sattack=(short)func_0202b950(card);sdefense=(short)func_0202b980(card);
        type=func_0202b890(card);attribute=func_0202b878(card);other=func_0202b8c0(card);
        name=(char*)func_0202b100(card);
        if(data_02104f4c.language==0) {
            if(func_020aaddc(name)>32) {
                func_02094688(name,selectedBuf,30);
                selectedBuf[30]='.';selectedBuf[31]='.';selectedBuf[32]=0;name=selectedBuf;
            }
            TEXT(name,28,44);
        } else {
            int len,width;
            len=func_020aaddc(name);width=func_02005554((int)name,12,5);
            if(width>192 || (len>0 && width<=0)) {
                len=len>=34?34:len;
                do {
                    len--;func_02094688(name,selectedBuf,len);selectedBuf[len]=0;
                } while(func_02005554((int)selectedBuf,12,5)>180);
                selectedBuf[len]='.';(selectedBuf+1)[len]='.';(selectedBuf+2)[len]=0;name=selectedBuf;
            }
            SETFONT(5);TEXT(name,28,44);SETFONT(-1);
        }
        if(kind<3) func_ov006_021cb158(icons,3,kind,x-10,y-13);
        if(special) func_ov006_021cb158(icons,3,3,x+2,y-13);
        TILE(0,0x103,0x2325);
        TILE(0,0x105,0x2326);
        TILE(0,0x107,0x2327);
        if(func_0202e234(card)) {
            TILE(0,0x10f,0x2324);
            TILE(0,0x112,0x2322);
            TILE(0,0x118,0x2323);
        }
        k=COUNT(0);TILE(0,0x104,(k+0x329)|0x3000);
        k=COUNT(1);k+=COUNT(3);TILE(0,0x106,(k+0x329)|0x3000);
        k=COUNT(2);TILE(0,0x108,(k+0x329)|0x3000);
        if(func_0202e234(card)) {
            TILE(0,0x110,(level+0x329)|0x3000);
            if(sattack<0) TILE(0,0x116,0x3336);
            else {
                atkDiv=1000;
                for(atkCol=0;atkCol<4;atkCol++) {
                    if(attack>=atkDiv || (attack==0 && atkDiv==1))digit=(int)func_020b3870((int)(func_020b3870(attack,atkDiv*10)>>32),atkDiv)+0x329;
                    else digit=0;
                    TILEINDEX(0,atkCol,0x113,digit|0x3000);atkDiv/=10;
                }
            }
            if(sdefense<0) TILE(0,0x11c,0x3336);
            else {
                defDiv=1000;
                for(defCol=0;defCol<4;defCol++) {
                    if(defense>=defDiv || (defense==0 && defDiv==1))digit=(int)func_020b3870((int)(func_020b3870(defense,defDiv*10)>>32),defDiv)+0x329;
                    else digit=0;
                    TILEINDEX(0,defCol,0x119,digit|0x3000);defDiv/=10;
                }
            }
        }
        func_ov006_021c12fc(p,type,3);
        TILE(0,0xea,0x8349);TILE(0,0xeb,0x834a);TILE(0,0x10a,0x834b);TILE(0,0x10b,0x834c);
        if(func_0202e234(card))func_ov006_021c13c4(p,attribute,3);else func_ov006_021c148c(p,other,3);
        TILE(0,0xec,0xc359);TILE(0,0xed,0xc35a);TILE(0,0x10c,0xc35b);TILE(0,0x10d,0xc35c);
        p->refresh=0;
    }
    return 1;
}
