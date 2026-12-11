#include <tuple>

float speed = 500.0;

std::tuple<float, float> getMove(float x, float y, sf::Time dtt, float x_min_bound, float x_max_bound, float y_min_bound, float y_max_bound)
{
	float vx = 0.0;
	float vy = 0.0;
	float dt = dtt.asSeconds();

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) && y > y_min_bound)
	{
		vy = -dt * speed;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) && x > x_min_bound)
	{
		vx = -dt * speed;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) && y < y_max_bound)
	{
		vy = dt * speed;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) && x < x_max_bound)
	{
		vx = dt * speed;
	}

	if (vx != 0.0)
	{
		vy *= 0.7f;
	}

	if (vy != 0.0)
	{
		vx *= 0.7f;
	}

	return {vx, vy};
}