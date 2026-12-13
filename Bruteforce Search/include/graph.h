#ifndef GRAPH_H
#define GRAPH_H

#include <commons.h>
#include <binaryseq.h>

typedef uint32_t int_set_t;
typedef struct {
    sudoku_t sudoku;
    adjm_t* solutions;
    int_set_t n_solutions;
    int_set_t solutions_size;
    uint8_t labels[GRAPH_ORDER];
    uint8_t k_bits_vct[GRAPH_ORDER-1];
    // Se omite el ultimo nodo -> no tiene nada a su izquierda
} GraphSet;

GraphSet* initGraph(sudoku_t sudoku);
void searchGraphs(adjm_t graph, GraphSet* graph_set, uint8_t start, bool verbose);
void search_ordered_fill(GraphSet* graph_set, bool verbose);
void __search_ordered_fill(adjm_t graph, GraphSet* graph_set, uint8_t* sorted_idxs, uint8_t idx, bool verbose);
void apply_binary_seq(adjm_t graph, GraphSet* graph_set, bool* bin_seq, uint8_t idx);
void set(adjm_t graph, uint8_t i, uint8_t j, bool x);
void printGraph(adjm_t graph, GraphSet* graph_data);
void cleanAdjm(adjm_t a1);

typedef struct graph_node {
    uint8_t label;
    struct graph_node** adjacent_list;
} graph_node_t;

typedef struct {
    graph_node_t** nodes;
    graph_node_t** root_nodes;
    uint8_t n_roots;
} graph_t;

void freeGraph(graph_t* graph);

uint8_t nodeIndex(const graph_t* graph, const graph_node_t* node);
void printNode(const graph_t* graph, uint8_t idx);
void printGraphTest(const graph_t* graph);

graph_t* buildGraph(adjm_t adjacency_matrix, uint8_t labels[GRAPH_ORDER]);
void visitNode(graph_node_t* current_node,
    uint8_t pos,
    graph_node_t** nodes,
    bool* visited,
    uint8_t* adjacent_list_lengths,
    adjm_t adjacency_matrix,
    uint8_t labels[GRAPH_ORDER]);
uint8_t* getLabelNodePositions(uint8_t label, uint8_t labels[GRAPH_ORDER]);
uint8_t* getAdjacentNodes(graph_node_t* current_node,
    uint8_t pos,
    adjm_t adjacency_matrix,
    uint8_t* adjacent_positions,
    uint8_t labels[GRAPH_ORDER]);

int_set_t compareSet(GraphSet* graph_set);
bool areEqualAdjm(adjm_t a1, adjm_t a2);

int_set_t compareEqualSet(GraphSet* graph_set);
bool areEqualGraph(GraphSet* graph_set, int_set_t idx1, int_set_t idx2);

int_set_t hashCode(GraphSet* graph_set, int_set_t idx);

void printJson(GraphSet* graph_set);
void printGraphJson(adjm_t graph, GraphSet* graph_set, int_set_t idx);

#endif