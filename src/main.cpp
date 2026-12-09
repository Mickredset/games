#include <iostream>
#include <vector>
#include <array>
#include <limits>
#include <string>

using namespace std;

const int N = 8;
using Board = array<array<char, N>, N>;

struct Move {
    int fr, fc;
    int tr, tc;
    int cr, cc;
    bool capture;
};

bool inside(int r, int c) {
    return r >= 0 && r < N && c >= 0 && c < N;
}

bool isWhite(char p) { return p == 'w' || p == 'W'; }
bool isBlack(char p) { return p == 'b' || p == 'B'; }
bool isKing(char p) { return p == 'W' || p == 'B'; }

bool isColor(char p, char color) {
    if (color == 'w') return isWhite(p);
    return isBlack(p);
}

bool isEnemyPiece(char q, char p) {
    return (isWhite(p) && isBlack(q)) || (isBlack(p) && isWhite(q));
}

char opposite(char color) {
    return color == 'w' ? 'b' : 'w';
}

bool readPair(int& r, int& c, const string& prompt) {
    while (true) {
        cout << prompt;
        if (!(cin >> r >> c)) {
            if (cin.eof()) {
                cout << '\n';
                return false;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter two numbers.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (r == -1 && c == -1) return false;
        if (!inside(r, c)) {
            cout << "Coordinates must be from 0 to 7.\n";
            continue;
        }
        return true;
    }
}

Board initBoard() {
    Board b{};
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < N; ++c)
            b[r][c] = '.';

    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < N; ++c)
            if ((r + c) % 2 == 1)
                b[r][c] = 'b';

    for (int r = 5; r < N; ++r)
        for (int c = 0; c < N; ++c)
            if ((r + c) % 2 == 1)
                b[r][c] = 'w';

    return b;
}

void printBoard(const Board& board) {
    cout << "\n    0 1 2 3 4 5 6 7\n";
    for (int r = 0; r < N; ++r) {
        cout << r << "  ";
        for (int c = 0; c < N; ++c) {
            cout << board[r][c] << ' ';
        }
        cout << '\n';
    }
    cout << "Legend: w = white, b = black, W/B = king.\n";
}

vector<Move> getCapturesForPiece(const Board& board, int r, int c) {
    vector<Move> res;
    if (!inside(r, c) || board[r][c] == '.') return res;

    char p = board[r][c];
    int dirs[2] = {-1, 1};

    if (!isKing(p)) {
        for (int dr : dirs) {
            for (int dc : dirs) {
                int mr = r + dr;
                int mc = c + dc;
                int tr = r + 2 * dr;
                int tc = c + 2 * dc;

                if (!inside(mr, mc) || !inside(tr, tc)) continue;

                if (isEnemyPiece(board[mr][mc], p) && board[tr][tc] == '.') {
                    res.push_back({r, c, tr, tc, mr, mc, true});
                }
            }
        }
    } else {
        for (int dr : dirs) {
            for (int dc : dirs) {
                int er = -1, ec = -1;

                for (int step = 1; ; ++step) {
                    int nr = r + dr * step;
                    int nc = c + dc * step;

                    if (!inside(nr, nc)) break;

                    char q = board[nr][nc];

                    if (q == '.') {
                        if (er != -1) {
                            res.push_back({r, c, nr, nc, er, ec, true});
                        }
                        continue;
                    }

                    if (er == -1) {
                        if (isEnemyPiece(q, p)) {
                            er = nr;
                            ec = nc;
                            continue;
                        }
                        break;
                    }

                    break;
                }
            }
        }
    }

    return res;
}

vector<Move> getNormalMovesForPiece(const Board& board, int r, int c) {
    vector<Move> res;
    if (!inside(r, c) || board[r][c] == '.') return res;

    char p = board[r][c];
    int dirs[2] = {-1, 1};

    if (!isKing(p)) {
        int dr = isWhite(p) ? -1 : 1;
        for (int dc : dirs) {
            int nr = r + dr;
            int nc = c + dc;
            if (inside(nr, nc) && board[nr][nc] == '.') {
                res.push_back({r, c, nr, nc, -1, -1, false});
            }
        }
    } else {
        for (int dr : dirs) {
            for (int dc : dirs) {
                for (int step = 1; ; ++step) {
                    int nr = r + dr * step;
                    int nc = c + dc * step;

                    if (!inside(nr, nc)) break;

                    if (board[nr][nc] == '.') {
                        res.push_back({r, c, nr, nc, -1, -1, false});
                    } else {
                        break;
                    }
                }
            }
        }
    }

    return res;
}

vector<Move> getAllMoves(const Board& board, char color) {
    vector<Move> captures;

    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            if (!isColor(board[r][c], color)) continue;
            vector<Move> pieceCaptures = getCapturesForPiece(board, r, c);
            captures.insert(captures.end(), pieceCaptures.begin(), pieceCaptures.end());
        }
    }

    if (!captures.empty()) return captures;

    vector<Move> moves;
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            if (!isColor(board[r][c], color)) continue;
            vector<Move> pieceMoves = getNormalMovesForPiece(board, r, c);
            moves.insert(moves.end(), pieceMoves.begin(), pieceMoves.end());
        }
    }

    return moves;
}

