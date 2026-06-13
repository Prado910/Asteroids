#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "GameObjects.h"

/**
 * @class Game
 * @brief Clase principal que representa el juego.
 *
 * La clase `Game` maneja la creacion de la ventana del juego, la gestion de
 * eventos, el ciclo de actualizacion y renderizado, asi como la logica
 * de juego que incluye el fondo, la nave, los asteroides y las balas.
 */
class Game {
private:
    sf::RenderWindow window; ///< Ventana principal del juego.
    sf::Clock clock; ///< Reloj para calcular el tiempo transcurrido.
    sf::Music music; ///< Musica de fondo.

    // Texturas precargadas
    sf::Texture backgroundTexture; ///< Textura del fondo del juego.
    sf::Texture spaceshipTexture; ///< Textura de la nave del jugador.
    sf::Texture bulletTexture; ///< Textura de las balas.
    sf::Texture asteroidTexture; ///< Textura de los asteroides.

    // Objetos
    Background background; ///< Objeto que representa el fondo del juego.
    SpaceShip player; ///< Objeto que representa la nave del jugador.
    vector<Asteroid> asteroids; ///< Vector que contiene los asteroides en el juego.
    vector<Bullet> bullets; ///< Vector que contiene las balas disparadas por el jugador.

    float spawnTimer; ///< Temporizador para el control de aparicion de asteroides.
    float spawnInterval; ///< Intervalo de tiempo entre la aparicion de asteroides.

    /**
     * @brief Carga la musica de fondo del juego.
     *
     * Este metodo carga el archivo de musica desde la ubicacion especificada y
     * verifica que se haya cargado correctamente. Si hay un error al cargar, se
     * imprime un mensaje y se termina la ejecucion del programa.
     */
    void loadMusic();

    /**
     * @brief Carga las texturas del juego.
     *
     * Este metodo carga las texturas necesarias desde archivos y verifica
     * que se hayan cargado correctamente. Si hay un error al cargar, se
     * imprime un mensaje y se termina la ejecucion del programa.
     */
    void loadTextures();

public:
    /**
     * @brief Constructor de la clase Game.
     *
     * Este constructor inicializa la ventana del juego en modo de pantalla completa,
     * carga las texturas necesarias, y establece la posicion inicial de los objetos.
     */
    Game();

    /**
     * @brief Inicia el buvle principal del juego.
     *
     * Este metodo contiene el bucle principal del juego que procesa eventos,
     * actualiza la logica del juego y renderiza el contenido en pantalla.
     */
    void run();

    /**
     * @brief Procesa los eventos de entrada del usuario.
     *
     * Este metodo maneja eventos como el cierre de la ventana y la presion de teclas,
     * incluyendo el disparo de balas al hacer clic con el boton izquierdo del raton.
     */
    void processEvents();

    /**
     * @brief Actualiza el estado del juego.
     *
     * Este metodo actualiza la logica del juego, maneja la aparicion de asteroides,
     * y actualiza las posiciones de la nave, asteroides y balas.
     *
     * @param deltaTime El tiempo transcurrido desde la ultima actualizacion.
     */
    void update(float deltaTime);

    /**
     * @brief Maneja la aparicion de asteroides.
     *
     * Este metodo controla el temporizador de aparicion de asteroides y
     * anade un nuevo asteroide si se ha alcanzado el intervalo de tiempo.
     *
     * @param deltaTime El tiempo transcurrido desde la ultima actualizacion.
     */
    void handleAsteroidSpawning(float deltaTime);

    /**
     * @brief Actualiza la posicion de los asteroides.
     *
     * Este metodo actualiza la logica y el estado de los asteroides, eliminando
     * aquellos que han salido de la pantalla o que han colisionado con el jugador.
     *
     * @param deltaTime El tiempo transcurrido desde la ultima actualizacion.
     */
    void updateAsteroids(float deltaTime);

    /**
     * @brief Actualiza la posicion de las balas.
     *
     * Este metodo actualiza la logica y el estado de las balas, eliminando
     * aquellas que han salido de la pantalla o que han colisionado con asteroides.
     *
     * @param deltaTime El tiempo transcurrido desde la ultima actualizacion.
     */
    void updateBullets(float deltaTime);

    /**
     * @brief Renderiza el contenido en la ventana del juego.
     *
     * Este metodo limpia la ventana y dibuja todos los objetos del juego,
     * incluyendo el fondo, la nave, los asteroides y las balas.
     */
    void render();

    /**
     * @brief Anade un asteroide a la lista de asteroides del juego.
     *
     * Este metodo crea un nuevo asteroide utilizando la textura precargada y
     * lo anade al vector de asteroides.
     */
    void addAsteroid();
};
