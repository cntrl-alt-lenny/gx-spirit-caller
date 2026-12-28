/* gSoundDataFileName -- SDAT filename string literal (16 bytes, exact fit).
 *
 * Sole consumer Sound_InitArchiveAndHeap.s: `strcat(gSoundArchivePath, gSoundDataFileName)`
 * via strcat.s (a byte-exact strcat implementation). Content
 * confirmed by direct extraction from extract/eur/arm9/arm9.bin at
 * this address, and independently cross-matched against a real file
 * already present in the extracted ROM filesystem:
 * extract/eur/files/sound/sound_data.sdat. Carved from a previously-
 * unclaimed delinks.txt gap.
 */

char gSoundDataFileName[16] = "sound_data.sdat";
