#include <iostream>
#include <vector>


int lomutoPartition(
    std::vector<int> &a,
    int left,
    int right
){
    int pivot = a[right];
    int bound = left;
    for (int i = left; i < right; i ++){
        if (a[i] < pivot){
            int tmp = a[i];
            a[bound] = a[i];
            a[i] = tmp;
            ++bound;
        }
    }
    int tmp = a[right];
    a[right] = a[bound];
    a[bound] = a[right];
    return bound;
}

void quickSort(
    std::vector<int> &a,
    int left,
    int right
){
    int pivot = lomutoPartition(a,left,right);
    lomutoPartition(a,left,pivot-1);
    lomutoPartition(a,pivot+1,right);
}

int solve(
    std::vector<int> &a
){
    int n = a.size();
    quickSort(a,0,n);
    int minsum = 0;
    int maxsum = 0;
    for (int i = 0; i < n; i++){
        if (i < n/2){
            minsum += a[i];
            std::cout << "minsum + " << a[i] << '\n';
        }
        if (i >= n/2){
            maxsum += a[i];
            std::cout << "maxsum + " << a[i] << "\n";
        }
    }
    return maxsum - minsum;
}

int main(){
    std::vector<int> a = {1,2,3,4,5};
    int res = solve(a);
    std::cout << res << '\n';
}







