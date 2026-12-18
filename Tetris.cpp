#include <iostream>
#include <iomanip>
#include <unordered_map>
#include <vector>
#include <string>

enum class Cell {
    Filled,
    Empty
};

const int max_x = 7;
const int max_y = 13;
const std::unordered_map<char, std::vector<std::vector<Cell>>> sharps ={
        {'O', {{Cell::Filled, Cell::Filled}, 
               {Cell::Filled, Cell::Filled}}
        },
        {'T', {{Cell::Filled, Cell::Filled, Cell::Filled}, 
               {Cell::Empty, Cell::Filled, Cell::Empty}}
        },
        {'L', {{Cell::Filled, Cell::Empty}, 
               {Cell::Filled, Cell::Empty},
               {Cell::Filled, Cell::Filled}}
        },
        {'Z', {{Cell::Filled, Cell::Filled, Cell::Empty}, 
               {Cell::Empty, Cell::Filled, Cell::Empty},
               {Cell::Empty, Cell::Filled, Cell::Filled}}
        },
        {'S', {{Cell::Empty, Cell::Filled, Cell::Filled}, 
               {Cell::Empty, Cell::Filled, Cell::Empty},
               {Cell::Filled, Cell::Filled, Cell::Empty}}
        },
        {'I', {{Cell::Filled, Cell::Filled, Cell::Filled, Cell::Filled}}
        },
        {'J', {{Cell::Empty, Cell::Filled}, 
               {Cell::Empty, Cell::Filled},
               {Cell::Filled, Cell::Filled}}
        },
    };

std::string cellToChar(Cell element){
    return element == Cell::Empty ? "." : "[]";
}


class Sharp {
    public:
        void SetShape(char type){
            shape = sharps.at(type);
        }

        const std::vector<std::vector<Cell>>& GetShape() const{
            return shape;
        }

    private:
        std::vector<std::vector<Cell>> shape;
};

class Tetris {
    public:

    Tetris(){
        current_sharp_.SetShape('T');
        next_sharp_.SetShape('O');
    }

    void Print() const {
        for (const auto& line : ground_) {
            for (const auto& elem : line) {
                std::cout << std::left << std::setw(2) << cellToChar(elem);
            }
            std::cout << std::endl;
        }
    }

    void LockCurrentShape(){
        const std::vector<std::vector<Cell>>& sharp_matrix = current_sharp_.GetShape();
        for(int s_y = 0; s_y < sharp_matrix.size(); ++s_y){
            for(int s_x = 0; s_x < sharp_matrix[s_y].size(); ++s_x){

                int x = current_x_ + s_x;
                int y = current_y_ + s_y;
                
                if(sharp_matrix[s_y][s_x] == Cell::Filled){
                    ground_[y][x] = sharp_matrix[s_y][s_x];
                }
            }
        }
    }

private:
    std::vector<std::vector<Cell>> ground_ =
        std::vector<std::vector<Cell>>(
            max_y,
            std::vector<Cell>(max_x, Cell::Empty)
        );

    Sharp current_sharp_;
    Sharp next_sharp_;
    int current_x_ = 2;
    int current_y_ = 0;
};

int main() {
    Tetris game;
    game.Print();
}