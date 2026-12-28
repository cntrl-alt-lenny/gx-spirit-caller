/* Two empty strings, each padded to a word, that __pformatter prints in
 * place of a null pointer: gEmptyWideText is the wide one ("%ls", relocs.txt
 * from:0x020a956c) and gPrintfNullText the plain one ("%s", from:0x020a9570).
 * Split from the old 12-byte bundle that also held "nan" at gNanStringLower. */

/* Zero-valued words here live in .data, not .bss. */
#pragma explicit_zero_data on
unsigned short gEmptyWideText[2] = {0};
char gPrintfNullText[4] = "";
