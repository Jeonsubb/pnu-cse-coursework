/*
* 변수는 단일 문자/대문자, 연산자는 >, >= 사용 가능

*/
#include <iostream>
#include <memory>
#include <cstring>
#include <string>
#include <vector>
#include <exception>
#include <cctype> 
#include <ctime>
#include <cstdlib>

using namespace std;

//--- 실행시 예외: 스택이 비어 있음 ---//
class EmptyStackException : public std::exception {
public:
    const char* what() const noexcept override {
        return " 빈 Stack.";
    }
};

//--- 실행시 예외: 스택이 가득 참 ---//
class OverflowStackException : public std::exception {
public:
    const char* what() const noexcept override {
        return "full Stack.";
    }
};

template <class T>
class Stack {
public:
    Stack(int stackCapacity = 4);
    bool IsFull() const;
    bool IsEmpty() const;
    T& Peek() const; //스택 top요소 
    void Push(const T& item); //스택 안으로
    T Pop(); //스택에서 밖으로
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
bool Stack<T>::IsFull() const {
    return top == capacity - 1;
}

template <class T>
bool Stack<T>::IsEmpty() const {
    return top == -1;
}

template <class T>
T& Stack<T>::Peek() const {
    if (IsEmpty()) throw EmptyStackException();
    return stack[top];
}

template <class T>
void Stack<T>::Push(const T& item) {
    if (IsFull()) throw OverflowStackException();
    stack[++top] = item;
}

template <class T>
T Stack<T>::Pop() {
    if (IsEmpty()) throw EmptyStackException();
    return stack[top--];
}


typedef vector<string> Expr; 
typedef string Token; //토큰을 문자열로

int index = 0;
int inputData[26] = { 0 }; //변수들 저장

string NextToken(const string& e) {
    /*
    * 연산자: ==, != 등 처리
    * 변수명 처리면 best of best!!!
    */
    while (index < e.length() && e[index] == ' ') index++; //공백을 무시

    if (index >= e.length()) return "#"; //끝이면 #을 반환

    // 현재 문자를 확인
    char currentChar = e[index];
    index++;  // 다음 문자로 이동

    if (isalpha(currentChar)) {
        return string(1, currentChar); //변수는 1글자씩을 반환
    }
    
    // 연산자인 경우
    string token(1, currentChar);

    // 다중 문자 연산자 처리
    if (index < e.length()) {
        char nextChar = e[index];
        if ((currentChar == '<' || currentChar == '>' || currentChar == '=' || currentChar == '!') && nextChar == '=') {
            // 두 문자 연산자 (<=, >=, ==, !=)
            token += nextChar;
            index++;  // 추가 문자 처리
        }
        else if (currentChar == '&' && nextChar == '&') {
            // 논리 연산자 &&
            token += nextChar;
            index++;  // 추가 문자 처리
        }
        else if (currentChar == '|' && nextChar == '|') {
            // 논리 연산자 ||
            token += nextChar;
            index++;  // 추가 문자 처리
        }
    }

    // 최종 연산자 또는 변수 반환
    return token;

}

bool isOperand(const string& x) {
    return (x.size() == 1 && isalpha(x[0]));
}

int isp(const string& a) {
    if (a == "#") return 8;
    if (a == "(") return 8;
    if (a == "!" || a == "u-") return 1;
    if (a == "*" || a == "/" || a == "%") return 2;
    if (a == "+" || a == "-") return 3;
    if (a == "<" || a == ">" || a == "<=" || a == ">=") return 4;
    if (a == "==" || a == "!=") return 5;
    if (a == "&&") return 6;
    if (a == "||") return 7;
    return 9; // Not an operator
}

int icp(const string& a) {
    if (a == "(") return 0;
    if (a == "!" || a == "u-") return 1;
    if (a == "*" || a == "/" || a == "%") return 2;
    if (a == "+" || a == "-") return 3;
    if (a == "<" || a == ">" || a == "<=" || a == ">=") return 4;
    if (a == "==" || a == "!=") return 5;
    if (a == "&&") return 6;
    if (a == "||") return 7;
    return 9; // Not an operator
}

void stringAdd(Expr& ex, const string& str) {
    ex.push_back(str);
}

Expr Postfix(const string& e) {
    Stack<Token> operators(30); // 연산자 스택
    operators.Push("#"); // 스택 시작 기호
    Expr postfix; // 후위 표기 저장소
    string token;
    index = 0;
    string prevToken = ""; // 이전 토큰 추적을 위한 변수

    // 토큰이 "#"이 나올 때까지 계속 반복
    for (token = NextToken(e); token != "#"; token = NextToken(e)) {
        if (isOperand(token)) {
            // 피연산자는 바로 후위 표기식에 추가
            postfix.push_back(token);
            prevToken = token; // 이전 토큰 갱신
        }
        else if (token == ")") {
            // ")"가 나오면 "("가 나올 때까지 스택에서 pop
            while (operators.Peek() != "(") {
                postfix.push_back(operators.Pop());
            }
            operators.Pop(); // "(" 제거
            prevToken = token; // 이전 토큰 갱신
        }
        else if (token == "(") {
            // "("는 스택에 push
            operators.Push(token);
            prevToken = token; // 이전 토큰 갱신
        }
        else { 
            //단항 연산자인지 확인
            bool isTrue = false;
            if (token == "-" || token == "!") {
                if (prevToken == "" || prevToken == "(" || (!isOperand(prevToken) && prevToken != ")")) {
                    //단항 연산자임을 확인
                    isTrue = true;
                    if (token == "-") {
                        token = "u-"; //단항 마이너스를 'u-'로 표시
                    }
                }
            }

            //스택의 연산자가 현재 연산자보다 우선순위가 높거나 같으면 pop
            while (isp(operators.Peek()) <= icp(token)) {
                postfix.push_back(operators.Pop());
            }
            operators.Push(token); //현재 연산자를 스택에 push
            prevToken = token; //이전 토큰 갱신
        }
    }

    //남은 연산자 모두 스택에서 pop
    while (operators.Peek() != "#") {
        postfix.push_back(operators.Pop());
    }

    return postfix; //후위 표기식 반환
}

void Eval(const Expr e) {
    /*
postfix expression e를 evaluate한다.
토큰은 operator, operand 또는 #이고 마지막 토큰은 #이다.
함수 NextToken()이 e 로부터 다음 토큰을 가져온다.
변수 값은 난수로 생성된 inputData[] 배열 값을 사용하여 가져 온다.
*/

    Stack<int> calcStack(30); // 계산 스택
    srand(static_cast<unsigned int>(time(0)));  // 난수 시드 설정

    //변수 값 초기화 (0~99 사이의 난수)
    for (int i = 0; i < 26; i++) {
        inputData[i] = rand() % 100;
    }

    for (const string& token : e) {
        if (isOperand(token)) {
            //변수에 해당하는 값을 inputData 배열에서 가져옴
            int value = inputData[token[0] - 'A'];
            calcStack.Push(value);
        }
        else {
            int result = 0;

            if (token == "!") {
                // 단항 연산자 처리
                if (calcStack.IsEmpty()) throw runtime_error("Empty Stack");
                int operand = calcStack.Pop();
                result = !operand;
            }
            else if (token == "u-") {
                // 단항 마이너스 처리
                if (calcStack.IsEmpty()) throw runtime_error("Empty Stack");
                int operand = calcStack.Pop();
                result = -operand;
            }
            else {
                // 이항 연산자 처리
                if (calcStack.IsEmpty()) throw runtime_error("Empty Stack");
                int op2 = calcStack.Pop();  // 두 번째 피연산자
                if (calcStack.IsEmpty()) throw runtime_error("Empty Stack");
                int op1 = calcStack.Pop();  // 첫 번째 피연산자

                // 이항 연산자 처리
                if (token == "+") result = op1 + op2;
                else if (token == "-") result = op1 - op2;
                else if (token == "*") result = op1 * op2;
                else if (token == "/") {
                    if (op2 == 0) throw runtime_error("Division by zero");
                    result = op1 / op2;
                }
                else if (token == "%") {
                    if (op2 == 0) throw runtime_error("Modulo by zero");
                    result = op1 % op2;
                }
                else if (token == ">") result = (op1 > op2) ? 1 : 0;
                else if (token == ">=") result = (op1 >= op2) ? 1 : 0;
                else if (token == "<") result = (op1 < op2) ? 1 : 0;
                else if (token == "<=") result = (op1 <= op2) ? 1 : 0;
                else if (token == "==") result = (op1 == op2) ? 1 : 0;
                else if (token == "!=") result = (op1 != op2) ? 1 : 0;
                else if (token == "&&") result = (op1 && op2) ? 1 : 0;
                else if (token == "||") result = (op1 || op2) ? 1 : 0;

                calcStack.Push(result);  //결과를 스택에 다시 넣음
            }
        }
    }

  
    cout << "result: " << calcStack.Pop() << endl;

}

enum class Expressions {
    Exit, E1, E2, E3, E4, E5, E6, E7, E8, E9, E10, E11
};

std::string expressionToString(Expressions expression) {
    switch (expression) {
    case Expressions::E1: return "A/B-C+D*E-A*C";
    case Expressions::E2: return "(((A/B)-C)+(D*E))-(A*C)";
    case Expressions::E3: return "A*B*C";
    case Expressions::E4: return "-A+B-C+D";
    case Expressions::E5: return "A*-B+C";
    case Expressions::E6: return "(A+B)*D+E/(F+A*D)+C";
    case Expressions::E7: return "A&&B||C||!(E>F)";
    case Expressions::E8: return "!(A&&!((B<C)||(C>D)))||(E<E)";
    case Expressions::E9: return "A*B/C";
    case Expressions::E10: return "A/B-C+D*E-A*C";
    case Expressions::E11: return "A*(B+C)/D-G";
    default: return "Unknown";
    }
}

Expressions SelectExpression() {
    int choice;
    cout << "1:E1,2:E2,3:E3,4:E4,5:E5,6:E6,7:E7,8:E8,9:E9,10:E10,11:E11,0:Exit\n";
    cout << "번호: ";
    cin >> choice;
    return static_cast<Expressions>(choice);
}

void toPostfix(const string& infixString) {
    cout << endl << "infix 표기의 expression 입력: " << infixString << endl;
    
    Expr postfix = Postfix(infixString);
    
    cout << "Postfix 표기의 expression 입력: ";
    
    for (const auto& token : postfix) {
        cout << token << " ";
    }
    cout << endl;
    
    Eval(postfix);
    
}

int main() {

    Expressions menu;
    string infix;
    while (true) {
        try {
            menu = SelectExpression();
            switch (menu) {
            case Expressions::E1: {
                infix = expressionToString(Expressions::E1);
                toPostfix(infix);
                break;
            }
            case Expressions::E2: {
                infix = expressionToString(Expressions::E2);
                toPostfix(infix);
                break;
            }
            case Expressions::E3: {
                infix = expressionToString(Expressions::E3);
                toPostfix(infix);
                break;
            }
            case Expressions::E4: {
                infix = expressionToString(Expressions::E4);
                toPostfix(infix);
                break;
            }
            case Expressions::E5: {
                infix = expressionToString(Expressions::E5);
                toPostfix(infix);
                break;
            }
            case Expressions::E6: {
                infix = expressionToString(Expressions::E6);
                toPostfix(infix);
                break;
            }
            case Expressions::E7: {
                infix = expressionToString(Expressions::E7);
                toPostfix(infix);
                break;
            }
            case Expressions::E8: {
                infix = expressionToString(Expressions::E8);
                toPostfix(infix);
                break;
            }
            case Expressions::E9: {
                infix = expressionToString(Expressions::E9);
                toPostfix(infix);
                break;
            }
            case Expressions::E10: {
                infix = expressionToString(Expressions::E10);
                toPostfix(infix);
                break;
            }
            case Expressions::E11: {
                infix = expressionToString(Expressions::E11);
                toPostfix(infix);
                break;
            }
            case Expressions::Exit:
                return 0;
            }

        }
        catch (const EmptyStackException& e) {
            cout << "스택 empty 예외 : " << e.what() << endl;
        }
        catch (const OverflowStackException& e) {
            cout << "스택 overflow 예외: " << e.what() << endl;
        }
        catch (...) {
            cout << "An unknown exception occurred." << endl;
        }
    }
}