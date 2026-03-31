#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int m, n;
vector<vector<int>> grid;
vector<vector<bool>> visited;

// DFS to explore all connected water cells and sum up fish count
int dfs(int row, int col) {
    // Out of bounds check
    if (row < 0 || row >= m || col < 0 || col >= n) {
        return 0;
    }

    // If this is land (0) or already visited, return 0
    if (grid[row][col] == 0 || visited[row][col]) {
        return 0;
    }

    // Mark as visited
    visited[row][col] = true;

    // Collect fish from current cell
    int fishCount = grid[row][col];

    // Explore 4 adjacent cells (up, down, left, right)
    fishCount += dfs(row - 1, col); // up
    fishCount += dfs(row + 1, col); // down
    fishCount += dfs(row, col - 1); // left
    fishCount += dfs(row, col + 1); // right

    return fishCount;
}

int main() {
    cin >> m >> n;

    grid.resize(m, vector<int>(n));
    visited.resize(m, vector<bool>(n, false));

    // Read the grid
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }

    int maxFish = 0;

    // Try starting from each water cell
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            // If this is a water cell and not visited yet
            if (grid[i][j] > 0 && !visited[i][j]) {
                int fishCount = dfs(i, j);
                maxFish = max(maxFish, fishCount);
            }
        }
    }

    cout << maxFish << endl;

    return 0;
}
