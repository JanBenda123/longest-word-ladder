#include "types.h"



WordVertexBimap::WordVertexBimap()
{
	vertexToWord_ = std::vector<Word>();
	wordToVertex_ = std::unordered_map<Word, Vertex>();
	idToAssign_ = 0;
}


/**
 * Inserts a word if it's not already present. If present, does not overwrite
 * @param w The word to insert.
 * @return True if inserted, false otherwise.
 */
bool WordVertexBimap::tryInsert(const Word& w)
{
	if (wordToVertex_.count(w))
	{
		return false;
	}
	vertexToWord_.push_back(w);
	wordToVertex_[w] = idToAssign_;
	++idToAssign_;
	return true;
}

std::optional<Vertex> WordVertexBimap::toVertex(const Word& w)
{
	if (wordToVertex_.contains(w))
	{
		return wordToVertex_.at(w);
	}
	else return std::nullopt;
}

std::optional<Word> WordVertexBimap::toWord(const Vertex& v)
{
	if (vertexToWord_.size() > v)
	{
		return vertexToWord_[v];
	}
	else return std::nullopt;
}


Graph::Graph()
{
	bimap = WordVertexBimap();
	adjList_ = AdjList();
}

/**
* Inserts an edge in both directions if not already present.
* @param w1 The first word defining an edge.
* @param w2 The second word defining an edge.
* @return True if inserted, false otherwise.
*/
bool Graph::insertEdge(const Word& w1, const Word& w2)
{
	bimap.tryInsert(w1);
	bimap.tryInsert(w2);
	std::optional<Vertex> ov1 = bimap.toVertex(w1);
	std::optional<Vertex> ov2 = bimap.toVertex(w2);

	if (!ov1 || !ov2) {
		return false;
	}
	Vertex& v1 = ov1.value();
	Vertex& v2 = ov2.value();
	auto& v1Edges = adjList_[v1];
	if (std::find(v1Edges.begin(), v1Edges.end(), v2) != v1Edges.end()) {
		return false;
	}
	adjList_[v1].push_back(v2);
	adjList_[v2].push_back(v1);
	return true;
}