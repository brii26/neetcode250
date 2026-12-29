class Solution {
public:
    bool exist(vector<vector<char>>& board, string word) {
        // back track maintain index and word, if index == word.size()-1 return true
        bool exist = false;
        int row = board.size();
        int col = board[0].size();
        for (int r = 0; r < row ; r++) {
            for (int c = 0 ; c < col; c++) {
                if (board[r][c] == word[0]) {
                    traverse(r,c,board,word,exist,0);
                    if (exist) return true;
                }
            }
        }
        return false;
    }

    void traverse(int r, int c, vector<vector<char>>& board, string& word, bool& exist, int idx) {
        // cout<<idx<<endl;
        // check if out of bound
        if (r < 0 || r >= board.size() || c < 0 || c >= board[0].size()) return;

        // prune if not equal
        if (board[r][c] != word[idx]) {
            return;
        }
        // cout<<"idx: "<<idx<<" "<<board[r][c]<<endl;
        // early return if idx reach its edge
        if (idx == word.size()-1) {
            exist = true;
            return;
        }

        // up,down,left,right
        char saved = board[r][c];
        board[r][c] = '#';
        traverse(r-1,c,board,word,exist,idx+1);
        traverse(r+1,c,board,word,exist,idx+1);
        traverse(r,c-1,board,word,exist,idx+1);
        traverse(r,c+1,board,word,exist,idx+1);
        board[r][c] = saved;
    }
};
