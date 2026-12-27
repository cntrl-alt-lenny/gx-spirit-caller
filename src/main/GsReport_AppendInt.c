/* GsReport_AppendInt: format into a local via sprintf(buf, &fmt, a1), then
 * GsReport_AppendString(a0, buf). */
#include <runtime/stdio.h>

extern char data_02101794[];
extern void GsReport_AppendString(int, void *);
void GsReport_AppendInt(int a0, int a1){
    char local[24];
    sprintf(local, data_02101794, a1);
    GsReport_AppendString(a0, local);
}
