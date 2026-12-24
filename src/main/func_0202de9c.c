/* func_0202de9c: 16-case (0..15) dense switch on func_0202b8d8(), returning a
 * small constant per case (default 0). Compiles to cmp #0xf + addls pc,pc jump
 * table. Proven recipe: func_ov013_021ca618 (switch returning constants). */
extern int func_0202b8d8(int);

int func_0202de9c(int arg0) {
    switch (func_0202b8d8(arg0)) {
    case 0:  return 0;
    case 1:  return 1;
    case 2:  return 3;
    case 3:  return 3;
    case 4:  return 2;
    case 5:  return 2;
    case 6:  return 1;
    case 7:  return 1;
    case 8:  return 1;
    case 9:  return 0;
    case 10: return 4;
    case 11: return 5;
    case 12: return 6;
    case 13: return 7;
    case 14: return 8;
    case 15: return 9;
    default: return 0;
    }
}
