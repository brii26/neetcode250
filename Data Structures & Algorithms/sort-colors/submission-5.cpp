class Solution {
public:
    void sortColors(vector<int>& nums) {
        // use 3 pointers basically
        int l = 0;
        int m = l;
        int r = nums.size()-1;

        //base case
        if (nums.size() < 2) {
            return;
        }
        
        // core iteration
        while (l < r && m <= r) {
            if(nums[m] == 0) {
                nums[m] = nums[l];
                nums[l++] = 0;
                m++;
            } else if (nums[m] == 2) {
                nums[m] = nums[r];
                nums[r--] = 2;
            } else {
                m++;
            }
        }
    }
};