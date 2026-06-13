#include "../headers/GameObjects.h"
#include "../headers/utils.h"

const float PI = 3.14159265f;

// Metodos Clase Sprite

Sprite::Sprite() {};

Sprite::Sprite(sf::Texture& texture) {
    sprite.setTexture(texture);
    image = texture.copyToImage();

    // Se obtienen las medidas del sprite
    height = sprite.getGlobalBounds().height;
    width = sprite.getGlobalBounds().width;
}

void Sprite::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

sf::FloatRect Sprite::getGlobalBounds() {
    return sprite.getGlobalBounds();
}

sf::Image Sprite::getImage() {
    return image;
}

sf::Sprite Sprite::getSprite() {
    return sprite;
}

// Metodos Clase Asteroide

Asteroid::Asteroid() {};

Asteroid::Asteroid(sf::Texture& texture, sf::RenderWindow& window) : Sprite(texture) {
    angle = 0;

    // Se cambia el punto de referencia al centro del sprite
    sprite.setOrigin(width / 2, height / 2);

    // Se escala el tamano del sprite
    float scale = randomInt(2, 5);
    sprite.setScale(scale, scale);

    // Se asignan las nuevas dimensiones del sprite despues de escalar
    height = sprite.getGlobalBounds().height;
    width = sprite.getGlobalBounds().width;

    // Se asigna una posiciôn inicial y una velocidad semialeatorias
    setInitialPosition(window);
    setSpeed();

    // Se asigna la velocidad de rotaciôn del asteroide, basada en su velocidad
    rotationSpeed = max(speedX, speedY) / 200;
    if (randomInt(0, 1) == 0) rotationSpeed *= -1; // Invierte la direcciôn de rotaciôn

    // Se invierte la direccion de desplazameinto del asteroide, basada en su posicion inicial
    if (initialX >= window.getSize().x / 2) speedX *= -1;
    if (initialY >= window.getSize().y / 2) speedY *= -1;

    // Se asigna la vida inicial del asteroide, basada en su tamano
    health = height / 20;
}

void Asteroid::setInitialPosition(sf::RenderWindow& window) {
    float x, y;

    int border = randomInt(0, 3); // 0: Izquierda, 1: Derecha, 2: Arriba, 3: Abajp

    switch (border) {
    case 0: // Izquierda
        x = -width / 2;
        y = randomInt(0, window.getSize().y);
        break;
    case 1: // Derecha
        x = window.getSize().x + width / 2;
        y = randomInt(0, window.getSize().y);
        break;
    case 2: // Arriba
        x = randomInt(0, window.getSize().x);
        y = -height / 2;
        break;
    case 3: // Abajo
        x = randomInt(0, window.getSize().x);
        y = window.getSize().y + height / 2;
        break;
    }

    sprite.setPosition(x, y);

    initialX = x;
    initialY = y;
}

void Asteroid::setSpeed() {
    // Se calcula una velocidad fija para el asteroide, basada en su tamano
    float speed = 500 / sprite.getScale().x;

    // La velocidad en un eje es fija, en el otro es variable
    if (randomInt(0, 1) == 0) {
        speedX = speed;
        speedY = randomInt(25, speed);
    }
    else {
        speedY = speed;
        speedX = randomInt(25, speed);
    }
}

void Asteroid::update(float deltaTime, sf::RenderWindow& window) {
    move(deltaTime);
    rotate();
}

void Asteroid::move(float deltaTime) {
    sprite.move(speedX * deltaTime, speedY * deltaTime);
}

void Asteroid::rotate() {
    angle += rotationSpeed;
    sprite.setRotation(angle);
}

bool Asteroid::isOffScreen(sf::RenderWindow& window) {
    return
        sprite.getPosition().x < -width ||
        sprite.getPosition().x > window.getSize().x + width / 2 ||
        sprite.getPosition().y < -height ||
        sprite.getPosition().y > window.getSize().y + height / 2;
}

void Asteroid::reduceHealth() {
    health -= 1;
}

bool Asteroid::isDestroyed() {
    return health <= 0;
}

