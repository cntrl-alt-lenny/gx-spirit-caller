#include "../game/standard_file.h"
extern StandardFile gStandardInput[];
extern int Runtime_FlushStream(StandardFile *p);
static inline StandardFile *next_entry(int *i) {
    if (*i < 3) {
        return &gStandardInput[(*i)++];
    } else {
        return 0;
    }
}
int Runtime_FlushAllStreams(void) {
    StandardFile *p = gStandardInput;
    int result = 0;
    int i = 1;
    do {
        if (p->kind != 0) {
            if (Runtime_FlushStream(p) != 0)
                result = -1;
        }
        p = next_entry(&i);
    } while (p != 0);
    return result;
}

