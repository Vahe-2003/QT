#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QRadioButton>
#include <QPushButton>
#include <QMessageBox>
#include <QColorDialog>

class MyQuizApp : public QWidget {
public:
    MyQuizApp() {
        auto *layout = new QVBoxLayout(this);
        auto *question = new QLabel("Ո՞րն է աշխարհի ամենաբարձր լեռը:", this);

        rb1 = new QRadioButton("Արագած", this);
        rb2 = new QRadioButton("Էվերեստ", this); // Ճիշտ պատասխան
        rb3 = new QRadioButton("Կիլիմանջարո", this);

        auto *btnCheck = new QPushButton("Ստուգել պատասխանը", this);
        auto *btnColor = new QPushButton("Փոխել պատուհանի գույնը", this);

        // Սթայլավորում (Դիզայն)
        this->setStyleSheet("font-size: 16px; font-weight: bold; color: #2c3e50;");
        btnCheck->setStyleSheet("background-color: #27ae60; color: white; padding: 10px; border-radius: 5px;");
        btnColor->setStyleSheet("background-color: #2980b9; color: white; padding: 10px; border-radius: 5px;");

        layout->addWidget(question);
        layout->addWidget(rb1);
        layout->addWidget(rb2);
        layout->addWidget(rb3);
        layout->addWidget(btnCheck);
        layout->addSpacing(20);
        layout->addWidget(btnColor);

        // Միացնում ենք կոճակները ֆունկցիաներին
        connect(btnCheck, &QPushButton::clicked, this, &MyQuizApp::showResult);
        connect(btnColor, &QPushButton::clicked, this, &MyQuizApp::pickColor);

        setWindowTitle("Իմ առաջին Qt ծրագիրը");
        resize(400, 350);
    }

private slots:
    void showResult() {
        if (rb2->isChecked()) {
            QMessageBox::information(this, "Արդյունք", "Ճիշտ է: Ապրե՛ս:");
        } else {
            QMessageBox::warning(this, "Արդյունք", "Սխալ է, նորից փորձիր:");
        }
    }

    void pickColor() {
        QColor color = QColorDialog::getColor(Qt::white, this, "Ընտրիր գույն");
        if (color.isValid()) {
            QPalette pal = palette();
            pal.setColor(QPalette::Window, color);
            setPalette(pal);
            setAutoFillBackground(true);
        }
    }

private:
    QRadioButton *rb1, *rb2, *rb3;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MyQuizApp window;
    window.show();
    return app.exec();
}
