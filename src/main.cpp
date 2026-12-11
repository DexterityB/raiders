#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>
#include "movement.h"
#include "tilemap.h"
#include "scenes.h"

int main()
{
	sf::Clock clock;
	
	sf::RenderWindow window(sf::VideoMode({800, 448}), "Raiders");

	std::unique_ptr<Scene> currentScene = std::make_unique<MenuScene>();
	
	while (window.isOpen())
	{
		sf::Time dt = clock.restart();

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
			}

			currentScene->handleEvent(*event, window);
		}

		currentScene->update(dt);

		if (auto next = currentScene->nextScene()) {
			currentScene = std::move(next);
		}

		window.clear();
		currentScene->draw(window);
		window.display();
	}

	return 0;
}

/*sf::VertexArray square(sf::PrimitiveType::TriangleStrip, 4);

	square[0].position = sf::Vector2f(0.f, 0.f);
	square[1].position = sf::Vector2f(32.f, 0.f);
	square[2].position = sf::Vector2f(0.f, 32.f);
	square[3].position = sf::Vector2f(32.f, 32.f);

	square[0].texCoords = sf::Vector2f(0.f, 0.f);
	square[1].texCoords = sf::Vector2f(32.f, 0.f);
	square[2].texCoords = sf::Vector2f(0.f, 32.f);
	square[3].texCoords = sf::Vector2f(32.f, 32.f);


	constexpr std::array level = {
		0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
		0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0,
		1, 1, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3,
		0, 1, 0, 0, 2, 0, 3, 3, 3, 0, 1, 1, 1, 0, 0, 0,
		0, 1, 1, 0, 3, 3, 3, 0, 0, 0, 1, 1, 1, 2, 0, 0,
		0, 0, 1, 0, 3, 0, 2, 2, 0, 0, 1, 1, 1, 1, 2, 0,
		2, 0, 1, 0, 3, 0, 2, 2, 2, 0, 1, 1, 1, 1, 1, 1,
		0, 0, 1, 0, 3, 2, 2, 2, 0, 0, 0, 0, 1, 1, 1, 1,
	};
	TileMap map;
	map.load("assets/tileset.png", { 32, 32 }, level.data(), 16, 8);

	sf::Texture tileset;
	if (!tileset.loadFromFile("assets/tileset.png"))
		return false;

	sf::IntRect tileRect({0, 0}, {32, 32});
	sf::Sprite tileSprite(tileset);
	tileSprite.setTextureRect(tileRect);

	const int tile_size = 32;
	std::vector<std::vector<int>> map = {
		{1, 1, 1},
		{1, 0, 1},
		{1, 1, 0}
	};

	TileMap map;
	if (!map.load("tileset.png", { 32, 32 }, level.data(), 3, 3))
		return -1;

	for (size_t y = 0; y < map.size(); y++) {
		std::cout << "Row: " << y << " - Map Size: " << map.size() << std::endl;
		for (size_t x = 0; x < map[y].size(); x++) {
			std::cout << "Column: " << x << " - Tile ID: " << map[y][x] << std::endl;
			int tileID = map[y][x];
			if (tileID != 0) {
				tileSprite.setPosition({ static_cast<float>(x * tile_size), static_cast<float>(y * tile_size) });
				window.draw(tileSprite);
			}
		}
	}*/