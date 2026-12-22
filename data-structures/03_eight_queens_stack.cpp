/*
* backtracking 알고리즘
* 1. 8-Queen 문제로 8x8 배열에 8개의 Queen을 가로, 세로, 대각선으로 collision이 발생하게 배치
* 2. 1개의 해를 구하는 경우 선택 실행 > enum으로 메뉴 구현
* 3. 92개의 해를 모두 구하는 경우 선택 실행 > enum으로 메뉴 구현
* stack은 template으로 예외 클래스를 구현하여 throw, try {] catch(){} 구현
* recursive 알고리즘으로 구현하면 안되며 stack을 사용한 non-recursive 알고리즘 구현
* nextMove() 함수를 사용하여 구현 필수
* 후속실습 대상: knight를 8x8에 collision 없이 최대 배치할 때 최대 갯수를 구하는 문제에 도전
*/


#include <iostream>
#include <cstring>  // memset 사용을 위해 필요
#define ROW 8
#define COL 8

using namespace std;

//체스판의 좌표를 나타냄
class Point {
public:
    int ix, iy;
    Point(int x = 0, int y = 0) : ix(x), iy(y) {}
};

//예외 클래스
class StackFullException : public exception {
public:
    const char* what() const throw() {
        return "Stack is full!";
    }
};

class StackEmptyException : public exception {
public:
    const char* what() const throw() {
        return "Stack is empty!";
    }
};

//스택 템플릿 클래스
template <class T>
class Stack {
public:
    Stack(int stackCapacity = 10);
    ~Stack();
    bool IsEmpty() const;
    T& Top() const;
    void Push(const T& item);
    T Pop();
private:
    T* stack;
    int top;
    int capacity;
};

template <class T>
Stack<T>::Stack(int stackCapacity) : capacity(stackCapacity), top(-1) {
    stack = new T[capacity];
}

template <class T>
Stack<T>::~Stack() {
    delete[] stack;
}

template <class T>
bool Stack<T>::IsEmpty() const {
    return top == -1;
}

template <class T>
T& Stack<T>::Top() const {
    if (IsEmpty()) throw StackEmptyException();
    return stack[top];
}

template <class T>
void Stack<T>::Push(const T& item) {
    if (top == capacity - 1) throw StackFullException();
    stack[++top] = item;
}

template <class T>
T Stack<T>::Pop() {
    if (IsEmpty()) throw StackEmptyException();
    return stack[top--];
}

//가로 체크
bool checkRow(int d[][COL], int crow) {
    for (int i = 0; i < COL; i++) {
        if (d[crow][i] == 1) return false;
    }
    return true;
}
//세로 체크
bool checkCol(int d[][COL], int ccol) {
    for (int i = 0; i < ROW; i++) {
        if (d[i][ccol] == 1) return false;
    }
    return true;
}
//대각선 체크
bool checkDiagSW(int d[][COL], int cx, int cy) { 
    for (int i = 0; i < ROW; i++) {
        if ((cx - i >= 0 && cy - i >= 0 && d[cx - i][cy - i] == 1) ||
            (cx - i >= 0 && cy + i < COL && d[cx - i][cy + i] == 1)) {
            return false;
        }
    }
    return true;
}

bool checkDiagSE(int d[][COL], int cx, int cy) { 
    for (int i = 0; i < ROW; i++) {
        if ((cx + i < ROW && cy - i >= 0 && d[cx + i][cy - i] == 1) ||
            (cx + i < ROW && cy + i < COL && d[cx + i][cy + i] == 1)) {
            return false;
        }
    }
    return true;
}

//이동 가능한지 체크
bool checkMove(int d[][COL], int x, int y) {
    return checkRow(d, x) && checkCol(d, y) && checkDiagSW(d, x, y) && checkDiagSE(d, x, y);
}

//다음 위치 찾는 함수
int nextMove(int d[][COL], int row, int& col) {
    // (checkMove(d, row, nextCol))를 사용하여 구현
    
    for (int i = col; i < COL; i++) {
        if (checkMove(d, row, i)) {
            col = i;
            return true;
        }
    }
    return false;
}

//체스판 출력
void showQueens(int data[][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            cout << (data[i][j] == 1 ? "Q " : ". ");
        }
        cout << endl;
    }
    cout << endl;
}

//문제 해결 함수
int solveQueen(int d[][COL], bool findAll) {
    int solutions = 0;
    Stack<Point> st(100); 
    int ix = 0, iy = 0;

    while (true) {
        while (ix < ROW) {
            bool found = nextMove(d, ix, iy);
            if (found) {
                d[ix][iy] = 1; //퀸을 표시
                st.Push(Point(ix, iy)); //스택에 저장
                ix++;   
                iy = 0; 
            }
            else {
                if (st.IsEmpty()) return solutions; //더 이상 갈 수 없으면 종료 -> 모든 간으한 위치 
                Point p = st.Pop(); //백트래킹
                d[p.ix][p.iy] = 0;
                ix = p.ix;
                iy = p.iy + 1;
            }
        }

        //해를 찾았을 때
        solutions++;
        showQueens(d);
        if (!findAll) return solutions; 

        
        if (st.IsEmpty()) return solutions; //백트레킹
        Point p = st.Pop();
        d[p.ix][p.iy] = 0;
        ix = p.ix;
        iy = p.iy + 1;
    }
}

//메뉴 옵션을 위한 enum
enum MenuOption { FIND_ONE_SOLUTION = 1, FIND_ALL_SOLUTIONS, EXIT };

int main() {
    int board[ROW][COL] = { 0 };
    MenuOption choice;
    int input;

    while (true) {
        cout << "1. Find One Solution\n2. Find All Solutions\n3. Exit\n";
        cout << "Choose an option: ";
        cin >> input;
        choice = static_cast<MenuOption>(input);

        switch (choice) {
        case FIND_ONE_SOLUTION: {
            memset(board, 0, sizeof(board));
            cout << "Finding one solution...\n";
            solveQueen(board, false);
            break;
        }
        case FIND_ALL_SOLUTIONS: {
            memset(board, 0, sizeof(board));
            cout << "Finding all solutions...\n";
            int totalSolutions = solveQueen(board, true);
            cout << "Total solutions: " << totalSolutions << endl;
            break;
        }
        case EXIT:
            cout << "Exiting...\n";
            return 0;
        default:
            cout << "Invalid option. Try again.\n";
        }
    }

    return 0;
}
