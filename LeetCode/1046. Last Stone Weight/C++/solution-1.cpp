class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        priority_queue<int> pq;

        for (int n : stones)
            pq.push(n);

        while (!pq.empty()) {
            if (pq.size() == 1)
                return pq.top();

            int l = pq.top();
            pq.pop();
            int r = pq.top();
            pq.pop();

            if (l != r)
                pq.push(abs(l - r));
        }

        return 0;
    }
};