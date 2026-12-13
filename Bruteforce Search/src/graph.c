#include <graph.h>

GraphSet* initGraph(sudoku_t sudoku) {
    GraphSet* graph_set = malloc(sizeof(GraphSet));

    memcpy(graph_set->sudoku, sudoku, sizeof(sudoku_t));

    graph_set->n_solutions = 0;

    graph_set->solutions_size = 10000; // def = 10000
    graph_set->solutions = malloc(graph_set->solutions_size * sizeof(adjm_t));
    
    for (uint8_t c = 0; c < GRAPH_ORDER; ++c) {
        // valueOfCell method
        uint8_t i = c / N, j = c % N;
        graph_set->labels[c] = sudoku[i][j];
    }

    uint8_t k_bits;
    for (uint8_t c = 0; c < GRAPH_ORDER - 1; ++c) {
        k_bits = 0;
        for (int j = c+1; j < GRAPH_ORDER; ++j)
            if (graph_set->labels[c] != graph_set->labels[j]) ++k_bits;
        graph_set->k_bits_vct[c] = k_bits;
    }

    return graph_set;
}

void cleanAdjm(adjm_t a1) {
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i)
        for (uint8_t j = 0; j < GRAPH_ORDER; ++j)
            a1[i][j] = 0;
}

void searchGraphs(adjm_t graph, GraphSet* graph_set, uint8_t start, bool verbose) {
    // Temporal
    if (graph_set->n_solutions == graph_set->solutions_size) return;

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
        if (n_ones > graph_set->labels[i])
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
        if (graph_set->labels[i] != n_ones) {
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
        if (n_ones > graph_set->labels[i])
            return;

        // Comprobacion grafo incompleto
        if (n_ones != graph_set->labels[i]) {
            grafoCompleto = false;
            break;
        }
    }
    */

    if (grafoCompleto) {
        if (verbose) {
            if (N == 3 || (N > 3 && graph_set->n_solutions % 1000 == 0))
                printf("[VERBOSE] GRAPH %d\n", graph_set->n_solutions);
            if (N == 3) printGraph(graph, graph_set);
        }

        memcpy(graph_set->solutions[graph_set->n_solutions++], graph, sizeof(adjm_t));
        
        // TODO: Aumentar capacidad conjunto de soluciones -> usar realloc
        if (graph_set->n_solutions == graph_set->solutions_size) {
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
        n_ones = graph_set->labels[start];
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

    uint8_t k_bits = graph_set->k_bits_vct[start];

    // nCr(k_bits, n_ones) Must happen k_bits >= n_ones
    if (n_ones > k_bits)
        n_ones = k_bits;

    BinSeqs* bin_seqs = getSequences(k_bits, n_ones);
    for (int_seq_t j = 0; j < bin_seqs->n; ++j) {
        adjm_t cGraph;
        memcpy(cGraph, graph, sizeof(adjm_t));
        apply_binary_seq(cGraph, graph_set, bin_seqs->table[j], start);
        // Caso recursivo
        searchGraphs(cGraph, graph_set, start+1, verbose);
    }
    free_BinSeqs(bin_seqs);

}

void apply_binary_seq(adjm_t graph, GraphSet* graph_set, bool* bin_seq, uint8_t idx) {
    uint8_t i_seq = 0;
    for (uint8_t j = idx + 1; j < GRAPH_ORDER; ++j)
        if (graph_set->labels[idx] != graph_set->labels[j])
            set(graph, idx, j, bin_seq[i_seq++]);
}

void set(adjm_t graph, uint8_t i, uint8_t j, bool x) {
    graph[i][j] = x;
    graph[j][i] = x;
}

void printGraph(adjm_t graph, GraphSet* graph_set) {
    // Cabecera con los valores
    printf("         ");
    for (int i = 0; i < GRAPH_ORDER; i++) {
        printf("%d,", graph_set->labels[i]);
    }
    printf("\n         ");
    for (int i = 0; i < GRAPH_ORDER; i++) {
        printf("%d ", (i + 1) % 10);
    }
    printf("\n");

    // Filas del grafo
    for (int i = 0; i < GRAPH_ORDER; ++i) {
        printf("(%d), %d : ", graph_set->labels[i], (i + 1) % 10);
        for (int j = 0; j < GRAPH_ORDER; ++j) {
            if (graph[i][j] || i == j || graph_set->labels[i] == graph_set->labels[j]) {
                printf("%d ", graph[i][j]);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }

    printf("\n");
}

void printJson(GraphSet* graph_set) {
    printf("{\n");
    printf("\t\"N\": %d,\n", N);
    printf("\t\"labels\": [");
    for (int i = 0; i < GRAPH_ORDER; ++i) {
        printf("%d", graph_set->labels[i]);
        if (i < GRAPH_ORDER - 1)
            printf(", ");
    }
    printf("],\n");
    printf("\t\"graphs\": [\n");
    for (int_set_t i = 0; i < graph_set->n_solutions; ++i) {
        printGraphJson(graph_set->solutions[i], graph_set, i);
        if (i < graph_set->n_solutions - 1)
            printf(",\n");
        else
            printf("\n");
    }
    printf("\t]\n");
    printf("}\n");
}

void printGraphJson(adjm_t graph, GraphSet* graph_set, int_set_t idx) {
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

void search_ordered_fill(GraphSet* graph_set, bool verbose) {
    adjm_t zero;
    cleanAdjm(zero);

    uint8_t* sorted_idxs = malloc((GRAPH_ORDER-1) * sizeof(uint8_t));
    uint8_t* arr = malloc((GRAPH_ORDER-1) * sizeof(uint8_t));
    memcpy(arr, graph_set->labels, (GRAPH_ORDER-1) * sizeof(uint8_t));
    bubble_sort(arr, (GRAPH_ORDER-1), sorted_idxs);
    free(arr);

    __search_ordered_fill(zero, graph_set, sorted_idxs, 0, verbose);
}

void __search_ordered_fill(adjm_t graph, GraphSet* graph_set, uint8_t* sorted_idxs, uint8_t idx, bool verbose) {

}

//////////////////////// COMPARE GRAPHS

int_set_t compareSet(GraphSet* graph_set) {
    int_set_t n_uniques = 0;
    bool is_unique;

    for (int_set_t i = 0; i < graph_set->n_solutions; ++i) {
        is_unique = true;

        for (int_set_t j = 0; j < i; ++j) {
            if (areEqualAdjm(graph_set->solutions[i], graph_set->solutions[j])) {
                is_unique = false;
                break;
            }
        }

        if (is_unique)
            ++n_uniques;
    }

    return n_uniques;
}

bool areEqualAdjm(adjm_t a1, adjm_t a2) {
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i)
        for (uint8_t j = 0; j < GRAPH_ORDER; ++j)
            if (a1[i][j] != a2[i][j])
                return false;

    return true;
}

int_set_t hashCode(GraphSet* graph_set, int_set_t idx) {
    int_set_t code = 1;
    adjm_t graph;
    memcpy(graph, graph_set->solutions[idx], sizeof(adjm_t));
    int_set_t edge_mult;
    // TODO: code hashCode func to check isomorphism between graphs
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        edge_mult = 0;
        for (uint8_t j = 0; j < GRAPH_ORDER; ++j) {
            if (graph[i][j])
                edge_mult += (graph_set->labels[j]);
        }
        // original idea: 
        //code += edge_mult;
        //better:
        code *= edge_mult;
    }
    
    return code;
}

// Check isomorphism between graphs
int_set_t compareEqualSet(GraphSet* graph_set) {
    int_set_t n_uniques = 0;//, hash_i, hash_j;
    bool is_unique;

    for (int_set_t i = 0; i < graph_set->n_solutions; ++i) {
        is_unique = true;

        for (int_set_t j = 0; j < i; ++j) {
            
            if (areEqualGraph(graph_set, i, j)) {
            //hash_i = hashCode(graph_set, i);
            //hash_j = hashCode(graph_set, j); 
            //if (hash_i == hash_j) {
                is_unique = false;
                //printf("NOT UNIQUES (hashCodes) %d == %d\n", hash_i, hash_j);
                break;
            }
        }
        if (is_unique) {
            ++n_uniques;
            printf("Unique %d (graph_set position %d), hashCode = %d\n", n_uniques, i, hashCode(graph_set, i));
            printGraph(graph_set->solutions[i], graph_set);
        }
    }

    return n_uniques;
}

void take_mat_at(uint8_t curr_etiqueta, GraphSet* graph_set, uint8_t matriz[N][N], adjm_t a1) {
    for (uint8_t i = 0; i < N; ++i)
            for (uint8_t j = 0; j < N; ++j)
                matriz[i][j] = -1;

    uint8_t c1 = 0;
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        if (graph_set->labels[i] == curr_etiqueta) {
            // Store the nodes connected to cell(i) in matriz[c1]
            uint8_t c2 = 0;
            for (uint8_t j = 0; j < GRAPH_ORDER; ++j) {
                if (a1[i][j]) {
                    matriz[c1][c2++] = graph_set->labels[j];
                    //printf("c2 = %d, matriz[c1][c2++] = graph_set->labels[j] = %d\n", c2-1, graph_set->labels[j]);
                }
                if (c2 == curr_etiqueta)
                    break;
            }
            bubble_sort(matriz[c1], N, NULL);
            ++c1;
        }
    }
}

bool areEqualEdges(uint8_t m1[N][N], uint8_t m2[N][N]) {
    
    bool found;
    for (uint8_t i = 0; i < N; ++i) {
        found = false;
        for (uint8_t j = 0; j < N; ++j) {
            bool equal = true;
            for (uint8_t k = 0; k < N; ++k) {
                if (m1[i][k] != m2[j][k]) {
                    equal = false;
                    break;
                }

                if (m2[i][k] != m1[j][k]) {
                    equal = false;
                    break;
                }
            }

            if (equal) {
                found = true;
                break;
            }
        }

        if (!found)
            return false;
    }

    return true;
}

bool areEqualGraph(GraphSet* graph_set, int_set_t idx1, int_set_t idx2) {

    uint8_t matriz1[N][N], matriz2[N][N];

    bool equal;

    for (uint8_t curr_etiqueta = 1; curr_etiqueta <= N; ++curr_etiqueta) {

        take_mat_at(curr_etiqueta, graph_set, matriz1, graph_set->solutions[idx1]);
        take_mat_at(curr_etiqueta, graph_set, matriz2, graph_set->solutions[idx2]);

        equal = areEqualEdges(matriz1, matriz2);
        
        /*
        if (equal)
        printf("Equal mats:\n");
        else 
        printf("NOT Equal mats:\n");
        printf("Matriz1 = \n");
        for (uint8_t i = 0; i < N; ++i) {
            for (uint8_t j = 0; j < N; ++j)
                printf("%d, ", matriz1[i][j]);
            printf("\n");
        }
        printf("Matriz2 = \n");
        for (uint8_t i = 0; i < N; ++i) {
            for (uint8_t j = 0; j < N; ++j)
                printf("%d, ", matriz2[i][j]);
            printf("\n");
        }
        */

        if (!equal)
            return false;
    }

    return true;
}
//////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////

void freeGraph(graph_t* graph) {
    if (graph == NULL)
        return;

    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        if (graph->nodes[i] != NULL) {
            free(graph->nodes[i]->adjacent_list);
            free(graph->nodes[i]);
        }
    }
    free(graph->nodes);
    free(graph->root_nodes);
    free(graph);
}






uint8_t nodeIndex(const graph_t* graph, const graph_node_t* node) {
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i)
        if (graph->nodes[i] == node)
            return i;
    return GRAPH_ORDER;
}

