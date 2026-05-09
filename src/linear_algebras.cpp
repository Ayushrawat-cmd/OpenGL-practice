#include "linear_algebras.h"
#include<iostream>


mat4 create_matrix_transform(vec3 translation){
    mat4 matrix;
    matrix.entries[0] = 1.0f;
    matrix.entries[1] = 0.0f;
    matrix.entries[2] = 0.0f;
    matrix.entries[3] = 0.0f;

    matrix.entries[4] = 0.0f;
    matrix.entries[5] = 1.0f;
    matrix.entries[6] = 0.0f;
    matrix.entries[7] = 0.0f;

    matrix.entries[8] = 0.0f;
    matrix.entries[9] = 0.0f;
    matrix.entries[10] = 1.0f;
    matrix.entries[11] = 0.0f;

    matrix.entries[12] = translation.entries[0];
    matrix.entries[13] = translation.entries[1];
    matrix.entries[14] = translation.entries[2];
    matrix.entries[15] = 1.0f;

    return matrix;
}

mat4 create_z_rotation(float angle){
    mat4 matrix;
    angle = angle * PI / 180.0f; // convert to radians      
    matrix.entries[0]= cosf(angle);
    matrix.entries[1] = sinf(angle);
    matrix.entries[2] = 0.0f;
    matrix.entries[3] = 0.0f;

    matrix.entries[4] = -sinf(angle);
    matrix.entries[5] = cosf(angle);
    matrix.entries[6] = 0.0f;
    matrix.entries[7] = 0.0f;

    matrix.entries[8] = 0.0f;
    matrix.entries[9] = 0.0f;
    matrix.entries[10] = 1.0f;
    matrix.entries[11] = 0.0f;

    matrix.entries[12] = 0.0f;
    matrix.entries[13] = 0.0f;
    matrix.entries[14] = 0.0f;
    matrix.entries[15] = 1.0f;

    return matrix;
}

mat4 create_x_rotation(float angle){
    mat4 matrix;
    angle = angle * PI / 180.0f; // convert to radians      
    matrix.entries[0]= 1.0f;
    matrix.entries[1] = 0.0f;
    matrix.entries[2] = 0.0f;
    matrix.entries[3] = 0.0f;

    matrix.entries[4] = 0.0f;
    matrix.entries[5] = cosf(angle);
    matrix.entries[6] = sinf(angle);
    matrix.entries[7] = 0.0f;

    matrix.entries[8] = 0.0f;
    matrix.entries[9] = -sinf(angle);
    matrix.entries[10] = cosf(angle);
    matrix.entries[11] = 0.0f;

    matrix.entries[12] = 0.0f;
    matrix.entries[13] = 0.0f;
    matrix.entries[14] = 0.0f;
    matrix.entries[15] = 1.0f;

    return matrix;
}

mat4 create_model_transform(vec3 translation, float angle){
    angle  = angle * PI / 180.0f; // convert to radians
    mat4 matrix;
    angle = angle * PI / 180.0f; // convert to radians      
    matrix.entries[0]= cosf(angle);
    matrix.entries[1] = sinf(angle);
    matrix.entries[2] = 0.0f;
    matrix.entries[3] = 0.0f;

    matrix.entries[4] = -sinf(angle);
    matrix.entries[5] = cosf(angle);
    matrix.entries[6] = 0.0f;
    matrix.entries[7] = 0.0f;

    matrix.entries[8] = 0.0f;
    matrix.entries[9] = 0.0f;
    matrix.entries[10] = 1.0f;
    matrix.entries[11] = 0.0f;

    matrix.entries[12] = translation.entries[0];
    matrix.entries[13] = translation.entries[1];
    matrix.entries[14] = translation.entries[2];
    matrix.entries[15] = 1.0f;

    return matrix;

}

mat4 create_look_at(vec3 from , vec3 to){
    vec3 global_up = {0.0f, 0.0f, 1.0f};
    vec3 f = { // direction from the camera to the object
        to.entries[0] - from.entries[0],
        to.entries[1] - from.entries[1],
        to.entries[2] - from.entries[2]
    };
    f = normalize(f);
    vec3 r = normalize(cross(f, global_up));
    vec3 u = normalize(cross(r, f));
    mat4 matrix;
    matrix.entries[0] = r.entries[0];   
    matrix.entries[1] = u.entries[0];
    matrix.entries[2] = -f.entries[0];
    matrix.entries[3] = 0.0f;

    matrix.entries[4] = r.entries[1];
    matrix.entries[5] = u.entries[1];
    matrix.entries[6] = -f.entries[1];
    matrix.entries[7] = 0.0f;

    matrix.entries[8] = r.entries[2];
    matrix.entries[9] = u.entries[2];
    matrix.entries[10] = -f.entries[2];
    matrix.entries[11] = 0.0f;

    matrix.entries[12] = -dot(r, from);
    matrix.entries[13] = -dot(u, from);
    matrix.entries[14] = dot(f, from);
    matrix.entries[15] = 1.0f;

    
    return matrix;

}

float dot(vec3 a, vec3 b){
    float result = 0.0f;
    for(int i=0; i<3; i++){
        result += a.entries[i] * b.entries[i];
    }
    return result;
}

vec3 cross(vec3 a, vec3 b){
    vec3 result;
    result.entries[0] = a.entries[1]*b.entries[2] - a.entries[2]*b.entries[1];
    result.entries[1] = a.entries[2]*b.entries[0] - a.entries[0]*b.entries[2];
    result.entries[2] = a.entries[0]*b.entries[1] - a.entries[1]*b.entries[0];
    return result;
}

vec3 normalize(vec3 a){ // to make the magnitude of the vector 1
    float magnitude = sqrtf(dot(a,a));
    vec3 result;
    for(int i=0; i<3; i++){
        result.entries[i] = a.entries[i] / magnitude;
    }
    return result;
}

mat4 create_perspective_projection(float fov, float aspect_ratio, float near, float far){
    fov = fov * (PI / 360.0f); // convert to radians as there is half of angle in the formula
    float t = tan(fov);
    float n = near;
    float f = far; 
    float a = aspect_ratio;
    mat4 matrix;

    matrix.entries[0] = 1.0f / (a*t);
    matrix.entries[1] = 0.0f;
    matrix.entries[2] = 0.0f;
    matrix.entries[3] = 0.0f;

    matrix.entries[4] = 0.0f;
    matrix.entries[5] = 1.0f / t;
    matrix.entries[6] = 0.0f;
    matrix.entries[7] = 0.0f;

    matrix.entries[8] = 0.0f;
    matrix.entries[9] = 0.0f;
    matrix.entries[10] = -(n+f)/(f-n);
    matrix.entries[11] = -1.0f;

    matrix.entries[12] = 0.0f;
    matrix.entries[13] = 0.0f;
    matrix.entries[14] = -(2.0f*f*n)/(f-n);
    matrix.entries[15] = 0.0f;
    for (auto &entry: matrix.entries){
        std::cout<<entry<<" ";
    }
    return matrix;


}