#pragma once

#include "log.hpp"
#include "utils.hpp"

const int SCR_X = 1920;
const int SCR_Y = 1080;

struct Piece {
    char black;
    enum {
        Null,
        Pawn,
        Bishop,
        Knight,
        Rook,
        King,
        Queen,
    } type;
};

struct uVec2 {
    unsigned int x = 0,y = 0;
    uVec2() {}
    uVec2(unsigned int x, unsigned int y);
}

class Table {
    public:
    Piece grid[64];
    Table() {}
    Piece& at(unsigned int x, unsigned int y);
    void sendTo(unsigned int x, unsigned int y);
};

extern unsigned int blank_img;

const int PIECE_N = 6;
extern unsigned int piece_img[PIECE_N * 2];
extern Table table;

extern glm::vec3 axis[3];
extern Log logger;
extern Utils utils;