void printNode(const graph_t* graph, uint8_t idx) {
    const graph_node_t* node = graph->nodes[idx];
    if (node == NULL)
        return;

    printf("  #%-3u (label %3u) -> ", (unsigned)idx, (unsigned)node->label);

    if (node->adjacent_list == NULL) {
        printf("(no list)\n");
        return;
    }

    bool any = false;
    for (uint8_t j = 0; j < node->label; ++j) {
        const graph_node_t* adj = node->adjacent_list[j];
        if (adj == NULL)
            break;               // hueco (p. ej. el padre, que no se guarda)

        if (any)
            printf(", ");

        uint8_t k = nodeIndex(graph, adj);
        if (k == GRAPH_ORDER)
            printf("*");
        else
            printf("#%u", (unsigned)k);
        any = true;
    }

    if (!any)
        printf("(no neighbours)");
    putchar('\n');
}

void printGraphTest(const graph_t* graph) {
    if (graph == NULL || graph->nodes == NULL) {
        printf("(null graph)\n");
        return;
    }

    printf("Graph with %u roots:", (unsigned)graph->n_roots);
    for (uint8_t i = 0; i < graph->n_roots; ++i) {
        uint8_t k = nodeIndex(graph, graph->root_nodes[i]);
        if (k == GRAPH_ORDER)
            printf(" INVALID(%p)", (const void*)graph->root_nodes[i]);
        else
            printf(" #%u", (unsigned)k);
    }

    printf("\n\nAdjacency list:\n");
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i)
        printNode(graph, i);
}








