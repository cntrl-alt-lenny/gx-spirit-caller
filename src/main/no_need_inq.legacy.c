/* no_need_inq: if !get_targetip() return 1, else return inq_arpcache().
 * Legacy 1.2/sp2p3. */
extern int get_targetip(void);
extern int inq_arpcache(void);
int no_need_inq(void){
    if (!get_targetip()) return 1;
    return inq_arpcache();
}
