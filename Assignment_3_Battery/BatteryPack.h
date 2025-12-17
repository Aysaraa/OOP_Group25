/**
 * @file BatteryPack.h
 * @brief BatteryPack class declaration
 */

#ifndef BATTERYPACK_H
#define BATTERYPACK_H

#include "Battery.h"
#include <vector>

/**
 * @class BatteryPack
 * @brief Represents a pack of batteries connected in series or parallel.
 *
 * Series: Voltage = sum, Capacity = min, Charge = min
 * Parallel: Voltage = single cell, Capacity = sum, Charge = sum
 */
class BatteryPack : public Battery {
public:
    /**
     * @enum ConnectionType
     * @brief Defines the connection type of batteries in the pack.
     */
    enum ConnectionType {
        SERIES, /**< Batteries connected in series */
        PARALLEL /**< Batteries connected in parallel */
    };

private:
    /** @brief Connection type of the battery pack */
    ConnectionType type;

    /** @brief Vector of pointers to Battery objects */
    std::vector<Battery*> cells;

public:
    /**
     * @brief Constructs a BatteryPack with specified connection type.
     * @param t Connection type (SERIES or PARALLEL)
     */
    BatteryPack(ConnectionType t);

    /**
     * @brief Adds a battery to the pack.
     * @param b Pointer to a Battery object to add
     */
    void add(Battery* b);

    /**
     * @brief Uses all batteries in the pack.
     * @param hours Number of hours of usage
     */
    void use(double hours) override;

    /**
     * @brief Recharges all batteries in the pack.
     * @param hours Number of hours of recharging
     */
    void recharge(double hours) override;

    /**
     * @brief Gets the total voltage of the pack. Getter Function of voltage
     * @return Voltage in volts
     */
    double getVoltage() const override;

    /**
     * @brief Gets the capacity in the pack. Getter Function of capacity
     * @return Capacity in battery
     */
    double getCapacity() const override;

    /**
     * @brief Gets the effective charge of the pack. Getter Function of charge
     * @return Charge in battery
     */
    double getCharge() const override;

    /**
     * @brief Virtual destructor.
     */
    virtual ~BatteryPack() {}
};

#endif
