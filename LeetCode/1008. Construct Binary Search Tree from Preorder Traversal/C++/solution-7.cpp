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
    TreeNode* solve(vector<int>& preorder, int& index, int upperLimit) {
        if (index >= preorder.size())
            return nullptr;

        if (preorder[index] >= upperLimit)
            return nullptr;

        TreeNode* root = new TreeNode(preorder[index]);
        index++;
        root->left = solve(preorder, index, root->val);
        root->right = solve(preorder, index, upperLimit);

        return root;
    }

public:
    TreeNode* bstFromPreorder(vector<int>& preorder) {
        int index = 0;
        return solve(preorder, index, INT_MAX);
    }
};