typedef struct {
    int key;
    int val;
    int pad;
} Ent;

typedef struct {
    char pad0[0x14];
    int n;
    Ent ents[1];
} LookupObj;

typedef struct {
    unsigned short b0 : 1;
    unsigned short b1 : 1;
    unsigned short b2 : 1;
    unsigned short b3 : 1;
    unsigned short b4 : 1;
    unsigned short rest : 3;
    unsigned short b8 : 1;
    unsigned short hi : 7;
} Flags;

typedef struct {
    char pad[0xac];
    int x, y, z;
    char padb8[12];
    int sx, sy, sz;
    int d0;
    char padd4[8];
    int dx, dy, dz;
    char pade8[0x7e];
    short index;
    short pad168;
    Flags flags;
} Obj02025880;

extern char *Script_GetCurrent(void);
extern void *Script_FindObject(LookupObj *script, int type, int index);
extern int func_0202582c(Obj02025880 *object);
extern int Script_DrawModelVertices(Obj02025880 *o);
extern int Script_ApplyModelTransform(Obj02025880 *o);

int Script_DrawModel(Obj02025880 *o) {
    int draw;
    int index;

    if (o->flags.b0) {
        *(volatile int *)0x04000440 = 2;
        if (!o->flags.b4) {
            o->x <<= 4;
            o->y <<= 4;
            o->z <<= 4;
            o->dx <<= 4;
            o->dy <<= 4;
            o->dz <<= 4;
            o->sx <<= 4;
            o->sy <<= 4;
            o->sz <<= 4;
        }
        if (o->flags.b2) {
            if (o->flags.b1 && o->d0 != 0) {
                draw = 1;
                if (o->flags.b8) {
                    index = o->index;
                    if (index < 0) {
                        draw = func_0202582c(o) == 0;
                    } else {
                        draw = func_0202582c(Script_FindObject(
                            (LookupObj *)Script_GetCurrent(), 3, index)) == 0;
                    }
                }
                if (draw) {
                    Script_DrawModelVertices(o);
                }
            }
        } else {
            Script_ApplyModelTransform(o);
        }
        if (!o->flags.b4) {
            o->x >>= 4;
            o->y >>= 4;
            o->z >>= 4;
            o->dx >>= 4;
            o->dy >>= 4;
            o->dz >>= 4;
            o->sx >>= 4;
            o->sy >>= 4;
            o->sz >>= 4;
        }
    }
    return 1;
}
