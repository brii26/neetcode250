class Solution {
public:
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        // if i cannot muate the input
        int row = obstacleGrid.size();
        int col = obstacleGrid[0].size();
        vector<int> dp (col,0);

        for (int r = 0 ; r < row ; r++) {
            for (int c = 0 ; c < col ; c++) {
                // if it only can move down and right, were gonna check lfeft and up
                // if current loop is at the top and most left
                if (obstacleGrid[r][c]==1) {
                    dp[c] = 0;
                } else if (r == 0 && c == 0) {
                    dp[c] = 1;
                } else if (c > 0){
                    dp[c] += dp[c-1];
                }
            }
            for (int col: dp) {
                cout<<col<<" ";
            }
            cout<<endl;
        }
        return dp[col-1];
    }
};