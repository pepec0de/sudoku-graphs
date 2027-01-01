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
    graph->nodes = malloc(GRAPH_ORDER * sizeof(graph_node_t*));
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        graph->nodes[i] = malloc(sizeof(graph_node_t));
        graph->nodes[i]->label = labels[i];
        graph->nodes[i]->adjacent_list = NULL;
    }
    // Lista de longitudes de listas de adyacencia para cada nodo
    uint8_t* adjacent_list_lengths = malloc(GRAPH_ORDER * sizeof(uint8_t));
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i)
        adjacent_list_lengths[i] = 0;

    for (uint8_t node_pos = 0; node_pos < GRAPH_ORDER; ++node_pos) {
        
        if (visited[node_pos])
            continue;
        
        graph_node_t* root_node = graph->nodes[node_pos];
        visitNode(root_node, node_pos, graph->nodes, visited, adjacent_list_lengths, adjacency_matrix, labels);

        graph->root_nodes[graph->n_roots++] = root_node;
    }

    free(visited);
    free(adjacent_list_lengths);
    
    return graph;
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
        //printf("Visiting node at position %d with label %d\n", pos, current_node->label);
        if (current_node->adjacent_list == NULL) {
            current_node->adjacent_list = malloc(current_node->label * sizeof(graph_node_t*));
            for (uint8_t i = 0; i < current_node->label; ++i)
                current_node->adjacent_list[i] = NULL;
        }
        uint8_t* adjacent_positions = getAdjacentNodes(current_node, pos, adjacency_matrix);

        for (uint8_t i = 0; i < current_node->label; ++i) {
            uint8_t adj_pos = adjacent_positions[i];
            graph_node_t* adj_node = nodes[adj_pos];
            if (visited[adj_pos]) {
                bool found = false;
                // Check if current node is already in the adjacent list of the adjacent node
                for (uint8_t j = 0; j < adjacent_list_lengths[adj_pos]; ++j) {
                    if (adj_node->adjacent_list[j] != NULL && adj_node->adjacent_list[j] == current_node) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    /*
                    if current adjacent node is visited and current node 
                    is not in its adjacent list, then add it
                    */
                    current_node->adjacent_list[adjacent_list_lengths[pos]++] = adj_node;
                }
            } else {                
                current_node->adjacent_list[adjacent_list_lengths[pos]++] = adj_node;
                visitNode(adj_node, adj_pos, nodes, visited, 
                    adjacent_list_lengths, adjacency_matrix, labels);
            }
        }

        free(adjacent_positions);
    }

uint8_t* getAdjacentNodes(graph_node_t* current_node, uint8_t pos, adjm_t adjacency_matrix) {

    uint8_t* adjacent_positions = malloc(current_node->label * sizeof(uint8_t));
    uint8_t length = 0;

    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        if (adjacency_matrix[pos][i]) {
            adjacent_positions[length] = i;
            length++;
        }
    }

    return adjacent_positions;
}