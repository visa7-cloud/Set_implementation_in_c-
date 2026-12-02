#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QDebug>
#include <QCoreApplication> 
#include <QDir>

const QString FILE_NAME_DB = "attività_utente.txt";

/**
 * @brief Ottiene il percorso completo del file database.
 * @return La stringa contenente il path del file txt.
 */
static QString getFilePath() {
    return QDir(QCoreApplication::applicationDirPath()).filePath(FILE_NAME_DB);
}

/**
 * @brief Controlla se un'attività deve essere visualizzata in una data specifica.
 * 
 * Gestisce le ricorrenze
 * @param act L'attività da verificare.
 * @param targetDate La data (es. quella cliccata sul calendario) in cui controllare.
 * @return true se l'attività cade in quel giorno, false altrimenti.
 */
static bool isActivityDateMatch(const Activity& act, const QDate& targetDate) {
    if (targetDate < act.date) return false; // Non mostrare attività future prima della data d'inizio
    if (act.date == targetDate) return true;
    
    if (act.frequency == "Giornaliera") return true;
    if (act.frequency == "Settimanale") return act.date.dayOfWeek() == targetDate.dayOfWeek();
    if (act.frequency == "Mensile") return act.date.day() == targetDate.day();
    if (act.frequency == "Annuale") return act.date.day() == targetDate.day() && act.date.month() == targetDate.month();
    
    return false;
}

/**
 * @brief Costruttore della MainWindow.
 */
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Imposto orari di default
    ui->timeEditStart->setTime(QTime(0, 0));
    ui->timeEditEnd->setTime(QTime(0, 0));
    
    // Disabilito i bottoni finché non seleziono qualcosa
    ui->editButton->setEnabled(false);
    ui->deleteButton->setEnabled(false);

    // Carico i dati appena si apre la finestra
    loadFromFile();
}

/**
 * @brief Distruttore 
 */
MainWindow::~MainWindow()
{
    // Salvo i dati quando si chiude la finestra
    saveToFile();
    delete ui;
}

/**
 * @brief Verifica la presenza di sovrapposizioni temporali con altre attività esistenti o eventi.
 * @param newActivity L'attività da controllare.
 */
bool MainWindow::checkOverlap(const Activity& newActivity) {
    for (const auto& existing : activities) {
        if (existing == newActivity) continue;

        // Uso la funzione helper per controllare se le date coincidono
        if (isActivityDateMatch(existing, newActivity.date)) {
            
            // Se le date coincidono, controllo gli orari
            if (newActivity.startTime < existing.endTime && newActivity.endTime > existing.startTime) {
                // Sovrapposizione vietata solo se NESSUNA delle due è un Evento
                if (newActivity.type != "Evento" && existing.type != "Evento") {
                    return true;
                }
            }
        }
    }
    return false;
}

/**
 * @brief Slot per la gestione del click sul pulsante "Aggiungi".
 * 
 * Recupera i dati inseriti dall'utente nei campi
 * Se tutto è corretto, aggiunge la nuova attività alla lista e salva.
 */
void MainWindow::on_addButton_clicked()
{
    QString title = ui->lineEditTitle->text();
    QString type = ui->comboBoxType->currentText();
    QString freq = ui->comboBoxFrequency->currentText();
    QDate date = ui->calendarWidget->selectedDate();
    QTime start = ui->timeEditStart->time();
    QTime end = ui->timeEditEnd->time();

    if(title.isEmpty()) {
        QMessageBox::warning(this, "Errore", "Il titolo è obbligatorio");
        return;
    }
    if(start >= end) {
        QMessageBox::warning(this, "Errore", "L'orario di fine deve essere dopo l'orario di inizio");
        return;
    }

    Activity newActivity;
    newActivity.title = title;
    newActivity.type = type;
    newActivity.date = date;
    newActivity.startTime = start;
    newActivity.endTime = end;
    newActivity.frequency = freq;

    if (checkOverlap(newActivity)) {
        QMessageBox::critical(this, "Sovrapposizione", "Esiste già un'attività in questa fascia oraria.");
        return;
    }

    activities.append(newActivity);
    std::sort(activities.begin(), activities.end());

    ui->lineEditTitle->clear();
    updateList();
    saveToFile();
}

/**
 * @brief Slot per la gestione del click sul pulsante "Modifica".
 * 
 * Permette di modificare un'attività selezionata
 */
void MainWindow::on_editButton_clicked()
{
    QList<QListWidgetItem*> selection = ui->taskListWidget->selectedItems();
    if(selection.isEmpty()) {
        QMessageBox::warning(this, "Alt", "Seleziona un'attività da modificare.");
        return;
    }

    QString originalTitle = selection.first()->data(Qt::UserRole).toString();
    QDate originalDate = ui->calendarWidget->selectedDate(); // Data visualizzata
    QString itemText = selection.first()->text();

    int indexDb = -1;
    // Cerca l'attività specifica
    for(int i=0; i<activities.size(); ++i) {
        if(activities[i].title == originalTitle && isActivityDateMatch(activities[i], originalDate)) {
             if (itemText.contains(activities[i].startTime.toString("HH:mm"))) {
                 indexDb = i;
                 break;
             }
        }
    }

    if(indexDb == -1) return;

    // Copia, modifica, verifica sovrapposizione
    Activity modified = activities[indexDb];
    Activity backup = activities[indexDb];
    
    modified.title = ui->lineEditTitle->text();
    modified.type = ui->comboBoxType->currentText();
    modified.frequency = ui->comboBoxFrequency->currentText();
    modified.startTime = ui->timeEditStart->time();
    modified.endTime = ui->timeEditEnd->time();

    activities.removeAt(indexDb); // Rimuovo temporaneamente

    if (checkOverlap(modified)) {
        activities.insert(indexDb, backup); // Ripristino
        QMessageBox::critical(this, "Errore", "La modifica crea una sovrapposizione temporale!");
        return;
    }

    activities.append(modified);
    std::sort(activities.begin(), activities.end());
    
    ui->lineEditTitle->clear();
    updateList();
    saveToFile();
}

