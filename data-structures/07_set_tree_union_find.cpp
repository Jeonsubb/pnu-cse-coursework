//소스코드 5.8: Set 표현
/* sets - graph의 최단경로에서 사용
*/
#include <iostream>
#include <stdlib.h>
#include <iomanip>
using namespace std;

const int HeapSize = 100;

class Sets {
public:
    Sets(int);
    void display();//집합별로 {1,2,3} 형태로 출력
    void SimpleUnion(int i, int j);//합집합 결과를 출력결과는 i에 표현
    int SimpleFind(int);
    void WeightedUnion(int i, int j);//차집합 결과를 출력결과는 갯수가 많은 i 또는 j에 표현
    void Delete(int elem);//n이 포함된 집합에서 n을 제거, n이 중간 노드, 루트일 수 있음 
    void Difference(int i, int j);//차집합 결과를 출력결과는 i에 표현
    void Intersection(int i, int j);//교차 집합 결과를 출력는 i에 표현
private:
    int* parent;
    int n;
};
void Sets::Delete(int elem) {
    //집합에서 elem을 삭제 >> elem이 root인 경우, 중간 노드인 경우 구현 필요

    // 인덱스 범위 검사
    if (elem < 1 || elem > n) return;

    //삭제할 element의 root를 찾는다
    int root = SimpleFind(elem);
    if (root == -1) return; // 이미 삭제된 노드

    if (parent[elem] < 0) { // elem이 루트인 경우
        // 같은 집합의 모든 elements의 parent가 elem이면 root를 가리키게 한다 > elem이 root이면 alternate를 root로 해야 한다.
        int newRoot = -1;
        for (int i = 1; i <= n; i++) {
            if (parent[i] == elem) {
                newRoot = i;
                parent[i] = parent[elem]; // 새로운 루트
                break;
            }
        }
        if (newRoot != -1) {
            for (int i = 1; i <= n; i++) {
                if (parent[i] == elem && i != newRoot) {
                    parent[i] = newRoot;
                }
            }
            parent[newRoot] += parent[elem] + 1; // 새로운 루트의 크기 조정
        }
    }
    else {
        // elem이 중간 노드인 경우
        for (int i = 1; i <= n; i++) {
            if (parent[i] == elem) {
                parent[i] = parent[elem];
            }
        }
        parent[parent[elem]] += 1; // 부모의 크기 조정
    }
    // 삭제 처리는 -2로 표시하여 삭제 처리
    parent[elem] = -2;
}
Sets::Sets(int sz = HeapSize)
{
    n = sz;
    parent = new int[sz + 1]; // Don't want to use parent[0]
    for (int i = 1; i <= n; i++) parent[i] = -1;  // 모든 노드를 개별 집합으로 초기화
}

void Sets::SimpleUnion(int i, int j)
{
    // 인덱스 범위 검사
    if (i < 1 || i > n || j < 1 || j > n) return;

    int iroot = SimpleFind(i);
    int jroot = SimpleFind(j);
    if (iroot != jroot && iroot != -1 && jroot != -1) {
        parent[jroot] = iroot;
    }
}

int Sets::SimpleFind(int i)
{
    // 인덱스 범위 검사
    if (i < 1 || i > n) return -1;

    if (parent[i] == -2) {
        return -1; // 삭제된 노드
    }
    while (parent[i] >= 0) {
        if (parent[i] == -2) {
            return -1; // 삭제된 노드
        }
        i = parent[i];
    }
    return i;
}

void Sets::WeightedUnion(int i, int j)
{
    // 인덱스 범위 검사
    if (i < 1 || i > n || j < 1 || j > n) return;

    int iroot = SimpleFind(i);
    int jroot = SimpleFind(j);
    if (iroot == -1 || jroot == -1 || iroot == jroot) return;

    if (parent[iroot] <= parent[jroot]) {
        // iroot가 더 많은 원소를 가지고 있음
        parent[iroot] += parent[jroot];
        parent[jroot] = iroot;
    }
    else {
        parent[jroot] += parent[iroot];
        parent[iroot] = jroot;
    }
}

void Sets::display()
{
    //{1,2,3} , {4,5,6} 등으로 표현
    bool* visited = new bool[n + 1];
    for (int i = 1; i <= n; i++) visited[i] = false;

    for (int i = 1; i <= n; i++) {
        if (parent[i] == -2) continue; // 삭제된 노드 건너뜀
        int root = SimpleFind(i);
        if (root == -1) continue; // 삭제된 노드
        if (!visited[root]) {
            // 해당 루트로 시작하는 집합 출력
            cout << "{";
            bool first = true;
            for (int j = 1; j <= n; j++) {
                if (parent[j] == -2) continue; // 삭제된 노드 건너뜀
                if (SimpleFind(j) == root) {
                    if (first) {
                        cout << j;
                        first = false;
                    }
                    else {
                        cout << "," << j;
                    }
                }
            }
            cout << "} ";
            visited[root] = true;
        }
    }
    cout << endl;
    delete[] visited;
}

void Sets::Difference(int i, int j)
{
    // 인덱스 범위 검사
    if (i < 1 || i > n || j < 1 || j > n) return;

    int iroot = SimpleFind(i);
    int jroot = SimpleFind(j);
    if (iroot == -1 || jroot == -1) return;

    for (int k = 1; k <= n; k++) {
        if (SimpleFind(k) == iroot && SimpleFind(k) == jroot) {
            Delete(k);
        }
    }
}

void Sets::Intersection(int i, int j)
{
    // 인덱스 범위 검사
    if (i < 1 || i > n || j < 1 || j > n) return;

    int iroot = SimpleFind(i);
    int jroot = SimpleFind(j);
    if (iroot == -1 || jroot == -1) return;

    for (int k = 1; k <= n; k++) {
        if (SimpleFind(k) == iroot && SimpleFind(k) != jroot) {
            Delete(k);
        }
    }
}

int main(void)
{
    Sets m(30); //집합의 크기를 늘려서 29까지 사용 가능하도록 수정
    m.SimpleUnion(7, 1); m.SimpleUnion(2, 3); m.SimpleUnion(4, 5); m.SimpleUnion(6, 7);
    m.SimpleUnion(4, 2); m.SimpleUnion(5, 7); m.SimpleUnion(8, 10); m.SimpleUnion(13, 11);
    m.SimpleUnion(12, 9); m.SimpleUnion(14, 20); m.SimpleUnion(16, 19);
    m.SimpleUnion(17, 18); m.SimpleUnion(12, 19); m.SimpleUnion(13, 15);
    cout << "SimpleUnion() 실행 결과::" << endl;
    m.display();
    m.WeightedUnion(1, 2);     m.WeightedUnion(1, 4); m.WeightedUnion(23, 29); m.WeightedUnion(29, 15);
    m.WeightedUnion(29, 4); m.WeightedUnion(2, 29);
    cout << "WeightedUnion() 실행 결과::" << endl;
    m.display();

    if (m.SimpleFind(2) == m.SimpleFind(18))
        cout << "2, 18은 같은 집합이다" << endl;
    else
        cout << "2, 18은 다른 집합이다" << endl;
    m.display();
    cout << "***2를 집합에서 삭제한다***" << endl;
    m.Delete(2);
    if (m.SimpleFind(2) == m.SimpleFind(18))
        cout << "2, 18은 같은 집합이다" << endl;
    else
        cout << "2, 18은 다른 집합이다" << endl;

    m.display();
    m.Difference(19, 29);
    m.display();
    m.Intersection(19, 29);
    m.display();
    system("pause");
    return 0;
}
