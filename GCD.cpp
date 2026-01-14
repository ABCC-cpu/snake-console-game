#include <conio.h>
#include <iostream>
#include <windows.h>
#include <vector>
#include <algorithm>
using namespace std;

void iN(int& dir) {
    if (_kbhit()) {
        char ch = _getch();
        if (ch == 'a' and dir != 2) {
            dir = 1;
        }
        else if (ch == 'd' and dir != 1){
            dir = 2;
        }
        else if (ch == 'w' and dir != 4) {
            dir = 3;
        }
        else if (ch == 's' and dir != 3){
            dir = 4;
        }
        else if (ch == 'x') {
            exit(0);
        }
    }
}
vector<vector<char>> matrix(int w, int h, vector<pair<int, int>>& sb, int fx, int fy) {
    vector<vector<char>> res(h, vector<char>(w, ' '));
    res[fy][fx] = 'F';
    res[sb[0].second][sb[0].first] = 'O';
    for (int i = 1; i < sb.size(); i++) {
        res[sb[i].second][sb[i].first] = 'o';
    }
    return res;
}
void oU(vector<vector<char>> matr, int score) {
    system("cls");
    int h = matr.size();
    int w = matr[0].size();
    for (int i = 0; i < w + 2; i++) {
        cout << "#";
    }
    cout << endl;
    for (int i = 0; i < h; i++) {
        cout << "#";
        for (int j = 0; j < w; j++) {
            cout << matr[i][j];
        }
        cout << "#" << endl;
    }
    for (int i = 0; i < w + 2; i++) {
        cout << "#";
    }
    cout << endl << "Score: " << score;
}

bool logic(vector<pair<int, int>>& sb, int& fx, int& fy, int dir, int w, int h, int& score, bool wp) {
    pair<int, int> tpp = sb[sb.size() - 1];
    for (int i = int(sb.size()) - 1; i > 0; i--) {
        sb[i] = sb[i - 1];
    }
    if (dir == 1) {
        sb[0].first -= 1;
    }
    else if (dir == 2) {
        sb[0].first += 1;
    }
    else if (dir == 3) {
        sb[0].second -= 1;
    }
    else if (dir == 4) {
        sb[0].second += 1;
    }
    if (!wp) {
        if (sb[0].first < 0 or sb[0].first >= w or sb[0].second < 0 or sb[0].second >= h) {
            return false;
        }
    }
    else {
        if (sb[0].first >= w) {
            sb[0].first = 0;
        }
        else if (sb[0].first < 0) {
            sb[0].first = w - 1;
        }
        if (sb[0].second >= h) {
            sb[0].second = 0;
        }
        else if (sb[0].second < 0) {
            sb[0].second = h - 1;
        }
    }
    if (sb[0].first == fx and sb[0].second == fy) {
        score += 1;
        fx = rand() % w;
        fy = rand() % h;
        pair<int, int> p = { fx, fy };
        while (find(sb.begin(), sb.end(), p) != sb.end()) {
            fx = rand() % w;
            fy = rand() % h;
        }
        sb.push_back(tpp);
    }
    for (int i = 1; i < sb.size(); i++) {
        if (sb[i] == sb[0]) {
            return false;
        }
    }
    return true;
}

int main() {
    int w;
    int h;
    int speed;
    char wpchoise;
    cout << "Controls:" << endl
        << "     W - up" << endl
        << "     D - right" << endl
        << "     S - down" << endl
        << "     A - left" << endl
        << "     X - end game" << endl;
    cout << "Press any key to continue.";
    _getch();

    system("cls");
    cout << "Input field`s width (3 - 150, including all): ";
    cin >> w;
    cout << "Input field`s height (3 - 35, including all): ";
    cin >> h;
    cout << "Input duration of one turn (milliseconds): ";
    cin >> speed;
    cout << "Wrap around field borders? (y/n): ";
    cin >> wpchoise;
    system("cls");
    cout << "WARNING: The game screen can blink and you can see vertical stick." << endl
        << "ADVICE: For more comfort make game full screen." << endl;
    cout << "Press any key to start the game.";
    _getch();
    system("cls");
    for (int i = 0; i < 20; i++) {
        cout << "Game is loading";
        for (int j = 0; j < (i % 4); j++) {
            cout << '.';
        }
        cout << endl << "[";
        for (int k = 0; k < 20; k++) {
            cout << (k <= i ? '=' : ' ');
        }
        cout << "] " << endl << "         " << (i + 1) * 5 << "%";
        Sleep(250);
        system("cls");
    }
    bool wp = tolower(wpchoise) == 'y' ? true : false;
    vector<pair<int, int>> sb = { {0, 0}, {0, 0} };
    int fx = rand() % w;
    int fy = rand() % h;
    int score = 0;
    int dir = 0;
    while (true) {
        oU(matrix(w, h, sb, fx, fy), score);
        iN(dir);
        if (dir != 0 and !logic(sb, fx, fy, dir, w, h, score, wp)) {
            system("cls");
            cout << "Game over! Your score: " << score;
            break;
        }
        Sleep(speed);
    }

    return 0;
}