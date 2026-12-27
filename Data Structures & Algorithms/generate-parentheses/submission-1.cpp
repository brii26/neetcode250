class Solution {
public:
    vector<string> generateParenthesis(int n) {
        string path = "";
        vector<string> paths;
        backtrack(paths, path, n, 0);
        return paths;
    }

    void backtrack(vector<string>& paths, string& path, int n, int state) {
        // base state

        // not possible state > n/2 and invalid path < 0
        if (state < 0 || state > n) return;

        // if all () compensate each other and length is 2n which is true
        if (path.size() == 2*n) {
            if (state == 0) {
                paths.push_back(path);
            }
            return;
        }

        // (
        path.push_back('(');
        backtrack(paths, path, n, state+1);
        path.pop_back();

        // )
        path.push_back(')');
        backtrack(paths, path, n, state-1);
        path.pop_back();
    }
};
