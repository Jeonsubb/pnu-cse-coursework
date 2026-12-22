//소스 코드2.5: Polynomial 클래스
/*
* +, -, *, << , >> operator를 사용한 버젼으로 구현한다.
* template 버젼으로 구현: T coef;
* sub와 Mult(), Eval()를 구현한다
*/

#include <vector>
#include <algorithm>
#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <map>

using namespace std;
class Polynomial;

class Term
{
	friend class Polynomial;
private:
	double coef;
	int exp;
public:
	double getCoef() const { return coef; }
	int getExp() const { return exp; }

};

class Polynomial {
public:
	Polynomial();
	//construct the polynomial p(x) = 0;
	Polynomial& Add(Polynomial& b);
	Polynomial& operator + (Polynomial&);
	Polynomial& operator - (Polynomial&);
	Polynomial& operator * (Polynomial&);
	//return the sum of the polynomials *this and b
	//Polynomial Mult(Polynomial b);
	//return the product of the polynomials *this and b
	//float Eval(float f);
	//evaluate the polynomial *this at f and return the result
	void NewTerm(const float theCoeff, const int theExp);
	int Display();
	int GetData();
	double Eval(int);
	friend ostream& operator <<(ostream& stream, Polynomial& p);
	friend istream& operator >>(istream& stream, Polynomial& p);
private:
	static Term* termArray;
	static int capacity;
	static int free;
	int start, finish;
	int terms;
};



istream& operator>>(istream& stream, Polynomial& p) {
	//항수 입력
	int degree;
	stream >> degree;

	//계수,차수 입력
	for (int i = 0; i < degree; i++) {
		double coeff;
		int exp;
		cout << "계수와 차수를 입력해주세요. " << i + 1 << ": ";
		stream >> coeff >> exp;
		p.NewTerm(coeff, exp);
	}

	//다항식의 마지막항 설정
	p.finish = Polynomial::free - 1;  
	return stream;
}

	
ostream& operator <<(ostream & stream, Polynomial & p) {
	int aPos = p.start;
	for (; aPos <= p.finish; aPos++) {
		stream << p.termArray[aPos].getCoef() << "x^" << p.termArray[aPos].getExp();
		if ((aPos - p.finish) != 0) stream << " + ";
	}
	stream << endl;
	return stream;
}
	

double Polynomial::Eval(int num) {
	int aPos = start;
	double sum = 0;
	for (; aPos <= finish; aPos++) {
		sum += termArray[aPos].coef * pow(num, termArray[aPos].exp);

	}
	
	return sum;
}
Polynomial::Polynomial()
{
	start = -1;
	finish = -1;
	terms = 0;
}

int Polynomial::Display() {//coef가 0이 아닌 term 만 있다고 가정한다 
	int aPos = start;
	for (; aPos <= finish; aPos++) {
		cout << termArray[aPos].coef << "x^" << termArray[aPos].exp;
		if ((aPos - finish) != 0) cout << "+";
	}
	cout << endl;
	return 0;
}

void Polynomial::NewTerm(const float theCoeff, const int theExp)
{
	if (terms == capacity) //배열이 꽉 찼다면 크기를 두배로 늘림.
	{
		capacity *= 2;
		Term* temp = new Term[capacity];
		copy(termArray, termArray + free, temp);
		delete[] termArray;
		termArray = temp;
	}
	termArray[free].coef = theCoeff;
	termArray[free++].exp = theExp;//free +1 증가
}

int Polynomial::GetData() {
	//난수 생성하여 계수, 지수 입력
	//지수는 내림 차순으로 입력
	//계수 0은 없다

	int degree = rand() % 9 + 1; // 다항식 항 개수를 1~10 사이의 난수로 결정
	start = free; //처음 인덱스
	finish = free + degree - 1; //마지막 인덱스

	vector<int> expo;
	for (int i = 0; i < degree; i++) {
		int exp;
		bool isunique; //중복 체크 변수

		do {
			isunique = true; //중복 없다고 가정
			exp = rand() % 10; // 0에서 9사이의 난수 지수 생성

			//중복 지수 검출
			for (int j = 0; j < i; j++) {
				if (expo[j] == exp) {
					isunique = false;
					break;
				}
			}
		} while (!isunique);

		//없으면 지수 벡터에 추가
		expo.push_back(exp);
	}

	//내림차순 정렬
	sort(expo.begin(), expo.end(), greater<int>());

	//각 항에 대한 계수 설정(1~10까지)
	for (int i = 0; i < degree; i++) {
		double coef = (rand() % 10 + 1);
		NewTerm(coef, expo[i]);
	}

	terms = degree;
	return 0;
}

