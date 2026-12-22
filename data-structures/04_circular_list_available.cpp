/*
* 6단계- 원형 객체 연결 리스트의 available list, getNode, retNode
* head node를 갖고 있고 삭제된 노드들은 available list에 리턴한다.
* CircularList를 대상으로 한 iterator를 구현한다.
* template version으로 구현
*/
#include <iostream>
#include <time.h>
using namespace std;
//friend 선언 -> eno,ename,salary에 접근 가능

class Employee {
	//friend class Node;
	//friend class CircularList;
	//friend class ListIterator;
private:
	string eno;
	string ename;
	int salary;
public:
	Employee() {}
	Employee(string sno, string sname, int salary) :eno(sno), ename(sname), salary(salary) {}
	friend ostream& operator<<(ostream& os, Employee&);
	bool operator<(Employee&);
	bool operator>(Employee&);
	bool operator==(Employee&);
	char compare(const Employee* emp) const;
	string getEno() const {
		return eno;
	}

	string getEname() const{
		return ename;
	}
	int getSalary() const {
		return salary;
	}
};
//-------------연산자들--------------------/
ostream& operator<<(ostream& os, Employee& emp) {
	os << "Employee No: " << emp.eno << ", Name: " << emp.ename << ", Salary: " << emp.salary;
	return os;
}
bool Employee::operator==(Employee& emp) {
	return eno == emp.eno;
}
bool Employee::operator<(Employee& emp) {
	return eno < emp.eno;
}
bool Employee::operator>(Employee& emp) {
	return eno > emp.eno;
}
char Employee::compare(const Employee* emp) const {
	if (eno < emp->eno) return -1;
	if (eno == emp->eno) return 0;
	return 1;

}

template <typename T>
class Node {
	template <typename U>
	friend class ListIterator;
	template <typename U>
	friend class CircularList;
	T data;
	Node<T>* link;

public:
	Node() { }
	Node(T element) {
		data = element;
		link = nullptr;
	}
};

template <typename T>
class CircularList {
	template <typename U>
	friend class ListIterator;
	Node<T>* last;//last 노드를 가리키는 last 변수를 사용하는 버젼으로 구현 실습 
	static Node<T>* av; //available list head
public:
	CircularList() {
		last = nullptr; //초기화를 null로
	}
	~CircularList() {
		Erase();//모든 노드 해제
		delete last;//더미 노드 삭제
	}
	bool Delete(string);
	void Show();
	void Add(T* element);//sno로 정렬되도록 구현
	bool Search(string);
	Node<T>* GetNode(); //available list에서 노드를 가져옴
	void RetNode(Node<T>*); //available list에 노드를 반환
	void Erase();
	CircularList<T>& operator+(CircularList<T>&);
	friend ostream& operator<<(ostream& os, CircularList<T>& l) {
		Node<T>* temp = l.last->link->link; 
		while (temp != l.last->link) {
			os << temp->data << endl;
			temp = temp->link;
		}
		return os;

	}
};

template <typename T>
class ListIterator {
public:
	ListIterator(const CircularList<T>& lst);
	~ListIterator();
	bool NotNull();
	bool NextNotNull();
	T* First();
	T* Next();
	T& operator*() const;
	T* operator->()const;
	ListIterator& operator++(); //Next()
	ListIterator operator ++(int);
	bool operator != (const ListIterator<T>) const;
	bool operator == (const ListIterator<T>) const;
	T* GetCurrent();
private:
	Node<T>* current; //pointer to nodes
	const CircularList<T>& list;//existing list
};
template <typename T>
Node<T>* CircularList<T>::GetNode()
{ //provide a node for use
	if (av) { //available list에 노드가 있을 때
		Node<T>* temp = av;
		av = av->link;
		return temp;
	}
	else { //없으면 새로운 노드 할당
		return new Node<T>();
	}

}
template <typename T>
void CircularList<T>::RetNode(Node<T>* x) {
	x->link = av;
	av = x;
}

