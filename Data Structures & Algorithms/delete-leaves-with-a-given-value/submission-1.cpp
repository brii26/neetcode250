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
        traverse(root, target);
        return root;
    }
    
    // improvements gausah parents ternyaat
    void traverse(TreeNode*& curr, int target) {
        // base case 
        if (curr == nullptr) return;

        traverse(curr->left, target);
        traverse(curr->right, target);

        // f leaf node
        if (!curr->left && !curr->right && curr->val == target) {
            curr = nullptr;
        }
    }
};