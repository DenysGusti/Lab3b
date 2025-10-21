#ifndef LAB3B_TRIANGLE_HPP
#define LAB3B_TRIANGLE_HPP

#include <array>

#include "Vertex.hpp"

using namespace std;

struct Triangle {
    array<Vertex, 3> vertices;
};

#endif
