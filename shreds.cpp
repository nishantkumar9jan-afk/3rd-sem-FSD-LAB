#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct P {
    ll x, y;
};
static inline P operator+(P a, P b) { return {a.x + b.x, a.y + b.y}; }
static inline P operator-(P a, P b) { return {a.x - b.x, a.y - b.y}; }
static inline ll cross(P a, P b) { return a.x * b.y - a.y * b.x; }
static inline bool lexLess(P a, P b) { return a.y != b.y ? a.y < b.y : a.x < b.x; }
static inline bool lexGE(P a, P b) { return !lexLess(a, b); }

int N;
vector<vector<P>> poly;               // cleaned, CCW
vector<vector<array<P, 3>>> tris;     // triangulation of each piece
vector<P> lexmn;                      // lex-min (y, then x) vertex of each piece
vector<ll> area2;                     // doubled area
vector<vector<int>> same;             // same[i][j] = identical shape up to translation

// rectangle description
ll ux, uy, vx, vy, L2, RM, RN;        // sides: RM * u , RN * v ; |u|^2 = L2

int tot;
vector<int> mem;                      // pieces in current subset
vector<char> used;
vector<ll> tx, ty;
vector<int> placedList;

static void removeCollinear(vector<P>& v) {
    bool ch = true;
    while (ch && v.size() > 3) {
        ch = false;
        int n = v.size();
        for (int i = 0; i < n; ++i) {
            P a = v[(i + n - 1) % n], b = v[i], c = v[(i + 1) % n];
            if (cross(b - a, c - b) == 0) {
                v.erase(v.begin() + i);
                ch = true;
                break;
            }
        }
    }
}

static bool inTriIncl(P p, P a, P b, P c) {
    return cross(b - a, p - a) >= 0 && cross(c - b, p - b) >= 0 && cross(a - c, p - c) >= 0;
}

static vector<array<P, 3>> triangulate(vector<P> v) {
    vector<array<P, 3>> res;
    removeCollinear(v);
    while (v.size() > 3) {
        int n = v.size();
        bool found = false;
        for (int i = 0; i < n && !found; ++i) {
            P a = v[(i + n - 1) % n], b = v[i], c = v[(i + 1) % n];
            if (cross(b - a, c - b) <= 0) continue;
            bool ok = true;
            for (int k = 0; k < n; ++k) {
                if (k == i || k == (i + n - 1) % n || k == (i + 1) % n) continue;
                if (inTriIncl(v[k], a, b, c)) { ok = false; break; }
            }
            if (ok) {
                res.push_back({a, b, c});
                v.erase(v.begin() + i);
                found = true;
            }
        }
        if (!found) break;
        removeCollinear(v);
    }
    if (v.size() == 3) res.push_back({v[0], v[1], v[2]});
    return res;
}

static bool triOverlap(const P* A, const P* B) {
    for (int e = 0; e < 3; ++e) {
        P p = A[e], q = A[(e + 1) % 3];
        bool sep = true;
        for (int k = 0; k < 3; ++k)
            if (cross(q - p, B[k] - p) > 0) { sep = false; break; }
        if (sep) return false;
    }
    for (int e = 0; e < 3; ++e) {
        P p = B[e], q = B[(e + 1) % 3];
        bool sep = true;
        for (int k = 0; k < 3; ++k)
            if (cross(q - p, A[k] - p) > 0) { sep = false; break; }
        if (sep) return false;
    }
    return true;
}

