/* DwcMatch_RequestCancellation: r = DwcMatch_CanCancelMatch(); if !r return 0; DwcMatch_CancelMatch(); return 1.
 * legacy_sp3 tier (1.2/sp4). */
extern int DwcMatch_CanCancelMatch(void);
extern void DwcMatch_CancelMatch(void);
int DwcMatch_RequestCancellation(void){
    int r = DwcMatch_CanCancelMatch();
    if (!r) return 0;
    DwcMatch_CancelMatch();
    return 1;
}
