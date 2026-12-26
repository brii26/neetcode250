class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        // keep track on current gas 
        // if imposible just restrt from the next index
        // keep track on remaining gas so far vs current selisih gas shift index kalo lebih gede
        // iteration using 2n, while still modn on the index

        int n = gas.size();
        int gas_storage = 0;
        int start_index = 0;
        for (int i = 0 ; i < 2*n ; i++) {
            // base case if impossible
            gas_storage += gas[i%n];
            if (gas_storage < cost[i%n]) {
                if (i+1 < n) {
                    start_index = i+1;
                    gas_storage = 0;
                    continue;
                } else {
                    break;
                }
            } else {
                gas_storage -= cost[i%n];
            }
            if (start_index == i%n && i >= n) {
                cout<<start_index<< " == " <<i<<endl;
                return start_index;
            }
        }

        return -1;
    }
};
