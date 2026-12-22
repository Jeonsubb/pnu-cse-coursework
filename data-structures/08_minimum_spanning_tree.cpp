#include <iostream>
#include <vector>
#include <list>
#include <algorithm>

using namespace std;
class Sets {
public:
    vector<int> parent;

    Sets(int n) : parent(n, -1) {}

    int find(int i) {
        if (parent[i] == -1)
            return i;
        return parent[i] = find(parent[i]);
    }

    void unionSets(int x, int y) {
        int xset = find(x);
        int yset = find(y);
        if (xset != yset) {
            parent[xset] = yset;
        }
    }
};

class Edge3 {
public:
    int src, dest, weight;

    Edge3() {}

    Edge3(int s, int d, int w) : src(s), dest(d), weight(w) {}

    bool operator<(const Edge3& e) const {
        return weight < e.weight;
    }

    friend ostream& operator<<(ostream& os, const Edge3& edge) {
        os << "<" << edge.src << ", " << edge.dest << ", " << edge.weight << ">";
        return os;
    }
};


class Graph_MST {
public:
    int n;
    vector<list<Edge3>> adjacencyList;
    bool* visited;

    Graph_MST(int nodes) : n(nodes), adjacencyList(nodes), visited(nullptr) {}

    void insertEdge3(int src, int dest, int weight) {
        adjacencyList[src].emplace_back(src, dest, weight);
        // Uncomment if undirected graph
        adjacencyList[dest].emplace_back(dest, src, weight);
    }

    void displayAdjacencyLists() {
        for (int i = 0; i < n; i++) {
            cout << "Vertex " << i << ":";
            for (const auto& edge : adjacencyList[i]) {
                cout << " " << edge.dest << "(" << edge.weight << ")";
            }
            cout << endl;
        }
       
    }
    bool checkCurrGraph();
    bool getNearestEdge(int& start, int& destination, int& weight);
    Graph_MST* Prim_MST();
    void Kruskal_MST(Graph_MST&);
};

void Graph_MST::Kruskal_MST(Graph_MST& graph) {
    vector<Edge3> listEdges;

    // Add all edges from adjacency lists to listEdges
    for (int i = 0; i < n; ++i) {
        for (const auto& edge : adjacencyList[i]) {
            if (edge.src < edge.dest) { 
                listEdges.push_back(edge);
            }
        }
    }
    
    // Sort edges by weight
    sort(listEdges.begin(), listEdges.end());

    // Initialize Disjoint Sets for Kruskal's algorithm
    Sets ds(graph.n);
    vector<Edge3> mst;

    for (const auto& edge : listEdges) {
        
        int set_u = ds.find(edge.src);
        int set_v = ds.find(edge.dest);

        if (set_u != set_v) {
            
            mst.push_back(edge);
            ds.unionSets(set_u, set_v);
        }
    }

    // Output MST
    if (mst.size() != graph.n - 1) {
        cout << "No spanning tree found." << endl;
    }
    else {
        cout << "Minimum Spanning Tree:" << endl;
        for (const auto& edge : mst) {
            cout << edge << endl;
        }
    }
}

Graph_MST* Graph_MST::Prim_MST() {
    if (!checkCurrGraph()) { return nullptr; }

    Graph_MST* T = new Graph_MST(this->n);
    int edgeSize = 0;

    visited = new bool[n]; //TV
    for (int i = 0; i < n; i++)
        visited[i] = false;

    int start = 0, destination = 0, weight = 0;
    visited[0] = 1;

    while (edgeSize < n - 1 && getNearestEdge(start, destination, weight)) {
        // Add edge to T
        T->insertEdge3(start, destination, weight);
        edgeSize++;
        visited[destination] = true;
    }
   
    if (edgeSize < n - 1) {
        cout << "no spanning tree" << endl;
        delete T;
        delete[] visited;
        visited = nullptr;
        return nullptr;
    }

    delete[]visited;
    visited = nullptr;

    return T;
}

bool Graph_MST::getNearestEdge(int& start, int& destination, int& weight) {
    bool isHaveNearestEdge = false;//
    int minWeight = 9999999;//store the smallest weight
    for (int i = 0; i < n; i++) {//find U.
        if (visited[i]) {
            
            for (const auto& edge : adjacencyList[i]) {
                if (!visited[edge.dest] && edge.weight < minWeight) {
                    minWeight = edge.weight;
                    start = i;
                    destination = edge.dest;
                    weight = edge.weight;
                    isHaveNearestEdge = true;
                }
            }
        }
    }
    return isHaveNearestEdge;
}

bool Graph_MST::checkCurrGraph() {
    for (int i = 0; i < n; i++) {
        if (adjacencyList[i].empty()) {
            cout << "Vertex " << i << " has no edges." << endl;
            return false;
        }
    }
    return true;
}



const int N = 7;

vector<vector<int>> makeGraph() {
    return {
        {0, 28, 0, 0, 0, 10, 0},
        {28, 0, 16, 0, 0, 0, 14},
        {0, 16, 0, 12, 0, 0, 0},
        {0, 0, 12, 0, 22, 0, 18},
        {0, 0, 0, 22, 0, 25, 24},
        {10, 0, 0, 0, 25, 0, 0},
        {0, 14, 0, 18, 24, 0, 0}
    };
}

void showMatrix(const vector<vector<int>>& matrix) {
    for (const auto& row : matrix) {
        for (auto val : row) {
            cout << val << " ";
        }
        cout << endl;
    }
}

int main() {
    vector<vector<int>> matrix = makeGraph();
    showMatrix(matrix);
    Graph_MST graph(N);

    // Initialize the graph using adjacency matrix
    for (int i = 0; i < matrix.size(); i++) {
        for (int j = 0; j < matrix[i].size(); j++) {
            if (matrix[i][j] != 0) {
                graph.insertEdge3(i, j, matrix[i][j]);
            }
        }
    }

    int select;
    while (true) {
        cout << "\nChoose Command:: 1. Display Adjacency Lists, 2. spanningTree (Kruskal), 3. Prim_MST, 4: Quit => ";
        cin >> select;
        switch (select) {
        case 1:
            graph.displayAdjacencyLists();
            break;
        case 2:
            cout << "\nMinimal Spanning Tree (Kruskal)" << endl;
            graph.Kruskal_MST(graph);
            break;
        case 3:
            cout << "\nMinimal Spanning Tree (Prim)" << endl;
            { 
                Graph_MST* mst = graph.Prim_MST();
                if (mst) {
                    mst->displayAdjacencyLists();
                    delete mst;
                }
            }
            break;
        case 4:
            cout << "Exiting..." << endl;
            return 0;
        default:
            cout << "Invalid input. Please try again." << endl;
        }
    }
}
