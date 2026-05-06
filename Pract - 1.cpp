// sudo apt update
// sudo apt install g++
// g++ --version

#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj;

public:
    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Parallel BFS
    void parallelBFS(int start) {
        vector<bool> visited(V, false);
        vector<int> frontier;

        frontier.push_back(start);
        visited[start] = true;

        cout << "Parallel BFS: ";

        while (!frontier.empty()) {
            vector<int> next;

            #pragma omp parallel
            {
                vector<int> local_next;

                #pragma omp for nowait
                for (int i = 0; i < frontier.size(); i++) {
                    int node = frontier[i];

                    #pragma omp critical
                    cout << node << " ";

                    for (int neigh : adj[node]) {
                        bool should_add = false;

                        #pragma omp critical
                        {
                            if (!visited[neigh]) {
                                visited[neigh] = true;
                                should_add = true;
                            }
                        }

                        if (should_add) {
                            local_next.push_back(neigh);
                        }
                    }
                }

                #pragma omp critical
                next.insert(next.end(), local_next.begin(), local_next.end());
            }

            frontier = next;
        }

        cout << endl;
    }

    // Parallel DFS using tasks
    void dfsTask(int node, vector<bool> &visited) {
        bool alreadyVisited;

        #pragma omp critical
        {
            alreadyVisited = visited[node];
            if (!visited[node]) {
                visited[node] = true;
                cout << node << " ";
            }
        }

        if (alreadyVisited) return;

        for (int neigh : adj[node]) {
            #pragma omp task
            dfsTask(neigh, visited);
        }

        #pragma omp taskwait
    }

    void parallelDFS(int start) {
        vector<bool> visited(V, false);

        cout << "Parallel DFS: ";

        #pragma omp parallel
        {
            #pragma omp single
            dfsTask(start, visited);
        }

        cout << endl;
    }
};

int main() {
    Graph g(6);

    g.addEdge(0,1);
    g.addEdge(0,2);
    g.addEdge(1,3);
    g.addEdge(1,4);
    g.addEdge(2,5);

    g.parallelBFS(0);
    g.parallelDFS(0);

    return 0;
}

// g++ -fopenmp "Pract - 1.cpp" -o graph
// ./graph