#include <cstdio>
#include <cstdlib>
#include <vector>

extern int count_removals(std::vector<int> S, std::vector<int> E);

void my_assert(bool x){
	if(!x){
		puts("Wrong input");
		exit(0);
	}
}

int main(){
	int N;
	my_assert(scanf("%d", &N) == 1);
	std::vector<int> S(N), E(N);
	for(int i = 0; i < N; i++){
		my_assert(scanf("%d %d", &S[i], &E[i]) == 2);
	}
	int ans = count_removals(S, E);
	printf("%d\n", ans);
	return 0;
}