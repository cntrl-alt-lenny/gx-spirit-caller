/* GsReport_AppendInt: format into a local via sprintf(buf, &fmt, a1), then
 * GsReport_AppendString(a0, buf). */
#include <runtime/stdio.h>

extern char data_021016b4[];
extern void GsReport_AppendString(int, void *);
void GsReport_AppendInt(int a0, int a1){
    char local[24];
    sprintf(local, data_021016b4, a1);
    GsReport_AppendString(a0, local);
}
