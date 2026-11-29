#include "MainWindow.h"
#include <QPainter>
#include <QFont>
#include <QString>
#include <QLinearGradient>
#include <QImage>
#include <QTransform>
#include <QMessageBox>
#include <stdexcept>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    estadoActual(EstadoJuego::MENU),
    timerJuego(new QTimer(this)),
    nivelActual(1),
    teclaIzquierda(false),
    teclaDerecha(false),
    teclaArriba(false),
    teclaAbajo(false) {

    setFixedSize(Nivel::ANCHO_ESCENARIO, Nivel::ALTO_ESCENARIO);
    setWindowTitle("Proyecto Final - Clark Kent: El Último Trayecto");

    try {
        cargarSprites();
    } catch (const std::exception &e) {
        QMessageBox::warning(this, "Aviso de Recursos",
                             QString("Se detectó un problema al cargar assets: %1\nSe usarán gráficos vectoriales de respaldo.")
                                 .arg(e.what()));
    }

    connect(timerJuego, &QTimer::timeout, this, &MainWindow::actualizarJuego);
    timerJuego->start(16);
}

QPixmap MainWindow::prepararSpriteTransparente(const QString &ruta) {
    QPixmap pix(ruta);
    if (pix.isNull()) {
        throw std::runtime_error(("No se pudo cargar el recurso grafico: " + ruta).toStdString());
    }
    QImage img = pix.toImage().convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < img.height(); ++y) {
        QRgb *linea = reinterpret_cast<QRgb *>(img.scanLine(y));
        for (int x = 0; x < img.width(); ++x) {
            QColor c(linea[x]);
            if (c.red() > 235 && c.green() > 235 && c.blue() > 235) {
                linea[x] = qRgba(255, 255, 255, 0);
            }
        }
    }
    return QPixmap::fromImage(img);
}

void MainWindow::cargarSprites() {
    spriteFondoBogota = QPixmap(":/assets/fondo_bogota.png");
    spriteFondoTeatro = QPixmap(":/assets/fondo_teatro_colon.png");

    if (spriteFondoBogota.isNull() || spriteFondoTeatro.isNull()) {
        throw std::runtime_error("Faltan fondos principales en recursos.qrc");
    }

    spriteClarkDer = prepararSpriteTransparente(":/assets/clark_kent.png");
    spriteClarkIzq = spriteClarkDer.transformed(QTransform().scale(-1, 1));

    spriteSupermanDer = prepararSpriteTransparente(":/assets/superman.png");
    spriteSupermanIzq = spriteSupermanDer.transformed(QTransform().scale(-1, 1));

    spriteAgenteDer = prepararSpriteTransparente(":/assets/agente.png");
    spriteAgenteIzq = spriteAgenteDer.transformed(QTransform().scale(-1, 1));

    spriteCaja = prepararSpriteTransparente(":/assets/caja.png");
    spriteEscombro = prepararSpriteTransparente(":/assets/escombro.png");
    spriteDocumento = prepararSpriteTransparente(":/assets/documento.png");
}

void MainWindow::limpiarTeclas() {
    teclaIzquierda = false;
    teclaDerecha = false;
    teclaArriba = false;
    teclaAbajo = false;
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    if (event->isAutoRepeat()) {
        return;
    }

    if (estadoActual == EstadoJuego::MENU) {
        if (event->key() == Qt::Key_1) {
            nivelActual.setDificultad(Dificultad::NORMAL);
            update();
            return;
        }
        if (event->key() == Qt::Key_2) {
            nivelActual.setDificultad(Dificultad::DIFICIL);
            update();
            return;
        }
    }

    if (estadoActual == EstadoJuego::MENU ||
        estadoActual == EstadoJuego::VICTORIA ||
        estadoActual == EstadoJuego::GAME_OVER) {
        if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
            limpiarTeclas();
            try {
                nivelActual.cargarNivel(1);
                estadoActual = EstadoJuego::JUGANDO;
            } catch (const std::out_of_range &e) {
                QMessageBox::critical(this, "Error de Nivel", e.what());
            }
            update();
        }
        return;
    }

    if (estadoActual == EstadoJuego::TRANSICION_NIVEL) {
        if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
            limpiarTeclas();
            nivelActual.avanzarSiguienteNivel();
            estadoActual = EstadoJuego::JUGANDO;
            update();
        }
        return;
    }

    ClarkKent *jugador = nivelActual.getJugador();

    switch (event->key()) {
    case Qt::Key_A:
    case Qt::Key_Left:
        teclaIzquierda = true;
        break;
    case Qt::Key_D:
    case Qt::Key_Right:
        teclaDerecha = true;
        break;
    case Qt::Key_W:
    case Qt::Key_Up:
        teclaArriba = true;
        if (!jugador->esModoTopDown()) {
            if (jugador->estaEnSuelo()) {
                jugador->saltar();
            } else if (jugador->estaTransformado()) {
                jugador->setPlaneando(true);
            }
        }
        break;
    case Qt::Key_Space:
        if (!jugador->esModoTopDown()) {
            if (jugador->estaEnSuelo()) {
                jugador->saltar();
            } else if (jugador->estaTransformado()) {
                jugador->setPlaneando(true);
            }
        }
        break;
    case Qt::Key_S:
    case Qt::Key_Down:
        teclaAbajo = true;
        break;
    case Qt::Key_T:
    case Qt::Key_Shift:
        if (!jugador->esModoTopDown()) {
            jugador->transformarse();
        } else {
            jugador->activarvisionRayosX();
        }
        break;
    case Qt::Key_X:
        if (jugador->esModoTopDown()) {
            jugador->activarvisionRayosX();
        }
        break;
    case Qt::Key_R:
        limpiarTeclas();
        nivelActual.reiniciarNivel();
        break;
    case Qt::Key_Escape:
        limpiarTeclas();
        estadoActual = EstadoJuego::MENU;
        break;
    default:
        QMainWindow::keyPressEvent(event);
    }
}

