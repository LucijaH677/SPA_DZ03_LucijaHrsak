#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include "dijkstra.h"
using namespace std;



const int ROWS = 20;
const int COLS = 40;

// Up, Down, Left, Right
int dr[] = { -1, 1, 0, 0 };
int dc[] = { 0, 0,-1, 1 };

vector<pair<int, int>> dijkstra(int grid[ROWS][COLS], pair<int, int> src, pair<int, int> dest) {

    // dist[r][c] = shortest distance from src to (r,c)
    vector<vector<int>> dist(ROWS, vector<int>(COLS, INT_MAX));

    // parent[r][c] = which cell we came from
    vector<vector<pair<int, int>>> parent(ROWS, vector<pair<int, int>>(COLS, { -1,-1 }));

    // Min-heap: (distance, row, col)
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;

    dist[src.first][src.second] = 0;
    pq.emplace(0, src.first, src.second);

    while (!pq.empty()) {
        auto [d, r, c] = pq.top(); pq.pop();

        // Skip if outdated
        if (d > dist[r][c]) continue;

        // Stop early if we reached destination
        if (r == dest.first && c == dest.second) break;

        // Explore 4 neighbors
        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            // Check bounds
            if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS) continue;

            int weight = 1; // all cells cost 1
            if (dist[r][c] + weight < dist[nr][nc]) {
                dist[nr][nc] = dist[r][c] + weight;
                parent[nr][nc] = { r, c };
                pq.emplace(dist[nr][nc], nr, nc);
            }
        }
    }

    // Reconstruct path by backtracking from dest to src
    vector<pair<int, int>> path;
    pair<int, int> cur = dest;

    while (cur != src) {
        path.push_back(cur);
        cur = parent[cur.first][cur.second];
    }
    path.push_back(src);
    reverse(path.begin(), path.end());

    return path;
}