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
    int solve(TreeNode* root, int& ans) {
        if (!root)
            return 0;

        if (!root->left && !root->right) {
            ans = max(ans, root->val);
            return root->val;
        }

        auto l = solve(root->left, ans);
        auto r = solve(root->right, ans);

        int leftVal = max(l, 0);
        int rightVal = max(r, 0);

        ans = max(ans, leftVal + rightVal + root->val);

        return max(leftVal, rightVal) + root->val;
    }

public:
    int maxPathSum(TreeNode* root) {
        int ans = INT_MIN;
        solve(root, ans);

        return ans;
    }
};