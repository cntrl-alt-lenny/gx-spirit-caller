/* Dwc_SetMemoryCallbacks: pair setter — write two args to two adjacent-ish globals.
 *
 * mwcc loads BOTH pool refs first, then stores — `&base[expr]` style would
 * fold to one pool. Two separate `&` globals is what produces this.
 */

extern int gDwcAllocFunc;
extern int gDwcFreeFunc;

void Dwc_SetMemoryCallbacks(int a, int b) {
    gDwcAllocFunc = a;
    gDwcFreeFunc = b;
}
