class Solution {
public:
    int minOperations(vector<int>& nums, int k) {
        priority_queue<long long, vector<long long>, greater<>> pq;
        int steps = 0;
        for (int n : nums)
            pq.push(static_cast<long long>(n));

        while (pq.top() < k) {
            steps += 1;
            auto a = pq.top();
            pq.pop();
            auto b = pq.top();
            pq.pop();

            pq.push(a * 2 + b);
        }

        return steps;
    }
};