vector<Move> filterByFrom(const vector<Move>& moves, int fr, int fc) {
    vector<Move> res;
    for (const Move& m : moves) {
        if (m.fr == fr && m.fc == fc) {
            res.push_back(m);
        }
    }
    return res;
}

bool hasMoveTo(const vector<Move>& moves, int tr, int tc, Move& out) {
    for (const Move& m : moves) {
        if (m.tr == tr && m.tc == tc) {
            out = m;
            return true;
        }
    }
    return false;
}

void printMoves(const vector<Move>& moves) {
    if (moves.empty()) {
        cout << "none\n";
        return;
    }

    for (const Move& m : moves) {
        cout << "(" << m.tr << "," << m.tc << ")";
        if (m.capture) cout << "*";
        cout << ' ';
    }
    cout << '\n';
}

void applyMove(Board& board, const Move& m) {
    char p = board[m.fr][m.fc];

    board[m.fr][m.fc] = '.';
    if (m.capture) {
        board[m.cr][m.cc] = '.';
    }
    board[m.tr][m.tc] = p;

    if (board[m.tr][m.tc] == 'w' && m.tr == 0) {
        board[m.tr][m.tc] = 'W';
    }
    if (board[m.tr][m.tc] == 'b' && m.tr == 7) {
        board[m.tr][m.tc] = 'B';
    }
}

int main() {
    ios::sync_with_stdio(false);

    Board board = initBoard();
    char current = 'w';
    bool continuation = false;
    int contR = -1, contC = -1;

    cout << "Console checkers for two players.\n";
    cout << "White is at the bottom, Black is at the top. White moves first.\n";
    cout << "Enter coordinates as: row column, for example 5 2.\n";
    cout << "Enter -1 -1 to quit.\n";

    while (true) {
        printBoard(board);
        cout << (current == 'w' ? "White turn.\n" : "Black turn.\n");

        vector<Move> legalMoves;

        if (continuation) {
            legalMoves = getCapturesForPiece(board, contR, contC);

            if (legalMoves.empty()) {
                current = opposite(current);
                continuation = false;
                continue;
            }

            cout << "You must continue capturing with the piece at ("
                 << contR << ", " << contC << ").\n";
            cout << "Possible moves: ";
            printMoves(legalMoves);

            int tr, tc;
            Move chosen;

            while (true) {
                if (!readPair(tr, tc, "Enter target: ")) return 0;
                if (hasMoveTo(legalMoves, tr, tc, chosen)) break;
                cout << "Not allowed. Possible moves: ";
                printMoves(legalMoves);
            }

            applyMove(board, chosen);

            vector<Move> next = getCapturesForPiece(board, chosen.tr, chosen.tc);
            if (!next.empty()) {
                continuation = true;
                contR = chosen.tr;
                contC = chosen.tc;
                cout << "This piece can capture more.\n";
            } else {
                continuation = false;
                current = opposite(current);
            }

            continue;
        }

        legalMoves = getAllMoves(board, current);

        if (legalMoves.empty()) {
            cout << "No legal moves. "
                 << (current == 'w' ? "Black wins!" : "White wins!")
                 << '\n';
            break;
        }

        bool hasCapture = false;
        for (const Move& m : legalMoves) {
            if (m.capture) {
                hasCapture = true;
                break;
            }
        }

        if (hasCapture) {
            cout << "Capture is available: you must capture.\n";
        }

        int fr, fc;
        vector<Move> pieceMoves;

        while (true) {
            if (!readPair(fr, fc, "Enter piece: ")) return 0;

            if (!isColor(board[fr][fc], current)) {
                cout << "This is not your piece.\n";
                continue;
            }

            pieceMoves = filterByFrom(legalMoves, fr, fc);
            if (pieceMoves.empty()) {
                cout << "This piece has no legal moves now.\n";
                continue;
            }

            break;
        }

        cout << "Possible moves: ";
        printMoves(pieceMoves);

        int tr, tc;
        Move chosen;

        while (true) {
            if (!readPair(tr, tc, "Enter target: ")) return 0;
            if (hasMoveTo(pieceMoves, tr, tc, chosen)) break;
            cout << "Not allowed. Possible moves: ";
            printMoves(pieceMoves);
        }

        applyMove(board, chosen);

        if (chosen.capture) {
            vector<Move> next = getCapturesForPiece(board, chosen.tr, chosen.tc);
            if (!next.empty()) {
                continuation = true;
                contR = chosen.tr;
                contC = chosen.tc;
                cout << "This piece can capture more.\n";
            } else {
                continuation = false;
                current = opposite(current);
            }
        } else {
            current = opposite(current);
        }
    }

    return 0;
}