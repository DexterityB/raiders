#include <tuple>

sf::RenderTexture getMap(const std::filesystem::path& tileset, const int* data, unsigned int width, unsigned int height)
{
	sf::RenderTexture map({1600, 900});

	map.clear(sf::Color::Transparent);

	for (unsigned int x = 0; x < width; ++x)
	{
		for (unsigned int y = 0; y < height; ++y)
		{
			const int tileNumber = data[x + y * width];
			sf::Texture tileTexture;
			tileTexture.loadFromFile(tileset, true, sf::IntRect({tileNumber * 32, 0}, {32, 32}));
			sf::Sprite tileSprite(tileTexture);
			tileSprite.setScale({ 2.f, 2.f });
			tileSprite.setPosition({static_cast<float>(x * 64), static_cast<float>(y * 64)});
			map.draw(tileSprite);
		}
	}

	map.display();
	return map;
}





/*class TileMap : public sf::Drawable, public sf::Transformable
{
public:
	sf::Texture map;
	sf::Sprite currentTile;

	sf::RenderTexture renderTexture();

	bool load(const std::filesystem::path& tileset, sf::Vector2u tileSize, const int* tiles, unsigned int width, unsigned int height)
	{
		// load the tileset texture
		m_tileset.loadFromFile(tileset);

		sf::VertexArray tile(sf::PrimitiveType::TriangleStrip, 4);

		// populate the vertex array, with two triangles per tile
		for (unsigned int i = 0; i < width; ++i)
		{
			for (unsigned int j = 0; j < height; ++j)
			{
				// get the current tile number
				const int tileNumber = tiles[i + j * width];

				currentTile.setTexture(m_tileset);
				currentTile.setTextureRect(sf::IntRect({tileNumber * tileSize.x, 0}, {tileSize.x, tileSize.y}));

				currentTile.setPosition({i * tileSize.x, j * tileSize.y});
				renderTexture.draw(currentTile);

				tile[0].position = sf::Vector2f(i * tileSize.x, j * tileSize.y);
				tile[1].position = sf::Vector2f((i + 1) * tileSize.x, j * tileSize.y);
				tile[2].position = sf::Vector2f(i * tileSize.x, (j + 1) * tileSize.y);
				tile[3].position = sf::Vector2f((i + 1) * tileSize.x, (j + 1) * tileSize.y);

				tile[0].texCoords = sf::Vector2f(tileNumber * tileSize.x, 0);
				tile[1].texCoords = sf::Vector2f((tileNumber + 1) * tileSize.x, 0);
				tile[2].texCoords = sf::Vector2f(tileNumber * tileSize.x, tileSize.y);
				tile[3].texCoords = sf::Vector2f((tileNumber + 1) * tileSize.x, tileSize.y);
			}
		}

		renderTexture.display();

		return;
	}

private:
	void draw(sf::RenderTarget& target, sf::RenderStates states) const override
	{
		// apply the transform
		states.transform *= getTransform();

		// apply the tileset texture
		states.texture = &m_tileset;

		draw the vertex array
		target.draw(tile, states);
	}
	sf::Texture m_tileset;
};*/