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
    void solve(TreeNode* root, const string& comb, vector<string>& answer) {
        if (!root)
            return;
        string temp = comb.empty() ? to_string(root->val)
                                   : comb + "->" + to_string(root->val);
        if (!root->left && !root->right) {
            answer.push_back(temp);
            return;
        }

        solve(root->left, temp, answer);
        solve(root->right, temp, answer);
    }

public:
    vector<string> binaryTreePaths(TreeNode* root) {
        string comb;
        vector<string> answer;
        solve(root, comb, answer);
        return answer;
    }
};