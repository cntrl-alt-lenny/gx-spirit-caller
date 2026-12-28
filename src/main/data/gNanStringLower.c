/* gNanStringLower (4 bytes): "nan", the lower-case partner of gNanUpperString.
 * Used by double2hex and float2str (relocs.txt from:0x020a84c0 and
 * from:0x020a8d48). Split from the old 12-byte bundle that also held the two
 * empty strings now in gEmptyWideText.c. */
char gNanStringLower[4] = "nan";