graph_t* buildGraph(adjm_t adjacency_matrix, uint8_t labels[GRAPH_ORDER]) {
    printf("Building graph...\n");
    graph_t* graph = malloc(sizeof(graph_t));
    if (!graph) 
        return NULL;
    graph->nodes = NULL;
    graph->root_nodes = malloc(N * sizeof(graph_node_t*)); // como mucho habra N nodos raiz
    if (!graph->root_nodes)
        return NULL;
    graph->n_roots = 0;

    // Lista de visitados para saber que nodos ya hemos visto
    bool *visited = malloc(GRAPH_ORDER * sizeof(bool)); // GRAPH_ORDER = N*N
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i)
        visited[i] = false;
    // Nodos que va a tener el grafo 
    graph_node_t** nodes = malloc(GRAPH_ORDER * sizeof(graph_node_t*));
    if (!nodes)
        return NULL;
    uint8_t nodes_length = 0;
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        nodes[i] = malloc(sizeof(graph_node_t));
        if (nodes[i] == NULL)
            return NULL;
        nodes[i]->label = labels[i];
        nodes[i]->adjacent_list = NULL;
    }
    // Lista de longitudes de listas de adyacencia para cada nodo
    uint8_t* adjacent_list_lengths = malloc(GRAPH_ORDER * sizeof(uint8_t));
    if (adjacent_list_lengths == NULL)
        return NULL;
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i)
        adjacent_list_lengths[i] = 0;

    uint8_t* oneNodePositions = getLabelNodePositions(1, labels);
    for (uint8_t i = 0; i < N; ++i) {
        uint8_t one_pos = oneNodePositions[i];
        
        if (visited[one_pos])
            continue;
        
        graph_node_t* one = nodes[nodes_length++];
        one->label = 1;
        visitNode(one, one_pos, nodes, visited, adjacent_list_lengths, adjacency_matrix, labels);

        graph->root_nodes[graph->n_roots++] = one;
    }

    free(visited);
    graph->nodes = nodes;
    free(adjacent_list_lengths);
    free(oneNodePositions);
    
    return graph;
}

