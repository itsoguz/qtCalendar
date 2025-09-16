#include <QApplication>
#include <QMainWindow>
#include <QCalendarWidget>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFile>
#include <QDataStream>
#include <QMap>
#include <QDate>

// Global variables
QMainWindow *mainWindow;
QCalendarWidget *calendar;
QTextEdit *textEdit;
QPushButton *saveButton;
QDate currentDate;
QMap<QDate, QString> importantDates;

// Function declarations
void setupUI();
void dateSelected(const QDate &date);
void saveDateNote();
void loadData();
void saveData();

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    setupUI();
    loadData();

    mainWindow->show();
    return app.exec();
}

void setupUI() {
    mainWindow = new QMainWindow;
    mainWindow->setWindowTitle("Calendar Application");
    mainWindow->resize(600, 500);

    QWidget *centralWidget = new QWidget;
    mainWindow->setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Calendar widget
    calendar = new QCalendarWidget;
    QObject::connect(calendar, &QCalendarWidget::clicked, dateSelected);
    mainLayout->addWidget(calendar);

    // Text edit for notes
    textEdit = new QTextEdit;
    textEdit->setPlaceholderText("Add your notes for the selected date...");
    mainLayout->addWidget(textEdit);

    // Save button
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    saveButton = new QPushButton("Save Note");
    QObject::connect(saveButton, &QPushButton::clicked, saveDateNote);
    buttonLayout->addWidget(saveButton);
    mainLayout->addLayout(buttonLayout);

    // Set current date
    currentDate = QDate::currentDate();
    calendar->setSelectedDate(currentDate);
    dateSelected(currentDate);
}

void dateSelected(const QDate &date) {
    currentDate = date;
    textEdit->setText(importantDates.value(date, ""));
}

void saveDateNote() {
    if (!currentDate.isValid()) return;

    QString note = textEdit->toPlainText();
    if (!note.isEmpty()) {
        importantDates[currentDate] = note;
        QMessageBox::information(mainWindow, "Saved", "Note saved for " + currentDate.toString("dd.MM.yyyy"));
        saveData();
    } else {
        importantDates.remove(currentDate);
        QMessageBox::information(mainWindow, "Removed", "Note removed for " + currentDate.toString("dd.MM.yyyy"));
        saveData();
    }
}

void loadData() {
    QFile file("calendar_data.dat");
    if (file.open(QIODevice::ReadOnly)) {
        QDataStream in(&file);
        in >> importantDates;
        file.close();
    }
}

void saveData() {
    QFile file("calendar_data.dat");
    if (file.open(QIODevice::WriteOnly)) {
        QDataStream out(&file);
        out << importantDates;
        file.close();
    }
}
