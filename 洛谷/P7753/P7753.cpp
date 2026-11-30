// Source: https://www.luogu.com.cn/article/d6pl6q62
#include <bits/stdc++.h>
using namespace std;
const int N = 505, M = 10005;
int n, he[N], vc[M], tot, Ne[M], match[N];
bool vis[N], exist[N << 1];
inline void add(int x, int y) {
	vc[++tot] = y, Ne[tot] = he[x], he[x] = tot;
	exist[x] = exist[y + 500] = 1;
}
bool dfs(int x) {
	for (int i = he[x]; i; i = Ne[i]) {
		int y = vc[i];
		if (!vis[y]) {
			vis[y] = 1;
			if (!match[y] || dfs(match[y])) {
				match[y] = x;
				return 1;
			}
		}
	}
	return 0;
}
int main() {
	scanf("%d", &n);
	for (int i = 1, x, y; i <= n; ++i) {
		scanf("%d%d", &x, &y);
		add(x, y);
	}
	int c1 = 0, c2 = 0;
	for (int i = 1; i <= 500; ++i) c1 += exist[i], c2 += exist[i + 500];
	if (c1 != c2) return puts("Mirko"), 0;
	for (int i = 1; i <= 500; ++i)
		if (exist[i]) {
			memset(vis, 0, sizeof vis);
			if (!dfs(i)) return puts("Mirko"), 0;
		}
	puts("Slavko");
}
