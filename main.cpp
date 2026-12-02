/**
 * @file main.cpp
 * @brief Test per la classe set.
 *
 * File contenente il main e le funzioni di unit test per verificare
 * il corretto funzionamento della classe set definita in set.hpp.
 * I test coprono costruttori, operatori, iteratori, gestione memoria e I/O.
 */

#include <iostream>
#include <cassert>
#include <string>
#include <vector>
#include "set.hpp"
#include <fstream> 
#include <stdexcept> // Aggiunto per std::runtime_error


using std::cout;
using std::endl;
using std::cerr;
using std::string;
using std::ostream;
using std::vector;

/**
 * @brief Funtore predicato per interi maggiori di 3.
 */
struct greater_than_3 { bool operator()(int x) const { return x > 3; } };

/**
 * @brief Struttura Videogame per testare la classe set generica.
 */
struct Videogame {
    string title; int release_year; double price;
    Videogame() : title(""), release_year(0), price(0.0) {} 
    Videogame(string t, int y, double p) : title(t), release_year(y), price(p) {}
};

/**
 * @brief Funtore di uguaglianza per Videogame.
 */
struct equal_videogame {
    bool operator()(const Videogame& a, const Videogame& b) const {
        return a.title == b.title && a.release_year == b.release_year;
    }
};

/**
 * @brief Funtori predicato per Videogame.
 */
struct released_after_2010 { bool operator()(const Videogame& v) const { return v.release_year > 2010; } };
struct cheap_game { bool operator()(const Videogame& v) const { return v.price < 20.0; } };

/**
 * @brief Operatore di output per Videogame.
 */
ostream& operator<<(ostream& os, const Videogame& v) {
    os << v.title << " " << v.release_year << " " << v.price;
    return os;
}

/**
 * @brief Operatore di input per Videogame.
 */
std::istream& operator>>(std::istream& is, Videogame& v) {
    // Utilizzo un formato più semplice, il titolo non contiene spazi
    is >> v.title >> v.release_year >> v.price;
    return is;
}

/**
 * @brief Funzione globale save specifica per il tipo custom Videogame.
 */
void save(const set<Videogame, equal_videogame>& s, const string& filename) {
    std::ofstream ofs(filename.c_str());
    if (!ofs) {
        throw std::runtime_error("Impossibile aprire il file per salvataggio");
    }
    
    set<Videogame, equal_videogame>::const_iterator it = s.begin();
    while(it != s.end()) {
        ofs << *it << "\n"; 
        ++it;
    }
    ofs.close();
}

/**
 * @brief Funzione globale load specifica per il tipo custom Videogame.
 */
void load(const string& filename, set<Videogame, equal_videogame>& s) {
    std::ifstream ifs(filename.c_str());
    if (!ifs) {
        throw std::runtime_error("Impossibile aprire il file per caricamento");
    }
    s.clear(); 
    Videogame temp;
    while (ifs >> temp) {
        s.add(temp);
    }
    ifs.close();
}

// Tipi di set per i test
typedef set<int> IntSet;
typedef set<string> StringSet;


/**
 * @brief Test funzionalità base (add, remove, contains, size, operatore[]).
 */
void test_fundamentals() {
    cout << "Esecuzione test funzionalita' base" << endl;
    
    IntSet s1;
    assert(s1.size() == 0);

    s1.add(10);
    s1.add(20);
    s1.add(30);
    s1.add(10); // Duplicato

    assert(s1.size() == 3);
    assert(s1.contains(20));
    assert(!s1.contains(50));

    // Test accesso operatore[]
    cout << "Accesso s1[0]: " << s1[0] << endl;
    bool found = false;
    if(s1[0] == 10 || s1[0] == 20 || s1[0] == 30) found = true;
    assert(found);

    cout << "Stato set s1: " << s1 << endl;

    IntSet s2(s1); 
    assert(s2 == s1);

    s2.remove(20);
    assert(s2.size() == 2);
    assert(!s2.contains(20));
    
    cout << "Stato set s2 post rimozione: " << s2 << endl;

    IntSet s3;
    s3 = s1;
    assert(s3 == s1);
    assert(s3.size() == 3);
    cout << "Stato set s3 (copia di s1): " << s3 << endl;
    
    cout << "Verifica iteratori s1 vs s3:" << endl;
    IntSet::const_iterator i1 = s1.begin();
    IntSet::const_iterator i3 = s3.begin();
    while(i1 != s1.end()) {
        cout << "  s1: " << *i1 << " == s3: " << *i3 << endl;
        assert(*i1 == *i3);
        ++i1; ++i3;
    }

    // test di auto-assegnamento 
    s3 = s3;
    assert(s3 == s1);
    cout << "Auto-assegnamento s3 riuscito." << endl;

    //test di clear
    s3.clear();
    assert(s3.size() == 0);
    cout << "Clear di s3 riuscito." << endl;
}

