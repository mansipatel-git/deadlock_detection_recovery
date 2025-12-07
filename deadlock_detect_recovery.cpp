#include <bits/stdc++.h>
using namespace std;

/***********************************************
 *                LOGGER CLASS
 ***********************************************/
class Logger {
private:
    ofstream fout;
    long long t = 1;

public:
    Logger() {
        fout.open("simlog.txt", ios::out);
    }

    ~Logger() {
        if (fout.is_open()) fout.close();
    }

    void log(const string& msg) {
        if (!fout.is_open()) return;
        fout << "[Time " << setw(3) << setfill('0') << t++ << "] "
             << msg << "\n";
    }
};

/***********************************************
 *                RAG CLASS                   
 ***********************************************/
class RAG {
private:
    int P, R, total;
    vector<vector<int>> adj;

    bool dfsCycleCheck(int u, vector<int>& state) {
        state[u] = 1;
        for (int v : adj[u]) {
            if (state[v] == 0) {
                if (dfsCycleCheck(v, state))
                    return true;
            }
            else if (state[v] == 1) {
                return true;
            }
        }
        state[u] = 2;
        return false;
    }

public:
    RAG(int P_ = 0, int R_ = 0) { init(P_, R_); }

    void init(int P_, int R_) {
        P = P_;
        R = R_;
        total = P + R;
        adj.assign(total, {});
    }

    int procNode(int p) const { return p; }
    int resNode(int r) const { return P + r; }
    int numProcs() const { return P; }
    int numRes() const { return R; }

    vector<vector<int>>& getAdj() { return adj; }

    void addRequestEdge(int p, int r) {
        int u = procNode(p), v = resNode(r);
        if (find(adj[u].begin(), adj[u].end(), v) == adj[u].end())
            adj[u].push_back(v);
    }

    void removeRequestEdge(int p, int r) {
        int u = procNode(p), v = resNode(r);
        auto& vlist = adj[u];
        vlist.erase(remove(vlist.begin(), vlist.end(), v), vlist.end());
    }

    void addAssignmentEdge(int r, int p) {
        int u = resNode(r), v = procNode(p);
        if (find(adj[u].begin(), adj[u].end(), v) == adj[u].end())
            adj[u].push_back(v);
    }

    void removeAssignmentEdge(int r, int p) {
        int u = resNode(r), v = procNode(p);
        auto& vlist = adj[u];
        vlist.erase(remove(vlist.begin(), vlist.end(), v), vlist.end());
    }

    void removeAllEdgesOfProc(int p) {
        int pn = procNode(p);
        adj[pn].clear();
        for (int r = 0; r < R; r++) {
            int rn = resNode(r);
            auto& vlist = adj[rn];
            vlist.erase(remove(vlist.begin(), vlist.end(), pn), vlist.end());
        }
    }

    bool detectDeadlock() {
        vector<int> state(total, 0);
        for (int i = 0; i < total; i++) {
            if (state[i] == 0 && dfsCycleCheck(i, state))
                return true;
        }
        return false;
    }

    vector<int> getExactCycle() {
        vector<int> color(total, 0), parent(total, -1);
        int cycle_start = -1, cycle_end = -1;

        function<bool(int)> dfs = [&](int u) -> bool {
            color[u] = 1;
            for (int v : adj[u]) {
                if (color[v] == 0) {
                    parent[v] = u;
                    if (dfs(v)) return true;
                }
                else if (color[v] == 1) {
                    cycle_start = v;
                    cycle_end = u;
                    return true;
                }
            }
            color[u] = 2;
            return false;
        };

        for (int i = 0; i < total; i++) {
            if (color[i] == 0 && dfs(i))
                break;
        }

        if (cycle_start == -1)
            return {};

        vector<int> cycle;
        cycle.push_back(cycle_start);
        for (int v = cycle_end; v != cycle_start; v = parent[v])
            cycle.push_back(v);
        cycle.push_back(cycle_start);
        reverse(cycle.begin(), cycle.end());

        return cycle;
    }

