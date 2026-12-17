// Source: https://www.luogu.com.cn/article/dv7w2cm9
#include <cstdio>
#include <iostream>
using namespace std;
using ll = __int128;//1e12 * 1e12 超过 long long

inline ll read() {
    ll x = 0;
    char ch = getchar_unlocked();
    while (ch > '9' || ch < '0') ch = getchar_unlocked();
    while (ch >= '0' && ch <= '9') x = x * 10 + ch - '0', ch = getchar_unlocked();
    return x;
}

inline void write(ll x) {
    if (x > 9) write(x / 10);
    putchar_unlocked(x % 10 + '0');
}

int main() {
    int T;
    scanf("%d", &T);

    while (T--) {
        ll l = read(), v = read(), t = read();
        ll p = l / 2;//即 P_A 与 P_B 的中点
        ll ans1 = p - (v * t), ans2 = (l - v * t) - p;//分别算两个距离
        if (ans1 < 0) ans1 = -ans1;//取绝对值，下同
        if (ans2 < 0) ans2 = -ans2;
        ll ans = max(ans1, ans2);
        write(ans), putchar_unlocked('\n');
    }

    return 0;
}
