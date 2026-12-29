// Exception tables store numbers in one to four bytes. The low bits of the first byte tell the length.

char *__DecodeSignedNumber(char *p, long *number)
{
    long value = *(signed char *)p;
    unsigned char b1, b2, b3;

    if ((value & 1) == 0) {
        *number = value >> 1;
        return p + 1;
    }
    b1 = p[1];
    if ((value & 2) == 0) {
        *number = ((value >> 2) << 8) | b1;
        return p + 2;
    }
    b2 = p[2];
    if ((value & 4) == 0) {
        *number = ((value >> 3) << 16) | (b1 << 8) | b2;
        return p + 3;
    }
    b3 = p[3];
    *number = ((value >> 3) << 24) | (b1 << 16) | (b2 << 8) | b3;
    return p + 4;
}

char *__DecodeUnsignedNumber(char *p, unsigned long *number)
{
    unsigned long value = *(unsigned char *)p;
    unsigned char b1, b2, b3;

    if ((value & 1) == 0) {
        *number = value >> 1;
        return p + 1;
    }
    b1 = p[1];
    if ((value & 2) == 0) {
        *number = ((value >> 2) << 8) | b1;
        return p + 2;
    }
    b2 = p[2];
    if ((value & 4) == 0) {
        *number = ((value >> 3) << 16) | (b1 << 8) | b2;
        return p + 3;
    }
    b3 = p[3];
    *number = ((value >> 3) << 24) | (b1 << 16) | (b2 << 8) | b3;
    return p + 4;
}
