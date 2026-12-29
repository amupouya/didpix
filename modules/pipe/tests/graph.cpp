#include <didpix/pipe/graph.hpp>
#include <gtest/gtest.h>
#include <array>
#include <system_error>

namespace didpix::pipe {

namespace {

const Type image{Kind::image, "HWC", "u8", "pixels", 0};

Node unary(Id id) {
    return {id, {12, 3}, {{0, image}}, {{0, image}}};
}

// Declaration order is deliberately different from source -> fork -> join.
Recipe diamond() {
    auto join = unary(3);
    join.inputs[0].many = true;
    return {4,
            {{0, "camera", image}},
            {join, unary(1), unary(2), unary(0)},
            {{{{}, 0}, 0, 0}, {{0, 0}, 2, 0}, {{0, 0}, 1, 0}, {{1, 0}, 3, 0}, {{2, 0}, 3, 0}},
            {{0, "final", {3, 0}}, {1, "left", {1, 0}}, {2, "raw", {{}, 0}}}};
}

Selection select(const Graph &graph, std::initializer_list<Id> ids) {
    return graph.select(ids);
}

} // namespace

TEST(Graph, StableDiamondAndRequestedBranches) {
    Graph graph(diamond());
    const auto all = select(graph, {1, 0});
    EXPECT_EQ(all.nodes, (std::vector<size_t>{3, 2, 1, 0}));
    EXPECT_EQ(all.outputs, (std::vector<size_t>{1, 0}));
    EXPECT_EQ(all.sources, (std::vector<size_t>{0}));
    EXPECT_EQ(graph.inputs(0)[0].from, (Slot{1, 0}));
    EXPECT_EQ(select(graph, {1}).nodes, (std::vector<size_t>{3, 1}));
    EXPECT_TRUE(select(graph, {2}).nodes.empty());
    EXPECT_THROW((void)select(graph, {}), GraphError);
    EXPECT_THROW((void)select(graph, {1, 1}), GraphError);
    EXPECT_THROW((void)select(graph, {7}), GraphError);

    auto reordered = graph.recipe();
    std::swap(reordered.nodes[0], reordered.nodes[3]);
    EXPECT_EQ(select(Graph(std::move(reordered)), {0}).nodes, (std::vector<size_t>{0, 2, 1, 3}));
}

TEST(Graph, ExplicitBypassSelectsOnlyOneProducer) {
    auto recipe = diamond();
    auto &join = recipe.nodes.front();
    join.inputs[0].many = false;
    join.inputs.push_back({1, image});
    recipe.edges.back().input = 1;
    join.enabled = false;
    EXPECT_THROW((void)Graph(recipe), GraphError);
    join.bypass = {{0, 1}};
    const Graph graph(recipe);
    EXPECT_EQ(select(graph, {0}).nodes, (std::vector<size_t>{3, 2}));
    EXPECT_EQ(graph.output(0), (Slot{2, 0}));
    join.bypass = {{0, 4}};
    EXPECT_THROW((void)Graph(recipe), GraphError);
    join.bypass = {{0, 0}};
    join.outputs[0].type.kind = Kind::tensor;
    EXPECT_THROW((void)Graph(recipe), GraphError);
    EXPECT_EQ(graph.output(0), (Slot{2, 0}));
}

TEST(Graph, ClosedCycleExcludesBlockedDescendant) {
    auto recipe = diamond();
    recipe.nodes.push_back(unary(8));
    recipe.nodes.push_back(unary(9));
    recipe.nodes.push_back(unary(10));
    recipe.edges.insert(recipe.edges.end(), {{{9, 0}, 8, 0}, {{10, 0}, 9, 0}, {{9, 0}, 10, 0}});
    try {
        (void)Graph(recipe);
        FAIL();
    } catch (const GraphError &error) {
        EXPECT_EQ(error.fault, GraphFault::cycle);
        EXPECT_EQ(error.cycle, (std::vector<Id>{9, 10, 9}));
    }
}

TEST(Graph, RejectAmbiguousMissingAndIncompatibleEndpoints) {
    auto recipe = diamond();
    recipe.edges[3].from.port = 21;
    try {
        (void)Graph(recipe);
        FAIL();
    } catch (const GraphError &error) {
        EXPECT_EQ(error.edge, 3u);
        EXPECT_EQ(error.node, 1u);
        EXPECT_EQ(error.port, 21u);
    }
    recipe = diamond();
    recipe.nodes[0].inputs[0].many = false;
    EXPECT_THROW((void)Graph(recipe), GraphError);
    recipe.edges.pop_back();
    recipe.nodes[0].inputs.push_back({2, image});
    EXPECT_THROW((void)Graph(recipe), GraphError);
    recipe.nodes[0].inputs.back().required = false;
    EXPECT_NO_THROW((void)Graph(recipe));
    for (const auto &type :
         std::array{Type{Kind::tensor}, Type{Kind::image, "CHW"}, Type{Kind::image, "", "f32"},
                    Type{Kind::image, "", "", "mm"}, Type{Kind::image, "", "", "", 1}}) {
        recipe.nodes[0].inputs[0].type = type;
        EXPECT_THROW((void)Graph(recipe), GraphError);
    }
}

TEST(Graph, RejectDuplicateBindingsAndBadDeclarations) {
    EXPECT_THROW((void)Graph(Recipe{}), GraphError);
    auto recipe = diamond();
    recipe.nodes[0].id = 2;
    EXPECT_THROW((void)Graph(recipe), GraphError);
    recipe = diamond();
    recipe.nodes[1].outputs.push_back({0, image});
    EXPECT_THROW((void)Graph(recipe), GraphError);
    recipe = diamond();
    recipe.outputs[0].name = "left";
    EXPECT_THROW((void)Graph(recipe), GraphError);
    recipe = diamond();
    recipe.sources.push_back({0, "other", image});
    EXPECT_THROW((void)Graph(recipe), GraphError);
    recipe = diamond();
    recipe.outputs[0].from = {{}, 21};
    EXPECT_THROW((void)Graph(recipe), GraphError);
}

TEST(Graph, MultipleOutputsAndIndependentSources) {
    Recipe recipe{0,
                  {{1, "right", image}, {0, "left", image}},
                  {unary(8), unary(3)},
                  {{{{}, 0}, 3, 0}, {{{}, 1}, 8, 0}},
                  {{0, "image", {8, 0}}, {1, "metadata", {8, 1}}, {2, "left", {3, 0}}}};
    recipe.nodes[0].outputs.push_back({1, {Kind::scalar}});
    Graph graph(std::move(recipe));
    EXPECT_EQ(graph.output(1), (Slot{0, 1}));
    EXPECT_EQ(select(graph, {1, 0}).nodes, (std::vector<size_t>{0}));
    EXPECT_EQ(select(graph, {2, 1}).nodes, (std::vector<size_t>{0, 1}));
    EXPECT_EQ(select(graph, {2}).sources, (std::vector<size_t>{1}));
}

TEST(Graph, IndependentBudgetsAndCancellation) {
    for (const auto &limits :
         std::array{GraphLimits{.nodes = 3}, GraphLimits{.ports = 7}, GraphLimits{.bindings = 3},
                    GraphLimits{.edges = 4}, GraphLimits{.text_bytes = 1}}) {
        EXPECT_THROW((void)Graph(diamond(), limits), std::length_error);
    }
    std::stop_source stop;
    stop.request_stop();
    EXPECT_THROW((void)Graph(diamond(), {}, stop.get_token()), std::system_error);
    Graph graph(diamond());
    EXPECT_THROW((void)graph.select(std::array<Id, 1>{0}, stop.get_token()), std::system_error);
}

TEST(Graph, IterativeChainWithZeroAndSparseIdentities) {
    Recipe recipe{0, {{0, "input", image}}};
    Wire current{{}, 0};
    constexpr size_t count = 16384;
    for (size_t i = 0; i < count; ++i) {
        auto id = Id(i) * 1000000000;
        recipe.nodes.push_back(unary(id));
        recipe.edges.push_back({current, id, 0});
        current = {id, 0};
    }
    recipe.outputs.push_back({0, "out", current});
    Graph graph(std::move(recipe));
    auto selected = select(graph, {0});
    ASSERT_EQ(selected.nodes.size(), count);
    for (size_t i = 0; i < count; ++i) {
        ASSERT_EQ(selected.nodes[i], i);
    }
}

} // namespace didpix::pipe
