#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int hexval(char c) {
    if ('0' <= c && c <= '9') return c - '0';
    if ('a' <= c && c <= 'f') return c - 'a' + 10;
    if ('A' <= c && c <= 'F') return c - 'A' + 10;
    return -1;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s \"\\x31\\xc0...\"\n", argv[0]);
        return 1;
    }

    char *s = argv[1];
    unsigned char bytes[1024];
    int count = 0;

    // Parse \xNN formátum
    for (int i = 0; s[i]; ) {
        if (s[i] == '\\' && s[i+1] == 'x') {
            int hi = hexval(s[i+2]);
            int lo = hexval(s[i+3]);
            if (hi >= 0 && lo >= 0) {
                bytes[count++] = (hi << 4) | lo;
                i += 4;
                continue;
            }
        }
        i++;
    }

    // Kiírás
    for (int i = 0; i < count; i++) {
        if (isprint(bytes[i]))
            printf("%c", bytes[i]);
        else
            printf("\\x%02x", bytes[i]);
    }

    printf("\n");
    return 0;
}