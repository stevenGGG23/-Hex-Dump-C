# Hex Dump Programs

Two C programs that mimic what `xxd` does in Linux — one prints hex, one prints binary.

---

## Files
- `project1Problem1.c` — hex version (like `xxd`)
- `project1Problem2.c` — binary version (like `xxd -b`)

---

## Problem 1 — Hex

Reads a file and prints everything out in hex, 16 bytes per line. Unprintable characters like newlines show up as a dot on the right side.

### Compile
```bash
gcc project1Problem1.c -o project1Problem1
```

### Run
```bash
./project1Problem1 test.txt
```

### Check it's correct
```bash
xxd test.txt > expected.txt
./project1Problem1 test.txt > actual.txt
diff expected.txt actual.txt
```
Nothing printed = perfect match.

---

## Problem 2 — Binary

Same idea but prints each byte as 8 bits (ones and zeros), 6 bytes per line.

### Compile
```bash
gcc project1Problem2.c -o project1Problem2
```

### Run
```bash
./project1Problem2 test.txt
```

### Check it's correct
```bash
xxd -b test.txt > expected2.txt
./project1Problem2 test.txt > actual2.txt
diff expected2.txt actual2.txt
```
Nothing printed = perfect match.

---

## Notes
- Both programs take the filename as a command-line argument
- `isprint()` is used to figure out which characters are printable
- Tested on MTSU JupyterHub
