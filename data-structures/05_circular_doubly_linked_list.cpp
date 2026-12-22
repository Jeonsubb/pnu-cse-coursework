/*
* doubly linked list
* 8단계- 원형 객체 이중 연결 리스트의 available list, getNode, retNode
* head node를 갖고 있고 삭제된 노드들은 available list에 리턴한다.
* CircularDoublyList를 대상으로 한 iterator를 구현한다.
* template 버전으로 구현
*/
#include <iostream>
#include <string>
using namespace std;

template <typename T> class DoublyListNode;
template <typename T> class CircularDoublyList;
template <typename T> class CircularDoublyListIterator;

class Employee {
    friend ostream& operator<<(ostream& os, Employee&);
public:
    Employee() {}
    Employee(string sno, string sname, int salary) : eno(sno), ename(sname), salary(salary) {}
    friend ostream& operator<<(ostream& os, Employee&);
    bool operator<(Employee&);
    bool operator>(Employee&);
    bool operator==(Employee&);
    char compare(const Employee* emp) const;
    int getSalary() const {
        return salary;
    }
    string getEno() const { 
        return eno; 
    }
    string getEname() const { 
        return ename; 
    }
private:
    string eno;
    string ename;
    int salary;
};

ostream& operator<<(ostream& os, Employee& emp) {
    os << "Employee Number: " << emp.eno << ", Name: " << emp.ename << ", Salary: " << emp.salary;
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
    if (eno == emp->eno)
        return '=';
    else if (eno < emp->eno)
        return '<';
    else
        return '>';
}

template <typename T>
class DoublyListNode {
    friend class CircularDoublyList<T>;
    friend class CircularDoublyListIterator<T>;
public:
    DoublyListNode() {
        llink = rlink = this;
    }
    DoublyListNode(const T& element) : data(element) {
        llink = rlink = this;
    }
private:
    T data;
    DoublyListNode* llink, * rlink;
};

template <typename T>
class CircularDoublyList {
    friend class CircularDoublyListIterator<T>;
public:
    CircularDoublyList() { last = new DoublyListNode<T>(); }
    friend ostream& operator<< <>(ostream&, CircularDoublyList&);
    bool Delete(string);
    void Show();
    void Add(T*);//sno로 정렬되도록 구현
    bool Search(string);
    DoublyListNode<T>* GetNode();
    void RetNode(DoublyListNode<T>*);
    void Erase();
    CircularDoublyList<T> operator+(CircularDoublyList<T>&);
private:
    DoublyListNode<T>* last;
    static DoublyListNode<T>* av;
};

template <typename T>
DoublyListNode<T>* CircularDoublyList<T>::av = nullptr;

template <typename T>
class CircularDoublyListIterator {
public:
    CircularDoublyListIterator(const CircularDoublyList<T>& l) : list(l) {
        current = l.last->rlink;
    }
    ~CircularDoublyListIterator() {}
    bool NotNull();
    bool NextNotNull();
    T* First();
    T* Next();
    T* GetCurrent();
private:
    const CircularDoublyList<T>& list;
    DoublyListNode<T>* current;
};

template <typename T>
DoublyListNode<T>* CircularDoublyList<T>::GetNode()
{ //provide a node for use
    DoublyListNode<T>* x;
    if (av) {
        x = av;
        av = av->rlink;
    }
    else {
        x = new DoublyListNode<T>();
    }
    return x;
}

template <typename T>
void CircularDoublyList<T>::RetNode(DoublyListNode<T>* x)
{ //free the node pointed to by x
    x->rlink = av;
    av = x;
}

template <typename T>
void CircularDoublyList<T>::Show() { // 전체 리스트를 순서대로 출력한다.
    if (last == last->rlink) {
        cout << "List is empty." << endl;
        return;
    }
    DoublyListNode<T>* first = last->rlink;
    DoublyListNode<T>* current = first;
    do {
        cout << current->data << endl;
        current = current->rlink;
    } while (current != first);
}

