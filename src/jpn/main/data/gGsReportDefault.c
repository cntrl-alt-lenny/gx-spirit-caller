/* Data-pointer slot pointing at an already-claimed typed array.
 *
 * gGsReportDefault holds a 4-byte pointer to gGsReportStaticObject, which is already claimed in
 * src/main/gGsReportStaticObject.c as an `unsigned char[272]`.
 */

extern char gGsReportStaticObject;

void *gGsReportDefault = &gGsReportStaticObject;
