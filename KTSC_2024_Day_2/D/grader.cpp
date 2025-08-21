#include <array>
#include <iostream>
#include <vector>
using namespace std;

extern vector<long long> find_spread(int N, int M, vector<int> A, vector<int> B, vector<int> P, vector<int> D, vector<int> C);

int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int N, M;
	cin >> N >> M;
	vector<int> A(N - 1), B(N - 1), P(M), D(M), C(N);
	for (int i = 0; i < N - 1; i++)
		cin >> A[i] >> B[i];
	for (int i = 0; i < M; i++)
		cin >> P[i] >> D[i];
	for(int i = 0; i < N; i++) cin >> C[i];
	vector<long long> ans = find_spread(N, M, A, B, P, D, C);
	for (auto &x : ans)
		cout << x << "\n";
}