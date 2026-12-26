class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        // track penjumlahan so far with current one with solely current
        // if solely current is bigger then just use the current one
        // keep track on sum no need index
        int sum = 0;
        int max_sum = nums[0];
        for (int num : nums) {
            sum += num;
            if (sum < num) {
                sum = num;
                cout<<"pindah ke "<<num<<endl;
            }
            max_sum = max(max_sum,sum);
        }
        return max_sum;
    }
};
