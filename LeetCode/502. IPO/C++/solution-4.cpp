class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits,
                             vector<int>& capital) {
        int size = profits.size();
        vector<int> indices(size);
        priority_queue<int> pq;
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return capital[a] < capital[b]; });

        int i = 0;

        while (k > 0 && (i < size || !pq.empty())) {
            while (i < size && capital[indices[i]] <= w) {
                pq.push(profits[indices[i]]);
                i += 1;
            }

            if (pq.empty())
                break;

            w += pq.top();
            pq.pop();
            k -= 1;
        }

        return w;
    }
};