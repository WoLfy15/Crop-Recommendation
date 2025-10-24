#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QString>
#include <sstream>
#include <iomanip>

using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->Nspin->setRange(0, 200);
    ui->Pspin->setRange(0, 200);
    ui->Kspin->setRange(0, 300);

    ui->tempSpin->setRange(-10.0, 60.0);
    ui->tempSpin->setDecimals(2);

    ui->humidSpin->setRange(0.0, 100.0);
    ui->humidSpin->setDecimals(2);
    ui->phSpin->setRange(3.0, 10.0);
    ui->phSpin->setDecimals(2);

    ui->rainSpin->setRange(0.0, 1000.0);
    ui->rainSpin->setDecimals(2);

    ui->acreSpin->setRange(0.01, 10000.0);
    ui->acreSpin->setDecimals(2);
    ui->priceSpin->setRange(0.0, 100000.0);
    ui->priceSpin->setDecimals(2);

    connect(ui->recommendButton, &QPushButton::clicked, this, &MainWindow::on_recommendButton_clicked);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::on_recommendButton_clicked() {

    Features f;

    f.N = ui->Nspin->value();
    f.P = ui->Pspin->value();
    f.K = ui->Kspin->value();
    f.temperature = ui->tempSpin->value();
    f.humidity = ui->humidSpin->value();
    f.ph = ui->phSpin->value();
    f.rainfall = ui->rainSpin->value();

    double acres = ui->acreSpin->value();
    double price = ui->priceSpin->value();

    auto cats = advisor.categorize(f);
    auto recs = advisor.recommend(f, 3);

    ostringstream oss;
    oss << fixed << setprecision(2);
    oss << "Input categories:\n";
    oss << " N: " << cats["N"] << "  P: " << cats["P"] << "  K: " << cats["K"] << "\n";
    oss << " Temperature: " << cats["temperature"] << "  Humidity: " << cats["humidity"] << "\n";
    oss << " pH: " << cats["ph"] << "  Rainfall: " << cats["rainfall"] << "\n\n";

    oss << "Top Recommendations:\n";
    int rank = 1;
    for (auto &r : recs) {
        double totalYield = r.expectedYieldPerAcre * acres;
        double expectedRevenue = totalYield * price;
        oss << rank++ << ". " << r.crop << " (score: " << r.score << ")\n";
        oss << "   - Methodology: " << r.methodology << "\n";
        oss << "   - Timeline: ";
        for (size_t i=0;i<r.timeline.size();++i) {
            oss << r.timeline[i];
            if (i+1<r.timeline.size()) oss << " -> ";
        }
        oss << "\n";
        oss << "   - Recommended Tools: ";
        for (size_t i=0;i<r.tools.size();++i) {
            oss << r.tools[i];
            if (i+1<r.tools.size()) oss << ", ";
        }
        oss << "\n";
        oss << "   - Expected yield per acre: " << r.expectedYieldPerAcre << " quintals\n";
        oss << "   - For " << acres << " acres: expected yield = " << totalYield << " quintals\n";
        oss << "   - At price " << price << " per quintal: Expected revenue = " << expectedRevenue << "\n\n";
    }

    bool anyGood = false;
    for (auto &kv : cats) {
        if (kv.second == "good" || kv.second == "best") anyGood = true;
    }
    if (!anyGood) {
        oss << "⚠️ Advisory: Parameters are mostly below 'sufficient'. Consider soil testing, correcting pH, and improving nutrients before planting.\n";
    }

    QString result = QString::fromStdString(oss.str());
    ui->resultText->setPlainText(result);
}
