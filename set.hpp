/**
   @file set.hpp
   @brief File header della classe set templata

   File di dichiarazioni/definizioni della classe set templata
 */

#ifndef SET_HPP
#define SET_HPP

#include <algorithm> 
#include <iostream> 
#include <ostream>   
#include <iterator> 
#include <functional> 
#include <string>    
#include <cassert>    

/**
  @brief Classe set

  La classe implementa una generica collezione di oggetti T senza duplicati.
  La valutazione se due dati di tipo T sono uguali è realizzato
  tramite un funtore Equal.
*/

template <typename T, typename Equal = std::equal_to<T>>
class set {

  public:
    typedef unsigned int size_type;
    typedef T value_type;

    /**
      @brief Costruttore di default

      @post _data == nullptr
      @post _size == 0
    */
    set() : _data(nullptr), _size(0) {}

    /**
      @brief Costruttore da intervallo

      Costruttore che crea un set riempito con dati
      presi da una sequenza con un iteratore di
      inizio e uno di fine. Gli iteratori possono essere di
      qualunque tipo.

      @param begin iteratore di inizio sequenza
      @param end iteratore di fine sequenza

      @throw std::bad_alloc possibile eccezione di allocazione
    */
    template <typename Iter>
    set(Iter begin, Iter end): _data(nullptr), _size(0) {
      try {
        while(begin != end) {
          add(static_cast<T>(*begin));
          ++begin;
        }
      }
      catch(...) {
        clear();
        throw;
      }
    };

    /**
      @brief Copy constructor
      
      Costruttore di copia
      
      @param other set da copiare
      @throw std::bad_alloc se la memoria non può essere allocata
      @post _size == other._size
    */
    set(const set &other) : _data(nullptr), _size(0) {
      try {
        if (other._size > 0) {
          _data = new value_type[other._size];

          for (size_type i = 0; i < other._size; ++i)
            _data[i] = other._data[i];

          _size = other._size;
        }
      } catch(...) {
        clear();
        throw;
      }
    };

    /**
      @brief Copy assignment operator

      Operatore di assegnamento.
      
      @param other set da copiare
      @return reference al set corrente
    */
    set& operator=(const set &other) {
      if (this != &other) {
        set tmp(other);
        std::swap(_data, tmp._data);
        std::swap(_size, tmp._size);
        std::swap(_eql, tmp._eql);
      }

      return *this;
    };

    /**
      @brief Distruttore

      @post _data == nullptr
      @post _size == 0
    */
    ~set() {
      clear();
    };

    /**
        @brief Funzione che svuota il set e dealloca la memoria allocata.

        @post _data == nullptr
        @post _size == 0
    */
    void clear(void) {
      delete[] _data;
      _data = nullptr;
      _size = 0;
    }

	/**
	 * @brief Restituisce la dimensione del set
	 *
	 * @return l'attributo _size
	 */
    size_type size(void) const {
	  return _size;
	}

    /**
      @brief Aggiunge un elemento al set

      Aggiunge un elemento al set. Se l'elemento è già
      presente, non viene aggiunto nuovamente.

      @param value valore da aggiungere

      @post se l'elemento non era presente, size() == old_size + 1
      @post contains(value) == true
    */
    void add(const T &value) {
      if (!contains(value)) {
        T* tmpdata = new T[_size + 1];
        
        #ifdef DEBUG_SET
        std::cout << "DEBUG ADD: allocati " << (_size + 1) 
                  << " elementi (minimo necc.)" << std::endl;
        #endif
        
        for (size_type i = 0; i < _size; ++i) {
          tmpdata[i] = _data[i];
        }
        tmpdata[_size] = value;
        
        delete[] _data;
        _data = tmpdata;
        ++_size;
      }
    };

    /**
      @brief Rimuove un elemento dal set

      Rimuove un elemento dal set. Se l'elemento non è
      presente, il set rimane invariato.

      @param value valore da rimuovere

      @post se l'elemento era presente, size() == old_size - 1
      @post contains(value) == false
    */
    void remove(const T &value) {
      for (size_type i = 0; i < _size; ++i) {
        if (_eql(_data[i], value)) {
          if (_size == 1) {
            clear();
          } else {
            T* tmpdata = new T[_size - 1];
            
            #ifdef DEBUG_SET
            std::cout << "DEBUG REMOVE: allocati " << (_size - 1) 
                      << "minimo necc." << std::endl;
            #endif
            
            size_type j = 0;
            for (size_type k = 0; k < _size; ++k) {
              if (k != i) {
                tmpdata[j++] = _data[k];
              }
            }
            delete[] _data;
            _data = tmpdata;
            --_size;
          }
          return;
        }
      }
    };

    /**
      @brief Accesso per indice

      Permette di accedere ad un elemento del set
      tramite un indice.

      @param index indice dell'elemento da accedere

      @return riferimento costante all'elemento
    */
    const T& operator[](size_type index) const {
      assert(index < _size);
      return _data[index];
    };

    /**
      @brief Verifica se un elemento è presente

      Verifica se un elemento è presente nel set.

      @param value valore da cercare

      @return true se l'elemento è presente, false altrimenti
    */
    bool contains(const T &value) const {
      for(size_type i = 0; i < _size; ++i) {
        if (_eql(_data[i], value)) return true;
      }
      return false;
    };

