#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SOLUTIONS_BUFFER 1000
#define DEBUG 0

typedef uint8_t** graph_t;

/********************* FUNCIONES PARA GENERAR COMBINACIONES *******************/
// Copia y ordena un array de enteros
void ordenar(uint8_t *v, uint8_t N) {
    for (uint8_t i = 0; i < N-1; ++i)
        for (uint8_t j = i+1; j < N; ++j)
            if (v[i] > v[j]) {
                uint8_t tmp = v[i];
                v[i] = v[j];
                v[j] = tmp;
            }
}

// Compara dos combinaciones lexicográficamente
uint8_t iguales(uint8_t *a, uint8_t *b, uint8_t N) {
    for (uint8_t i = 0; i < N; ++i)
        if (a[i] != b[i]) return 0;
    return 1;
}

// Genera todas las combinaciones únicas de tamaño N sin superar repeticiones
uint8_t** gen_combinaciones(
        uint8_t N, 
        uint8_t tamano_combinacion,
        uint8_t* availables, 
        uint8_t *n_combinaciones, 
        uint8_t node) {
        
    uint8_t** combinaciones = malloc(sizeof(int*) * SOLUTIONS_BUFFER);
    uint8_t cont_combinaciones = 0;

    uint8_t combinacion[N];
    uint8_t usados[SOLUTIONS_BUFFER] = {0};

    void backtrack(uint8_t pos) {
        if (pos == tamano_combinacion) {
            uint8_t *comb_tmp = malloc(sizeof(uint8_t) * tamano_combinacion);
            memcpy(comb_tmp, combinacion, sizeof(uint8_t) * tamano_combinacion);
            ordenar(comb_tmp, tamano_combinacion);

            // comprobar si ya existe
            uint8_t duplicado = 0;
            for (uint8_t i = 0; i < cont_combinaciones; ++i) {
                if (iguales(combinaciones[i], comb_tmp, N)) {
                    duplicado = 1;
                    free(comb_tmp);
                    break;
                }
            }

            if (!duplicado && cont_combinaciones < SOLUTIONS_BUFFER)
                combinaciones[cont_combinaciones++] = comb_tmp;

            return;
        }

        uint8_t v, max_repeticiones;
        for (uint8_t i = 0; i < N; ++i) {
            v = i + 1;
            // Para cumplir con la restriccion de que no pueden haber elementos con la misma etiqueta del grupo:
            // x -> {x,x,x} MAL
            if (v == node) continue;
            max_repeticiones = availables[i];

            if (usados[v] < max_repeticiones) {
                combinacion[pos] = v;
                usados[v]++;
                backtrack(pos + 1);
                usados[v]--;
            }
        }
    }

    backtrack(0);
    *n_combinaciones = cont_combinaciones;

    return combinaciones;
}
/**************************************************************************/

graph_t initGraph(uint8_t N) {
    graph_t graph = malloc(sizeof(uint8_t*) * N);

    for (uint8_t i = 0; i < N; ++i) {
        graph[i] = malloc(sizeof(uint8_t) * (i+1) * N + sizeof(uint8_t));
        for (uint8_t j = 0; j < (i+1)*N + 1; ++j)
            graph[i][j] = 0;
        graph[i][0] = 1;
    }

    return graph;
}

void print_graph(uint8_t N, graph_t graph) {
    uint8_t node_size;
    for (uint8_t i = 1; i <= N; ++i) {
        printf("%d -> %d {", i, graph[i-1][0]);
        node_size = N*i;
        for (uint8_t j = 1; j <= node_size; ++j) {
            printf("%d", graph[i-1][j]);
            if (j != node_size)
                printf(", ");
        }
        printf("}\n");
    }
}

void freeGraph(graph_t graph, uint8_t N) {
    for (uint8_t i = 0; i < N; ++i) {
        free(graph[i]);
    }

    free(graph);
}
/*
Case N=3

1 -> { {3, 3, 3} }
2 -> { {3, 3, 3}, {3, 3, 3} }
3 -> { {1, 1, 1}, {2, 2, 2}, {2, 2, 2} }
*/

void print_combinacion(uint8_t* combinacion, uint8_t N) {
    printf("{");
    for (int i = 0; i < N; ++i) {
        printf("%d", combinacion[i]);
        if (i != N-1) printf(", ");
    }
    printf("}");
}

