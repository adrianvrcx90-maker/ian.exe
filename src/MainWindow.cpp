#include "MainWindow.h"
#include "PlannerEngine.h"

#include <algorithm>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QPushButton>
#include <QHeaderView>
#include <QFileDialog>
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonArray>
#include <QLocale>
#include <QFrame>
#include <QDateTime>
#include <QMessageBox>
#include <QPixmap>
#include <QInputDialog>

namespace {
const auto kComboChanged = static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged);
const auto kSpinChanged  = static_cast<void (QSpinBox::*)(int)>(&QSpinBox::valueChanged);
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("VillagePilot Pro v1.0 - Gestor y Planificador C++ / Qt 6");
    resize(1120, 720);
    m_strategies = PlannerEngine::defaultStrategies();
    loadProfilesFromDisk();
    setupUi();
    syncUiFromCurrentProfile();
    appendLog("Aplicacion iniciada. Perfiles cargados: " + QString::number(m_profiles.size()));
}

QString MainWindow::dataFilePath() const {
    QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + "/villages_profiles.json";
}

void MainWindow::loadProfilesFromDisk() {
    QFile file(dataFilePath());
    if (file.open(QIODevice::ReadOnly)) {
        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        for (const auto& v : doc.array())
            m_profiles.append(VillageProfile::fromJson(v.toObject()));
    }
    if (m_profiles.isEmpty()) {
        VillageProfile def;
        def.upgrades = PlannerEngine::defaultUpgradesForTH(def.townHall);
        def.research = PlannerEngine::defaultResearchForTH(def.townHall);
        m_profiles.append(def);
    }
}

void MainWindow::saveProfilesToDisk() {
    QJsonArray arr;
    for (const auto& p : m_profiles) arr.append(p.toJson());
    QFile file(dataFilePath());
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(arr).toJson(QJsonDocument::Indented));
        appendLog("Datos guardados automaticamente en disco.");
    }
}

void MainWindow::setupUi() {
    auto* central = new QWidget(this);
    auto* rootLayout = new QVBoxLayout(central);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    auto* bodyLayout = new QHBoxLayout();
    bodyLayout->setContentsMargins(0, 0, 0, 0);
    bodyLayout->setSpacing(0);

    m_sidebar = new QListWidget(this);
    m_sidebar->setObjectName("Sidebar");
    m_sidebar->setFixedWidth(215);
    m_sidebar->addItems({
        "  General", "  Attack Army", "  Multi Village", "  Builder Base",
        "  Upgrades / Research", "  Walls Planner", "  Vision / Capturas",
        "  Max Village & Stats", "  Log"
    });
    m_sidebar->setCurrentRow(0);

    m_pages = new QStackedWidget(this);
    m_pages->addWidget(createGeneralPage());
    m_pages->addWidget(createAttackArmyPage());
    m_pages->addWidget(createMultiVillagePage());
    m_pages->addWidget(createBuilderBasePage());
    m_pages->addWidget(createUpgradesPage());
    m_pages->addWidget(createWallsPage());
    m_pages->addWidget(createVisionPage());
    m_pages->addWidget(createStatsPage());
    m_pages->addWidget(createLogsPage());

    connect(m_sidebar, &QListWidget::currentRowChanged, m_pages, &QStackedWidget::setCurrentIndex);
    bodyLayout->addWidget(m_sidebar);
    bodyLayout->addWidget(m_pages, 1);

    auto* bottomBar = new QFrame(this);
    bottomBar->setObjectName("BottomBar");
    bottomBar->setFixedHeight(52);
    auto* bottomLayout = new QHBoxLayout(bottomBar);
    bottomLayout->setContentsMargins(16, 6, 16, 6);

    auto* btnPlan = new QPushButton("Optimizar Cola", this);
    btnPlan->setObjectName("PrimaryBtn");
    auto* btnPotion = new QPushButton("Evaluar Pociones", this);
    auto* btnSave = new QPushButton("Guardar Datos", this);

    connect(btnPlan, &QPushButton::clicked, this, &MainWindow::runSmartPlanner);
    connect(btnPotion, &QPushButton::clicked, this, &MainWindow::runPotionCheck);
    connect(btnSave, &QPushButton::clicked, this, &MainWindow::saveProfilesToDisk);

    m_statusVillageLbl = new QLabel("Aldea activa: Principal", this);
    m_statusVillageLbl->setStyleSheet("color: #34d399; font-weight: 600;");
    m_statusModeLbl = new QLabel("MULTI VILLAGE READY", this);
    m_statusModeLbl->setStyleSheet("color: #fbbf24; font-weight: 700;");

    bottomLayout->addWidget(btnPlan);
    bottomLayout->addWidget(btnPotion);
    bottomLayout->addWidget(btnSave);
    bottomLayout->addSpacing(20);
    bottomLayout->addWidget(m_statusVillageLbl);
    bottomLayout->addStretch();
    bottomLayout->addWidget(m_statusModeLbl);

    rootLayout->addLayout(bodyLayout, 1);
    rootLayout->addWidget(bottomBar);
    setCentralWidget(central);
}

