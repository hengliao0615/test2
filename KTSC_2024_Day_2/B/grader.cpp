#include <iostream>
#include <vector>
#include <array>
using namespace std;

extern long long play_game(long long N, int Q, long long K, vector<long long> L, vector<long long> R);

int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int Q;
	long long N, K;
	cin >> N >> Q >> K;
	vector<long long> L(Q), R(Q);
	for(int i = 0; i < Q; i++) cin >> L[i] >> R[i];
	cout << play_game(N, Q, K, L, R) << "\n";
}