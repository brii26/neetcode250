class Solution {
public:
    int numRescueBoats(vector<int>& people, int limit) {
        sort(people.begin(),people.end());

        int l = 0 ; 
        int r = people.size()-1;
        int count = 0;
        
        while (l <= r){
            if (l == r) {
                count++;
                break;
            }
            int weight = people[r] + people[l];
            if (weight > limit) {
                r--;
            } else {
                l++;
                r--;
            }
            count++;
        }
        return count;
    }
};