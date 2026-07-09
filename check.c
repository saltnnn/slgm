#include<math.h>
#include<stdio.h>
//#include"glmse.h"

#define PI M_PI

typedef struct 
{
  float x;
  float y;
  float z;
} vec3;

typedef struct 
{
  float x;
  float y;
  float z;
  float w;
} vec4;

typedef struct
{
  float value[4][4]; 
} mat4;

float toRad(float angle)
{
  return angle * PI / 180;
}

mat4 mat4I(float value)
{
  mat4 mat = 
  {
    {
      {value,0.0f,0.0f,0.0f},
      {0.0f,value,0.0f,0.0f},
      {0.0f,0.0f,value,0.0f},
      {0.0f,0.0f,0.0f,value}
    }
  };
  return mat;
}

vec3 Rvec3(float x, float y, float z)
{
  vec3 vec = {x, y, z};
  return vec;
}

mat4 translate(mat4 mat, vec3 vec)
{
  mat.value[0][3] += vec.x;
  mat.value[1][3] += vec.y;
  mat.value[2][3] += vec.z;
  return mat;
}

vec4 vec4_mul_mat4(vec4 vec, mat4 mat)
{
  vec.x = 
  mat.value[0][0] * vec.x +
  mat.value[0][1] * vec.y +
  mat.value[0][2] * vec.z +
  mat.value[0][3] * vec.w;
  
  vec.y = 
  mat.value[1][0] * vec.x +
  mat.value[1][1] * vec.y +
  mat.value[1][2] * vec.z +
  mat.value[1][3] * vec.w;

  vec.z = 
  mat.value[2][0] * vec.x +
  mat.value[2][1] * vec.y +
  mat.value[2][2] * vec.z +
  mat.value[2][3] * vec.w;

  vec.w = 
  mat.value[3][0] * vec.x +
  mat.value[3][1] * vec.y +
  mat.value[3][2] * vec.z +
  mat.value[3][3] * vec.w;

  return vec;
}

mat4 rotatingMat4(float angle, vec3 axis)
{
  float cosA = cos(angle);
  float sinA = sin(angle);
  mat4 mat = 
  {
    {
      {cosA + axis.x * axis.x * (1 - cosA), axis.x * axis.y * (1 - cosA) - axis.z * sinA, axis.x * axis.z * (1 - cosA) - axis.y * sinA, 0},
      {axis.x * axis.y * (1 - cosA) + axis.z * sinA, cosA + axis.y * axis.y * (1 - cosA), axis.y * axis.z * (1 - cosA) - axis.x * sinA, 0},
      {axis.x * axis.z * (1 - cosA) - axis.y * sinA, axis.z * axis.y * (1 - cosA) - axis.x * sinA, cosA + axis.z * axis.z * (1 - cosA), 0},
      {0 , 0 , 0 , 1}
    }
  };
  return mat;
}

mat4 scaleMat4(mat4 mat, vec3 vec)
{
  mat.value[0][0] *= vec.x;
  mat.value[1][1] *= vec.y;
  mat.value[2][2] *= vec.z;
  return mat;
}

int main()
{
  mat4 Mat = mat4I(1.0f);
  vec4 Vec = {1.0f, 0.0f, 0.0f, 1.0f};
  Mat = rotatingMat4(toRad(90.0f), Rvec3(0.0f, 0.0f, 1.0f));
  scaleMat4(Mat, Rvec3(0.5f, 0.5f, 0.5f));
  printf("X = %f, Y = %f, Z = %f\n", Vec.x, Vec.y, Vec.z);
}
