#include <iostream>
#include <iomanip>
#include <unordered_map>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <thread>
#include <conio.h>
#include <windows.h>
#include <fstream>

enum class Cell {
    Filled,
    Empty
};

using Tetra = std::vector<std::vector<Cell>>;

const int max_x = 9;
const int max_y = 14;
const auto tick = std::chrono::milliseconds(50);
const std::unordered_map<char, Tetra> sharps ={
        {'o', {{Cell::Filled, Cell::Filled}, 
               {Cell::Filled, Cell::Filled}}
        },
        {'O', {{Cell::Filled, Cell::Filled, Cell::Filled},
               {Cell::Filled, Cell::Filled, Cell::Filled},
               {Cell::Filled, Cell::Filled, Cell::Filled}}
        },
        {'t', {{Cell::Filled, Cell::Filled, Cell::Filled}, 
               {Cell::Empty, Cell::Filled, Cell::Empty}}
        },
        {'T', {{Cell::Filled, Cell::Filled, Cell::Filled}, 
               {Cell::Empty, Cell::Filled, Cell::Empty},
               {Cell::Empty, Cell::Filled, Cell::Empty}}
        },
        {'L', {{Cell::Filled, Cell::Empty}, 
               {Cell::Filled, Cell::Empty},
               {Cell::Filled, Cell::Filled}}
        },
        {'Z', {{Cell::Filled, Cell::Filled, Cell::Empty}, 
               {Cell::Empty, Cell::Filled, Cell::Filled}}
        },
        {'S', {{Cell::Empty, Cell::Filled, Cell::Filled}, 
               {Cell::Filled, Cell::Filled, Cell::Empty}}
        },
        {'i', {{Cell::Filled, Cell::Filled, Cell::Filled, Cell::Filled}}
        },
        {'I', {{Cell::Filled, Cell::Filled, Cell::Filled, Cell::Filled, Cell::Filled}}
        },
        {'J', {{Cell::Empty, Cell::Filled}, 
               {Cell::Empty, Cell::Filled},
               {Cell::Filled, Cell::Filled}}
        },
        {'l', {{Cell::Empty, Cell::Filled},
               {Cell::Filled, Cell::Filled}}
        },
        {'1', {{Cell::Filled, Cell::Empty}, 
               {Cell::Filled, Cell::Filled}}
        }
    };

std::string cellToChar(Cell element){
    return element == Cell::Empty ? "." : "[]";
}

