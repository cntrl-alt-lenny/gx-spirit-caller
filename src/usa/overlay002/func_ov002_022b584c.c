#include <nitro/mi.h>
#include <runtime/stdio.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u16 a:1, b:5, c:8, d:1, e:1; } Packed;
typedef struct { int x,y,z; } Vec;
typedef struct { signed char active; char p[9]; u16 bits:14, faceUp:1, rotated:1; int id; int extra; } Card;
typedef struct Obj Obj;
typedef struct F0229da60 { Card cards[8]; int fieldA0,count,start; char rest[32]; } Hand;
typedef struct { char pad[42]; short count; } Pile;
typedef struct { Pile piles[4]; } Player;
typedef struct { char pad[0x280]; Player players[2]; Hand hands[2]; char rest[24]; Packed selection; } Board;
typedef struct { int obj,idx; } Slot_ov002_022bdb88;
typedef struct { int f0,f4; char pad[0x2c]; int f34; } ObjA16;
typedef struct { int pad[4]; int tick; } Context;
typedef struct { char name[32]; int id,flags; } Entry;
typedef struct State {
    Obj *main,*sub;
    int c,d,tick;
    Entry entries[46],stats[10],pair[2],effects[6],preview[3],two[2];
    char names[10][32];
    int ids[3],pending[3];
    int c34,c38,c3c,c40,c44,c48,c4c,c50,state,c58,c5c,c60,c64;
    Packed selected,from,to,previous,detail,cursor,current[2],last[2];
    char pad7c[76];
    int cc8,ccc,cd0,cd4,cd8,cdc,ce0,ce4,ce8,cec,cf0,cf4,cf8,cfc;
    int visible[3],d0c,d10,d14,d18,d1c,d20,d24,d28,d2c,d30,d34,d38,d3c,d40,d44,d48,d4c;
    Obj *tasks[2];
} State;
typedef Vec triple_02023d44_t;
typedef struct { char p[0x68]; Vec a,b,c; } src_02023d44_t;
typedef struct {short neighbour[2],order;} Zone;
/* How a card is drawn in the detail view, and in the pop-up over the field. */
typedef struct { short id,kind,sub,x,y,z,tx,ty,tz,scale,pad20; char pad22; unsigned char frame; } Detail;
typedef struct { short id,kind,scale,angle,x,y,z,rx,ry,rz; char pad20[12]; int frame; } Popup;
extern Zone data_ov002_022ccbc8[];
extern char data_ov002_022ccee4[],data_ov002_022ccef8[],data_ov002_022ccf0c[];
extern struct {int mode,player;} data_ov002_022cd65c;
extern int data_ov002_022d0d90;
extern struct { char pad[0xd8]; int music; } data_ov002_022d0e4c;
extern ObjA16 data_ov002_022d10dc;
extern Board data_ov002_022d1330;
extern Slot_ov002_022bdb88 data_ov002_022d281c[];
/* Copy32 uses r0, r1 and r2 for source, destination and byte count. */
extern int Script_Close(void *);
extern int Script_IsOpen(void *p);
extern int Script_FindObject(Obj *o,int key,int idx);
extern void ScriptObject_SetValue(void *p,int index,int value);
extern int func_02021668(void *p,int index);
extern int Script_SetSharedValue(unsigned int idx,unsigned int v);
extern int Script_GetSharedValue(int idx);
extern int func_02023cf0(src_02023d44_t *,triple_02023d44_t *,triple_02023d44_t *,triple_02023d44_t *);
extern int func_020257ec(Obj *o);
extern void *func_0202c95c(void);
extern int Card_IsToon(int unused0);
extern int Sound_FadeOut(unsigned int id,int arg);
extern int func_02037d70(int modeArg,int arg1,int arg2);
extern char *func_ov002_0229d950(struct F0229da60 *,int);
extern int func_ov002_022a1674(ObjA16 *s);
extern void *func_ov002_022a61e8(char *base,int idx,int type,int sub);
extern int func_ov002_022a69c0(struct Obj *self);
extern int func_ov002_022a6aa0(char *self);
extern int func_ov002_022b856c(char *,int,int,int,void *);
extern int func_ov002_022b87b4(Context *,int,int,int,char *,int,int);
extern Detail *func_ov002_022b9310(void *unused,int id,int arg2,int player,int stackArg);
extern int func_ov002_022b93a8(int arg0,int arg1,int arg2,int arg3,int arg4);
extern int func_ov002_022bda78(Slot_ov002_022bdb88 *,int,unsigned int,int *,int *);
extern int func_ov002_022bc1a4(int value);
#define GET(p,k,i) (void *)Script_FindObject((p)->main,k,i)
#define SUBGET(p,k,i) (void *)Script_FindObject((p)->sub,k,i)
#define SET(h,k,v) ScriptObject_SetValue(h,k,v)
extern int func_ov002_022b94bc(State *s);
extern int func_ov002_022b9c94(char *self);
extern int func_ov002_022bacd4(char *self);
extern int func_ov002_022bae34(char *self);
extern int func_ov002_022baf64(char *self);
extern int func_ov002_022bb184(char *self);
extern int func_ov002_022bb3a8(char *self);
extern int func_ov002_022bb5ec(char *self);
extern int func_ov002_022bb73c(char *self);
extern int func_ov002_022bb8c8(char *self);
extern int func_ov002_022bba08(char *self);
extern int func_ov002_022bbba4(char *self);
extern int func_ov002_022bbd78(char *self);
extern int func_ov002_022bbfa8(char *self);
extern int func_ov002_022bc3ec(char *self);
extern int func_ov002_022bc688(char *self);
extern int func_ov002_022bc970(char *self);
extern int func_ov002_022bcbdc(char *self);
extern int func_ov002_022bcdc8(char *self);
extern int func_ov002_022bcf70(char *self);
extern int func_ov002_022bd0ec(char *self);
extern int func_ov002_022bd1b4(char *self);
extern int func_ov002_022bd318(char *self);
extern int func_ov002_022bd494(char *self);
extern int func_ov002_022bd6f4(char *self);
extern int func_ov002_022bd830(char *self);
extern int func_ov002_022bd8b0(char *self);
static inline int sameZone(Packed *a,Packed *b) {
    return a->a==b->a && a->b==b->b;
}
static inline int effectActive(int id) {
    Slot_ov002_022bdb88 *effect=data_ov002_022d281c;
    int n;
    for(n=0;n<16;effect++,n++)
        if(effect->obj && effect->idx==id) return 1;
    return 0;
}
static inline int shownCards(Hand *hand) {
    return hand->count>=8?8:hand->count;
}
static inline int anyEffect(void) {
    int n;
    for(n=0;n<16;n++)
        if(data_ov002_022d281c[n].obj) return 1;
    return 0;
}
void func_ov002_022b584c(State *self) {
    Board *board=&data_ov002_022d1330;
    Vec pos, camera, tmp, other;
    Packed selected, adjacent, packed;
    Card *card;
    int ready;
    src_02023d44_t *scene;
    long slot;           /* the type s32 has in the SDK; int moves the stack slots */
    int statResult;
    Hand *handList;
    int show,hidden;
    int oldstate;
    int category;
    int owner;
    int i;
    Entry *item;
    int prev;
    int side,type,index;
    int id,ownHand,hand,face;
    int handCount;
    int j;
    void *handle;
    int flags;
    oldstate=self->state;
    switch (self->state) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 14: case 20:
        selected=self->selected; break;
    default: selected=board->selection; break;
    }
    index=selected.c;type=selected.b;side=selected.a;
    func_ov002_022b856c((char *)self,side,type,index,&pos);
    card=func_ov002_022a61e8((char *)board,side,type,index);
    id=card?card->id:0;
    ownHand=selected.a==data_ov002_022cd65c.player && selected.b==11?1:0;
    hand=selected.b==11?1:0;
    face=selected.b<=4 && card && card->active && card->faceUp?1:0;
    scene=(src_02023d44_t *)Script_FindObject(self->main,1,0);
    func_02023cf0(scene,&camera,0,0);
    ready=func_020257ec((Obj *)Script_FindObject(self->sub,3,10));
    switch (self->state) {
    case 1: func_ov002_022b94bc(self); break;
    case 2: func_ov002_022b9c94((char *)self); break;
    case 3: func_ov002_022bacd4((char *)self); break;
    case 4: func_ov002_022bae34((char *)self); break;
    case 5: func_ov002_022baf64((char *)self); break;
    case 6: func_ov002_022bb184((char *)self); break;
    case 7: func_ov002_022bb3a8((char *)self); break;
    case 8: func_ov002_022bb5ec((char *)self); break;
    case 9: func_ov002_022bb73c((char *)self); break;
    case 10: func_ov002_022bb8c8((char *)self); break;
    case 11: func_ov002_022bba08((char *)self); break;
    case 12: func_ov002_022bbba4((char *)self); break;
    case 13: func_ov002_022bbd78((char *)self); break;
    case 14: func_ov002_022bbfa8((char *)self); break;
    case 15: func_ov002_022bc3ec((char *)self); break;
    case 16: func_ov002_022bc688((char *)self); break;
    case 17: func_ov002_022bc970((char *)self); break;
    case 18: func_ov002_022bcbdc((char *)self); break;
    case 19: func_ov002_022bcdc8((char *)self); break;
    case 20: func_ov002_022bcf70((char *)self); break;
    case 21: func_ov002_022bd0ec((char *)self); break;
    case 22: func_ov002_022bd1b4((char *)self); break;
    case 23: func_ov002_022bd318((char *)self); break;
    case 24: func_ov002_022bd494((char *)self); break;
    case 25: func_ov002_022bd6f4((char *)self); break;
    case 26: func_ov002_022bd830((char *)self); break;
    case 27: func_ov002_022bd8b0((char *)self); break;
    }
    if (self->d44 && !self->ccc) {
        int i,j;
        void *handle;
        int alpha;
        for(i=0;i<2;i++) {
            Packed *current=&self->current[i];
            Packed *last=&self->last[i];
            int offset=i*40;
            if(self->tasks[i]) {
                if(self->tasks[i]!=(Obj *)-1 && Script_IsOpen((void *)self->tasks[i])) {
                    if ((((self->state==10 || self->state==9 || self->state==7 || oldstate==12) && sameZone(&self->from,current))) || self->state==17) {
                        Script_Close((void *)self->tasks[i]);
                        self->tasks[i]=(Obj *)-1;
                        current->a=(u16)i; current->b=31;
                        last->a=self->from.a; last->b=self->from.b;
                    } else {
                        if(self->state==5 && effectActive(48) && sameZone(&self->selected,current)) alpha=0;
                        else alpha=31;
                        handle=(void *)Script_FindObject(self->tasks[i],3,2);
                        SET(handle,11,alpha);
                    }
                }
            } else {
                if ((((self->state==10 || self->state==9 || self->state==7 || oldstate==12) && sameZone(&self->from,current))) || self->state==17) {
                    self->tasks[i]=(Obj *)-1;
                    last->a=self->from.a; last->b=self->from.b;
                    self->d44=0;
                } else if(!self->tasks[i]) {
                    for(j=0;j<10;j++) {
                        int a=j/5,b=j%5;
                        Card *c;
                        if(i==1 && a==self->current[0].a && self->current[0].b==b) continue;
                        if(a==self->last[0].a && self->last[0].b==b) continue;
                        if(a==self->last[1].a && self->last[1].b==b) continue;
                        c=func_ov002_022a61e8((char *)board,a,b,256);
                        if(!c || !c->active) continue;
                        func_ov002_022b856c((char *)self,a,b,0,&tmp);
                        self->tasks[i]=(Obj *)func_ov002_022bda78(data_ov002_022d281c,50,i,&tmp.x,0);
                        packed.a=(u16)a; packed.b=(u16)b; packed.c=0; packed.d=0; packed.e=0;
                        self->current[i]=packed;
                        /* self->effects[i+3].name; the member form does not match. */
                        sprintf((char *)self->effects+(offset+120),data_ov002_022ccee4,c->id);
                        sprintf(self->effects[2].name,data_ov002_022ccef8);
                        self->d44=1;
                        break;
                    }
                }
            }
        }
    }
    if(!self->d44) {
        int found=0,i,j;
        for(i=0;i<2;i++) {
            for(j=0;j<=4;j++) {
                Card *c=func_ov002_022a61e8((char *)board,i,j,256);
                if(c && c->active) {found=1;break;}
            }
        }
        if(!found) {
            Packed *current=self->current,*last=self->last;
            for(i=0;i<2;i++,current++,last++) {
                self->tasks[i]=0;
                current->a=(u16)i; current->b=31;
                last->a=(u16)i; last->b=31;
            }
        }
    }
    if(self->cc8>0) self->cc8--;
    if(self->ccc>0) self->ccc--;
    if(self->cd0>0) self->cd0--;
    if(self->c50>0) {
        if(--self->c50==0) {
            Sound_FadeOut(func_ov002_022bc1a4(self->c4c),480);
            func_02037d70(data_ov002_022d0e4c.music,127,480);
        }
    }
    if(self->cd4>0) self->cd4--;
    if(selected.a!=self->previous.a || selected.b!=self->previous.b || selected.c!=self->previous.c) self->cd8=3;
    if(self->cd8>0) self->cd8--;
    if(!(Script_GetSharedValue(0)&1)) {
        int z,x2,z2,x,y,flags;
        int state;
        self->previous=selected;
        self->c44=0; self->cf4=0;
        state=self->state;
        if(state==1 && self->d18) { x=pos.x; y=pos.y; z=pos.z; x2=y; z2=z; }
        else if(state==0 && !self->cc8 && !self->ccc && self->d3c) {
            x=0; y=0; z=-32; x2=192; z2=192; self->cf4=1;
        } else if((state==5 || state==14) && self->cf0) {
            x=0; y=0; z=32; x2=192; z2=288; self->cf4=1;
        } else if(state==2 || state==3 || state==5 || state==6 || state==10 || state==11 || (state==13 && !self->d0c) || state==14 || (state==1 && self->d2c) || self->cf8 || (self->d3c && state!=20)) {
            int high=state==5 && self->selected.b==14 ? 1:0;
            x=pos.x; y=pos.y+(high?56:40); z=pos.z-48; x2=pos.y+(high?56:40); z2=pos.z+64;
        } else if(state==13) {x=pos.x;y=pos.y+24;x2=pos.y+32;z=pos.z-48;z2=pos.z+64;}
        else if(state==9) {x=pos.x;y=pos.y+96;z=pos.z-48;x2=y;z2=pos.z+96;}
        else if(face && !(state==1 && !self->d24) && state!=22) {
            if(self->c40>=30) {x=pos.x;y=52;z=pos.z-64;z2=pos.z+40;x2=76;}
            else {x=pos.x;y=32;z=pos.z-48;z2=pos.z+56;x2=56;}
            self->c44=1;
        } else if(ownHand) {x=pos.x;y=16;z=pos.z-64;z2=pos.z+88;x2=88;}
        else if(hand) {x=pos.x;y=16;z=pos.z-64;z2=pos.z+110;x2=62;}
        else {x=pos.x;y=pos.y;z=pos.z-64;z2=pos.z+96;x2=96;}
        SET(scene,0,x);SET(scene,1,y);SET(scene,2,z);SET(scene,3,x);SET(scene,4,x2);SET(scene,5,z2);
        flags=Script_GetSharedValue(0)|1;
        if(self->cf4) flags|=2; else flags&=~2;
        Script_SetSharedValue(0,flags);
    }
    if(self->c44 && (id==4998 || id==4999 || id==5000 || (u32)(id-6563)<=2)) self->c40++;
    else self->c40=0;
    int blend,target;
    target=func_ov002_022a69c0((struct Obj *)&data_ov002_022d1330);
    blend=func_ov002_022a6aa0((char *)board);
    for(int n=0;n<2;n++) {
        int scaled=(blend*24)>>8;
        void *handle;
        int flags,alpha;
        handle=GET(self,3,n+49);
        flags=0;flags|=3;
        if(selected.b==11) {
            flags|=64;
            if(!func_0202c95c() || !func_ov002_022a1674(&data_ov002_022d10dc)) flags|=8;
        } else if(selected.b<=4 || (selected.b>=5 && selected.b<=9)) flags|=128;
        if(selected.b==11) {SET(handle,3,pos.x);SET(handle,4,pos.y);SET(handle,5,pos.z+1);}
        else {SET(handle,3,pos.x);SET(handle,4,pos.y+2);SET(handle,5,pos.z+1);}
        SET(handle,0,flags|512);
        if(anyEffect() || self->state!=0 || self->d3c!=0) alpha=0;
        else if(n!=target || blend<0) alpha=0;
        else alpha=scaled;
        SET(handle,11,alpha);
    }

    for(owner=0;owner<2;owner++) {
        Hand *list=&board->hands[owner];
        void *handle;
        int n,slot;
        handCount=shownCards(list);
        for(n=0;n<handCount;n++) {
            Card *c;
            int start;
            int j,alpha;
            start=list->start;
            c=(Card *)func_ov002_0229d950(list,n+start);
            slot=owner*8+n;
            item=&self->entries[slot];
            handle=GET(self,3,slot);
            flags=0;
            prev=func_02021668(handle,1);
            flags|=1;
            j=c->faceUp?c->id:0;
            if(prev&256) {item->id=j;prev&=~256;}
            else if(j!=item->id) {sprintf(item->name,data_ov002_022ccf0c,j);flags|=256;}
            func_ov002_022b856c((char *)self,owner,11,n+start,&tmp);
            if(self->state==21 && self->ce0==owner) {
                int y=tmp.y+(-64*self->cdc)/256;
                int sign=owner==data_ov002_022cd65c.player?1:-1;
                tmp.y=y;
                tmp.z+=(40*sign*self->cdc)/256;
            }
            SET(handle,3,tmp.x);SET(handle,4,tmp.y);SET(handle,5,tmp.z);
            SET(handle,0,flags|512);SET(handle,1,prev);
            j=self->state;
            if(j==2 || self->ccc>0 || j==15) alpha=0;
            else if(owner==data_ov002_022cd65c.player) {
                alpha=camera.z>>4;
                if(j==1 || (j==5 && !self->cf0) || j==6 || j==9 || j==10 || self->cd0>0 || j==11 || (j==14 && !self->cf0) || (u32)(j-16)<=3) alpha=0;
                else if(alpha>=272) alpha=31;
                else if(alpha<=240) alpha=0;
                else alpha=((alpha-240)*31)/32;
            } else if(owner!=data_ov002_022cd65c.player && hand && !ownHand && (u32)(j-9)<=1) alpha=0;
            else alpha=31;
            SET(handle,11,alpha);
        }
        for(;n<8;n++) {
            Entry *item;
            void *handle;
            slot=owner*8+n;item=&self->entries[slot];
            item->name[0]=0;item->id=-1;item->flags=0;
            handle=GET(self,3,slot);SET(handle,0,0);SET(handle,1,0);
        }
        for(i=0;i<16;i++) {
            Card *c;
            int special,monster;
            void *handle;
            int j,alpha;
            if(i==11) continue;
            switch(i) {case 10: category=10;break;case 12:category=12;break;case 13:category=13;break;case 14:category=14;break;case 15:category=15;break;
            default: if(i>=0 && i<=4) category=i; else if(i>=5 && i<=9) category=i; break;}
            c=func_ov002_022a61e8((char *)board,owner,category,0);
            special=(u32)(category-12)<=3?1:0;
            monster=category>=0 && category<=4 ? 1:0;
            slot=owner*15+16+i;if(i>11) slot--;
            item=&self->entries[slot];
            handle=GET(self,3,slot);flags=0;prev=func_02021668(handle,1);
            if(c->active) {
                flags|=1;if(c->rotated) flags|=16;
                j=c->faceUp?c->id:0;
                if(prev&256) {item->id=j;prev&=~256;}
                else if(j!=item->id) {sprintf(item->name,data_ov002_022ccf0c,j);flags|=256;}
                if(!(item->flags&512) || (u32)(i-12)<=3) {
                    func_ov002_022b856c((char *)self,owner,i,0,&tmp);
                    SET(handle,3,tmp.x);SET(handle,4,tmp.y);SET(handle,5,tmp.z);
                    flags|=512;item->flags|=512;
                }
            } else {item->name[0]=0;item->id=-1;item->flags=0;}
            SET(handle,0,flags);SET(handle,1,prev);
            j=self->state;
            if(j==2 || self->ccc>0) alpha=0;
            else if((j==5 || j==9 || j==10 || self->cd0>0 || (j==11 && !self->d38) || (j==14 && !monster) || (j==1 && self->d30)) && selected.a==owner && selected.b==category && !special) alpha=0;
            else if(self->cd4>0 && ((owner==self->from.a && self->from.b==category) || (owner==self->to.a && category==self->to.b)) && !special) alpha=0;
            else if(j==20 && self->c60==2 && category==13) alpha=0;
            else if(j==22 && self->cec && self->ce8==owner && (self->ce4&(1<<category))) alpha=0;
            else alpha=31;
            SET(handle,11,alpha);
        }
    }
    int zone;
    Card *c;
    int area,k;
    for(k=0;k<3;k++) {
        int j,count,slot;
        void *handle;
        int flags,special,monster,alpha;
        int start;
        c=0;
        adjacent=selected;
        i=adjacent.a;
        handList=&board->hands[i];
        owner=i;
        area=adjacent.b;
        index=adjacent.c;
        zone=(unsigned)area;
        if(area==11) start=index-handList->start;
        else start=data_ov002_022ccbc8[area].order;
        slot=(k+start)%3;
        item=&self->preview[slot];
        handle=GET(self,3,slot+46);flags=0;prev=func_02021668(handle,1);
        if(k==0) {c=card;Copy32(&pos,&other,12);}
        else if(area==11) {
            int next=index+(k==1?1:-1);
            if(next>=handList->start) {
                count=shownCards(handList);
                if(next-handList->start<count) {
                    adjacent.c=(u16)next;
                    index=adjacent.c;area=adjacent.b;i=adjacent.a;
                    c=func_ov002_022a61e8((char *)board,i,area,index);
                    func_ov002_022b856c((char *)self,i,area,index,&other);
                }
            }
        } else {
            zone=data_ov002_022ccbc8[zone].neighbour[k==1?1:0];
            if(zone>=0) {
                adjacent.b=(u16)zone;adjacent.c=0;
                index=adjacent.c;area=adjacent.b;i=adjacent.a;
                c=func_ov002_022a61e8((char *)board,i,area,index);
                func_ov002_022b856c((char *)self,i,area,index,&other);
            }
        }
        if(c && c->active) {
            special=(u32)(zone-12)<=3?1:0;monster=zone>=0 && zone<=4 ? 1:0;
            flags|=5;
            if(area==11) {if(k==0) flags|=8;flags|=64;}
            else if(i!=data_ov002_022cd65c.player) flags|=32;
            if(c->rotated)flags|=16;
            SET(handle,3,other.x);SET(handle,4,other.y);SET(handle,5,other.z);
            flags|=512;
            show=1;
            if(!c->faceUp) {
                int inspect;
                hidden=0;
                inspect=0;
                switch(k) {
                case 0: if(func_0202c95c()) inspect=1; break;
                }
                if(inspect) {
                    if((owner==data_ov002_022cd65c.player && zone!=13) || data_ov002_022d0d90==3) hidden=1;
                }
                if(!hidden)show=0;
            }
            j=show?c->id:0;
            if(prev&256) {
                item->id=self->pending[slot];
                prev&=~256;
                self->ids[slot]=self->pending[slot];
            } else if(j!=self->ids[slot]) {
                sprintf(item->name,data_ov002_022ccee4,j);
                self->pending[slot]=j;flags|=256;
            }
            j=self->state;
            if(j==2 || self->ccc>0 || j==3) self->visible[slot]=0;
            else if(j==5 || j==9 || j==10 || self->cd0>0 || (j==11 && !self->d38) || (j==14 && !monster) || (j==1 && self->d30) || j==16 || j==17 || j==18 || j==19 || (u32)(j-21)<=1) self->visible[slot]=0;
            else if(k==0 && self->cd4>0 && ((owner==self->from.a && self->from.b==zone) || (owner==self->to.a && zone==self->to.b)) && zone!=11 && !special) self->visible[slot]=0;
            else if(j==20 && self->c60==2 && zone==13) self->visible[slot]=0;
            else if(j==22 && self->cec && self->ce8==owner && (self->ce4&(1<<zone))) self->visible[slot]=0;
            else if(func_0202c95c() && func_ov002_022a1674(&data_ov002_022d10dc)) self->visible[slot]=0;
            else self->visible[slot]=1;
        } else self->visible[slot]=0;
        if(self->visible[slot]) alpha=31;
        else {
            item->name[0]=0;item->id=-1;item->flags=0;
            flags=0;self->ids[slot]=-1;self->pending[slot]=-1;prev=0;alpha=0;
        }
        SET(handle,0,flags);SET(handle,1,prev);SET(handle,11,alpha);
    }
    flags=Script_GetSharedValue(23);
    if(selected.a!=self->cursor.a || selected.b!=self->cursor.b || selected.c!=self->cursor.c) flags=selected.b==11?8:0;
    else if(flags>0)flags--;
    Script_SetSharedValue(23,flags);self->cursor=selected;
    for(int owner=0;owner<2;owner++) {
        for(int i=0;i<=4;i++) {
            Card *c=func_ov002_022a61e8((char *)board,owner,i,0);
            Entry *item;
            int flags,j,alpha;
            void *handle;
            slot=owner*5+i;
            item=&self->stats[slot];
            handle=SUBGET(self,3,slot);
            flags=0;func_ov002_022b856c((char *)self,owner,i,0,&tmp);
            if(c->active && c->faceUp) {
                flags|=1;
                if(self->state==2) statResult=-1;
                else if(Script_GetSharedValue(1)&2) statResult=-1;
                else statResult=func_ov002_022b87b4((Context *)self,c->id,!c->rotated,owner==(data_ov002_022cd65c.player^1),item->name,owner,i);
                if(statResult>=0) {
                    if(strcmp((unsigned char *)item,(unsigned char *)self->names+slot*32)) {
                        flags|=256;strcpy((char *)self->names+slot*32,item->name);
                    }
                    flags|=4096;
                    if(statResult&256) flags|=(statResult&255)==0?8192:16384;
                    if(c->id==4998 || c->id==4999 || c->id==5000 || (u32)(c->id-6563)<=2) flags|=32768;
                }
                if(!(item->flags&512)) {
                    SET(handle,3,tmp.x);SET(handle,4,tmp.y);SET(handle,5,tmp.z);
                    flags|=512;item->flags|=512;
                }
            } else {
                item->name[0]=0;item->id=-1;item->flags=0;self->names[slot][0]=0;
            }
            SET(handle,0,flags);
            j=self->state;
            if(j==2 || self->ccc>0 || (u32)(j-17)<=2) alpha=0;
            else if((owner==self->current[0].a && i==self->current[0].b) || (owner==self->current[1].a && i==self->current[1].b))alpha=0;
            else if(Script_GetSharedValue(1)&2)alpha=0;
            else {
                if(((Script_GetSharedValue(1)&1) || self->state==1 || self->state==9 || self->state==10 || self->cd0>0 || self->state==11) && owner==self->detail.a && i==self->detail.b)alpha=0;
                else if(self->cd4>0 && ((owner==self->from.a && self->from.b==i) || (owner==self->to.a && i==self->to.b)))alpha=0;
                else if(((Script_GetSharedValue(1)&1) || self->c44) && self->c48 && owner==self->detail.a && i!=self->detail.b && self->detail.b<=4) {
                    j=tmp.x-(camera.x>>4);if(j<0)j=-j;
                    if(j<=36)alpha=31;else if(j>=72)alpha=0;else alpha=((j-36)*31)/36;
                } else {alpha=tmp.z>(camera.z>>4)-40?0:31;}
            }
            SET(handle,11,alpha);
        }
    }
    {
    Detail *detail;
    int v;
    void *handle;
    int flags,prev;
    handle=SUBGET(self,3,10);
    flags=0;prev=func_02021668(handle,1);
    j=self->state;
    if((j==1 && !self->d24) || j==3 || j==9 || j==10 || self->cd0>0 || (j==11 && !self->d38) || j==17 || j==18 || j==19 ||
       (self->detail.a==self->current[0].a && self->detail.b==self->current[0].b) ||
       (self->detail.a==self->current[1].a && self->detail.b==self->current[1].b) ||
       (self->cd4>0 && ((self->detail.a==self->from.a && self->detail.b==self->from.b) || (self->detail.a==self->to.a && self->detail.b==self->to.b))) || self->cf4) {
        self->c34=-1;self->c38=-1;self->c3c=0;self->detail=selected;SET(handle,0,0);
    } else if(face) {
        j=card->id;
        detail=func_ov002_022b9310(self,j,1,selected.a,selected.b);
        v=detail->id;
        flags|=1;
        j=Card_IsToon(v);
        if(j)flags|=8192;
        if(card->rotated)flags|=16;
        if(prev&2048) {
            self->c3c&=~16;if(flags&16)self->c3c|=16;prev&=~2048;
        } else if((flags^self->c3c)&16)flags|=2048;
        if(prev&256) {prev&=~256;self->c34=self->c38;}
        else if(v!=self->c34) {self->c38=v;flags|=256;}
        else if(ready && self->c34==self->c38 && detail->kind!=Script_GetSharedValue(21)) {self->c38=v;flags|=256;}
        if(!self->cd8) {
            SET(handle,14,detail->kind);SET(handle,15,detail->sub);SET(handle,13,detail->frame);
            j=flags&16;
            SET(handle,3,pos.x+(j?detail->tx:detail->x));SET(handle,4,pos.y+(j?detail->ty:detail->y));SET(handle,5,pos.z+((j?detail->tz:detail->z)-6));
            SET(handle,10,detail->scale);self->detail=selected;flags|=512;
        }
    } else {
        if(!self->cd8) {
            self->c34=-1;self->c38=-1;self->c3c=0;self->detail=selected;self->detail.b=31;
        }
        Script_SetSharedValue(1,Script_GetSharedValue(1)&~1);
    }
    if(self->d28) {self->d28=0;flags|=16384;}
    if(self->d34) {self->d34=0;flags|=32768;}
    if(!self->cd8) {SET(handle,0,flags);SET(handle,1,prev);}
    }
    {
    void *handle;
    int flags;
    handle=SUBGET(self,3,11);flags=0;
    if(self->d1c) {
        Popup *popup=(Popup *)func_ov002_022b93a8((int)self,self->d14,0,-1,-1);
        flags|=1;
        SET(handle,14,popup->kind);SET(handle,13,popup->frame);
        SET(handle,3,pos.x+popup->x);SET(handle,4,pos.y+popup->y);SET(handle,5,pos.z+popup->z);
        SET(handle,6,popup->rx);SET(handle,7,popup->ry);SET(handle,8,popup->rz);SET(handle,10,popup->scale);SET(handle,12,popup->angle);
    }
    SET(handle,0,flags);
    if(self->d1c)self->d1c=0;
    }
    Script_SetSharedValue(2,self->state);Script_SetSharedValue(3,self->c60);

    Player *counts=board->players;
    for(int i=0;i<2;counts++,i++) {
        j=counts->piles[1].count;if(j>40)j=40;Script_SetSharedValue(i==data_ov002_022cd65c.player?10:11,j);
        j=counts->piles[0].count;if(j>40)j=40;Script_SetSharedValue(i==data_ov002_022cd65c.player?12:13,j);
        j=counts->piles[2].count;if(j>40)j=40;Script_SetSharedValue(i==data_ov002_022cd65c.player?14:15,j);
        j=counts->piles[3].count;if(j>40)j=40;Script_SetSharedValue(i==data_ov002_022cd65c.player?16:17,j);
    }
    self->tick++;
}