// Metodos Clase Bullet

Bullet::Bullet() {};

Bullet::Bullet(sf::Texture& texture, float angle) : Sprite(texture) {
    speed = 1000.0f;

    this->angle = angle;
    sprite.setRotation(this->angle);

    // Se escala el tamano del sprite
    sprite.setScale(0.25, 0.25);

    // Se asignan las velocidades en x y y con base en el angulo
    speedX = speed * cos(angle * PI / 180);
    speedY = speed * sin(angle * PI / 180);
}

void Bullet::update(float deltaTime) {
    move(deltaTime);
}

void Bullet::move(float deltaTime) {
    sprite.move(speedX * deltaTime, speedY * deltaTime);
}

void Bullet::setInitialPosition(sf::Vector2f pos) {
    sprite.setPosition(pos);
}

bool Bullet::isOffScreen(sf::RenderWindow& window) {
    return
        sprite.getPosition().x < -width ||
        sprite.getPosition().x > window.getSize().x + width / 2 ||
        sprite.getPosition().y < -height ||
        sprite.getPosition().y > window.getSize().y + height / 2;
}

bool Bullet::isCollide(Asteroid& asteroid) {
    return PixelPerfectCollision(sprite, asteroid.getSprite(), image, asteroid.getImage());
}

// Metodos Clase SpaceShip

SpaceShip::SpaceShip() {};

SpaceShip::SpaceShip(sf::Texture& texture) : Sprite(texture) {
    speed = 500;
    sprite.setPosition(400, 550);
    angle = 0;
    health = 3;

    // Se cambia el punto de referencia al centro del sprite
    sprite.setOrigin(width / 2, height / 2);
}

void SpaceShip::update(float deltaTime, sf::RenderWindow& window) {
    move(deltaTime);
    constrainToWindow(window);
    rotate(window);
}

void SpaceShip::move(float deltaTime) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) sprite.move(0, -speed * deltaTime);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) sprite.move(-speed * deltaTime, 0);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) sprite.move(0, speed * deltaTime);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) sprite.move(speed * deltaTime, 0);
}

void SpaceShip::constrainToWindow(sf::RenderWindow& window) {
    int w_width = window.getSize().x;
    int w_height = window.getSize().y;

    if (sprite.getPosition().x - width / 2 < 0) sprite.setPosition(width / 2, sprite.getPosition().y);
    if (sprite.getPosition().x + width / 2 > w_width) sprite.setPosition(w_width - width / 2, sprite.getPosition().y);
    if (sprite.getPosition().y - height / 2 < 0) sprite.setPosition(sprite.getPosition().x, height / 2);
    if (sprite.getPosition().y + height / 2 > w_height) sprite.setPosition(sprite.getPosition().x, w_height - height / 2);
}

void SpaceShip::reduceHealth() {
    health -= 1;
}

bool SpaceShip::isDead() {
    return health <= 0;
}

void SpaceShip::rotate(sf::RenderWindow& window) {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window); // Posicion del mouse
    sf::Vector2f spritePos = sprite.getPosition(); // Posicion de la nave

    float deltaX = mousePos.x - spritePos.x;
    float deltaY = mousePos.y - spritePos.y;

    // Se obtiene el angulo en grados
    angle = atan2(deltaX, deltaY) * (180 / PI);

    // Se ajusta la rotacion del sprite para que apunte hacia el mouse
    sprite.setRotation(180 - angle);
}

bool SpaceShip::isCollide(Asteroid& asteroid) {
    return PixelPerfectCollision(sprite, asteroid.getSprite(), image, asteroid.getImage());
}

void SpaceShip::shoot(sf::Texture& bulletTexture, vector<Bullet>& bullets) {
    Bullet bullet(bulletTexture, sprite.getRotation() - 90);
    bullet.setInitialPosition(sprite.getPosition());

    // Se agrega el proyectil a la lista de proyectiles en pantalla
    bullets.push_back(bullet);
}

// Metodos Clase Background

Background::Background() {};

Background::Background(sf::Texture& texture) : Sprite(texture) {}