QWidget* MainWindow::createGeneralPage() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(20, 18, 20, 18);
    layout->setSpacing(12);

    auto* topBox = new QGroupBox("Estado de Aldea y Recursos", page);
    auto* topGrid = new QGridLayout(topBox);

    m_chkEnableHome = new QCheckBox("Activar Aldea Principal (Home Village)", topBox);
    m_cmbTownHall = new QComboBox(topBox);
    for (int th = 1; th <= 18; ++th)
        m_cmbTownHall->addItem(QString("Ayuntamiento TH%1").arg(th), th);

    m_spnGold = new QSpinBox(topBox);   m_spnGold->setRange(0, 50000000);  m_spnGold->setSingleStep(250000);
    m_spnElixir = new QSpinBox(topBox); m_spnElixir->setRange(0, 50000000); m_spnElixir->setSingleStep(250000);
    m_spnDark = new QSpinBox(topBox);   m_spnDark->setRange(0, 600000);    m_spnDark->setSingleStep(5000);
    m_spnBusyBuilders = new QSpinBox(topBox); m_spnBusyBuilders->setRange(0, 6);
    m_spnTotalBuilders = new QSpinBox(topBox); m_spnTotalBuilders->setRange(1, 6);

    topGrid->addWidget(m_chkEnableHome, 0, 0, 1, 2);
    topGrid->addWidget(new QLabel("Nivel de Ayuntamiento:"), 0, 2);
    topGrid->addWidget(m_cmbTownHall, 0, 3);
    topGrid->addWidget(new QLabel("Oro Actual:"), 1, 0);   topGrid->addWidget(m_spnGold, 1, 1);
    topGrid->addWidget(new QLabel("Elixir Actual:"), 1, 2); topGrid->addWidget(m_spnElixir, 1, 3);
    topGrid->addWidget(new QLabel("Elixir Oscuro:"), 2, 0);  topGrid->addWidget(m_spnDark, 2, 1);
    topGrid->addWidget(new QLabel("Constructores (Ocupados / Total):"), 2, 2);
    auto* bldLay = new QHBoxLayout();
    bldLay->addWidget(m_spnBusyBuilders);
    bldLay->addWidget(new QLabel("/"));
    bldLay->addWidget(m_spnTotalBuilders);
    topGrid->addLayout(bldLay, 2, 3);

    auto* wallBox = new QGroupBox("Wall Upgrades", page);
    auto* wallLay = new QHBoxLayout(wallBox);
    m_chkWallUpgrades = new QCheckBox("Planificar mejora de muros", wallBox);
    m_cmbStopWalls = new QComboBox(wallBox);
    for (int lv = 1; lv <= 18; ++lv) m_cmbStopWalls->addItem(QString("Nivel %1").arg(lv), lv);
    wallLay->addWidget(m_chkWallUpgrades);
    wallLay->addSpacing(20);
    wallLay->addWidget(new QLabel("Detener muros en nivel:"));
    wallLay->addWidget(m_cmbStopWalls);
    wallLay->addStretch();

    auto* midLay = new QHBoxLayout();
    auto* filterBox = new QGroupBox("Attack Filter (Objetivo de Botin)", page);
    auto* filterGrid = new QGridLayout(filterBox);
    m_spnMinGold = new QSpinBox(filterBox);   m_spnMinGold->setRange(0, 5000000); m_spnMinGold->setSingleStep(50000);
    m_spnMinElixir = new QSpinBox(filterBox); m_spnMinElixir->setRange(0, 5000000); m_spnMinElixir->setSingleStep(50000);
    m_spnMinDark = new QSpinBox(filterBox);   m_spnMinDark->setRange(0, 100000);  m_spnMinDark->setSingleStep(1000);
    filterGrid->addWidget(new QLabel("Min Gold:"), 0, 0);   filterGrid->addWidget(m_spnMinGold, 0, 1);
    filterGrid->addWidget(new QLabel("Min Elixir:"), 1, 0); filterGrid->addWidget(m_spnMinElixir, 1, 1);
    filterGrid->addWidget(new QLabel("Min Dark:"), 2, 0);   filterGrid->addWidget(m_spnMinDark, 2, 1);

    auto* condBox = new QGroupBox("Battle Conditions (Metas)", page);
    auto* condGrid = new QGridLayout(condBox);
    m_chkEndStars = new QCheckBox("Objetivo por Estrellas", condBox);
    m_cmbTargetStars = new QComboBox(condBox);
    m_cmbTargetStars->addItems({"1 Estrella", "2 Estrellas", "3 Estrellas"});
    m_chkEndPercent = new QCheckBox("Objetivo por Destruccion %", condBox);
    m_spnTargetPercent = new QSpinBox(condBox);
    m_spnTargetPercent->setRange(1, 100);
    m_spnTargetPercent->setSuffix("%");
    condGrid->addWidget(m_chkEndStars, 0, 0);   condGrid->addWidget(m_cmbTargetStars, 0, 1);
    condGrid->addWidget(m_chkEndPercent, 1, 0); condGrid->addWidget(m_spnTargetPercent, 1, 1);
    midLay->addWidget(filterBox, 1);
    midLay->addWidget(condBox, 1);

    auto* extraBox = new QGroupBox("Extras - Control de Tareas Diarias", page);
    auto* extraGrid = new QGridLayout(extraBox);
    m_chkCollectors = new QCheckBox("Recolectar Minas y Extractores", extraBox);
    m_chkLootCart = new QCheckBox("Revisar Carro de Botin", extraBox);
    m_chkCCLoot = new QCheckBox("Tesoreria del Castillo del Clan", extraBox);
    m_chkObstacles = new QCheckBox("Limpiar Obstaculos y Lapidas", extraBox);
    m_chkHelpers = new QCheckBox("Asignar Ayudante / Aprendiz", extraBox);
    m_chkWeeklyDeal = new QCheckBox("Reclamar Oferta Semanal Gratuita", extraBox);
    m_chkSmartPotions = new QCheckBox("Activar Aviso de Smart Potions", extraBox);
    extraGrid->addWidget(m_chkCollectors, 0, 0);
    extraGrid->addWidget(m_chkLootCart, 0, 1);
    extraGrid->addWidget(m_chkObstacles, 0, 2);
    extraGrid->addWidget(m_chkCCLoot, 1, 0);
    extraGrid->addWidget(m_chkHelpers, 1, 1);
    extraGrid->addWidget(m_chkWeeklyDeal, 1, 2);
    extraGrid->addWidget(m_chkSmartPotions, 2, 0, 1, 2);

    layout->addWidget(topBox);
    layout->addWidget(wallBox);
    layout->addLayout(midLay);
    layout->addWidget(extraBox);
    layout->addStretch();

    auto connectChange = [this](auto* widget, auto signal) {
        connect(widget, signal, this, &MainWindow::syncCurrentProfileFromUi);
    };
    connectChange(m_chkEnableHome, &QCheckBox::toggled);
    connectChange(m_cmbTownHall, kComboChanged);
    connectChange(m_spnGold, kSpinChanged);
    connectChange(m_spnElixir, kSpinChanged);
    connectChange(m_spnDark, kSpinChanged);
    connectChange(m_spnBusyBuilders, kSpinChanged);
    connectChange(m_spnTotalBuilders, kSpinChanged);
    connectChange(m_chkWallUpgrades, &QCheckBox::toggled);
    connectChange(m_cmbStopWalls, kComboChanged);
    connectChange(m_spnMinGold, kSpinChanged);
    connectChange(m_spnMinElixir, kSpinChanged);
    connectChange(m_spnMinDark, kSpinChanged);
    connectChange(m_chkEndStars, &QCheckBox::toggled);
    connectChange(m_cmbTargetStars, kComboChanged);
    connectChange(m_chkEndPercent, &QCheckBox::toggled);
    connectChange(m_spnTargetPercent, kSpinChanged);
    connectChange(m_chkCollectors, &QCheckBox::toggled);
    connectChange(m_chkLootCart, &QCheckBox::toggled);
    connectChange(m_chkCCLoot, &QCheckBox::toggled);
    connectChange(m_chkObstacles, &QCheckBox::toggled);
    connectChange(m_chkHelpers, &QCheckBox::toggled);
    connectChange(m_chkWeeklyDeal, &QCheckBox::toggled);
    connectChange(m_chkSmartPotions, &QCheckBox::toggled);
    return page;
}

