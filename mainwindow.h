#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidgetItem>
#include <QDate>
#include <QTime>
#include <QFile>
#include <QTextStream>
#include <algorithm>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

/**
 * @brief Struttura generica che rappresenta sia un'Attività che un Evento.
 * 
 * NOTA: Non esiste una lista separata per gli eventi. 
 * Entrambi i tipi vengono salvati in questa struttura e distinti tramite il campo 'type'.
 */
struct Activity {
    QString title;      //tiolo dell'attività
    QString type;       // Determina se è "Attività" o "Evento"
    QDate date;         // Data dell'attività
    QTime startTime;    // Ora di inizio
    QTime endTime;      // Ora di fine
    QString frequency;  //Frequenza

    /**
     * @brief Operatore < per ordinare le attività per data e ora.
     * @param other L'altra attività da confrontare.
     * @return true se questa attività viene prima dell'altra.
     */
    bool operator<(const Activity& other) const {
        if (date != other.date) return date < other.date;
        return startTime < other.startTime;
    }

    /**
     * @brief Operatore == per confrontare due attività.
     * @param other L'altra attività da confrontare.
     * @return true se le attività sono identiche.
     */
    bool operator==(const Activity& other) const {
        return title == other.title && 
               date == other.date && 
               startTime == other.startTime && 
               endTime == other.endTime;
    }
};

/**
 * @brief Classe principale 
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Costruttore della MainWindow.
     * @param parent Il widget genitore.
     */
    MainWindow(QWidget *parent = nullptr);

    /**
     * @brief Distruttore della MainWindow.
     */
    ~MainWindow();

private slots:
    /**
     * @brief Slot chiamato quando viene premuto il pulsante Aggiungi.
     */
    void on_addButton_clicked();

    /**
     * @brief Slot chiamato quando viene premuto il pulsante Modifica.
     */
    void on_editButton_clicked();

    /**
     * @brief Slot chiamato quando viene premuto il pulsante Elimina.
     */
    void on_deleteButton_clicked();

    /**
     * @brief Slot chiamato quando cambia la selezione nel calendario.
     */
    void on_calendarWidget_selectionChanged();

    /**
     * @brief Slot chiamato quando viene cliccato un elemento nella lista.
     * @param item L'elemento cliccato.
     */
    void on_taskListWidget_itemClicked(QListWidgetItem *item);

private:
    Ui::MainWindow *ui;         // Puntatore all'interfaccia utente
    
    /**
     * @brief Database in memoria unico.
     * Contiene sia le Attività che gli Eventi mescolati insieme.
     */
    QList<Activity> activities; 

    /**
     * @brief Aggiorna la lista delle attività visualizzate 
     */
    void updateList();

    /**
     * @brief Controlla se una nuova attività si sovrappone a quelle esistenti.
     * @param newActivity La nuova attività da controllare.
     * @return true se c'è sovrapposizione, false altrimenti.
     */
    bool checkOverlap(const Activity& newActivity);

    /**
     * @brief Salva le attività su file.
     */
    void saveToFile();

    /**
     * @brief Carica le attività da file.
     */
    void loadFromFile();
};

#endif // MAINWINDOW_H