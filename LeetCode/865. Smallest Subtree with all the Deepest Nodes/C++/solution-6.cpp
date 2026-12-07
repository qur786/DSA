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
    pair<TreeNode*, int> solve(TreeNode* root, int depth) {
        if (!root)
            return make_pair(nullptr, depth);

        depth += 1;

        auto p1 = solve(root->left, depth);
        auto p2 = solve(root->right, depth);

        return p1.second == p2.second  ? make_pair(root, p1.second)
               : p1.second > p2.second ? p1
                                       : p2;
    }

public:
    TreeNode* subtreeWithAllDeepest(TreeNode* root) {
        auto [t, d] = solve(root, 0);

        return t;
    }
};