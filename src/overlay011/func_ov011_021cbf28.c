/* Draws the direction pointer next to the target. In modes 1 and 2 it also
 * turns the needle towards the wanted direction, speeding up on the shorter
 * way round, and draws it 25 units out from the centre. */
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct { int x, y; } Point;

typedef struct {
    char pad0[0x238];
    Point origin;           /* the view's top left corner */
    char pad240[0x2c];
    Point target;
    char pad274[8];
    u32 mode : 3;
    u32 rest27c : 29;
} View;

typedef struct {
    char pad0[0x248];
    u32 wanted : 16;        /* direction to the target */
    u32 angle : 16;         /* direction the needle shows */
    int pad24c;
    int speed;              /* angle units per frame, 12 fraction bits */
} Needle;

/* One object, but the original only matches when it is declared as an array. */
extern View data_ov011_021d4000[];
/* Inside the object above: the original loads both addresses, so each part has
 * its own type here. */
extern Needle data_ov011_021d403c;
extern const short data_020bef80[];     /* sine and cosine pairs */

extern void func_ov011_021cbb64(int cell, int palette, int a2, int priority, Point *pos, int flags, int *matrix);
extern char *func_0201e8c4(int a0, int a1, int scaleX, int scaleY, int angle, int *matrix);

static inline int absolute(int n) {
    return n >= 0 ? n : -n;
}

void func_ov011_021cbf28(void) {
    Needle *needle = &data_ov011_021d403c;
    int matrix[4];
    int diff, speed;
    Point pos = data_ov011_021d4000->target;
    u32 mode = data_ov011_021d4000->mode;

    pos.x -= data_ov011_021d4000->origin.x;
    pos.y -= data_ov011_021d4000->origin.y;
    func_ov011_021cbb64(mode, -1, 2, 26, &pos, 0, 0);
    if (mode - 1 > 1) return;     /* only modes 1 and 2; two comparisons do not match */

    diff = needle->wanted - needle->angle;
    speed = needle->speed;
    if (absolute(diff) < 0x8000) {
        if (diff > 0) {
            if (speed == 0) speed += (absolute(diff) << 21) / 32767;
            speed += 0x4000;
        } else {
            speed -= 0x4000;
        }
    } else {
        if (diff > 0) {
            if (speed == 0) speed -= (absolute(diff) << 21) / 32767;
            speed -= 0x4000;
        } else {
            speed += 0x4000;
        }
    }
    needle->angle += speed >> 12;
    if (absolute(diff) < absolute(speed >> 12)) needle->speed = speed >> 1;
    else needle->speed = speed;

    func_0201e8c4(1, 0, 0x1000, 0x1000, (u16)(needle->angle + 0x4000), matrix);
    pos.x += data_020bef80[((u16)needle->angle >> 4) * 2 + 1] * 25;
    pos.y += data_020bef80[((u16)needle->angle >> 4) * 2] * 25;
    func_ov011_021cbb64(4, -1, 2, 26, &pos, 0x2000, matrix);
}
