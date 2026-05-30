#include<eigen/Eigen/Dense>
#include<cmath>
#include "Transformation.h"

Eigen::Matrix4f Transformation::get_model_scale_matrix(float sx, float sy, float sz) {
	Eigen::Matrix4f scale = Eigen::Matrix4f::Identity();// 这个方法为创建单位矩阵的工厂方法
	scale(0, 0) = sx;
	scale(1, 1) = sy;
	scale(2, 2) = sz;
	return scale;
}

Eigen::Matrix4f Transformation::get_model_translation_matrix(float tx, float ty, float tz) {
	Eigen::Matrix4f translation = Eigen::Matrix4f::Identity();
	translation(0, 3) = tx;
	translation(1, 3) = ty;
	translation(2, 3) = tz;
	return translation;
}

Eigen::Matrix4f Transformation::get_model_rotation_z_matrix(float angle_degrees) {
	// 对于传进来的角度(例如30°那样的)要转为弧度才能被封装的函数计算
	float angle_rad = angle_degrees * EIGEN_PI / 180.0f;

	// 计算关键的sin和cos
	float angle_cos = std::cos(angle_rad);
	float angle_sin = std::sin(angle_rad);

	// 构建矩阵
	Eigen::Matrix4f rotation = Eigen::Matrix4f::Identity();
	rotation(0, 0) = angle_cos;
	rotation(0, 1) = -angle_sin;
	rotation(1, 0) = angle_sin;
	rotation(1, 1) = angle_cos;
	return rotation;
}

Eigen::Matrix4f Transformation::get_model_rotation_x_matrix(float angle_degrees) {
	float angle_rad = angle_degrees * EIGEN_PI / 180.0f;
	float angle_cos = std::cos(angle_rad);
	float angle_sin = std::sin(angle_rad);
	Eigen::Matrix4f rotation = Eigen::Matrix4f::Identity();
	rotation(1, 1) = angle_cos;
	rotation(1, 2) = -angle_sin;
	rotation(2, 1) = angle_sin;
	rotation(2, 2) = angle_cos;
	return rotation;
}

Eigen::Matrix4f Transformation::get_model_rotation_y_matrix(float angle_degrees) {
	float angle_rad = angle_degrees * EIGEN_PI / 180.0f;
	float angle_cos = std::cos(angle_rad);
	float angle_sin = std::sin(angle_rad);
	Eigen::Matrix4f rotation = Eigen::Matrix4f::Identity();
	rotation(0, 0) = angle_cos;
	rotation(2, 0) = -angle_sin;
	rotation(0, 2) = angle_sin;
	rotation(2, 2) = angle_cos;
	return rotation;
}