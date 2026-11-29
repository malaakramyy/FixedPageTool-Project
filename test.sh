#!/bin/bash
# Build both programs first
gcc -Wall -o pageio main.c pageio.c || exit 1
gcc -Wall -o policy policy.c || exit 1
rm -f test.bin

pass=0
fail=0

# check <test name> <expected exit code> <command...>
check() {
    name="$1"; expected="$2"; shift 2
    "$@" > /dev/null 2>&1
    if [ $? -eq "$expected" ]; then echo "PASS: $name"; pass=$((pass+1))
    else echo "FAIL: $name"; fail=$((fail+1)); fi
}

# check_text <test name> <text that must appear> <command...>
check_text() {
    name="$1"; word="$2"; shift 2
    if "$@" 2>&1 | grep -q "$word"; then echo "PASS: $name"; pass=$((pass+1))
    else echo "FAIL: $name"; fail=$((fail+1)); fi
}

echo "--- Normal cases ---"
check      "write page 0"            0 ./pageio write test.bin 0 "hello"
check      "write page 2"            0 ./pageio write test.bin 2 "world"
check_text "read page 0 gives hello" "hello" ./pageio read test.bin 0
check      "verify page 2"           0 ./pageio verify test.bin 2
./pageio write test.bin 0 "new text" > /dev/null
check_text "overwrite page 0"        "new text" ./pageio read test.bin 0

echo "--- Edge cases ---"
check "page 1 was never written"     3 ./pageio verify test.bin 1
check "page beyond end of file"      2 ./pageio read test.bin 10
check "text of exactly 4084 bytes"   0 ./pageio write test.bin 3 "$(head -c 4084 /dev/zero | tr '\0' 'a')"
check "text of 5000 bytes is rejected" 4 ./pageio write test.bin 4 "$(head -c 5000 /dev/zero | tr '\0' 'a')"

echo "--- Error cases ---"
check "file does not exist"          1 ./pageio read nofile.bin 0
check "page id is not a number"      1 ./pageio read test.bin abc
check "page id is negative"          1 ./pageio read test.bin -1
check "unknown command"              1 ./pageio delete test.bin 0
check "missing arguments"            1 ./pageio
check "write without text"           1 ./pageio write test.bin 0

echo "--- Corruption ---"
# change one byte of the payload of page 0 (byte 12 = first payload byte)
printf 'X' | dd of=test.bin bs=1 seek=12 conv=notrunc 2> /dev/null
check "corrupted page is detected"   3 ./pageio verify test.bin 0
check "other pages are still fine"   0 ./pageio verify test.bin 2

echo "--- Policies ---"
check_text "working set total"       "TOTAL page faults = 3" ./policy ws 3 1 2 3 1 2 3
check      "pff runs"                0 ./policy pff 1 2 3 4 5 6 7 8 9 10
check      "ws window 0 rejected"    1 ./policy ws 0 1 2
check      "bad page number"         1 ./policy pff a b
check      "unknown policy"          1 ./policy lru 1 2

echo
echo "Passed: $pass   Failed: $fail"
rm -f test.bin
[ "$fail" -eq 0 ]
[ "$fail" -eq 0 ][ "$fail" -eq 0 ][ "$fail" -eq 0 ][ "$fail" -eq 0 ][ "$fail" -eq 0 ]
[ "$fail" -eq 0 ][ "$fail" -eq 0 ][ "$fail" -eq 0 ][ "$fail" -eq 0 ][ "$fail" -eq 0 ]
