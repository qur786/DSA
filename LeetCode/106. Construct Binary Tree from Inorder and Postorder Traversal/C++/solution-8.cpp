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
    TreeNode* solve(vector<int>& postorder, vector<int>& inorder,
                    unordered_map<int, int>& inorderIndex, int& index, int left,
                    int right) {
        if (index < 0)
            return nullptr;

        int inIndex = inorderIndex[postorder[index]];
        if (inIndex < left || inIndex > right)
            return nullptr;
        TreeNode* root = new TreeNode(postorder[index]);
        index--;
        root->right =
            solve(postorder, inorder, inorderIndex, index, inIndex + 1, right);
        root->left =
            solve(postorder, inorder, inorderIndex, index, left, inIndex - 1);

        return root;
    }

public:
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        unordered_map<int, int> inorderIndex;

        int size = postorder.size();

        for (int i = 0; i < size; i++)
            inorderIndex[inorder[i]] = i;
        int index = size - 1;
        return solve(postorder, inorder, inorderIndex, index, 0, size - 1);
    }
};