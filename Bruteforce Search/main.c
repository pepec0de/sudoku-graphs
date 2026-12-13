#include <sudokugen.h>
#include <graph.h>
#include <bitfield.h>

int sudoku_gen_graph_search() {
    bool verbose = false;
    if (verbose) 
        printf("N = %d\nNS = %d\n", N, NS);

    SudokuSet* solutions_set;
    solutions_set = malloc(sizeof(SudokuSet));
    sudoku_t base;
    clean(base);

    solutions_set->size = 300;
    solutions_set->solutions = malloc(solutions_set->size * sizeof(sudoku_t));
    
    uint16_t* sol_cont = malloc(sizeof(uint16_t));
    *(sol_cont) = 0;

    findSolutions(base, solutions_set, sol_cont, verbose);

    printf("N SUDOKUS = %d\n\n", *sol_cont);
    
    memcpy(base, solutions_set->solutions[0], sizeof(sudoku_t));

    free(solutions_set->solutions);
    free(sol_cont);
    free(solutions_set);

    GraphSet* graph_set = initGraph(base);
    adjm_t adjm;

    cleanAdjm(adjm);
    printSudoku(base);
    printGraph(adjm, graph_set);

    searchGraphs(adjm, graph_set, 0, verbose);

    printf("\n\nN GRAPHS = %d\n\n", graph_set->n_solutions);

    printf("##########################################\n\nCOMPARE\n\n");
    //printf("N UNIQUES = %d\n\n", compareSet(graph_set));


    int_set_t uniques = compareEqualSet(graph_set);

    printf("\n\nN UNIQUE GRAPHS!!!! = %d\n\n", uniques);

    printJson(graph_set);

    free(graph_set->solutions);
    free(graph_set);

    return 0;
}

int defined_sudoku_graph_search() {
    bool verbose = true;
    if (verbose) 
        printf("N = %d\nNS = %d\n", N, NS);

    //sudoku_t sudoku3 = {{1,1,1}, {2,2,2}, {3,3,3}};
    sudoku_t sudoku = {{3,3,3}, {2,2,2}, {1,1,1}};
    //sudoku_t sudoku4 = {{4,4,4,4}, {3,3,3,3}, {2,2,2,2}, {1,1,1,1}};

    GraphSet* graph_set = initGraph(sudoku);
    adjm_t adjm;

    cleanAdjm(adjm);
    printSudoku(sudoku);
    printGraph(adjm, graph_set);

    searchGraphs(adjm, graph_set, 0, verbose);

    printf("\n\nN GRAPHS = %d\n\n", graph_set->n_solutions);

    printf("##########################################\n\nCOMPARE\n\n");
    //printf("N UNIQUES = %d\n\n", compareSet(graph_set));


    int_set_t uniques = compareEqualSet(graph_set);

    printf("\n\nN UNIQUE GRAPHS!!!! = %d\n\n", uniques);

    free(graph_set->solutions);
    free(graph_set);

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

void test_build_graph() {
    bool verbose = false;
    if (verbose) 
        printf("N = %d\nNS = %d\n", N, NS);

    SudokuSet* solutions_set;
    solutions_set = malloc(sizeof(SudokuSet));
    sudoku_t base;
    clean(base);

    solutions_set->size = 300;
    solutions_set->solutions = malloc(solutions_set->size * sizeof(sudoku_t));
    
    uint16_t* sol_cont = malloc(sizeof(uint16_t));
    *(sol_cont) = 0;

    findSolutions(base, solutions_set, sol_cont, verbose);

    printf("N SUDOKUS = %d\n\n", *sol_cont);
    
    memcpy(base, solutions_set->solutions[0], sizeof(sudoku_t));

    free(solutions_set->solutions);
    free(sol_cont);
    free(solutions_set);

    GraphSet* graph_set = initGraph(base);
    adjm_t adjm;

    cleanAdjm(adjm);
    printSudoku(base);
    printGraph(adjm, graph_set);

    searchGraphs(adjm, graph_set, 0, verbose);

    printf("\n\nN GRAPHS = %d\n\n", graph_set->n_solutions);

    printf("##########################################\n\nCOMPARE\n\n");
    //printf("N UNIQUES = %d\n\n", compareSet(graph_set));


    int_set_t uniques = compareEqualSet(graph_set);

    printf("\n\nN UNIQUE GRAPHS!!!! = %d\n\n", uniques);

    graph_t* graph = buildGraph(graph_set->solutions[0], graph_set->labels);
    printf("Finish building graph\n");
    printGraphTest(graph);
    freeGraph(graph);

    free(graph_set->solutions);
    free(graph_set);

}

int main() {
    //return defined_sudoku_graph_search();
    //return sudoku_gen_graph_search();

    test_build_graph();
}