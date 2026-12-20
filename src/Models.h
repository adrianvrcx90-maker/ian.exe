#pragma once

#include <QString>
#include <QList>
#include <QJsonObject>
#include <QJsonArray>

struct UpgradeSlot {
    QString name;
    QString category;
    int currentLevel = 1;
    int targetLevel = 2;
    int maxLevelForTH = 2;
    long long cost = 1000000;
    QString resourceType = "Oro";
    int durationHours = 24;
    bool inProgress = false;
    int hoursRemaining = 0;

    QJsonObject toJson() const {
        QJsonObject o;
        o["name"] = name;
        o["category"] = category;
        o["currentLevel"] = currentLevel;
        o["targetLevel"] = targetLevel;
        o["maxLevelForTH"] = maxLevelForTH;
        o["cost"] = static_cast<qint64>(cost);
        o["resourceType"] = resourceType;
        o["durationHours"] = durationHours;
        o["inProgress"] = inProgress;
        o["hoursRemaining"] = hoursRemaining;
        return o;
    }

    static UpgradeSlot fromJson(const QJsonObject& o) {
        UpgradeSlot s;
        s.name = o["name"].toString();
        s.category = o["category"].toString("Defensive");
        s.currentLevel = o["currentLevel"].toInt(1);
        s.targetLevel = o["targetLevel"].toInt(2);
        s.maxLevelForTH = o["maxLevelForTH"].toInt(2);
        s.cost = o["cost"].toInteger(1000000);
        s.resourceType = o["resourceType"].toString("Oro");
        s.durationHours = o["durationHours"].toInt(24);
        s.inProgress = o["inProgress"].toBool(false);
        s.hoursRemaining = o["hoursRemaining"].toInt(0);
        return s;
    }
};

struct ArmyStrategy {
    QString id;
    QString name;
    QString type;
    QString composition;
    QString spells;
    QString deploymentNotes;
};

struct VillageProfile {
    QString name = "Aldea Principal";
    QString playerTag = "#ABC123XYZ";
    bool homeVillageEnabled = true;

    int townHall = 16;
    int totalBuilders = 6;
    int busyBuilders = 4;

    long long gold = 8500000;
    long long elixir = 7200000;
    long long darkElixir = 145000;

    long long minGoldFilter = 400000;
    long long minElixirFilter = 400000;
    long long minDarkFilter = 4000;
    bool endOnStars = true;
    int targetStars = 2;
    bool endOnPercent = false;
    int targetPercent = 50;

    int selectedStrategyIndex = 0;
    QString plannerMode = "Balanced";

    bool upgradeWallsEnabled = true;
    int currentWallLevel = 15;
    int stopWallsAtLevel = 17;
    int wallCountRemaining = 120;
    bool useGoldForWalls = true;
    bool useElixirForWalls = true;
    long long resourceReserve = 2000000;

    bool builderBaseEnabled = true;
    int builderHall = 10;
    bool rushBH = false;
    int builderBaseProgress = 75;

    int heroesProgress = 85;
    int labProgress = 90;
    int petsProgress = 70;
    int equipmentProgress = 65;

    int builderPotionsOwned = 3;

    bool chkCollectors = true;
    bool chkLootCart = false;
    bool chkCCLoot = false;
    bool chkClearObstacles = true;
    bool chkStartHelpers = true;
    bool chkWeeklyDeal = true;
    bool chkSmartPotions = true;

    QList<UpgradeSlot> upgrades;
    QList<UpgradeSlot> research;

