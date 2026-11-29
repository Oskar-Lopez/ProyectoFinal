#ifndef CONSTANTESFISICAS_H
#define CONSTANTESFISICAS_H

namespace Fisica {
// Paso de tiempo fijo por frame (~60 FPS, sincronizado con QTimer a 16 ms)
constexpr float DT = 0.016f;

// Constantes cinemáticas de Clark Kent / Superman (Nivel 1: Side-scroller)
constexpr float GRAVEDAD = 3200.0f;
constexpr float RESISTENCIA_AIRE_SUPERMAN = 2250.0f; // Constante k en y(t) = y0 - 0.5*(g - k)*t^2
constexpr float VELOCIDAD_CLARK = 240.0f;            // Antes 410.0f (más control al caminar)
constexpr float VELOCIDAD_SUPERMAN = 380.0f;         // Antes 660.0f (rápido pero manejable)
constexpr float IMPULSO_SALTO_CLARK = -1050.0f;
constexpr float VELOCIDAD_CAIDA_MAX = 1400.0f;
constexpr float VELOCIDAD_PLANEO_MAX = 220.0f;

// Constantes cinemáticas de Clark Kent (Nivel 2: Top-Down)
constexpr float VELOCIDAD_CLARK_TOPDOWN = 210.0f;    // Antes 310.0f (mejor precisión en pasillos)

// Peligro del Nivel 1: Fuego avanzando por detrás (px/s)
constexpr float VELOCIDAD_FUEGO_N1 = 28.0f;          // Antes 62.0f (da tiempo a explorar)

// Sistema de vidas y daño
constexpr int VIDAS_INICIALES_CLARK = 3;
constexpr float TIEMPO_INVULNERABILIDAD = 1.5f;
constexpr float IMPULSO_SALTO_DANIO = -420.0f;

// Constantes cinemáticas de Agente del Olvido (MRU)
constexpr float VELOCIDAD_AGENTE_PATRULLA = 105.0f;    // Antes 155.0f
constexpr float VELOCIDAD_AGENTE_PERSECUCION = 165.0f; // Antes 245.0f
constexpr float RADIO_VISION_AGENTE = 190.0f;

// Constantes físicas de Obstáculos (Tiro parabólico y Fricción)
constexpr float GRAVEDAD_ESCOMBRO = 480.0f;            // Antes 680.0f (caen más despacio)
constexpr float GRAVEDAD_PLANA = 980.0f;
constexpr float COEFICIENTE_FRICCION_CAJA = 0.45f;
constexpr float VELOCIDAD_EMPUJE_CAJA = 210.0f;

// Temporizador de niveles (segundos)
constexpr float TIEMPO_NIVEL_1 = 180.0f;
constexpr float TIEMPO_NIVEL_2 = 180.0f;
}

#endif // CONSTANTESFISICAS_H