#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M, S, D, maxV, reqI;
    if (!(cin >> N >> M >> S >> D >> maxV >> reqI)) return 0;

    struct Wire { int u, v, res, volt; };
    vector<Wire> wires;
    for (int i = 0; i < M; ++i) {
        int u, v, r, vol, lim;
        string sw;
        cin >> u >> v >> r >> vol >> lim >> sw;
        if (sw == "ON" && lim >= reqI) wires.push_back({u, v, r, vol});
    }

    if (S == D) {
        cout << 0;
        return 0;
    }

    const int INF = 1e9;
    // dp[v][node] = min total resistance to reach node with total voltage exactly v
    vector<vector<int>> dp(maxV + 1, vector<int>(N + 1, INF));
    dp[0][S] = 0;

    for (int v = 0; v <= maxV; ++v) {
        for (auto& w : wires) {
            int nv = v + w.volt;
            if (nv > maxV) continue;
            if (dp[v][w.u] != INF)
                dp[nv][w.v] = min(dp[nv][w.v], dp[v][w.u] + w.res);
            if (dp[v][w.v] != INF)
                dp[nv][w.u] = min(dp[nv][w.u], dp[v][w.v] + w.res);
        }
    }

    int bestRes = INF, bestVolt = -1;
    for (int v = 0; v <= maxV; ++v) {
        if (dp[v][D] < bestRes) {
            bestRes = dp[v][D];
            bestVolt = v;
        }
    }

    if (bestVolt == -1) cout << -1;
    else cout << bestVolt * reqI;
    return 0;
}
