#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int rows = static_cast<int>(heights.size());
        int cols = static_cast<int>(heights[0].size());

        // dist[r][c] = minimum effort required to reach (r, c) from (0, 0)
        vector<vector<int>> dist(rows, vector<int>(cols, INT_MAX));
        dist[0][0] = 0;

        // Min-heap storing {effort, {row, col}}
        using State = pair<int, pair<int, int>>;
        priority_queue<State, vector<State>, greater<State>> pq;
        pq.push({0, {0, 0}});

        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        while (!pq.empty()) {
            auto [effort, pos] = pq.top();
            pq.pop();

            int r = pos.first;
            int c = pos.second;

            // Skip outdated entries
            if (effort > dist[r][c]) continue;

            // Reached destination with minimum effort
            if (r == rows - 1 && c == cols - 1) return effort;

            for (const auto& d : dirs) {
                int nr = r + d[0];
                int nc = c + d[1];

                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                    int stepDiff = abs(heights[nr][nc] - heights[r][c]);
                    int nextEffort = max(effort, stepDiff);

                    if (nextEffort < dist[nr][nc]) {
                        dist[nr][nc] = nextEffort;
                        pq.push({nextEffort, {nr, nc}});
                    }
                }
            }
        }

        return 0;
    }
};