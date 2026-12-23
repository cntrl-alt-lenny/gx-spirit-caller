typedef struct { int pad[3]; int count; } State;
extern int func_ov003_021cbdb8(State *s);
extern int func_ov003_021cbec0(State *s);
extern int func_ov003_021cbf88(State *s);
extern int func_ov003_021ced78(void);

int func_ov003_021cbd3c(State *s) {
    switch (s->pad[0]) {
    case 0:
        if (func_ov003_021cbdb8(s))
            s->pad[0] = 1;
        break;
    case 1:
        if (func_ov003_021ced78() == 0)
            s->pad[0] = 2;
        if (func_ov003_021cbf88(s))
            s->pad[0] = 2;
        break;
    case 2:
        if (func_ov003_021cbec0(s))
            return 1;
        break;
    }
    return 0;
}
