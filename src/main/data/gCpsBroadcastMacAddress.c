/* gCpsBroadcastMacAddress (8 bytes, 4-aligned): broadcast MAC address
 * (FF:FF:FF:FF:FF:FF) sentinel "route" record. inq_arpcache
 * (src/main/inq_arpcache.s:37-43,80; relocs.txt from:0x02073910) returns
 * &gCpsBroadcastMacAddress (address, not dereferenced value) for loopback/
 * global-broadcast/same-subnet/multicast IP destinations, using
 * ip_islocal and the already-landed is_multicast (multicast-nibble
 * predicate) to classify. Bytes 6-7 unreferenced by the one known
 * consumer.
 * Not const: original section is .data (delinks.txt line 4), not .rodata.
 */
unsigned char gCpsBroadcastMacAddress[8] = {
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00,
};
