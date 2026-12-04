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
    void solve(TreeNode* root, int sum, int& answer) {
        if (!root)
            return;

        sum = sum * 10 + root->val;

        if (!root->left && !root->right) {
            answer += sum;
            return;
        }

        solve(root->left, sum, answer);
        solve(root->right, sum, answer);
    }

public:
    int sumNumbers(TreeNode* root, int sum = 0) {
        int answer = 0;
        solve(root, 0, answer);

        return answer;
    }
};