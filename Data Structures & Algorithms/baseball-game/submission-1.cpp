class Solution {
public:
    int calPoints(vector<string>& operations) {
        // O(n) auxulary space
        stack<int> st;

        // O(n) time
        for (string op : operations){
            if (op == "+") {
                int val1 = st.top();
                st.pop();
                int val2 = val1 + st.top();
                st.push(val1);
                st.push(val2);
            } else if (op == "C") {
                st.pop();
            } else if (op == "D") {
                st.push(st.top()*2);
            } else { // assuming every inputs are valid this shoud be nuber
             st.push(stoi(op));   
            }
        }

        int total = 0;
        // O(s), where s is the number of elements after operations
        while (!st.empty()) {
            total += st.top();
            st.pop();
        }
        return total;
    }
};