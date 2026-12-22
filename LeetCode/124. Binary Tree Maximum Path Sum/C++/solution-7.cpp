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
    long long solve(TreeNode* root, long long& ans) {
        if (!root)
            return 0;

        long long leftVal = 0, rightVal = 0;

        auto l = solve(root->left, ans);
        auto r = solve(root->right, ans);

        if (l > 0)
            leftVal = l;
        if (r > 0)
            rightVal = r;

        ans = max(ans, leftVal + rightVal + root->val);

        return max(leftVal, rightVal) + root->val;
    }

public:
    int maxPathSum(TreeNode* root) {
        long long ans = LLONG_MIN;
        solve(root, ans);
        return ans;
    }
};