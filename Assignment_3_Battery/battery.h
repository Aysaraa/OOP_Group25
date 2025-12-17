/**
 * @file Battery.h
 * @brief Battery class declarations
 */


#ifndef BATTERY_H
#define BATTERY_H



class Battery{

protected:
    /** @brief Voltage of the battery  */
    double voltage;

    /** @brief Maximum capacity in battery */
    double capacity;

    /** @brief Current charge in battery and initial charge */
    double charge;

    /** @brief Fixed discharge rate */
    static constexpr double DISCHARGE_RATE = 100.0;

    /** @brief Fixed recharge rate */
    static constexpr double RECHARGE_RATE = 150.0;

public:
    /**
     * @brief Constructs a Battery with parameters.
     * @param v Voltage in volts
     * @param c Capacity in mAh
     * @param initialCharge Initial charge effects charge field
     */
    Battery(double v, double c, double initialCharge);

    /**
     * @brief Decreases charge with discharge rate and use hours.
     * @param hours Number of hours of usage
     */
    virtual void use(double hours);

    /**
     * @brief Increases charge based on recharge rate.
     * @param hours Number of hours of recharging
     */
    virtual void recharge(double hours);

    /**
     * @brief Gets the voltage. Getter Function for voltage variable.
     * @return Voltage in volts
     */
    virtual double getVoltage() const;

    /**
     * @brief Gets the capacity. Getter Function for capacity variable.
     * @return Capacity in mAh
     */
    virtual double getCapacity() const;

    /**
     * @brief Gets the current charge. Getter Function for charge variable.
     * @return Charge in mAh
     */
    virtual double getCharge() const;

    /**
     * @brief Gets charge percentage.
     * @return Percentage (0-100)
     */
    virtual double getPercent() const;

    /**
     * @brief Virtual destructor.
     */
    virtual ~Battery() {}
};




#endif
