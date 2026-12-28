/* Bytes 6-7 unreferenced by the one known consumer. Not const: original section is .data (delinks.txt
 * line 4), not .rodata.
 */
unsigned char gCpsBroadcastMacAddress[8] = {
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
};
