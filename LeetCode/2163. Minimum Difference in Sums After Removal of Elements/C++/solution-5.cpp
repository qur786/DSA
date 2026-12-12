class Solution {
public:
    long long minimumDifference(vector<int>& nums) {
        int size = nums.size();
        long long answer = LLONG_MAX;
        int n = size / 3;
        priority_queue<long long> first;
        priority_queue<long long, vector<long long>, greater<>> second;
        long long firstSum = 0, secondSum = 0;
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
            secondSum += nums[size - 1 - n - i];
            second.push(nums[size - 1 - n - i]);
            secondSum -= second.top();
            second.pop();
        }

        for (int i = 0; i <= n; i++)
            answer = min(answer, firstSums[i] - secondSums[i]);

        return answer;
    }
};