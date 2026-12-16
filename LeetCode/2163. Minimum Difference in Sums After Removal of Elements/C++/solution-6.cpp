class Solution {
public:
    long long minimumDifference(vector<int>& nums) {
        int size = nums.size();
        int n = size / 3;

        priority_queue<long long> lower;
        priority_queue<long long, vector<long long>, greater<>> upper;
        vector<long long> sums(n + 1, 0);
        long long first = 0, second = 0;
        long long minVal = LLONG_MAX;

        for (int i = 0; i < n; i++) {
            lower.push(nums[i]);
            first += nums[i];

            upper.push(nums[size - 1 - i]);
            second += nums[size - 1 - i];
        }

        for (int i = 0; i <= n; i++) {
            sums[i] = first;
            lower.push(nums[i + n]);
            first += nums[i + n];
            first -= lower.top();
            lower.pop();
        }

        for (int i = 0; i <= n; i++) {
            sums[n - i] -= second;
            upper.push(nums[size - 1 - n - i]);
            second += nums[size - 1 - n - i];
            second -= upper.top();
            upper.pop();
        }

        for (auto s : sums)
            minVal = min(minVal, s);

        return minVal;
    }
};