    void print() {
        cout << "\n--- Resource Allocation Graph ---\n";
        for (int i = 0; i < total; i++) {
            if (i < P) cout << "P" << i << " -> ";
            else cout << "R" << (i - P) << " -> ";
            for (int v : adj[i]) {
                if (v < P) cout << "P" << v << " ";
                else cout << "R" << (v - P) << " ";
            }
            cout << "\n";
        }
    }
};

/***********************************************
 *                PROCESS STRUCT
 ***********************************************/
struct Proc {
    int pid;
    vector<int> max_need;
    vector<int> allocated;
    vector<int> need;

    Proc() {}
    Proc(int id, const vector<int>& maxn, const vector<int>& alloc)
        : pid(id), max_need(maxn), allocated(alloc)
    {
        need.resize(maxn.size());
        for (int i = 0; i < (int)maxn.size(); i++)
            need[i] = maxn[i] - alloc[i];
    }
};

/***********************************************
 *                BANKER CLASS
 ***********************************************/
class Banker {
public:
    int P, R;
    vector<Proc> procs;
    vector<int> available;

    void init(const vector<Proc>& ps, const vector<int>& av) {
        procs = ps;
        available = av;
        P = ps.size();
        R = av.size();
    }

    bool isSafe(vector<int>& seq) {
        vector<int> work = available;
        vector<bool> finish(P, false);
        seq.clear();

        bool progress = true;
        while (progress) {
            progress = false;
            for (int i = 0; i < P; i++) {
                if (!finish[i]) {
                    bool can = true;
                    for (int j = 0; j < R; j++)
                        if (procs[i].need[j] > work[j]) can = false;

                    if (can) {
                        for (int j = 0; j < R; j++)
                            work[j] += procs[i].allocated[j];
                        finish[i] = true;
                        seq.push_back(i);
                        progress = true;
                    }
                }
            }
        }
        for (bool f : finish) if (!f) return false;
        return true;
    }

    bool request(int pid, const vector<int>& req) {
        for (int j = 0; j < R; j++)
            if (req[j] > procs[pid].need[j]) {
                cout << "Request exceeds declared maximum need\n";
                return false;
            }

        for (int j = 0; j < R; j++)
            if (req[j] > available[j]) {
                cout << "Not enough available. Request waiting.\n";
                return false;
            }

        vector<int> old_av = available;
        vector<int> old_al = procs[pid].allocated;
        vector<int> old_nd = procs[pid].need;

        for (int j = 0; j < R; j++) {
            available[j] -= req[j];
            procs[pid].allocated[j] += req[j];
            procs[pid].need[j] -= req[j];
        }

        vector<int> seq;
        if (isSafe(seq)) {
            cout << "Request GRANTED. Safe sequence: ";
            for (int p : seq) cout << "P" << p << " ";
            cout << "\n";
            return true;
        }

        available = old_av;
        procs[pid].allocated = old_al;
        procs[pid].need = old_nd;

        cout << "Request DENIED (unsafe)\n";
        return false;
    }

    void release(int pid, const vector<int>& rel) {
        for (int j = 0; j < R; j++) {
            int give = min(rel[j], procs[pid].allocated[j]);
            procs[pid].allocated[j] -= give;
            procs[pid].need[j] += give;
            available[j] += give;
        }
    }

    void printState() {
        cout << "\n--- Banker State ---\nAvailable: ";
        for (int v : available) cout << v << " ";
        cout << "\n\nP#   Max        Alloc       Need\n";
        for (int i = 0; i < P; i++) {
            cout << "P" << i << "   ";
            for (int x : procs[i].max_need) cout << x << " ";
            cout << "     ";
            for (int x : procs[i].allocated) cout << x << " ";
            cout << "       ";
            for (int x : procs[i].need) cout << x << " ";
            cout << "\n";
        }
    }
};

