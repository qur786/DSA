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
    void solve(TreeNode* root, int depth, int& answer) {
        if (!root)
            return;

        depth += 1;
        answer = max(answer, depth);
        solve(root->left, depth, answer);
        solve(root->right, depth, answer);
    }

public:
    int maxDepth(TreeNode* root) {
        int answer = 0;
        solve(root, 0, answer);

        return answer;
    }
};