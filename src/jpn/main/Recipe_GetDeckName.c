/* Recipe_GetDeckName: u16-table lookup + tail-call. Sibling of Recipe_GetDeckFile
 * with a different callee target (Deck_GetName vs Deck_GetFile).
 */

extern char *Deck_GetName(int i);
extern unsigned short data_020b4938[];

char *Recipe_GetDeckName(int i) {
    return Deck_GetName(data_020b4938[i]);
}
