#include <bits/stdc++.h>
using namespace std;

const int N = 8;
const int POP_SIZE = 100;
const int MAX_GEN = 1000;
const double MUTATION_RATE = 0.1;

struct Individual {
    vector<int> genes; // queens positions: index = column, value = row
    int fitness;
};

// Generate random individual
Individual randomIndividual() {
    Individual ind;
    ind.genes.resize(N);
    for(int i = 0; i < N; i++)
        ind.genes[i] = rand() % N;
    ind.fitness = 0;
    return ind;
}

// Calculate fitness: max conflicts = 0
int calculateFitness(const vector<int>& genes) {
    int conflicts = 0;
    for(int i = 0; i < N; i++)
        for(int j = i+1; j < N; j++) {
            if(genes[i] == genes[j] || abs(genes[i]-genes[j]) == j-i)
                conflicts++;
        }
    return conflicts;
}

// Selection: tournament
Individual tournamentSelect(vector<Individual>& population) {
    Individual best = population[rand() % POP_SIZE];
    Individual challenger = population[rand() % POP_SIZE];
    if(challenger.fitness < best.fitness) best = challenger;
    return best;
}

// Crossover: single point
Individual crossover(const Individual& p1, const Individual& p2) {
    Individual child;
    int point = rand() % N;
    for(int i = 0; i < N; i++)
        child.genes.push_back(i < point ? p1.genes[i] : p2.genes[i]);
    return child;
}

// Mutation: random change
void mutate(Individual& ind) {
    if((double)rand()/RAND_MAX < MUTATION_RATE) {
        int col = rand() % N;
        ind.genes[col] = rand() % N;
    }
}

// Genetic Algorithm
Individual geneticAlgorithm() {
    vector<Individual> population;
    for(int i=0; i<POP_SIZE; i++) {
        Individual ind = randomIndividual();
        ind.fitness = calculateFitness(ind.genes);
        population.push_back(ind);
    }

    for(int gen=0; gen<MAX_GEN; gen++) {
        vector<Individual> newPop;

        for(int i=0; i<POP_SIZE; i++) {
            Individual parent1 = tournamentSelect(population);
            Individual parent2 = tournamentSelect(population);
            Individual child = crossover(parent1, parent2);
            mutate(child);
            child.fitness = calculateFitness(child.genes);
            newPop.push_back(child);
        }

        population = newPop;

        for(auto& ind : population)
            if(ind.fitness == 0) return ind; // solution found
    }

    return population[0]; // best found if no perfect solution
}

int main() {
    srand(time(0));
    Individual solution = geneticAlgorithm();
    cout << "One solution to " << N << "-Queens:" << endl;
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) cout << (solution.genes[j]==i ? "Q " : ". ");
        cout << endl;
    }
    return 0;
}

