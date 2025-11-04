#include<bits/stdc++.h>
using namespace std;
void bfs(char node, map<char,vector<char>>&adj, map<char, bool>&visited)
{

   queue<char>q;
   visited[node]=true;
   q.push(node);

   while(!q.empty())
   {
       char nd=q.front();
       q.pop();
       cout<<nd<<"-->";

       for(char neighbour:adj[nd])
       {
           if(!visited[neighbour])
           {
               visited[neighbour]=true;
               q.push(neighbour);
           }
       }
   }
}
int main()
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

    bfs('A',adj,visited);
}
