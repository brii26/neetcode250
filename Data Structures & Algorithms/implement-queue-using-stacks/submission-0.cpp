class MyQueue {
public:
    stack<int> st;
    stack<int> r_st;

    MyQueue() {
        
    }
    
    void push(int x) {
        st.push(x);
    }
    
    int pop() {
        // if r_st is empty 
        if (r_st.empty()){
            while (!st.empty()){
                r_st.push(st.top());
                st.pop();
            }
        }
        int hoho =r_st.top();
        r_st.pop();
        return hoho;
    }
    
    int peek() {
        if (r_st.empty()) {
            while (!st.empty()) {
                r_st.push(st.top());
                st.pop();
            }
        }
        return r_st.top();
    }
    
    bool empty() {
        return (r_st.empty() && st.empty());
    }
};

/**
 * Your MyQueue object will be instantiated and called as such:
 * MyQueue* obj = new MyQueue();
 * obj->push(x);
 * int param_2 = obj->pop();
 * int param_3 = obj->peek();
 * bool param_4 = obj->empty();
 */