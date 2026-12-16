typedef struct { int key, val, pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
typedef struct { short x,y,a,b; int type, tile, pad; } Entry;
extern int func_02021660(Obj *o, int key, int idx);
extern void func_020216b0(void *p, int unused1, int unused2);
typedef struct { Obj *obj; char pad04[0x3c]; int mode; char pad44[0x30]; int active; } State;
/* The countdown reader called inside this wrapper takes self in r0. */
extern int func_ov006_021be8c4(State *self);
typedef struct { char pad[0x816a]; unsigned short current[5], previous[5]; } Game;
extern Game data_ov006_0224f448;
extern Entry data_ov006_021cc4fc[];
extern struct { int pad; unsigned low:3; unsigned rest:29; } data_02104f4c;
int func_ov006_021bcb94(State *self, int showTime, int showDiff) {
    Game *g = &data_ov006_0224f448;
    void *h;
    int flags, i, x;
    Entry *e;
    int tile, magnitude, type, y;
    int time, digits[4], delta;
    if (self->mode != 1) return 0;
    time = func_ov006_021be8c4(self);
    digits[0] = (time / 60) % 10;
    digits[1] = 10;
    digits[2] = (time % 60) / 10;
    digits[3] = (time % 60) % 10;
    delta = g->current[1] - g->previous[1];
    magnitude = delta >= 0 ? delta : -delta;
    for (i=0,e=data_ov006_021cc4fc; i<7; e++,i++) {
        if (i>=0 && i<=3) { if (showTime) {} else continue; }
        else if (i>=4 && i<=6) { if (showDiff==0) continue; }
        flags=0x1c1;
        if (i>=4 && i<=6) {
            if (i==4) flags |= 2;
            if (delta==0) flags=0;
            else if (magnitude<10 && i==5) flags=0;
        }
        type=e->type; tile=e->tile; x=e->x; y=e->y;
        if (i>=0 && i<=3) {
            tile += digits[i];
            if (self->active) {
                if (data_02104f4c.low) x+=16;
            } else x+=256;
        } else if (i==4) type=delta>0 ? 2:1;
        else if (i==5) { tile += (magnitude % 100) / 10; x+= magnitude>=10 ? 4:0; }
        else if (i==6) { tile += (magnitude % 10) % 10; x+=magnitude>=20 ? 4 : magnitude>=10 ? 3:0; }
        h=(void *)func_02021660(self->obj,5,i+100);
        func_020216b0(h,2,i);
        func_020216b0(h,3,x);
        func_020216b0(h,4,y);
        func_020216b0(h,17,e->a);
        func_020216b0(h,18,e->b);
        func_020216b0(h,12,type);
        func_020216b0(h,13,tile);
        func_020216b0(h,0,flags);
    }
    return 1;
}
