/* GsReport_ReportStateChange — guarded subtract + conditional store.
 * null-default singleton; guard on +0xbc; bl returns a tick value in
 * r0; sub r0,r0,[+0xac]; cmp against 0x2710; movcc/strcc sets +0xb4=1
 * and early-returns, else calls GsReport_SendServerReport(m,1) and clears +0xb4.
 */
typedef struct Mgr Mgr;
struct Mgr {
    char _pad_00[0xac];
    int  field_ac;     /* +0xac  baseline */
    char _pad_b0[0xb4 - 0xb0];
    int  field_b4;     /* +0xb4  flag */
    char _pad_b8[0xbc - 0xb8];
    int  field_bc;     /* +0xbc  guard */
};

extern Mgr *data_021015e0;
extern int  Gs_GetMilliseconds(void);
extern void GsReport_SendServerReport(Mgr *m, int mode);

void GsReport_ReportStateChange(Mgr *m) {
    unsigned int elapsed;

    if (m == 0) m = data_021015e0;
    if (m->field_bc == 0) return;

    elapsed = (unsigned int)(Gs_GetMilliseconds() - m->field_ac);
    if (elapsed < 0x2710) {
        m->field_b4 = 1;
        return;
    }
    GsReport_SendServerReport(m, 1);
    m->field_b4 = 0;
}
