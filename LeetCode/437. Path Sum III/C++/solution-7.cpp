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
    void solve(TreeNode* root, int& count, int targetSum, long long prefixSum,
               unordered_map<long long, int>& sumMap) {
        if (!root)
            return;

        prefixSum += root->val;
        if (sumMap.count(prefixSum - targetSum))
            count += sumMap[prefixSum - targetSum];
        sumMap[prefixSum] += 1;
        solve(root->left, count, targetSum, prefixSum, sumMap);
        solve(root->right, count, targetSum, prefixSum, sumMap);
        sumMap[prefixSum] -= 1;
    }

public:
    int pathSum(TreeNode* root, int targetSum) {
        int count = 0;
        unordered_map<long long, int> sumMap = {{0, 1}};
        solve(root, count, targetSum, 0, sumMap);

        return count;
    }
};