void MainWindow::keyReleaseEvent(QKeyEvent *event) {
    if (event->isAutoRepeat()) {
        return;
    }

    ClarkKent *jugador = nivelActual.getJugador();

    switch (event->key()) {
    case Qt::Key_A:
    case Qt::Key_Left:
        teclaIzquierda = false;
        break;
    case Qt::Key_D:
    case Qt::Key_Right:
        teclaDerecha = false;
        break;
    case Qt::Key_W:
    case Qt::Key_Up:
        teclaArriba = false;
        if (!jugador->esModoTopDown()) {
            jugador->setPlaneando(false);
        }
        break;
    case Qt::Key_Space:
        if (!jugador->esModoTopDown()) {
            jugador->setPlaneando(false);
        }
        break;
    case Qt::Key_S:
    case Qt::Key_Down:
        teclaAbajo = false;
        break;
    default:
        QMainWindow::keyReleaseEvent(event);
    }
}

void MainWindow::actualizarJuego() {
    if (estadoActual == EstadoJuego::JUGANDO) {
        ClarkKent *jugador = nivelActual.getJugador();

        if (teclaIzquierda && !teclaDerecha) {
            jugador->moverIzquierda();
        } else if (teclaDerecha && !teclaIzquierda) {
            jugador->moverDerecha();
        } else {
            jugador->detenerHorizontal();
        }

        if (jugador->esModoTopDown()) {
            if (teclaArriba && !teclaAbajo) {
                jugador->moverArriba();
            } else if (teclaAbajo && !teclaArriba) {
                jugador->moverAbajo();
            } else {
                jugador->detenerVertical();
            }
        }

        nivelActual.actualizar();

        if (nivelActual.verificarDerrota()) {
            limpiarTeclas();
            estadoActual = EstadoJuego::GAME_OVER;
        } else if (nivelActual.verificarVictoria()) {
            limpiarTeclas();
            if (nivelActual.getNumeroNivel() == 1) {
                estadoActual = EstadoJuego::TRANSICION_NIVEL;
            } else {
                estadoActual = EstadoJuego::VICTORIA;
            }
        }
    }

    update();
}

