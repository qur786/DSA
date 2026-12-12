class MedianFinder {
private:
    priority_queue<int> lower;
    priority_queue<int, vector<int>, greater<>> upper;
    void balance() {
        if (lower.size() > upper.size() + 1) {
            upper.push(lower.top());
            lower.pop();
        } else if (lower.size() < upper.size()) {
            lower.push(upper.top());
            upper.pop();
        }
    }

public:
    MedianFinder() {}

    void addNum(int num) {
        if (!upper.empty() && num > upper.top()) {
            upper.push(num);
            this->balance();
        } else {
            lower.push(num);
            this->balance();
        }
    }

    double findMedian() {
        if (lower.size() != upper.size())
            return lower.top();

        return ((double)lower.top() + (double)upper.top()) / 2.0;
    }
};

/**
 * Your MedianFinder object will be instantiated and called as such:
 * MedianFinder* obj = new MedianFinder();
 * obj->addNum(num);
 * double param_2 = obj->findMedian();
 */