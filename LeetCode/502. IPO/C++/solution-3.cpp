class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits,
                             vector<int>& capital) {
        int size = profits.size();
        vector<int> indices(size);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return capital[a] < capital[b]; });
        priority_queue<int> pq;

        int capitalIndex = 0;

        for (int i = 0; i < size && k > 0; i++) {
            while (capitalIndex < size && capital[indices[capitalIndex]] <= w) {
                pq.push(profits[indices[capitalIndex]]);
                capitalIndex += 1;
            }

            if (pq.empty())
                return w;

            w += pq.top();
            pq.pop();
            k -= 1;
        }

        return w;
    }
};