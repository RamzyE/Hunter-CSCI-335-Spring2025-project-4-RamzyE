#include "Graph.hpp"
Graph VertexCover::readFromFile(const std::string &filename) {
    Graph contents;
    std::ifstream fileRead(filename);
    if (fileRead.is_open()) {
        std::string currLine;
        while (std::getline(fileRead, currLine)) {
            Vertex vertexInput = currLine.substr(21, 3);
            Vertex vertexOutput = currLine.substr(51, 3);
            contents[vertexInput].insert(vertexOutput);
        }
        fileRead.close();
    } else {
        throw std::runtime_error("Couldn't process file.");
    }
    return contents;
}
std::unordered_set<Vertex> VertexCover::cover_graph(Graph g) {
    std::unordered_set<Vertex> cover;
    while (!g.empty()) {
        Vertex maxVertex;
        Neighbors maxNeighbors;
        int maxEdge = 0;
        for (auto it = g.begin(); it != g.end(); ++it) {
            Vertex currVertex = it->first;
            Neighbors currNeighbors = it->second;
            if (currNeighbors.size() > maxEdge) {
                maxEdge = currNeighbors.size();
                maxVertex = currVertex;
                maxNeighbors = currNeighbors;
            }
        }
        cover.insert(maxVertex);
        for (auto itN = maxNeighbors.begin(); itN != maxNeighbors.end(); ++itN) {
            g[*itN].erase(maxVertex);
            if (g[*itN].size() == 0) {
                g.erase(*itN);
            }
        }
        g.erase(maxVertex);
    }
    return cover;
}