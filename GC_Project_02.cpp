#include<SFML/Graphics.hpp>
#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include<map>
#include<optional>
#include "include/json.hpp"

using json = nlohmann::json;

/**
 * @brief 从 JSON 文件中加载颜色配置
 * @param filename 文件路径
 * @return 包含颜色映射的 Map，如果失败返回 std::nullopt
 */
std::optional<std::map<std::string, std::vector<int>>> LoadColorConfig(const std::string& filename) {
	std::ifstream file(filename);
	if (!file.is_open()) {
		std::cerr << "[Error] Can't Open file: " << filename << std::endl;
		return std::nullopt;
	}

	try {
		json data = json::parse(file);
		std::map<std::string, std::vector<int>> colorMap;

		// 读取json
		for(auto& [key,value] : data.items()){
			if (value.is_array() && value.size() == 3) {
				colorMap[key] = {
					value[0].get<int>(),
					value[1].get<int>(),
					value[2].get<int>()
				};
			}
			else {
				std::cout << "[Warning] Skip the invalid data: " << key << std::endl;
			}
		}
		return colorMap;
	}
	catch (const json::exception& e) {
		std::cerr << "[Error] Enable to analyse json: " << e.what() << std::endl;
		return std::nullopt;
	}
}


// 从colors.json中加载对应名称的颜色，并且转换为sf::Color 
sf::Color LoadColor(const std::optional<std::map<std::string, std::vector<int>>>& colors,std::string colorname) {
	std::vector<int> rgb = { 255,255,255 };
	if (colors.has_value()) { // 必须先调用has_value()方法检查是否为空值，因为optional是C++17新增的容器，目的是维护容器返回的安全性(空值返回nullopt)
		auto it = colors->find(colorname);
		if (it != colors->end()) {
			rgb = it->second;
			return sf::Color(rgb[0], rgb[1], rgb[2]);
		}
	}
	return sf::Color::White;
}

void Update(sf::Shape& shape,float delta) {
	const float MOVE_SPEED = 100.0f;
	const float RUN_SPEED = 100.0f;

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

		float currentSpeed = MOVE_SPEED;
		// TODO: 需要添加RUN_SPEED的逻辑

		// 移动
		shape.move({ direction.x * delta * currentSpeed,direction.y * delta * currentSpeed });
	}
}

int main() {

	// 获取屏幕大小并且将窗口大小设置为屏幕大小
	auto desktop = sf::VideoMode::getDesktopMode();
	unsigned int screenWidth = desktop.size.x;
	unsigned int screenHeight = desktop.size.y;
	sf::RenderWindow window(
		sf::VideoMode({ screenWidth,screenHeight }), "Render Window!"
	);

	// 绘制一个圆形
	float circleSize = 50.0f;
	sf::CircleShape shape(circleSize);

	// 加载颜色json
	auto colors = LoadColorConfig("Configs/colors.json");
	sf::Color shapeColor = LoadColor(colors, "VanDykeBrown");
	sf::Color bgColor = LoadColor(colors, "LightKhaki");

	// 设置图形
	shape.setFillColor(shapeColor);
	shape.setPosition({static_cast<float>(screenWidth / 2) ,float(screenHeight / 2) });

	// 定义用来计算delta的时钟
	sf::Clock clock;

	// 窗口主循环
	while (window.isOpen())
	{
		// 计算delta
		float delta = clock.restart().asSeconds();


		if (const auto event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) { // 简易写法，等价于if (event.type == sf::Event::Closed)
				window.close();
			}

			// 监听窗口，如果窗口大小改变，自适应大小防止拉伸
			if (const auto* resized = event->getIf < sf::Event::Resized>()) {
				sf::View newView(sf::FloatRect({ 0.f, 0.f }, { static_cast<float>(resized->size.x), static_cast<float>(resized->size.y) }));
				window.setView(newView);
				shape.setPosition({ resized->size.x / 2.0f - circleSize, resized->size.y / 2.0f - circleSize });
			}
		}

		// 更新
		Update(shape, delta);

		window.clear(bgColor);
		window.draw(shape);
		window.display();
	}
	return EXIT_SUCCESS;
}