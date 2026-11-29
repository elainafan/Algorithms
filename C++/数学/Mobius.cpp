// 欧拉筛预处理 1 <= n < MX 的 mu[n]，时间 O(MX)。
constexpr int MX = 1e5 + 1;
int mu[MX];
bool pd[MX];
vi primes;
auto init = [] {
    mu[1] = 1;
    rep(i, 2, MX - 1) {
        if (!pd[i]) {
            primes.push_back(i);
            mu[i] = -1;
        }
        for (auto& p : primes) {
            ll j = 1LL * i * p;
            if (j >= MX) break;
            pd[j] = true;
            if (i % p == 0) {
                mu[j] = 0; // p^2 | j
                break;
            }
            mu[j] = -mu[i];
        }
    }
    return 0;
}();
