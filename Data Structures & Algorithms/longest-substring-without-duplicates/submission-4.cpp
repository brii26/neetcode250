class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        // O(m) auxulary space, where m is distinct char
        unordered_map<char,int> hm;

        int l = 0;
        int r = 0;
        int count = 0;
        int max_count = 0;

        int n = s.size();
        // O(n) time ocmplexity
        while (r < s.size()) {
            if (hm.contains(s[r]) && hm[s[r]] >= l) {
                max_count = max(max_count,count);
                l = hm[s[r]]+1;
                hm[s[r]] = r;
                count = r-l+1;
            } else{
                hm[s[r]] = r;
                count++;
            }
            r++;
        }
        return max(max_count,count);
    }
};
