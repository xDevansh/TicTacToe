#include<iostream>
#include<vector>
#include<string>

class TicTacToe
{
    private:
        std::vector<int> board;
        int currentPlayer;

    public:
        TicTacToe()
        {
            board = std::vector<int>(9,0);
            currentPlayer=1;
        }

        bool makeMove(int index)
        {
            if(index<0 || index>9 || board.at(index)!=0)
            {
                return false;
            }

            //update board
            board.at(index)= currentPlayer;

            //switch turns
            currentPlayer= -currentPlayer;
            return true;
        }

        void printBoard() const {
            std::cout<<"---------------\n";
            for(int i=0;i<9;i++)
            {
                //logic to symbol
                char symbol=' ';
                if(board[i]==1)
                    symbol = 'X';
                else if(board[i]==-1)
                    symbol = 'O';
                else 
                    symbol = std::to_string(i)[0]; //works by picking firsst index value of string(compatible with char)
                
                //print cell
                std::cout<<"| "<<symbol<<" ";

                //handle row ending
                if((i+1)%3==0)
                {
                    std::cout<<"|\n";
                    std::cout<<"---------------\n";
                }
            }
        }

        int checkWin() const
        {
            //hardcoded winning combination indexes
            const int winPatterns[8][3] = {
                {0,1,2},{3,4,5},{6,7,8}, //rows
                {0,3,6},{1,4,7},{2,5,8},
                {0,4,8},{2,4,6}
            };

            for(int i=0;i<8;i++)
            {
                int sum = board[winPatterns[i][0]]+
                          board[winPatterns[i][1]]+
                          board[winPatterns[i][2]];

                if (sum==3)
                    return 1;   //X wins
                if(sum==-3)
                    return -1;   //0 wins
            }
            return 0; //No winner yet
        }

        //checking if board is full(draw)
        bool isFull() const
        {
            for(int val: board)
            {
                if(val==0)
                    return false; //found an empty spot
            }
            return true; //no empty spot left
        }

        //getter method(const ssince a const object can only call a const method)
        const std::vector<int>& getBoard() const{
            return board;
        }
};

int main()
{
    TicTacToe game;
    int moveIndex;

    std::cout<<"=== Tic Tac Toe AI Engine ===\n";

    while(true)
    {
        game.printBoard();

        //1.check game over condition
        int winner = game.checkWin();
        if(winner ==1)
        {
            std::cout<<"Player X Wins!\n";
            break;
        }
        if(winner==-1)
        {
            std::cout<<"Player O Wins!\n";
            break;
        }
        if(game.isFull())
        {
            std::cout<<"It's a Draw!\n";
            break;
        }

        //2. get input
        std::cout<<"Enter move (0-8): ";
        std::cin>>moveIndex;

        //3.execute move
        //we check if move is valid , with bool return value
        if(!game.makeMove(moveIndex))
        {
            std::cout<<"Invalid Move! Try again.\n";
            ///continue till valid move from same player
        }

        std::cout<<"\n\n";

    }
    return 0;
}

