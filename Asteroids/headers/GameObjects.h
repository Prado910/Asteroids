#pragma once
#include <SFML/Graphics.hpp>
using namespace std;

/**
 * @class Sprite
 * @brief Clase que representa un sprite.
 *
 * La clase `Sprite` encapsula un objeto `sf::Sprite` y su imagen correspondiente
 * (`sf::Image`), permitiendo su renderizacion en una ventana de SFML y acceso a
 * sus propiedades, como dimensiones y area de colision.
 */
class Sprite {
protected:
    sf::Sprite sprite;  ///< Objeto que se va a renderizar.
    sf::Image image;    ///< Imagen asociada al sprite.
    float height;       ///< Altura del sprite.
    float width;        ///< Anchura del sprite.

public:
    /**
     * @brief Constructor por defecto.
     *
     * Inicializa un objeto `Sprite` vacio. Este constructor debe ser
     * seguido por la asignacion de una textura antes de que el sprite
     * se pueda renderizar.
     */
    Sprite();

    /**
     * @brief Constructor que inicializa el sprite con una textura.
     *
     * Este constructor establece la textura del sprite y copia la imagen
     * asociada, asi como obtiene las dimensiones del sprite.
     *
     * @param texture La textura a utilizar para el sprite.
     */
    Sprite(sf::Texture& texture);

    /**
     * @brief Dibuja el sprite en la ventana especificada.
     *
     * Esta funcion renderiza el sprite en la ventana proporcionada.
     *
     * @param window La ventana de donde se dibuja el sprite.
     */
    void draw(sf::RenderWindow& window);

    /**
     * @brief Devuelve el area de colision del sprite.
     *
     * Esta funcion devuelve un rectangulo que representa el area de colision
     * del sprite.
     *
     * @return Un objeto `sf::FloatRect` que contiene el area de colision del sprite.
     */
    sf::FloatRect getGlobalBounds();

    /**
     * @brief Obtiene la imagen asociada al sprite.
     *
     * @return La imagen asociada al sprite como un objeto `sf::Image`.
     */
    sf::Image getImage();

    /**
     * @brief Obtiene el objeto sprite de SFML.
     *
     * @return El objeto `sf::Sprite` que representa el sprite.
     */
    sf::Sprite getSprite();
};


/**
 * @class Asteroid
 * @brief Clase que representa un asteroide en el juego.
 *
 * La clase `Asteroid` hereda de `Sprite` y define un asteroide que puede
 * moverse, rotar y determinar su posicion en la pantalla. Ademas, gestiona
 * la generacion de velocidades y posiciones iniciales aleatorias.
 */
class Asteroid : public Sprite {
private:
    float speedX;           ///< Velocidad en el eje X.
    float speedY;           ///< Velocidad en el eje Y.
    float angle;            ///< angulo actual de rotacion.
    float rotationSpeed;    ///< Velocidad de rotacion.
    float initialX;         ///< Posicion X inicial.
    float initialY;         ///< Posicion Y inicial.
    float health;           ///< Vida del asteroide

    /**
     * @brief Establece la posicion inicial fuera de la pantalla.
     *
     * Esta funcion genera una posicion aleatoria para el asteroide en uno de
     * los bordes de la ventana. El borde en el que aparecera se selecciona
     * aleatoriamente, y la posicion se ajusta segun el tamano del asteroide
     * para que no quede parcialmente visible.
     *
     * @param window La ventana utilizada para calcular los limites.
     */
    void setInitialPosition(sf::RenderWindow& window);

    /**
     * @brief Establece la velocidad inicial.
     *
     * Esta funcion calcula la velocidad del asteroide en funcion de su tamano
     * y asigna valores aleatorios a las velocidades en los ejes X e Y.
     */
    void setSpeed();

public:
    /**
     * @brief Constructor por defecto.
     *
     * Inicializa un objeto `Asteroid` vacio.
     */
    Asteroid();

