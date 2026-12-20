class Solution {
public:
    bool hasDuplicate(vector<int>& nums) {
        // lets assume its non decreasing order
        sort(nums.begin(), nums.end());
        if (nums.size() == 0) return false;
        bool first_time = true;
        int curr = nums[0];
        for(int el : nums) {
            if (!first_time && curr != el) {
                curr = el;
            } else {
                if (first_time) {
                    first_time = false;
                } else {
                    return true;
                }
            }
        }
        return false;
    }
};