/**
 * @brief Test costruttori speciali e conversioni
 * 
 * Verifica la costruzione di un set a partire da una coppia di iteratori
 */
void test_special_constructors() {
    cout << "\nVerifica costruttore da iteratore : " << endl;

    vector<int> vector2;
    vector2.push_back(50); vector2.push_back(70); 
    vector2.push_back(55); vector2.push_back(77);
    vector2.push_back(88); vector2.push_back(66);
    
    // Usa il default std::equal_to<char>
    set<char> charSetIter(vector2.begin(), vector2.end());

    cout << "Set da interi a char: " << charSetIter << endl;

    assert(charSetIter.contains(static_cast<char>(50)));
    assert(charSetIter.contains(static_cast<char>(70)));
    
    int array[] = {8, 4, 2, 90, 100, 32, -1};
    IntSet s(array, array + 7);
    cout << "Set inizializzato da array: " << s << endl;
    assert(s.contains(90));
}

/**
 * @brief Test approfondito iteratori
 *
 * Verifica il comportamento dell'iteratore con sequenze miste di incrementi
 * e decrementi
 */
void test_iterators() {
    cout << "\nVerifica iteratori" << endl;
    
    IntSet s; 
    // Inserimento disordinato per testare l'ordine interno del set
    // o semplicemente l'inserimento
    int vals[] = {1, 5, 10, 15, 20, 105};
    for(int k=0; k<6; ++k) s.add(vals[k]);

    IntSet::const_iterator i = s.begin();
    i = s.begin(); 
    ++i; // 5
    ++i; // 10
    ++i; // 15
    --i; // 10
    int val = *(i--);
    
    cout << "Valore iteratore: " << val << " (atteso 10)" << endl;
    assert(val == 10);
    assert(*i == 5);

    cout << "test iteratori superato" << endl;
}

/**
 * @brief Test operatori globali + e - e filter_out
 *
 * Esegue test di unione (+), differenza (-)
 * e filtraggio generico (filter_out) su set di interi.
 */
void test_global_operators() {
    cout << "\nVerifica operatori" << endl;

    IntSet s1; 
    s1.add(1); s1.add(2); s1.add(3); s1.add(4);

    IntSet s2; 
    s2.add(3); s2.add(4); s2.add(5); s2.add(6);
    
    IntSet unione = s1 + s2;
    cout << "Risultato unione: " << unione << endl;
    assert(unione.size() == 6);

    IntSet intersezione = s1 - s2;
    cout << "Risultato intersezione: " << intersezione << endl;
    assert(intersezione.size() == 2);
    assert(intersezione.contains(3));
    assert(intersezione.contains(4));

    IntSet filtered = filter_out(unione, greater_than_3());
    
    cout << "Elementi filtrati (> 3) " << filtered << endl;
    assert(filtered.contains(4));
    assert(filtered.contains(5));
    assert(!filtered.contains(1));
}

/**
 * @brief Test oggetti custom Videogame
 *
 * Crea una libreria di videogiochi e ne testa le funzionalità di aggiunta,
 * controllo esistenza, size e applicazione di filtri (filter_out)
 */
void test_custom_objects() {
    cout << "\nVerifica oggetti custom " << endl;
    
    set<Videogame, equal_videogame> library;
    
    // Aggiungo giochi alla libreria
    library.add(Videogame("Dark_Souls", 2011, 39.99));
    library.add(Videogame("Hollow_Knight", 2017, 14.99));
    library.add(Videogame("Minecraft", 2011, 29.99)); 
    library.add(Videogame("Tetris", 1984, 5.00)); 
    library.add(Videogame("Cyberpunk_2077", 2020, 59.99));
    
    cout << "Libreria giochi: " << library << endl;
    
    // Test base dimensione
    assert(library.size() == 5);
    // Controllo esistenza
    assert(library.contains(Videogame("Tetris", 1984, 5.00))); 
    // Controllo che il prezzo non influisca sull'uguaglianza (solo titolo e anno)
    assert(library.contains(Videogame("Tetris", 1984, 1000.0))); 

    
    // testi filtro : giochi rilasciati dopo il 2010
    cout << "Filtro giochi rilasciati dopo il 2010" << endl;
    set<Videogame, equal_videogame> modernGames = filter_out(library, released_after_2010());
    
    cout << "Giochi recenti filtrati: " << modernGames << endl;
    
    // Devono esserci tutti i titoli dopo il 2010 (Tetris rimosso)
    assert(modernGames.size() == 4);
    assert(!modernGames.contains(Videogame("Tetris", 1984, 5.00)));
    assert(modernGames.contains(Videogame("Hollow_Knight", 2017, 14.99)));
    assert(modernGames.contains(Videogame("Minecraft", 2011, 29.99)));

    // test filter_out : giochi sotto i 20.00
    cout << "Filtro < 20.0 " << endl;
    set<Videogame, equal_videogame> cheapGames = filter_out(library, cheap_game());

    cout << "Giochi filtrati " << cheapGames << endl;

    assert(cheapGames.size() == 2);
    assert(cheapGames.contains(Videogame("Tetris", 1984, 5.00)));
    assert(cheapGames.contains(Videogame("Hollow_Knight", 2017, 14.99)));
    assert(!cheapGames.contains(Videogame("Cyberpunk_2077", 2020, 59.99)));
}

