#include<bits/stdc++.h>
using namespace std;

bool dls(char start, map<char,vector<char>>&adj, map<char,bool>&visited, int depth, int limit, char goal)
{
    visited[start]=true;
    cout<<start<<"-->";


    if(start==goal)
        return true;
    if(depth==limit)
        return false;

    for(char neighbour: adj[start])
    {
        if(!visited[neighbour])
        {
            if(dls(neighbour,adj,visited,depth+1,limit,goal))
            {
                return true;
            }
        }
    }
    return false;
}

void ids(char start, map<char,vector<char>>&adj,char goal, int maxdepth)
{
    for(int limit=0;limit<=maxdepth;limit++)
    {
        map<char,bool>visited;
        if(dls(start,adj,visited,0,limit,goal))
        {
            cout<<"Goal Node Found at "<<limit<<endl;
            return;
        }

        cout<<"Goal not found at limit : "<<limit<<endl;
    }

    cout<<"Goal not found"<<endl;
}
int main()
{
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

    char start='A';
    char goal='E';

    int maxdepth=3;

    ids(start, adj,goal,maxdepth);
}
