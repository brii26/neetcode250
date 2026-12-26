class Solution {
public:
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        // if i cannot muate the input
        int row = obstacleGrid.size();
        int col = obstacleGrid[0].size();
        vector<vector<int>> dp (row,vector<int>(col,0));

        for (int r = 0 ; r < row ; r++) {
            for (int c = 0 ; c < col ; c++) {
                // if it only can move down and right, were gonna check lfeft and up
                // if current loop is at the top and most left
                if (obstacleGrid[r][c]==1) continue;
                if (r == 0 && c == 0) {
                    dp[r][c] = 1;
                }
                else if (r == 0) {
                    dp[r][c] += dp[r][c-1];
                } else if (c == 0) {
                    dp[r][c] += dp[r-1][c];
                } else {
                    dp[r][c] += dp[r-1][c] + dp[r][c-1];
                }
            }
        }

        for (auto row : dp) {
            for (auto col : row) {
                cout<<col<<" ";
            }
            cout<<endl;
        }

        return dp[row-1][col-1];
    }
};