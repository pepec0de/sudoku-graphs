#include <adjacency_matrix_search.h>

AdjSet_t* init_adjacency_set(sudoku_t sudoku) {
    AdjSet_t* adj_set = malloc(sizeof(AdjSet_t));

    memcpy(adj_set->sudoku, sudoku, sizeof(sudoku_t));

    adj_set->n_solutions = 0;

    adj_set->solutions_size = 10000; // def = 10000
    adj_set->solutions = malloc(adj_set->solutions_size * sizeof(adjm_t));
    
    for (uint8_t c = 0; c < GRAPH_ORDER; ++c) {
        // valueOfCell method
        uint8_t i = c / N, j = c % N;
        adj_set->labels[c] = sudoku[i][j];
    }

    uint8_t k_bits;
    for (uint8_t c = 0; c < GRAPH_ORDER - 1; ++c) {
        k_bits = 0;
        for (int j = c+1; j < GRAPH_ORDER; ++j)
            if (adj_set->labels[c] != adj_set->labels[j]) ++k_bits;
        adj_set->k_bits_vct[c] = k_bits;
    }

    return adj_set;
}

void freeAdjSet(AdjSet_t* adj_set) {
    if (adj_set == NULL)
        return;

    if (adj_set->solutions != NULL)
        free(adj_set->solutions);

    free(adj_set);
}

void cleanAdjm(adjm_t a1) {
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i)
        for (uint8_t j = 0; j < GRAPH_ORDER; ++j)
            a1[i][j] = 0;
}

void searchGraphs(adjm_t graph, AdjSet_t* adj_set, uint8_t start, bool verbose) {
    // Temporal
    if (adj_set->n_solutions == adj_set->solutions_size) return;

    // Casos base:
    /***
     * Comprobar numero de 1's por cada nodo
        (como es matriz simetrica no hay comprobar columnas aparte)
        * Lo primero que hacemos es descartar el grafo actual por si hay
        * alguna adyacencia mal puesta (puede pasar por el tema de la simetria)
    ***/

    // Comprobacion grafo invalido
    uint8_t n_ones;
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        n_ones = 0;
        for (uint8_t j = 0; j < GRAPH_ORDER; ++j) {
            if (graph[i][j]) ++n_ones;
        }
        if (n_ones > adj_set->labels[i])
            // El nodo actual tiene mas aristas que las que debe tener -> descartado
            return;
    }

    // Comprobacion grafo completo
    bool grafoCompleto = true;
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        n_ones = 0;
        for (uint8_t j = 0; j < GRAPH_ORDER; ++j) {
            n_ones += graph[i][j]; // = if (graph[i][j]) ++n_ones;
        }

        // Comprobacion grafo incompleto
        if (adj_set->labels[i] != n_ones) {
            grafoCompleto = false;
            break;
        }
    }
    
    // Comprobaciones combinadas (no hay mayor eficencia que lo de arriba)
    /*
    bool grafoCompleto = true;
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        uint8_t n_ones = 0;
        for (uint8_t j = 0; j < GRAPH_ORDER; ++j) {
            //n_ones += graph[i][j];
            if (graph[i][j]) ++n_ones;
        }

        // Comprobacion de grafo invalido
        // Si el nodo actual tiene mas aristas que su etiqueta -> se descarta
        if (n_ones > adj_set->labels[i])
            return;

        // Comprobacion grafo incompleto
        if (n_ones != adj_set->labels[i]) {
            grafoCompleto = false;
            break;
        }
    }
    */

    if (grafoCompleto) {
        if (verbose) {
            if (N == 3 || (N > 3 && adj_set->n_solutions % 1000 == 0))
                printf("[VERBOSE] GRAPH %d\n", adj_set->n_solutions);
            if (N == 3) printAdjm(graph, adj_set);
        }

        memcpy(adj_set->solutions[adj_set->n_solutions++], graph, sizeof(adjm_t));
        
        // TODO: Aumentar capacidad conjunto de soluciones -> usar realloc
        if (adj_set->n_solutions == adj_set->solutions_size) {
            //exit(9); // temporal
            return;
        }
    }

    /***
     Generar secuencias de GRAPH_ORDER-N bits con valueOfCell(i) ones
        La primera siempre es valueOfCell(0) = 1 (orden lexicografico)

        Aplicar secuencias al grafo

        Una vez aplicadas las secuencias (cumpliendo con la simetria de la matriz)
        Recalcular secuencias teniendo en cuenta restricciones MAX_EDGES*2

    ***/
    
    /*
    Hacer directamente ++start y reajustar el parametro n_ones
    para no tener que hacer la comprobacion de grafoCompleto y grafo no valido
    // Resultados: para N = 3 N_GRAPHS = 93
    */
    
    if (start == GRAPH_ORDER-1)
        return;

    n_ones = 0;
    while (n_ones == 0) {
        n_ones = adj_set->labels[start];
        for (uint8_t j = 0; j < start; ++j) {
            if (n_ones == 0)
                break;

            if (graph[start][j])
                --n_ones;
        }
        
        if (n_ones == 0) {
            ++start;
            if (start == GRAPH_ORDER-1)
                return;
        }
    }

    uint8_t k_bits = adj_set->k_bits_vct[start];

    // nCr(k_bits, n_ones) Must happen k_bits >= n_ones
    if (n_ones > k_bits)
        n_ones = k_bits;

    BinSeqs* bin_seqs = getSequences(k_bits, n_ones);
    for (int_seq_t j = 0; j < bin_seqs->n; ++j) {
        adjm_t cGraph;
        memcpy(cGraph, graph, sizeof(adjm_t));
        apply_binary_seq(cGraph, adj_set, bin_seqs->table[j], start);
        // Caso recursivo
        searchGraphs(cGraph, adj_set, start+1, verbose);
    }
    free_BinSeqs(bin_seqs);

}

