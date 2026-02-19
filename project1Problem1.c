// project1Problem1.c

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc, char *argv[]) {

    // make sure the user actually gave us a file to open
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // open the file -- "rb" means read in binary so nothing gets skipped
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error: Cannot open file '%s'\n", argv[1]);
        return 1;
    }

    unsigned char buffer[16];   // xxd shows 16 bytes per line
    int bytesRead;              // how many bytes we actually got from fread
    long offset = 0;            // tracks where we are in the file

    // keep reading 16 bytes at a time until we hit the end of the file
    while ((bytesRead = fread(buffer, 1, 16, fp)) > 0) {
        // print the current position 8-digit hex number
        printf("%08lx: ", offset);

        // print each byte as hex for xxd's format
        for (int i = 0; i < 16; i++) {
            if (i < bytesRead) {
                printf("%02x", buffer[i]);
            } else {
                // last line might have fewer than 16 bytes
                printf("  ");
            }
            if (i % 2 == 1) {
                printf(" ");
            }
        }

        // gap between the hex section and the text section on the right
        printf(" ");

        // print the text version -- if a character can't be displayed, use a dot
        for (int i = 0; i < bytesRead; i++) {
            if (isprint(buffer[i])) {
                printf("%c", buffer[i]);
            } else {
                printf(".");
            }
        }

        printf("\n");
        offset += bytesRead;
    }

    //close file
    fclose(fp);

    return 0;
}