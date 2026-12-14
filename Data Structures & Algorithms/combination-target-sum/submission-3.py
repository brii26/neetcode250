class Solution:
    def combinationSum(self, nums: List[int], target: int) -> List[List[int]]:
        nums.sort()
        total = 0
        path = []
        paths = []
        self.backtrack(0,nums,total,target, path, paths)
        return paths
        
    def backtrack(self, curr_idx, nums, total, target, path, paths): 
        if total == target:
            paths.append(path.copy())
            return
        
        for i in range (curr_idx,len(nums),1):
            if total + nums[i] > target: 
                return
            path.append(nums[i])
            self.backtrack(i, nums, total+nums[i] , target, path, paths)
            path.pop()