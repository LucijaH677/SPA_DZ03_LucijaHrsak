#include "dijkstra.h"
#include <queue>
#include <climits>

const int ROWS = 20;
const int COLS = 40;

int dr[] = { -1, 1, 0, 0 };
int dc[] = { 0, 0,-1, 1 };

vector<pair<int, int>> dijkstra(int grid[ROWS][COLS], pair<int, int> src, pair<int, int> dest) {

    vector<vector<int>> dist(ROWS, vector<int>(COLS, INT_MAX));
    vector<vector<pair<int, int>>> parent(ROWS, vector<pair<int, int>>(COLS, { -1,-1 }));

    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;

    dist[src.first][src.second] = 0;
    pq.emplace(0, src.first, src.second);

    while (!pq.empty()) {
        auto [d, r, c] = pq.top(); pq.pop();

        if (d > dist[r][c]) continue;
        if (r == dest.first && c == dest.second) break;

        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS) continue;

            // Skip walls (grid value 1 = wall)
            if (grid[nr][nc] == 1) continue;

            if (dist[r][c] + 1 < dist[nr][nc]) {
                dist[nr][nc] = dist[r][c] + 1;
                parent[nr][nc] = { r, c };
                pq.emplace(dist[nr][nc], nr, nc);
            }
        }
    }

    // Reconstruct path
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