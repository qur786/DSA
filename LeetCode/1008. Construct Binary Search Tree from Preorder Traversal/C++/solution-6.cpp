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
    TreeNode* solve(vector<int>& preorder, int& index, int upperBound) {
        if (index >= preorder.size())
            return nullptr;

        if (preorder[index] >= upperBound)
            return nullptr;

        TreeNode* node = new TreeNode(preorder[index]);

        index += 1;
        node->left = solve(preorder, index, node->val);
        node->right = solve(preorder, index, upperBound);

        return node;
    }

public:
    TreeNode* bstFromPreorder(vector<int>& preorder) {
        int index = 0;
        return solve(preorder, index, INT_MAX);
    }
};