/**
 * @brief Test per verificare save/load sul tipo Videogame.
 *
 * Scrive un set di videogiochi su file e lo ricarica, verificando
 * che i dati siano corretti.
 */
void test_file_io_videogame() {
    cout << "\nVerifica save e load " << endl;

    set<Videogame, equal_videogame> steamLibrary;
    steamLibrary.add(Videogame("Elden_Ring", 2022, 59.99));
    steamLibrary.add(Videogame("Terraria", 2011, 9.99));
    steamLibrary.add(Videogame("Half_Life_2", 2004, 9.99));

    string filename = "videogame_db.txt";
    
    // save 
    save(steamLibrary, filename);
    cout << "Salvataggio DB giochi su :  " << filename << endl;

    // load
    set<Videogame, equal_videogame> loadedLibrary;
    loadedLibrary.add(Videogame("gioco_inutile", 2024, 100.0)); // Dato inutile da sovrascrivere

    load(filename, loadedLibrary);
    cout << "Caricamento DB giochi completato" << endl;

    // assert per verificare la funzionalità
    assert(loadedLibrary.size() == 3);
    assert(loadedLibrary.contains(Videogame("Elden_Ring", 2022, 59.99)));
    assert(loadedLibrary.contains(Videogame("Terraria", 2011, 9.99)));
    assert(loadedLibrary.contains(Videogame("Half_Life_2", 2004, 9.99)));
    // gioco_inutile non deve esserci
    assert(!loadedLibrary.contains(Videogame("gioco_inutile", 2024, 100.0))); 
}

/**
 * @brief Test gestione memoria 
 *
 * test che verifica la corretta gestione di un volumei importante di dati (1000 elementi).
 * Inserisce N elementi e verifica la loro presenza, poi li rimuove uno per uno verificando
 * che il set si svuoti correttamente.
 */
void test_memory() {
    cout << "\nEsecuzione test per 1000 elementi" << endl;
    IntSet s;
    int N = 1000; 

    for(int i=0; i<N; ++i) {
        s.add(i);
    }
    assert(s.size() == (unsigned int)N);
    assert(s.contains(0));
    assert(s.contains(N/2));
    assert(s.contains(N-1));
    
    cout << "Inseriti " << N << " elementi,  Inizio rimozione" << endl;

    for(int i=N-1; i>=0; --i) {
        s.remove(i);
    }
    assert(s.size() == 0);
    
    cout << "Test terminato" << endl;
}

/**
 * @brief Verifica const-correctness.
 */
void test_const_ref(const IntSet &s) {
    cout << "\nVerifica const-correctness" << endl;
    cout << "Oggetto const set: " << s << endl;
    
    int count = 0;
    for(IntSet::const_iterator it = s.begin(); it != s.end(); ++it) {
        count++;
    }
    assert(count == (int)s.size());

    if (s.size() > 0) {
        (void)s[0]; 
    }
}

int main() {
    try {
        cout << "Avvio dei test" << endl << endl;
        
        test_fundamentals();
        test_special_constructors();
        test_iterators();
        test_global_operators();
        test_custom_objects();
        test_file_io_videogame();   
        test_memory();

        IntSet s; 
        s.add(1); s.add(2);
        test_const_ref(s);

        cout << endl << "Tutti i test completati" << endl;
    } catch (const std::exception& e) {
        cerr << "Error durante i test: " << e.what() << endl;
        return 1;
    } catch (...) {
        cerr << "Error generico" << endl;
        return 1;
    }

    return 0;
}