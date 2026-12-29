/* Mb_ReportError: tells the child event callback MB_CHILD_ERROR (13) and the error's number. */
#include "../game/download_play.h"

void Mb_ReportError(int child, int error) {
    unsigned short number = (unsigned short)error;
    Mb_NotifyChildEvent(child, 13, &number);
}
