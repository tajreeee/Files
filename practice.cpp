#include<bits/stdc++.h>
using namespace std;

bool isSafe(char color, char node, map<char,vector<char>>&adj, map<char,char>&assignment)
{
    for(auto neighbour: adj[node])
    {
        if(assignment[neighbour]==color)
            return false;
    }
    return true;
}
bool solvecsp(map<char,vector<char>>&adj, map<char,char>&assignment, vector<char>&nodes, vector<char>&colors, int index)
{
    if(index==nodes.size())
        return true;

    char node= nodes[index];

    for(auto color:colors)
    {
        if(isSafe(color,node,adj,assignment))
        {
            assignment[node]=color;
            if(solvecsp(adj,assignment,nodes,colors,index+1))
            {
                return true;
                assignment[node]='\0';
            }
        }
    }
    return false;
}
int main()
{
    map<char,vector<char>>adj;
    adj['A']={'B','C'};
    adj['B']={'A','C'};
    adj['C']={'A','B'};

    map<char,char>assignment;
    vector<char>nodes={'A','B','C'};
    vector<char>colors={'R','G','B'};

    if(solvecsp(adj,assignment,nodes,colors,0))
    {
        for(auto node: nodes)
        {
            cout<<node<<"-->"<<assignment[node]<<endl;
        }
    }
    else
        cout<<"Not found"<<endl;

}
