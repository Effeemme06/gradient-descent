// Autore: Favaro
#include "Plotter.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>
#include <limits>
#include <iostream>

namespace {

    struct GridVertex{
        double x;
        double y;
        double z;
        bool valid;
    };

    struct Triangle{
        Point3D a;
        Point3D b;
        Point3D c;
    };

    struct ViewState{
        double rotX;
        double rotZ;
        double zoom;
    };

    void framebufferSizeCallback(GLFWwindow*, int width, int height){
        glViewport(0, 0, width, height);
    }

    // funzione per la gestione dei tasti
    void keyCallback(GLFWwindow* window, int key, int, int action, int){

        if(action != GLFW_PRESS && action != GLFW_REPEAT){
            return;
        }

        if(key == GLFW_KEY_ESCAPE){
            glfwSetWindowShouldClose(window, GLFW_TRUE);
            return;
        }

        // Recupera lo stato 
        ViewState* state = static_cast<ViewState*>(glfwGetWindowUserPointer(window));

        if (!state){
            return;
        }

        switch(key){

            case GLFW_KEY_LEFT: //freccia sx
            case GLFW_KEY_A: //a
                state->rotZ -= 5.0;
                break;

            case GLFW_KEY_RIGHT: // frecia dx
            case GLFW_KEY_D: //d
                state->rotZ += 5.0;
                break;

            case GLFW_KEY_UP: //freccia su
            case GLFW_KEY_W: //w
                state->rotX = std::min(0.0, state->rotX + 5.0);
                break;

            case GLFW_KEY_DOWN: //freccia giù
            case GLFW_KEY_S: //s
                state->rotX = std::max(-89.0, state->rotX - 5.0); // limite per non ribaltare l'imagine
                break;

            case GLFW_KEY_RIGHT_BRACKET:
            case GLFW_KEY_KP_ADD:
                state->zoom = std::min(3.0, state->zoom * 1.1);
                break;

            case GLFW_KEY_SLASH:
            case GLFW_KEY_KP_SUBTRACT:
                state->zoom = std::max(0.3, state->zoom / 1.1);
                break;

            default:
                break;

        }
    }

    bool isInDomain(const Point3D& pt, const Domain2D& dom){
        return (pt.x >= dom.xMin && pt.x <= dom.xMax && pt.y >= dom.yMin && pt.y <= dom.yMax && std::isfinite(pt.z));
    }

    // trasforma le coordinate dal dominio al cubo [-1,1]x[-1,1]x[-1,1]
    Point3D normalizePoint(double x, double y, double z, const Domain2D& dom, double zMin, double zRange){

        double nx = ((x - dom.xMin) / (dom.xMax - dom.xMin))*2.0-1.0;
        double ny = ((y - dom.yMin) / (dom.yMax - dom.yMin))*2.0-1.0;
        double nz = (zRange > 1e-12) ? (((z - zMin) / zRange)*2.0-1.0) : 0.0;

        return {nx, ny, nz};

    }

    // griglia dietro la funzione
    void drawBoundingBox(){

        const int divisions = 4; // 4*4 quadrati
        const double step = 2.0 / divisions;

        // grigio dello sfondo
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);

        glColor4f(0.88f, 0.88f, 0.90f, 0.45f);

        glBegin(GL_QUADS);

            // Piano orizz.
            glVertex3d(-1.0, -1.0, -1.0);
            glVertex3d( 1.0, -1.0, -1.0);
            glVertex3d( 1.0,  1.0, -1.0);
            glVertex3d(-1.0,  1.0, -1.0);

            // Piano vert.
            glVertex3d(-1.0, -1.0, -1.0);
            glVertex3d(-1.0,  1.0, -1.0);
            glVertex3d(-1.0,  1.0,  1.0);
            glVertex3d(-1.0, -1.0,  1.0);

            // Piano lat.
            glVertex3d(-1.0,  1.0, -1.0);
            glVertex3d( 1.0,  1.0, -1.0);
            glVertex3d( 1.0,  1.0,  1.0);
            glVertex3d(-1.0,  1.0,  1.0);

