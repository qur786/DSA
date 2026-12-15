class Solution {
private:
    bool isValidIp(string& s) {
        if (s.size() >= 2 && s[0] == '0')
            return false;

        return stoi(s) <= 255;
    }
    void solve(string& s, const string& comb, vector<string>& answer,
               int fullfilled, int index, int size) {
        if (index >= size && fullfilled == 4)
            answer.push_back(comb);
        if (fullfilled >= 4)
            return;

        int limit = min(index + 3, size);

        for (int i = index; i < limit; i++) {
            string temp = s.substr(index, i - index + 1);
            if (isValidIp(temp)) {
                solve(s, comb.empty() ? temp : comb + "." + temp, answer,
                      fullfilled + 1, i + 1, size);
            }
        }
    }

public:
    vector<string> restoreIpAddresses(string s) {
        string comb;
        vector<string> answer;
        solve(s, comb, answer, 0, 0, s.size());

        return answer;
    }
};