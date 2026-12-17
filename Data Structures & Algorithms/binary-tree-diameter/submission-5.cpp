/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        int max_len = 0;
        traverse(max_len, root);
        return max_len;
    }

    int traverse (int& max_len, TreeNode* node) {
        if (!node) return 0;

        int left = traverse(max_len, node->left);
        int right = traverse(max_len, node->right);

        max_len = (max_len > left+right) ? max_len : left+right;
        return max(left,right)+1;
    }
};
