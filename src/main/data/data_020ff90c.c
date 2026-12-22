/* data_020ff90c (8 bytes, NUL-padded): the "GPCM" tag that func_02046094
 * looks for at the start of a location string. Split from the old
 * 12-byte data_020ff908 bundle: relocs.txt gives the tag its own reference
 * (from:0x020461f0 to:0x020ff90c), and the word before it is a separate
 * empty string with its own three references. */
char data_020ff90c[8] = "GPCM";
