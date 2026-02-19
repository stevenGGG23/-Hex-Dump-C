//project1Problem2.c

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc, char *argv[]) {

    // Require exactly one filename argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error: Cannot open file '%s'\n", argv[1]);
        return 1;
    }

    unsigned char buffer[6]; // xxd -b prints 6 bytes per line
    int bytesRead;
    long offset = 0;

    while ((bytesRead = fread(buffer, 1, 6, fp)) > 0) {

        // Print byte offset
        printf("%08lx: ", offset);

        // Print binary representation of each byte
        for (int i = 0; i < 6; i++) {

            if (i < bytesRead) {
                for (int bit = 7; bit >= 0; bit--)
                    printf("%d", (buffer[i] >> bit) & 1);
                printf(" ");

            } else {
                // Pad incomplete lines so ASCII column stays aligned
                printf("         "); // 8 bits + 1 space = 9 spaces
            }
        }

        // Extra space before ASCII column to match xxd -b output
        printf(" ");

        // Print ASCII column, unprintable characters shown as '.'
        for (int i = 0; i < bytesRead; i++) {
            printf("%c", isprint(buffer[i]) ? buffer[i] : '.');
        }

        printf("\n");

        offset += bytesRead;
    }

    // Close file
    fclose(fp);
    
    return 0;
}