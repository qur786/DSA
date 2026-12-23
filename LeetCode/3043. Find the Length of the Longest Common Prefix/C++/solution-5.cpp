class Solution {
    struct Node {
        array<int, 10> children;
        Node() { this->children.fill(-1); }
    };
    vector<Node> nodes{1};
    int getDivisor(int num) {
        int divisor = 1;
        while ((num / divisor) >= 10)
            divisor *= 10;

        return divisor;
    }
    void insert(int num) {
        int divisor = getDivisor(num);
        int curr = 0;
        while (divisor > 0) {
            int index = num / divisor;
            num = num % divisor;
            divisor /= 10;
            if (nodes[curr].children[index] == -1) {
                nodes[curr].children[index] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[index];
        }
    }
    string getPrefix(int num) {
        int divisor = getDivisor(num);
        int curr = 0;
        string ans;
        while (divisor > 0) {
            int index = num / divisor;
            num = num % divisor;
            divisor /= 10;
            if (nodes[curr].children[index] == -1)
                return ans;
            ans.push_back(index + 'a');
            curr = nodes[curr].children[index];
        }

        return ans;
    }

public:
    int longestCommonPrefix(vector<int>& arr1, vector<int>& arr2) {
        int ans;
        for (int n : arr1)
            insert(n);
        for (int n : arr2) {
            string temp = getPrefix(n);
            if (temp.size() > ans)
                ans = temp.size();
        }

        return ans;
    }
};