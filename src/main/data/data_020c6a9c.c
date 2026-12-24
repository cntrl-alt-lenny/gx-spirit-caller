/* data_020c6a9c (4 bytes): an empty string, padded to a word: the default
 * that Card_GetTypeName and its neighbours return for entry 0. Referenced on
 * its own by 0x0202b808, 0x0202b82c, 0x0202b850, 0x0202b874, 0x0202c224 and
 * 0x0202c248 (relocs.txt). Split from the old 24-byte bundle that also held
 * the file name at data_020c6aa0. */

/* Zero-valued words here live in .data, not .bss. */
#pragma explicit_zero_data on
char data_020c6a9c[4] = "";