static bool piecesOverlap(int i, ll ax, ll ay, int j, ll bx, ll by) {
    for (auto& ta : tris[i]) {
        P A[3] = {{ta[0].x + ax, ta[0].y + ay}, {ta[1].x + ax, ta[1].y + ay}, {ta[2].x + ax, ta[2].y + ay}};
        ll minx = min({A[0].x, A[1].x, A[2].x}), maxx = max({A[0].x, A[1].x, A[2].x});
        ll miny = min({A[0].y, A[1].y, A[2].y}), maxy = max({A[0].y, A[1].y, A[2].y});
        for (auto& tb : tris[j]) {
            P B[3] = {{tb[0].x + bx, tb[0].y + by}, {tb[1].x + bx, tb[1].y + by}, {tb[2].x + bx, tb[2].y + by}};
            ll bminx = min({B[0].x, B[1].x, B[2].x}), bmaxx = max({B[0].x, B[1].x, B[2].x});
            ll bminy = min({B[0].y, B[1].y, B[2].y}), bmaxy = max({B[0].y, B[1].y, B[2].y});
            if (maxx <= bminx || bmaxx <= minx || maxy <= bminy || bmaxy <= miny) continue;
            if (triOverlap(A, B)) return true;
        }
    }
    return false;
}

static bool insideRect(int i, ll ox, ll oy) {
    for (auto& p : poly[i]) {
        ll X = p.x + ox, Y = p.y + oy;
        ll s = X * ux + Y * uy;
        ll t = X * vx + Y * vy;
        if (s < 0 || s > RM * L2 || t < 0 || t > RN * L2) return false;
    }
    return true;
}

static bool hasSmallerIdenticalUnused(int j) {
    for (int i : mem)
        if (i < j && !used[i] && same[i][j]) return true;
    return false;
}

static bool dfs(int cnt, P last) {
    if (cnt == tot) return true;
    vector<P> cands;
    if (cnt == 0) {
        cands.push_back({0, 0});
    } else {
        for (int k : placedList)
            for (auto& p : poly[k]) {
                P c = {p.x + tx[k], p.y + ty[k]};
                if (lexGE(c, last)) cands.push_back(c);
            }
        P corners[4] = {{0, 0}, {RM * ux, RM * uy}, {RN * vx, RN * vy}, {RM * ux + RN * vx, RM * uy + RN * vy}};
        for (auto& c : corners)
            if (lexGE(c, last)) cands.push_back(c);
        sort(cands.begin(), cands.end(), [](const P& a, const P& b) { return lexLess(a, b); });
        cands.erase(unique(cands.begin(), cands.end(), [](const P& a, const P& b) { return a.x == b.x && a.y == b.y; }), cands.end());
    }
    for (P c : cands) {
        for (int j : mem) {
            if (used[j]) continue;
            if (hasSmallerIdenticalUnused(j)) continue;
            ll ox = c.x - lexmn[j].x, oy = c.y - lexmn[j].y;
            if (!insideRect(j, ox, oy)) continue;
            bool ok = true;
            for (int k : placedList)
                if (piecesOverlap(j, ox, oy, k, tx[k], ty[k])) { ok = false; break; }
            if (!ok) continue;
            used[j] = 1;
            tx[j] = ox;
            ty[j] = oy;
            placedList.push_back(j);
            if (dfs(cnt + 1, c)) return true;
            placedList.pop_back();
            used[j] = 0;
        }
    }
    return false;
}

