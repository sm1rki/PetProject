#include <iostream>
#include <iomanip>
#include <unordered_map>
#include <vector>
#include <string>

enum class Cell {
    Fille,
    Empty
};

const int max_x = 7;
const int max_y = 13;
const std::unordered_map<char, std::vector<std::vector<Cell>>> sharps ={
        {'O', {{Cell::Fille, Cell::Fille}, 
               {Cell::Fille, Cell::Fille}}
        },
        {'T', {{Cell::Fille, Cell::Fille, Cell::Fille}, 
               {Cell::Empty, Cell::Fille, Cell::Empty}}
        },
        {'L', {{Cell::Fille, Cell::Empty}, 
               {Cell::Fille, Cell::Empty},
               {Cell::Fille, Cell::Fille}}
        },
        {'Z', {{Cell::Fille, Cell::Fille, Cell::Empty}, 
               {Cell::Empty, Cell::Fille, Cell::Empty},
               {Cell::Empty, Cell::Fille, Cell::Fille}}
        },
        {'S', {{Cell::Empty, Cell::Fille, Cell::Fille}, 
               {Cell::Empty, Cell::Fille, Cell::Empty},
               {Cell::Fille, Cell::Fille, Cell::Empty}}
        },
        {'I', {{Cell::Fille, Cell::Fille, Cell::Fille, Cell::Fille}}
        },
        {'J', {{Cell::Empty, Cell::Fille}, 
               {Cell::Empty, Cell::Fille},
               {Cell::Fille, Cell::Fille}}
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

        void PrintShape() const{
            for (const auto& line : shape) {
                for (const auto& elem : line) {
                    std::cout << std::left << std::setw(2) << cellToChar(elem);
                }
                std::cout << std::endl;
            }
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
        current_sharp_.PrintShape();
    }

private:
    std::vector<std::vector<Cell>> ground_ =
        std::vector<std::vector<Cell>>(
            max_y,
            std::vector<Cell>(max_x, Cell::Empty)
        );

    Sharp current_sharp_;
    Sharp next_sharp_;
};

int main() {
    Tetris game;
    game.Print();
}