/**
 * @brief Slot per la gestione del click sul pulsante "Elimina".
 */
void MainWindow::on_deleteButton_clicked()
{
    QList<QListWidgetItem*> selection = ui->taskListWidget->selectedItems();
    if(selection.isEmpty()) return;

    QString title = selection.first()->data(Qt::UserRole).toString();
    
    // Recupero data originale salvata nell'item, o uso quella del calendario
    QDate targetDate = selection.first()->data(Qt::UserRole + 1).toDate();
    if (!targetDate.isValid()) targetDate = ui->calendarWidget->selectedDate();

    QString itemText = selection.first()->text();

    for(int i=0; i<activities.size(); ++i) {
        // Controllo titolo e se l'attività cade in quel giorno
        if(activities[i].title == title && isActivityDateMatch(activities[i], targetDate)) {
            if(itemText.contains(activities[i].startTime.toString("HH:mm"))) {
                activities.removeAt(i);
                break;
            }
        }
    }

    updateList();
    saveToFile();
}

/**
 * @brief Aggiorna la lista (QListWidget) con le attività del giorno selezionato.
 */
void MainWindow::updateList() {
    ui->taskListWidget->clear();
    ui->editButton->setEnabled(false);
    ui->deleteButton->setEnabled(false);

    QDate selectedDate = ui->calendarWidget->selectedDate();

    for(const auto& act : activities) {
        if(isActivityDateMatch(act, selectedDate)) {
            
            QString timeStr = act.startTime.toString("HH:mm") + " - " + act.endTime.toString("HH:mm");
            QString visual = "[" + timeStr + "] " + act.title + " (" + act.type + ")";

            if (act.frequency == "Giornaliera" || act.frequency == "Settimanale" || 
                act.frequency == "Mensile" || act.frequency == "Annuale") {
                 visual += " - " + act.frequency;
            }
            
            QListWidgetItem* item = new QListWidgetItem(visual);
            item->setData(Qt::UserRole, act.title);
            item->setData(Qt::UserRole + 1, selectedDate); // Salvo la data corrente visualizzata
            
            if(act.type == "Evento") item->setForeground(Qt::blue);
            else item->setForeground(Qt::darkGreen);

            ui->taskListWidget->addItem(item);
        }
    }
}

/**
 * @brief Slot attivato al cambio della data selezionata sul calendario.
 * 
 * Invoca l'aggiornamento della visualizzazione della lista attività.
 */
void MainWindow::on_calendarWidget_selectionChanged() {
    updateList();
}

/**
 * @brief Slot attivato al click su un elemento della lista attività.
 * 
 * Carica i dettagli dell'attività selezionata nei campi di input per permetterne
 * la visualizzazione o la modifica.
 * 
 * @param item L'elemento della lista cliccato.
 */
void MainWindow::on_taskListWidget_itemClicked(QListWidgetItem *item) {
    // Abilito i bottoni quando clicco
    ui->editButton->setEnabled(true);
    ui->deleteButton->setEnabled(true);

    QString title = item->data(Qt::UserRole).toString();
    QDate queryDate = item->data(Qt::UserRole + 1).toDate(); // Data visualizzata
    if (!queryDate.isValid()) queryDate = ui->calendarWidget->selectedDate();
    
    QString text = item->text();

    for(const auto& act : activities) {
        // Cerco l'attività che corrisponde a titolo, data e orario nel testo
        if(act.title == title && isActivityDateMatch(act, queryDate) && text.contains(act.startTime.toString("HH:mm"))) {
            ui->lineEditTitle->setText(act.title);
            ui->comboBoxType->setCurrentText(act.type);
            ui->comboBoxFrequency->setCurrentText(act.frequency);
            ui->timeEditStart->setTime(act.startTime);
            ui->timeEditEnd->setTime(act.endTime);
            break;
        }
    }
}

/**
 * @brief Salva l'intera lista delle attività su un file di testo.
 * */

void MainWindow::saveToFile() {
    QFile file(getFilePath());
    
    // Provo ad aprire il file in scrittura
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return; // Esco se non riesco ad aprire
    }

    // Scrivo riga per riga
    for(int i = 0; i < activities.size(); i++) {
        Activity a = activities[i];
        
        // Creo la stringa da salvare
        QString linea = a.date.toString("yyyy-MM-dd") + "|" + 
                        a.startTime.toString("HH:mm") + "|" + 
                        a.endTime.toString("HH:mm") + "|" + 
                        a.type + "|" + 
                        a.frequency + "|" + 
                        a.title + "\n";
        
        // Converto in byte e scrivo
        file.write(linea.toUtf8());
    }
    
    file.close();
}

/**
 * @brief Carica la lista delle attività dal file di testo.
    */  

void MainWindow::loadFromFile() {
    QFile file(getFilePath()); 
    
    if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    activities.clear();
    QTextStream in(&file);
    while (!in.atEnd()) {
        QStringList parts = in.readLine().split("|");
        if(parts.size() >= 6) {
            Activity a;
            a.date = QDate::fromString(parts[0], Qt::ISODate);
            a.startTime = QTime::fromString(parts[1], "HH:mm");
            a.endTime = QTime::fromString(parts[2], "HH:mm");
            a.type = parts[3];
            a.frequency = parts[4];
            a.title = parts[5];
            activities.append(a);
        }
    }
    file.close();
    std::sort(activities.begin(), activities.end());
    updateList();
}