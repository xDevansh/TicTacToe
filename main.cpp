#include<iostream>
#include<vector>
#include<string>
#include<algorithm>
#include<limits>

class TicTacToe
{
    private:
        std::vector<int> board;
        int currentPlayer; //1 is always X, -1 is always 0
        int aiPlayer; //tracks which side AI is on

        //The brain(return +10 is X wins, -10 if O wins)
        int minmax(int depth, bool isMaximizing)
        {
            //1.base case: check whether X or O win(terminal cases)
            int score=checkWin();
            if(score==10)
                return 10-depth; //'x-depth' allows for sooner wins to be better
            if(score==-10)
                return -10+depth; //lose later is better
            if(isFull())
                return 0; //draw
            
            //2.recursive part
            if(isMaximizing) //ai simulating X's turn
            {
                int bestScore=-1000; //very small number(negative infinity)
                for(int i=0;i<9;i++)
                {
                    if (board[i]==0)
                    {
                        board[i]=1; 
                        //recurse: call minmax for human (false)
                        int currentScore=minmax(depth+1,false);
                        board[i]=0; //undo state
                        bestScore= std::max(bestScore,currentScore);
                    }
                }
                return bestScore;
            }
            else //AI simulating O's turn
            {
                int bestScore=1000; //positive infinity
                for(int i=0;i<9;i++)
                {
                    if(board[i]==0)
                    {
                        board[i]=-1; //human is -1
                        //recurse: call minmax for ai (true)
                        int currentScore = minmax(depth+1,true);
                        board[i]=0; //undo
                        bestScore=std::min(bestScore, currentScore);
                    }
                }
                return bestScore;
            }

        }


    public:
        TicTacToe(char humanChoice)
        {
            board = std::vector<int>(9,0);
            currentPlayer=1; //X(1) akways go first by rule

            if(humanChoice=='X' || humanChoice =='x')
            {
                aiPlayer=-1; //ai is O
            }
            else
            {
                aiPlayer=1; //ai is X
            }
        }

        //public driver
        int getBestMove()
        {
            int bestScore; //very low start
            if(aiPlayer==1)
                bestScore=-10000; //X wants Max
            else
                bestScore=10000;    //O wants Min

            int moveIndex=-1;    //if no move found , stays -1(error)

            //looping through all spots to find best start for AI
            for(int i=0;i<9;i++)
            {
                if(board[i]==0)
                {

                    //1.make the hypothetical move
                    board[i]=aiPlayer; //make move as ai
                    
                    // if ai just played X (1), next is O (Minimizing is false)
                    // if ai just played O (-1), next is X (Maximizing is true)
                    bool nextIsMaximizing = (aiPlayer == -1);


                    //2.ask how goo dis this decision
                    //we call minmax with depth 0, 
                    int score=minmax(0,nextIsMaximizing);

                    //3. undo the move
                    board[i]=0;

                    //4.update score based on who ai is
                    if(aiPlayer==1)
                    {
                        // X wants highest score
                        if(score>bestScore)
                        {
                            bestScore=score;
                            moveIndex=i; //Remeber the index after finding the current best score
                        }
                    }
                    else
                    {
                        //O wants lowest score
                        if(score<bestScore)
                        {
                            bestScore=score;
                            moveIndex=i;
                        }
                    }
                    
                    
                }
            }
            return moveIndex; //return the speicifc square(0-8)

        }
        bool makeMove(int index)
        {
            if(index<0 || index>=9 || board.at(index)!=0)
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
                    return 10;   //X wins
                if(sum==-3)
                    return -10;   //0 wins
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

        //allow main() to see whose turn it is
        int getCurrentPlayer() const
        {
            return currentPlayer;
        }

        //helper to let main() know if its AI's turn
        bool isAITurn() const
        {
            return currentPlayer==aiPlayer;
        }

};

int main()
{
    char choice;
    std::cout<<"=== Tic Tac Toe AI Engine ===\n";
    std::cout<<"Do you want to be X (Go First) or O (Go Second)? (X/O): ";
    std::cin>> choice;

    //initialize game with user choice
    TicTacToe game(choice);

    int moveIndex;
    while(true)
    {
        game.printBoard();

        //1.check game over condition
        int winner = game.checkWin();
        if(winner ==10)
        {
            std::cout<<"X Wins!\n";
            break;
        }
        if(winner==-10)
        {
            std::cout<<"O Wins!\n";
            break;
        }
        if(game.isFull())
        {
            std::cout<<"It's a Draw!\n";
            break;
        }

        //2. decide whose turn it is
        if(game.isAITurn())
        {
            std::cout<<"AI is thinking...\n";
            moveIndex=game.getBestMove();
        }
        else
        {
            std::cout<<"Your Turn: ";
            std::cin>>moveIndex;
        }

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

