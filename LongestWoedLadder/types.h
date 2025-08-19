#pragma once
#include <unordered_map>
#include <string>
#include <optional>
#include <algorithm>

using Vertex = int;
using Word = std::string;
using AdjList = std::unordered_map<Vertex, std::vector<Vertex>>;

class WordVertexBimap {
	std::vector<Word> vertexToWord_;
	std::unordered_map<Word, Vertex> wordToVertex_;
	Vertex idToAssign_;
public:
	WordVertexBimap();
	bool tryInsert(const Word& w);
	std::optional<Vertex> toVertex(const Word& w);
	std::optional<Word> toWord(const Vertex& v);
};

class Graph {
	AdjList adjList_;
public:
	WordVertexBimap bimap;
	bool insertEdge(const Word& w1, const Word& w2);
	Graph();
};

