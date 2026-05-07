#pragma once
#include"config.h"

class TriangleMesh{
    unsigned int vertext_count, VAO, EBO; // VAO = vertex array object, VBO = vertex buffer object,, EBO element buffer object
    std::vector<unsigned int>VBOs;
    public:
    TriangleMesh();
    ~TriangleMesh();
    void draw();
};