#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
#include <limits.h> // Required to use INT_MAX

#define maxn 805 // Allow extra space for N and M, which can be up to 800
#define maxm 805

int map[maxn][maxm]; 
int dp[maxn][maxm];  // Stores the shortest distance from each point to the nearest water
int n, m;

// Four directions: up, down, left, and right
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

// DFS function: start at (x, y); dist is the distance already traveled
void dfs(int x, int y, int dist) {
    // 1. Boundary check
    if (x < 1 || x > n || y < 1 || y > m) return;
    
    // 2. Pruning: if the current distance is greater than or equal to the known shortest
    // distance for this point, this path is not better, so return immediately
    if (dist >= dp[x][y]) return;
    
    // 3. Update the shortest distance for the current point
    dp[x][y] = dist;
    
    // 4. Continue searching in all four directions
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        dfs(nx, ny, dist + 1);
    }
}

int main() {
    while (scanf("%d %d", &n, &m) != EOF) {
        // Initialize the dp array with a very large value
        for (int i = 0; i <= n + 1; i++) {
            for (int j = 0; j <= m + 1; j++) {
                dp[i][j] = INT_MAX; 
            }
        }

        // Read the map; for water cells (0), set the distance directly to 0
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                scanf("%1d", &map[i][j]);
                if (map[i][j] == 0) {
                    dp[i][j] = 0;
                }
            }
        }

        // Start DFS from each land cell (1) to find the nearest water
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (map[i][j] == 1) {
                    dfs(i, j, 0); // Start at the current point with an initial distance of 0
                                  // (dp stores the distance to water)
                }
            }
        }

        // Print the result
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (j > 1) printf(" ");
                printf("%d", dp[i][j]);
            }
            printf("\n");
        }
    }
    return 0;
}
