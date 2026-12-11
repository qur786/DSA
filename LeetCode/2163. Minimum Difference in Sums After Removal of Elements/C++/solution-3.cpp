class Solution {
public:
    long long minimumDifference(vector<int>& nums) {
        priority_queue<long long> first;
        priority_queue<long long, vector<long long>, greater<>> second;
        long long firstSum = 0, secondSum = 0;
        int size = nums.size();
        int n = size / 3;
        vector<long long> firstSums(n + 1), secondSums(n + 1);

        for (int i = 0; i < n; i++) {
            first.push(nums[i]);
            firstSum += nums[i];
        }

        for (int i = 0; i < n; i++) {
            second.push(nums[size - 1 - i]);
            secondSum += nums[size - 1 - i];
        }

        for (int i = 0; i <= n; i++) {
            firstSums[i] = firstSum;
            firstSum += nums[i + n];
            first.push(nums[i + n]);
            firstSum -= first.top();
            first.pop();
        }

        for (int i = 0; i <= n; i++) {
            secondSums[n - i] = secondSum;
            if (i == n)
                break;
            secondSum += nums[size - n - 1 - i];
            second.push(nums[size - n - 1 - i]);
            secondSum -= second.top();
            second.pop();
        }

        long long ans = LLONG_MAX;

        for (int i = 0; i <= n; i++) {
            ans = min(ans, firstSums[i] - secondSums[i]);
        }

        return ans;
    }
};