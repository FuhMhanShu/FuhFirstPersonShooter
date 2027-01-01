# ADR-001 – native Engine-Verwendung

Status: entschieden. FuhGameEngine wird als festgepinnte CMake-Abhängigkeit eingebunden. Der Spielhost delegiert Player und Editor an bestehende Host-Schnittstellen, das Spiel erhält später eigene registrierte Module. Kein Fork des Renderers, keine doppelte Physik oder Importpipeline. Das Testlevel nutzt die bestehende moderne Dungeonerzeugung und Augen-Kamera. Keine neue technische Methode eingeführt; Entwicklungsnutzung bestehender Engine auf ausdrücklichen Auftrag; kommerzielle Freigabe offen.