QWidget* MainWindow::createAttackArmyPage() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(20, 18, 20, 18);
    layout->setSpacing(14);

    auto* box = new QGroupBox("8 Estrategias de Ejercito Configurables", page);
    auto* grid = new QGridLayout(box);
    m_cmbStrategy = new QComboBox(box);
    for (const auto& s : m_strategies)
        m_cmbStrategy->addItem(s.name + " (" + s.type + ")");

    m_lblStrategyType = new QLabel(box);
    m_lblStrategyComp = new QLabel(box);   m_lblStrategyComp->setWordWrap(true);
    m_lblStrategySpells = new QLabel(box);
    m_lblStrategyNotes = new QLabel(box);  m_lblStrategyNotes->setWordWrap(true);
    m_lblStrategyNotes->setStyleSheet("color: #c4b5fd; padding: 8px; background: #161622; border-radius: 6px;");

    grid->addWidget(new QLabel("Seleccionar Estrategia:"), 0, 0); grid->addWidget(m_cmbStrategy, 0, 1);
    grid->addWidget(new QLabel("Clasificacion:"), 1, 0);        grid->addWidget(m_lblStrategyType, 1, 1);
    grid->addWidget(new QLabel("Tropas base:"), 2, 0);          grid->addWidget(m_lblStrategyComp, 2, 1);
    grid->addWidget(new QLabel("Hechizos sugeridos:"), 3, 0);   grid->addWidget(m_lblStrategySpells, 3, 1);
    grid->addWidget(new QLabel("Orden tactico de despliegue:"), 4, 0); grid->addWidget(m_lblStrategyNotes, 4, 1);

    connect(m_cmbStrategy, kComboChanged, this, [this](int idx) {
        if (idx >= 0 && idx < m_strategies.size()) {
            const auto& s = m_strategies[idx];
            m_lblStrategyType->setText(s.type);
            m_lblStrategyComp->setText(s.composition);
            m_lblStrategySpells->setText(s.spells);
            m_lblStrategyNotes->setText(s.deploymentNotes);
        }
        syncCurrentProfileFromUi();
    });
    layout->addWidget(box);
    layout->addStretch();
    return page;
}

