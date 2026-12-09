class Solution {
public:
    long long minimumDifference(vector<int>& nums) {
        priority_queue<int> first;
        priority_queue<int, vector<int>, greater<>> second;
        long long firstSum = 0, secondSum = 0;
        int size = nums.size();
        int bucketSize = size / 3;

        for (int i = 0; i < bucketSize; i++) {
            firstSum += nums[i];
            secondSum += nums[size - i - 1];
            first.push(nums[i]);
            second.push(nums[size - 1 - i]);
        }

        vector<long long> left(bucketSize + 1), right(bucketSize + 1);

        for (int i = 0; i < bucketSize; i++) {
            left[i] = firstSum;
            first.push(nums[i + bucketSize]);
            firstSum += nums[i + bucketSize];
            firstSum -= first.top();
            first.pop();
        }
        left[bucketSize] = firstSum;
        right[bucketSize] = secondSum;
        for (int i = bucketSize - 1; i >= 0; i--) {
            second.push(nums[bucketSize + i]);
            secondSum += nums[bucketSize + i];
            secondSum -= second.top();
            second.pop();
            right[i] = secondSum;
        }

        long long ans = LLONG_MAX;

        for (int i = 0; i <= bucketSize; i++) {
            ans = min(ans, left[i] - right[i]);
        }

        return ans;
    }
};