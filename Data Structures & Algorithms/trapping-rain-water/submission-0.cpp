class Solution {
public:
    int trap(vector<int>& height) {
        // the idea will be having l and r from the very edge of the array
        // only move max left or right (height) and sum everything while substracting value within that ith value while it is still < the max value on left or right depends in which moves
        int l = 0;
        int r = height.size()-1;
        int l_max_val = height[0];
        int r_max_val = height[r];
        int total = 0; // keep track on total as it is the count square

        while(l < r) {
            // only if r max value is < than l max value that we move r or otherwise
            if (r_max_val < l_max_val) {
                r--;
                if (height[r] < r_max_val) {
                    total += (r_max_val - height[r]);
                } else {
                    r_max_val = height[r];
                }
            } else {
                l++;
                if (height[l] < l_max_val) {
                    total += (l_max_val - height[l]);
                } else {
                    l_max_val = height[l];
                }
            }
        }
        return total;
    }
};
