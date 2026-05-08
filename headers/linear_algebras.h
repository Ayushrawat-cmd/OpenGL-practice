#include <cmath>

#define PI 3.1415926f
struct mat4{
    float entries[16];
};

struct vec3{
    float entries[3];
};

mat4 create_matrix_transform(vec3 translation); // moving the matrix

mat4 create_z_rotation(float angle);

mat4 create_x_rotation(float angle);

mat4 create_model_transform(vec3 translation, float angle);