void apply_binary_seq(adjm_t graph, AdjSet_t* adj_set, bool* bin_seq, uint8_t idx) {
    uint8_t i_seq = 0;
    for (uint8_t j = idx + 1; j < GRAPH_ORDER; ++j)
        if (adj_set->labels[idx] != adj_set->labels[j])
            set(graph, idx, j, bin_seq[i_seq++]);
}

void set(adjm_t graph, uint8_t i, uint8_t j, bool x) {
    graph[i][j] = x;
    graph[j][i] = x;
}

void printAdjm(adjm_t graph, AdjSet_t* adj_set) {
    if (adj_set == NULL)
        return;
    
    // Cabecera con los valores
    printf("         ");
    for (int i = 0; i < GRAPH_ORDER; i++) {
        printf("%d,", adj_set->labels[i]);
    }
    printf("\n         ");
    for (int i = 0; i < GRAPH_ORDER; i++) {
        printf("%d ", (i + 1) % 10);
    }
    printf("\n");

    // Filas del grafo
    for (int i = 0; i < GRAPH_ORDER; ++i) {
        printf("(%d), %d : ", adj_set->labels[i], (i + 1) % 10);
        for (int j = 0; j < GRAPH_ORDER; ++j) {
            if (graph[i][j] || i == j || adj_set->labels[i] == adj_set->labels[j]) {
                printf("%d ", graph[i][j]);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }

    printf("\n");
}

void printJson(AdjSet_t* adj_set) {
    printf("{\n");
    printf("\t\"N\": %d,\n", N);
    printf("\t\"labels\": [");
    for (int i = 0; i < GRAPH_ORDER; ++i) {
        printf("%d", adj_set->labels[i]);
        if (i < GRAPH_ORDER - 1)
            printf(", ");
    }
    printf("],\n");
    printf("\t\"graphs\": [\n");
    for (int_set_t i = 0; i < adj_set->n_solutions; ++i) {
        printGraphJson(adj_set->solutions[i], adj_set, i);
        if (i < adj_set->n_solutions - 1)
            printf(",\n");
        else
            printf("\n");
    }
    printf("\t]\n");
    printf("}\n");
}

void printGraphJson(adjm_t graph, AdjSet_t* adj_set, int_set_t idx) {
    /*
    {
        "id": "g0",
        "name": "Adyacencia por 1 movimiento",
        "directed": false,
        "adjacency": [
            [0, 1, 1],
            [1, 0, 1],
            [1, 1, 0]
        ]
    }
    */

    printf("{\n");
    printf("\t\"id\": \"g%d\",\n", idx);
    printf("\t\"adjacency\": [\n");
    for (int i = 0; i < GRAPH_ORDER; ++i) {
        printf("\t\t[");
        for (int j = 0; j < GRAPH_ORDER; ++j) {
            printf("%d", graph[i][j]);
            if (j < GRAPH_ORDER - 1) printf(", ");
    }
    printf("]");
        if (i < GRAPH_ORDER - 1) printf(",\n");
        else printf("\n");
    }
    printf("\t\t]\n");
    printf("}\n");
}

//////////////////////// SEARCH ALGORITHM
/*
Graph search algorithm: fill the rows with the lower degrees first in order to
reduce the search tree at the top.

Concept: nCr(n, k to 1) is much lower than nCr(n, k to n).
*/

void search_ordered_fill(AdjSet_t* adj_set, bool verbose) {
    adjm_t zero;
    cleanAdjm(zero);

    uint8_t* sorted_idxs = malloc((GRAPH_ORDER-1) * sizeof(uint8_t));
    uint8_t* arr = malloc((GRAPH_ORDER-1) * sizeof(uint8_t));
    memcpy(arr, adj_set->labels, (GRAPH_ORDER-1) * sizeof(uint8_t));
    bubble_sort(arr, (GRAPH_ORDER-1), sorted_idxs);
    free(arr);

    __search_ordered_fill(zero, adj_set, sorted_idxs, 0, verbose);
}

void __search_ordered_fill(adjm_t graph, AdjSet_t* adj_set, uint8_t* sorted_idxs, uint8_t idx, bool verbose) {

}

bool isComplete(adjm_t graph, AdjSet_t* adj_set) {
    bool grafoCompleto = true;
    uint8_t n_ones;

    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        n_ones = 0;
        for (uint8_t j = 0; j < GRAPH_ORDER; ++j) {
            n_ones += graph[i][j]; // = if (graph[i][j]) ++n_ones;
        }

        // Comprobacion grafo incompleto
        if (adj_set->labels[i] != n_ones) {
            grafoCompleto = false;
            break;
        }
    }
    return grafoCompleto;
}