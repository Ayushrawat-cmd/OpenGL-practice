#pragma once
#include"config.h"

class TriangleMesh{
    unsigned int vertext_count, VBO, VAO; // VAO = vertex array object, VBO = vertex buffer object

    public:
    TriangleMesh();
    void draw();
};