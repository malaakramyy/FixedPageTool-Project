# FixedPageTool (Project 61: Fixed-Size Page I/O Tool)

A tool that treats a file as an array of equal-sized pages (4096 bytes).
Each page has a header (page id, length, checksum) and a payload (the data).
The checksum detects corrupted pages. Two adaptive page-replacement policies
(Working Set and PFF) are included as extra features, plus a dark GUI.

## Files
- page.h   : page size, error codes, Page struct
- pageio.c : checksum, write_page, read_page, verify_page
- main.c   : command line tool (write / read / verify)
- policy.c : Working Set and PFF simulation
- gui.py   : dark Tkinter GUI that runs the C programs
- test.sh  : automatic tests (normal, edge, error cases)
  

## Prerequisites
Linux or WSL (Ubuntu) with: gcc, python3, python3-tk


## Build
    gcc -Wall -o pageio main.c pageio.c
    gcc -Wall -o policy policy.c
    

## Run (command line)
    ./pageio write data.bin 0 "hello"
    ./pageio read data.bin 0
    ./pageio verify data.bin 0
    ./policy ws 3 1 2 3 1 2 4 1 2 5     # Working Set, window = 3
    ./policy pff 1 2 3 1 2 4 1 2 5      # PFF
    

## Run (GUI)
    python3 gui.py
(build the C programs first)


## Tests
    bash test.sh
It builds the programs, runs all tests and prints PASS / FAIL for each one.


## Exit codes
0 = OK, 1 = bad usage or file error, 2 = page not in file,
3 = corrupted page, 4 = text too long.


## Known limitations
- Policies are simulations on a list of page numbers (not connected to the file).
- Page ids are limited to 0..100000. Text is limited to 4084 bytes per page.
- The GUI needs a display (WSLg on Windows 11, or any Linux desktop).
- 
-
-
