#include "Snorke.h"

void Snorke::initVariables() {
    this->movementSpeed = 7.f;
}
void Snorke::initSnake() {

    this->snake.setPosition(sf::Vector2f(400.f, 500.f));
    this->snake.setSize(sf::Vector2f(30.f, 30.f));
    this->snake.setFillColor(sf::Color::Green);

    sf::RectangleShape part;
    part.setSize({30.f, 30.f});
    part.setFillColor(sf::Color::Green);
    body.push_back(part);

    sf::RectangleShape part2;
    part2.setSize({30.f, 30.f});
    part2.setFillColor(sf::Color::Green);
    body.push_back(part2);

    sf::RectangleShape part3;
    part3.setSize({30.f, 30.f});
    part3.setFillColor(sf::Color::Green);
    body.push_back(part3);

    this->lastSnakePosition = snake.getPosition();

}

Snorke::Snorke(float x, float y) {

    this->snake.setPosition(sf::Vector2f(x, y));

    this->initVariables();
    this->initSnake();

    this->score = 0;
}

Snorke::~Snorke() {

}

void Snorke::updateInput() {

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        this->snake.move(sf::Vector2f(-this->movementSpeed, 0.f));
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        this->snake.move(sf::Vector2f(this->movementSpeed, 0.f));
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        this->snake.move(sf::Vector2f(0.f, -this->movementSpeed));
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        this->snake.move(sf::Vector2f(0.f, this->movementSpeed));
    }
}

void Snorke::updateWindowCollision(sf::RenderTarget* targetWindow) {

    sf::FloatRect bounds = this->snake.getGlobalBounds();

    if (bounds.position.x <= 0.f) {
        this->snake.setPosition(sf::Vector2f(0.f, bounds.position.y));
    }
    else if (bounds.position.x + bounds.size.x >= targetWindow->getSize().x) {
        this->snake.setPosition(sf::Vector2f(targetWindow->getSize().x - bounds.size.x, bounds.position.y));
    }
    bounds = this->snake.getGlobalBounds();
    if (bounds.position.y <= 0.f) {
        this->snake.setPosition(sf::Vector2f(bounds.position.x, 0.f));
    }
    else if (bounds.position.y + bounds.size.y >= targetWindow->getSize().y) {
        this->snake.setPosition(sf::Vector2f(bounds.position.x, targetWindow->getSize().y - bounds.size.y));
    }
}
void Snorke::updateSnakeMovement() {

    if (this->snake.getPosition() != lastSnakePosition) {

        bodyHistory.push_back(this->snake.getPosition());

        if (bodyHistory.size() > 2000) {
            bodyHistory.erase(bodyHistory.begin());
        }
    }

    for (int i = 0; i < body.size(); i++) {
        int index = bodyHistory.size() - 1 - (i + 1) * 4;

        if (index >= 0) {
            body[i].setPosition(bodyHistory[index]);
        }
    }
}

void Snorke::update(sf::RenderTarget* targetWindow) {

    this->updateInput();
    this->updateSnakeMovement();
    this->updateWindowCollision(targetWindow);

}

void Snorke::render(sf::RenderTarget* targetWindow) {
    targetWindow->draw(this->snake);

    for (auto segment : body) {
        targetWindow->draw(segment);
    }
}

void Snorke::teleportSnake(sf::Vector2f(pos)) {
    this->snake.setPosition(pos);

    this->bodyHistory.clear();

    for (int i = 0; i < body.size() + 10; i++) {
        bodyHistory.push_back(pos);
    }

    //should fix arch problem
    for (int i = 0; i < body.size(); i++) {
        body[i].setPosition(pos);
    }
}
