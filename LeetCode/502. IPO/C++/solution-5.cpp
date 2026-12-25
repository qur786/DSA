class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits,
                             vector<int>& capital) {
        priority_queue<int> pq;
        int size = capital.size();
        vector<int> indices(size);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int a, int b) { return capital[a] < capital[b]; });

        int i = 0;
        while (k > 0) {
            while (i < size && w >= capital[indices[i]]) {
                pq.push(profits[indices[i]]);
                i += 1;
            }
            if (pq.empty())
                break;
            auto p = pq.top();
            pq.pop();
            w += p;
            k -= 1;
        }

        return w;
    }
};