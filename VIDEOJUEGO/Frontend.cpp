#include <SFML/Graphics.hpp>
#include <random>
#include "motor.h"
#include <chrono>
#include <thread>
static unsigned ANCHO = 1100;
static unsigned ALTO = 900;

enum class TipoSimulacion {
    ESPACIO,
    CIELO
};


struct Estrella {
    sf::CircleShape forma;
    float brillo;
};

void dibujarTexto(
    sf::RenderWindow& ventana,
    sf::Font& fuente,
    const std::string& contenido,
    unsigned tamano,
    sf::Vector2f posicion,
    sf::Color color = sf::Color::White
) {
    sf::Text texto(fuente, contenido, tamano);
    texto.setPosition(posicion);
    texto.setFillColor(color);

    ventana.draw(texto);
}

std::vector<Estrella> generarEstrellas(){

    std::vector<Estrella> estrellas;

    std::mt19937 generador(std::random_device{}());

    std::uniform_real_distribution<float> posX(0, ANCHO);
    std::uniform_real_distribution<float> posY(0, ALTO);
    std::uniform_real_distribution<float> brillo(0.3f, 1.0f);
    std::uniform_real_distribution<float> radio(0.5f, 2.0f);

    for(int i = 0; i < 100; i ++){
        Estrella e;

        float r = radio(generador);

        e.forma.setRadius(r);
        e.forma.setPosition({posX(generador), posY(generador)});

        e.brillo = brillo(generador);

        std::uint8_t intensidad = static_cast<std::uint8_t>(255 * e.brillo);

        e.forma.setFillColor(sf::Color(intensidad, intensidad, intensidad));

        estrellas.push_back(e);
    }

    return estrellas;
}

void dibujarEspacio(sf::RenderWindow& ventana, const std::vector<Estrella>& estrellas){

    ventana.clear(sf::Color(5,7,18));
    for(const auto& e : estrellas){
        ventana.draw(e.forma);
    }
}

void dibujarCielo(sf::RenderWindow& ventana){

    ventana.clear(sf::Color(110, 175, 230));

    sf::CircleShape sol(45);
    sol.setPosition({ANCHO - 150.0f, 80.0f});
    sol.setFillColor(sf::Color(255, 255, 100));
    ventana.draw(sol);

    for(int i = 0; i < 3; i++){
        float x = 120.0f + i * 330.0f;
        float y = 130.0f + (i % 2) * 70.0f;

        sf::CircleShape nube1(27);
        sf::CircleShape nube2(35);
        sf::CircleShape nube3(27);

        nube1.setPosition({x,y});
        nube2.setPosition({x + 25,y - 15});
        nube3.setPosition({x + 55,y});

        nube1.setFillColor(sf::Color(245, 245, 245));
        nube2.setFillColor(sf::Color(245, 245, 245));
        nube3.setFillColor(sf::Color(245, 245, 245));

        ventana.draw(nube1);
        ventana.draw(nube2);
        ventana.draw(nube3);
    }

    sf::RectangleShape suelo({(float)ANCHO, 150.0f});
    suelo.setPosition({0, ALTO - 150.0f});
    suelo.setFillColor(sf::Color(70, 150, 75));
    ventana.draw(suelo);

    sf::RectangleShape linea({(float)ANCHO, 3.0f});
    linea.setPosition({0, ALTO - 150.0f});
    linea.setFillColor(sf::Color(40, 100, 45));
    ventana.draw(linea);
}

void dibujarEscenario(
    sf::RenderWindow& ventana,
    TipoSimulacion tipo,
    const std::vector<Estrella>& estrellas
){
    switch(tipo){
        case TipoSimulacion::ESPACIO:
        dibujarEspacio(ventana, estrellas);
        break;

        case TipoSimulacion::CIELO:
        dibujarCielo(ventana);
        break;

        default:
        dibujarEspacio(ventana, estrellas);
        break;
    }
}

