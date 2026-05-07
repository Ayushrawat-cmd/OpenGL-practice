#include "triangleMesh.h"

TriangleMesh::TriangleMesh()
{
    std::vector<float>data = {
        // first 3 are position, next 3 are color means 0 at center and -1 bottom/ left
        -1.0f, -1.0f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom left
        1.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, // bottom right
        -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // top left
    };
    vertext_count = 3;

    glGenVertexArrays(1, &VAO); // basically its collection all the buffers
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO); // it helps in sending all the buffer into GPU
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), GL_STATIC_DRAW);

    //position 
    glVertexAttribPointer(0,3, GL_FLOAT, GL_FALSE, 24, (void *)0); // 0 tells that it is the first attribute which contains data 3 elements easch , data type is float , normalize or not , 4*6 =24, offset is 0
    glEnableVertexAttribArray(0);

    //color
    glVertexAttribPointer(1,3, GL_FLOAT, GL_FALSE, 24, (void *)(3* sizeof(float))); // here offset is 12 bytes as the color starts from 12 bytes in each vertex
    glEnableVertexAttribArray(1);

}

void TriangleMesh::draw(){
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertext_count);
}