QWidget* MainWindow::createMultiVillagePage() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(20, 18, 20, 18);

    auto* box = new QGroupBox("Gestor Multi-Aldea Local (Hasta 100 Perfiles Independientes)", page);
    auto* vLay = new QVBoxLayout(box);
    m_villageListWidget = new QListWidget(box);
    connect(m_villageListWidget, &QListWidget::currentRowChanged, this, &MainWindow::onVillageSelectionChanged);

    auto* editLay = new QHBoxLayout();
    m_edtVillageName = new QLineEdit(box); m_edtVillageName->setPlaceholderText("Nombre de la aldea");
    m_edtPlayerTag = new QLineEdit(box);   m_edtPlayerTag->setPlaceholderText("#TAGJUGADOR");
    connect(m_edtVillageName, &QLineEdit::editingFinished, this, &MainWindow::syncCurrentProfileFromUi);
    connect(m_edtPlayerTag, &QLineEdit::editingFinished, this, &MainWindow::syncCurrentProfileFromUi);

    auto* btnAdd = new QPushButton("+ Anadir Aldea", box); btnAdd->setObjectName("PrimaryBtn");
    auto* btnDel = new QPushButton("Eliminar Seleccionada", box);
    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::addNewVillage);
    connect(btnDel, &QPushButton::clicked, this, &MainWindow::removeCurrentVillage);

    editLay->addWidget(new QLabel("Nombre:")); editLay->addWidget(m_edtVillageName);
    editLay->addWidget(new QLabel("Tag:"));    editLay->addWidget(m_edtPlayerTag);
    editLay->addWidget(btnAdd); editLay->addWidget(btnDel);
    vLay->addWidget(m_villageListWidget, 1);
    vLay->addLayout(editLay);
    layout->addWidget(box);
    return page;
}

QWidget* MainWindow::createBuilderBasePage() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(20, 18, 20, 18);

    auto* box = new QGroupBox("Builder Base (Aldea del Constructor)", page);
    auto* grid = new QGridLayout(box);
    m_chkEnableBB = new QCheckBox("Incluir seguimiento de Builder Base", box);
    m_cmbBuilderHall = new QComboBox(box);
    for (int bh = 1; bh <= 10; ++bh) m_cmbBuilderHall->addItem(QString("Builder Hall BH%1").arg(bh), bh);
    m_chkRushBH = new QCheckBox("Prioridad Rush BH", box);
    m_spnBBProgress = new QSpinBox(box);
    m_spnBBProgress->setRange(0, 100); m_spnBBProgress->setSuffix("%");

    grid->addWidget(m_chkEnableBB, 0, 0, 1, 2);
    grid->addWidget(new QLabel("Nivel de Taller del Constructor:"), 1, 0); grid->addWidget(m_cmbBuilderHall, 1, 1);
    grid->addWidget(m_chkRushBH, 2, 0, 1, 2);
    grid->addWidget(new QLabel("Progreso estimado de Builder Base:"), 3, 0); grid->addWidget(m_spnBBProgress, 3, 1);

    connect(m_chkEnableBB, &QCheckBox::toggled, this, &MainWindow::syncCurrentProfileFromUi);
    connect(m_cmbBuilderHall, kComboChanged, this, &MainWindow::syncCurrentProfileFromUi);
    connect(m_chkRushBH, &QCheckBox::toggled, this, &MainWindow::syncCurrentProfileFromUi);
    connect(m_spnBBProgress, kSpinChanged, this, &MainWindow::syncCurrentProfileFromUi);
    layout->addWidget(box);
    layout->addStretch();
    return page;
}

QWidget* MainWindow::createUpgradesPage() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(20, 18, 20, 18);

    auto* topLay = new QHBoxLayout();
    m_cmbPlannerMode = new QComboBox(page);
    m_cmbPlannerMode->addItems({"Balanced", "Offensive", "Heroes First", "Defensive", "Max TH", "Rush TH"});
    m_spnPotionsOwned = new QSpinBox(page); m_spnPotionsOwned->setRange(0, 20);

    auto* btnSort = new QPushButton("Ordenar por Prioridad", page); btnSort->setObjectName("PrimaryBtn");
    auto* btnAddUpgrade = new QPushButton("+ Anadir Mejora", page);
    connect(m_cmbPlannerMode, kComboChanged, this, &MainWindow::syncCurrentProfileFromUi);
    connect(m_spnPotionsOwned, kSpinChanged, this, &MainWindow::syncCurrentProfileFromUi);
    connect(btnSort, &QPushButton::clicked, this, &MainWindow::runSmartPlanner);
    connect(btnAddUpgrade, &QPushButton::clicked, this, &MainWindow::addUpgradeRowDialog);

    topLay->addWidget(new QLabel("Modo de Planificacion:")); topLay->addWidget(m_cmbPlannerMode);
    topLay->addSpacing(15);
    topLay->addWidget(new QLabel("Pociones Constructor:")); topLay->addWidget(m_spnPotionsOwned);
    topLay->addStretch(); topLay->addWidget(btnAddUpgrade); topLay->addWidget(btnSort);

    m_tblUpgrades = new QTableWidget(0, 7, page);
    m_tblUpgrades->setHorizontalHeaderLabels({"Edificio / Heroe", "Categoria", "Nivel", "Max TH", "Coste", "Recurso", "Estado"});
    m_tblUpgrades->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_tblUpgrades->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tblUpgrades->setSelectionBehavior(QAbstractItemView::SelectRows);

    m_lblPotionAdvice = new QLabel("Pulsa 'Evaluar Pociones' para comprobar si conviene usar aceleracion.", page);
    m_lblPotionAdvice->setWordWrap(true);
    m_lblPotionAdvice->setStyleSheet("padding: 10px; background: #191927; border-left: 4px solid #7c3aed; border-radius: 4px;");

    layout->addLayout(topLay);
    layout->addWidget(m_tblUpgrades, 1);
    layout->addWidget(m_lblPotionAdvice);
    return page;
}

