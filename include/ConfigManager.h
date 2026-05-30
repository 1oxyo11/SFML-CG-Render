#pragma once
#include<SFML/Graphics.hpp>
#include<string>
#include<vector>
#include<map>
#include<optional>

using ColorMap = std::map<std::string, std::vector<int>>;

// 创建管理接口
class ConfigManager {
public:
	static std::optional<ColorMap> LoadColorConfig(const std::string& filename);
	static sf::Color GetColor(const std::optional<ColorMap>& map, const std::string& name);
};