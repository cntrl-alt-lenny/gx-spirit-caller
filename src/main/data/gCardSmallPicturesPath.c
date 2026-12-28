/* gCardSmallPicturesPath (20 bytes, NUL-padded): the file Card_LoadSmallPicture opens. Split
 * from the old 24-byte gEmptyText bundle: relocs.txt gives the name its
 * own reference (from:0x0202bef4 to:0x020c6aa0), and the word before it is a
 * separate empty string with its own six references. */
char gCardSmallPicturesPath[20] = "card/CARD_5bg26.bin";