QWidget* MainWindow::createWallsPage() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(20, 18, 20, 18);

    auto* box = new QGroupBox("Calculadora y Presupuesto de Muros", page);
    auto* grid = new QGridLayout(box);
    m_cmbCurrentWallLv = new QComboBox(box);
    for (int lv = 1; lv <= 18; ++lv) m_cmbCurrentWallLv->addItem(QString("Nivel %1").arg(lv), lv);
    m_spnWallsRemaining = new QSpinBox(box); m_spnWallsRemaining->setRange(0, 325);
    m_chkWallGold = new QCheckBox("Permitir usar Oro", box);
    m_chkWallElixir = new QCheckBox("Permitir usar Elixir", box);
    m_spnWallReserve = new QSpinBox(box);
    m_spnWallReserve->setRange(0, 25000000); m_spnWallReserve->setSingleStep(500000);
    m_lblWallCostSummary = new QLabel(box);
    m_lblWallCostSummary->setWordWrap(true);
    m_lblWallCostSummary->setStyleSheet("font-size: 13px; padding: 12px; background: #161622; border-radius: 6px; color: #e2e8f0;");

    grid->addWidget(new QLabel("Nivel actual de tus muros:"), 0, 0); grid->addWidget(m_cmbCurrentWallLv, 0, 1);
    grid->addWidget(new QLabel("Muros pendientes por subir:"), 1, 0); grid->addWidget(m_spnWallsRemaining, 1, 1);
    grid->addWidget(m_chkWallGold, 2, 0); grid->addWidget(m_chkWallElixir, 2, 1);
    grid->addWidget(new QLabel("Reserva intocable para mejoras:"), 3, 0); grid->addWidget(m_spnWallReserve, 3, 1);
    grid->addWidget(m_lblWallCostSummary, 4, 0, 1, 2);

    connect(m_cmbCurrentWallLv, kComboChanged, this, &MainWindow::syncCurrentProfileFromUi);
    connect(m_spnWallsRemaining, kSpinChanged, this, &MainWindow::syncCurrentProfileFromUi);
    connect(m_chkWallGold, &QCheckBox::toggled, this, &MainWindow::syncCurrentProfileFromUi);
    connect(m_chkWallElixir, &QCheckBox::toggled, this, &MainWindow::syncCurrentProfileFromUi);
    connect(m_spnWallReserve, kSpinChanged, this, &MainWindow::syncCurrentProfileFromUi);
    layout->addWidget(box);
    layout->addStretch();
    return page;
}

QWidget* MainWindow::createVisionPage() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(20, 18, 20, 18);

    auto* box = new QGroupBox("Inspector Visual de Capturas de Aldea (Base para OCR / ONNX)", page);
    auto* vLay = new QVBoxLayout(box);
    auto* btnLoad = new QPushButton("Cargar Captura de Pantalla (.PNG / .JPG)", box);
    btnLoad->setObjectName("PrimaryBtn");
    connect(btnLoad, &QPushButton::clicked, this, &MainWindow::loadScreenshotForInspection);

    m_lblImageInfo = new QLabel("Ninguna captura cargada. En la Fase 2 conectaremos OpenCV + Tesseract/ONNX sobre este visor.", box);
    m_lblImagePreview = new QLabel("Vista previa de la aldea", box);
    m_lblImagePreview->setAlignment(Qt::AlignCenter);
    m_lblImagePreview->setMinimumHeight(360);
    m_lblImagePreview->setStyleSheet("background: #11111a; border: 1px dashed #4c1d95; border-radius: 8px;");

    vLay->addWidget(btnLoad);
    vLay->addWidget(m_lblImageInfo);
    vLay->addWidget(m_lblImagePreview, 1);
    layout->addWidget(box);
    return page;
}

QWidget* MainWindow::createStatsPage() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(20, 18, 20, 18);

    auto* box = new QGroupBox("Auditoria de Aldea Completamente Maximizada", page);
    auto* grid = new QGridLayout(box);
    m_spnHeroesProg = new QSpinBox(box); m_spnHeroesProg->setRange(0, 100); m_spnHeroesProg->setSuffix("%");
    m_spnLabProg = new QSpinBox(box);    m_spnLabProg->setRange(0, 100);    m_spnLabProg->setSuffix("%");
    m_spnPetsProg = new QSpinBox(box);   m_spnPetsProg->setRange(0, 100);   m_spnPetsProg->setSuffix("%");
    m_spnEquipProg = new QSpinBox(box);  m_spnEquipProg->setRange(0, 100);  m_spnEquipProg->setSuffix("%");

    grid->addWidget(new QLabel("Progreso de Heroes:"), 0, 0);      grid->addWidget(m_spnHeroesProg, 0, 1);
    grid->addWidget(new QLabel("Progreso de Laboratorio:"), 1, 0); grid->addWidget(m_spnLabProg, 1, 1);
    grid->addWidget(new QLabel("Progreso de Mascotas:"), 2, 0);    grid->addWidget(m_spnPetsProg, 2, 1);
    grid->addWidget(new QLabel("Equipamiento de Heroes:"), 3, 0);  grid->addWidget(m_spnEquipProg, 3, 1);

    m_barOverallMax = new QProgressBar(box); m_barOverallMax->setRange(0, 100);
    m_lblMaxAuditStatus = new QLabel(box);
    m_lblMaxAuditStatus->setWordWrap(true);
    m_lblMaxAuditStatus->setStyleSheet("font-weight: 600; padding: 10px; background: #161622; border-radius: 6px;");
    grid->addWidget(new QLabel("Progreso Global Ponderado:"), 4, 0); grid->addWidget(m_barOverallMax, 4, 1);
    grid->addWidget(m_lblMaxAuditStatus, 5, 0, 1, 2);

    connect(m_spnHeroesProg, kSpinChanged, this, &MainWindow::syncCurrentProfileFromUi);
    connect(m_spnLabProg, kSpinChanged, this, &MainWindow::syncCurrentProfileFromUi);
    connect(m_spnPetsProg, kSpinChanged, this, &MainWindow::syncCurrentProfileFromUi);
    connect(m_spnEquipProg, kSpinChanged, this, &MainWindow::syncCurrentProfileFromUi);
    layout->addWidget(box);
    layout->addStretch();
    return page;
}

