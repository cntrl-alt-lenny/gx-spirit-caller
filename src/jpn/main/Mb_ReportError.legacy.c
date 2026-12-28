/* Mb_ReportError: tells the child event callback MB_CHILD_ERROR (13) and the error's number. */
extern void Mb_NotifyChildEvent(int child, int state, void *data);
void Mb_ReportError(int child, int error) {
    unsigned short number = (unsigned short)error;
    Mb_NotifyChildEvent(child, 13, &number);
}
