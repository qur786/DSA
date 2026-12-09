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
    TreeNode* solve(TreeNode* root, int key) {
        if (!root)
            return nullptr;

        if (root->val == key) {
            if (!root->left) {
                TreeNode* right = root->right;
                delete root;
                return right;
            } else if (!root->right) {
                TreeNode* left = root->left;
                delete root;
                return left;
            } else {
                TreeNode* right = root->right;
                TreeNode* replacement = nullptr;
                while (right) {
                    replacement = right;
                    right = right->left;
                }
                root->val = replacement->val;
                root->right = solve(root->right, replacement->val);
            }
        } else if (key < root->val)
            root->left = solve(root->left, key);
        else
            root->right = solve(root->right, key);

        return root;
    }

public:
    TreeNode* deleteNode(TreeNode* root, int key) { return solve(root, key); }
};