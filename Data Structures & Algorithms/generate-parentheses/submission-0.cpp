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
        cout<<path<<endl;

        // not possible state > n/2 and invalid path < 0
        cout<<state<<endl;
        if (state < 0) return;
        cout<<"hahaha"<<endl;

        // if all () compensate each other and length is 2n which is true
        cout<<path.size()<<endl;
        if (path.size() == 2*n) {
            cout<<state<<endl;
            if (state == 0) {
                paths.push_back(path);
                cout<<"oioi"<<endl;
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
