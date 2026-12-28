/* Code-pointer slot.
 *
 * gDgtHash2BlockFunc holds a 4-byte pointer to Dgt_ProcessHash2Blocks (an arm-
 * mode function). Same recipe shape as the data-pointer slots,
 * with `extern char func_X;` substituted for the function
 * forward-declaration — mwldarm doesn't enforce function-vs-
 * data type agreement across TUs as long as the symbol resolves.
 * Per brief 121, thumb-mode targets would need `+1` on the
 * address; this target is ARM (per the kind:function(arm,...)
 * entry in symbols.txt), so no offset adjustment is required.
 */

extern char Dgt_ProcessHash2Blocks;

void *gDgtHash2BlockFunc = &Dgt_ProcessHash2Blocks;
