
Giacomo -> Minimum.h / Minimum.cpp
Marco -> main.cpp / Plotter.cpp / Plotter.h
Karima -> IOminimum.cpp / IOminimum.h / Function.h / Function.cpp

Istruzioni:
 - 


Contributi:
 - Favaro Marco (Mat. 2175589): Plotter.cpp, Plotter.h
 - Lamir Karima (Mat. 2149879): Function.h, Function.cpp, IOminimum.h, IOminumum.cpp




Scelte di Progettazione:
 - Plotter.h/cpp: Il codice per l'implementazione di un visualizzatore 3D è scritto in una classe statica non istanziabile
                  con struct e funzioni di supporto in un namespace anonimo per evitare conflitti di nomi.
                  La funzione viene campionata su una griglia 50*50 controllata tramite std::isfinite e mappata, insieme 
                  alla traiettoria visibile, all'interno di un cubo [-1,1]^3 che gestisce anche eventuali uscite dal dominio.
                  La funzione visualizzata è renderizzata con una proiezione ortogonale che preserva le proporzioni,
                  combinando una superficie semitrasparente colorata in base all'altezza, e la scrittura nel depth buffer
                  disabilitata. Infine, la gestione dei comandi (rotazione e zoom) avviene tramite glfwSetWindowUserPointer 
                  senza ricorrere a variabili globali.

- Function.h/cpp: Rappresenta una funzione f(x, y) letta come testo.
                  Contiene come dati membro i tre oggetti di ExprTk(symbol_table,parser                   e expression)e le due variabili m_x e m_y(collegate alla symbol_table                   insime alle costanti)
                  La compilazione di un'espressione non lancia eccezioni: compile() 
                  restituisce true o false e in caso di errore, scrive il messaggio del 
                  parser in un parametro
                  La classe non è copiabile, perché la symbol_table di ExprTk 
                  riferimenti alle variabili interne dell'oggetto. Per lo stesso motivo 
                  evaluate() e le derivate non sono const, modificano m_x e m_y prima 
                  di ogni calcolo.
                  evaluate() lancia std::logic_error se viene chiamata su una funzione  
                  non compilata.
                  Le derivate parziali sono approssimate con il rapporto incrementale   
                  centrato e COSTANTE_H = 1e-5;il risultato può essere NaN o infinito 
                  se la funzione non è calcolabile nel punto, e chi le usa deve 
                  controllarlo.

- IOminimum.h/cpp: è una classe statica e non istanziabile che raccoglie le funzioni di                    lettura da standard input. 
                   Ogni lettura ripete la richiesta finché il valore non è valido:                         numero finito (readDouble), numero strettamente positivo                                (readPositiveDouble, readPositiveInt) o intervallo con minimo minore                    del massimo (readInterval). 
                   readFunction() riceve la Function per riferimento e ripete finché                       ExprTk accetta l'espressione, mostrando il messaggio del parser. 
                   Un input sbagliato viene gestito ripulendo lo stato di std::cin                         (clear e ignore). 
                   Se l'input termina (EOF) viene lanciatastd::runtime_error, per                          evitare cicli infiniti. 
                   Le letture numeriche prendono il primo numero della riga e ignorano                     il resto.
