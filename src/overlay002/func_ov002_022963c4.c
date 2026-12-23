typedef struct Entity {
    unsigned short id;
    unsigned short turn : 1;
} Entity;

extern int func_ov002_02259f74(int side);
extern int func_ov002_02280980(int side);
extern int func_ov002_021bbf50(int side);

int func_ov002_022963c4(Entity *e) {
    if (func_ov002_02259f74(e->turn) == 0)
        return 0;
    if (func_ov002_02280980(e->turn) <= 0)
        return 0;
    return func_ov002_021bbf50(1 - e->turn) >= 3;
}