    /**
     * @brief Constructor que inicializa el asteroide con una textura.
     *
     * Este constructor establece la textura del asteroide, configura su escala,
     * velocidad y posicion inicial, y ajusta el origen del sprite al centro.
     *
     * @param texture La textura a utilizar para el asteroide.
     * @param window La ventana de SFML utilizada para establecer la posicion inicial
     * y la velocidad del asteroide.
     */
    Asteroid(sf::Texture& texture, sf::RenderWindow& window);

    /**
     * @brief Actualiza el estado del asteroide.
     *
     * Esta funcion mueve y rota el asteroide en funcion del tiempo transcurrido.
     *
     * @param deltaTime El tiempo transcurrido desde la ultima actualizacion.
     * @param window La ventana donde se renderiza el asteroide.
     */
    void update(float deltaTime, sf::RenderWindow& window);

    /**
     * @brief Mueve el asteroide en funcion de su velocidad y el tiempo transcurrido.
     *
     * @param deltaTime El tiempo transcurrido desde la ultima actualizacion.
     */
    void move(float deltaTime);

    /**
     * @brief Rota el asteroide en funcion de su velocidad de rotacion.
     */
    void rotate();

    /**
     * @brief Verifica si el asteroide esta fuera de la pantalla.
     *
     * Esta funcion verifica si la posicion del asteroide se encuentra
     * fuera de los limites visibles de la ventana.
     *
     * @param window La ventana donde se verifica la posicion.
     * @return `true` si el asteroide esta fuera de la pantalla, `false` en caso contrario.
     */
    bool isOffScreen(sf::RenderWindow& window);

    /**
     * @brief Reduce la vida del asteroide cuando recibe un impacto.
     */
    void reduceHealth();

    /**
     * @brief Verifica si el asteroide ha sido destruido (vida <= 0).
     *
     * @return `true` si el asteroide esta destruido, `false` en caso contrario.
     */
    bool isDestroyed();
};


/**
 * @class Bullet
 * @brief Clase que representa una bala en el juego.
 *
 * La clase `Bullet` hereda de `Sprite` y define una bala que puede
 * moverse en una direccion especifica y verificar colisiones con asteroides.
 */
class Bullet : public Sprite {
private:
    float speed;    ///< Velocidad.
    float speedX;   ///< Velocidad en el eje X.
    float speedY;   ///< Velocidad en el eje Y.
    float angle;    ///< angulo de movimiento.


public:
    /**
     * @brief Constructor por defecto.
     *
     * Inicializa un objeto `Bullet` vacio.
     */
    Bullet();

    /**
     * @brief Constructor que inicializa la bala con una textura y un angulo.
     *
     * Este constructor establece la textura de la bala, su tamano y calcula
     * las velocidades en los ejes X e Y basandose en el angulo de disparo.
     *
     * @param texture La textura a utilizar para la bala.
     * @param angle El angulo de movimiento de la bala.
     */
    Bullet(sf::Texture& texture, float angle);

    /**
     * @brief Actualiza el estado de la bala.
     *
     * Esta funcion mueve la bala en funcion del tiempo transcurrido.
     *
     * @param deltaTime El tiempo transcurrido desde la ultima actualizacion.
     */
    void update(float deltaTime);

    /**
     * @brief Mueve la bala en funcion de su velocidad y el tiempo transcurrido.
     *
     * @param deltaTime El tiempo transcurrido desde la ultima actualizacion.
     */
    void move(float deltaTime);

    /**
     * @brief Establece la posicion inicial de la bala.
     *
     * @param pos La posicion inicial de la bala en formato de vector 2D.
     */
    void setInitialPosition(sf::Vector2f pos);

    /**
     * @brief Verifica si la bala esta fuera de la pantalla.
     *
     * Esta funcion verifica si la posicion de la bala se encuentra
     * fuera de los limites visibles de la ventana.
     *
     * @param window La ventana donde se verifica la posicion.
     * @return `true` si la bala esta fuera de la pantalla, `false` en caso contrario.
     */
    bool isOffScreen(sf::RenderWindow& window);

