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
    int solve(TreeNode* root, int depth, int& answer) {
        if (!root)
            return 0;

        depth += 1;

        if (!root->left && !root->right) {
            answer = max(answer, depth);
            return depth;
        }

        int l = solve(root->left, depth, answer);
        int r = solve(root->right, depth, answer);

        return max(l, r);
    }

public:
    int maxDepth(TreeNode* root) {
        int depth = 0, answer = 0;
        solve(root, depth, answer);

        return answer;
    }
};