extern int DwcMatch_CheckReportingResult(int result);

/* A GsReportErrorCallback. */
void DwcMatch_OnReportError(int error, char *message, void *user) {
    DwcMatch_CheckReportingResult(error);
}
