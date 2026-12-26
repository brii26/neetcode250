class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        // can only move down or right that means check up and left
        int row = grid.size();
        int col = grid[0].size();

        // assume cannot mutate input, then make a deep copy
        vector<vector<int>> dp(row, vector<int>(col,0));

        for (int r = 0 ; r < row; r++) {
            for (int c = 0; c < col ; c++) {
                // if most up and left
                if (r == 0 && c == 0) {
                    dp[r][c] = grid[r][c];
                }

                // if most up
                else if (r == 0) {
                    dp[r][c] = grid[r][c] + dp[r][c-1];
                }

                // if most left
                else if (c == 0) {
                    dp[r][c] = grid[r][c] + dp[r-1][c];
                }

                // if not both
                else if (c != 0 && r != 0) {
                    dp[r][c] = grid[r][c] + min(dp[r-1][c],dp[r][c-1]);
                }

                cout<<dp[r][c]<<" , ";
            }
        }

        return dp[row-1][col-1];
    }
};