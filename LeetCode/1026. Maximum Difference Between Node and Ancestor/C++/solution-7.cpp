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
    void solve(TreeNode* root, int maxVal, int minVal, int& ans) {
        if (!root)
            return;

        maxVal = max(maxVal, root->val);
        minVal = min(minVal, root->val);
        ans = max(ans, maxVal - minVal);
        solve(root->left, maxVal, minVal, ans);
        solve(root->right, maxVal, minVal, ans);
    }

public:
    int maxAncestorDiff(TreeNode* root) {
        int ans = INT_MIN;
        solve(root, INT_MIN, INT_MAX, ans);

        return ans;
    }
};