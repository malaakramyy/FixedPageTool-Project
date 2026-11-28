#include <stdio.h>
#include <string.h>
#include "page.h"

/* Simple checksum (djb2): mixes every byte into one number */
unsigned int checksum(const char *data, unsigned int len) {
    unsigned int sum = 5381;                       /* starting value */
    for (unsigned int i = 0; i < len; i++)
        sum = sum * 33 + (unsigned char)data[i];   /* add each byte */
    return sum;
}

/* Write text into page number 'id' of the file */
int write_page(const char *filename, unsigned int id, const char *text) {
    Page p;
    if (strlen(text) > PAYLOAD_SIZE) return ERR_TOO_LONG;

    memset(&p, 0, sizeof(p));                      /* clear the page (all zeros) */
    p.page_id = id;                                /* fill the header */
    p.length = strlen(text);
    memcpy(p.payload, text, p.length);             /* copy the text into the payload */
    p.checksum = checksum(p.payload, p.length);

    FILE *f = fopen(filename, "r+b");              /* open existing file for read/write */
    if (f == NULL) f = fopen(filename, "w+b");     /* not found: create a new file */
    if (f == NULL) return ERR_FILE;

    fseek(f, (long)id * PAGE_SIZE, SEEK_SET);      /* jump to the start of the page */
    int ok = fwrite(&p, sizeof(p), 1, f);          /* write the whole page at once */
    fclose(f);
    return ok == 1 ? OK : ERR_FILE;
}

/* Read page number 'id' from the file into p */
int read_page(const char *filename, unsigned int id, Page *p) {
    FILE *f = fopen(filename, "rb");               /* open for reading only */
    if (f == NULL) return ERR_FILE;

    fseek(f, (long)id * PAGE_SIZE, SEEK_SET);      /* jump to the page */
    int got = fread(p, sizeof(*p), 1, f);          /* read one whole page */
    fclose(f);
    return got == 1 ? OK : ERR_PAGE;               /* not enough bytes = page not in file */
}

/* Check that the page is healthy */
int verify_page(const Page *p, unsigned int id) {
    if (p->page_id != id) return ERR_CORRUPT;                  /* wrong id in header */
    if (p->length > PAYLOAD_SIZE) return ERR_CORRUPT;          /* impossible length */
    if (checksum(p->payload, p->length) != p->checksum)        /* data was changed */
        return ERR_CORRUPT;
    return OK;
}
