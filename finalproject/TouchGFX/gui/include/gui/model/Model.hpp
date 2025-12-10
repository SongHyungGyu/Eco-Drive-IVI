#ifndef MODEL_HPP
#define MODEL_HPP

#include <stdint.h>

class ModelListener;

class Model
{
public:
    Model();

    void bind(ModelListener* listener)
    {
        modelListener = listener;
    }
    // void setTextExternally(const char* newText);

    void tick();

    void setVehicleSpeed(uint8_t speed);
    uint8_t getVehicleSpeed() const;

    void setVehicleFuel(uint8_t fuel);
    uint8_t getVehicleFuel() const;

    void setVehicleTotalFuel(uint8_t total_fuel);
    uint8_t getVehicleTotalFuel() const;

    void setVehicleRpm(uint16_t rpm);
    uint16_t getVehicleRpm() const;

    void setVehicleTop(uint32_t t_op);
    uint32_t getVehicleTop() const;

    void setVehicleDop(uint8_t d_op);
    uint8_t getVehicleDop() const;

    void setVehicleFdop(uint8_t fd_op);
    uint8_t getVehicleFdop() const;

    void setVehicleAvgFuel(uint8_t avg_fuel);
    uint8_t getVehicleAvgFuel() const;

    void setVehicleFavgFuel(uint8_t favg_fuel);
    uint8_t getVehicleFavgFuel() const;

    void setVehicleDriveMode(uint8_t drive_mode);
    uint8_t getVehicleDriveMode() const;

    void setVehiclePoDist(uint16_t po_dist);
    uint16_t getVehiclePoDist() const;

    void setVehiclePoTime(uint8_t po_time);
    uint8_t getVehiclePoTime() const;

    void setVehiclePoint(uint16_t point);
    uint16_t getVehiclePoint() const;

    void setVehicleRealPoint(uint8_t real_point);
    uint8_t getVehicleRealPoint() const;

    void setVehicleOpHour(uint8_t op_hour);
    uint8_t getVehicleOpHour() const;

    void setVehicleOpMinute(uint8_t op_minute);
    uint8_t getVehicleOpMinute() const;

    void setVehicleOpSecond(uint8_t op_second);
    uint8_t getVehicleOpSecond() const;

    static Model* modelInstance;

protected:
    ModelListener* modelListener;
};



#endif // MODEL_HPP
