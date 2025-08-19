#include "pch.h"
#include "types.h"


namespace TypesTests {
    TEST(Graph, InsertWorksOnNewEdge) {
        Graph g = Graph();
        EXPECT_TRUE(g.insertEdge("a", "b"));
    }
    TEST(Graph, InsertRejectsDuplicate) {
        Graph g = Graph();
        g.insertEdge("a", "b");
        EXPECT_FALSE(g.insertEdge("a", "b"));
    }
    TEST(WordVertexBimap, RejectsDuplicate) {
        WordVertexBimap bm = WordVertexBimap();
        EXPECT_TRUE(bm.tryInsert("a"));
        EXPECT_FALSE(bm.tryInsert("a"));
    }
    TEST(WordVertexBimap, CorrectIndexing) {
        WordVertexBimap bm = WordVertexBimap();
        bm.tryInsert("a");
        bm.tryInsert("a");
        bm.tryInsert("b");

        EXPECT_EQ(bm.toWord(0), "a");
        EXPECT_EQ(bm.toWord(1), "b");
        EXPECT_EQ(bm.toWord(2), std::nullopt);
    }
    TEST(WordVertexBimap, CorrectReverseIndexing) {
        WordVertexBimap bm = WordVertexBimap();
        bm.tryInsert("a");
        bm.tryInsert("a");
        bm.tryInsert("b");

        EXPECT_EQ(bm.toVertex("a"), 0);
        EXPECT_EQ(bm.toVertex("b"), 1);
        EXPECT_EQ(bm.toVertex("c"), std::nullopt);
    }
}