        glEnd();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);

        // disegno griglia
        glColor3f(0.75f, 0.75f, 0.78f);
        glLineWidth(1.0f);
        
        glBegin(GL_LINES);
        
        for(int i=0; i<=divisions; ++i){

            double p = -1.0 + i * step;

            // Griglia sul piano inferiore (z = -1)
            glVertex3d(p, -1.0, -1.0); glVertex3d(p,  1.0, -1.0);
            glVertex3d(-1.0, p, -1.0); glVertex3d( 1.0, p, -1.0);

            // Griglia sul piano x = -1
            glVertex3d(-1.0, p, -1.0); glVertex3d(-1.0, p,  1.0);
            glVertex3d(-1.0, -1.0, p); glVertex3d(-1.0,  1.0, p);

            // Griglia sul piano y = 1
            glVertex3d(p,  1.0, -1.0); glVertex3d(p,  1.0,  1.0);
            glVertex3d(-1.0,  1.0, p); glVertex3d( 1.0,  1.0, p);

        }

        glEnd();

        // bordi esterni
        glColor3f(0.55f, 0.55f, 0.60f);

        glLineWidth(1.5f);

        glBegin(GL_LINES);

            glVertex3d(-1.0, -1.0, -1.0); glVertex3d( 1.0, -1.0, -1.0);
            glVertex3d( 1.0, -1.0, -1.0); glVertex3d( 1.0,  1.0, -1.0);
            glVertex3d( 1.0,  1.0, -1.0); glVertex3d(-1.0,  1.0, -1.0);
            glVertex3d(-1.0,  1.0, -1.0); glVertex3d(-1.0, -1.0, -1.0);

            glVertex3d(-1.0, -1.0, -1.0); glVertex3d(-1.0, -1.0,  1.0);
            glVertex3d(-1.0,  1.0, -1.0); glVertex3d(-1.0,  1.0,  1.0);
            glVertex3d( 1.0,  1.0, -1.0); glVertex3d( 1.0,  1.0,  1.0);

            glVertex3d(-1.0, -1.0,  1.0); glVertex3d(-1.0,  1.0,  1.0);
            glVertex3d(-1.0,  1.0,  1.0); glVertex3d( 1.0,  1.0,  1.0);

        glEnd();

    }

    // cambia fumatura del colore in base all'altezza
    void setHeightColor(double nz){

        double t = (nz + 1.0) * 0.5;
        float b = 0.20 + t * (0.99 - 0.20);

        glColor4f(0.12, 0.25, b, 0.75f);
    }

}




