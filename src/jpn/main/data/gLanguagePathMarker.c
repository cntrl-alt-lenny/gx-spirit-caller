/* Data-pointer slot.
 *
 * gLanguagePathMarker holds a 4-byte pointer to data_020c3d7c (12 bytes earlier in the same .data run;
 * an int constant).
 */

extern char data_020c3d7c;

void *gLanguagePathMarker = &data_020c3d7c;
