#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_ITERACOES_SEM_MELHORA 1000

typedef struct {
    int id;
    int tempo;
} Tarefa;

// Calcula o Makespan: o tempo da máquina com maior carga
int calcular_makespan(int n, int m, int *alocacao, Tarefa *tarefas) {
    int *cargas = (int *)calloc(m, sizeof(int));
    for (int i = 0; i < n; i++) {
        cargas[alocacao[i]] += tarefas[i].tempo;
    }
    int max_carga = 0;
    for (int i = 0; i < m; i++) {
        if (cargas[i] > max_carga) max_carga = cargas[i];
    }
    free(cargas);
    return max_carga;
}

// --- BUSCA HILL CLIMBING ---
void busca_hill_climbing(int n, int m, Tarefa *tarefas, int rep, FILE *arq) {
    int *solucao = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) solucao[i] = rand() % m;

    clock_t inicio = clock();
    int melhor_valor = calcular_makespan(n, m, solucao, tarefas);
    int sem_melhora = 0;
    int total_iteracoes = 0;

    while (sem_melhora < MAX_ITERACOES_SEM_MELHORA) {
        total_iteracoes++;
        int melhorou = 0;

        int tarefa = rand() % n;
        int maquina_antiga = solucao[tarefa];

        for (int nova_maquina = 0; nova_maquina < m; nova_maquina++) {
            if (nova_maquina == maquina_antiga) continue;

            solucao[tarefa] = nova_maquina;
            int novo_valor = calcular_makespan(n, m, solucao, tarefas);

            if (novo_valor < melhor_valor) {
                melhor_valor = novo_valor;
                melhorou = 1;
                break;
            }
        }

        if (melhorou) {
            sem_melhora = 0;
        } else {
            solucao[tarefa] = maquina_antiga;
            sem_melhora++;
        }
    }

    double tempo_total = (double)(clock() - inicio) / CLOCKS_PER_SEC;
    printf("hillclimbing,%d,%d,%d,%.4f,%d,%d,0\n", n, m, rep, tempo_total, total_iteracoes, melhor_valor);
    fprintf(arq, "hillclimbing,%d,%d,%d,%.4f,%d,%d,0\n",
            n, m, rep, tempo_total, total_iteracoes, melhor_valor);

    free(solucao);
}

// --- BUSCA TABU ---
void busca_tabu(int n, int m, Tarefa *tarefas, double alfa, int rep, FILE *arq) {
    int *solucao = malloc(n * sizeof(int));
    int *lista_tabu = calloc(n, sizeof(int));
    for (int i = 0; i < n; i++) solucao[i] = rand() % m;

    clock_t inicio = clock();
    int atual_valor = calcular_makespan(n, m, solucao, tarefas);
    int melhor_global = atual_valor;
    int sem_melhora = 0;
    int total_iteracoes = 0;
    
    // Define a duração do tabu: d = alfa * n 
    int duracao_tabu = (int)(alfa * n);

    while (sem_melhora < MAX_ITERACOES_SEM_MELHORA) {
        total_iteracoes++;
        int melhor_tarefa = -1, melhor_maquina = -1;
        int melhor_vizinho = 2147483647;

        // Busca o melhor vizinho (movendo uma tarefa de máquina)
        for (int i = 0; i < 50; i++) {
            int t = rand() % n;
            int m_antiga = solucao[t];
            int m_nova = rand() % m;
            
            if (m_nova == m_antiga) continue;

            solucao[t] = m_nova;
            int v_vizinho = calcular_makespan(n, m, solucao, tarefas);

            // Critério de Aspiração: aceita se for melhor que o melhor global, mesmo se for tabu
            if (v_vizinho < melhor_vizinho && (total_iteracoes > lista_tabu[t] || v_vizinho < melhor_global)) {
                melhor_vizinho = v_vizinho;
                melhor_tarefa = t;
                melhor_maquina = m_nova;
            }
            solucao[t] = m_antiga;
        }

        if (melhor_tarefa != -1) {
            solucao[melhor_tarefa] = melhor_maquina;
            atual_valor = melhor_vizinho;
            lista_tabu[melhor_tarefa] = total_iteracoes + duracao_tabu;

            if (atual_valor < melhor_global) {
                melhor_global = atual_valor;
                sem_melhora = 0;
            } else {
                sem_melhora++;
            }
        } else {
            sem_melhora++;
        }
    }

    double tempo_total = (double)(clock() - inicio) / CLOCKS_PER_SEC;
    printf("buscatabu,%d,%d,%d,%.4f,%d,%d,%.2f\n", n, m, rep, tempo_total, total_iteracoes, melhor_global, alfa);
    fprintf(arq, "buscatabu,%d,%d,%d,%.4f,%d,%d,%.2f\n", n, m, rep, tempo_total, total_iteracoes, melhor_global, alfa);
    free(solucao); free(lista_tabu);
}

int main() {
    srand(time(NULL));
    FILE *arq = fopen("resultados.csv", "w");
    fprintf(arq, "heuristica,n,m,replicacao,tempo,iteracoes,valor,parametro\n");

    int maquinas[] = {10, 20, 50};
    double r_val[] = {1.5, 2.0};
    double alfas[] = {0.1, 0.5, 0.9};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 2; j++) {

            int m = maquinas[i];
            int n = pow(m, r_val[j]); // n = m^r

            Tarefa *tarefas = malloc(n * sizeof(Tarefa));
            for (int t = 0; t < n; t++) {
                tarefas[t].tempo = (rand() % 100) + 1;
            }

            /* ===============================
               EXPERIMENTO 1: HILL CLIMBING
               =============================== */
            for (int rep = 1; rep <= 10; rep++) {
                busca_hill_climbing(n, m, tarefas, rep, arq);
            }
            free(tarefas);
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 2; j++) {
            int m = maquinas[i];
            int n = pow(m, r_val[j]); // n = m^r

            Tarefa *tarefas = malloc(n * sizeof(Tarefa));
            for (int t = 0; t < n; t++) {
                tarefas[t].tempo = (rand() % 100) + 1;
            }

            /* ===============================
               EXPERIMENTO 2: BUSCA TABU
               =============================== */
            for (int k = 0; k < 3; k++) {
                double alfa = alfas[k];
                for (int rep = 1; rep <= 10; rep++) {
                    busca_tabu(n, m, tarefas, alfa, rep, arq);
                }
            }
            free(tarefas);
        }
    }

    fclose(arq);
    return 0;
}