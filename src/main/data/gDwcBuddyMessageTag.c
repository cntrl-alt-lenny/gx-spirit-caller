/* gDwcBuddyMessageTag (8 bytes, NUL-padded): the "GPCM" tag that Dwc_HandleBuddyMessage
 * looks for at the start of a location string. Split from the old
 * 12-byte gDwcOnlineEmptyStatusText bundle: relocs.txt gives the tag its own reference
 * (from:0x020461f0 to:0x020ff90c), and the word before it is a separate
 * empty string with its own three references. */
char gDwcBuddyMessageTag[8] = "GPCM";
