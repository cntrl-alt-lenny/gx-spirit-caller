#include "../game/buddy_service.h"

extern int Gpi_IsValidDate(int day, int month, int year);

extern char gGpiValidDateAssertText[];
extern char gGpiInfoFileName[];
extern char gGpiInvalidDateErrorText[];

/* The service sends a date as one number: day, month (one byte each) and year. */
int Gpi_UnpackDate(GpConnection **connection, int date, int *dayOut, int *monthOut,
                   int *yearOut) {
    int day = (date >> 24) & 0xff;
    int month = (date >> 16) & 0xff;
    int year = date & 0xffff;

    if (Gpi_IsValidDate(day, month, year) == 0) {
        Assert_Fail(gGpiValidDateAssertText, gGpiInfoFileName, 0, 0xb7);
    }

    if (Gpi_IsValidDate(day, month, year) == 0) {
        Gpi_SetErrorString(connection, gGpiInvalidDateErrorText);
        return GP_INVALID_CALL;
    }

    *dayOut = day;
    *monthOut = month;
    *yearOut = year;
    return GP_NO_ERROR;
}
