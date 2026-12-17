#include <bits/stdc++.h>
using namespace std;

struct Tab {
    vector<string> hist;
    int cur = 0;
    bool open = false;
};

int main() {
    int n;
    if (!(cin >> n)) return 0;

    map<int, Tab> tabs;
    tabs[1].hist.push_back("HOME");
    tabs[1].cur = 0;
    tabs[1].open = true;

    int active = 1;
    int newCount = 0;
    vector<int> closedStack;

    for (int i = 0; i < n; ++i) {
        string op;
        cin >> op;
        if (op == "VISIT") {
            string x;
            cin >> x;
            if (active == 0) continue;
            Tab& t = tabs[active];
            t.hist.resize(t.cur + 1);
            t.hist.push_back(x);
            t.cur++;
        } else if (op == "BACK") {
            int k;
            cin >> k;
            if (active == 0) continue;
            Tab& t = tabs[active];
            t.cur = max(0, t.cur - k);
        } else if (op == "FORWARD") {
            int k;
            cin >> k;
            if (active == 0) continue;
            Tab& t = tabs[active];
            t.cur = min((int)t.hist.size() - 1, t.cur + k);
        } else if (op == "NEW") {
            string x;
            cin >> x;
            ++newCount;
            int id = 1 + newCount;
            Tab& t = tabs[id];
            t.hist.clear();
            t.hist.push_back(x);
            t.cur = 0;
            t.open = true;
            active = id;
        } else if (op == "SWITCH") {
            int t;
            cin >> t;
            if (active == 0) continue;
            auto it = tabs.find(t);
            if (it != tabs.end() && it->second.open) active = t;
        } else if (op == "CLOSE") {
            if (active == 0) continue;
            tabs[active].open = false;
            closedStack.push_back(active);
            active = 0;
            for (auto it = tabs.rbegin(); it != tabs.rend(); ++it) {
                if (it->second.open) {
                    active = it->first;
                    break;
                }
            }
        } else if (op == "RESTORE") {
            if (closedStack.empty()) continue;
            int id = closedStack.back();
            closedStack.pop_back();
            tabs[id].open = true;
            active = id;
        }
    }

    vector<int> ids;
    for (auto& p : tabs)
        if (p.second.open) ids.push_back(p.first);

    if (ids.empty()) {
        cout << "EMPTY\n";
        return 0;
    }
    cout << ids.size() << " " << active << "\n";
    for (size_t i = 0; i < ids.size(); ++i) {
        if (i) cout << " ";
        cout << ids[i];
    }
    cout << "\n";
    return 0;
}
