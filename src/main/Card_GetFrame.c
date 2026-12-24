/* Card_GetFrame: 16-case (0..15) dense switch on Card_GetKind(), returning a
 * small constant per case (default 0). Compiles to cmp #0xf + addls pc,pc jump
 * table. Proven recipe: Ov013_GetPlacePicture (switch returning constants). */
extern int Card_GetKind(int);

int Card_GetFrame(int arg0) {
    switch (Card_GetKind(arg0)) {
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
