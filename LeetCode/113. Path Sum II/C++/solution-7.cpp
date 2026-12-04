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
    void solve(TreeNode* root, int sum, int targetSum, vector<int>& comb,
               vector<vector<int>>& answer) {
        if (!root)
            return;

        sum += root->val;
        comb.push_back(root->val);

        if (!root->left && !root->right && sum == targetSum) {
            answer.push_back(comb);
        }

        solve(root->left, sum, targetSum, comb, answer);
        solve(root->right, sum, targetSum, comb, answer);
        comb.pop_back();
    }

public:
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        vector<int> comb;
        vector<vector<int>> answer;
        solve(root, 0, targetSum, comb, answer);

        return answer;
    }
};