    /**
     * @brief Verifica si la bala colisiona con un asteroide.
     *
     * Esta funcion utiliza una colision de pixel perfecta para comprobar
     * si el area de la bala intersecta con el area del asteroide.
     *
     * @param asteroid La instancia de asteroide con la que se verifica la colision.
     * @return `true` si hay una colision, `false` en caso contrario.
     */
    bool isCollide(Asteroid& asteroid);
};


/**
 * @class SpaceShip
 * @brief Clase que representa una nave espacial en el juego.
 *
 * La clase `SpaceShip` hereda de `Sprite` y define el comportamiento
 * de una nave espacial que puede moverse y disparar balas.
 */
class SpaceShip : public Sprite {
private:
    float speed;  ///< Velocidad.
    float angle;  ///< angulo de rotaciôn.
    int health;

public:
    /**
     * @brief Constructor por defecto.
     *
     * Inicializa un objeto `SpaceShip` vacio.
     */
    SpaceShip();

    /**
     * @brief Constructor que inicializa la nave con una textura.
     *
     * Este constructor establece la textura de la nave, su posicion inicial
     * y el punto de origen al centro del sprite.
     *
     * @param texture La textura a utilizar para la nave.
     */
    SpaceShip(sf::Texture& texture);

    /**
     * @brief Actualiza el estado de la nave.
     *
     * Esta funcion mueve y rota la nave en funcion del tiempo transcurrido.
     *
     * @param deltaTime El tiempo transcurrido desde la ultima actualizacion.
     * @param window La ventana donde se encuentra la nave.
     */
    void update(float deltaTime, sf::RenderWindow& window);

    /**
     * @brief Mueve la nave en funcion de la entrada del teclado.
     *
     * Esta funcion permite que la nave se mueva en las direcciones
     * especificadas por las teclas W, A, S y D.
     *
     * @param deltaTime El tiempo transcurrido desde la ultima actualizacion.
     */
    void move(float deltaTime);

    /**
     * @brief Restringe la nave espacial dentro de los limites de la ventana.
     *
     * Esta funcion asegura que la nave no se salga de los bordes de la ventana.
     *
     * @param window La ventana donde se encuentra la nave.
     */
    void constrainToWindow(sf::RenderWindow& window);

    /**
     * @brief Rota la nave en direccion al cursor del mouse.
     *
     * Esta funcion calcula el angulo entre la posicion de la nave
     * y la posicion del mouse, ajustando la rotacion de la nave
     * para que apunte hacia el mouse.
     *
     * @param window La ventana donde se encuentra la nave.
     */
    void rotate(sf::RenderWindow& window);

    void reduceHealth();
    bool isDead();

    /**
     * @brief Verifica si la nave colisiona con un asteroide.
     *
     * Esta funcion utiliza una colision de pixel perfecta para comprobar
     * si el area de la nave intersecta con el area del asteroide.
     *
     * @param asteroid La instancia de asteroide con la que se verifica la colision.
     * @return `true` si hay una colision, `false` en caso contrario.
     */
    bool isCollide(Asteroid& asteroid);

    /**
     * @brief Dispara una bala desde la nave.
     *
     * Esta funcion crea una nueva bala, establece su posicion inicial
     * y la anade a la lista de balas en pantalla.
     *
     * @param bulletTexture La textura a utilizar para la bala.
     * @param bullets Vector que contiene las balas activas en el juego.
     */
    void shoot(sf::Texture& bulletTexture, vector<Bullet>& bullets);
};


/**
 * @class Background
 * @brief Clase que representa el fondo del juego.
 *
 * La clase `Background` hereda de `Sprite` y se utiliza para mostrar
 * el fondo del juego utilizando una textura.
 */
class Background : public Sprite {
public:
    /**
     * @brief Constructor por defecto.
     *
     * Inicializa un objeto `Background` vacio.
     */
    Background();

    /**
     * @brief Constructor que inicializa el fondo con una textura.
     *
     * Este constructor establece la textura del fondo.
     *
     * @param texture La textura a utilizar para el fondo.
     */
    Background(sf::Texture& texture);
};
