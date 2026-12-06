vl zfunc(const string& s) {
    ll n = s.size();
    vl z(n);
    ll l = 0, r = 0;
    rep(i, 1, n - 1) {
        if (i <= r) z[i] = min(z[i - l], r - i + 1);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            l = i, r = i + z[i];
            z[i]++;
        }
    }
    z[0] = n;
    return z;
}

auto zfunc = [&](const string& s) -> vl {
    ll n = s.size();
    vl z(n);
    ll l = 0, r = 0;
    rep(i, 1, n - 1) {
        if (i <= r) z[i] = min(z[i - l], r - i + 1);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            l = i, r = i + z[i];
            z[i]++;
        }
    }
    z[0] = n;
    return z;
};