#pragma once
#include<SFML/Graphics.hpp>

class Player {
private:
	sf::CircleShape shape;
	float moveSpeed;
	float runSpeed;

public:
	// 构造函数
	Player(float radius, float move_speed, float run_speed);
	
	// shape的getter方法
	sf::CircleShape& getShape() { return shape; }

	void update(float delta);

	void setPosition(sf::Vector2f pos) { shape.setPosition(pos); }
};