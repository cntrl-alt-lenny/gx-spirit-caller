/* data_ov002_022c819c: cards that are Special Summoned from an area.
 * func_ov002_02259b4c offers them, func_ov002_02259ee8 looks one up. */
#include "game/ov002_card_tables.h"

typedef struct {
    unsigned int card;
    int area;                       /* 12 to 14 */
    CardFunction *test;
    CardFunction *summon;
} CardSummon;                       /* 0x10 bytes */

extern CardFunction func_ov002_022598ec;
extern CardFunction func_ov002_02259914;
extern CardFunction func_ov002_02259990;
extern CardFunction func_ov002_022599e8;
extern CardFunction func_ov002_02259a40;
extern CardFunction func_ov002_02259a68;
extern CardFunction func_ov002_02259a94;
extern CardFunction func_ov002_02259ac0;

const CardSummon data_ov002_022c819c[27] = {
    { 0x128c, 13, func_ov002_02259990, func_ov002_02259a94 },
    { 0x112e, 13, func_ov002_02259990, func_ov002_02259a94 },
    { 0x1315, 13, func_ov002_022598ec, func_ov002_02259a40 },
    { 0x196b, 13, func_ov002_02259990, func_ov002_02259a94 },
    { 0x196c, 13, func_ov002_02259990, func_ov002_02259a94 },
    { 0x196d, 13, func_ov002_02259990, func_ov002_02259a94 },
    { 0x196e, 13, func_ov002_02259990, func_ov002_02259a94 },
    { 0x1449, 14, func_ov002_022598ec, func_ov002_02259a40 },
    { 0x144c, 14, func_ov002_022598ec, func_ov002_02259a40 },
    { 0x1452, 14, func_ov002_022598ec, func_ov002_02259a40 },
    { 0x1457, 14, func_ov002_022598ec, func_ov002_02259a40 },
    { 0x193a, 14, func_ov002_02259914, func_ov002_02259a68 },
    { 0x1aac, 14, func_ov002_02259914, func_ov002_02259a68 },
    { 0x1b25, 14, func_ov002_02259914, func_ov002_02259a68 },
    { 0x1b2c, 14, func_ov002_02259914, func_ov002_02259a68 },
    { 0x15b4, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x15b1, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x15f9, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x15fa, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1953, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1954, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1a6d, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1a6e, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1a6f, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1b4c, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1b4d, 12, func_ov002_022599e8, func_ov002_02259ac0 },
    { 0x1b4e, 12, func_ov002_022599e8, func_ov002_02259ac0 },
};
