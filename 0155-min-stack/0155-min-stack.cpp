#include <stack>

using namespace std;

class MinStack {
private:
    stack<long long> st;
    long long minVal;

public:
    MinStack() {}

    void push(int val) {
        if (st.empty()) {
            st.push(0);
            minVal = val;
        } else {
            st.push(static_cast<long long>(val) - minVal);
            if (val < minVal) {
                minVal = val;
            }
        }
    }

    void pop() {
        long long diff = st.top();
        st.pop();
        // A negative difference indicates the minimum changed at this element
        if (diff < 0) {
            minVal = minVal - diff;
        }
    }

    int top() {
        long long diff = st.top();
        return (diff < 0) ? static_cast<int>(minVal)
                          : static_cast<int>(minVal + diff);
    }

    int getMin() {
        return static_cast<int>(minVal);
    }
};