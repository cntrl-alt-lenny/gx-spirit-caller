/* Two empty strings, each padded to a word, that func_020a8d50 prints in
 * place of a null pointer: data_02102a98 is the wide one ("%ls", relocs.txt
 * from:0x020a956c) and data_02102a9c the plain one ("%s", from:0x020a9570).
 * Split from the old 12-byte bundle that also held "nan" at data_02102a94. */

/* Zero-valued words here live in .data, not .bss. */
#pragma explicit_zero_data on
unsigned short data_02102a98[2] = {0};
char data_02102a9c[4] = "";
