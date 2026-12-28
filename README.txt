
Giacomo -> Minimum.h / Minimum.cpp
Marco -> main.cpp / Plotter.cpp / Plotter.h
Karima -> IOminimum.cpp / IOminimum.h / Function.h / Function.cpp

Istruzioni:
 - 


Contributi:
 - Favaro Marco (Mat. 2175589): main.cpp, Plotter.cpp, Plotter.h
 - 




Scelte di Progettazione:
 - Plotter.h/cpp: Il codice per l'implementazione di un visualizzatore 3D è scritto in una classe statica non istanziabile
                  con struct e funzioni di supporto in un namespace anonimo per evitare conflitti di nomi.
                  La funzione viene campionata su una griglia 50*50 controllata tramite std::isfinite e mappata, insieme 
                  alla traiettoria visibile, all'interno di un cubo [-1,1]^3 che gestisce anche eventuali uscite dal dominio.
                  La funzione visualizzata è renderizzata con una proiezione ortogonale che preserva le proporzioni,
                  combinando una superficie semitrasparente colorata in base all'altezza, e la scrittura nel depth buffer
                  disabilitata. Infine, la gestione dei comandi (rotazione e zoom) avviene tramite glfwSetWindowUserPointer 
                  senza ricorrere a variabili globali.