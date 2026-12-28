/* gSoundArchiveHeaderSuffix -- SDAT filename-suffix string literal (20 bytes).
 *
 * Sole consumer Sound_InitArchiveAndHeap.s: `strcat(gSoundHeaderPath, gSoundArchiveHeaderSuffix)`
 * via strcat.s (a byte-exact strcat implementation). Content
 * confirmed by direct extraction from extract/eur/arm9/arm9.bin at
 * this address, and independently cross-matched against a real file
 * already present in the extracted ROM filesystem:
 * extract/eur/files/sound/ds_data_hed.sdat. Carved from a previously-
 * unclaimed delinks.txt gap.
 */

char gSoundArchiveHeaderSuffix[20] = "ds_data_hed.sdat";
