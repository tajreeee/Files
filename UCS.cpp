#include<bits/stdc++.h>
using namespace std;
void ucs(map<char,vector<pair<char,int>>>&adj, char start, char goal)
{
    priority_queue<pair<int,char>,vector<pair<int,char>>, greater<pair<int,char>>>pq;

    map<char,int>cost;
    for(auto &x : adj)
    {
        cost[x.first]=INT_MAX;
    }
    cost[start]=0;
    pq.push({0,start});
    while(!pq.empty())
    {
        auto[currCost,node]=pq.top();
        pq.pop();

        cout<<node<<"-->";

        if(node==goal)
        {
            cout<<"Goal Node found with cost : "<<currCost<<endl;
            return;

        }
        for(auto [neigh,edgecost] : adj[node])
        {
            int newCost=currCost+edgecost;

            if(newCost<cost[neigh])
            {
                cost[neigh]=newCost;
                pq.push({newCost,neigh});
            }
        }
    }
    cout<<"Goal Not found!"<<endl;
}

int main()
{
    map<char,vector<pair<char,int>>>adj;
    adj['A'].push_back({'B', 1});
    adj['A'].push_back({'C', 4});
    adj['B'].push_back({'D', 2});
    adj['C'].push_back({'D', 1});
    adj['D'].push_back({'E', 3});
    adj['E'];
    char start='A';
    char goal='E';

    ucs(adj,start,goal);

}
