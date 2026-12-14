class Solution {
public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        // if theres duplicate case in back track make sure you sort it using the onlogn first
        sort(nums.begin(),nums.end());
        // keep track on current path , paths, nums, start index
        vector<vector<int>> paths;
        vector<int> path;
        backtrack(0,path,paths,nums);
        return paths;
    }

    void backtrack(int start_idx, vector<int> &path, vector<vector<int>> &paths, vector<int> &nums) {
        // set a constraint
        paths.push_back(path);

        int n = nums.size();
        for (int i = start_idx ; i < n ; i++) {
            if (i != start_idx && nums[i] == nums[i-1]) {
                continue;
            }
            path.push_back(nums[i]);
            backtrack(i+1, path, paths, nums);
            path.pop_back();
        }
    }
};