template <typename T>
void CircularList<T>::Show() { // 전체 리스트를 순서대로 출력한다.
	cout << endl;
	if (last == nullptr) {
		cout << "List is empty." << endl;
		return;
	}
	Node<T>* first = last->link; //헤드 노드
	Node<T>* p = first; //첫 번째 실제 노드 ->link
	do {
		cout << p->data << endl;
		p = p->link; //다음으로 넘어감

	} while (p != first);
}
template <typename T>
void CircularList<T>::Add(T* element) // 임의 값을 삽입할 때 리스트가 오름차순으로 정렬이 되도록 한다
{
	Node<T>* newNode = GetNode();
	newNode->data = *element;

	if (last == nullptr) { //리스트가 비어있을 때

		last = newNode;
		newNode->link = newNode;

	}
	else { //리스트에 노드가 있을 때
		Node<T>* first = last->link; //헤드 노드
		Node<T>* p = first;//첫 번째 실제 노드
		Node<T>* q = nullptr;//이전에서부터 따라가는 거
		do {
			if (p->data > newNode->data) break;
			q = p;
			p = p->link;
		} while (p != first);

		if (q == nullptr) { //맨 앞에 삽입 q == first &&
			newNode->link = first;

			last->link = newNode;
		}
		else { //중간이나 마지막 삽입
			newNode->link = p;
			q->link = newNode;

			if (p == first) {
				last = newNode;
			}
		}
	}
}
template <typename T>
bool CircularList<T>::Search(string eno) { // sno를 갖는 레코드를 찾기
	if (last == nullptr) return false; //비워있는 경우
	Node<T>* first = last->link;
	Node<T>* current = first->link;
	do {
		if (current->data.getEno() == eno) return true;
		current = current->link;
	} while (current != first->link);
	return false;

}
template <typename T>
bool CircularList<T>::Delete(string eno) // delete the element
{
	if (last == nullptr) return false;//비워있는 경우
	Node<T>* first = last->link;
	Node<T>* p = first;
	Node<T>* q = nullptr;
	do {
		if (p->data.getEno() == eno) { // 삭제할 노드를 찾은 경우
			if (p == last && p == first) { // 리스트에 노드가 하나만 있는 경우
				last = nullptr; // 리스트를 비움
			}
			else if (p == first) { // 첫 번째 노드를 삭제하는 경우
				last->link = p->link; // 헤드 노드를 갱신
			}
			else if (p == last) { // 마지막 노드를 삭제하는 경우
				q->link = p->link; // 이전 노드가 첫 번째 노드를 가리키도록 설정
				last = q; // 마지막 노드를 갱신
			}
			else { // 중간 노드를 삭제하는 경우
				q->link = p->link;
			}

			RetNode(p); // 노드를 available list로 반환
			return true;
		}
		q = p;
		p = p->link;
	} while (p != first);

	return false; // 삭제할 노드를 찾지 못한 경우
}

template <typename T>
void CircularList<T>::Erase() {
	if (last == nullptr) return; // 리스트가 비어있는 경우

	Node<T>* first = last->link;
	Node<T>* p = first;

	do {
		Node<T>* temp = p;
		p = p->link;
		RetNode(temp); // 노드를 available list로 반환
	} while (p != first);

	last = nullptr; // 모든 노드를 삭제했으므로 리스트를 비움

}
template <typename T>
CircularList<T>& CircularList<T>::operator+(CircularList<T>& lb) {
	
	ListIterator<T> Aiter(*this);
	ListIterator<T> Biter(lb);
	CircularList<T>* lc = new CircularList<T>();
	T* p = Aiter.First(); 
	T*q = Biter.First();

	while (p != nullptr && q != nullptr) {
		if (*p < *q) {
			lc->Add(p);
			p = Aiter.Next();
		}
		else {
			lc->Add(q);
			q = Biter.Next();
		}
	}

	while (p != nullptr) {
		lc->Add(p);
		p = Aiter.Next();
	}
	while (q != nullptr) {
		lc->Add(q);
		q = Biter.Next();
	}
	return *lc;

}

template <typename T>
ListIterator<T>::ListIterator(const CircularList<T>& lst) : list(lst), current(lst.last ? lst.last->link : nullptr) {}

template <typename T>
bool ListIterator<T>::NotNull() {
	return list.last != nullptr && current != nullptr;
}

template <typename T>
bool ListIterator<T>::NextNotNull() {
	if (current == nullptr || list.last == nullptr) {
		return false; //리스트가 비어있거나, 현재 노드가 없으면 false 반환
	}
	return current->link != list.last->link; //다음 노드가 첫 번째 노드가 아닌 경우 true 반환
}

template <typename T>
T* ListIterator<T>::First() {
	if (list.last == nullptr) return nullptr;
	current = list.last->link;
	return &current->data;
}

template <typename T>
T* ListIterator<T>::Next() {
	if (current == nullptr || current == list.last) {
		return nullptr; //리스트의 끝에 도달했거나 빈 리스트인 경우
	}
	current = current->link;
	return (current == list.last->link) ? nullptr : &current->data; // 헤드로 돌아가면 nullptr 반환
}

template <typename T>
T* ListIterator<T>::GetCurrent() {
	return &current->data;
}

template <typename T>
ListIterator<T>::~ListIterator() {}

template <typename T>
T& ListIterator<T>::operator*() const {
	return current->data;
}

template <typename T>
T* ListIterator<T>::operator->()const {
	return &current->data;
}

template <typename T>
ListIterator<T>& ListIterator<T>::operator++() {
	current = current->link;
	return *this;
}

template <typename T>
ListIterator<T> ListIterator<T>::operator ++(int) {
	ListIterator<T> old = *this;
	current = current->link;
	return old;
}

