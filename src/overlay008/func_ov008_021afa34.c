/* func_ov008_021afa34..func_ov008_021b01d8: the card reveal page.
 *
 * One file because the page state is defined here, with an initialiser: mwcc
 * 2.0 then reads its fields through .bss+0 and forms its address through the
 * symbol, which is where the two pool words for one address come from. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    void *task;
    int pad04[2];
    int y;
    u16 tile, pad12;
    u16 mode : 4, enabled : 1, rest : 11;
    u16 pad16;
    u32 low : 14, priority : 3, high : 15;
    u32 a : 8, b : 8, spare : 16;
    int tail[2];
} Obj;
typedef struct {
    u16 first, selected, choice, mode;
    signed char text[5][32];
    u16 rows, timer;
    int busy, cursor, done, shown, detail;
    u16 *cards;
    u16 dealt;
} State;
typedef struct { char pad[0x18]; u32 amount; } Cost;
typedef struct { char pad[0xa60]; u32 balance; } Money;
typedef struct { char pad[0x568]; int mode; char pad2[0x90]; void *handles[4]; } Context;
typedef struct { char pad[0x854]; u32 first, second; } Stats;

State data_ov008_021b2de4 = {0};
extern Cost data_ov008_021b2dc8;
extern Money data_02104f4c;
extern Context data_ov008_021b2780;
extern Stats data_02105f4c;
extern const signed char data_ov008_021b26dc[];
extern char data_ov008_021b26f0[];

extern int OS_SPrintf(signed char *buffer, const signed char *format, ...);
extern int Task_PostLocked(void *arg0, int arg1, int arg2);
extern void Task_Invoke(void *p);
extern void *func_02005dac(int, int);
extern u32 func_02006164(void);
extern u32 func_02006194(void);
extern void *func_02006c0c(void *name, int heap, int flags);
extern int func_0201d47c(Obj *o);
extern int func_0201e5b8(Obj *o);
extern int func_0202227c(int idx, int b);
extern u32 func_0202b6b4(int id);
extern int func_0202bb20(int a);
extern void *func_0202be4c(int);
extern int func_02037208(int, int, int, int);
extern int func_0207fd28(void *, int);
extern void func_0208e2f4(volatile u16 *reg, int mask, int value);
extern void func_020944a4(int, int, int);
extern void func_02094504(int value, void *dest, u32 size);
extern int func_020b3870(int a, int b);
extern int func_ov008_021aa540(int idx);
extern int func_ov008_021aa578(int, int, int, int);
extern void func_ov008_021ab484(int, int, int, int, int, int, int, int);
extern void func_ov008_021abb08(int a0, int a1);
extern void func_ov008_021abba0(int a0, int a1);
extern int func_ov008_021aedfc(int);
extern int func_ov008_021aee54(int);
extern void func_ov008_021aeeac(void);
extern void func_ov008_021aefd4(int index, int slot);
extern void func_ov008_021af71c(u16 *out, int arg);
extern void func_ov008_021b2200(int v);
extern void func_ov008_021b2268(int v, int flag);
extern void func_ov008_021b22e4(int v);

void func_ov008_021afa34(int index) {
 Obj obj;
 u16 *cards = data_ov008_021b2de4.cards + index * 5;
 int i;
 func_ov008_021af71c(cards, index);
 for (i = 0; i < 5; i++) {
  if (data_ov008_021b2de4.shown == 0) {
   OS_SPrintf(data_ov008_021b2de4.text[i], data_ov008_021b26dc, cards[i]);
   func_0202227c(i + 2, (int)data_ov008_021b2de4.text[i]);
   data_ov008_021b2de4.timer = 0x1db;
   if (data_ov008_021b2de4.mode == 1) data_ov008_021b2de4.timer -= 0x3c;
  }
  if (index >= data_ov008_021b2de4.first - 1 && index < data_ov008_021b2de4.first + 4) {
   func_0201d47c(&obj);
   obj.task = func_0202be4c(cards[i]);
   obj.mode = 9;
   obj.y = (((index % 5) * 5 + i) * 8 + 0x2f3) << 7;
   obj.enabled = 1;
   obj.priority = 7;
   func_0201e5b8(&obj);
   Task_Invoke(obj.task);
  }
 }
 data_ov008_021b2de4.dealt++;
 if (data_ov008_021b2de4.dealt == data_ov008_021b2de4.rows) data_ov008_021b2de4.done = 1;
}

void func_ov008_021afbac(void) {
    int ip = data_ov008_021b2de4.choice;

    if (ip == 0) {
        func_ov008_021b22e4(0);
        data_ov008_021b2de4.detail = 0;
    } else {
        int sum = data_ov008_021b2de4.first + data_ov008_021b2de4.selected;
        unsigned short *p = data_ov008_021b2de4.cards + sum * 5 + ip;
        int v = p[-1];

        func_ov008_021b22e4(1);
        func_ov008_021b2268(v, 0);
    }

    func_ov008_021b2200(data_ov008_021b2de4.detail);
    data_ov008_021b2de4.detail = 0;
}

void func_ov008_021afc2c(int index) {
    unsigned int count = data_ov008_021b2de4.rows;
    int step;
    int base;
    int row;
    if (count > 3) count = 3;
    step = func_020b3870(0x8a, count * 2);
    base = 0x15;
    row = data_ov008_021b2de4.choice;
    base += index * (step * 2);
    if (row == 0) {
        func_ov008_021abb08(0x24, base + step - 0x16);
    } else {
        func_ov008_021abba0((row - 1) * 0x1a + 0x47, base + step - 0xe);
    }
}

void func_ov008_021afca4(int a0, int a1, int index) {
    int i;
    int card;
    int x = a0 + 0x19;
    int y = a1 + 4;
    int pos;
    int kind;
    struct { unsigned int attr; unsigned short tile; unsigned short pad; } sprite;

    i = 0;
    do {
        pos = (index % 5) * 5 + i;
        card = data_ov008_021b2de4.cards[index * 5 + i];
        if (func_0202bb20(card) == 0) {
            func_ov008_021ab484(x + 7, y - 2, 1, 3, 0, 0x1f2, 0x40, 0);
        }
        sprite.attr = 0x80002000 | (unsigned char)y | (((x + 3) & 0x1ff) << 16);
        sprite.tile = ((pos << 3) + 0x2f3) | 0x1400;
        func_020944a4((int)&sprite, (int)func_02005dac(2, 0), 8);
        kind = (int)func_0202b6b4(card);
        if (kind > 0) {
            switch (kind) {
            case 4: kind = 0; break;
            case 3: kind = 1; break;
            case 1: case 2: kind = 2; break;
            default: kind = 4; break;
            }
            if (kind < 4) func_ov008_021ab484(x + 9, y + 3, 1, kind, 0, 0x1f2, 0x40, 1);
        }
        if (func_02006194() && data_ov008_021b2de4.timer == 0 && data_ov008_021b2de4.busy == 0) {
            if (func_ov008_021aa578(x + 9, y + 3, x + 0x1d, y + 0x1d)) {
                int old2 = data_ov008_021b2de4.selected;
                int old4 = data_ov008_021b2de4.choice;
                data_ov008_021b2de4.selected = index - data_ov008_021b2de4.first;
                data_ov008_021b2de4.choice = i + 1;
                if (old2 != data_ov008_021b2de4.selected || old4 != data_ov008_021b2de4.choice)
                    func_02037208(0x38, -1, 0, 1);
            }
        }
        x += 0x1a;

        i++;
    } while (i < 5);
}

void func_ov008_021afec8(void) {
    unsigned int count = data_ov008_021b2de4.rows;
    int i;
    int base = 0x15;
    int step;
    struct { unsigned int attr; unsigned short tile, pad; } sprite;
    if (count > 3) count = 3;
    step = func_020b3870(0x8a, count * 2);
    for (i = 0; i < (int)count; i++) {
        int pos = data_ov008_021b2de4.first % 5 + i;
        int tile;
        int top;
        int y = base + step;
        if (pos > 4) pos -= 5;
        tile = pos * 12;
        top = y - 0x14;
        sprite.attr = 0x80262000 | (unsigned char)top;
        sprite.tile = (tile + 0x2ab) | 0x400;
        func_020944a4((int)&sprite, (int)func_02005dac(2, 0), 8);
        sprite.tile = (tile + 0x2b3) | 0x400;
        sprite.attr = 0x80266000 | (unsigned char)(y + 0xc);
        func_020944a4((int)&sprite, (int)func_02005dac(2, 0), 8);
        if (func_02006194() && data_ov008_021b2de4.timer == 0 && data_ov008_021b2de4.busy == 0) {
            if (func_ov008_021aa578(0x26, top, 0x3a, y + 0x14)) {
                int old2 = data_ov008_021b2de4.selected;
                int old4 = data_ov008_021b2de4.choice;
                int a, b, c;
                data_ov008_021b2de4.selected = i;
                data_ov008_021b2de4.choice = 0;
                a = func_ov008_021aee54(data_ov008_021b2de4.first + data_ov008_021b2de4.selected);
                b = func_ov008_021aedfc(data_ov008_021b2de4.first + data_ov008_021b2de4.selected);
                c = func_ov008_021aee54(data_ov008_021b2de4.first + data_ov008_021b2de4.selected);
                if ((*(unsigned int *)((char *)&data_ov008_021b2780 + b * 0x34 + c / 32 * 4 + 0x3c) & (1 << (a % 32))) == 0 && data_ov008_021b2de4.busy == 0 && func_02006164()) {
                    func_ov008_021aeeac();
                    func_ov008_021afa34(data_ov008_021b2de4.first + data_ov008_021b2de4.selected);
                    func_02037208(0x3a, -1, 0, 1);
                } else {
                    if (old2 != data_ov008_021b2de4.selected || old4 != data_ov008_021b2de4.choice)
                        func_02037208(0x38, -1, 0, 1);
                }
            }
        }
        {
            int a, b, c;
            a = func_ov008_021aee54(data_ov008_021b2de4.first + i);
            b = func_ov008_021aedfc(data_ov008_021b2de4.first + i);
            c = func_ov008_021aee54(data_ov008_021b2de4.first + i);
            if (*(unsigned int *)((char *)&data_ov008_021b2780 + b * 0x34 + c / 32 * 4 + 0x3c) & (1 << (a % 32)))
                func_ov008_021afca4(0x26, top, data_ov008_021b2de4.first + i);
        }
        base += step * 2;
    }
    for (i = 0; i < 4; i++) func_0207fd28(data_ov008_021b2780.handles[i], 0x1000);
}

int func_ov008_021b01d8(void) {
    Obj obj;
    int i, slot;
    unsigned int amount, layers;

    func_02094504(0, &data_ov008_021b2de4, sizeof(State));
    layers = (*(volatile unsigned int *)0x04001000 & 0x1f00) >> 8;
    layers &= ~8u;
    layers |= 2;
    *(volatile unsigned int *)0x04001000 =
        (*(volatile unsigned int *)0x04001000 & ~0x1f00u) | (layers << 8);

    data_ov008_021b2de4.cursor = 0;
    for (i = 0; i < 26; i++)
        data_ov008_021b2de4.rows += func_ov008_021aa540(i);
    for (slot = 0; slot < (data_ov008_021b2de4.rows > 3 ? 4 : data_ov008_021b2de4.rows); slot++)
        func_ov008_021aefd4(func_ov008_021aedfc(slot), slot);

    func_0201d47c(&obj);
    obj.task = func_02006c0c(data_ov008_021b26f0, 4, 0);
    obj.mode = 9;
    obj.y = 0x14980;
    obj.enabled = 1;
    obj.tile = 0x600;
    func_0201e5b8(&obj);
    Task_Invoke(obj.task);

    amount = data_ov008_021b2dc8.amount;
    data_02104f4c.balance -= amount;
    if (data_ov008_021b2780.mode) {
        if (0xffffffff - data_02105f4c.first > amount)
            data_02105f4c.first += amount;
        else
            data_02105f4c.first = 0xffffffff;
    } else {
        if (0xffffffff - data_02105f4c.second > amount)
            data_02105f4c.second += amount;
        else
            data_02105f4c.second = 0xffffffff;
    }

    data_ov008_021b2de4.cards = (u16 *)Task_PostLocked((void *)(data_ov008_021b2de4.rows * 10), 4, 0);
    func_0208e2f4((volatile unsigned short *)0x04001050, 0x1f, 0);
    *(volatile unsigned int *)0x04001000 &= ~0xe000u;
    return 1;
}
