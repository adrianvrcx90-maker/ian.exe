#include "PlannerEngine.h"
#include <algorithm>

QList<ArmyStrategy> PlannerEngine::defaultStrategies() {
    return {
        {"edrag", "Electro Dragon", "Aerea Pesada",
         "8x Dragon Electrico, 8x Globo Bombastico",
         "4x Furia, 3x Hielo",
         "Tanques y Globos delante para absorber minas aereas; Dragones en linea y Habilidad del Centinela en el nucleo."},
        {"dragon", "Dragon Classic", "Aerea",
         "14x Dragon, 6x Globo Bombastico",
         "6x Rayo, 1x Terremoto, 2x Furia",
         "Eliminar 2 defensas aereas con rayos antes de desplegar linea principal con Rey/Reina limpiando esquinas."},
        {"valk_quake", "Valkyrie + Quake", "Terrestre Smash",
         "22x Valquiria, 2x Golem, 6x Mago",
         "4x Terremoto, 2x Furia, 1x Curacion",
         "Abrir compartimentos centrales con 4 terremotos; Golems primero, embudo con Magos y Valquirias al centro."},
        {"valk_side", "Valkyrie 1 Side", "Terrestre Rapida",
         "26x Valquiria, 4x Rompemuros, 4x Bebe Dragon",
         "3x Furia, 2x Curacion, 1x Veneno",
         "Barrido frontal desde el flanco con mas almacenes expuestos. Ideal para farming rapido de 2 estrellas."},
        {"barch_gob", "BArch / Sneaky Goblin", "Farming de Botin",
         "60x Barbaro, 60x Arquera, 40x Duende Furtivo",
         "2x Salto, 2x Prisa, 3x Invisibilidad",
         "Recolectores exteriores primero con BArch; Salto + Invisibilidad hacia Almacenes y Ayuntamiento."},
        {"super_minion", "Super Minion", "Aerea / Rango",
         "18x Super Esbirro, 12x Globo, 2x Sabueso de Lava",
         "3x Furia, 5x Hielo",
         "Sabuesos delante para tanquear cohetes; Super Esbirros detras aprovechando los primeros disparos de largo alcance."},
        {"super_barb", "Super Barbarian", "Farming 50%",
         "64x Super Barbaro",
         "4x Rayo, 2x Furia, 1x Salto",
         "Rodeo perimetral asegurando el 50% de destruccion y todo el botin exterior sin desperdiciar tropas."},
        {"thrower_smash", "Thrower Smash", "Terrestre Elite (TH16+)",
         "5x Lanzador, 5x Sanadora, 2x Golem de Hielo, 4x Super Rompemuros",
         "3x Furia, 2x Hielo, 1x Salto, 1x Veneno",
         "Caminata de la Reina o Centinela inicial, Golems de Hielo delante y Lanzadores con Sanadoras rumbo al TH."}
    };
}

QList<UpgradeSlot> PlannerEngine::defaultUpgradesForTH(int th) {
    int baseLv = std::max(1, th - 2);
    return {
        {"Laboratorio", "Offensive", baseLv, baseLv + 1, baseLv + 1, 12000000, "Elixir", 120, true, 18},
        {"Reina Arquera", "Hero", th * 5 - 5, th * 5 - 4, th * 5, 240000, "Oscuro", 144, true, 36},
        {"Castillo del Clan", "Offensive", baseLv, baseLv + 1, baseLv + 1, 15000000, "Oro", 168, true, 52},
        {"Aguila de Artilleria / Monolito", "Defensive", 4, 5, 6, 18000000, "Oro", 192, true, 4},
        {"Campamento #1", "Offensive", baseLv, baseLv + 1, baseLv + 1, 14000000, "Elixir", 144, false, 0},
        {"Torre Infernal #1", "Defensive", baseLv - 4, baseLv - 3, baseLv - 2, 16500000, "Oro", 168, false, 0},
        {"Gran Centinela", "Hero", th * 3, th * 3 + 1, th * 4, 13500000, "Elixir", 120, false, 0},
        {"Ballesta #1", "Defensive", baseLv - 3, baseLv - 2, baseLv - 1, 15000000, "Oro", 144, false, 0},
        {"Almacen de Oro #1", "Economy", baseLv, baseLv + 1, baseLv + 1, 6500000, "Elixir", 72, false, 0},
        {"Almacen de Elixir #1", "Economy", baseLv, baseLv + 1, baseLv + 1, 6500000, "Oro", 72, false, 0}
    };
}

QList<UpgradeSlot> PlannerEngine::defaultResearchForTH(int th) {
    int lv = std::max(1, th - 4);
    return {
        {"Dragon Electrico", "Offensive", lv, lv + 1, lv + 1, 16000000, "Elixir", 192, true, 40},
        {"Globo Bombastico", "Offensive", lv + 2, lv + 3, lv + 3, 13000000, "Elixir", 144, false, 0},
        {"Hechizo de Furia", "Offensive", 5, 6, 6, 11000000, "Elixir", 120, false, 0},
        {"Valquiria", "Offensive", lv + 1, lv + 2, lv + 2, 180000, "Oscuro", 168, false, 0}
    };
}

