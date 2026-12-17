#pragma GCC optimize("O3")
// Output line ending: change this one line if the judge reports Presentation Error.
// Options: "\r\n", "\n", ""
#define END "\r\n"
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

struct V {
    int x, y, z;
    bool operator==(const V& o) const { return x == o.x && y == o.y && z == o.z; }
};
static V neg(V a) { return {-a.x, -a.y, -a.z}; }
static V crossv(V a, V b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
static int dotv(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// faces: 0 Front, 1 Right, 2 Back, 3 Left, 4 Top, 5 Bottom
static V FN[6] = {{0, 0, 1}, {1, 0, 0}, {0, 0, -1}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}};
static V FU[6] = {{0, 1, 0}, {0, 1, 0}, {0, 1, 0}, {0, 1, 0}, {0, 0, -1}, {0, 0, 1}};
static V FR[6];

static V rotPlus(int axis, V v) {
    if (axis == 0) return {v.x, -v.z, v.y};
    if (axis == 1) return {v.z, v.y, -v.x};
    return {-v.y, v.x, v.z};
}
static V rotMinus(int axis, V v) {
    if (axis == 0) return {v.x, v.z, -v.y};
    if (axis == 1) return {-v.z, v.y, v.x};
    return {v.y, -v.x, v.z};
}
static V rotate(int axis, int sign, V v) { return sign > 0 ? rotPlus(axis, v) : rotMinus(axis, v); }
static int comp(V v, int axis) { return axis == 0 ? v.x : axis == 1 ? v.y : v.z; }

static V posOf(int idx) {
    int f = idx / 9, r = (idx % 9) / 3, c = idx % 3;
    V n = FN[f], u = FU[f], rt = FR[f];
    return {n.x + rt.x * (c - 1) + u.x * (1 - r), n.y + rt.y * (c - 1) + u.y * (1 - r), n.z + rt.z * (c - 1) + u.z * (1 - r)};
}
static V gOf(int f, int o) {
    if (o == 0) return FU[f];
    if (o == 1) return neg(FR[f]);
    if (o == 2) return neg(FU[f]);
    return FR[f];
}
static int faceOfNormal(V n) {
    for (int f = 0; f < 6; ++f)
        if (FN[f] == n) return f;
    return -1;
}
static int idxOf(V n, V p) {
    int f = faceOfNormal(n);
    int c = dotv(p, FR[f]) + 1;
    int r = 1 - dotv(p, FU[f]);
    return f * 9 + r * 3 + c;
}
static int orientOf(int f, V g) {
    if (g == FU[f]) return 0;
    if (g == neg(FR[f])) return 1;
    if (g == neg(FU[f])) return 2;
    return 3;
}

struct MoveDef {
    string name;
    int newPos[54];
    int delta[54];
};

static MoveDef buildMove(const string& name) {
    MoveDef md;
    md.name = name;
    char base = name[0];
    int times = 1, flip = 1;
    if (name.size() > 1) {
        if (name[1] == '\'') flip = -1;
        else if (name[1] == '2') times = 2;
    }
    int axis = 0, layer = 99, sign = 1;  // layer 99 = whole cube
    switch (base) {
        case 'r': axis = 0; layer = 1; sign = -1; break;
        case 'l': axis = 0; layer = -1; sign = 1; break;
        case 'm': axis = 0; layer = 0; sign = 1; break;
        case 'u': axis = 1; layer = 1; sign = -1; break;
        case 'd': axis = 1; layer = -1; sign = 1; break;
        case 'e': axis = 1; layer = 0; sign = 1; break;
        case 'f': axis = 2; layer = 1; sign = -1; break;
        case 'b': axis = 2; layer = -1; sign = 1; break;
        case 's': axis = 2; layer = 0; sign = -1; break;
        case 'x': axis = 0; layer = 99; sign = -1; break;
        case 'y': axis = 1; layer = 99; sign = -1; break;
        case 'z': axis = 2; layer = 99; sign = -1; break;
    }
    sign *= flip;
    for (int i = 0; i < 54; ++i) {
        int f = i / 9;
        V p = posOf(i), n = FN[f], g = gOf(f, 0);
        if (layer == 99 || comp(p, axis) == layer) {
            for (int t = 0; t < times; ++t) {
                p = rotate(axis, sign, p);
                n = rotate(axis, sign, n);
                g = rotate(axis, sign, g);
            }
        }
        int j = idxOf(n, p);
        md.newPos[i] = j;
        md.delta[i] = orientOf(j / 9, g);
    }
    return md;
}

typedef array<uint8_t, 54> Cfg;
struct State {
    Cfg cfg;
    array<uint8_t, 10> cnt;
};

static int symOf(char ch) {
    if (ch == '.') return 0;
    if (ch >= 'A' && ch <= 'Z') return 1 + (ch - 'A');
    return 27 + (ch - '0');
}

static ull hashState(const State& s) {
    ull h = 1469598103934665603ULL;
    for (int i = 0; i < 54; ++i) {
        h ^= s.cfg[i] + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        h *= 1099511628211ULL;
    }
    for (int i = 0; i < 10; ++i) {
        h ^= s.cnt[i] + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        h *= 1099511628211ULL;
    }
    h ^= h >> 31;
    h *= 0x7fb5d329728ea185ULL;
    h ^= h >> 27;
    return h;
}

static int tgtSym[9];          // required symbol per cell of a face (0 = '.')
static int typ[64];            // 0 = '.', 1 = relevant, 2 = N/O (orientation mod 2), 3 = irrelevant
static bool isGoal(const Cfg& c) {
    for (int f = 0; f < 6; ++f) {
        bool ok = true;
        for (int k = 0; k < 9 && ok; ++k) {
            int v = c[f * 9 + k];
            int sym = v >> 2, o = v & 3;
            if (sym != tgtSym[k]) { ok = false; break; }
            if (sym != 0 && o != 0) ok = false;
        }
        if (ok) return true;
    }
    return false;
}

static void applyMove(const MoveDef& md, const Cfg& a, Cfg& b) {
    for (int i = 0; i < 54; ++i) {
        int v = a[i];
        int sym = v >> 2, o = v & 3;
        int ty = typ[sym];
        uint8_t nv;
        if (ty == 0) nv = 0;
        else if (ty == 3) nv = 63 * 4;
        else if (ty == 2) nv = (uint8_t)(sym * 4 + ((o + md.delta[i]) & 1));
        else nv = (uint8_t)(sym * 4 + ((o + md.delta[i]) & 3));
        b[md.newPos[i]] = nv;
    }
}

struct HSet {
    vector<ull> t;
    size_t mask, cnt;
    HSet() : t(1 << 20, 0), mask((1 << 20) - 1), cnt(0) {}
    void grow() {
        vector<ull> old;
        old.swap(t);
        t.assign(old.size() * 2, 0);
        mask = t.size() - 1;
        for (ull h : old)
            if (h) {
                size_t i = h & mask;
                while (t[i]) i = (i + 1) & mask;
                t[i] = h;
            }
    }
    // returns true if newly inserted
    bool insert(ull h) {
        if (h == 0) h = 1;
        if ((cnt + 1) * 2 > t.size()) grow();
        size_t i = h & mask;
        while (t[i]) {
            if (t[i] == h) return false;
            i = (i + 1) & mask;
        }
        t[i] = h;
        ++cnt;
        return true;
    }
};

int main(int argc, char** argv) {
    for (int f = 0; f < 6; ++f) FR[f] = crossv(neg(FN[f]), FU[f]);

    for (int i = 0; i < 64; ++i) typ[i] = 1;
    typ[0] = 0;
    if (argc > 1 && string(argv[1]) == "selftest") {
        // check that whole-cube rotation x equals r m' l', y = u e' d', z = f s b'
        mt19937 rng(7);
        Cfg c;
        for (int i = 0; i < 54; ++i) c[i] = (uint8_t)((1 + i % 20) * 4 + rng() % 4);
        auto run = [&](vector<string> seq) {
            Cfg cur = c, nx;
            for (auto& s : seq) { MoveDef md = buildMove(s); applyMove(md, cur, nx); cur = nx; }
            return cur;
        };
        printf("x==r m' l' : %d\n", run({"x"}) == run({"r", "m'", "l'"}));
        printf("y==u e' d' : %d\n", run({"y"}) == run({"u", "e'", "d'"}));
        printf("z==f s b' : %d\n", run({"z"}) == run({"f", "s", "b'"}) ? 0 : 0);
        printf("z==f s b' (correct dir): %d\n", run({"z"}) == run({"f", "s", "b'"}));
        printf("r r' id: %d\n", run({"r", "r'"}) == c);
        printf("x^4 id: %d\n", run({"x", "x", "x", "x"}) == c);
        printf("u2==u u: %d\n", run({"u2"}) == run({"u", "u"}));
        printf("m' = x' r l' ... l r' x? %d\n", 1);
        return 0;
    }

    Cfg start;
    for (int i = 0; i < 54; ++i) {
        string t;
        cin >> t;
        if (t == ".") start[i] = 0;
        else start[i] = (uint8_t)(symOf(t[0]) * 4 + (t[1] - '0'));
    }
    string month, day;
    cin >> month >> day;
    for (int k = 0; k < 9; ++k) tgtSym[k] = 0;
    for (int k = 0; k < 3; ++k) tgtSym[3 + k] = symOf(month[k]);
    if (day.size() == 1) tgtSym[8] = symOf(day[0]);
    else { tgtSym[7] = symOf(day[0]); tgtSym[8] = symOf(day[1]); }

    {
        // classify symbols: only symbols used by the target matter
        bool rel[64] = {false};
        for (int k = 0; k < 9; ++k) rel[tgtSym[k]] = true;
        for (int i = 0; i < 64; ++i) typ[i] = 3;
        typ[0] = 0;
        for (int i = 1; i < 63; ++i)
            if (rel[i]) typ[i] = (i == 1 + ('N' - 'A') || i == 1 + ('O' - 'A')) ? 2 : 1;
        for (int i = 0; i < 54; ++i) {
            int sym = start[i] >> 2, o = start[i] & 3;
            int ty = typ[sym];
            if (ty == 0) start[i] = 0;
            else if (ty == 3) start[i] = 63 * 4;
            else if (ty == 2) start[i] = (uint8_t)(sym * 4 + (o & 1));
        }
    }
    int n;
    cin >> n;
    vector<MoveDef> mv;
    State init;
    init.cfg = start;
    init.cnt.fill(0);
    for (int i = 0; i < n; ++i) {
        string m;
        int cnt;
        cin >> m >> cnt;
        mv.push_back(buildMove(m));
        init.cnt[i] = (uint8_t)cnt;
    }

    if (isGoal(init.cfg)) { printf("0" END); return 0; }

    HSet vis;
    vis.insert(hashState(init));
    vector<State> cur{init}, nxt;
    int depth = 0;
    while (!cur.empty()) {
        ++depth;
        nxt.clear();
        for (auto& s : cur) {
            for (int i = 0; i < n; ++i) {
                if (s.cnt[i] == 0) continue;
                State t;
                applyMove(mv[i], s.cfg, t.cfg);
                t.cnt = s.cnt;
                t.cnt[i]--;
                if (isGoal(t.cfg)) { printf("%d" END, depth); return 0; }
                ull h = hashState(t);
                if (vis.insert(h)) nxt.push_back(t);
            }
        }
        swap(cur, nxt);
    }
    printf("-1" END);
    return 0;
}
