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
    TreeNode* solve(vector<int>& inorder, vector<int>& postorder,
                    unordered_map<int, int>& inorderIndex, int& index, int left,
                    int right) {
        if (index < 0)
            return nullptr;

        int inIndex = inorderIndex[postorder[index]];

        if (inIndex > right || inIndex < left)
            return nullptr;

        TreeNode* node = new TreeNode(postorder[index]);
        index -= 1;
        node->right = solve(inorder, postorder, inorderIndex, index,
                            inIndex + 1, right);
        node->left = solve(inorder, postorder, inorderIndex, index, left,
                           inIndex - 1);

        return node;
    }

public:
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        int size = inorder.size();
        int index = size - 1;
        unordered_map<int, int> inorderIndex;
        for (int i = 0; i < size; i++)
            inorderIndex[inorder[i]] = i;
        return solve(inorder, postorder, inorderIndex, index, 0, size - 1);
    }
};