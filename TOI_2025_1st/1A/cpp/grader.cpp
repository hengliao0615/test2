#include <cassert>
#include <cstdio>
#include <vector>

long long minimum_p(int N, const std::vector<int> &X, const std::vector<int> &Y);

int main() {
  int n, m;
  assert(scanf("%d%d", &n, &m) == 2);
  std::vector<int> X(m), Y(m);
  for (int i = 0; i < m; i++) {
    assert(scanf("%d%d", &X[i], &Y[i]) == 2);
  }
  long long val = minimum_p(n, X, Y);
  printf("%lld\n", val);
  return 0;
}
