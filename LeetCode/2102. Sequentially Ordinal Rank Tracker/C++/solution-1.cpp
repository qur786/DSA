class SORTracker {
private:
    static constexpr auto comparatorMaxHeap = [](auto& a, auto& b) {
        return a.first == b.first ? a.second > b.second : a.first < b.first;
    };
    static constexpr auto comparatorMinHeap = [](auto& a, auto& b) {
        return a.first == b.first ? a.second < b.second : a.first > b.first;
    };
    priority_queue<pair<int, string>, vector<pair<int, string>>,
                   decltype(comparatorMaxHeap)>
        maxHeap;
    priority_queue<pair<int, string>, vector<pair<int, string>>,
                   decltype(comparatorMinHeap)>
        minHeap;
    int count = 0;
    void balance() {
        while (this->minHeap.size() > this->count) {
            this->maxHeap.push(this->minHeap.top());
            this->minHeap.pop();
        }
        while (this->minHeap.size() < this->count) {
            this->minHeap.push(this->maxHeap.top());
            this->maxHeap.pop();
        }
    }

public:
    SORTracker() {}

    void add(string name, int score) {
        this->minHeap.emplace(score, name);
        this->balance();
    }

    string get() {
        string answer = this->maxHeap.top().second;
        count += 1;
        this->balance();
        return answer;
    }
};

/**
 * Your SORTracker object will be instantiated and called as such:
 * SORTracker* obj = new SORTracker();
 * obj->add(name,score);
 * string param_2 = obj->get();
 */