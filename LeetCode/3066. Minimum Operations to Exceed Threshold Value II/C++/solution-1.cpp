class Solution {
public:
    int minOperations(vector<int>& nums, int k) {
        priority_queue<long long, vector<long long>, greater<>> pq;
        int op = 0;
        for (int n : nums)
            pq.push(n);

        while (pq.size() > 1) {
            long long l = pq.top();
            if (l >= static_cast<long long>(k))
                break;
            pq.pop();
            long long r = pq.top();
            pq.pop();
            op += 1;

            pq.push(2 * min(l, r) + max(l, r));
        }

        return op;
    }
};