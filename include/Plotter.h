// Autore: Favaro
#ifndef PLOTTER_H
#define PLOTTER_H

#include "Function.h"
#include "Minimum.h"
#include <vector>

struct Domain2D {
    double xMin;
    double xMax;
    double yMin;
    double yMax;
};

class Plotter {

    public:

        Plotter() = delete;

        static bool show(const Function& f, const Domain2D& domain,const std::vector<Point3D>& trajectory);

};

#endif