Polynomial& Polynomial::operator-(Polynomial& b) {
	Polynomial c;
	int aPos = start; 
	int bPos = b.start;
	c.start = free;
	while ((aPos <= finish) && (bPos <= b.finish)) {
		if ((termArray[aPos].exp == b.termArray[bPos].exp)) {
			double temp = termArray[aPos].coef - b.termArray[bPos].coef;
			if (temp) c.NewTerm(temp, termArray[aPos].exp);
			aPos++; 
			bPos++;

		}

		else if ((termArray[aPos].exp < b.termArray[bPos].exp)) {
			c.NewTerm(-1*b.termArray[bPos].coef, b.termArray[bPos].exp);
			bPos++;
		}
		else {
			c.NewTerm(termArray[aPos].coef, termArray[aPos].exp);
			aPos++;
		}
	}

	for (; aPos <= finish; aPos++)
		c.NewTerm(termArray[aPos].coef, termArray[aPos].exp);
	//마찬가지로 남은 항 처리지만, 계수에 - 붙이기.
	for (; bPos <= b.finish; bPos++)
		c.NewTerm(-1*b.termArray[bPos].coef, b.termArray[bPos].exp);
	c.finish = free - 1;

	return c;
}

Polynomial& Polynomial::operator*(Polynomial& b) {
	Polynomial c;
	map<int, double,greater<int>> termsMap; // 키는 지수 값은 계수
	int aPos = start;
	for (; aPos <= finish; aPos++)
	{
		int bPos = b.start;
		for (; bPos <= b.finish; bPos++) {
			double newCoef = termArray[aPos].coef * termArray[bPos].coef;  // 계수 곱하기
			int newExp = termArray[aPos].exp + termArray[bPos].exp;  // 지수 더하기

			termsMap[newExp] += newCoef;

		}
	}
	c.start = free;
	for (const auto& term : termsMap) {
		c.NewTerm(term.second, term.first);
	}
	c.finish = free - 1;
			
	return c;
}
Polynomial& Polynomial::operator+(Polynomial& b)
{
	Polynomial c;
	int aPos = start; 
	int bPos = b.start;
	c.start = free;
	//지수 비교
	while ((aPos <= finish) && (bPos <= b.finish)) {
		if ((termArray[aPos].exp == b.termArray[bPos].exp)) { //같을 때
			double temp = termArray[aPos].coef + b.termArray[bPos].coef;
			if (temp) c.NewTerm(temp, termArray[aPos].exp);
			aPos++;
			bPos++;

		}

		else if ((termArray[aPos].exp < b.termArray[bPos].exp)) { //b가 클때
			c.NewTerm(b.termArray[bPos].coef, b.termArray[bPos].exp);
			bPos++;
		}
		else {
			c.NewTerm(termArray[aPos].coef, termArray[aPos].exp);
			aPos++;
		}
	}

	for (; aPos <= finish; aPos++) //남은 항 처리
		c.NewTerm(termArray[aPos].coef, termArray[aPos].exp);

	for (; bPos <= b.finish; bPos++) //남은 항 처리
		c.NewTerm(b.termArray[bPos].coef, b.termArray[bPos].exp);
	c.finish = free - 1;
	return c;

}
// enum 선언
enum MenuChoice { ADDITION = 1, SUBTRACTION, MULTIPLICATION, EVALUATION, EXIT };

int Polynomial::capacity = 100;
Term* Polynomial::termArray = new Term[100];
int Polynomial::free = 0;

int main(void) {
	srand(time(NULL));
	int choice;
	Polynomial P1, P2, P3;
	cout << "입력 예제: \nP(x)=5x^3+3x^1";
	cout << "입력 다항식 P1:-" << endl;
	P1.GetData();
	P1.Display();
	cout << "입력 다항식 P2:-" << endl;
	P2.GetData();
	P2.Display();
	cout << "****" << P2;
	while (1) {
		cout << "\n****** Menu Selection ******" << endl;
		cout << "1: Addition\n2: Subtraction\n3: Multiplication\n4: Evaluation\n5: Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choice;

		// switch 문에서 enum 사용
		switch (static_cast<MenuChoice>(choice)) {
		case ADDITION:
			cout << "\n--------------- Addition ---------------\n";
			cout << "Polynomial1: ";
			cout << P1;
			cout << "Polynomial2: ";
			cout << P2;
			P3 = P1 + P2;
			cout << "덧셈 결과: ";
			cout << P3;
			cout << "----------------------------------------\n";
			break;

		case SUBTRACTION:
			cout << "\n------------- Subtraction -------------\n";
			cout << "Polynomial1: ";
			//P1.Display();
			cout << P1;
			cout << "Polynomial2: ";
			//P2.Display();
			cout << P2;
			P3 = P1 - P2;
			cout << "Resultant Polynomial: ";
			
			//P3.Display();
			cout << P3;
			cout << "----------------------------------------\n";
			break;

		case MULTIPLICATION:
			cout << "\n----------- Multiplication -------------\n";
			cout << "Polynomial1: ";
			P1.Display();

			cout << "Polynomial2: ";
			P2.Display();
			P3 = P1 * P2;
			cout << "Resultant Polynomial: ";
			//P3.Display();
			cout << P3;
			cout << "----------------------------------------\n";
			break;

		case EVALUATION:
			cout << "\n------------- Evaluation -------------\n";
			int evalValue;
			cout << "Enter the value to evaluate Polynomial2: ";
			cin >> evalValue;
			cout << P2.Eval(evalValue);
			cout << endl <<"----------------------------------------\n";
			break;

		case EXIT:
			cout << "Good Bye...!!!" << endl;
			exit(0);

		default:
			cout << "Invalid choice! Please select again." << endl;
		}
	}

	system("pause");
	return 0;
}
