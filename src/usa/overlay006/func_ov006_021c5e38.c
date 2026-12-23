typedef struct { int key, val, pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
typedef struct { char pad[0x3c]; int f_3c, f_40; } state_3c_40_t;
typedef struct { int a, b, c; unsigned flag:1; unsigned rest:31; } Row;
typedef struct { short x,y; int pad; short a,b; int c,d,e,f; } Display;
typedef struct { Obj *obj; char pad[0x48]; int index; char pad2[0x18]; int selected; Row rows[1]; } Self;
extern int func_0202160c(Obj *o, int key, int idx);
extern void func_0202165c(void *p, int index, int value);
extern int func_ov006_021c6e18(state_3c_40_t *p);
extern state_3c_40_t data_ov006_0225dd94;
extern Display data_ov006_021cdf88[];
extern struct { char pad[0x18]; int mode; } gOv005_ScrollBar;
int func_ov006_021c5e38(Self *self) {
    Row *row = &self->rows[self->index];
    void *h; int i; int color; int x, y; Display *d = data_ov006_021cdf88; int p0;
    i = 0;
    do {
        h = (void *)func_0202160c(self->obj, 5, i);
        p0 = 0;


        if (i != 3 && (row->flag || i < 3 || i > 6 || i == 3)) {
            if (func_ov006_021c6e18(&data_ov006_0225dd94) || i != 2) p0 = 0x1c1;
        }
        if (i == self->selected) color = d->f;
        else if (row->flag) {
            int mode = gOv005_ScrollBar.mode;
            if ((mode == 1 && i == 6) || (mode == 2 && i == 4) || (mode == 3 && i == 5)) color = d->f;
            else color = d->d;
        } else color = d->d;
        x = d->x; y = d->y;
        if (row->flag && i == 6) y += row->b * 70 / (row->c - 6);
        func_0202165c(h,2,i);
        func_0202165c(h,3,x);
        func_0202165c(h,4,y);
        func_0202165c(h,0x11,d->a);
        func_0202165c(h,0x12,d->b);
        func_0202165c(h,0xc,d->c);
        func_0202165c(h,0xd,color);
        func_0202165c(h,0,p0);
        d++; i++;
    } while (i < 7);
    return 1;
}