void animarSFML(std::size_t N){

    //VENTANA
    sf::RenderWindow ventana( sf::VideoMode({ANCHO, ALTO}), "");
    ventana.setFramerateLimit(60);

    //FUENTE
    sf::Font fuente;

    if (!fuente.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        return;
    }

    //ESTRELLAS
    std::vector<Estrella> estrellas = generarEstrellas();

    //COLORES Y RADIOS
    std::vector<sf::Color> colores = {
    sf::Color(255, 90, 90),
    sf::Color(90, 170, 255),
    sf::Color(100, 255, 150),
    sf::Color(255, 220, 90)
    };

    std::vector<float> radios = {11.0f, 8.0f, 6.0f};

    //CENTRO DE CAMARA SEGUIDOR DE JUGADOR
    float camX = 0.0f;
    float camY = 0.0f;

    //ESTELAS

    std::vector<std::vector<sf::Vector2f>> estelas(N);
    bool mostrarEstelas = true;

    //REPRODUCCION
    std::size_t frame = 0;

    bool pausado = false;
    bool arrastrando = false;
    sf::Vector2f mouseAnterior{};
    
    std::size_t ultimoFrameEstela = static_cast<std::size_t>(-1);

    //PRINCIPAL

    while(ventana.isOpen()){
        //EVENTOS

        while(const std::optional evento = ventana.pollEvent()){
            if(evento->is<sf::Event::Closed>()) {
                ventana.close();
            }

            //RESIZE

            if(const auto* resized = evento->getIf<sf::Event::Resized>()) {
                ANCHO = resized->size.x;
                ALTO = resized->size.y;

                sf::View view(sf::FloatRect({0.0f, 0.0f}, {(float)ANCHO, (float)ALTO}));

                ventana.setView(view);

                estrellas = generarEstrellas();
            }

            //TECLADO

            if(const auto* tecla = evento->getIf<sf::Event::KeyPressed>()) {

                switch(tecla->code) {
                    
                    case sf::Keyboard::Key::Escape:
                        pausado = !pausado;
                        break;

                    case sf::Keyboard::Key::E:
                    //conexion a otro codigo
                    bool algo = true;
                        haceralgo(algo);
                        break;

                    case sf::Keyboard::Key::G:
                    //conexion a otro codigo
                    bool fuera(true);
                    salir(fuera);
                    break;

                    case sf::Mouse::Button::Left:
                    bool shoot = true;
                    if(nave.cargada){

                        disparar(shoot);
                        nave.cargada = false;
                        this_thread::sleep_for(std::chrono::milliseconds(1000));
                        nave.cargada = true;
                    }

                        break;

                    case sf::Keyboard::Key::W:
                    break;

                    case sf::Keyboard::Key::A:
                    break;

                    case sf::Keyboard::Key::S:
                    break;

                    case sf::Keyboard::Key::D:
                    break;

                    case sf::Keyboard::Key::Left:
                    break;

                    case sf::Keyboard::Key::Up:
                    break;

                    case sf::Keyboard::Key::Right:
                    break;

                    case sf::Keyboard::Key::Down:
                    break;
            

                }
            }

            if(const auto* presionado = evento->getIf<sf::Event::MouseButtonPressed>()){

                if(presionado->button == sf::Mouse::Button::Left) {
                    arrastrando = true;
                    mouseAnterior = ventana.mapPixelToCoords(presionado->position);
                }
            }

            if(const auto* soltado = evento->getIf<sf::Event::MouseButtonReleased>()) {

                if(soltado->button == sf::Mouse::Button::Left) {
                    arrastrando = false;
                }
            }

            if(!ventana.isOpen())
            break;

            if( mostrarEstelas && frame != ultimoFrameEstela) {

                for(std::size_t i = 0; i < N; i ++) {
                    if(6 * i + 1 >= Y.size())
                    continue;
                    
                    float x = static_cast<float>(Y[6 * i]);
                    float y = static_cast<float>(Y[6 * i + 1]);

                    estelas[i].push_back({x, y});

                    if(estelas[i].size() > 1500)
                        estelas[i].erase(estelas[i].begin());
                }

                ultimoFrameEstela = frame;
            }

            //DIBUJAR FONDO

            dibujarEscenario(ventana, TipoSimulacion::ESPACIO, estrellas);

            if(mostrarEstelas){

                for(std::size_t i = 0; i < N; i ++){

                    if(estelas[i].size() < 2)
                    continue;

                    sf::Color c = colores[i % colores.size()];

                    sf::VertexArray linea(sf::PrimitiveType::LineStrip);

                    std::size_t total = estelas[i].size();

                    for(std::size_t k = 0; k < total; k++){

                        float px = ANCHO / 2.0f + (estelas[i][k].x - camX);
                        float py = ALTO / 2.0f - (estelas[i][k].y - camY);

                        float alpha = 30.0f + 200.0f * (static_cast<float>(k) / static_cast<float>(total));

                        linea.append(sf::Vertex({px, py}, sf::Color(c.r, c.g, c.b, static_cast<std::uint8_t>(alpha))));

                        ventana.draw(linea);
                    }
                }

            }

        }
    }
    
}