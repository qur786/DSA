class Solution {
private:
    bool checkValid(const string& s) {
        if (s.size() >= 2 && s[0] == '0')
            return false;

        return stoi(s) <= 255;
    }
    void solve(string& s, const string& sub, vector<string>& answer, int size,
               int index, int fullfilled) {
        if (index >= size) {
            if (fullfilled == 4)
                answer.push_back(sub);
            return;
        }
        if (fullfilled >= 4)
            return;

        int limit = min(index + 3, size);

        for (int i = index; i < limit; i++) {
            string temp = s.substr(index, i - index + 1);
            if (!checkValid(temp))
                continue;
            solve(s, sub.empty() ? temp : sub + "." + temp, answer, size, i + 1,
                  fullfilled + 1);
        }
    }

public:
    vector<string> restoreIpAddresses(string s) {
        string sub;
        vector<string> answer;
        int size = s.size();
        solve(s, sub, answer, size, 0, 0);

        return answer;
    }
};