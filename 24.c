#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 8
#define POP_SIZE 100
#define GENERATIONS 200
#define MUTATION_RATE 10

int productivity[N][N] = {
    {90,80,70,60,85,75,65,50},
    {75,95,80,70,60,85,75,65},
    {65,70,95,85,75,60,80,70},
    {80,75,65,95,85,70,60,75},
    {70,85,75,80,95,65,70,85},
    {85,65,80,75,70,95,85,60},
    {60,75,85,70,80,65,95,90},
    {75,60,70,85,65,80,90,95}
};

typedef struct {
    int gene[N], fitness;
} Chromosome;

int calculateFitness(Chromosome *c) {
    int total = 0;
    for (int i = 0; i < N; i++)
        total += productivity[i][c->gene[i]];
    return total;
}

// Create random valid chromosome
void createChromosome(Chromosome *c) {
    for (int i = 0; i < N; i++) c->gene[i] = i;

    for (int i = N-1; i > 0; i--) {
        int j = rand() % (i+1);
        int t = c->gene[i];
        c->gene[i] = c->gene[j];
        c->gene[j] = t;
    }
    c->fitness = calculateFitness(c);
}

// Tournament selection
Chromosome selection(Chromosome p[]) {
    int best = rand() % POP_SIZE;
    for (int i = 0; i < 2; i++) {
        int j = rand() % POP_SIZE;
        if (p[j].fitness > p[best].fitness) best = j;
    }
    return p[best];
}

// Order crossover
void crossover(Chromosome p1, Chromosome p2, Chromosome *c) {
    int start = rand()%N, end = rand()%N;
    if (start > end) {
        int t = start; start = end; end = t;
    }

    int used[N] = {0};
    for (int i = 0; i < N; i++) c->gene[i] = -1;

    for (int i = start; i <= end; i++) {
        c->gene[i] = p1.gene[i];
        used[p1.gene[i]] = 1;
    }

    int pos = (end+1)%N;
    for (int i = 0; i < N; i++) {
        int task = p2.gene[(end+1+i)%N];
        if (!used[task]) {
            c->gene[pos] = task;
            used[task] = 1;
            pos = (pos+1)%N;
        }
    }
    c->fitness = calculateFitness(c);
}

// Swap mutation
void mutation(Chromosome *c) {
    if (rand()%100 < MUTATION_RATE) {
        int i = rand()%N, j = rand()%N;
        int t = c->gene[i];
        c->gene[i] = c->gene[j];
        c->gene[j] = t;
    }
    c->fitness = calculateFitness(c);
}

// Find best chromosome
int findBest(Chromosome p[]) {
    int best = 0;
    for (int i = 1; i < POP_SIZE; i++)
        if (p[i].fitness > p[best].fitness) best = i;
    return best;
}

int main() {
    srand(time(NULL));

    Chromosome population[POP_SIZE], newPopulation[POP_SIZE];

    for (int i = 0; i < POP_SIZE; i++)
        createChromosome(&population[i]);

    for (int gen = 0; gen < GENERATIONS; gen++) {
        int best = findBest(population);
        newPopulation[0] = population[best]; 
 // Elitism

        for (int i = 1; i < POP_SIZE; i++) {
            Chromosome p1 = selection(population);
            Chromosome p2 = selection(population);
            Chromosome child;

            crossover(p1, p2, &child);
            mutation(&child);
            newPopulation[i] = child;
        }

        for (int i = 0; i < POP_SIZE; i++)
            population[i] = newPopulation[i];
    }

    Chromosome result = population[findBest(population)];

    printf("\nOptimal Employee-Task Assignment\n");
    printf("-\n");

    for (int i = 0; i < N; i++)
        printf("Employee %d -> Task %d | Productivity: %d\n",
               i+1, result.gene[i]+1,
               productivity[i][result.gene[i]]);

    printf("-\n");
    printf("Maximum Total Productivity: %d\n", result.fitness);

    return 0;
}
