class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        // 1 iteration , with 2 indexes
        // baseically 2 pointers, 1 to start keep track on curent distinct state and increment everytime left advances
        // right will be the one who determine next index for the left

        int n = nums.size();
        int l = 0 ; // left index that increment the k
        int r = 0; // right will be the one who determines the next disintct index
        int k = 0;
        int curr = 0;
        while (r < n && l < n) {
            curr = nums[l++];
            k++;
            while (r < n) {
                if (curr == nums[r]) {
                    r++;
                } else {
                    break;
                }
            }
            if (r >= n) break;
            nums[l] = nums[r];
        }
        return k;
    }
};