/***********************************************
 *         DEADLOCK RESCUE (MAIN SIMULATOR)
 ***********************************************/
class DeadlockRescue {
public:
    RAG rag;
    Banker banker;
    Logger logg;

    void init(const vector<Proc>& procs, const vector<int>& avail) {
        banker.init(procs, avail);
        rag.init(procs.size(), avail.size());

        for (int p = 0; p < banker.P; p++)
            for (int r = 0; r < banker.R; r++)
                if (banker.procs[p].allocated[r] > 0)
                    rag.addAssignmentEdge(r, p);
    }

    bool playerRequest(int pid, const vector<int>& req) {
        stringstream ss;
        for (int x : req) ss << x << " ";
        string reqStr = ss.str();

        logg.log("P" + to_string(pid) + " requested " + reqStr);

        for (int r = 0; r < banker.R; r++)
            if (req[r] > 0)
                rag.addRequestEdge(pid, r);

        bool granted = banker.request(pid, req);

        if (granted) {
            logg.log("Request GRANTED for P" + to_string(pid));
            for (int r = 0; r < banker.R; r++) {
                if (req[r] > 0) {
                    rag.removeRequestEdge(pid, r);
                    rag.addAssignmentEdge(r, pid);
                }
            }
            cout << "RAG updated for granted request.\n";
        }
        else {
            logg.log("Request WAITING for P" + to_string(pid));
            cout << "Request kept → WAITING in RAG (may cause deadlock)\n";
        }
        return granted;
    }

    void playerRelease(int pid, const vector<int>& rel) {
        stringstream ss;
        for (int x : rel) ss << x << " ";
        string relStr = ss.str();

        logg.log("P" + to_string(pid) + " released " + relStr);

        for (int r = 0; r < banker.R; r++) {
            int before = banker.procs[pid].allocated[r];
            int give = min(rel[r], before);
            int after = before - give;
            if (give > 0 && after == 0)
                rag.removeAssignmentEdge(r, pid);
        }
        banker.release(pid, rel);
        cout << "Released resources & updated RAG.\n";
    }

    bool deadlock() {
        bool dl = rag.detectDeadlock();
        if (dl) {
            auto cyc = rag.getExactCycle();
            string s = "DEADLOCK DETECTED (";
            for (int i = 0; i < cyc.size(); i++) {
                int n = cyc[i];
                if (n < banker.P)
                    s += "P" + to_string(n);
                else
                    s += "R" + to_string(n - banker.P);
                if (i < cyc.size() - 1) s += "-";
            }
            s += ")";
            logg.log(s);
        }
        return dl;
    }

    void printCycle() {
        auto cyc = rag.getExactCycle();
        if (cyc.empty()) {
            cout << "No cycle found.\n";
            return;
        }
        cout << "Deadlock Cycle: ";
        for (int i = 0; i < (int)cyc.size(); i++) {
            int node = cyc[i];
            if (node < banker.P)
                cout << "P" << node;
            else
                cout << "R" << (node - banker.P);
            if (i < cyc.size() - 1) cout << " → ";
        }
        cout << "\n";
    }

    void manualRecovery() {
        logg.log("Manual recovery initiated");

        cout << "Enter victim process IDs: ";
        string line; getline(cin, line);
        istringstream iss(line);
        int pid;
        while (iss >> pid) {
            logg.log("Killing P" + to_string(pid));
            cout << "Terminating P" << pid << "...\n";
            vector<int> rel = banker.procs[pid].allocated;
            banker.release(pid, rel);
            rag.removeAllEdgesOfProc(pid);
        }
        cout << "Manual recovery done.\n";
    }

