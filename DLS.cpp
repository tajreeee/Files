#include<bits/stdc++.h>
using namespace std;

void dls(char node,map<char,vector<char>>&adj,map<char,bool>&visited,int depth,int limit)
{
    visited[node]=true;
    cout<<node<<"-->";

    if(limit==depth)
    {
        cout<<"OOPS"<<endl;
        return;
    }

    for(int neighbour: adj[node])
    {
        if(!visited[neighbour])
        {
            dls(neighbour,adj,visited,depth+1,limit);
        }
    }
}

int main()

{
    int edges;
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
    int limit=2;
    dls('A',adj,visited,0,limit);


}
