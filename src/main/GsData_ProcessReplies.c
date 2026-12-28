/* GsData_ProcessReplies: repeatedly locate a 7-byte-separated chunk via
 * GsData_FindFinalMarker, XOR-decrypt each chunk (resetting the cipher key
 * pointer to gGsDataDefaultXorKey beforehand) and hand it to GsData_DispatchReply,
 * then return the total number of bytes consumed.
 */

extern signed char *gGsDataXorKey;
extern signed char gGsDataDefaultXorKey[];
extern char *GsData_FindFinalMarker(char *cur, int len);
extern void GsData_XorWithKey(signed char *buf, int len);
extern void GsData_DispatchReply(char *self, int offset);

int GsData_ProcessReplies(char *cur, int remaining) {
    int len;
    int total = remaining;
    char *found = GsData_FindFinalMarker(cur, remaining);
    while (remaining > 0 && found != 0) {
        len = found - cur;
        gGsDataXorKey = gGsDataDefaultXorKey;
        GsData_XorWithKey((signed char *)cur, len);
        GsData_DispatchReply(cur, len);
        remaining -= len + 7;
        cur = found + 7;
        if (remaining > 0) {
            found = GsData_FindFinalMarker(cur, remaining);
        }
    }
    return total - remaining;
}