bool Plotter::show(const Function& f, const Domain2D& domain, const std::vector<Point3D>& trajectory){

    // Dimensione griglia
    int gridNx = 50;
    int gridNy = 50;

    //matrice di vertici
    std::vector<std::vector<GridVertex>> grid(gridNy, std::vector<GridVertex>(gridNx));

    double zMin = std::numeric_limits<double>::infinity();
    double zMax = -std::numeric_limits<double>::infinity();

    // inserisci i vertici nella matrice
    for(int i=0; i<gridNy; ++i){

        double y = domain.yMin + i * (domain.yMax - domain.yMin) / (gridNy - 1);

        for(int j=0; j<gridNx; ++j){

            double x = domain.xMin + j * (domain.xMax - domain.xMin) / (gridNx - 1);
            double z = f.evaluate(x, y);

            bool valid = std::isfinite(z);

            grid[i][j] = {x, y, z, valid};

            //calcola i max e min di z
            if(valid){
                zMin = std::min(zMin, z);
                zMax = std::max(zMax, z);
            }

        }
    }


    // traiettoria visibile (esclude i punti non nel dominio)
    std::vector<Point3D> visibleTrajectory;

    // indica se la traiettoria esce dalla zona rappresentata
    bool partiallyVisible = false;
    
    for(const auto& pt : trajectory){

        if(!isInDomain(pt, domain)){

            partiallyVisible=true;
        
        }else{

            visibleTrajectory.push_back(pt);
            zMin = std::min(zMin, pt.z);
            zMax = std::max(zMax, pt.z);

        }
    }

    if(partiallyVisible){
        std::cout << "La traiettoria esce dalla regione visualizzata "
                  << "[" << domain.xMin << ", " << domain.xMax << "] x [" << domain.yMin << ", " << domain.yMax << "]; "
                  << "il percorso e' visibile solo in parte!" << std::endl;
    }

    // altezzza del "disegno"
    double zRange = zMax - zMin;


    // C --- D
    // |     |
    // A --- B

    // griglia di triangoli
    std::vector<Triangle> mesh;

    for(int i=0; i<=gridNy-2; ++i){
        for(int j=0; j<=gridNx-2; ++j){

            const GridVertex& A = grid[i][j];
            const GridVertex& B = grid[i][j+1];
            const GridVertex& C = grid[i+1][j];
            const GridVertex& D = grid[i+1][j+1];

            //trinagolo inf sx
            if(A.valid && B.valid && C.valid){
                mesh.push_back({{A.x, A.y, A.z}, {B.x, B.y, B.z}, {C.x, C.y, C.z}});
            }
            //triangolo sup dx
            if(B.valid && D.valid && C.valid){
                mesh.push_back({{B.x, B.y, B.z}, {D.x, D.y, D.z}, {C.x, C.y, C.z}});
            }

        }
    }


    if(!glfwInit()){
        std::cerr << "Errore: impossibile inizializzare GLFW." << std::endl;
        return false;
    }

    GLFWwindow* window = glfwCreateWindow(900, 700, "Discesa del Gradiente - Superficie e Traiettoria", nullptr, nullptr);

    if(!window){
        std::cerr << "Errore: impossibile creare la finestra GLFW." << std::endl;
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);

    // Vista iniziale (vista isometrica inclinata)
    ViewState viewState = {-60.0, -45.0, 1.0};
    glfwSetWindowUserPointer(window, &viewState);

    //ridimensionamento
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    //tasti per muoversi
    glfwSetKeyCallback(window, keyCallback);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);

    std::cout << "Finestra aperta. Usa le frecce o wasd per ruotare, +/- per zoommare, Esc per chiudere.\n";


    // Ciclo per il fotogramma
    while(!glfwWindowShouldClose(window)){

        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(window, &width, &height);
        double aspect = (height>0) ? static_cast<double>(width) / static_cast<double>(height) : 1.0;


        glClearColor(0.97f, 0.97f, 0.98f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Proiezione
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();

        double halfExtent = 1.9 / viewState.zoom;

        if(aspect >= 1.0){
            glOrtho(-halfExtent * aspect, halfExtent * aspect, -halfExtent, halfExtent, -10.0, 10.0);
        } else {
            glOrtho(-halfExtent, halfExtent, -halfExtent / aspect, halfExtent / aspect, -10.0, 10.0);
        }

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glRotated(viewState.rotX, 1.0, 0.0, 0.0);
        glRotated(viewState.rotZ, 0.0, 0.0, 1.0);

        //griglia dietro la funzione
        drawBoundingBox();

        //disegno dei triangoli
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        
        glBegin(GL_TRIANGLES);

        for(const auto& tri : mesh){

            Point3D pA = normalizePoint(tri.a.x, tri.a.y, tri.a.z, domain, zMin, zRange);
            Point3D pB = normalizePoint(tri.b.x, tri.b.y, tri.b.z, domain, zMin, zRange);
            Point3D pC = normalizePoint(tri.c.x, tri.c.y, tri.c.z, domain, zMin, zRange);

            setHeightColor(pA.z);
            glVertex3d(pA.x, pA.y, pA.z);
            setHeightColor(pB.z);
            glVertex3d(pB.x, pB.y, pB.z);
            setHeightColor(pC.z);
            glVertex3d(pC.x, pC.y, pC.z);

        }

        glEnd();
        glDisable(GL_POLYGON_OFFSET_FILL);

        // Disegno del bordo dei triangoli
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

        glLineWidth(0.1f);
        glColor4f(0.05f, 0.15f, 0.65f, 0.25f);
        
        glBegin(GL_TRIANGLES);

        for(const auto& tri : mesh){

            Point3D pA = normalizePoint(tri.a.x, tri.a.y, tri.a.z, domain, zMin, zRange);
            Point3D pB = normalizePoint(tri.b.x, tri.b.y, tri.b.z, domain, zMin, zRange);
            Point3D pC = normalizePoint(tri.c.x, tri.c.y, tri.c.z, domain, zMin, zRange);

            glVertex3d(pA.x, pA.y, pA.z);
            glVertex3d(pB.x, pB.y, pB.z);
            glVertex3d(pC.x, pC.y, pC.z);

        }

        glEnd();
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);


        //disegno traiettoria
        if(!visibleTrajectory.empty()){

            //linea rossa
            glLineWidth(2.5f);
            glColor3f(0.90f, 0.22f, 0.08f);
            glBegin(GL_LINE_STRIP);

            for(const auto& pt : visibleTrajectory){

                Point3D nPt = normalizePoint(pt.x, pt.y, pt.z, domain, zMin, zRange);
                glVertex3d(nPt.x, nPt.y, nPt.z);
            
            }

            glEnd();

            //punto di partenza verde e di arrivo rosso
            glPointSize(10.0f);
            glBegin(GL_POINTS);


            Point3D nStart = normalizePoint(visibleTrajectory.front().x, visibleTrajectory.front().y, visibleTrajectory.front().z, domain, zMin, zRange);
            
            glColor3f(0.10f, 0.65f, 0.20f);
            glVertex3d(nStart.x, nStart.y, nStart.z);


            if(!partiallyVisible){

                Point3D nEnd = normalizePoint(visibleTrajectory.back().x, visibleTrajectory.back().y, visibleTrajectory.back().z, domain, zMin, zRange);
                glColor3f(0.85f, 0.05f, 0.05f);
                glVertex3d(nEnd.x, nEnd.y, nEnd.z);
                
            }

            glEnd();

        }

        glfwSwapBuffers(window);
        glfwPollEvents();

    }

    //libero risorse
    glfwDestroyWindow(window);
    glfwTerminate();

    return true;

}