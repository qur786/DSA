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
    void solve(TreeNode* root, int depth, int& ans) {
        if (!root)
            return;

        depth += 1;

        if (!root->left && !root->right) {
            ans = min(ans, depth);
        }
        solve(root->left, depth, ans);
        solve(root->right, depth, ans);
    }

public:
    int minDepth(TreeNode* root) {
        int depth = 0, ans = INT_MAX;
        solve(root, depth, ans);

        return ans == INT_MAX ? 0 : ans;
    }
};