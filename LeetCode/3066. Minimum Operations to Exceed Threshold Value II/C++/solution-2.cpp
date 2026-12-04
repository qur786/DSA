class Solution {
public:
    int minOperations(vector<int>& nums, int k) {
        priority_queue<long long, vector<long long>, greater<>> pq;

        for (int n : nums)
            pq.push(n);
        int op = 0;

        while (pq.size() > 1) {
            if (pq.top() >= k)
                break;
            auto n1 = pq.top();
            pq.pop();
            auto n2 = pq.top();
            pq.pop();
            pq.push(min(n1, n2) * 2 + max(n1, n2));
            op += 1;
        }

        return op;
    }
};