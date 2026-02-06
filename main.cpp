#include<iostream>
#include<vector>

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

        //getter method(const ssince a const object can only call a const method)
        const std::vector<int>& getBoard() const{
            return board;
        }
}