extern int Ov008_Rand(void), func_020210c8(void), func_02021104(void);
extern void func_0200dda8(void), func_0200e9a8(void);
extern int func_020221f8(int), func_020221e0(unsigned int, unsigned int);
extern void func_0208c79c(unsigned short *, int);
extern int func_0208e038(void), func_0208e0e4(void);
extern void func_02094410(int, int, int);
extern void func_ov008_021aa820(void), func_ov008_021ab428(void), func_ov008_021abbfc(void);
extern int func_ov008_021ac1cc(void);
extern void func_ov008_021ac27c(int, int), func_ov008_021aca9c(void);
extern int func_ov008_021ad44c(void);
extern void func_ov008_021ad984(int), func_ov008_021ae550(void);
extern int func_ov008_021ae5e8(void);
extern void func_ov008_021b00b4(void), func_ov008_021b08f0(void);
extern int func_ov008_021b0aa0(void);
extern void func_ov008_021b15d4(void), func_ov008_021b1780(int), func_ov008_021b1f04(int), func_ov008_021b2120(void);
struct State { unsigned short state, timer; char pad[12]; unsigned short value; char pad2[0x622]; int f634; };
extern struct State data_ov008_021b2660;
struct Other { char pad[0x10]; int value; };
extern struct Other data_ov008_021b2d8c;
struct Count { char pad[0x5a]; unsigned short count; };
extern struct Count data_ov008_021b2b60;
int func_ov008_021aa9d4(void) {
    int done = 0;
    void (*update)(void) = 0;
    int i;
    Ov008_Rand();
    switch (data_ov008_021b2660.state) {
    case 0:
        data_ov008_021b2660.timer += 2;
        if (data_ov008_021b2660.timer == 4) {
            func_ov008_021b1780(1);
            func_ov008_021ab428();
            data_ov008_021b2660.timer = 0;
            data_ov008_021b2660.state = 1;
        }
        break;
    case 1:
        update = func_ov008_021aca9c;
        if (data_ov008_021b2660.timer >= 16) data_ov008_021b2660.state = 2;
        if (data_ov008_021b2660.timer == 2) {
            *(volatile unsigned int *)0x04000000 = (*(volatile unsigned int *)0x04000000 & ~0x1f00) | 0xf00;
            *(volatile unsigned int *)0x04001000 = (*(volatile unsigned int *)0x04001000 & ~0x1f00) | 0x1c00;
        }
        data_ov008_021b2660.timer += 2;
        func_ov008_021b1f04(0);
        break;
    case 2:
        switch (func_ov008_021ad44c()) {
        case 1: data_ov008_021b2660.state = 3; break;
        case 2: data_ov008_021b2660.timer = 0; data_ov008_021b2660.state = 10; func_020221e0(0, func_020221f8(0) | 1); break;
        case 3: data_ov008_021b2660.state = 6; break;
        }
        update = func_ov008_021aca9c;
        break;
    case 3:
        func_ov008_021ad984(0); data_ov008_021b2660.state = 4; update = func_ov008_021abbfc; break;
    case 4:
        switch (func_ov008_021ae5e8()) {
        case 4: data_ov008_021b2660.state = 5; break;
        case 5: data_ov008_021b2660.state = 6; break;
        }
        update = func_ov008_021ae550; break;
    case 5: data_ov008_021b2660.state = 2; update = func_ov008_021abbfc; break;
    case 6: func_ov008_021b00b4(); func_ov008_021b1780(0); data_ov008_021b2660.state = 7; update = func_ov008_021b08f0; break;
    case 7: if (func_ov008_021b0aa0() == 1) data_ov008_021b2660.state = 8; update = func_ov008_021b08f0; break;
    case 8:
        func_ov008_021b15d4(); data_ov008_021b2d8c.value = data_ov008_021b2660.value; data_ov008_021b2660.state = 9; update = func_ov008_021abbfc;
        func_02094410(0, func_0208e0e4(), 0x600); func_02094410(0, func_0208e038(), 0x600); func_ov008_021b1780(1); break;
    case 9:
        for (i = 0; i < (data_ov008_021b2b60.count > 6 ? 7 : data_ov008_021b2b60.count); i++) func_ov008_021ac27c(i, i);
        func_ov008_021ac1cc(); func_ov008_021ad984(1); func_ov008_021aa820(); data_ov008_021b2660.state = 2; update = func_ov008_021abbfc; break;
    case 10:
        update = func_ov008_021aca9c;
        if (data_ov008_021b2660.timer > 16) { data_ov008_021b2660.state = 2; done = 1; }
        data_ov008_021b2660.timer++; break;
    }
    func_020210c8(); func_0200dda8(); if (update) update(); func_ov008_021b2120(); func_02021104(); func_0200e9a8();
    *(volatile int *)0x04000540 = 1; data_ov008_021b2660.f634 = 0;
    if (done) { func_0208c79c((unsigned short *)0x0400006c, -16); func_0208c79c((unsigned short *)0x0400106c, -16); }
    return done;
}