int main() {
    if (scanf("%d", &N) != 1) return 0;
    poly.resize(N);
    for (int i = 0; i < N; ++i) {
        int K;
        scanf("%d", &K);
        vector<P> v(K);
        for (int k = 0; k < K; ++k) scanf("%lld %lld", &v[k].x, &v[k].y);
        ll s = 0;
        for (int k = 0; k < K; ++k) s += cross(v[k], v[(k + 1) % K]);
        if (s < 0) reverse(v.begin(), v.end());
        removeCollinear(v);
        poly[i] = v;
    }

    tris.resize(N);
    lexmn.resize(N);
    area2.assign(N, 0);
    vector<vector<ll>> key(N);
    for (int i = 0; i < N; ++i) {
        auto& v = poly[i];
        int K = v.size();
        ll s = 0;
        for (int k = 0; k < K; ++k) s += cross(v[k], v[(k + 1) % K]);
        area2[i] = s;
        tris[i] = triangulate(v);
        int bi = 0;
        for (int k = 1; k < K; ++k)
            if (lexLess(v[k], v[bi])) bi = k;
        lexmn[i] = v[bi];
        for (int k = 0; k < K; ++k) {
            P p = v[(bi + k) % K] - v[bi];
            key[i].push_back(p.x);
            key[i].push_back(p.y);
        }
    }
    same.assign(N, vector<int>(N, 0));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j) same[i][j] = (key[i] == key[j]);

    // subsets sorted by area descending
    vector<pair<ll, int>> subs;
    for (int mask = 1; mask < (1 << N); ++mask) {
        ll s2 = 0;
        for (int i = 0; i < N; ++i)
            if (mask >> i & 1) s2 += area2[i];
        if (s2 % 2) continue;
        subs.push_back({s2 / 2, mask});
    }
    sort(subs.begin(), subs.end(), [](const pair<ll, int>& a, const pair<ll, int>& b) { return a.first > b.first; });

    used.assign(N, 0);
    tx.assign(N, 0);
    ty.assign(N, 0);

    ll best = 0;
    for (auto& sm : subs) {
        ll A = sm.first;
        int mask = sm.second;
        if (A <= best) break;

        mem.clear();
        for (int i = 0; i < N; ++i)
            if (mask >> i & 1) mem.push_back(i);
        tot = mem.size();

        // candidate orientations from edge directions
        set<pair<pair<ll, ll>, int>> dirs;
        set<pair<ll, ll>> dset;
        for (int i : mem) {
            auto& v = poly[i];
            int K = v.size();
            for (int k = 0; k < K; ++k) {
                P e = v[(k + 1) % K] - v[k];
                ll g = __gcd(llabs(e.x), llabs(e.y));
                if (g == 0) continue;
                ll a = e.x / g, b = e.y / g;
                if (b < 0 || (b == 0 && a < 0)) { a = -a; b = -b; }
                // perpendicular, lex-positive
                ll pa = -b, pb = a;
                if (pb < 0 || (pb == 0 && pa < 0)) { pa = -pa; pb = -pb; }
                pair<ll, ll> d1 = {b, a}, d2 = {pb, pa};  // (y,x) ordering
                pair<ll, ll> c = min(d1, d2);
                dset.insert(c);
            }
        }

        bool found = false;
        for (auto& dd : dset) {
            ll b = dd.first, a = dd.second;
            ux = a; uy = b;
            vx = -b; vy = a;
            if (vy < 0 || (vy == 0 && vx < 0)) { vx = -vx; vy = -vy; }
            L2 = a * a + b * b;
            if (A % L2 != 0) continue;
            ll Kq = A / L2;
            for (ll m = 1; m * m <= Kq && !found; ++m) {
                if (Kq % m) continue;
                for (int sw = 0; sw < 2 && !found; ++sw) {
                    ll mm = sw ? Kq / m : m;
                    ll nn = sw ? m : Kq / m;
                    if (sw == 1 && m * m == Kq) break;
                    RM = mm; RN = nn;
                    // quick fit check: extents of each piece along u and v
                    bool fit = true;
                    for (int i : mem) {
                        ll smin = LLONG_MAX, smax = LLONG_MIN, tmin = LLONG_MAX, tmax = LLONG_MIN;
                        for (auto& p : poly[i]) {
                            ll s = p.x * ux + p.y * uy, t = p.x * vx + p.y * vy;
                            smin = min(smin, s); smax = max(smax, s);
                            tmin = min(tmin, t); tmax = max(tmax, t);
                        }
                        if (smax - smin > RM * L2 || tmax - tmin > RN * L2) { fit = false; break; }
                    }
                    if (!fit) continue;
                    fill(used.begin(), used.end(), 0);
                    placedList.clear();
                    if (dfs(0, {0, 0})) found = true;
                }
            }
            if (found) break;
        }
        if (found) { best = A; break; }
    }
    printf("%lld\r\n", best);
    return 0;
}
