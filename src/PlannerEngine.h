#pragma once

#include "Models.h"

struct PotionAdvice {
    bool recommendUse = false;
    int totalHoursSaved = 0;
    QString reason;
};

struct MaxAuditResult {
    bool isFullyMaxed = false;
    double overallPercent = 0.0;
    int buildingsPercent = 0;
    int wallsPercent = 0;
    int pendingUpgrades = 0;
    QString summaryText;
};

class PlannerEngine {
public:
    static QList<ArmyStrategy> defaultStrategies();
    static QList<UpgradeSlot> defaultUpgradesForTH(int th);
    static QList<UpgradeSlot> defaultResearchForTH(int th);

    static void sortUpgradesByMode(QList<UpgradeSlot>& list, const QString& mode);
    static long long wallUnitCost(int targetLevel);
    static long long totalRemainingWallCost(const VillageProfile& profile);
    static int affordableWallsNow(const VillageProfile& profile);

    static PotionAdvice evaluateSmartPotion(const VillageProfile& profile);
    static MaxAuditResult evaluateMaximization(const VillageProfile& profile);
};