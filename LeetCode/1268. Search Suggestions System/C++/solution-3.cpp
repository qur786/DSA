class Solution {
public:
    vector<vector<string>> suggestedProducts(vector<string>& products,
                                             string searchWord) {
        sort(products.begin(), products.end());
        vector<vector<string>> answer;
        int size = searchWord.size();
        string prefix;

        for (char c : searchWord) {
            prefix.push_back(c);
            auto it = lower_bound(products.begin(), products.end(), prefix);
            vector<string> comb;
            for (int i = 0; i < 3 && it != products.end(); it++, i++) {
                if (it->compare(0, prefix.size(), prefix) != 0)
                    break;
                comb.push_back(*it);
            }
            answer.push_back(move(comb));
        }

        return answer;
    }
};