uint8_t* getLabelNodePositions(uint8_t label, uint8_t labels[GRAPH_ORDER]) {
    // TODO: Implement this function to return the positions of nodes with the given label in the sudoku grid.
    /*
     * You need to fill in the logic to find the positions of nodes with the specified label in the
     * sudoku grid and return them as an array of uint8_t
     */

    uint8_t* positions = malloc(N * sizeof(uint8_t));
    uint8_t length = 0;

    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        if (labels[i] == label) {
            if (length > N)
                printf("ERROR: More positions found than expected for label %d\n", label);
            positions[length++] = i;
        }
    }

    // por logica el resultado siempre es sorted (i is in ascending order)

    /* esto se puede hacer mas eficiente creando un array NxN 
    * y guardando las posiciones de cada etiqueta
    */

    return positions;
}

void visitNode(graph_node_t* current_node,
    uint8_t pos,
    graph_node_t** nodes,
    bool* visited,
    uint8_t* adjacent_list_lengths,
    adjm_t adjacency_matrix,
    uint8_t labels[GRAPH_ORDER]) {

        printf("visited pos,label = %d, %d\n", pos, labels[pos]);

        if (visited[pos])
            return;

        visited[pos] = true;
        if (current_node->adjacent_list == NULL) {
            current_node->adjacent_list = malloc(current_node->label * sizeof(graph_node_t*));
            if (current_node->adjacent_list == NULL)
                return;
        }
        uint8_t length = current_node->label;
        uint8_t* adjacent_positions = malloc(length * sizeof(uint8_t));
        if (adjacent_positions == NULL)
            return;
        uint8_t* adjacent_labels = getAdjacentNodes(current_node, pos, adjacency_matrix, adjacent_positions, labels);

        for (uint8_t i = 0; i < length; ++i) {
            uint8_t adj_pos = adjacent_positions[i];
            if (visited[adj_pos]) {
                // if not current_node in nodes[adj_pos]->adjacent_list, add it
                graph_node_t* adj_node = nodes[adj_pos];
                bool found = false;
                for (uint8_t j = 0; j < adj_node->label; ++j) {
                    if (adj_node->adjacent_list[j] == current_node) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    current_node->adjacent_list[adjacent_list_lengths[pos]++] = adj_node;
                }
            } else {
                graph_node_t* adj_node = nodes[adj_pos];
                adj_node->label = adjacent_labels[i];
                
                current_node->adjacent_list[adjacent_list_lengths[pos]++] = adj_node;
                visitNode(adj_node, adj_pos, nodes, visited, 
                    adjacent_list_lengths, adjacency_matrix, labels);
            }
        }

        free(adjacent_positions);
        free(adjacent_labels);
    }

uint8_t* getAdjacentNodes(graph_node_t* current_node,
    uint8_t pos,
    adjm_t adjacency_matrix,
    uint8_t* adjacent_positions,
    uint8_t labels[GRAPH_ORDER]) {

    uint8_t* adjacent_labels = malloc(current_node->label * sizeof(uint8_t));
    uint8_t length = 0;

    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        if (adjacency_matrix[pos][i]) {
            if (length >= current_node->label) {
                printf("ERROR: More adjacent nodes found than expected for node with label %d\n", current_node->label);
            }
            adjacent_positions[length] = i;
            adjacent_labels[length] = labels[i];
            length++;
        }
    }

    uint8_t* sorted_idx = malloc(length * sizeof(uint8_t));
    if (sorted_idx == NULL) {
        free(adjacent_labels);
        return NULL;
    }
    bubble_sort(adjacent_labels, length, sorted_idx); // Sort the adjacent labels for consistency
    for (uint8_t i = 0; i < length; ++i) {
        adjacent_positions[i] = adjacent_positions[sorted_idx[i]];
    }
    return adjacent_labels;
}