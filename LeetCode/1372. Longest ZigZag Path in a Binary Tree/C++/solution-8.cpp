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
    void solve(TreeNode* root, int depth, bool goLeft, int& ans) {
        if (!root)
            return;

        ans = max(ans, depth);

        if (goLeft) {
            solve(root->left, depth + 1, false, ans);
            solve(root->right, 1, true, ans);
        } else {
            solve(root->left, 1, false, ans);
            solve(root->right, depth + 1, true, ans);
        }
    }

public:
    int longestZigZag(TreeNode* root) {
        int ans = 0;
        solve(root, 0, false, ans);
        return ans;
    }
};