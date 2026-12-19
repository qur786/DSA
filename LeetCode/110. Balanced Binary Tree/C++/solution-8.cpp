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
    int solve(TreeNode* root, int depth) {
        if (!root)
            return depth;

        depth += 1;

        if (!root->left && !root->right)
            return depth;

        auto l = solve(root->left, depth);
        auto r = solve(root->right, depth);

        if (l == INT_MAX || r == INT_MAX)
            return INT_MAX;

        return abs(l - r) > 1 ? INT_MAX : max(l, r);
    }

public:
    bool isBalanced(TreeNode* root) { return solve(root, 0) != INT_MAX; }
};