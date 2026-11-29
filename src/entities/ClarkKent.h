#ifndef CLARKKENT_H
#define CLARKKENT_H

#include "Personaje.h"
#include <QRect>
#include <QVector>

class ClarkKent : public Personaje {
private:
    float posX;
    float posY;
    float vx;
    float vy;
    float velocidadMovimiento;
    float fuerzaSalto;
    float gravedad;
    bool enSuelo;
    bool mirandoDerecha;
    bool modoTopDown;

    bool esSuperman;
    bool planeando;
    bool visionRayosX;

    int vidasMaximas;
    float tiempoInvulnerable;

public:
    ClarkKent(int xInicial = 120, int yInicial = 500, int ancho = 46, int alto = 76);

    void actualizar() override;
    void moverse() override;
    void actualizar(int limiteAnchoPantalla, int ySuelo, const QVector<QRect> &plataformas = {});

    void setModoTopDown(bool activar);
    bool esModoTopDown() const;
    void setPosicion(int nuevoX, int nuevoY);

    void moverIzquierda();
    void moverDerecha();
    void moverArriba();
    void moverAbajo();
    void detenerHorizontal();
    void detenerVertical();
    void saltar();
    void transformarse();
    void setPlaneando(bool activar);
    void activarvisionRayosX();

    void recibirDanio(int cantidad = 1);
    void reiniciarPosicion(int xInicial = 120, int yInicial = 500);

    QRect getHitbox() const;
    float getVx() const;
    float getVy() const;
    bool estaEnSuelo() const;
    bool estaMirandoDerecha() const;
    bool estaInvulnerable() const;
    bool estaVivo() const;
    bool estaTransformado() const;
    bool estaPlaneando() const;
    bool tienevisionRayosX() const;
    int getVidas() const;
    int getVidasMaximas() const;
    int getX() const;
    int getY() const;
};

#endif // CLARKKENT_H
