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
    TreeNode* removeLeafNodes(TreeNode* root, int target) {
        traverse(root, root, target);
        return root;
    }

    void traverse(TreeNode*& curr, TreeNode*& parent, int target) {
        // base case 
        if (curr == nullptr) return;

        traverse(curr->left, curr, target);
        traverse(curr->right, curr, target);

        // f leaf node
        if (!curr->left && !curr->right && curr->val == target) {
            // if it is the root node
            if (curr==parent) {
                curr = nullptr;
            } else if (parent->left == curr) {
                parent->left = nullptr;
            } else if (parent->right == curr) {
                parent->right = nullptr;
            }
        }
    }
};