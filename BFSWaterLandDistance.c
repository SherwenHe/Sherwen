// This C/C++ preprocessor directive disables warnings or errors for certain
// standard C library functions that Microsoft Visual Studio (MSVC) considers unsafe.
#define _CRT_SECURE_NO_WARNINGS 1 
#include <stdio.h>
#include <limits.h>

#define maxn 805
#define maxm 805

int map[maxn][maxm];
int dp[maxn][maxm];
int n, m;

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

// Simple queue structure for storing coordinates
int queue_x[maxn * maxm];
int queue_y[maxn * maxm];
int head = 0, tail = 0;

void bfs() {
    head = 0; tail = 0;
    
    // Add all water cells (0) to the queue as multiple starting points
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (map[i][j] == 0) {
                queue_x[tail] = i;
                queue_y[tail] = j;
                tail++;
            }
        }
    }

    // BFS propagation
    while (head < tail) {
        int x = queue_x[head];
        int y = queue_y[head];
        head++;

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            // Check the boundaries and whether the neighbor is unvisited (distance is still INT_MAX)
            if (nx >= 1 && nx <= n && ny >= 1 && ny <= m && dp[nx][ny] == INT_MAX) {
                dp[nx][ny] = dp[x][y] + 1; // Update the distance
                queue_x[tail] = nx;        // Add to the queue for the next propagation step
                queue_y[tail] = ny;
                tail++;
            }
        }
    }
}

int main() {
    while (scanf("%d %d", &n, &m) != EOF) {
        for (int i = 0; i <= n + 1; i++) {
            for (int j = 0; j <= m + 1; j++) {
                dp[i][j] = INT_MAX; 
            }
        }

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                scanf("%1d", &map[i][j]);
                if (map[i][j] == 0) {
                    dp[i][j] = 0;
                }
            }
        }

        bfs(); // Call BFS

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
