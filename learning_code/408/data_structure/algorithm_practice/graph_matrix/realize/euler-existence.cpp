#include <iostream>
#include <vector>

struct MGraph{
    std::vector<std::vector<int>> Nmatrix;
    int vertexNum;
};

bool hasEulerTrailConnected(const MGraph &G){
    for (int i = 0; i < G.vertexNum; i++){
        int outdeg = 0;
        int indeg = 0;
        for (int j = 0; j < G.vertexNum; j++){
            outdeg += G.Nmatrix[i][j];
            indeg += G.Nmatrix[j][i];
        }
        int deg = outdeg >= indeg ? outdeg-indeg : indeg - outdeg;
        if (deg == 0 || deg == 2){
            return true;
        }
    }
    return false;
}


int main(){
    std::vector<std::vector<int>> a = {{0,1,1},{1,0,1},{1,1,0}};
    MGraph G = MGraph{a,3};

    bool res = hasEulerTrailConnected(G);
    std::cout << res << '\n';
}




