#include <graph_t.h>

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

    free(sorted_idx);

    return adjacent_labels;
}