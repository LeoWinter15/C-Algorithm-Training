// Source: https://www.luogu.com.cn/article/zl6b0tdo
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define maxn 100005
inline int read() {
	int x = 0, f = 1; char c = getchar();
	while (c < '0' || c > '9') { if (c == '-') f = -1; c = getchar(); }
	while (c >= '0' && c <= '9') { x = x * 10 + c - '0'; c = getchar(); }
	return x * f;
}

int vis[maxn], prime[maxn], n, m;

void init() {
	for (int i = 2; i <= 100000; i++) {
		if (!vis[i]) prime[++m] = i, vis[i] = 1;
		for (int j = 1; j <= m && prime[j] * i <= 100000; j++) 
			vis[prime[j] * i] = 1;
	}
}

struct node {
	int v, cnt;
};

vector<node> a;

int ksm(int a, int b) {
	int res = 1;
	for (; b; b >>= 1) {
		if (b & 1) res = res * a;
		a = a * a;
	}
	return res;
}

signed main() {
	init();
	n = read();
	for (int i = 1; i <= m; i++) {
		if (n % prime[i] == 0) {
			int tmp = n, cnt = 0;
			while (tmp % prime[i] == 0) {
				cnt++;
				tmp /= prime[i];
			}
			node nw; nw.cnt = cnt, nw.v = prime[i];
			a.push_back(nw);
			break;
		}
	}
	if (a.empty() || ksm(a[0].v, a[0].cnt) == n) {
		puts("NO");
		return 0;
	}
	puts("YES");
	int x = ksm(a[0].v, a[0].cnt);
	int y = n / x, a, b;
	for (a = 1; a < x; a++) {
		if ((n - 1 - a * y) % x == 0) {
			b = (n - 1 - a * y) / x;
			break;
		}
	}
	cout << 2 << endl;
	cout << a << " " << x << endl << b << " " << y;
}
