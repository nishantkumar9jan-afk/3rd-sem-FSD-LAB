#include <bits/stdc++.h>
using namespace std;

int main() {
    int R, C;
    if (scanf("%d %d", &R, &C) != 2) return 0;
    vector<string> g(R);
    int S = -1, D = -1;
    char buf[205];
    for (int i = 0; i < R; ++i) {
        scanf("%s", buf);
        g[i] = buf;
        for (int j = 0; j < C; ++j) {
            if (g[i][j] == 'S') S = i * C + j;
            if (g[i][j] == 'D') D = i * C + j;
        }
    }

    auto walkable = [&](int r, int c) {
        return g[r][c] == 'S' || g[r][c] == 'D' || g[r][c] == '*';
    };

    const int INF = 1e9;
    vector<int> dist(R * C, INF);
    vector<char> done(R * C, 0);
    deque<int> dq;
    dist[S] = 0;
    dq.push_back(S);

    int dr4[4] = {1, -1, 0, 0};
    int dc4[4] = {0, 0, 1, -1};

    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        if (done[u]) continue;
        done[u] = 1;
        int d = dist[u];
        if (u == D) {
            printf("%d\n", d);
            return 0;
        }
        int ur = u / C, uc = u % C;

        // cost 0: normal walking on original walkable cells
        for (int k = 0; k < 4; ++k) {
            int nr = ur + dr4[k], nc = uc + dc4[k];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (!walkable(nr, nc)) continue;
            int v = nr * C + nc;
            if (d < dist[v]) {
                dist[v] = d;
                dq.push_front(v);
            }
        }

        // cost 1: plant one seed at (pr, pc)
        for (int pr = ur - 3; pr <= ur + 3; ++pr) {
            if (pr < 0 || pr >= R) continue;
            int rem = 3 - abs(pr - ur);
            for (int pc = uc - rem; pc <= uc + rem; ++pc) {
                if (pc < 0 || pc >= C) continue;
                if (g[pr][pc] == '#') continue;

                bool in[5][5];
                bool vis[5][5];
                for (int a = 0; a < 5; ++a)
                    for (int b = 0; b < 5; ++b) {
                        in[a][b] = false;
                        vis[a][b] = false;
                        int r = pr + a - 2, c = pc + b - 2;
                        if (abs(a - 2) + abs(b - 2) <= 2 && r >= 0 && r < R &&
                            c >= 0 && c < C && g[r][c] != '#')
                            in[a][b] = true;
                    }

                // entry cells: diamond cells equal to u or adjacent to u
                vector<pair<int, int>> st;
                for (int a = 0; a < 5; ++a)
                    for (int b = 0; b < 5; ++b) {
                        if (!in[a][b]) continue;
                        int r = pr + a - 2, c = pc + b - 2;
                        if (abs(r - ur) + abs(c - uc) <= 1) {
                            vis[a][b] = true;
                            st.push_back({a, b});
                        }
                    }
                if (st.empty()) continue;

                // spread inside the diamond (stones are not part of it)
                for (size_t i = 0; i < st.size(); ++i) {
                    int a = st[i].first, b = st[i].second;
                    for (int k = 0; k < 4; ++k) {
                        int na = a + dr4[k], nb = b + dc4[k];
                        if (na < 0 || na >= 5 || nb < 0 || nb >= 5) continue;
                        if (in[na][nb] && !vis[na][nb]) {
                            vis[na][nb] = true;
                            st.push_back({na, nb});
                        }
                    }
                }

                for (auto& pr2 : st) {
                    int r = pr + pr2.first - 2, c = pc + pr2.second - 2;
                    int v = r * C + c;
                    if (d + 1 < dist[v]) {
                        dist[v] = d + 1;
                        dq.push_back(v);
                    }
                }
            }
        }
    }

    printf("-1\n");
    return 0;
}
