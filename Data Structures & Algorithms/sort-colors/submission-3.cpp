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
        // idea is only swap and increment l if found 0
        // only swap and decrement r if found 2

        int temp_print = 10;
        while (l < r && m < r) {
            // move l while still 0
            while (l < r && nums[l] == 0) {
                l++;
            }

            // move r while still 2
            while (l < r && nums[r] == 2) {
                r--;
            }

            // m do the swap things
            m = l;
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
                //debug
                if (!temp_print) continue;
                cout<<"[";
                for (int i = 0 ; i < nums.size();i++) {
                    if (i == 0) {
                        cout<<nums[i];
                    } else {
                        cout<<","<<nums[i];
                    }
                }
                temp_print--;
                cout<<"]"<<endl;
            }
        }
    }
};