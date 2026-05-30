#include "Player.h"
#include<cmath>

Player::Player(float radius, float move_speed, float run_speed) :
	moveSpeed(move_speed), runSpeed(run_speed) {
	shape.setRadius(radius);
	shape.setOrigin({ radius,radius });
}

void Player::update(float delta) {
	sf::Vector2f direction(0.0f, 0.0f);

	// 向上移动 (W / 上方向键 / PageUp)
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
		sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
		sf::Keyboard::isKeyPressed(sf::Keyboard::Key::PageUp)) {
		direction.y -= 1.0f;
	}

	// 向下移动 (S / 下方向键 / PageDown)
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) ||
		sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) ||
		sf::Keyboard::isKeyPressed(sf::Keyboard::Key::PageDown)) {
		direction.y += 1.0f;
	}

	// 向左移动 (A / 左方向键)
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
		sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
		direction.x -= 1.0f;
	}

	// 向右移动 (D / 右方向键)
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
		sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
		direction.x += 1.0f;
	}
	if (direction.x != 0.0f || direction.y != 0.0f) {
		// 归一化处理
		float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
		direction.x /= length;
		direction.y /= length;

		float currentSpeed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) ||
			sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift)
			? runSpeed : moveSpeed;

		// 移动
		shape.move({ direction.x * delta * currentSpeed,direction.y * delta * currentSpeed });
	}
}