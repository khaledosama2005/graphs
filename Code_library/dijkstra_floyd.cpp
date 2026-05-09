/********************************************************************************
* WARNING: Please do not remove or modify this comment block.
 *
 * Student Information:
 * Name: Khaled Elsaadawi
 * Student ID: 900246750
 * Section Number: 2
 *
 * Instructions:
 * - Fill out your name, student ID, and section number above.
 * - This information is mandatory for the submission of your assignment.
 * - Do not modify this file beyond the specified tasks and guidelines.
 *
 ********************************************************************************/

#include "dijkstra.h"
#include "floyd.h"
#include "graph.h"
#include <vector>
#include <queue>

using namespace std;

vector<int> dijkstra(int src) {
    vector<int> dist(n, 1e9);

    // TODO: Initialize priority queue
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    // TODO: Set dist[src] = 0 and push into pq
    dist[src] = 0;
    pq.push(make_pair(0, src));

    // TODO: Write Dijkstra main loop
    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;

        for (int i = 0; i < (int)adjList[u].size(); i++) {
            int v = adjList[u][i].first;
            int w = adjList[u][i].second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push(make_pair(dist[v], v));
            }
        }
    }

    return dist;
}

vector<vector<int>> repeatedDijkstra() {
    vector<vector<int>> all(n, vector<int>(n));

    // TODO: Run dijkstra(i) for all i
    for (int i = 0; i < n; i++)
        all[i] = dijkstra(i);

    return all;
}

vector<vector<int>> floydWarshall() {
    vector<vector<int>> dist = adjMatrix;

    // TODO: Implement triple loop
    const int INF = 1e9;
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] < INF && dist[k][j] < INF)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);

    return dist;
}
