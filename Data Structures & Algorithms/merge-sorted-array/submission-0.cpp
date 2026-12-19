class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        int idx1 = m-1;
        int idx2 = n-1;
        for (int i = m+n-1; i >= 0; i--) {
            // if m is finished and not n then we just gonna overwrite
            if (idx1 < 0 && idx2 >= 0) {
                nums1[i] = nums2[idx2];
                idx2--;
            }
            // if n is finished and not m thenb we just break
            else if (idx2 < 0 && idx1 >= 0) {
                break;
            }
            // else we compare both and decrement the following smallest array, rewritng the ith position
            else {
                if (nums2[idx2] > nums1[idx1]) {
                    nums1[i] = nums2[idx2];
                    idx2--;
                } else {
                    nums1[i] = nums1[idx1];
                    idx1--;
                }
            }
        }
    }
};