#include "cactus.h"

// Demonstrates the calls for sample1; it is not a general solution.
void solve(int n, int id) {
    (void)n;
    (void)id;
    query(0, {{1, 3}});       // Query 1 returns 1.
    query(1, {{2, 4}});       // Query 2 returns 1.
    query(1, {{1, 4}});       // Query 3 returns 0.
    answer({{1, 2}, {2, 3}, {2, 4}});
}
