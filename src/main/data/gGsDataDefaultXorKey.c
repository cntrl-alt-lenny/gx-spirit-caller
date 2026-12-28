/* gGsDataDefaultXorKey (16 bytes, 4-aligned): XOR-decrypt key string for
 * GsData_XorWithKey, selected by GsData_ProcessReplies (src/main/GsData_ProcessReplies.s:49-50,
 * _LIT0; relocs.txt from:0x020607a8). Effective cycling key (GsData_XorWithKey
 * resets to the start on the first 0x00 byte it re-encounters, so the
 * leading NUL is itself consumed as key material): 00 61 6d 65 53 70 79
 * 33 44 ("\0ameSpy3D") -- trailing 7 bytes are unread zero padding to the
 * next symbol. Region is GameSpy SDK data (adjacent to embedded
 * gt2Auth.c/gt2Buffer.c/gt2Callback.c/gt2Main.c __FILE__ strings). Sibling:
 * gGsDataClosedMessageXorKey (selected by GsData_ClearRequests instead).
 * Not const: original section is .data (delinks.txt line 4), not .rodata.
 */
signed char gGsDataDefaultXorKey[16] = {
    0x00, 0x61, 0x6d, 0x65, 0x53, 0x70, 0x79, 0x33,
    0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
