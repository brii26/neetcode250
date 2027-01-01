class Solution {
public:
    int calPoints(vector<string>& operations) {
        stack<int> st;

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
        while (!st.empty()) {
            total += st.top();
            st.pop();
        }
        return total;
    }
};