template <typename T>
void CircularDoublyList<T>::Add(T* element) // 임의 값을 삽입할 때 리스트가 오름차순으로 정렬이 되도록 한다
{
    DoublyListNode<T>* newNode = GetNode();
    newNode->data = *element;
    if (last == last->rlink) { // empty list
        last->rlink = newNode;
        last->llink = newNode;
        newNode->rlink = last;
        newNode->llink = last;
        last = newNode; // last points to the new node
    }
    else {
        DoublyListNode<T>* current = last->rlink; // start from first node
        bool inserted = false;
        do {
            if (newNode->data < current->data) {
                // insert before current
                newNode->rlink = current;
                newNode->llink = current->llink;
                current->llink->rlink = newNode;
                current->llink = newNode;
                if (current == last->rlink) { // inserted before first node
                    last->rlink = newNode;
                }
                inserted = true;
                break;
            }
            current = current->rlink;
        } while (current != last->rlink);
        if (!inserted) {
            // insert at the end
            newNode->rlink = last->rlink;
            newNode->llink = last;
            last->rlink->llink = newNode;
            last->rlink = newNode;
            last = newNode; // update last
        }
    }
}

template <typename T>
bool CircularDoublyList<T>::Search(string eno) { // sno를 갖는 레코드를 찾기
    if (last == last->rlink) { // empty list
        return false;
    }
    DoublyListNode<T>* current = last->rlink;
    do {
        if (current->data.getEno() == eno) {
            return true;
        }
        current = current->rlink;
    } while (current != last->rlink);
    return false;
}

template <typename T>
bool CircularDoublyList<T>::Delete(string eno) // delete the element
{
    if (last == last->rlink) { // empty list
        return false;
    }
    DoublyListNode<T>* current = last->rlink;
    do {
        if (current->data.getEno() == eno) {
            // Found the node to delete
            current->llink->rlink = current->rlink;
            current->rlink->llink = current->llink;
            if (current == last) {
                if (current == current->rlink) { // last node in list
                    last = last->rlink; // which is the dummy node
                }
                else {
                    last = current->llink;
                }
            }
            if (current == last->rlink) {
                last->rlink = current->rlink;
            }
            RetNode(current);
            return true;
        }
        current = current->rlink;
    } while (current != last->rlink);
    return false;
}

template <typename T>
void CircularDoublyList<T>::Erase() {
    while (last != last->rlink) {
        DoublyListNode<T>* current = last->rlink;
        last->rlink = current->rlink;
        current->rlink->llink = last;
        RetNode(current);
    }
}

template <typename T>
ostream& operator<<(ostream& os, CircularDoublyList<T>& l)
{
    if (l.last == l.last->rlink) { // empty list
        os << "List is empty." << endl;
        return os;
    }
    DoublyListNode<T>* current = l.last->rlink;
    do {
        os << current->data << endl;
        current = current->rlink;
    } while (current != l.last->rlink);
    return os;
}

template <typename T>
CircularDoublyList<T> CircularDoublyList<T>::operator+(CircularDoublyList<T>& lb) {
    T* p;
    CircularDoublyListIterator<T> Aiter(*this);
    CircularDoublyListIterator<T> Biter(lb);
    CircularDoublyList<T> lc;
    p = Aiter.First();
    T* q = Biter.First();
    while (p && q) {
        if (*p < *q) {
            T temp = *p;
            lc.Add(&temp);
            p = Aiter.Next();
        }
        else {
            T temp = *q;
            lc.Add(&temp);
            q = Biter.Next();
        }
    }
    while (p) {
        T temp = *p;
        lc.Add(&temp);
        p = Aiter.Next();
    }
    while (q) {
        T temp = *q;
        lc.Add(&temp);
        q = Biter.Next();
    }
    return lc;
}

template <typename T>
bool CircularDoublyListIterator<T>::NotNull() {
    return current != list.last;
}

template <typename T>
bool CircularDoublyListIterator<T>::NextNotNull() {
    return current->rlink != list.last;
}

template <typename T>
T* CircularDoublyListIterator<T>::First() {
    current = list.last->rlink;
    if (current == list.last) // empty list
        return nullptr;
    return &(current->data);
}

template <typename T>
T* CircularDoublyListIterator<T>::Next() {
    if (current->rlink == list.last) {
        current = list.last->rlink; // reset to beginning
        return nullptr;
    }
    current = current->rlink;
    return &(current->data);
}

