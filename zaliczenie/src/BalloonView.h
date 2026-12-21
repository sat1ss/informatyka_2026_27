#pragma once
#include "Global.h"
#include "Balloon.h"
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/ConvexShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Transform.hpp>


// Uwaga: tę część dotyczącą wyglądu balonu wygenerowało AI.
class BalloonView {
    sf::CircleShape envelope;      // czasza balonu
    sf::CircleShape stripe;        // pionowy pas na czaszy
    sf::ConvexShape envelopeBottom; // zwężenie czaszy w dół
    sf::RectangleShape burner;     // palnik pod czaszą

    sf::ConvexShape leftRope;
    sf::ConvexShape rightRope;

    sf::RectangleShape basket;
    sf::RectangleShape basketRim;

    static sf::ConvexShape makeBeam(sf::Vector2f a, sf::Vector2f b, float halfThickness, sf::Color color) {
        sf::ConvexShape beam(4);
        const sf::Vector2f offset = {halfThickness, 0.f};
        beam.setPoint(0, a - offset);
        beam.setPoint(1, a + offset);
        beam.setPoint(2, b + offset);
        beam.setPoint(3, b - offset);
        beam.setFillColor(color);
        return beam;
    }

    public:
        BalloonView(const Balloon& balloon) {
            const float w = balloon.getWidth() * pixelsPerMeter;
            const float h = balloon.getHeight() * pixelsPerMeter;
            const float hw = w * 0.5f;
            const float hh = h * 0.5f;

            const sf::Color red(214, 64, 58);
            const sf::Color yellow(245, 196, 66);
            const sf::Color wicker(150, 100, 50);
            const sf::Color wickerDark(100, 65, 30);
            const sf::Color rope(200, 190, 170);

            // Czasza: koło o średnicy równej szerokości balonu, na samej górze
            envelope.setRadius(hw);
            envelope.setOrigin({hw, hw});
            envelope.setPosition({0.f, -hh + hw});
            envelope.setFillColor(red);

            // Pionowy pas: to samo koło, ściśnięte w poziomie
            stripe.setRadius(hw);
            stripe.setOrigin({hw, hw});
            stripe.setPosition({0.f, -hh + hw});
            stripe.setScale({0.4f, 1.f});
            stripe.setFillColor(yellow);

            // Dolna część czaszy zwęża się do palnika
            const float neckY = -hh + h * 0.60f;
            envelopeBottom.setPointCount(4);
            envelopeBottom.setPoint(0, {-hw * 0.92f, -hh + h * 0.30f});
            envelopeBottom.setPoint(1, { hw * 0.92f, -hh + h * 0.30f});
            envelopeBottom.setPoint(2, { w * 0.12f, neckY});
            envelopeBottom.setPoint(3, {-w * 0.12f, neckY});
            envelopeBottom.setFillColor(red);

            // Palnik
            burner.setSize({w * 0.20f, h * 0.04f});
            burner.setOrigin({burner.getSize().x * 0.5f, 0.f});
            burner.setPosition({0.f, neckY});
            burner.setFillColor(sf::Color(90, 90, 100));

            // Kosz: na samym dole, dotyka y = +hh
            const float basketW = w * 0.50f;
            const float basketH = h * 0.18f;
            basket.setSize({basketW, basketH});
            basket.setOrigin({basketW * 0.5f, basketH});
            basket.setPosition({0.f, hh});
            basket.setFillColor(wicker);
            basket.setOutlineThickness(-1.f);
            basket.setOutlineColor(wickerDark);

            basketRim.setSize({basketW, h * 0.03f});
            basketRim.setOrigin({basketW * 0.5f, 0.f});
            basketRim.setPosition({0.f, hh - basketH});
            basketRim.setFillColor(wickerDark);

            // Liny od palnika do rogów kosza
            const float ropeTopY = neckY + h * 0.04f;
            const float ropeBottomY = hh - basketH;
            leftRope = makeBeam({-w * 0.10f, ropeTopY}, {-basketW * 0.45f, ropeBottomY}, 0.8f, rope);
            rightRope = makeBeam({w * 0.10f, ropeTopY}, {basketW * 0.45f, ropeBottomY}, 0.8f, rope);
        }


        void draw(sf::RenderTarget& target, const Balloon& balloon) const {
            sf::Transform transform;
            transform.translate({balloon.getX() * pixelsPerMeter, balloon.getY() * pixelsPerMeter});
            const sf::RenderStates states(transform);

            target.draw(leftRope, states);
            target.draw(rightRope, states);
            target.draw(basket, states);
            target.draw(basketRim, states);

            target.draw(envelopeBottom, states);
            target.draw(envelope, states);
            target.draw(stripe, states);
            target.draw(burner, states);
        }
};
