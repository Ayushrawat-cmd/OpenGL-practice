#include "triangleMesh.h"

TriangleMesh::TriangleMesh()
{
    std::vector<float>data = {
        // first 3 are position, next 3 are color means 0 at center and -1 bottom/ left
        -1.0f, -1.0f, 0.0f, // bottom left
        1.0f, -1.0f, 0.0f,  // bottom right
        -1.0f, 1.0f, 0.0f,  // top left

        // -1.0f, 1.0f, 0.0f,  // top left
        1.0f, 1.0f, 0.0f,
        // 1.0f, -1.0f, 0.0f
    };
    std::vector<int>colorIndices = {
        0,1,2, 2,1,3
    };

    // to reuse the position of verticies 
    std::vector<int>elementIndices = {
        0,1,2, 2,3, 1
    }; // reducing the memory

    vertext_count = 6;

    glGenVertexArrays(1, &VAO); // basically its collection all the buffers
    glBindVertexArray(VAO);

    VBOs.resize(2);

    glGenBuffers(2, VBOs.data()); // it helps in sending all the buffer into GPU .... generating 2 buffers
    glBindBuffer(GL_ARRAY_BUFFER, VBOs[0]);
    glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), GL_STATIC_DRAW);

    //position 
    glVertexAttribPointer(0,3, GL_FLOAT, GL_FALSE, 12, (void *)0); // 0 tells that it is the first attribute which contains data 3 elements easch , data type is float , normalize or not , 4*6 =24, offset is 0
    glEnableVertexAttribArray(0);

    //color
    glBindBuffer(GL_ARRAY_BUFFER, VBOs[1]);
    glBufferData(GL_ARRAY_BUFFER, colorIndices.size() * sizeof(float), colorIndices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(1,1, GL_INT, GL_FALSE, 4, (void *)0); // here offset is 12 bytes as the color starts from 12 bytes in each vertex
    glEnableVertexAttribArray(1);

    //element buffer
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, elementIndices.size() * sizeof(int), elementIndices.data(), GL_STATIC_DRAW);

}

void TriangleMesh::draw(){
    glBindVertexArray(VAO);
    // glDrawArrays(GL_TRIANGLES, 0, vertext_count); // first is triangles, second is starting index, third is number of vertices
    glDrawElements(GL_TRIANGLES, vertext_count, GL_UNSIGNED_INT, 0);
}
TriangleMesh::~TriangleMesh(){
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(2, VBOs.data());
    // glDeleteBuffers(1, &EBO);
}