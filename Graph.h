#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <limits>
#include <algorithm>  // Add this line for std::reverse

class Graph {
private:
    std::unordered_map<std::string, std::vector<std::pair<std::string, double>>> adjList;

public:
    void addEdge(const std::string& src, const std::string& dest, double weight) {
        adjList[src].push_back({dest, weight});
        adjList[dest].push_back({src, weight}); // For undirected graph
    }
    
    void BFS(const std::string& start) {
        std::unordered_map<std::string, bool> visited;
        std::queue<std::string> q;
        
        visited[start] = true;
        q.push(start);
        
        std::cout << "BFS Traversal from " << start << ": ";
        while (!q.empty()) {
            std::string current = q.front();
            q.pop();
            std::cout << current << " ";
            
            for (const auto& neighbor : adjList[current]) {
                if (!visited[neighbor.first]) {
                    visited[neighbor.first] = true;
                    q.push(neighbor.first);
                }
            }
        }
        std::cout << std::endl;
    }
    
    std::vector<std::string> shortestPath(const std::string& src, const std::string& dest) {
        std::unordered_map<std::string, double> distance;
        std::unordered_map<std::string, std::string> previous;
        std::priority_queue<std::pair<double, std::string>, 
                          std::vector<std::pair<double, std::string>>, 
                          std::greater<std::pair<double, std::string>>> pq;
        
        for (const auto& node : adjList) {
            distance[node.first] = std::numeric_limits<double>::infinity();
        }
        
        distance[src] = 0;
        pq.push({0, src});
        
        while (!pq.empty()) {
            std::string u = pq.top().second;
            pq.pop();
            
            for (const auto& neighbor : adjList[u]) {
                std::string v = neighbor.first;
                double weight = neighbor.second;
                
                if (distance[u] + weight < distance[v]) {
                    distance[v] = distance[u] + weight;
                    previous[v] = u;
                    pq.push({distance[v], v});
                }
            }
        }
        
        // Reconstruct path
        std::vector<std::string> path;
        for (std::string at = dest; at != ""; at = previous[at]) {
            path.push_back(at);
        }
        std::reverse(path.begin(), path.end());
        
        return path;
    }
    
    void displayGraph() {
        for (const auto& node : adjList) {
            std::cout << node.first << " -> ";
            for (const auto& neighbor : node.second) {
                std::cout << "(" << neighbor.first << ", " << neighbor.second << ") ";
            }
            std::cout << std::endl;
        }
    }
};

#endif