QWidget* MainWindow::createLogsPage() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(20, 18, 20, 18);
    m_txtLogs = new QPlainTextEdit(page);
    m_txtLogs->setReadOnly(true);
    layout->addWidget(m_txtLogs);
    return page;
}

void MainWindow::syncUiFromCurrentProfile() {
    if (m_currentIndex < 0 || m_currentIndex >= m_profiles.size()) return;
    m_loadingUi = true;
    const auto& p = m_profiles[m_currentIndex];

    m_chkEnableHome->setChecked(p.homeVillageEnabled);
    m_cmbTownHall->setCurrentIndex(std::clamp(p.townHall - 1, 0, 17));
    m_spnGold->setValue(static_cast<int>(std::min(50000000LL, p.gold)));
    m_spnElixir->setValue(static_cast<int>(std::min(50000000LL, p.elixir)));
    m_spnDark->setValue(static_cast<int>(std::min(600000LL, p.darkElixir)));
    m_spnBusyBuilders->setValue(p.busyBuilders);
    m_spnTotalBuilders->setValue(p.totalBuilders);

    m_chkWallUpgrades->setChecked(p.upgradeWallsEnabled);
    m_cmbStopWalls->setCurrentIndex(std::clamp(p.stopWallsAtLevel - 1, 0, 17));
    m_spnMinGold->setValue(static_cast<int>(p.minGoldFilter));
    m_spnMinElixir->setValue(static_cast<int>(p.minElixirFilter));
    m_spnMinDark->setValue(static_cast<int>(p.minDarkFilter));
    m_chkEndStars->setChecked(p.endOnStars);
    m_cmbTargetStars->setCurrentIndex(std::clamp(p.targetStars - 1, 0, 2));
    m_chkEndPercent->setChecked(p.endOnPercent);
    m_spnTargetPercent->setValue(p.targetPercent);

    m_chkCollectors->setChecked(p.chkCollectors);
    m_chkLootCart->setChecked(p.chkLootCart);
    m_chkCCLoot->setChecked(p.chkCCLoot);
    m_chkObstacles->setChecked(p.chkClearObstacles);
    m_chkHelpers->setChecked(p.chkStartHelpers);
    m_chkWeeklyDeal->setChecked(p.chkWeeklyDeal);
    m_chkSmartPotions->setChecked(p.chkSmartPotions);

    m_cmbStrategy->setCurrentIndex(std::clamp(p.selectedStrategyIndex, 0, static_cast<int>(m_strategies.size()) - 1));
    if (!m_strategies.isEmpty()) {
        const auto& s = m_strategies[m_cmbStrategy->currentIndex()];
        m_lblStrategyType->setText(s.type);
        m_lblStrategyComp->setText(s.composition);
        m_lblStrategySpells->setText(s.spells);
        m_lblStrategyNotes->setText(s.deploymentNotes);
    }

    m_edtVillageName->setText(p.name);
    m_edtPlayerTag->setText(p.playerTag);
    m_chkEnableBB->setChecked(p.builderBaseEnabled);
    m_cmbBuilderHall->setCurrentIndex(std::clamp(p.builderHall - 1, 0, 9));
    m_chkRushBH->setChecked(p.rushBH);
    m_spnBBProgress->setValue(p.builderBaseProgress);

    int modeIdx = m_cmbPlannerMode->findText(p.plannerMode);
    if (modeIdx >= 0) m_cmbPlannerMode->setCurrentIndex(modeIdx);
    m_spnPotionsOwned->setValue(p.builderPotionsOwned);

    m_cmbCurrentWallLv->setCurrentIndex(std::clamp(p.currentWallLevel - 1, 0, 17));
    m_spnWallsRemaining->setValue(p.wallCountRemaining);
    m_chkWallGold->setChecked(p.useGoldForWalls);
    m_chkWallElixir->setChecked(p.useElixirForWalls);
    m_spnWallReserve->setValue(static_cast<int>(p.resourceReserve));

    m_spnHeroesProg->setValue(p.heroesProgress);
    m_spnLabProg->setValue(p.labProgress);
    m_spnPetsProg->setValue(p.petsProgress);
    m_spnEquipProg->setValue(p.equipmentProgress);

    m_villageListWidget->blockSignals(true);
    m_villageListWidget->clear();
    for (int i = 0; i < m_profiles.size(); ++i) {
        const auto& vp = m_profiles[i];
        m_villageListWidget->addItem(QString("%1  |  TH%2  |  Constructores: %3/%4  |  %5")
            .arg(vp.name).arg(vp.townHall).arg(vp.busyBuilders).arg(vp.totalBuilders).arg(vp.playerTag));
    }
    m_villageListWidget->setCurrentRow(m_currentIndex);
    m_villageListWidget->blockSignals(false);

    m_statusVillageLbl->setText(QString("Aldea activa: %1 (TH%2) - %3/100 perfiles")
        .arg(p.name).arg(p.townHall).arg(m_profiles.size()));

    refreshUpgradesTable();
    refreshWallStats();
    refreshMaxAudit();
    m_loadingUi = false;
}

