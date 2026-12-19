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
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        // if both values fulfill one decision for example 3 and 4 is smaller than 5, we continue traversing
        // the base case will be if either of the nodes value is equal to the current node were comparing
        // and if either of them is not going the same direction for exmaple 3 is smaller than 5 but 9 is bigger than 5 were just gonna return current node if that make sense
        // base case
        // if either of p or q value is the same as root than just return the current
        if (p->val == root->val || q->val == root->val) return root;

        // return
        if (p->val < root->val && q->val < root->val) {
            root = root->left;
        } else if (p->val > root->val && q->val > root->val) {
            root = root->right;
        } else {
            return root;
        }
        return lowestCommonAncestor(root, p, q);
    }

};