    void autoRecovery() {
        logg.log("Automatic recovery triggered");

        auto cyc = rag.getExactCycle();
        if (cyc.empty()) {
            cout << "No cycle to recover.\n";
            return;
        }

        cout << "Terminating all processes in cycle:\n";
        for (int node : cyc) {
            if (node < banker.P) {
                cout << "Killing P" << node << "\n";
                logg.log("Killing P" + to_string(node));
                vector<int> rel = banker.procs[node].allocated;
                banker.release(node, rel);
                rag.removeAllEdgesOfProc(node);
            }
        }
        cout << "Cycle recovery done.\n";
    }

    void recover() {
        if (!deadlock()) {
            cout << "No deadlock. No recovery needed.\n";
            return;
        }

        cout << "\n⚠️ DEADLOCK DETECTED!\n";
        printCycle();
        cout << "Recovery options:\n"
             << "1. Manual (choose victim)\n"
             << "2. Automatic (kill entire cycle)\n"
             << "Choice: ";
        string s; getline(cin, s);
        int c = stoi(s);

        if (c == 1) manualRecovery();
        else autoRecovery();
    }

    void show() {
        banker.printState();
        rag.print();
        if (deadlock()) {
            cout << "Deadlock status: DEADLOCK PRESENT\n";
            printCycle();
        }
        else cout << "Deadlock status: NO DEADLOCK\n";
    }
};

/***********************************************
 *                MAIN PROGRAM
 ***********************************************/
vector<int> parseInts(const string& s) {
    istringstream iss(s);
    vector<int> out;
    int x;
    while (iss >> x) out.push_back(x);
    return out;
}

int main() {
    cout << "=============================================\n";
    cout << "      DEADLOCK RESCUE SIMULATOR v3.0\n";
    cout << "=============================================\n";
    cout << "Commands:\n";
    cout << "  show                       : show system state + RAG + cycle\n";
    cout << "  req pid a b c              : process pid requests resources\n";
    cout << "  rel pid a b c              : process pid releases resources\n";
    cout << "  dead                       : check deadlock + show cycle\n";
    cout << "  recover                    : deadlock recovery (manual/auto)\n";
    cout << "  exit\n";
    cout << "---------------------------------------------\n";

    vector<Proc> procs = {
        Proc(0, {7,5,3}, {0,1,0}),
        Proc(1, {3,2,2}, {2,0,0}),
        Proc(2, {9,0,2}, {3,0,2}),
        Proc(3, {2,2,2}, {2,1,1}),
        Proc(4, {4,3,3}, {0,0,2})
    };

    vector<int> avail = {3,3,2};

    DeadlockRescue sim;
    sim.init(procs, avail);

    string line;
    while (true) {
        cout << "\n> ";
        if (!getline(cin, line)) break;
        if (line.empty()) continue;

        istringstream iss(line);
        string cmd;
        iss >> cmd;

        if (cmd == "exit") {
            cout << "Exiting simulator...\n";
            break;
        }
        else if (cmd == "show") {
            sim.show();
        }
        else if (cmd == "dead") {
            if (sim.deadlock()) {
                cout << "DEADLOCK DETECTED!\n";
                sim.printCycle();
            }
            else cout << "No deadlock\n";
        }
        else if (cmd == "req") {
            int pid;
            iss >> pid;
            string rest; getline(iss, rest);
            auto req = parseInts(rest);

            if (req.size() != sim.banker.R) {
                cout << "Request must contain " << sim.banker.R << " values.\n";
                continue;
            }

            sim.playerRequest(pid, req);
        }
        else if (cmd == "rel") {
            int pid;
            iss >> pid;
            string rest; getline(iss, rest);
            auto rel = parseInts(rest);

            if (rel.size() != sim.banker.R) {
                cout << "Release must contain " << sim.banker.R << " values.\n";
                continue;
            }

            sim.playerRelease(pid, rel);
        }
        else if (cmd == "recover") {
            sim.recover();
        }
        else {
            cout << "Unknown command: " << cmd << "\n";
        }
    }

    return 0;
}
