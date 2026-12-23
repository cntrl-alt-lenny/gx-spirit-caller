typedef unsigned short u16;
typedef struct { u16 id,pad; int value; u16 kind,pad2; } Entry;
typedef struct { int a,b,count,start,sel; Entry entries[88]; int mode,drag,last; } List;
typedef struct { char pad[0x48]; int selected; } Selection;
typedef struct { char pad[0xb8]; int changed,unused,id,pos; } Preview;
extern Selection data_02103fcc;
extern Preview data_ov019_021b6748;
extern char *GetSystemWork(void);
extern unsigned int func_020190f0(void);
extern int func_020371b8(int,int,int,int);
int func_ov019_021b3bf0(List *p,int action) {
    switch(action) {
    case 0:
        data_02103fcc.selected=0;
        func_020371b8(0x42,-1,0,1);
        return 1;
    case 1:
        if(p->entries[p->start+p->sel].value && p->entries[p->start+p->sel].kind) {
            if(func_020190f0()==0xff && (((unsigned int)*(int *)(GetSystemWork()+0x900)<<7)>>31)==0) {
                func_020371b8(0x43,-1,0,1);
            } else {
                data_02103fcc.selected=p->entries[p->start+p->sel].id;
                func_020371b8(0x3a,-1,0,1);
                return 1;
            }
        } else {
            func_020371b8(0x43,-1,0,1);
        }
        break;
    case 2: { int id=p->entries[p->start+p->sel].id;
        if(id != data_ov019_021b6748.id) {
            data_ov019_021b6748.id=id;
            data_ov019_021b6748.changed=1;
            data_ov019_021b6748.pos=-128;
        }
        break;
    }
    }
    return 0;
}


