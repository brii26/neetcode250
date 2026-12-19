class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        // keep a pair of stck 
        // first -> index
        // scond -> height

        // then we iterate thorgh n, which n is heights size, 

        // under some constraint: 
        // 1. if it improves or stack is empty just push the element ijnside
        // 2. if it has the same value (no improve) just ignore
        // 3. if the height decrease (no impprove other way), we calculate the prev, til the prev to the next improves or the stack is empty
        // 4. edge case if everything imrpvoes stack would never pops within iteration we'll handle that outside the main loop

        stack<pair<int,int>> st;
        int max_value = 0;
        int n = heights.size();

        for (int i = 0 ; i < n ; i++) {
            int height = heights[i];
            int start = i;

            // base case
            if (st.empty() || height > st.top().second) {
                st.push({start,height});
                continue;
            }

            // if no improvement same value
            if (height == st.top().second) continue;

            // if no improvement decreasing value
            while (!st.empty() && st.top().second > height) {
                auto [prevStart, prevHeight] = st.top();
                st.pop();
                start = prevStart; // so can maintain area beneath of the previous bar
                max_value = max(max_value, (i-prevStart)*prevHeight);
            }
            st.push({start,height});
        }

        // handle if everything stagnant or improves
        while (!st.empty()) {
            auto [prevStart, prevHeight] = st.top();
            st.pop();
            max_value = max(max_value, (n-prevStart) * prevHeight);
        }

        return max_value;
    }
};
