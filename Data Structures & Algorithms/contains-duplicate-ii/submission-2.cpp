class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        // auxulary space = o(n)
        // time = o(n)
        // pake hashmap aja bang

        unordered_map<int,int> hm;
        int n = nums.size();
        int val = -1;
        for (int i = 0; i < n ; i++) {
            if (!hm.contains(nums[i])){ 
                hm[nums[i]] = i;
            } else {
                val = abs(i - hm[nums[i]]);
                if (val <= k) return true;
                else {
                    hm[nums[i]] = i;
                }
            }
        }
        return false;
    }
};