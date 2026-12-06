class Solution {
public:
    int minOperations(vector<int>& nums, int k) {
        priority_queue<long long, vector<long long>, greater<>> pq;
        for (int n : nums)
            pq.push(n);
        int op = 0;

        while (pq.size() > 1 && pq.top() < k) {
            long long p1 = pq.top();
            pq.pop();
            long long p2 = pq.top();
            pq.pop();

            pq.push(min(p1, p2) * 2 + max(p1, p2));
            op += 1;
        }

        return op;
    }
};