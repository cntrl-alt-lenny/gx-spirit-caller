/* Data-pointer slot.
 *
 * gLanguagePathMarker holds a 4-byte pointer to gLanguagePathMarkerString (12 bytes
 * earlier in the same .data run; an int constant). Pattern shared
 * with the brief 130 / D-1 wave 2 dispatch tables: opaque
 * `extern char` declaration of the pointee + `void *` slot
 * initialised with `&pointee`. mwldarm emits a reloc that resolves
 * to gLanguagePathMarkerString's existing address — no need for the pointee
 * to be source-claimed first.
 */

extern char gLanguagePathMarkerString;

void *gLanguagePathMarker = &gLanguagePathMarkerString;
