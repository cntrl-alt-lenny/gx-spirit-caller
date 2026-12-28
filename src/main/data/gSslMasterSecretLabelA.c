/* gSslMasterSecretLabelA (4 bytes, 4-aligned): string constant.
 * "A" (1 chars + NUL, zero-padded to 4 bytes (automatic from array size >
 * literal length)).
 * Reader(s): create_master_secret (relocs.txt from:0x020767bc kind:load
 * to:0x02101f28).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101f28-0x02101f2c.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gSslMasterSecretLabelA[4] = "A";
