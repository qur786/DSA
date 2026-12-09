/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 * right(right) {}
 * };
 */
class Solution {
private:
    bool solve(TreeNode* root, long long lowerLimit, long long upperLimit) {
        if (!root)
            return true;

        if (root->val >= upperLimit || root->val <= lowerLimit)
            return false;

        return solve(root->left, lowerLimit, root->val) &&
               solve(root->right, root->val, upperLimit);
    }

public:
    bool isValidBST(TreeNode* root) { return solve(root, LLONG_MIN, LLONG_MAX); }
};