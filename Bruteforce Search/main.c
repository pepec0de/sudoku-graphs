#include <sudokugen.h>
#include <adjacency_matrix_search.h>
#include <bitfield.h>
#include <isomorphism.h>
#include <graph_t.h>


int generate_sudoku(sudoku_t sudoku, bool verbose) {
    if (verbose) 
        printf("N = %d\nNS = %d\n", N, NS);

    SudokuSet* solutions_set;
    solutions_set = malloc(sizeof(SudokuSet));
    clean(sudoku);

    solutions_set->size = 300;
    solutions_set->solutions = malloc(solutions_set->size * sizeof(sudoku_t));
    
    uint16_t* sol_cont = malloc(sizeof(uint16_t));
    *(sol_cont) = 0;

    findSolutions(sudoku, solutions_set, sol_cont, verbose);

    printf("N SUDOKUS = %d\n\n", *sol_cont);
    
    memcpy(sudoku, solutions_set->solutions[0], sizeof(sudoku_t));

    free(solutions_set->solutions);
    free(sol_cont);
    free(solutions_set);

    return 0;
}

AdjSet_t* graph_search(bool verbose) {
    sudoku_t sudoku0;

    generate_sudoku(sudoku0, verbose);

    AdjSet_t* adj_set = init_adjacency_set(sudoku0);
    adjm_t adjm;

    cleanAdjm(adjm);
    printSudoku(sudoku0);
    printAdjm(adjm, adj_set);

    searchGraphs(adjm, adj_set, 0, verbose);

    printf("\n\nN GRAPHS = %d\n\n", adj_set->n_solutions);

    return adj_set;
}

void build_graph(uint8_t idx, AdjSet_t* adj_set) {
    printf("Building graph %d with adj matrix:\n", idx);
    printAdjm(adj_set->solutions[idx], adj_set);
    graph_t* graph = buildGraph(adj_set->solutions[idx], adj_set->labels);
    printf("Finish building graph\n");
    printGraphTest(graph);
    freeGraph(graph);
    graph = NULL;
}

void test_build_graph() {
    AdjSet_t* adj_set = graph_search(false);

    uint8_t idx = 0;
    while (idx <= 26) {
        build_graph(idx, adj_set);
        idx++;
    }

    freeAdjSet(adj_set);
}

void isomorphism_test() {
    AdjSet_t* adj_set = graph_search(false);

    printf("##########################################\n\nCOMPARE\n\n##########################################\n\n");

    //int_set_t n_uniques_by_adjm = compareSet_by_adjacency_matrix(adj_set);
    //printf("N UNIQUES BY ADJACENCY MATRIX = %d\n\n", n_uniques_by_adjm);
    
    IndexSet_t* uniques_by_graphs = compareSet_by_graph(adj_set);
    printf("N UNIQUES BY ISOMORPHISM = %d\n\n", uniques_by_graphs->n_uniques);

    uint64_t* hashes = malloc(uniques_by_graphs->n_uniques * sizeof(uint64_t));
    for (int_set_t i = 0; i < uniques_by_graphs->n_uniques; ++i) {
        hashes[i] = hashCode(adj_set, uniques_by_graphs->indices[i]);
        printf("Hash for unique graph %d (index %d): %ld\n", i, uniques_by_graphs->indices[i], hashes[i]);
    }

    free(hashes);
    freeIndexSet(uniques_by_graphs);
    
    freeAdjSet(adj_set);
}

int main() {
    isomorphism_test();
    return 0;
}

int defined_sudoku_graph_search() {
    bool verbose = true;
    if (verbose) 
        printf("N = %d\nNS = %d\n", N, NS);

    //sudoku_t sudoku3 = {{1,1,1}, {2,2,2}, {3,3,3}};
    sudoku_t sudoku = {{3,3,3}, {2,2,2}, {1,1,1}};
    //sudoku_t sudoku4 = {{4,4,4,4}, {3,3,3,3}, {2,2,2,2}, {1,1,1,1}};

    AdjSet_t* adj_set = init_adjacency_set(sudoku);
    adjm_t adjm;

    cleanAdjm(adjm);
    printSudoku(sudoku);
    printAdjm(adjm, adj_set);

    searchGraphs(adjm, adj_set, 0, verbose);

    printf("\n\nN GRAPHS = %d\n\n", adj_set->n_solutions);

    freeAdjSet(adj_set);

    return 0;
}

int test_binseqs() {

    uint8_t n, k;
    scanf("%hhu", &n);
    scanf("%hhu", &k);

    BinSeqs* bin_seqs = getSequences(n, k);

    for (int_seq_t idx = 0; idx < bin_seqs->n; ++idx) {
        for (uint8_t i = 0; i < n; ++i) {
            printf("%d", bin_seqs->table[idx][i]);
        }
        printf("\n");
    }

    printf("N = %d\n", bin_seqs->n);

    free_BinSeqs(bin_seqs);
    return 0;
}