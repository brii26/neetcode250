class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        // use dynamic programming a vector array as much as amount, which auxulary space will be O(N)
        // now there will be a loop inside from i = 0 to amount, 
        // the idea will be, if number == index, then initialize
        // if index -number >= 1 and is not -1, then assign min_temp = dp[i-index] + 1
        // do through an inner loop until ofund the least then assign else just leave it -1
        // then we're justgonna return the dp[amount]

        // crate the vector
        vector<int> dp(amount+1,-1);
        dp[0] = 0;

        for(int i = 1 ;i <= amount; i++) {
            for (int coin: coins) {
                // if it equals
                if (coin == i ){
                    dp[i] = 1; // that means only 1 coin required
                } 
                if (i-coin >= 1 && dp[i-coin] != -1) {
                    if (dp[i] == -1) 
                        dp[i] = dp[i-coin]+1;
                    else {
                        dp[i] = min(dp[i],dp[i-coin]+1);
                    }
                }
            }
        }

        return dp[amount];
    }
};
