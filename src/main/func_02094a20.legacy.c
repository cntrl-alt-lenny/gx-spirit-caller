typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

u32 func_02094a20(const u8 *startp, const u8 *nextp, u32 remainSize, u16 *offset)
{
    const u8 *searchp;
    const u8 *headp;
    const u8 *searchHeadp;
    u16 maxOffset;
    u8 maxLength = 2;
    u8 tmpLength;

    if (remainSize < 3) {
        return 0;
    }
    searchp = nextp - 0x1000;
    if (searchp < startp) {
        searchp = startp;
    }
    while (nextp - searchp >= 2) {
        headp = nextp;
        while (headp[0] != searchp[0] || headp[1] != searchp[1] || headp[2] != searchp[2]) {
            searchp++;
            if (nextp - searchp < 2) {
                goto search_end;
            }
        }
        tmpLength = 3;
        searchHeadp = searchp + 3;
        headp += 3;
        while ((u32)(headp - nextp) < remainSize && *headp == *searchHeadp) {
            tmpLength++;
            headp++;
            searchHeadp++;
            if (tmpLength == 18) {
                break;
            }
        }
        if (tmpLength > maxLength) {
            maxOffset = (u16)(nextp - searchp);
            maxLength = tmpLength;
            if (tmpLength == 18) {
                break;
            }
        }
        searchp++;
    }
search_end:
    if (maxLength < 3) {
        return 0;
    }
    *offset = maxOffset;
    return maxLength;
}
