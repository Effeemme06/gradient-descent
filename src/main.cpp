
#include "Function.h"
#include "IOminimum.h"
#include "Minimum.h"
#include "Plotter.h"
#include <iostream>
#include <stdexcept>

int main() {
    try {
        std::cout << "=== Ricerca del Minimo tramite Discesa del Gradiente ===" << std::endl;

        Function func = IOminimum::readFunction();

        double x0 = IOminimum::readDouble("Inserisci coordinata iniziale x0: ");
        double y0 = IOminimum::readDouble("Inserisci coordinata iniziale y0: ");
        double step = IOminimum::readPositiveDouble("Inserisci il passo a (> 0): ");
        double threshold = IOminimum::readPositiveDouble("Inserisci la soglia T sulla norma del gradiente (> 0): ");
        int maxIterations = IOminimum::readPositiveInt("Inserisci il numero massimo di aggiornamenti N (> 0): ");

        Domain2D domain{};
        IOminimum::readInterval("x", domain.xMin, domain.xMax);
        IOminimum::readInterval("y", domain.yMin, domain.yMax);

        GradientDescentResult result = Minimum::compute(func, x0, y0, step, threshold, maxIterations);

        Plotter::show(func, domain, result.trajectory);

    } catch (const std::exception& e) {
        std::cerr << "Errore fatale: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
