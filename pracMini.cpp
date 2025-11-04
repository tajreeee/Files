#include<bits/stdc++.h>
using namespace std;
char player = 'O', ai='X';

bool MoveLeft(vector<vector<char>>&board)
{
    for(int row=0;row<3;row++)
    {
        for(int col=0;col<row;col++)
        {
            if(board[row][col]=='_')
            {
                return true;
            }
        }
    }
    return false;
}

void printBoard(vector<vector<char>>&board)
{
    cout<<endl;
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            cout<<board[i][j]<<" ";
        }
        cout<<endl;
    }
    cout<<endl;
}

int evaluate(vector<vector<char>>&board)
{
    for(int row=0;row<3;row++)
    {
        if(board[row][0]== board[row][1] && board[row][1]==board[row][2])
        {
            if(board[row][0]==player)
            {
                return -10;
            }
            else if(board[row][0]==ai)
            {
                return -10;
            }
        }
    }

    for(int col=0;col<3;col++)
    {
        if(board[0][col]==board[1][col] && board[1][col]==board[0][col])
        {
            if(board[0][col]==player)
            {
                return-10;
            }
            else if(board[0][col]==ai)
            {
                return +10;
            }
        }
    }

    if(board[0][0]==board[1][1] && board[1][1]==board[2][2])
    {
        if(board[0][0]==player)
        {
            return -10;
        }
        else if(board[0][0]==ai)
        {
            return +10;
        }
    }

    if(board[0][2]==board[1][1] && board[1][1]==board[3][0])
    {
        if(board[0][2]==player)
        {
            return -10;
        }
        else if(board[0][2]==ai)
        {
            return +10;
        }
    }

    return 0;
}

int minimax(vector<vector<char>>&board, int depth, bool isMax)
{
    int score = evaluate(board);

    if(score==+10)
    {
        return score-depth;;
    }
    if(score==-10)
    {
        return score+depth;
    }

    if(!MoveLeft(board))
    {
        return 0;
    }


    if(isMax)
    {
        int best=-1000;

        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                if(board[i][j]=='_')
                {
                    board[i][j]=ai;
                    best=max(best,minimax(board,depth+1,!isMax));
                    board[i][j]='_';
                }
            }
        }

        return best;
    }
    else
    {
        int best=1000;
        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                if(board[i][j]=='_')
                {
                    board[i][j]=player;
                    best=min(best,minimax(board,depth+1,!isMax));
                    board[i][j]='_';
                }
            }
        }

        return best;

    }


}

pair<int,int>findBestMove(vector<vector<char>>&board)
{
    int bestVal=-1000;

    pair<int,int>bestMove={-1,-1};

    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(board[i][j]=='_')
            {
                board[i][j]=ai;
                int moveval=minimax(board,0,false);
                board[i][j]='_';

                if(moveval>bestVal)
                {
                    bestMove={i,j};
                    bestVal=moveval;
                }
            }
        }
    }

    return bestMove;
}

bool checkWin(vector<vector<char>>&board, char ch)
{
    return evaluate(board)== (ai==ch?10:-10);
}
int main()
{
    vector<vector<char>>board(3,vector<char>(3,'_'));
    cout<<"O is for human and X is for AI"<<endl;

    printBoard(board);

    while(true)
    {
        int x,y;
        cout<<"Enter the move for human [1-3]"<<endl;
        cin>>x>>y;
        x--,y--;
        if(x>=3 || x<0 || y>=3 || y<0 || board[x][y]!='_')
        {
            cout<<"Invalid Move, Please Try again"<<endl;
            continue;
        }
        board[x][y]=player;
        printBoard(board);
        if(checkWin(board,player))
        {
            cout<<"Player wins"<<endl;
            break;
        }
        if(!MoveLeft(board))
        {
            cout<<"Its a draw"<<endl;
            break;
        }

        pair<int,int>bestmove=findBestMove(board);

        board[bestmove.first][bestmove.second]=ai;
        printBoard(board);
        if(checkWin(board,ai))
        {
            cout<<"AI Wins"<<endl;
            break;
        }
        if(!MoveLeft(board))
        {
            cout<<"It's a draw"<<endl;
            break;
        }

    }

}
