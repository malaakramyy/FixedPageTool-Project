#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "page.h"

/* Print a clear message for an error code, then return the code */
int report(int code, unsigned int id) {
    if (code == ERR_FILE)     fprintf(stderr, "Error: cannot open or write the file\n");
    if (code == ERR_PAGE)     fprintf(stderr, "Error: page %u does not exist in the file\n", id);
    if (code == ERR_CORRUPT)  fprintf(stderr, "Error: page %u is corrupted (or was never written)\n", id);
    if (code == ERR_TOO_LONG) fprintf(stderr, "Error: text is longer than %d bytes\n", PAYLOAD_SIZE);
    return code;
}

/* Read a page and check it. Returns OK or an error code */
int load(const char *file, unsigned int id, Page *p) {
    int code = read_page(file, id, p);
    if (code != OK) return code;
    return verify_page(p, id);
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s write|read|verify <file> <page_id> [text]\n", argv[0]);
        return 1;
    }
    char *cmd = argv[1];                           /* command name */
    char *file = argv[2];                          /* file name */
    char *end;
    long id = strtol(argv[3], &end, 10);           /* convert page id text to a number */
    if (end == argv[3] || *end != '\0' || id < 0 || id > MAX_PAGES) {
        fprintf(stderr, "Error: page id must be a number from 0 to %d\n", MAX_PAGES);
        return 1;
    }

    Page p;
    int code;
    if (strcmp(cmd, "write") == 0) {
        if (argc < 5) {
            fprintf(stderr, "Error: write needs some text\n");
            return 1;
        }
        code = write_page(file, id, argv[4]);
        if (code == OK) printf("Page %ld written (%zu bytes)\n", id, strlen(argv[4]));
    } else if (strcmp(cmd, "read") == 0) {
        code = load(file, id, &p);
        if (code == OK) printf("Page %ld (%u bytes): %.*s\n", id, p.length, (int)p.length, p.payload);
    } else if (strcmp(cmd, "verify") == 0) {
        code = load(file, id, &p);
        if (code == OK) printf("Page %ld is OK (checksum %u)\n", id, p.checksum);
    } else {
        fprintf(stderr, "Error: unknown command '%s'\n", cmd);
        return 1;
    }
    return report(code, id);
}
