typedef struct { int key, val, pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
typedef struct { short x,y,w,h; int kind; } Desc;
typedef struct { short x,y; } Point;
typedef struct { int a,b,c,d,e,pad[3]; unsigned flag:1; unsigned :31; } Slot;
typedef struct { Obj *obj; char pad04[0x3c]; unsigned int mode; char pad44[0xc]; int sel, selected; char pad58[0x20]; int f78; char pad7c[0xc]; int f88,f8c,f90; char pad94[0xc]; Slot slots[5]; } State;
extern char data_ov006_0224f448[];
extern Desc data_ov006_021cc6cc[], data_ov006_021cc7f8[], data_ov006_021cc924[];
extern Point data_ov006_021cc03c[], data_ov006_021cc050[], data_ov006_021cc064[], data_ov006_021cc078[];
extern int data_ov006_021cc13c[];
extern char data_ov006_0225df3c[];
extern unsigned short func_ov006_021b6d1c(char *, int, int, int);
extern int func_ov006_021b6f50(char *, int, unsigned short);
extern int func_ov006_021b7cac(int, int);
extern int func_ov006_021b7ce0(int, int, int);
extern int func_ov006_021bd6bc(char *, int);
extern int func_ov006_021c7f5c(int, int, int);
extern int func_0202de9c(int);
extern int func_02021660(Obj *, int, int);
extern void func_020216b0(void *, int, int);
int func_ov006_021bcedc(State *p, int show, int show2) {
    int counts[5], types[9], indices[9];
    char *base;
    Desc *d;
    Point *point;
    void *obj;
    int image, j, index, n, k, first, last, id, category;
    int x, y, flags, i, disabled, value;
    unsigned short card;
    unsigned mode;
    int pos;
    

    category = 0;
    mode=p->mode;
    if (mode == 6) show2 = 0;
    base=data_ov006_0224f448;
    switch (mode) {
    case 0: case 3: case 5: first=0; last=3; break;
    case 1: first=1; last=2; break;
    case 2: first=0; last=1; break;
    case 6: first=0; last=0; break;
    default: first=1; last=3; break;
    }
    for (k=0;k<5;k++) counts[k]=0;
    for (k=0;k<9;k++) { types[k]=-1; indices[k]=0; }
    if (show2) {
        Slot *slot = &p->slots[p->sel];
        id = func_ov006_021bd6bc((char *)p,p->sel);
        if (id >= 0) {
            card=func_ov006_021b6d1c(base,p->sel,id,slot->flag);
            category=func_0202de9c(card);
            for (k=first;k<=last;k++) counts[k]=func_ov006_021b6f50(base,k,card);
        }
        n=0;
        for (k=0;k<5;k++) {
            index=0;
            for(j=0;j<counts[k];j++) { types[n]=k; indices[n]=index; index++; n++; }
        }
    }

    for (i=0;i<25;i++) {
        mode=p->mode;
        switch(mode) { case 0: case 3: d=&data_ov006_021cc6cc[i]; break; case 2: d=&data_ov006_021cc7f8[i]; break; case 1: case 4: case 5: case 6: default: d=&data_ov006_021cc924[i]; break; }
        image=0;
        if (i>=0 && i<=15) {
            if (!show) continue;
            if (mode != 0 && mode != 2 && mode != 3 && i != 0 && i != 8) continue;
            x=d->x+8; y=d->y+8+(d->kind==p->selected);
            flags=0x8c1;
            if (i>=8 && i<=15) flags |= 0x10;
        } else if (i>=16 && i<=24) {
            pos=i-16;
            if (!show2) continue;
            id=types[pos];
            if (id>=0) {
                switch(mode) { case 0: case 3: case 5: point=data_ov006_021cc03c+id; break; case 1: point=data_ov006_021cc050+id; break; case 2: point=data_ov006_021cc064+id; break; case 4: case 6: default: point=data_ov006_021cc078+id; break; }
                x=indices[pos]*3+(point->x-((counts[id]-1)*3)/2);
                y=point->y; image=data_ov006_021cc13c[category]; flags=0x8c1;
            } else { x=0; y=0; flags=0; }
        }
        disabled=0;
        switch(d->kind) {
        case 0: case 1: case 2: case 4: case 5: case 6: break;
        case 3:
            value=func_ov006_021b7cac((int)base,p->sel);
            if(p->f88==4) value=p->f8c;
            image=func_ov006_021c7f5c((int)data_ov006_0225df3c,1,value); break;
        case 7:
            value=func_ov006_021b7ce0((int)base,p->sel,1);
            if (p->f78 && value < 0) disabled=1; else disabled=0;
            if(p->f88==5) { if(p->f8c<0) value=-1; else if(p->f8c==1) value=p->f90; }
            image=func_ov006_021c7f5c((int)data_ov006_0225df3c,3,value); break;
        case 8:
            value=func_ov006_021b7ce0((int)base,p->sel,2);
            if (p->f78 && value < 0) disabled=1; else disabled=0;
            if(p->f88==5) { if(p->f8c<0) value=-1; else if(p->f8c==2) value=p->f90; }
            image=func_ov006_021c7f5c((int)data_ov006_0225df3c,4,value); break;
        case 9:
            value=func_ov006_021b7ce0((int)base,p->sel,3);
            if (p->f78 && value < 0) disabled=1; else disabled=0;
            if(p->f88==5) { if(p->f8c<0) value=-1; else if(p->f8c==3) value=p->f90; }
            image=func_ov006_021c7f5c((int)data_ov006_0225df3c,5,value); break;
        case 10:
            value=func_ov006_021b7ce0((int)base,p->sel,4);
            if (p->f78 && value < 0) disabled=1; else disabled=0;
            if(p->f88==5) { if(p->f8c<0) value=-1; else if(p->f8c==4) value=p->f90; }
            image=func_ov006_021c7f5c((int)data_ov006_0225df3c,6,value); break;
        case 11:
            value=func_ov006_021b7ce0((int)base,p->sel,5);
            if (p->f78 && value < 0) disabled=1; else disabled=0;
            if(p->f88==5) { if(p->f8c<0) value=-1; else if(p->f8c==5) value=p->f90; }
            image=func_ov006_021c7f5c((int)data_ov006_0225df3c,7,value); break;
        case 12:
            value=func_ov006_021b7ce0((int)base,p->sel,6);
            if (p->f78 && value < 0) disabled=1; else disabled=0;
            if(p->f88==5) { if(p->f8c<0) value=-1; else if(p->f8c==6) value=p->f90; }
            image=func_ov006_021c7f5c((int)data_ov006_0225df3c,8,value); break;
        case 13:
            value=func_ov006_021b7ce0((int)base,p->sel,0);
            if (p->f78 && value < 0) disabled=1; else disabled=0;
            if(p->f88==5) { if(p->f8c<0) value=-1; else if(p->f8c==0) value=p->f90; }
            image=func_ov006_021c7f5c((int)data_ov006_0225df3c,2,value); break;
        }
        if (p->sel==4) { if (i!=0 && i!=8) { if (i<16 || i>24) disabled=1; } }
        if(disabled) flags |= 4;
        obj=(void *)func_02021660(p->obj,5,i+75);
        func_020216b0(obj,2,i);
        func_020216b0(obj,3,x);
        func_020216b0(obj,4,y);
        func_020216b0(obj,17,d->w);
        func_020216b0(obj,18,d->h);
        func_020216b0(obj,12,0);
        func_020216b0(obj,13,image);
        func_020216b0(obj,0,flags);
    }
    return 1;
}
