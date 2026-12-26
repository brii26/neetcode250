class Solution {
public:
    bool canJump(vector<int>& nums) {
        int n = nums.size();
        int max_idx = 0;

        for (int i = 0 ; i < n; i++) {
            if (i > max_idx) return false;
            max_idx = max(max_idx, nums[i]+i);
            if (max_idx >= n-1) return true;
        }
        return false;
    }
};
