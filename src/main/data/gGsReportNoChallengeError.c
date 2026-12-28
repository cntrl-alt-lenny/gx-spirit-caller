/* gGsReportNoChallengeError (56 bytes, 4-aligned): string constant.
 * "No challenge value was received from the master server." (55 chars +
 * NUL).
 * Reader(s): GsReport_UpdateReportTimers (relocs.txt from:0x02067554 kind:load
 * to:0x02101798).
 * No outgoing relocs in this span (plain text, not pointers) -- relocs.txt
 * cross-checked over 0x02101798-0x021017d0.
 * Not const: ground truth section is .data (delinks.txt); matches this
 * wave's canonical non-const char[] convention (gOv008_CardPicturePathFormat.c).
 */
char gGsReportNoChallengeError[56] = "No challenge value was received from the master server.";