void HideCursor() {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;

    GetConsoleCursorInfo(console, &cursorInfo);
    cursorInfo.bVisible = FALSE;

    SetConsoleCursorInfo(console, &cursorInfo);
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
        std::ifstream in("record.txt");
        if (in.is_open()){
            in >> max_score_;
        }
        GenerateNextSharp();
        current_sharp_ = next_sharp_;
        GenerateNextSharp();
        SetStart();
        HideCursor();
    }

    bool IsGameOver() const {
    return game_over_;
    }

    void RotateCurrentSharp(){
        const Sharp old = current_sharp_;
        current_sharp_.Rotate();
        if (!CanMove(0, 0)){
            current_sharp_ = old;
        }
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
        static const std::vector<char> shape_types{'o', 't', 'L', 'Z', 'I', 'S', '1', 'i', 'J', 'O', 'T', 'l'};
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
        score_ += sharp_matrix.size() * sharp_matrix[0].size() * 10;
        ClearLines();
        current_sharp_ = next_sharp_;
        max_score_ = max(max_score_, score_);
        GenerateNextSharp();
        SetStart();
    }

    void ClearLines(){
        for (int y = ground_.size()-1; y >= 0; --y){
            if (!IsLineFull(y)){
                continue;
            }
            ground_.erase(ground_.begin() + y);
            ground_.insert(ground_.begin(), std::vector<Cell>(max_x, Cell::Empty));
            score_ += current_sharp_.GetShape()[0].size() * 10;
            ++y;
            ++count_to_difficult_up_;
            if (count_to_difficult_up_ >= 5){
                count_to_difficult_up_ -= 5;
                ++difficult_;
                fall_accumulator_size_ -= 0.2;
            }
        }
    }

    bool IsLineFull(int y) const{
        for (int x = 0; x < ground_[0].size(); ++x){
            if(ground_[y][x] == Cell::Empty){
                return false;
            }
        }
        return true;
    }

    void Update(double deltaSeconds){
        fall_accumulator_ += deltaSeconds;
        if (fall_accumulator_ >= fall_accumulator_size_){
            MoveBottom();
            fall_accumulator_ -= fall_accumulator_size_;
        }
    }

    void Input(int key){
        switch (key){
            case 72: RotateCurrentSharp(); break;
            case 80: MoveBottom(); break;
            case 77: MoveRight(); break;
            case 75: MoveLeft(); break;
            default: break;
        } 
    }

    void ClearConsole() const {
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD position = {0, 0};
        SetConsoleCursorPosition(console, position);
    }

    void PrintNextSharp() const {
        const Tetra& sharp_matrix = next_sharp_.GetShape();
        for (int y = 0; y < 3; ++y) {
            for (int x = 0; x < 5; ++x) {
                if (y < sharp_matrix.size() && x < sharp_matrix[y].size()) {
                std::cout << std::left << std::setw(2)
                          << cellToChar(sharp_matrix[y][x]);
                }
                else {
                    std::cout << std::left << std::setw(2) << cellToChar(Cell::Empty);
                }
            }
            std::cout << "\n";
        }
    }

    void Print() const {
        ClearConsole();
        const Tetra& sharp_matrix = current_sharp_.GetShape();
        for (int y = 0; y < ground_.size(); ++y) {
            for (int x = 0; x < ground_[0].size(); ++x) {
                bool inside = y >= current_y_ && y < current_y_ + sharp_matrix.size() && x >= current_x_ && x < current_x_ + sharp_matrix[0].size();
                int s_x = x - current_x_;
                int s_y = y - current_y_;
                if (inside && sharp_matrix[s_y][s_x] == Cell::Filled){
                    std::cout << std::left << std::setw(2) << cellToChar(sharp_matrix[s_y][s_x]);
                } else{
                    std::cout << std::left << std::setw(2) << cellToChar(ground_[y][x]);
                }
            }
            std::cout << "\n";
        }
        std::cout << "\nСчёт: " << score_ << " Сложность: "<< difficult_ << "\nСледующий:\n";
        PrintNextSharp();
    }

    int GetScore() const{
        return score_;
    }

    int GetMaxScore() const{
        return max_score_;
    }
private:
    Tetra ground_ = Tetra(max_y, std::vector<Cell>(max_x, Cell::Empty));
    Sharp current_sharp_;
    Sharp next_sharp_;
    bool game_over_ = false;
    int current_x_ = 2;
    int current_y_ = 0;
    std::mt19937 rng_{std::random_device{}()};
    std::uniform_int_distribution<int> dist_{0, 11};
    double fall_accumulator_ = 0.0;
    double fall_accumulator_size_ = 1.0;
    int score_ = 0;
    int max_score_ = 0;
    int difficult_ = 1;
    int count_to_difficult_up_ = 0;
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    while (true){
        Tetris game;
        auto last_fall = std::chrono::steady_clock::now();
        while(!game.IsGameOver()){
            auto now = std::chrono::steady_clock::now();
            double delta_seconds = std::chrono::duration<double>(now - last_fall).count();
            last_fall = now;
            game.Update(delta_seconds);
            if(kbhit()){
                int key = _getch();
                game.Input(key == 0 || key == 224 ? _getch() : key);
            }
            game.Print();

            std::this_thread::sleep_for(tick);
        }
        std::cout << "Игра окончена. Счёт: " << game.GetScore() << " Лучший счёт: " << game.GetMaxScore() << " Начать снова? y/n\n";
        char ans;
        std::cin >> ans;
        if(ans != 'y' && ans != 'Y'){
            std::ofstream out("record.txt");
            out << game.GetMaxScore();
            break;
        }
        std::cout << "\x1B[2J\x1B[H";
        std::cout.flush();
    }
}