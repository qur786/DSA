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
    void solve(TreeNode* root, long long prefixSum,
               unordered_map<long long, int>& prefixSumMap, int targetSum,
               int& ans) {
        if (!root)
            return;

        prefixSum += root->val;

        if (prefixSumMap.count(prefixSum - targetSum))
            ans += prefixSumMap[prefixSum - targetSum];
        prefixSumMap[prefixSum] += 1;

        solve(root->left, prefixSum, prefixSumMap, targetSum, ans);
        solve(root->right, prefixSum, prefixSumMap, targetSum, ans);

        prefixSumMap[prefixSum] -= 1;
        prefixSum += root->val;
    }

public:
    int pathSum(TreeNode* root, int targetSum) {
        unordered_map<long long, int> prefixSumMap = {{0, 1}};
        long long prefixSum = 0;
        int ans = 0;

        solve(root, prefixSum, prefixSumMap, targetSum, ans);
        return ans;
    }
};