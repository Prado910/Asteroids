#include "../headers/Game.h"
#include <iostream>

Game::Game() : window(sf::VideoMode::getDesktopMode(), "Asteroids", sf::Style::Fullscreen) {
    loadTextures(); // Carga las texturas al inicializar el juego
    loadMusic(); // Carga la musica al inicializar el juego
    music.play();

    background = Background(backgroundTexture);
    player = SpaceShip(spaceshipTexture);

    spawnTimer = 0.0f;
    spawnInterval = 0.5f; // Tasa de aparicion de asteroides en segundos
    window.setFramerateLimit(120); // Limite de fps
}

void Game::loadMusic() {
    if (!music.openFromFile("resources/Blue Space v0_8.mp3")) {
        cerr << "Error al cargar la musica" << endl;
        exit(EXIT_FAILURE);
    }
}

void Game::loadTextures() {
    if (!backgroundTexture.loadFromFile("resources/Background.png") ||
        !spaceshipTexture.loadFromFile("resources/SpaceShip.png") ||
        !bulletTexture.loadFromFile("resources/Bullet.png") ||
        !asteroidTexture.loadFromFile("resources/AsteroidBase.png")) {
        cerr << "Error al cargar las texturas" << endl;
        exit(EXIT_FAILURE);
    }
}

void Game::run() {
    while (window.isOpen()) {
        processEvents(); // Procesa los eventos de entrada
        float deltaTime = clock.restart().asSeconds(); // Se calcula deltaTime

        update(deltaTime);
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close(); // Cierra la ventana
        }

        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {
            player.shoot(bulletTexture, bullets); // Dispara una bala
        }
    }
}

void Game::update(float deltaTime) {
    player.update(deltaTime, window); // Actualiza la nave del jugador

    handleAsteroidSpawning(deltaTime); // Maneja la aparicion de asteroides
    updateAsteroids(deltaTime); // Actualiza la posicion de los asteroides
    updateBullets(deltaTime); // Actualiza la posicion de las balas
}

void Game::handleAsteroidSpawning(float deltaTime) {
    spawnTimer += deltaTime; // Incrementa el temporizador

    if (spawnTimer >= spawnInterval) {
        addAsteroid(); // Agrega un nuevo asteroide
        spawnTimer = 0; // Reinicia el temporizador
    }
}

void Game::updateAsteroids(float deltaTime) {
    for (auto it = asteroids.begin(); it != asteroids.end();) {
        it->update(deltaTime, window); // Actualiza la posicion del asteroide

        if (player.isCollide(*it)) {
            player.reduceHealth();
        }
        // Elimina asteroides fuera de pantalla, que colisionan con el jugador
        // o que su vida llega a cero
        if (it->isOffScreen(window) || player.isCollide(*it) || it->isDestroyed()) {
            it = asteroids.erase(it); // Elimina el asteroide del vector
        }


        if (player.isDead()) {
            window.close();
        }

        else {
            ++it; // Avanza al siguiente asteroide
        }
    }
}

void Game::updateBullets(float deltaTime) {
    for (auto it = bullets.begin(); it != bullets.end();) {
        it->update(deltaTime);

        // Colisiones de balas con asteroides
        bool bulletDestroyed = false;
        for (auto jt = asteroids.begin(); jt != asteroids.end();) {
            if (it->isCollide(*jt)) {
                jt->reduceHealth(); // Reduce la vida del asteroide
                it = bullets.erase(it); // Elimina la bala
                bulletDestroyed = true;
                break; // Sale del bucle si se destruye la bala
            }
            else {
                ++jt;
            }
        }

        // Si la bala fue destruida, no hay que hacer mas comprobaciones
        if (bulletDestroyed) continue;

        // Elimina balas fuera de pantalla
        if (it->isOffScreen(window)) {
            it = bullets.erase(it); // Elimina la bala del vector
        }
        else {
            ++it; // Avanza a la siguiente bala
        }
    }
}

void Game::render() {
    // Limoiar
    window.clear();

    // Dibujar
    background.draw(window);
    player.draw(window);
    for (Asteroid& asteroid : asteroids) asteroid.draw(window);
    for (Bullet& bullet : bullets) bullet.draw(window);

    window.display();
}

void Game::addAsteroid() {
    asteroids.emplace_back(asteroidTexture, window);
}
