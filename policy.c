#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXF 8          /* maximum frames for PFF */
#define MAXREFS 100     /* maximum number of page references */
#define INTERVAL 5      /* PFF checks the fault rate every 5 references */

/* Is page p inside arr[0..n-1]? */
int contains(int arr[], int n, int p) {
    for (int i = 0; i < n; i++)
        if (arr[i] == p) return 1;
    return 0;
}

/* Remove the oldest page (index 0) by shifting the others left */
void remove_oldest(int mem[], int *used) {
    for (int i = 1; i < *used; i++) mem[i - 1] = mem[i];
    (*used)--;
}

/* Working Set: a page is a HIT if it was used in the last w references */
void working_set(int refs[], int n, int w) {
    int faults = 0;
    for (int t = 0; t < n; t++) {
        int start = t - w;                         /* start of the window before now */
        if (start < 0) start = 0;
        int hit = contains(refs + start, t - start, refs[t]);
        if (!hit) faults++;

        int s = t - w + 1;                         /* window including the current ref */
        if (s < 0) s = 0;
        int size = 0;                              /* working set size = distinct pages */
        for (int i = s; i <= t; i++)
            if (!contains(refs + s, i - s, refs[i])) size++;

        printf("ref=%d %s  working_set_size=%d\n", refs[t], hit ? "HIT  " : "FAULT", size);
    }
    printf("TOTAL page faults = %d out of %d references\n", faults, n);
}

/* PFF: many faults -> give more frames, few faults -> take frames away */
void pff(int refs[], int n) {
    int mem[MAXF];                                 /* pages in memory, oldest first */
    int used = 0, frames = 3;                      /* start with 3 frames */
    int faults = 0, interval_faults = 0;

    for (int t = 0; t < n; t++) {
        int hit = contains(mem, used, refs[t]);
        if (!hit) {
            faults++;
            interval_faults++;
            if (used == frames) remove_oldest(mem, &used);   /* memory full: make room */
            mem[used++] = refs[t];                           /* load the new page */
        }
        printf("ref=%d %s  frames=%d\n", refs[t], hit ? "HIT  " : "FAULT", frames);

        if ((t + 1) % INTERVAL == 0) {                       /* end of an interval */
            if (interval_faults >= 3 && frames < MAXF) frames++;      /* too many faults */
            else if (interval_faults <= 1 && frames > 1) frames--;    /* very few faults */
            while (used > frames) remove_oldest(mem, &used);          /* shrink memory */
            printf("-- %d faults in last %d refs -> frames now %d\n", interval_faults, INTERVAL, frames);
            interval_faults = 0;
        }
    }
    printf("TOTAL page faults = %d out of %d references\n", faults, n);
}

/* Convert text to a non-negative number. Returns 1 if valid */
int to_int(const char *s, int *out) {
    char *end;
    long v = strtol(s, &end, 10);
    if (end == s || *end != '\0' || v < 0 || v > 100000) return 0;
    *out = (int)v;
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s ws <window> <pages...>  OR  %s pff <pages...>\n", argv[0], argv[0]);
        return 1;
    }
    int start = 2, w = 0;                          /* start = index of first page in argv */
    int use_ws = strcmp(argv[1], "ws") == 0;
    if (use_ws) {
        if (argc < 4 || !to_int(argv[2], &w) || w < 1) {
            fprintf(stderr, "Error: window must be a number >= 1, followed by pages\n");
            return 1;
        }
        start = 3;
    } else if (strcmp(argv[1], "pff") != 0) {
        fprintf(stderr, "Error: unknown policy '%s' (use ws or pff)\n", argv[1]);
        return 1;
    }
    if (argc - start > MAXREFS) {
        fprintf(stderr, "Error: at most %d page references\n", MAXREFS);
        return 1;
    }

    int refs[MAXREFS], n = 0;
    for (int i = start; i < argc; i++) {           /* read the reference string */
        if (!to_int(argv[i], &refs[n])) {
            fprintf(stderr, "Error: '%s' is not a valid page number\n", argv[i]);
            return 1;
        }
        n++;
    }

    if (use_ws) working_set(refs, n, w);
    else pff(refs, n);
    return 0;
}if (use_ws) working_set(refs, n, w);
    else pff(refs, n);
    return 0;
