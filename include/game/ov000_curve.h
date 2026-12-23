/* A scroll bar of overlay 000: func_ov000_021abd50 sets it up and func_ov000_021ac144 moves it with the
 * stylus. The layout and the names are those of func_ov000_021ac144. */
#ifndef GAME_OV000_CURVE_H_
#define GAME_OV000_CURVE_H_

typedef struct Ov000Curve {
    unsigned active:1, enabled:1, state:4, x:9, base:9, width:8;
    unsigned a:8, b:8, c:8, :8;
    unsigned lo:16, hi:16;
    unsigned margin:8;
    signed offset:9;
    unsigned end:9;
    signed action:4;        /* the part being touched, or -1 */
    unsigned :2;
    signed previous:4;
    unsigned repeat:5, :23;
} Ov000Curve;               /* 0x14 bytes */

#endif /* GAME_OV000_CURVE_H_ */