    /**
      @brief Operatore di stream <<

      Funzione che implementa l'operatore di stream.
      La funzione è templata sul set.
      Funzione friend per permettere l'accesso
      ai membri privati della classe.

      @param os stream di output
      @param s set da spedire sullo stream

      @return lo stream di output
    */
    friend std::ostream& operator<<(std::ostream &os, const set &s) {
    typename set::const_iterator i, ie;

      os << "{ ";
      for(i=s.begin(), ie=s.end(); i!=ie; ++i)
        os << *i << " ";
      os << "}";
      return os;
    };

    /**
      @brief Operatore di uguaglianza

      Operatore di uguaglianza tra due set.

      @param other set con cui confrontare

      @return true se i due set sono uguali
    */
    bool operator==(const set &other) const {
      if (_size != other._size)
        return false;

      for (size_type i = 0; i < _size; i++) {
        if (!other.contains(_data[i]))
          return false;
      }

      return true;
    };

    /**
      @brief Intersezione tra due set
      @param other set con cui fare l'intersezione
      @return nuovo set contenente solo gli elementi comuni
    */
    set operator-(const set &other) const {
      set tmp;
      // Scorro gli elementi dell'altro set
      for (const_iterator currIter = other.begin(); currIter != other.end(); ++currIter) {
        if (contains(*currIter)) {
             tmp.add(*currIter);
        }
      }
      return tmp;
    };

    /**
      @brief Iteratore costante
      
      L'iteratore è costante perché non vogliamo permettere
      la modifica dei dati all'interno del set tramite l'iteratore.
    */
    class const_iterator {
      private:
        const T* _ptr; ///< Puntatore all'elemento corrente
        friend class set;

        // Costruttore privato usato dalla classe set
        const_iterator(const T* p) : _ptr(p) {}

      public:
        typedef std::bidirectional_iterator_tag iterator_category;
        typedef T                              value_type;
        typedef ptrdiff_t                      difference_type;
        typedef const T*                        pointer;
        typedef const T&                        reference;

        // Costruttore di default
        const_iterator() : _ptr(nullptr) {};

        // Metodo per accedere al puntatore interno
        pointer curr() const {
          return _ptr;
        };

        // Copy constructor
        const_iterator(const const_iterator &other) : _ptr(other.curr()) {};

        // Operatore di assegnamento
        const_iterator& operator=(const const_iterator &other) {
          _ptr = other.curr();
          return *this;
        };

        // Distruttore
        ~const_iterator() {};

        // Ritorna il dato riferito dall'iteratore (dereferenziamento)
        reference operator*() const {
          return *_ptr;
        };

        // Ritorna il puntatore al dato riferito dall'iteratore
        pointer operator->() const {
          return _ptr;
        };

        // Operatore di iterazione post-incremento
        const_iterator operator++(int) {
          const_iterator tmp(*this);
          _ptr++;
          return tmp;
        };

        // Operatore di iterazione pre-incremento
        const_iterator &operator++() {
          _ptr++;
          return *this;
        };

        // Operatore di iterazione post-decremento
        const_iterator operator--(int) {
          const_iterator tmp(*this);
          _ptr--;
          return tmp;
        };

        // Operatore di iterazione pre-decremento
        const_iterator &operator--() {
          _ptr--;
          return *this;
        };

        // Uguaglianza
        bool operator==(const const_iterator &other) const {
          return _ptr == other.curr();
        };

        // Diversità
        bool operator!=(const const_iterator &other) const {
          return _ptr != other.curr();
        };
    };

  const_iterator begin() const {
    return const_iterator(_data);
  };

  const_iterator end() const {
    return const_iterator(_data + _size);
  };
    private:
    T* _data;            ///< Puntatore all'array dinamico dei dati
    size_type _size;     ///< Numero di elementi attuali
    Equal _eql;          ///< Funtore per l'uguaglianza

};

 /**
  @brief Operatore di unione tra due set

  Funzione globale che ritorna un nuovo set risultante
  dall'unione tra i due set passati come parametro.

  @param s1 primo set
  @param s2 secondo set
  @return nuovo set risultante dall'unione
*/
template <typename T, typename E>
set<T, E> operator+(const set<T, E> &s1, const set<T, E> &s2){
  set<T, E> result = s1;
  typename set<T,E>::const_iterator i, ie;

  for(i=s2.begin(), ie=s2.end(); i!=ie; ++i) {
    result.add(*i);
  }

  return result;
};

/**
  @brief Funzione globale filter_out

  Funzione globale che ritorna un nuovo set contenente
  solo gli elementi del set S che soddisfano il
  predicato pred.

  @param S set di partenza
  @param pred predicato di filtro
  @return nuovo set filtrato
*/
template <typename T, typename E, typename P>
set<T, E> filter_out(const set<T, E> &S, P pred){
  set<T, E> result;
  typename set<T,E>::const_iterator i, ie;

  for(i=S.begin(), ie=S.end(); i!=ie; ++i) {
    if (pred(*i)) {
      result.add(*i);
    }
  }
  return result;
};

#endif
