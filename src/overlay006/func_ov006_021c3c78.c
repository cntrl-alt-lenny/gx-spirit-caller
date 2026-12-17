typedef struct { int key, val, pad; } Ent;
typedef struct { char pad[0x14]; int n; Ent ents[1]; } Obj;
typedef struct { int first, offset, c, d; } Entry;
typedef struct { char pad0[0xc]; Obj *obj; char pad10[0x54]; int index; char pad68[0x34]; Entry entries[2]; char text[125][32]; } State;
extern int func_02021660(Obj *, int, int);
extern void func_020216b0(void *, int, int);
extern int func_02023188(void);
/* Division returns the quotient in r0 and the remainder in r1. */
extern unsigned long long func_020b3870(int a, int b);
/* The original caller passes the card ID; the current callee C ignores it. */
extern unsigned char func_0202b9ec(int card);
extern int OS_SPrintf(char *, const char *, ...);
extern int func_ov006_021b60a4(char *, int, int);
extern int func_ov006_021b6ad8(char *, int, int, int);
extern unsigned short func_ov006_021b6d00(char *, int, int);
extern unsigned short func_ov006_021b6d1c(char *, int, int, int);
extern char data_ov006_0224f448[];
extern char data_ov006_021ce068[];

typedef enum { FIRST, SECOND } Selection;

int func_ov006_021c3c78(State *self, int enabled) {
    char *base = data_ov006_0224f448;
    int counts[3];
    int group, index, card, repeat, i;
    void *handle;
    int style, columns, remainder;
    int count0, x, y, depth, previous, limit;
    char *text;
    int scaled, count1, count2;
    int valid = 0;

    if (enabled) {
        Selection mode;
        int offset, first, j;
        mode = !self->index ? FIRST : SECOND;
        offset = self->entries[self->index].offset;
        first = self->entries[self->index].first;
        valid = func_ov006_021b6ad8(base, mode, offset + first, 0);
        for (j = 0; j < 3; j++) counts[j] = 0;
        repeat = 0;
        limit = 0;
        previous = -1;
        if (valid) {
            func_ov006_021b60a4(base, mode, offset + first);
            counts[0] = func_ov006_021b6d00(base, 1, 1);
            counts[1] = func_ov006_021b6d00(base, 2, 1);
            counts[2] = func_ov006_021b6d00(base, 3, 1);
            func_02023188();
        }
    }
    func_020216b0((void *)func_02021660(self->obj, 5, 0), 0, 1);
    text = self->text[0];
    for (i = 0; i < 125; i++) {
        count0 = counts[0];
        count1 = counts[1];
        scaled = (count0 + 3) / 4;
        count2 = counts[2];
        if (i < 80) { group = 0; index = i; }
        else if (i < 95) { group = 1; index = i - 80; }
        else { group = 2; index = i - 95; }
        card = 0;
        if (enabled) {
            if (valid && index < counts[group]) card = func_ov006_021b6d1c(base, group + 1, index, 1);
            else card = 0;
            OS_SPrintf(text,data_ov006_021ce068, card);
        }
        if (enabled) {
            if (card == previous) repeat++;
            else { previous = card; repeat = 0; limit = func_0202b9ec(card); }
        }
        handle = (void *)func_02021660(self->obj, 5, i + 1);
        style = 0xc1;
        if (enabled) { style |= 0x200; if (repeat >= limit) style |= 4; }
        if (card == 0) style = 0;
        switch (group) {
        case 0:
            if (count0 <= 40) columns = 10; else columns = scaled;
            remainder = (int)(func_020b3870(index, columns) >> 32);
            x = (int)func_020b3870(remainder * 180, columns - 1) + 38;
            y = (int)func_020b3870(index, columns) * 28 + 19;
            depth = columns - remainder;
            break;
        case 1:
            columns = count1; if (columns <= 10) columns = 10;
            x = (int)func_020b3870(index * 180, columns - 1) + 38; depth = 15 - index; y = 140;
            break;
        case 2:
            columns = count2; if (columns <= 10) columns = 10;
            x = (int)func_020b3870(index * 180, columns - 1) + 38; depth = 30 - index; y = 175;
            break;
        }
        func_020216b0(handle, 2, i);
        func_020216b0(handle, 3, x);
        func_020216b0(handle, 4, y);
        func_020216b0(handle, 0x11, 0);
        func_020216b0(handle, 0x12, depth);
        func_020216b0(handle, 0, style);
        text += 32;
    }
    return 1;
}
