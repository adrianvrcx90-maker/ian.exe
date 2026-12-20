#pragma once

#include <QMainWindow>
#include <QListWidget>
#include <QStackedWidget>
#include <QCheckBox>
#include <QSpinBox>
#include <QComboBox>
#include <QLabel>
#include <QTableWidget>
#include <QProgressBar>
#include <QPlainTextEdit>
#include <QLineEdit>
#include "Models.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void syncUiFromCurrentProfile();
    void syncCurrentProfileFromUi();
    void addNewVillage();
    void removeCurrentVillage();
    void onVillageSelectionChanged(int row);
    void runSmartPlanner();
    void runPotionCheck();
    void addUpgradeRowDialog();
    void loadScreenshotForInspection();
    void saveProfilesToDisk();

private:
    void setupUi();
    QWidget* createGeneralPage();
    QWidget* createAttackArmyPage();
    QWidget* createMultiVillagePage();
    QWidget* createBuilderBasePage();
    QWidget* createUpgradesPage();
    QWidget* createWallsPage();
    QWidget* createVisionPage();
    QWidget* createStatsPage();
    QWidget* createLogsPage();

    void loadProfilesFromDisk();
    void refreshUpgradesTable();
    void refreshWallStats();
    void refreshMaxAudit();
    void appendLog(const QString& message);
    QString dataFilePath() const;

    QList<VillageProfile> m_profiles;
    QList<ArmyStrategy> m_strategies;
    int m_currentIndex = 0;
    bool m_loadingUi = false;

    QListWidget* m_sidebar = nullptr;
    QStackedWidget* m_pages = nullptr;
    QLabel* m_statusVillageLbl = nullptr;
    QLabel* m_statusModeLbl = nullptr;

    QCheckBox* m_chkEnableHome = nullptr;
    QComboBox* m_cmbTownHall = nullptr;
    QSpinBox* m_spnGold = nullptr;
    QSpinBox* m_spnElixir = nullptr;
    QSpinBox* m_spnDark = nullptr;
    QSpinBox* m_spnBusyBuilders = nullptr;
    QSpinBox* m_spnTotalBuilders = nullptr;
    QCheckBox* m_chkWallUpgrades = nullptr;
    QComboBox* m_cmbStopWalls = nullptr;
    QSpinBox* m_spnMinGold = nullptr;
    QSpinBox* m_spnMinElixir = nullptr;
    QSpinBox* m_spnMinDark = nullptr;
    QCheckBox* m_chkEndStars = nullptr;
    QComboBox* m_cmbTargetStars = nullptr;
    QCheckBox* m_chkEndPercent = nullptr;
    QSpinBox* m_spnTargetPercent = nullptr;
    QCheckBox* m_chkCollectors = nullptr;
    QCheckBox* m_chkLootCart = nullptr;
    QCheckBox* m_chkCCLoot = nullptr;
    QCheckBox* m_chkObstacles = nullptr;
    QCheckBox* m_chkHelpers = nullptr;
    QCheckBox* m_chkWeeklyDeal = nullptr;
    QCheckBox* m_chkSmartPotions = nullptr;

    QComboBox* m_cmbStrategy = nullptr;
    QLabel* m_lblStrategyType = nullptr;
    QLabel* m_lblStrategyComp = nullptr;
    QLabel* m_lblStrategySpells = nullptr;
    QLabel* m_lblStrategyNotes = nullptr;

    QListWidget* m_villageListWidget = nullptr;
    QLineEdit* m_edtVillageName = nullptr;
    QLineEdit* m_edtPlayerTag = nullptr;

    QCheckBox* m_chkEnableBB = nullptr;
    QComboBox* m_cmbBuilderHall = nullptr;
    QCheckBox* m_chkRushBH = nullptr;
    QSpinBox* m_spnBBProgress = nullptr;

    QComboBox* m_cmbPlannerMode = nullptr;
    QSpinBox* m_spnPotionsOwned = nullptr;
    QTableWidget* m_tblUpgrades = nullptr;
    QLabel* m_lblPotionAdvice = nullptr;

    QComboBox* m_cmbCurrentWallLv = nullptr;
    QSpinBox* m_spnWallsRemaining = nullptr;
    QCheckBox* m_chkWallGold = nullptr;
    QCheckBox* m_chkWallElixir = nullptr;
    QSpinBox* m_spnWallReserve = nullptr;
    QLabel* m_lblWallCostSummary = nullptr;

    QLabel* m_lblImagePreview = nullptr;
    QLabel* m_lblImageInfo = nullptr;

    QSpinBox* m_spnHeroesProg = nullptr;
    QSpinBox* m_spnLabProg = nullptr;
    QSpinBox* m_spnPetsProg = nullptr;
    QSpinBox* m_spnEquipProg = nullptr;
    QProgressBar* m_barOverallMax = nullptr;
    QLabel* m_lblMaxAuditStatus = nullptr;

    QPlainTextEdit* m_txtLogs = nullptr;
};