#include <bits/stdc++.h>
using namespace std;

struct Node {
    vector<vector<int>> board; // 3x3 puzzle state
    int gCost; // Cost from start node
    int hCost; // Heuristic cost
    int fCost; // g + h
    Node* parent; // to reconstruct path

    bool operator>(const Node &other) const {
        return fCost > other.fCost;
    }
};

// Goal state
vector<vector<int>> goal = {{1,2,3},{4,5,6},{7,8,0}};

// Heuristic: number of misplaced tiles
int heuristic(vector<vector<int>>& board) {
    int count = 0;
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(board[i][j] != 0 && board[i][j] != goal[i][j])
                count++;
        }
    }
    return count;
}

// Check if board is solved
bool isGoal(vector<vector<int>>& board) {
    return board == goal;
}

// Generate possible moves
vector<Node> getNeighbors(Node current) {
    vector<Node> neighbors;
    int dx[] = {0,0,1,-1};
    int dy[] = {1,-1,0,0};
    int x,y;
    // Find empty tile
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(current.board[i][j]==0) { x=i; y=j; }

    for(int i=0;i<4;i++){
        int nx = x+dx[i];
        int ny = y+dy[i];
        if(nx>=0 && nx<3 && ny>=0 && ny<3){
            Node neighbor = current;
            swap(neighbor.board[x][y], neighbor.board[nx][ny]);
            neighbor.gCost = current.gCost + 1;
            neighbor.hCost = heuristic(neighbor.board);
            neighbor.fCost = neighbor.gCost + neighbor.hCost;
            neighbor.parent = new Node(current);
            neighbors.push_back(neighbor);
        }
    }
    return neighbors;
}

// Reconstruct path from goal
void printPath(Node* node) {
    if(node == nullptr) return;
    printPath(node->parent);
    cout << "Step:\n";
    for(auto &row: node->board){
        for(int val: row) cout << val << " ";
        cout << endl;
    }
    cout << endl;
}

// A* search
void aStar(vector<vector<int>> start) {
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    set<vector<vector<int>>> visited;

    Node startNode = {start, 0, heuristic(start), heuristic(start), nullptr};
    pq.push(startNode);

    while(!pq.empty()){
        Node current = pq.top();
        pq.pop();

        if(isGoal(current.board)){
            cout << "Goal reached!\n";
            printPath(&current);
            return;
        }

        visited.insert(current.board);

        for(Node neighbor: getNeighbors(current)){
            if(visited.find(neighbor.board) == visited.end()){
                pq.push(neighbor);
            }
        }
    }
    cout << "No solution found\n";
}

int main() {
    vector<vector<int>> start = {
        {1, 2, 3},
        {4, 0, 6},
        {7, 5, 8}
    };

    aStar(start);
}

