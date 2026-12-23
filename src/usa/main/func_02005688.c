typedef unsigned short u16;
typedef unsigned char u8;
typedef struct {
    u8 pad[0x50];
    u16 previous, current;
} Keys;
typedef struct {
    u8 pad[0xb50];
    u16 previous, current, pressed;
    u16 repeat, rapid, repeat_count, rapid_count;
    u8 rapid_delay, rapid_rate;
} State;
extern Keys data_02104acc;
extern State data_02103fcc;

static inline u16 ReadKeys(void) {
    return ((*(volatile u16 *)0x04000130 | *(u16 *)0x027fffa8) ^ 0x2fff) & 0x2fff;
}
static inline int DetectFold(void) {
    return (*(u16 *)0x027fffa8 & 0x8000) >> 15;
}

void func_02005688(void) {
    u16 current, previous;
    State *s = &data_02103fcc;
    data_02104acc.previous = data_02104acc.current;
    data_02104acc.current = ReadKeys();
    if (DetectFold()) s->current = 0;
    current = s->current;
    previous = s->previous;
    s->pressed = current & (current ^ previous);
    s->repeat = s->pressed;
    s->rapid = s->pressed;
    if (current != previous) {
        s->repeat_count = 0;
        s->rapid_count = 0;
        return;
    }
    s->repeat_count++;
    if (s->repeat_count >= 20) {
        s->repeat_count -= 6;
        s->repeat |= current;
    }
    s->rapid_count++;
    if (s->rapid_count >= s->rapid_delay) {
        s->rapid_count -= s->rapid_rate;
        s->rapid |= s->current;
    }
}
