class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        // do a binary search
        // nums.length could be 1, it could be bigger which in this case + 1, or it could be lower in this case -1, 

        // auxulary space O(1)
        int l = 0;
        int r = nums.size()-1;
        // binary serach O(log(n)
        while (l <= r) {
            int m = l + (r-l)/2;
            cout<<"L: "<<l<<" m: "<<m<<" r "<<r<<endl;
            if (nums[m] == target) {
                return m;
            } else if (nums[m] < target) {
                l = m+1;
            } else {
                r = m-1;
            }
        }
        return l;
    }
};