void PlannerEngine::sortUpgradesByMode(QList<UpgradeSlot>& list, const QString& mode) {
    auto score = [&](const UpgradeSlot& s) -> int {
        if (s.inProgress) return 1000;
        if (mode == "Offensive") {
            if (s.category == "Offensive") return 90;
            if (s.category == "Hero") return 80;
            if (s.category == "Economy") return 50;
            return 20;
        }
        if (mode == "Heroes First") {
            if (s.category == "Hero") return 95;
            if (s.category == "Offensive") return 75;
            return 30;
        }
        if (mode == "Defensive") {
            if (s.category == "Defensive") return 95;
            if (s.category == "Trap") return 70;
            return 40;
        }
        if (mode == "Rush TH") {
            if (s.name.contains("Laboratorio") || s.name.contains("Campamento") || s.category == "Economy") return 95;
            if (s.category == "Offensive") return 80;
            return 10;
        }
        if (mode == "Max TH") return 100 - s.durationHours / 10;
        if (s.category == "Offensive") return 85;
        if (s.category == "Hero") return 80;
        if (s.category == "Defensive") return 70;
        return 60;
    };
    std::stable_sort(list.begin(), list.end(), [&](const UpgradeSlot& a, const UpgradeSlot& b) {
        return score(a) > score(b);
    });
}

long long PlannerEngine::wallUnitCost(int targetLevel) {
    if (targetLevel <= 8) return 50000LL * targetLevel;
    switch (targetLevel) {
        case 9:  return 100000LL;
        case 10: return 200000LL;
        case 11: return 500000LL;
        case 12: return 1000000LL;
        case 13: return 1500000LL;
        case 14: return 2500000LL;
        case 15: return 4000000LL;
        case 16: return 5000000LL;
        case 17: return 7000000LL;
        default: return 9000000LL;
    }
}

long long PlannerEngine::totalRemainingWallCost(const VillageProfile& profile) {
    if (profile.currentWallLevel >= profile.stopWallsAtLevel) return 0;
    long long costPerWall = 0;
    for (int lv = profile.currentWallLevel + 1; lv <= profile.stopWallsAtLevel; ++lv)
        costPerWall += wallUnitCost(lv);
    return costPerWall * profile.wallCountRemaining;
}

int PlannerEngine::affordableWallsNow(const VillageProfile& profile) {
    if (!profile.upgradeWallsEnabled || profile.currentWallLevel >= profile.stopWallsAtLevel) return 0;
    long long unit = wallUnitCost(profile.currentWallLevel + 1);
    if (unit <= 0) return 0;
    long long g = profile.useGoldForWalls ? std::max(0LL, profile.gold - profile.resourceReserve) : 0;
    long long e = profile.useElixirForWalls ? std::max(0LL, profile.elixir - profile.resourceReserve) : 0;
    int count = static_cast<int>((g / unit) + (e / unit));
    return std::min(count, profile.wallCountRemaining);
}

PotionAdvice PlannerEngine::evaluateSmartPotion(const VillageProfile& profile) {
    PotionAdvice adv;
    if (profile.builderPotionsOwned <= 0) {
        adv.reason = "No tienes Pociones del Constructor disponibles en el inventario.";
        return adv;
    }
    int activeLongEnough = 0, finishingSoon = 0, saved = 0;
    for (const auto& u : profile.upgrades) {
        if (u.inProgress && u.hoursRemaining > 0) {
            if (u.hoursRemaining >= 10) { activeLongEnough++; saved += 9; }
            else { finishingSoon++; saved += std::max(0, u.hoursRemaining - 1); }
        }
    }
    adv.totalHoursSaved = saved;
    if (activeLongEnough < std::max(1, profile.totalBuilders - 1)) {
        adv.recommendUse = false;
        adv.reason = (finishingSoon > 0)
            ? QString("ESPERAR: Hay %1 mejora(s) con menos de 10h restantes. Asigna nuevas mejoras primero para no desperdiciar aceleracion.").arg(finishingSoon)
            : "ESPERAR: Tienes constructores libres. Ocupa todos los constructores antes de activar la pocion.";
    } else {
        adv.recommendUse = true;
        adv.reason = QString("OPTIMO USAR AHORA: %1 constructores aprovecharan el 100% del impulso (Ahorro neto: %2 horas).")
                         .arg(activeLongEnough).arg(saved);
    }
    return adv;
}

MaxAuditResult PlannerEngine::evaluateMaximization(const VillageProfile& profile) {
    MaxAuditResult res;
    int totalLv = 0, maxLv = 0, pending = 0;
    for (const auto& u : profile.upgrades) {
        totalLv += u.currentLevel;
        maxLv += std::max(u.currentLevel, u.maxLevelForTH);
        if (u.currentLevel < u.maxLevelForTH) pending++;
    }
    res.buildingsPercent = (maxLv > 0) ? (totalLv * 100 / maxLv) : 100;
    res.wallsPercent = (profile.stopWallsAtLevel > 0)
        ? std::min(100, (profile.currentWallLevel * 100) / profile.stopWallsAtLevel) : 100;
    if (profile.currentWallLevel < profile.stopWallsAtLevel && profile.wallCountRemaining > 0)
        pending += profile.wallCountRemaining;
    res.pendingUpgrades = pending;
    res.overallPercent = (res.buildingsPercent * 0.30) + (res.wallsPercent * 0.15) +
                         (profile.heroesProgress * 0.20) + (profile.labProgress * 0.20) +
                         (profile.petsProgress * 0.08) + (profile.equipmentProgress * 0.07);
    res.isFullyMaxed = (pending == 0 && profile.heroesProgress >= 100 &&
                        profile.labProgress >= 100 && profile.petsProgress >= 100 &&
                        profile.equipmentProgress >= 100);
    res.summaryText = res.isFullyMaxed
        ? QString("ESTADO: ALDEA TH%1 COMPLETAMENTE MAXIMIZADA (100%)").arg(profile.townHall)
        : QString("ESTADO: ALDEA TH%1 EN PROGRESO (%2%) - Mejoras/muros pendientes: %3.")
              .arg(profile.townHall).arg(QString::number(res.overallPercent, 'f', 1)).arg(res.pendingUpgrades);
    return res;
}