void MainWindow::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

    painter.fillRect(rect(), QColor(24, 28, 38));

    if (estadoActual == EstadoJuego::MENU) {
        if (!spriteFondoBogota.isNull()) {
            painter.drawPixmap(rect(), spriteFondoBogota);
            painter.fillRect(rect(), QColor(15, 18, 28, 175));
        }
        painter.setPen(Qt::white);
        painter.setFont(QFont("Arial", 28, QFont::Bold));
        painter.drawText(rect().adjusted(0, -60, 0, -60), Qt::AlignCenter,
                         "CLARK KENT: EL ÚLTIMO TRAYECTO");

        painter.setFont(QFont("Arial", 16, QFont::Bold));
        painter.setPen(QColor(245, 205, 80));
        painter.drawText(rect().adjusted(0, 30, 0, 30), Qt::AlignCenter,
                         QString("Dificultad actual: %1   (Presiona [1] Normal  |  [2] Difícil)")
                             .arg(nivelActual.getNombreDificultad()));

        painter.setPen(Qt::white);
        painter.setFont(QFont("Arial", 20, QFont::Bold));
        painter.drawText(rect().adjusted(0, 110, 0, 110), Qt::AlignCenter,
                         "Presiona ENTER para comenzar");
        return;
    }

    if (estadoActual == EstadoJuego::TRANSICION_NIVEL) {
        painter.setPen(QColor(245, 200, 60));
        painter.setFont(QFont("Arial", 26, QFont::Bold));
        painter.drawText(rect(), Qt::AlignCenter,
                         "¡DOCUMENTO A SALVO!\nNIVEL 1 COMPLETADO\n\nSiguiente: Nivel 2 - La Firma (Teatro Colón)\nUsa W/A/S/D para infiltrarte y [T] para Visión de Rayos X\n\nPresiona ENTER para continuar");
        return;
    }

    if (estadoActual == EstadoJuego::VICTORIA) {
        painter.setPen(QColor(80, 220, 130));
        painter.setFont(QFont("Arial", 30, QFont::Bold));
        painter.drawText(rect(), Qt::AlignCenter,
                         "¡MISIÓN CUMPLIDA EN EL TEATRO COLÓN!\n\nPresiona ENTER para volver a jugar");
        return;
    }

    if (estadoActual == EstadoJuego::GAME_OVER) {
        painter.setPen(QColor(235, 75, 75));
        painter.setFont(QFont("Arial", 30, QFont::Bold));
        painter.drawText(rect(), Qt::AlignCenter,
                         "¡MISIÓN FALLIDA!\n\nPresiona ENTER para reintentar desde el Nivel 1");
        return;
    }

    const int numNivel = nivelActual.getNumeroNivel();
    ClarkKent *jugador = nivelActual.getJugador();
    const bool rayosXActivos = (numNivel == 2) && jugador->tienevisionRayosX();

    if (numNivel == 1) {
        if (!spriteFondoBogota.isNull()) {
            painter.drawPixmap(0, 70, Nivel::ANCHO_ESCENARIO, Nivel::NIVEL_SUELO - 70, spriteFondoBogota);
        }

        painter.fillRect(0, Nivel::NIVEL_SUELO, Nivel::ANCHO_ESCENARIO,
                         Nivel::ALTO_ESCENARIO - Nivel::NIVEL_SUELO, QColor(45, 50, 60));
        painter.fillRect(0, Nivel::NIVEL_SUELO, Nivel::ANCHO_ESCENARIO, 6, QColor(125, 135, 150));

        for (const QRect &plat : nivelActual.getEstructuras()) {
            painter.fillRect(plat, QColor(65, 75, 92, 235));
            painter.fillRect(plat.x(), plat.y(), plat.width(), 5, QColor(175, 190, 210));
        }
    } else {
        QRect areaTeatro(48, 92, Nivel::ANCHO_ESCENARIO - 96, 596);
        if (!spriteFondoTeatro.isNull()) {
            painter.drawPixmap(areaTeatro, spriteFondoTeatro);
        } else {
            painter.fillRect(areaTeatro, QColor(58, 24, 32));
        }
        painter.setPen(QPen(QColor(180, 145, 75), 4));
        painter.drawRect(areaTeatro);
        painter.setPen(Qt::NoPen);

        QColor colorMuro = rayosXActivos ? QColor(80, 190, 220, 75) : QColor(115, 85, 48, 235);
        for (const QRect &muro : nivelActual.getEstructuras()) {
            painter.fillRect(muro, colorMuro);
            painter.setPen(QPen(rayosXActivos ? QColor(110, 235, 255, 200) : QColor(200, 165, 90),
                                rayosXActivos ? 1 : 2,
                                rayosXActivos ? Qt::DashLine : Qt::SolidLine));
            painter.drawRect(muro);
            painter.setPen(Qt::NoPen);
        }
    }

    QRect meta = nivelActual.getMetaNivel();
    QColor colorMeta = nivelActual.salidaAbierta() ? QColor(50, 205, 110, 210) : QColor(110, 110, 120, 190);
    painter.fillRect(meta, colorMeta);
    painter.setPen(QPen(Qt::white, 2));
    painter.drawRect(meta);
    painter.setPen(Qt::NoPen);

    for (const QRect &pista : nivelActual.getPistas()) {
        QRect areaDoc = pista.adjusted(-6, -6, 6, 6);
        if (!spriteDocumento.isNull()) {
            painter.drawPixmap(areaDoc, spriteDocumento);
        } else {
            painter.setBrush(QColor(245, 200, 60));
            painter.drawEllipse(pista);
        }
        if (rayosXActivos) {
            painter.setPen(QPen(QColor(110, 255, 220), 2));
            painter.drawEllipse(areaDoc.adjusted(-3, -3, 3, 3));
            painter.setPen(Qt::NoPen);
        }
    }

    for (const Obstaculo *obs : nivelActual.getObstaculos()) {
        QRect hbObs = obs->getHitbox();
        if (obs->causaDanio()) {
            if (!spriteEscombro.isNull()) {
                painter.drawPixmap(hbObs.adjusted(-6, -6, 6, 6), spriteEscombro);
            } else {
                painter.setBrush(QColor(235, 130, 45));
                painter.drawEllipse(hbObs);
            }
        } else if (obs->esSolido()) {
            if (!spriteCaja.isNull()) {
                painter.drawPixmap(hbObs, spriteCaja);
            } else {
                painter.fillRect(hbObs, QColor(165, 115, 65));
            }
        }
    }

    for (const AgenteDelOlvido *agente : nivelActual.getEnemigos()) {
        QRect hitboxAgente = agente->getHitbox();
        const QPixmap &spriteAgente = agente->estaMirandoDerecha() ? spriteAgenteDer : spriteAgenteIzq;

        if (!spriteAgente.isNull()) {
            painter.drawPixmap(hitboxAgente.adjusted(-6, -4, 6, 2), spriteAgente);
        } else {
            painter.fillRect(hitboxAgente, agente->estaEnPersecucion() ? QColor(215, 55, 65) : QColor(135, 65, 175));
        }

        if (rayosXActivos || agente->estaEnPersecucion()) {
            painter.setPen(QPen(rayosXActivos ? QColor(110, 255, 230) : QColor(255, 70, 70), 2));
            painter.drawRect(hitboxAgente.adjusted(-2, -2, 2, 2));
            painter.setPen(Qt::NoPen);
        }
    }

    QRect hitbox = jugador->getHitbox();
    if (jugador->estaInvulnerable()) {
        painter.setOpacity(0.55);
    }

    if (jugador->estaTransformado()) {
        const QPixmap &spriteSup = jugador->estaMirandoDerecha() ? spriteSupermanDer : spriteSupermanIzq;
        if (!spriteSup.isNull()) {
            QRect rectSuperman = jugador->estaPlaneando()
            ? hitbox.adjusted(-24, 6, 24, -6)
            : hitbox.adjusted(-16, -4, 16, 4);
            painter.drawPixmap(rectSuperman, spriteSup);
        } else {
            painter.fillRect(hitbox, QColor(25, 95, 235));
        }
    } else {
        const QPixmap &spriteClark = jugador->estaMirandoDerecha() ? spriteClarkDer : spriteClarkIzq;
        if (!spriteClark.isNull()) {
            painter.drawPixmap(hitbox.adjusted(-8, -4, 8, 2), spriteClark);
        } else {
            painter.fillRect(hitbox, QColor(55, 105, 175));
        }
    }
    painter.setOpacity(1.0);

    if (rayosXActivos) {
        painter.setPen(QPen(QColor(100, 245, 255, 200), 2));
        painter.drawEllipse(hitbox.adjusted(-10, -10, 10, 10));
        painter.setPen(Qt::NoPen);
    }

    if (numNivel == 1) {
        int anchoFuego = static_cast<int>(nivelActual.getPosicionFuegoX());
        if (anchoFuego > 0) {
            QLinearGradient gradFuego(0, 0, anchoFuego, 0);
            gradFuego.setColorAt(0.0, QColor(190, 30, 15, 235));
            gradFuego.setColorAt(0.75, QColor(245, 110, 20, 220));
            gradFuego.setColorAt(1.0, QColor(255, 215, 60, 245));
            painter.fillRect(0, 70, anchoFuego, Nivel::NIVEL_SUELO - 70, gradFuego);
        }
    }

    // HUD Superior
    painter.fillRect(0, 0, Nivel::ANCHO_ESCENARIO, 70, QColor(18, 22, 30));
    painter.setPen(Qt::white);
    painter.setFont(QFont("Monospace", 10));
    QString textoControles = (numNivel == 1)
                                 ? "Controles: [A/D] Mover | [W/Espacio] Saltar/Planear | [T/Shift] Superman | [R] Reiniciar"
                                 : "Controles: [W/A/S/D] Mover/Empujar | [T/X] Rayos X | [R] Reiniciar | [ESC] Menú";
    painter.drawText(20, 26, QString("%1 [%2]  |  %3")
                                 .arg(nivelActual.getTituloNivel(), nivelActual.getNombreDificultad(), textoControles));

    QString estadoPoder = (numNivel == 1)
                              ? (jugador->estaTransformado() ? (jugador->estaPlaneando() ? "SUPERMAN (PLANEANDO)" : "SUPERMAN") : "CLARK KENT")
                              : (rayosXActivos ? "RAYOS X: ON" : "RAYOS X: OFF");
    painter.drawText(20, 52, QString("Vidas: %1/%2 | Pistas: %3/%4 | Tiempo: %5s | Modo: %6 | Salida: %7")
                                 .arg(jugador->getVidas())
                                 .arg(jugador->getVidasMaximas())
                                 .arg(nivelActual.getPistasRecogidas())
                                 .arg(nivelActual.getTotalPistas())
                                 .arg(nivelActual.getTiempoRestante())
                                 .arg(estadoPoder)
                                 .arg(nivelActual.salidaAbierta() ? "ABIERTA" : "BLOQUEADA"));
}