void MainWindow::syncCurrentProfileFromUi() {
    if (m_loadingUi || m_currentIndex < 0 || m_currentIndex >= m_profiles.size()) return;
    auto& p = m_profiles[m_currentIndex];
    p.homeVillageEnabled = m_chkEnableHome->isChecked();
    p.townHall = m_cmbTownHall->currentIndex() + 1;
    p.gold = m_spnGold->value();
    p.elixir = m_spnElixir->value();
    p.darkElixir = m_spnDark->value();
    p.busyBuilders = m_spnBusyBuilders->value();
    p.totalBuilders = m_spnTotalBuilders->value();
    p.upgradeWallsEnabled = m_chkWallUpgrades->isChecked();
    p.stopWallsAtLevel = m_cmbStopWalls->currentIndex() + 1;
    p.minGoldFilter = m_spnMinGold->value();
    p.minElixirFilter = m_spnMinElixir->value();
    p.minDarkFilter = m_spnMinDark->value();
    p.endOnStars = m_chkEndStars->isChecked();
    p.targetStars = m_cmbTargetStars->currentIndex() + 1;
    p.endOnPercent = m_chkEndPercent->isChecked();
    p.targetPercent = m_spnTargetPercent->value();
    p.chkCollectors = m_chkCollectors->isChecked();
    p.chkLootCart = m_chkLootCart->isChecked();
    p.chkCCLoot = m_chkCCLoot->isChecked();
    p.chkClearObstacles = m_chkObstacles->isChecked();
    p.chkStartHelpers = m_chkHelpers->isChecked();
    p.chkWeeklyDeal = m_chkWeeklyDeal->isChecked();
    p.chkSmartPotions = m_chkSmartPotions->isChecked();
    p.selectedStrategyIndex = m_cmbStrategy->currentIndex();
    if (!m_edtVillageName->text().trimmed().isEmpty()) p.name = m_edtVillageName->text().trimmed();
    p.playerTag = m_edtPlayerTag->text().trimmed();
    p.builderBaseEnabled = m_chkEnableBB->isChecked();
    p.builderHall = m_cmbBuilderHall->currentIndex() + 1;
    p.rushBH = m_chkRushBH->isChecked();
    p.builderBaseProgress = m_spnBBProgress->value();
    p.plannerMode = m_cmbPlannerMode->currentText();
    p.builderPotionsOwned = m_spnPotionsOwned->value();
    p.currentWallLevel = m_cmbCurrentWallLv->currentIndex() + 1;
    p.wallCountRemaining = m_spnWallsRemaining->value();
    p.useGoldForWalls = m_chkWallGold->isChecked();
    p.useElixirForWalls = m_chkWallElixir->isChecked();
    p.resourceReserve = m_spnWallReserve->value();
    p.heroesProgress = m_spnHeroesProg->value();
    p.labProgress = m_spnLabProg->value();
    p.petsProgress = m_spnPetsProg->value();
    p.equipmentProgress = m_spnEquipProg->value();

    refreshWallStats();
    refreshMaxAudit();
    m_statusVillageLbl->setText(QString("Aldea activa: %1 (TH%2) - %3/100 perfiles")
        .arg(p.name).arg(p.townHall).arg(m_profiles.size()));
}

void MainWindow::refreshUpgradesTable() {
    const auto& p = m_profiles[m_currentIndex];
    m_tblUpgrades->setRowCount(static_cast<int>(p.upgrades.size()));
    for (int i = 0; i < p.upgrades.size(); ++i) {
        const auto& u = p.upgrades[i];
        m_tblUpgrades->setItem(i, 0, new QTableWidgetItem(u.name));
        m_tblUpgrades->setItem(i, 1, new QTableWidgetItem(u.category));
        m_tblUpgrades->setItem(i, 2, new QTableWidgetItem(QString("%1 -> %2").arg(u.currentLevel).arg(u.targetLevel)));
        m_tblUpgrades->setItem(i, 3, new QTableWidgetItem(QString::number(u.maxLevelForTH)));
        m_tblUpgrades->setItem(i, 4, new QTableWidgetItem(QLocale().toString(u.cost)));
        m_tblUpgrades->setItem(i, 5, new QTableWidgetItem(u.resourceType));
        m_tblUpgrades->setItem(i, 6, new QTableWidgetItem(
            u.inProgress ? QString("En curso (%1h)").arg(u.hoursRemaining) : "En cola"));
    }
}

