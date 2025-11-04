#include<bits/stdc++.h>
using namespace std;

struct Node {
    char name;
    int fCost;
    int gCost;
    bool operator>(const Node &other) const {
        return fCost > other.fCost;
    }
};

void aStar(map<char, vector<pair<char,int>>>& adj, map<char,int>& h, char start, char goal) {
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    map<char,int> gCost;

    for(auto &x : adj) gCost[x.first] = INT_MAX;
    gCost[start] = 0;
    pq.push({start, h[start], 0});

    while(!pq.empty()) {
        Node current = pq.top(); pq.pop();
        cout << current.name << "-->";

        if(current.name == goal) {
            cout << "Goal Node found with total cost: " << current.gCost << endl;
            return;
        }

        for(auto [neigh, edgeCost] : adj[current.name]) {
            int newG = current.gCost + edgeCost;
            int newF = newG + h[neigh];

            if(newG < gCost[neigh]) {
                gCost[neigh] = newG;
                pq.push({neigh, newF, newG});
            }
        }
    }

    cout << "Goal Not found!" << endl;
}

int main() {
    map<char, vector<pair<char,int>>> adj;
    adj['A'].push_back({'B', 1});
    adj['A'].push_back({'C', 4});
    adj['B'].push_back({'D', 2});
    adj['C'].push_back({'D', 1});
    adj['D'].push_back({'E', 3});
    adj['E'];

    // Heuristic values (straight-line estimate to goal E)
    map<char,int> h;
    h['A'] = 5; h['B'] = 4; h['C'] = 3; h['D'] = 2; h['E'] = 0;

    char start = 'A';
    char goal = 'E';

    aStar(adj, h, start, goal);
}
