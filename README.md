# Coin Change: Dynamic Programming and Backtracking

A C++ console program that finds the fewest coins for a target amount in two ways, then prints the coins used and the number of operations for each. University team project.

- **Dynamic programming:** work grows with `amount x number of coin types`
- **Backtracking:** tries combinations and stops a branch once it cannot beat the best answer; it slows down quickly as the amount grows

## Run

```bash
g++ -O2 -o coin_change coin_change.cpp
./coin_change
```
