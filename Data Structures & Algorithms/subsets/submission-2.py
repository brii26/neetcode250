class Solution:
    def subsets(self, nums: List[int]) -> List[List[int]]:
        # backtrack
        paths = []
        path = []
        self.backtrack(0, nums, paths, path)
        return paths
        
    def backtrack(self, start_idx, nums, paths, path):
        paths.append(path.copy())
        if len(path) == len(nums):
            return
        for i in range (start_idx, len(nums), 1):
            path.append(nums[i])
            self.backtrack(i+1, nums, paths, path)
            path.pop()