uint8_t add_edgeset_to_graph(uint8_t N, graph_t graph, uint8_t curr_node, uint8_t* combination, uint8_t combination_length, uint8_t* available_connections) {
    // We assume the size of the combination array is curr_node*N
    uint8_t idx_node = curr_node - 1;
    uint8_t nodeB, idx_nodeB;
    uint8_t set_length = curr_node * N;
    uint8_t next_idx = graph[idx_node][0];

    // Check if combination fits in current node's superset
    if ((next_idx-1) + combination_length > set_length)
        return 0;

    for (uint8_t i = 0; i < combination_length; ++i) {
        graph[idx_node][next_idx] = combination[i];
        next_idx++;
        // update available connections of node from combination
        if (available_connections[combination[i] - 1] == 0)
            return 0;
        available_connections[combination[i] - 1] -= 1;
        // update available connections from current node
        if (available_connections[idx_node] == 0)
            return 0;
        available_connections[idx_node] -= 1;

        // check if there is available space in node B        
        nodeB = combination[i];
        idx_nodeB = nodeB - 1;
        // if next_idx of B is greater than its set length then it's full
        if (graph[nodeB - 1][0] > nodeB * N)
            return 0;
        graph[idx_nodeB][graph[idx_nodeB][0]] = curr_node;
        graph[idx_nodeB][0] += 1;
    }
    graph[idx_node][0] = next_idx;
    
    return 1;
}

void copyGraph(uint8_t N, graph_t a, graph_t b) {
    for (uint8_t i = 0; i < N; ++i) {
        memcpy(a[i], b[i], sizeof(uint8_t) * (i+1) * N + sizeof(uint8_t));
    }
}

void search_combinations(
        uint8_t N, 
        uint8_t* available_conns, 
        uint8_t curr_node, 
        graph_t curr_graph,
        graph_t* solutions, 
        uint8_t* n_sols) {

    uint8_t n_combinaciones;
    uint8_t comb_tam = N*curr_node - (curr_graph[curr_node-1][0] - 1);

    uint8_t** combinaciones = 
        gen_combinaciones(N, comb_tam, available_conns, &n_combinaciones, curr_node);

    if (DEBUG) {
        printf("search_combinations call with curr_node=%d, n_combinaciones=%d, comb_tam=%d\n", curr_node, n_combinaciones, comb_tam);
        printf("Combinations:\n");
        for (uint8_t i = 0; i < n_combinaciones; ++i) {
            print_combinacion(combinaciones[i], comb_tam);
            printf("\n");
        }
    }

    graph_t graph_copy;
    uint8_t success;
    uint8_t* available_conns_copy;
    for (uint8_t i = 0; i < n_combinaciones; ++i) {
        // Copias para ramificar el arbol de busqueda
        graph_copy = initGraph(N);
        copyGraph(N, graph_copy, curr_graph);

        available_conns_copy = malloc(sizeof(uint8_t) * N);
        memcpy(available_conns_copy, available_conns, sizeof(uint8_t) * N);

        success = add_edgeset_to_graph(N, graph_copy, curr_node, combinaciones[i], comb_tam, available_conns_copy);
        if (success == 0) {
            freeGraph(graph_copy, N);
            free(available_conns_copy);
            continue;
        }

        if (DEBUG) {
            printf("ADDING %d -> ", curr_node);
            print_combinacion(combinaciones[i], comb_tam);
            printf("\n");
            print_graph(N, graph_copy);

            for (uint8_t j = 0; j < N; ++j) {
                for (uint8_t k = 1; k < curr_node; ++k) printf("\t");
                printf("Updated available connections for %d: %d\n", 
                    j+1, available_conns_copy[j]);
            }
        }
        
        // Check if graph is complete
        // already success = 1;
        for (uint8_t j = 0; j < N; ++j) {
            if (graph_copy[j][0] != (j+1) * N + 1) {
                success = 0;
                break;
            }
        }
        if (success == 1) {
            if (DEBUG) printf("FOUND GRAPH!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
            solutions[*n_sols] = initGraph(N);
            copyGraph(N, solutions[*n_sols], graph_copy);
            (*n_sols)++;
        } else {
            search_combinations(N, available_conns_copy, curr_node + 1, graph_copy, solutions, n_sols);
        }
        freeGraph(graph_copy, N);
        free(available_conns_copy);
    }

}

graph_t* search_graphs(uint8_t N, uint8_t* n_sols) {
    uint8_t* available_conns = malloc(sizeof(uint8_t) * N);
    graph_t* solutions = malloc(SOLUTIONS_BUFFER * sizeof(graph_t));
    *n_sols = 0;

    printf("For N=%d\n", N);
    for (uint8_t i = 0; i < N; ++i) {
        available_conns[i] = N * (i + 1);
        printf("Available connections for %d: %d\n", i+1, available_conns[i]);
    }
    printf("\n\n");

    graph_t curr_graph = initGraph(N);
    search_combinations(N, available_conns, 1, curr_graph, solutions, n_sols);
    freeGraph(curr_graph, N);
    free(available_conns);

    return solutions;
}

int main() {
    
    uint8_t n_sols, N = 4;
    graph_t* solutions = search_graphs(N, &n_sols);

    for (uint8_t i = 0; i < n_sols; ++i) {
        printf("SOLUTION %d\n", i);
        print_graph(N, solutions[i]);
        printf("\n");
        freeGraph(solutions[i], N);
    }
    
    free(solutions);

    printf("n_sols = %d\n", n_sols);

    return 0;
}