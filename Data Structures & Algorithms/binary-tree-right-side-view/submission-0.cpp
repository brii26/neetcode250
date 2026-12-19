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
    vector<int> rightSideView(TreeNode* root) {
        // what determines a right side view is something like for very n depth
        // we wanna prioritize; 
        // right right
        // right left
        // left right
        // left left
        vector<int> result;
        traverse(root, result, 1);
        return result;
        // something related to keep tradck on n depth , and just from that fucking priority , push the value to the vector
    }

    void traverse(TreeNode* root, vector<int>& result, int depth) {
        // i think we can do something here
        if (root == nullptr) return;
        cout<<"this is "<< root->val << " depth: "<<depth<<" result size "<<result.size()<<endl;
        if (depth > result.size()) {
            result.push_back(root->val);
        }
        // do priorize right here theoretically correct (should be)
        traverse(root->right, result, depth+1);
        traverse(root->left, result, depth+1);

    }
};
