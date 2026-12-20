class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        // two pointers, 
        // if left found val, right forward
        // if right found not val, switch l = r, r increment
        int r = 0;
        int l = 0 ;
        int n = nums.size();

        // two pointers iteration
        while (l < n && r < n) {
            // increment l until nums[l] found val
            while (l<n && nums[l] != val) {
                l++;
            }

            // once nums[l] found val, we increment r from l+1 til it found non val
            r = l+1;
            while (r<n && nums[r] == val) {
                r++;
            }
            if (r<n && nums[r] != val) {
                nums[l] = nums[r];
                nums[r] = val;
            }
        }
        return l;
    }
};