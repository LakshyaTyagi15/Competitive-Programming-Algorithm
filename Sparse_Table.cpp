#include <bits/stdc++.h>

using namespace std;

template <typename T,
          auto Func = [](const T &a, const T &b) { return std::min(a, b); }>
class SparseTable {
  private:
    vector<vector<T>> st;
    vector<int> log2val;
    int n;

  public:
    SparseTable(const vector<T> &a) {
        n = a.size();
        int K = __lg(n) + 1;

        st.assign(K, vector<T>(n));
        log2val.resize(n + 1);

        log2val[1] = 0;
        for (int i = 2; i <= n; i++)
            log2val[i] = log2val[i / 2] + 1;

        for (int i = 0; i < n; i++)
            st[0][i] = a[i];

        for (int k = 1; k < K; k++) {
            for (int i = 0; i + (1 << k) <= n; i++) {
                st[k][i] = Func(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }
    T query(int L, int R) {
        int k = log2val[R - L + 1];
        return Func(st[k][L], st[k][R - (1 << k) + 1]);
    }
};

int main() { return 0; }