template <typename T>
T* CircularDoublyListIterator<T>::GetCurrent() {
    if (current == list.last) // no current
        return nullptr;
    return &(current->data);
}

int sum(const CircularDoublyList<Employee>& l)
{
    int total = 0;
    CircularDoublyListIterator<Employee> iter(l);
    Employee* p = iter.First();
    while (p) {
        total += p->getSalary();
        p = iter.Next();
    }
    return total;
}

double avg(const CircularDoublyList<Employee>& l)
{
    int total = 0;
    int count = 0;
    CircularDoublyListIterator<Employee> iter(l);
    Employee* p = iter.First();
    while (p) {
        total += p->getSalary();
        count++;
        p = iter.Next();
    }
    return count == 0 ? 0 : (double)total / count;
}

int min(const CircularDoublyList<Employee>& l)
{
    CircularDoublyListIterator<Employee> iter(l);
    Employee* p = iter.First();
    if (!p) return 0;
    int minSalary = p->getSalary();
    p = iter.Next();
    while (p) {
        if (p->getSalary() < minSalary)
            minSalary = p->getSalary();
        p = iter.Next();
    }
    return minSalary;
}

int max(const CircularDoublyList<Employee>& l)
{
    CircularDoublyListIterator<Employee> iter(l);
    Employee* p = iter.First();
    if (!p) return 0;
    int maxSalary = p->getSalary();
    p = iter.Next();
    while (p) {
        if (p->getSalary() > maxSalary)
            maxSalary = p->getSalary();
        p = iter.Next();
    }
    return maxSalary;
}

enum Enum {
    Add0, Add1, Delete, Show, Search, Merge, SUM, AVG, MIN, MAX, Exit
};

int main() {
    Enum menu; // 메뉴
    int selectMenu, num;
    string eno, ename;
    int pay;
    Employee* data;
    bool result = false;
    CircularDoublyList<Employee> la, lb, lc;
    Employee* s;
    do {
        cout << endl << "0.Add0, 1.Add1, 2.Delete, 3.Show, 4.Search, 5.Merge, 6. sum, 7.avg, 8.min, 9.max, 10.exit 선택::";
        cin >> selectMenu;
        switch (static_cast<Enum>(selectMenu)) {
        case Add0:
            cout << "사원번호 입력:: ";
            cin >> eno;
            cout << "사원 이름 입력:: ";
            cin >> ename;
            cout << "사원 급여:: ";
            cin >> pay;
            data = new Employee(eno, ename, pay);
            cout << *data << endl;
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
            cout << *data << endl;
            lb.Add(data);
            break;
        case Delete:
            cout << "사원번호 입력:: ";
            cin >> eno;
            result = la.Delete(eno);
            if (result)
                cout << "eno = " << eno << " 삭제 완료." << endl;
            else
                cout << "eno = " << eno << " 데이터가 없습니다." << endl;
            break;
        case Show:
            cout << "리스트 la = " << endl;
            la.Show();
            cout << "리스트 lb = " << endl;
            lb.Show();
            break;
        case Search:
            cout << "사원번호 입력:: ";
            cin >> eno;
            result = la.Search(eno);
            if (!result)
                cout << "검색 값 = " << eno << " 데이터가 없습니다." << endl;
            else
                cout << "검색 값 = " << eno << " 데이터가 존재합니다." << endl;
            break;
        case Merge:
            lc = la + lb;
            cout << "리스트 lc = " << endl;
            lc.Show();
            cout << "리스트 la를 삭제" << endl;
            la.Erase();
            cout << "리스트 lb를 삭제" << endl;
            lb.Erase();
            cout << "리스트 la = " << endl;
            la.Show();
            cout << endl << "리스트 lb = " << endl;
            lb.Show();
            break;
        case SUM:  cout << "sum() = " << sum(la) << endl; break;
        case AVG:  cout << "avg() = " << avg(la) << endl; break;
        case MIN:  cout << "min() = " << min(la) << endl; break;
        case MAX:  cout << "max() = " << max(la) << endl; break;
        case Exit: // 꼬리 노드 삭제
            la.Erase();
            lb.Erase();
            lc.Erase();
            break;
        }
    } while (static_cast<Enum>(selectMenu) != Exit);
    return 0;
}
