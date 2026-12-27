
class Solution {
private:
    int rows[9] = {0};
    int cols[9] = {0};
    int boxes[9] = {0};
    vector<pair<int, int>> empties;

    bool backtrack(vector<vector<char>>& board, int idx) {
        if (idx == empties.size()) return true;

        int r = empties[idx].first;
        int c = empties[idx].second;
        int b = (r / 3) * 3 + (c / 3);
        int mask = rows[r] | cols[c] | boxes[b];

        for (int d = 0; d < 9; ++d) {
            int bit = 1 << d;
            if (!(mask & bit)) {
                board[r][c] = '1' + d;
                rows[r] |= bit;
                cols[c] |= bit;
                boxes[b] |= bit;

                if (backtrack(board, idx + 1)) return true;

                board[r][c] = '.';
                rows[r] ^= bit;
                cols[c] ^= bit;
                boxes[b] ^= bit;
            }
        }
        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (board[r][c] == '.') {
                    empties.push_back({r, c});
                } else {
                    int bit = 1 << (board[r][c] - '1');
                    int b = (r / 3) * 3 + (c / 3);
                    rows[r] |= bit;
                    cols[c] |= bit;
                    boxes[b] |= bit;
                }
            }
        }
        backtrack(board, 0);
    }
};