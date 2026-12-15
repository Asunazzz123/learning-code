#include <iostream>
#include <vector>


const int MAXV = 100;

struct MGraph
{
    int n;
    int Edge[MAXV][MAXV];
};



int schedule(const MGraph &A, std::vector<int> &batch){
    std::vector<int> indeg(A.n,0);
    std::vector<int> sameindeg;
    for(int i = 0; i < A.n; i++){
        for (int j = 0; j < A.n; j++){
            indeg[i] += A.Edge[j][i];
        }
    }

    for(int i = 0; i < A.n; i++){
        if (indeg[i] == 0){
            sameindeg.push_back(i);
            indeg[i] = -1;
        }
    }

    batch.assign(A.n,0);
    int round = 0;
    int count = 0;

    while(!sameindeg.empty()){
        round++;
        std::vector<int> next;

        for(int u: sameindeg){
            batch[u] = round;
            count ++;

            for (int v = 0; v < A.n; v++){
                if (A.Edge[u][v] == 1){
                    indeg[v] -- ;

                    if (indeg[v] == 0){
                        next.push_back(v);
                    }
                }

            }
        }
        sameindeg.swap(next);
    }
    return count == A.n ? round : -1;
}