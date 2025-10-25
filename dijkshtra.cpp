#include <bits/stdc++.h>
#define source_node 1
#define number_of_nodes 23

using namespace std;

int main() {
    // Initialising a Adjacency List for graph
    vector<vector<pair<int, int>>> graph(number_of_nodes);

    // Edges in the format of {node 1, node 2, weight}
    vector<vector<int>> edges = {
        {1, 2, 1}, {1, 11, 1},
        {2, 3, 1}, {2, 21, 1},
        {3, 4, 1}, {3, 8, 2}, 
        {4, 5, 1},
        {5, 6, 2}, {5, 7, 1}, {5, 22, 1},
        {6, 7, 2},
        {7, 8, 1}, 
        {8, 9, 1},
        {9, 10, 1}, {9, 19, 2},
        {10, 11, 1}, {10, 18, 2},
        {11, 12, 2}, {11, 17, 1},
        {12, 13, 2}, {13, 14, 2}, {13, 21, 1},
        {14, 15, 1}, {14, 16, 1}, {14, 20, 1},
        {16, 17, 2}, 
        {17, 18, 2}, 
        {18, 19, 2},
        {20, 21, 2}, {20, 22, 1}, 
        {21, 22, 2}
    };

    // Populating the graph
    for(auto edge:edges) {
        graph[edge[0]].push_back({edge[1], edge[2]});
        graph[edge[1]].push_back({edge[0], edge[2]});
    }

    // Initialising the priority queue
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    // Initialising the shortest path vector
    vector<int> shortest_paths(number_of_nodes, INT_MAX);

    // Distance from source node to source node is 0
    shortest_paths[source_node] = 0; 
    pq.push({source_node, 0});

    while (!pq.empty()) {
        // Get the element with least distance from source in the priority queue
        pair<int, int> top = pq.top();
        pq.pop();

        for (auto weighed_nodes : graph[top.first]) {
            int adj_node = weighed_nodes.first;
            int weight = weighed_nodes.second;

            /* If the distance is shorter from the given node, then its better to consider the route from this node 
               rather than the previous node and calculate the new distance to all the connected nodes */
            int new_weight = shortest_paths[top.first] + weight;
            if(shortest_paths[adj_node] > new_weight) {
                shortest_paths[adj_node] = new_weight;
                pq.push({adj_node, shortest_paths[adj_node]});
            }
        }
    }  
    // Remove the element at first index as node 0 does not exist.
    shortest_paths.erase(shortest_paths.begin());  
    
    int index=0;
    for(auto i:shortest_paths) cout << "Shortest distance to " << ++index << " from 1 is " << i << "\n";

    return 0;
}