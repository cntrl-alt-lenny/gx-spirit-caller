/* Data-pointer slot.
 *
 * gLanguagePathMarker holds a 4-byte pointer to gLanguagePathMarkerString (12 bytes earlier in the
 * same .data run; an int constant).
 */

extern char gLanguagePathMarkerString;

void *gLanguagePathMarker = &gLanguagePathMarkerString;
