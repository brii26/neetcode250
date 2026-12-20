class Solution {
public:
    int rob(vector<int>& nums) {
        int sum1 = 0;
        int sum2 = 0;
        
        int n = nums.size();
        for (int i = 0 ; i < n ; i++) {
            if (i < 2) continue;

            // sum 2 back
            else if (i == 2) {
                nums[i] += nums[i-2];
            }
            // sum 3 back
            else {
                nums[i] += max(nums[i-3],nums[i-2]);
            }
        }
        if (nums.size()==1) return nums[n-1];
        return max(nums[n-1],nums[n-2]);
    }
};
