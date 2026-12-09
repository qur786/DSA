class MedianFinder {
private:
    priority_queue<int> lower;
    priority_queue<int, vector<int>, greater<>> upper;
    void balance() {
        if (lower.size() > upper.size() + 1) {
            upper.push(lower.top());
            lower.pop();
        }
        if (upper.size() > lower.size()) {
            lower.push(upper.top());
            upper.pop();
        }
    }

public:
    MedianFinder() {}

    void addNum(int num) {
        if (!this->upper.empty() && num >= this->upper.top())
            this->upper.push(num);
        else
            this->lower.push(num);
        this->balance();
    }

    double findMedian() {
        int size = this->lower.size() + this->upper.size();
        if (size % 2 != 0)
            return (double)this->lower.top();

        return ((double)this->lower.top() + (double)this->upper.top()) / 2.0;
    }
};

/**
 * Your MedianFinder object will be instantiated and called as such:
 * MedianFinder* obj = new MedianFinder();
 * obj->addNum(num);
 * double param_2 = obj->findMedian();
 */