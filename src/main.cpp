#include <SFML/Graphics.hpp>
#include "ConfigManager.h"
#include "Player.h"
#include <eigen/Eigen/Dense>

int main() {
	// 窗口初始化
	auto desktop = sf::VideoMode::getDesktopMode();
	sf::RenderWindow window(sf::VideoMode({ desktop.size.x,desktop.size.y }), "Game Window!");

	// 加载资源
	auto colors = ConfigManager::LoadColorConfig("Configs/colors.json");
	sf::Color bgColor = ConfigManager::GetColor(colors, "LightKhaki");

	// 创建玩家实例
	Player player(50.0f, 200.0f, 400.0f); // 半径50，普通速度200，冲刺400
	player.getShape().setFillColor(ConfigManager::GetColor(colors, "VanDykeBrown"));
	player.setPosition({ desktop.size.x / 2.0f, desktop.size.y / 2.0f });

	// 创建用于计算delta的时钟
	sf::Clock clock;

	// 主循环
	while (window.isOpen()) {
		// 计算上一帧所花时间
		float delta = clock.restart().asSeconds();

		// Event处理
		if (const auto event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) { // 简易写法，等价于if (event.type == sf::Event::Closed)
				window.close();
			}

			// 监听窗口，如果窗口大小改变，自适应大小防止拉伸
			if (const auto* resized = event->getIf < sf::Event::Resized>()) {
				sf::View newView(sf::FloatRect({ 0.f, 0.f }, { static_cast<float>(resized->size.x), static_cast<float>(resized->size.y) }));
				window.setView(newView);
				player.setPosition({ resized->size.x / 2.0f, resized->size.y / 2.0f});
			}
		}

		// 更新
		player.update(delta);

		// 渲染
		window.clear(bgColor);
		window.draw(player.getShape());
		window.display();
	}
}