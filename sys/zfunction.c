long zfunction(long param) {
    param = param & (0xFFFFF00F);
    param = param << 8;
    param = param | (0x000000FF);
    return param;
}