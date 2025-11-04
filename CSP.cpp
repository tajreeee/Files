#include<bits/stdc++.h>
using namespace std;

bool issafe(char node, char color,map<char,vector<char>>&adj, map<char,char>&assignment)
{
    for(char neighbour: adj[node])
    {
        if(assignment[neighbour]==color)
            return false;
    }
    return true;
}
bool solvecsp(map<char,vector<char>>&adj, map<char,char>&assignment, vector<char>&colors, vector<char>&nodes,int index)
{
    if(index==nodes.size())
        return true;
    char node= nodes[index];

    for(char color: colors)
    {
        if(issafe(node,color,adj,assignment))
        {
            assignment[node]=color;
            if(solvecsp(adj,assignment,colors,nodes,index+1))
                return true;
            assignment[node]='\0';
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

    if(solvecsp(adj,assignment,colors,nodes,0)){
        cout<<"Solved"<<endl;
        for(char node:nodes)
        {
            cout<<node<<"-->"<<assignment[node]<<endl;
        }
    }
    else
        cout<<"OOPS! I am sorry"<<endl;
}
