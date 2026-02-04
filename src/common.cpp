#include "common.hpp"
#include "log.hpp"
#include "utils.hpp"


uVec2::uVec2(unsigned int x, unsigned int y) {
    this->x = x;
    this->y = y;
}


Piece& Table::at(uVec2 pos) {
    if(x > 7 || y > 7)
        logger.sendError("Table:at x > 7 || y > 7");
    return grid[8 * x + y];
}
void Table::sendTo(unsigned int x, unsigned int y) {

}



Log logger = Log();
Utils utils = Utils();
unsigned int piece_img[PIECE_N * 2];
Table table = Table();
unsigned int blank_img;
