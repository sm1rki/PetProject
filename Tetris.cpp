#include <iostream>
#include <iomanip>
#include <unordered_map>
#include <vector>
#include <string>
#include <random>
#include <chrono>

enum class Cell {
    Filled,
    Empty
};

using Tetra = std::vector<std::vector<Cell>>;

const int max_x = 7;
const int max_y = 13;
const std::unordered_map<char, Tetra> sharps ={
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

        const Tetra& GetShape() const{
            return shape;
        }

        void Rotate(){
            int rows = shape.size();
            int cols = shape[0].size();
            
            Tetra rotated = Tetra(cols, std::vector<Cell>(rows, Cell::Empty));
            for(int x = 0; x < rows; ++x){
                for(int y = 0; y < cols; ++y){
                    rotated[y][rows-x-1] = shape[x][y];
                }
            }
            shape = rotated;
        }

    private:
        Tetra shape;
};

class Tetris {
    public:

    Tetris(){
        GenerateNextSharp();
        current_sharp_ = next_sharp_;
        GenerateNextSharp();
        SetStart();
    }

    void SetStart(){
        current_x_ = 2;
        current_y_ = 0;
        if(!CanMove(0, 0)){
            game_over_ = true;
            return;
        }
    }

    void GenerateNextSharp(){
        static const std::vector<char> shape_types{'O', 'T', 'L', 'Z', 'S', 'I', 'J'};
        next_sharp_.SetShape(shape_types[dist_(rng_)]);
    }

    bool CanMove(int dx, int dy) const{
        const Tetra& shape = current_sharp_.GetShape();
        int move_x = current_x_ + dx;
        int move_y = current_y_ + dy;
        if (move_x < 0 || move_x + shape[0].size() > max_x){
            return false;
        }
        if (move_y + shape.size() > ground_.size()){
            return false;
        }
        for(int s_y = 0; s_y < shape.size(); ++s_y){
            for(int s_x = 0; s_x < shape[s_y].size(); ++s_x){

                int x = move_x + s_x;
                int y = move_y + s_y;
                
                if(shape[s_y][s_x] == Cell::Empty){
                    continue;
                }
                if(ground_[y][x] == Cell::Filled){
                    return false;
                }
            }
        }
        return true;
    }

    void MoveBottom(){
        if (CanMove(0, 1)){
            ++current_y_;
        } else{
            LockCurrentShape();
        }
    }

    void MoveLeft(){
        if(CanMove(-1, 0)){
            --current_x_;//
        }
    }
    void MoveRight(){
        if(CanMove(1, 0)){
            ++current_x_;
        }
    }

    void LockCurrentShape(){
        const Tetra& sharp_matrix = current_sharp_.GetShape();
        for(int s_y = 0; s_y < sharp_matrix.size(); ++s_y){
            for(int s_x = 0; s_x < sharp_matrix[s_y].size(); ++s_x){

                int x = current_x_ + s_x;
                int y = current_y_ + s_y;
                
                if(sharp_matrix[s_y][s_x] == Cell::Filled){
                    ground_[y][x] = sharp_matrix[s_y][s_x];
                }
            }
        }
        current_sharp_ = next_sharp_;
        GenerateNextSharp();
        SetStart();
        if(game_over_){
               
        }
    }

    void Print() const {
        for (const auto& line : ground_) {
            for (const auto& elem : line) {
                std::cout << std::left << std::setw(2) << cellToChar(elem);
            }
            std::cout << std::endl;
        }
    }

private:
    Tetra ground_ = Tetra(max_y, std::vector<Cell>(max_x, Cell::Empty));
    Sharp current_sharp_;
    Sharp next_sharp_;
    bool game_over_ = false;
    int current_x_ = 2;
    int current_y_ = 0;
    std::mt19937 rng_{std::random_device{}()};
    std::uniform_int_distribution<int> dist_{0, 6};
};

int main() {
    Tetris game;
    game.Print();
}