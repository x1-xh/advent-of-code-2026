# aoc26

my solutions for advent of code 2026, written in c++17.

## layout

| file    | day | what it does                                                        |
| ------- | --- | ------------------------------------------------------------------- |
| `1.cpp` | 1   | counts how often each id appears, multiplies the top and bottom three |
| `2.cpp` | 2   | fulminating farmland: total distance travelled by the waypoint robot |
| `3.cpp` | 3   | foggy forest: counts squares with trees on all four corners, then rotated ones too |
| `4.cpp` | 4   | perilous pier: fewest printer instructions per damaged barcode, then for all of them joined into one |
| `5.cpp` | 5   | rhythmic factory: sum of microwave display values reachable in 3 presses, then any presses up to 4 digits |

each program reads `input.txt` from the current directory and prints the part 1 answer, then the part 2 answer.

## running

```sh
g++ -std=c++17 -o 2 2.cpp
./2
```

swap `2` for `1`, `3`, `4` or `5` to run another day. put your own puzzle input in `input.txt` first.

## notes

- puzzle inputs are not committed, per the advent of code rules.
- code is formatted with `clang-format` using the settings in `.clang-format`.
