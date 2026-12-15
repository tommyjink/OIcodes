#ifndef CACTUS_H
#define CACTUS_H
#include <utility>
#include <vector>

void solve(int n, int id);
int query(int p, const std::vector<std::pair<int, int>>& edges);
void answer(const std::vector<std::pair<int, int>>& edges);

#endif
