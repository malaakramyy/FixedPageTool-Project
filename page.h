#ifndef PAGE_H
#define PAGE_H

#define PAGE_SIZE 4096                 /* every page in the file has this size */
#define HEADER_SIZE 12                 /* page_id + length + checksum = 3 x 4 bytes */
#define PAYLOAD_SIZE (PAGE_SIZE - HEADER_SIZE)
#define MAX_PAGES 100000               /* limit so we never create a huge file */

/* Return codes used by all functions */
#define OK 0
#define ERR_FILE 1                     /* file cannot be opened or written */
#define ERR_PAGE 2                     /* page is outside the file */
#define ERR_CORRUPT 3                  /* header or checksum is wrong */
#define ERR_TOO_LONG 4                 /* text does not fit in one page */

/* One page = header (3 numbers) + payload (the data) */
typedef struct {
    unsigned int page_id;              /* which page this is */
    unsigned int length;               /* how many payload bytes are used */
    unsigned int checksum;             /* number calculated from the payload */
    char payload[PAYLOAD_SIZE];        /* the data itself */
} Page;

unsigned int checksum(const char *data, unsigned int len);
int write_page(const char *filename, unsigned int id, const char *text);
int read_page(const char *filename, unsigned int id, Page *p);
int verify_page(const Page *p, unsigned int id);

#endif
