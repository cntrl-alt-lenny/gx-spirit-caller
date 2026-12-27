/* data_020fe488 -- SDAT filename-suffix string literal (20 bytes).
 *
 * Sole consumer Sound_InitArchiveAndHeap.s: `strcat(data_020bebbc, data_020fe488)`
 * via strcat.s (a byte-exact strcat implementation). Content
 * confirmed by direct extraction from extract/eur/arm9/arm9.bin at
 * this address, and independently cross-matched against a real file
 * already present in the extracted ROM filesystem:
 * extract/eur/files/sound/ds_data_vow.sdat. Carved from a previously-
 * unclaimed delinks.txt gap.
 */

char data_020fe488[20] = "ds_data_vow.sdat";
