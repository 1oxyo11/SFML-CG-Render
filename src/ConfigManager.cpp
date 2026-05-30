#include"ConfigManager.h"
#include"json.hpp"
#include<fstream>
#include<iostream>

using json = nlohmann::json;

std::optional<ColorMap> ConfigManager::LoadColorConfig(const std::string& filename) {
	std::ifstream file(filename);
	if (!file.is_open()) {
		std::cerr << "[Error] Can't Open file: " << filename << std::endl;
		return std::nullopt;
	}

	try {
		json data = json::parse(file);
		std::map<std::string, std::vector<int>> colorMap;

		// 读取json
		for (auto& [key, value] : data.items()) {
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

sf::Color ConfigManager::GetColor(const std::optional<ColorMap>& colors,const std::string& colorname) {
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