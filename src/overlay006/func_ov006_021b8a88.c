typedef struct { int w[66]; } Rec108;
typedef struct {
    char header[0x1c];
    Rec108 data;
} Record;
typedef struct {
    char pad[0x248];
    Record records[50], others[32];
    unsigned short first[50], second[32], index[32];
    unsigned int flags[64], flags2[32];
    int count, count2;
} State;
extern int func_02008f24(int mode, int a1, char *a2);
/* The existing void definition cannot express the r0 result consumed here. */
extern int func_02012418(Rec108 *src);
extern int func_ov006_021b6ad8(char *base, int sel, int n, int flag);
int func_ov006_021b8a88(char *base) {
    int i, count;
    State *s = (State *)base;
    count = 0;
    for (i = 0; i < 50; i++) {
        if (func_ov006_021b6ad8(base, 0, i, 1)) {
            func_02008f24(0, i, (char *)&s->records[i]);
            s->first[i] = func_02012418(&s->records[i].data);
            s->flags[i / 32] |= 1 << (i % 32);
            count++;
        }
    }
    s->count = count;
    count = 0;
    for (i = 0; i < 32; i++) {
        if (func_ov006_021b6ad8(base, 1, i, 1)) {
            func_02008f24(1, i, (char *)&s->others[count]);
            s->second[count] = func_02012418(&s->others[count].data);
            s->index[count] = i;
            s->flags2[count / 32] |= 1 << (count % 32);
            count++;
        }
    }
    s->count2 = count;
    return 1;
}
