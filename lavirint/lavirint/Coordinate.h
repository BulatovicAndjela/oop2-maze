//
// Created by Dell on 9/20/2025.
//

#ifndef LAVIRINT_COORDINATE_H
#define LAVIRINT_COORDINATE_H

struct Coordinate {
    mutable unsigned int x;
    mutable unsigned int y;

    Coordinate() = default;

    Coordinate(unsigned int x, unsigned int y) : x(x), y(y) {}
};

#endif //LAVIRINT_COORDINATE_H