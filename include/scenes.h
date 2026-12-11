#include <functional>
#include <memory>
#include <SFML/Graphics.hpp>

class Scene
{
public:
    virtual ~Scene() = default;
	virtual void handleEvent(const sf::Event& event, sf::RenderWindow& window) = 0;
	virtual void update(sf::Time dt) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;
    virtual std::unique_ptr<Scene> nextScene() { return nullptr; }

};

class MenuScene : public Scene
{
private:
    bool startGame = false;

	sf::Font font;
	sf::Text title;
    sf::Text start;

public:
	MenuScene() : font("fonts/pirate.ttf"), title(font, "Raiders", 72), start(font, "Press Enter to Start", 24)
	{
		title.setFillColor(sf::Color(200, 200, 200));
		title.setPosition({300.f, 150.f});
        start.setFillColor(sf::Color(200, 200, 200));
        start.setPosition({315.f,250.f });
	}

    void handleEvent(const sf::Event& event, sf::RenderWindow& window) override
    {
        if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
        {
            if (keyPressed->code == sf::Keyboard::Key::Enter)
            {
                startGame = true;
            }
        }
    }

    void update(sf::Time dt)
    {

    }

    void draw(sf::RenderWindow& window) override
    {
        window.clear(sf::Color(8, 78, 70));
        window.draw(title);
        window.draw(start);
    }

    std::unique_ptr<Scene> nextScene() override;
};

class GameScene : public Scene {
private:
    bool death = false;

    float guy_x = 400.0;
    float guy_y = 225.0;
    float guy_vx = 0.0;
    float guy_vy = 0.0;

    unsigned int health_value = 5;

    std::array<int, 350> level = {
        0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        1, 1, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        0, 1, 0, 0, 2, 0, 3, 3, 3, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        0, 1, 1, 0, 3, 3, 3, 0, 0, 0, 1, 1, 1, 2, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        0, 0, 1, 0, 3, 0, 2, 2, 0, 0, 1, 1, 1, 1, 2, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        2, 0, 1, 0, 3, 0, 2, 2, 2, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        0, 0, 1, 0, 3, 2, 2, 2, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        1, 1, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        0, 1, 0, 0, 2, 0, 3, 3, 3, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        0, 1, 1, 0, 3, 3, 3, 0, 0, 0, 1, 1, 1, 2, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1,
        0, 0, 1, 0, 3, 0, 2, 2, 0, 0, 1, 1, 1, 1, 2, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1,
    };

    sf::RenderTexture renderMap = getMap("assets/tileset.png", level.data(), 25, 14);
    sf::Texture mapTexture = renderMap.getTexture();
    sf::Sprite map;

    sf::View view;
    sf::View hudView;

    sf::Texture guyTexture;
    sf::Sprite guySprite;

    sf::IntRect healthRect5;
    sf::Texture healthTexture5;
    sf::IntRect healthRect4;
    sf::Texture healthTexture4;
    sf::IntRect healthRect3;
    sf::Texture healthTexture3;
    sf::IntRect healthRect2;
    sf::Texture healthTexture2;
    sf::IntRect healthRect1;
    sf::Texture healthTexture1;
    sf::Sprite health;

public:
    GameScene() :
        map(mapTexture),

        guyTexture("assets/guy.png", false, sf::IntRect({ 0, 0 }, { 32, 32 })),
		guySprite(guyTexture),

		healthRect5({ 0, 0 }, { 160, 32 }),
		healthTexture5("assets/health.png", false, healthRect5),
		healthRect4({ 0, 32 }, { 160, 32 }),
		healthTexture4("assets/health.png", false, healthRect4),
		healthRect3({ 0, 64 }, { 160, 32 }),
		healthTexture3("assets/health.png", false, healthRect3),
		healthRect2({ 0, 96 }, { 160, 32 }),
		healthTexture2("assets/health.png", false, healthRect2),
		healthRect1({ 0, 128 }, { 160, 32 }),
		healthTexture1("assets/health.png", false, healthRect1),
		health(healthTexture5)

    {
        view.setCenter({400.f, 224.f});
        view.setSize({800.f, 448.f});
		hudView.setCenter({400.f, 224.f});
		hudView.setSize({800.f, 448.f});

        guySprite.setScale({ 2.f, 2.f });

        health.setPosition({480.f, 0.f});
        health.setScale({2.f, 2.f});
    }

    void handleEvent(const sf::Event& event, sf::RenderWindow& window) override
    {
        if (event.is<sf::Event::KeyPressed>())
        {
            if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::L)
                {
                    health_value--;
                    std::cout << "Health: " << health_value << std::endl;
                }
            }
        }
    }

    void update(sf::Time dt)
    {
        std::tie(guy_vx, guy_vy) = getMove(guySprite.getPosition().x, guySprite.getPosition().y, dt, 0.0, 1536.0, 0.0, 832.0);
        guySprite.move({ guy_vx, guy_vy });
        if (guySprite.getPosition().x > 336.0f && guySprite.getPosition().x < 1136.0f)
        {
            view.setCenter({ guySprite.getPosition().x + 64.0f, view.getCenter().y });
        }
        if (guySprite.getPosition().y > 161.0f && guySprite.getPosition().y < 607.0f)
        {
            view.setCenter({ view.getCenter().x, guySprite.getPosition().y + 64.0f });
        }

        switch (health_value)
        {
        case 5:
            health.setTexture(healthTexture5);
            break;
        case 4:
            health.setTexture(healthTexture4);
            break;
        case 3:
            health.setTexture(healthTexture3);
            break;
        case 2:
            health.setTexture(healthTexture2);
            break;
        case 1:
            health.setTexture(healthTexture1);
            break;
        case 0:
            death = true;
            break;
        }
    }

    void draw(sf::RenderWindow& window) override
    {
        window.setView(view);
        window.draw(map);
        window.draw(guySprite);

        window.setView(hudView);
        window.draw(health);
    }

    std::unique_ptr<Scene> nextScene() override;
};

std::unique_ptr<Scene> MenuScene::nextScene() {
    if (startGame) {
        return std::make_unique<GameScene>();
    }
    return nullptr;
}
std::unique_ptr<Scene> GameScene::nextScene() {
    if (death) {
        return std::make_unique<MenuScene>();
    }
    return nullptr;
}