#include<eigen/Eigen/Dense>
#include<cmath>

class Transformation {
public:
	// 模型变换
	// 缩放
	static Eigen::Matrix4f get_model_scale_matrix(float sx, float sy, float sz);
	// 平移
	static Eigen::Matrix4f get_model_translation_matrix(float tx, float ty, float tz);
	// 旋转
	// 绕z轴
	static Eigen::Matrix4f get_model_rotation_z_matrix(float angle_degrees);
	// 绕x轴
	static Eigen::Matrix4f get_model_rotation_x_matrix(float angle_degrees);
	// 绕y轴
	static Eigen::Matrix4f get_model_rotation_y_matrix(float angle_degrees);
};