void MainWindow::refreshWallStats() {
    const auto& p = m_profiles[m_currentIndex];
    m_lblWallCostSummary->setText(
        QString("- Coste unitario siguiente nivel (Nivel %1): %2\n"
                "- Coste total restante hasta Nivel %3: %4\n"
                "- Muros mejorables AHORA (respetando tu reserva): %5")
            .arg(std::min(18, p.currentWallLevel + 1))
            .arg(QLocale().toString(PlannerEngine::wallUnitCost(p.currentWallLevel + 1)))
            .arg(p.stopWallsAtLevel)
            .arg(QLocale().toString(PlannerEngine::totalRemainingWallCost(p)))
            .arg(PlannerEngine::affordableWallsNow(p)));
}

void MainWindow::refreshMaxAudit() {
    auto audit = PlannerEngine::evaluateMaximization(m_profiles[m_currentIndex]);
    m_barOverallMax->setValue(static_cast<int>(audit.overallPercent));
    m_lblMaxAuditStatus->setText(audit.summaryText);
}

void MainWindow::addNewVillage() {
    if (m_profiles.size() >= 100) {
        QMessageBox::warning(this, "Limite alcanzado", "Ya has alcanzado el maximo de 100 perfiles de aldeas.");
        return;
    }
    VillageProfile np;
    np.name = QString("Aldea #%1").arg(m_profiles.size() + 1);
    np.townHall = 14;
    np.upgrades = PlannerEngine::defaultUpgradesForTH(np.townHall);
    np.research = PlannerEngine::defaultResearchForTH(np.townHall);
    m_profiles.append(np);
    m_currentIndex = static_cast<int>(m_profiles.size()) - 1;
    syncUiFromCurrentProfile();
    saveProfilesToDisk();
    appendLog("Nueva aldea creada: " + np.name);
}

void MainWindow::removeCurrentVillage() {
    if (m_profiles.size() <= 1) {
        QMessageBox::information(this, "Aviso", "Debe existir al menos una aldea en el gestor.");
        return;
    }
    QString removed = m_profiles[m_currentIndex].name;
    m_profiles.removeAt(m_currentIndex);
    m_currentIndex = std::clamp(m_currentIndex, 0, static_cast<int>(m_profiles.size()) - 1);
    syncUiFromCurrentProfile();
    saveProfilesToDisk();
    appendLog("Aldea eliminada: " + removed);
}

void MainWindow::onVillageSelectionChanged(int row) {
    if (m_loadingUi || row < 0 || row >= m_profiles.size()) return;
    m_currentIndex = row;
    syncUiFromCurrentProfile();
    appendLog("Cambiado perfil activo a: " + m_profiles[row].name);
}

void MainWindow::runSmartPlanner() {
    auto& p = m_profiles[m_currentIndex];
    PlannerEngine::sortUpgradesByMode(p.upgrades, p.plannerMode);
    refreshUpgradesTable();
    saveProfilesToDisk();
    m_sidebar->setCurrentRow(4);
    appendLog(QString("Cola de mejoras optimizada con modo '%1' para %2.").arg(p.plannerMode, p.name));
}

void MainWindow::runPotionCheck() {
    auto adv = PlannerEngine::evaluateSmartPotion(m_profiles[m_currentIndex]);
    m_lblPotionAdvice->setText(adv.reason);
    m_sidebar->setCurrentRow(4);
    appendLog("Smart Potions: " + adv.reason);
}

void MainWindow::addUpgradeRowDialog() {
    auto& p = m_profiles[m_currentIndex];
    if (p.upgrades.size() >= 18) {
        QMessageBox::information(this, "Cola llena", "Ya tienes las 18 ranuras de planificacion ocupadas en esta aldea.");
        return;
    }
    bool ok = false;
    QString name = QInputDialog::getText(this, "Nueva Mejora", "Nombre del edificio o heroe:",
                                         QLineEdit::Normal, "Torre de Arqueras", &ok);
    if (!ok || name.trimmed().isEmpty()) return;
    UpgradeSlot slot;
    slot.name = name.trimmed();
    slot.category = "Defensive";
    slot.currentLevel = 15;
    slot.targetLevel = 16;
    slot.maxLevelForTH = 18;
    slot.cost = 9500000;
    slot.resourceType = "Oro";
    slot.durationHours = 96;
    p.upgrades.append(slot);
    refreshUpgradesTable();
    refreshMaxAudit();
    saveProfilesToDisk();
    appendLog("Anadida mejora a la cola: " + slot.name);
}

void MainWindow::loadScreenshotForInspection() {
    QString path = QFileDialog::getOpenFileName(this, "Seleccionar Captura de Clash of Clans",
                                                QString(), "Imagenes (*.png *.jpg *.jpeg *.bmp)");
    if (path.isEmpty()) return;
    QPixmap pix(path);
    if (pix.isNull()) {
        QMessageBox::warning(this, "Error", "No se pudo abrir la imagen seleccionada.");
        return;
    }
    m_lblImageInfo->setText(QString("Captura cargada: %1 (%2x%3 px) - Lista para conectar motor OCR/YOLO.")
        .arg(QFileInfo(path).fileName()).arg(pix.width()).arg(pix.height()));
    m_lblImagePreview->setPixmap(pix.scaled(m_lblImagePreview->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    appendLog("Captura cargada en el inspector visual: " + path);
}

void MainWindow::appendLog(const QString& message) {
    if (!m_txtLogs) return;
    m_txtLogs->appendPlainText(QString("[%1] %2")
        .arg(QDateTime::currentDateTime().toString("HH:mm:ss"), message));
}