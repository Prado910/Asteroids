#pragma once
#include <SFML/Graphics.hpp>

/**
 * @brief Genera un numero entero aleatorio dentro de un rango especificado.
 *
 * Esta funcion devuelve un numero entero aleatorio en el rango [min, max].
 *
 * @param min El valor minimo del rango.
 * @param max El valor maximo del rango.
 * @return Un numero entero aleatorio entre min y max.
 */
int randomInt(int min, int max);

/**
 * @brief Convierte un `sf::FloatRect` a un `sf::IntRect`.
 *
 * Esta funcion toma un rectangulo definido con valores de punto flotante (`sf::FloatRect`)
 * y lo convierte a un rectangulo con valores enteros (`sf::IntRect`).
 *
 * @param f Un rectangulo de punto flotante (`sf::FloatRect`).
 * @return Un rectangulo de enteros (`sf::IntRect`) con los valores truncados de `f`.
 */
inline sf::IntRect FToIRect(const sf::FloatRect& f);

/**
 * @brief Realiza una deteccion de colision pixel a pixel entre dos sprites.
 *
 * Esta funcion determina si existe una colision entre dos sprites en SFML usando
 * un metodo de colision "perfecta", que considera la opacidad de cada pixel en las
 * areas de superposicion. Solo detecta colision si los pixeles de ambas imagenes
 * en las posiciones superpuestas tienen valores de opacidad mayores a cero.
 *
 * @param a El primer sprite (`sf::Sprite`) para la deteccion de colision.
 * @param b El segundo sprite (`sf::Sprite`) para la deteccion de colision.
 * @param imgA La imagen (`sf::Image`) asociada al primer sprite, usada para acceder a los pixeles.
 * @param imgB La imagen (`sf::Image`) asociada al segundo sprite, usada para acceder a los pixeles.
 * @return `true` si existe una colision entre los dos sprites, `false` en caso contrario.
 */
bool PixelPerfectCollision(const sf::Sprite& a, const sf::Sprite& b,
    const sf::Image& imgA, const sf::Image& imgB);
