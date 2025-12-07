/**
 * @file Battery.cpp
 * @brief Battery class implementation
 */

#include <iostream>
#include "Battery.h"


    /**
    * @brief Constructs a Battery with parameters.
    * @param v Voltage of the battery in volts
    * @param c Capacity of the battery in mAh
    * @param initialCharge Initial charge of the battery, effects charge parameter
    */
    Battery::Battery(double v, double c, double initialCharge) {
        voltage = v;
        capacity = c;
        charge = initialCharge;
        // Minus initialCharge Values will be directly equal to zero.
        if(charge < 0) {
            charge = 0;
        }
        // The charge can't larger than capacity. 
        if (charge > capacity){
            charge = capacity;
        } 
    }

    /**
     * @brief Decreases charge with discharge rate and use hours.
     * @param hours Number of hours of usage
     */
    void Battery::use(double hours) {
        charge = charge - hours * DISCHARGE_RATE;
        if (charge < 0){
            charge = 0;
        } 
    }

    /**
     * @brief Increases charge based on recharge rate.
     * @param hours Number of hours of recharging
     */
    void Battery::recharge(double hours) {
        charge = charge + hours * RECHARGE_RATE;
        if (charge > capacity){
            charge = capacity;
        } 
    }
    
    /**
     * @brief Gets the voltage. Getter Function for voltage variable.
     * @return Voltage in volts
     */
    double Battery::getVoltage() const {
        return voltage;
    }

    /**
     * @brief Gets the capacity. Getter Function for capacity variable.
     * @return Capacity in mAh
     */
    double Battery::getCapacity() const {
        return capacity;
    }

    /**
     * @brief Gets the current charge. Getter Function for charge variable.
     * @return Charge in mAh
     */
    double Battery::getCharge() const {
        return charge;
    }   

    /**
     * @brief Gets charge percentage.
     * @return Percentage (0-100)
     */
    double Battery::getPercent() const {
        double result = 100.0 * charge / capacity; 
        return result;
    }
    




