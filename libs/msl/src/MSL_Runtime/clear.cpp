extern "C" void *__clear(void *ptr, unsigned long count)
{
    unsigned char *p = (unsigned char *)ptr;

    if (p && count) {
        do {
            *p++ = 0;
        } while (--count);
    }
    return ptr;
}
