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
    int solve(TreeNode* root, int & k) {
        if (!root)
            return INT_MAX;
        int l = solve(root->left, k);
        if (l != INT_MAX)
            return l;
        if (--k == 0)
            return root->val;
        int r = solve(root->right, k);
        if (r != INT_MAX)
            return r;

        return INT_MAX;
    }

public:
    int kthSmallest(TreeNode* root, int k) { return solve(root, k); }
};