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

mat4 create_look_at(vec3 from , vec3 to);

float dot(vec3 a, vec3 b);

vec3 cross(vec3 a, vec3 b);

vec3 normalize(vec3 a);

mat4 create_perspective_projection(float fov, float aspect_ratio, float near, float far);
