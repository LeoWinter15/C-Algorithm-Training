// Source: https://www.luogu.com.cn/article/ghw74jab
#include <bits/stdc++.h>
using namespace std;

struct Fish {
    int len, color;
};

struct Staircase {
    // 按宽度排列的极大矩形，高度严格递减。宽度 0 的哨兵不贡献面积。
    map<int, int> top{{0, INT_MAX}};
    long long area = 0;

    void erase(map<int, int>::iterator it) {
        auto right = next(it);
        int h = right == top.end() ? 0 : right->second;
        area -= 1LL * (it->first - prev(it)->first) * (it->second - h);
        top.erase(it);
    }

    void add(int y, int z) {
        auto right = top.lower_bound(y);
        int h = right == top.end() ? 0 : right->second;
        if (h >= z) return;

        if (right != top.end() && right->first == y) {
            auto same = right++;
            erase(same);
        }
        while (prev(right)->second <= z) erase(prev(right));
        h = right == top.end() ? 0 : right->second;
        area += 1LL * (y - prev(right)->first) * (z - h);
        top.emplace_hint(right, y, z);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Fish> fish(n);
    for (auto& [len, color] : fish) {
        char c;
        cin >> len >> c;
        color = c == 'R' ? 0 : (c == 'G' ? 1 : 2);
    }
    sort(fish.begin(), fish.end(), [](const Fish& a, const Fish& b) {
        return a.len < b.len;
    });

    // 用边长计数，长度 r+1 对应条数 0 至 r。
    vector<array<int, 3>> box;
    box.reserve(n);
    array<int, 3> cnt{1, 1, 1};
    int right = 0;
    for (int left = 0; left < n; ++left) {
        while (right < n && fish[right].len < 2LL * fish[left].len) {
            ++cnt[fish[right].color];
            ++right;
        }
        box.push_back(cnt);
        --cnt[fish[left].color];
    }
    sort(box.begin(), box.end(), [](const auto& a, const auto& b) {
        return a[0] > b[0];
    });

    Staircase stair;
    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        auto [x, y, z] = box[i];
        stair.add(y, z);
        int nx = i + 1 < n ? box[i + 1][0] : 0;
        ans += (x - nx) * stair.area;
    }
    cout << ans - 1 << '\n';
}
