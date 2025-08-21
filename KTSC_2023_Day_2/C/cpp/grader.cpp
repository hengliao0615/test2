#include <cstdio>
#include <cassert>
#include <vector>
#include <algorithm>

using namespace std;

extern pair< int, vector<int> > complaint(int n, vector<int> L, vector<int> R);

int main() {
    int n, m;
    assert(2 == scanf("%d %d", &n, &m));
    vector<int> L(m), R(m);
    for(int i = 0; i < m; i++) {
        assert(2 == scanf("%d %d", &L[i], &R[i]));
    }
    pair< int, vector<int> > ret = complaint(n, L, R);
    
    printf("%d\n", ret.first);
    for(int i = 0; i < int(ret.second.size()); i++) printf("%d ", ret.second[i]);
    printf("\n");
}