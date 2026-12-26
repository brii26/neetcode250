class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int max_profit = 0;

        int n = prices.size();
        for (int i = 0 ; i < n ; i++){
            if (i+1 < n && prices[i+1] > prices[i]) {
                int val = prices[i+1] - prices[i];
                max_profit += val;
            }
        }

        return max_profit;
    }
};