#ifndef AGENTEDELOLVIDO_H
#define AGENTEDELOLVIDO_H

#include <QRect>
#include <vector>
#include "Entidad.h"
#include "ClarkKent.h"

enum class EstadoIA { PATRULLA, PERSECUCION, BUSQUEDA };

class AgenteDelOlvido : public Entidad {
private:
    float velocidadBase;
    float velocidadPersecucion;
    float radioVision;
    int contadorEvasiones;
    std::vector<float> historialDistancias; // Memoria de encuentros para aprendizaje
    EstadoIA estadoActual;

    float limiteMin;
    float limiteMax;
    float direccion;
    bool patrullaVertical;

public:
    AgenteDelOlvido(float x = 400.0f, float y = 300.0f,
                    float limMin = 260.0f, float limMax = 540.0f,
                    bool vertical = false);

    // 4 fases explícitas del Agente Inteligente
    void percibirEntorno(const ClarkKent& jugador);
    void razonar();
    void actuar();
    void aprender(float distanciaEvadida = 0.0f);

    void actualizar() override;
    void aplicarFactorDificultad(float multiplicador);

    QRect getHitbox() const;
    bool estaEnPersecucion() const;
    bool estaMirandoDerecha() const;
    int getContadorEvasiones() const { return contadorEvasiones; }
};

#endif // AGENTEDELOLVIDO_H