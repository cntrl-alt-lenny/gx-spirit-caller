int parse_time(unsigned char *digits, int kind) {
    unsigned int firstPair;
    int secondPair, month, day;
    int year;

    firstPair = digits[0] * 10 + digits[1] - 0x210;
    digits += 2;

    if (kind == 23) {
        if (firstPair < 50) {
            year = firstPair + 2000;
        } else {
            year = firstPair + 1900;
        }
    } else {
        secondPair = digits[0] * 10 + digits[1] - 0x210;
        digits += 2;
        year = firstPair * 100 + secondPair;
    }

    {
        int yearAndMonth;
        month = digits[0] * 10 + digits[1] - 0x210;
        yearAndMonth = (year << 16) + (month << 8);
        day = digits[2] * 10 + digits[3] - 0x210;
        return yearAndMonth + day;
    }
}
