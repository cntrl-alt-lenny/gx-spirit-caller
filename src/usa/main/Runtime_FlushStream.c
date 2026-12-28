#include "../game/standard_file.h"

extern int Runtime_FlushAllStreams(void);
extern int __flush_buffer(StandardFile *stream, unsigned int *out);
int Runtime_FlushStream(StandardFile *p) {
    if (p == 0) return Runtime_FlushAllStreams();
    if (p->error != 0 || p->kind == 0) return -1;
    if (p->access == 1) return 0;
    if (p->action >= 3) p->action = 2;
    if (p->action == 2) p->available = 0;
    if (p->action != 1) {
        p->action = 0;
        return 0;
    }
    if (__flush_buffer(p, 0) != 0) {
        p->error = 1;
        p->available = 0;
        return -1;
    }
    p->action = 0;
    p->offset = 0;
    p->available = 0;
    return 0;
}
