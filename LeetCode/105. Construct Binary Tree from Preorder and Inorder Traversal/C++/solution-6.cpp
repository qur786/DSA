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
    TreeNode* solve(vector<int>& preorder, vector<int>& inorder,
                    unordered_map<int, int>& inorderIndex, int& index, int left,
                    int right) {
        if (index >= preorder.size())
            return nullptr;

        int idx = inorderIndex[preorder[index]];

        if (idx < left || idx > right)
            return nullptr;

        TreeNode* root = new TreeNode(preorder[index]);
        index += 1;
        auto l = solve(preorder, inorder, inorderIndex, index, left, idx - 1);
        auto r = solve(preorder, inorder, inorderIndex, index, idx + 1, right);
        root -> left = l;
        root -> right = r;
        return root;
    }

public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        unordered_map<int, int> inorderIndex;
        int size = inorder.size();
        for (int i = 0; i < size; i++) {
            inorderIndex[inorder[i]] = i;
        }

        int index = 0;

        return solve(preorder, inorder, inorderIndex, index, 0, size - 1);
    }
};