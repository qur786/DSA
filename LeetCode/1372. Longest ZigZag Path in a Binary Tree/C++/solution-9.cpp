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
    void solve(TreeNode* root, int& ans, int depth, bool goLeft) {
        if (!root)
            return;
        ans = max(ans, depth);
        if (goLeft) {
            solve(root->left, ans, depth + 1, false);
            solve(root->right, ans, 1, true);
        } else {
            solve(root->left, ans, 1, false);
            solve(root->right, ans, depth + 1, true);
        }
    }

public:
    int longestZigZag(TreeNode* root) {
        int ans = 0;
        solve(root, ans, 0, true);

        return ans;
    }
};