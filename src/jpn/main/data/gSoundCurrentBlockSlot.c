/* The block cursor's index in the request, -1 before the first Sound_SelectBlockSlot. Only the low
 * halfword is used; the other two bytes of the word stay 0. */

short gSoundCurrentBlockSlot[2] = { -1, 0 };
