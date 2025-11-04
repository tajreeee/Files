#include<bits/stdc++.h>
using namespace std;



void dfs(char node, map<char,vector<char>>&adj, map<char,bool>&visited)
{
    visited[node]=true;
    cout<<node<<"-->";

    for(char neighbours:adj[node])
    {
        if(!visited[neighbours])
        {
            dfs(neighbours,adj, visited);
        }
    }
}

int32_t main()
{
    int edges=5;

    map<char,vector<char>>adj;
    adj['B'].push_back('C');
    adj['C'].push_back('B');
    adj['B'].push_back('A');
    adj['A'].push_back('B');
    adj['A'].push_back('C');
    adj['C'].push_back('A');
    adj['C'].push_back('D');
    adj['D'].push_back('C');
    adj['C'].push_back('E');
    adj['E'].push_back('C');

    map<char,bool>visited;

    dfs('A',adj,visited);

}
