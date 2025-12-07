/**
 * @file BatteryPack.cpp
 * @brief BatteryPack class implementation
 */

#include "BatteryPack.h"
#include <limits>

/**
 * @brief Constructs a BatteryPack with connection type.
 * @param t Connection type (SERIES or PARALLEL)
 */
BatteryPack::BatteryPack(ConnectionType t) : Battery(0, 0, 0) {
    type = t;
}

/**
 * @brief Adds a battery to the pack.
 * @param b Pointer to a Battery object to add
 */
void BatteryPack::add(Battery* b) {
    if (b != nullptr) {
        cells.push_back(b);
    }
}

/**
 * @brief Uses all batteries in the pack.
 * @param hours Number of hours of usage
 * 
 * Calls use() on each battery in the pack.
 */
void BatteryPack::use(double hours) {
    for (Battery* b : cells) {
        b->use(hours);
    }
}

/**
 * @brief Recharges all batteries in the pack.
 * @param hours Number of hours of recharging
 * 
 * Calls recharge() on each battery in the pack.
 */
void BatteryPack::recharge(double hours) {
    for (Battery* b : cells) {
        b->recharge(hours);
    }
}

/**
 * @brief Gets the total voltage of the pack.
 * @return Voltage in volts
 * 
 * Series: sum of all voltages
 * Parallel: voltage of first cell
 */
double BatteryPack::getVoltage() const {
    if (cells.empty()) {
        return 0;
    }
    
    if (type == SERIES) {
        // Seri: tüm voltajların toplamı
        double total = 0;
        for (const Battery* b : cells) {
            total += b->getVoltage();
        }
        return total;
    } else {
        // Paralel: herhangi bir hücrenin voltajı
        return cells[0]->getVoltage();
    }
}

/**
 * @brief Gets the effective capacity of the pack.
 * @return Capacity in mAh
 * 
 * Series: minimum capacity among cells
 * Parallel: sum of capacities
 */
double BatteryPack::getCapacity() const {
    if (cells.empty()) {
        return 0;
    }
    
    if (type == SERIES) {
        // Seri: minimum kapasite
        double minCap = std::numeric_limits<double>::max();
        for (const Battery* b : cells) {
            double cap = b->getCapacity();
            if (cap < minCap) {
                minCap = cap;
            }
        }
        return minCap;
    } else {
        // Paralel: kapasitelerin toplamı
        double total = 0;
        for (const Battery* b : cells) {
            total += b->getCapacity();
        }
        return total;
    }
}


/**
 * @brief Gets the effective charge of the pack.
 * @return Charge in mAh
 * 
 * Series: minimum charge among cells
 * Parallel: sum of charges
 */
double BatteryPack::getCharge() const {
    if (cells.empty()) {
        return 0;
    }
    
    if (type == SERIES) {
        // Seri: minimum şarj
        double minCharge = std::numeric_limits<double>::max();
        for (const Battery* b : cells) {
            double chg = b->getCharge();
            if (chg < minCharge) {
                minCharge = chg;
            }
        }
        return minCharge;
    } else {
        // Paralel: şarjların toplamı
        double total = 0;
        for (const Battery* b : cells) {
            total += b->getCharge();
        }
        return total;
    }
}