template <typename T>
bool ListIterator<T>::operator != (const ListIterator<T> right) const {
	return current != right.current;
}

template <typename T>
bool ListIterator<T>::operator == (const ListIterator<T> right) const {
	return current == right.current;
}
//int printAll(const List& l);//list iterator를 사용하여 작성하는 연습
//int sumProductFifthElement(const List& l);//list iterator를 사용하여 작성하는 연습
int sum(const CircularList<Employee>& l)
{
	ListIterator<Employee> li(l);
	int total = 0;
	Employee* emp = li.First();
	while (emp != nullptr) {
		total += emp->getSalary();
		emp = li.Next();

	}
	return total;
}

double avg(const CircularList<Employee>& l)
{

	ListIterator<Employee> li(l);
	int total = 0, count = 0;
	Employee* emp = li.First();

	while (emp != nullptr) {
		total += emp->getSalary();
		count++;
		emp = li.Next();

	}
	return (count != 0) ? (double)total / count : 0;

}

int min(const CircularList<Employee>& l)
{
	ListIterator<Employee> li(l);
	if (!li.NotNull()) return -1;

	int minnum = li.First()->getSalary();
	Employee* emp = li.Next();

	while (emp != nullptr) {
		if (emp->getSalary() < minnum) minnum = emp->getSalary();
		emp = li.Next();
	}
	return minnum;
}

int max(const CircularList<Employee>& l)
{
	ListIterator<Employee> li(l);
	if (!li.NotNull()) return -1;
	int maxnum = li.First()->getSalary();
	Employee* emp = li.Next();
	while (emp != nullptr) {
		if (emp->getSalary() > maxnum) maxnum = emp->getSalary();
		emp = li.Next();
	}
	return maxnum;

}

enum Enum {
	Add0, Add1, Delete, Show, Search, Merge, SUM, AVG, MIN, MAX, Exit
};


template<typename T>
Node<T>* CircularList<T>::av = NULL;//static 변수의 초기화 방법을 기억해야 한다

void main() {
	Enum menu; // 메뉴
	int selectMenu, num;
	string eno, ename;
	int pay;
	Employee* data;
	bool result = false;
	CircularList<Employee> la, lb, lc;
	Employee* s;
	do {
		cout << endl << "0.Add0, 1.Add1, 2.Delete, 3.Show, 4.Search, 5.Merge, 6. sum, 7.avg, 8.min, 9.max, 10.exit 선택::";
		cin >> selectMenu;

		//잘못된 입력 처리
		while (cin.fail() || selectMenu < 0 || selectMenu > 10) {
			cin.clear(); //에러 상태 초기화
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); //입력 버퍼 비우기
			cout << "잘못된 입력입니다. 0에서 10 사이의 숫자를 입력해주세요::";
			cin >> selectMenu;
		}
		switch (static_cast<Enum>(selectMenu)) {
		case Add0:
			cout << "사원번호 입력:: ";
			cin >> eno;
			cout << "사원 이름 입력:: ";
			cin >> ename;
			cout << "사원 급여:: ";
			cin >> pay;
			data = new Employee(eno, ename, pay);
			la.Add(data);
			break;
		case Add1:
			cout << "사원번호 입력:: ";
			cin >> eno;
			cout << "사원 이름 입력:: ";
			cin >> ename;
			cout << "사원 급여:: ";
			cin >> pay;
			data = new Employee(eno, ename, pay);
			lb.Add(data);
			break;
		case Delete:
			cout << "사원번호 입력:: ";
			cin >> eno;
			result = la.Delete(eno);
			if (result)
				cout << "eno = " << eno << " 삭제 완료.";
			break;
		case Show:
			cout << "리스트 la = ";
			la.Show();
			cout << "리스트 lb = ";
			lb.Show();
			break;
		case Search:
			cout << "사원번호 입력:: ";
			cin >> eno;
			result = la.Search(eno);
			if (!result)
				cout << "검색 값 = " << eno << " 데이터가 없습니다.";
			else
				cout << "검색 값 = " << eno << " 데이터가 존재합니다.";
			break;
		case Merge:
			lc = la + lb;
			cout << "리스트 lc = ";
			lc.Show();
			cout << "리스트 la를 삭제" << endl;
			la.Erase();
			cout << "리스트 lb를 삭제" << endl;
			lb.Erase();
			cout << "리스트 la = ";
			la.Show();
			cout << endl << "리스트 lb = ";
			lb.Show();
			break;
		case SUM:  cout << "sum() = " << sum(la) << endl; break;
		case AVG:  cout << "avg() = " << avg(la) << endl; break;
		case MIN:  cout << "min() = " << min(la) << endl; break;
		case MAX:  cout << "max() = " << max(la) << endl; break;
		case Exit: // 꼬리 노드 삭제
			break;
		}
	} while (static_cast<Enum>(selectMenu) != Exit);
	cin >> num;
}


