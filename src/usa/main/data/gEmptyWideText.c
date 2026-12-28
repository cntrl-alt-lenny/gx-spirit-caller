/* Split from the old 12-byte bundle that also held "nan" at gNanStringLower. */

/* Zero-valued words here live in .data, not .bss. */
#pragma explicit_zero_data on
unsigned short gEmptyWideText[2] = {0};
char gPrintfNullText[4] = "";