    QJsonObject toJson() const {
        QJsonObject o;
        o["name"] = name;
        o["playerTag"] = playerTag;
        o["homeVillageEnabled"] = homeVillageEnabled;
        o["townHall"] = townHall;
        o["totalBuilders"] = totalBuilders;
        o["busyBuilders"] = busyBuilders;
        o["gold"] = static_cast<qint64>(gold);
        o["elixir"] = static_cast<qint64>(elixir);
        o["darkElixir"] = static_cast<qint64>(darkElixir);
        o["minGoldFilter"] = static_cast<qint64>(minGoldFilter);
        o["minElixirFilter"] = static_cast<qint64>(minElixirFilter);
        o["minDarkFilter"] = static_cast<qint64>(minDarkFilter);
        o["endOnStars"] = endOnStars;
        o["targetStars"] = targetStars;
        o["endOnPercent"] = endOnPercent;
        o["targetPercent"] = targetPercent;
        o["selectedStrategyIndex"] = selectedStrategyIndex;
        o["plannerMode"] = plannerMode;
        o["upgradeWallsEnabled"] = upgradeWallsEnabled;
        o["currentWallLevel"] = currentWallLevel;
        o["stopWallsAtLevel"] = stopWallsAtLevel;
        o["wallCountRemaining"] = wallCountRemaining;
        o["useGoldForWalls"] = useGoldForWalls;
        o["useElixirForWalls"] = useElixirForWalls;
        o["resourceReserve"] = static_cast<qint64>(resourceReserve);
        o["builderBaseEnabled"] = builderBaseEnabled;
        o["builderHall"] = builderHall;
        o["rushBH"] = rushBH;
        o["builderBaseProgress"] = builderBaseProgress;
        o["heroesProgress"] = heroesProgress;
        o["labProgress"] = labProgress;
        o["petsProgress"] = petsProgress;
        o["equipmentProgress"] = equipmentProgress;
        o["builderPotionsOwned"] = builderPotionsOwned;
        o["chkCollectors"] = chkCollectors;
        o["chkLootCart"] = chkLootCart;
        o["chkCCLoot"] = chkCCLoot;
        o["chkClearObstacles"] = chkClearObstacles;
        o["chkStartHelpers"] = chkStartHelpers;
        o["chkWeeklyDeal"] = chkWeeklyDeal;
        o["chkSmartPotions"] = chkSmartPotions;

        QJsonArray upArr;
        for (const auto& u : upgrades) upArr.append(u.toJson());
        o["upgrades"] = upArr;

        QJsonArray resArr;
        for (const auto& r : research) resArr.append(r.toJson());
        o["research"] = resArr;
        return o;
    }

    static VillageProfile fromJson(const QJsonObject& o) {
        VillageProfile p;
        p.name = o["name"].toString("Aldea");
        p.playerTag = o["playerTag"].toString("#000000");
        p.homeVillageEnabled = o["homeVillageEnabled"].toBool(true);
        p.townHall = o["townHall"].toInt(16);
        p.totalBuilders = o["totalBuilders"].toInt(6);
        p.busyBuilders = o["busyBuilders"].toInt(0);
        p.gold = o["gold"].toInteger(5000000);
        p.elixir = o["elixir"].toInteger(5000000);
        p.darkElixir = o["darkElixir"].toInteger(50000);
        p.minGoldFilter = o["minGoldFilter"].toInteger(100000);
        p.minElixirFilter = o["minElixirFilter"].toInteger(0);
        p.minDarkFilter = o["minDarkFilter"].toInteger(0);
        p.endOnStars = o["endOnStars"].toBool(true);
        p.targetStars = o["targetStars"].toInt(2);
        p.endOnPercent = o["endOnPercent"].toBool(false);
        p.targetPercent = o["targetPercent"].toInt(50);
        p.selectedStrategyIndex = o["selectedStrategyIndex"].toInt(0);
        p.plannerMode = o["plannerMode"].toString("Balanced");
        p.upgradeWallsEnabled = o["upgradeWallsEnabled"].toBool(true);
        p.currentWallLevel = o["currentWallLevel"].toInt(15);
        p.stopWallsAtLevel = o["stopWallsAtLevel"].toInt(17);
        p.wallCountRemaining = o["wallCountRemaining"].toInt(100);
        p.useGoldForWalls = o["useGoldForWalls"].toBool(true);
        p.useElixirForWalls = o["useElixirForWalls"].toBool(true);
        p.resourceReserve = o["resourceReserve"].toInteger(2000000);
        p.builderBaseEnabled = o["builderBaseEnabled"].toBool(true);
        p.builderHall = o["builderHall"].toInt(10);
        p.rushBH = o["rushBH"].toBool(false);
        p.builderBaseProgress = o["builderBaseProgress"].toInt(75);
        p.heroesProgress = o["heroesProgress"].toInt(80);
        p.labProgress = o["labProgress"].toInt(85);
        p.petsProgress = o["petsProgress"].toInt(70);
        p.equipmentProgress = o["equipmentProgress"].toInt(60);
        p.builderPotionsOwned = o["builderPotionsOwned"].toInt(3);
        p.chkCollectors = o["chkCollectors"].toBool(true);
        p.chkLootCart = o["chkLootCart"].toBool(false);
        p.chkCCLoot = o["chkCCLoot"].toBool(false);
        p.chkClearObstacles = o["chkClearObstacles"].toBool(true);
        p.chkStartHelpers = o["chkStartHelpers"].toBool(true);
        p.chkWeeklyDeal = o["chkWeeklyDeal"].toBool(true);
        p.chkSmartPotions = o["chkSmartPotions"].toBool(true);

        for (const auto& v : o["upgrades"].toArray())
            p.upgrades.append(UpgradeSlot::fromJson(v.toObject()));
        for (const auto& v : o["research"].toArray())
            p.research.append(UpgradeSlot::fromJson(v.toObject()));
        return p;
    }
};