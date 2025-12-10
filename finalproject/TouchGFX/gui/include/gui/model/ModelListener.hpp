#ifndef MODELLISTENER_HPP
#define MODELLISTENER_HPP

#include <gui/model/Model.hpp>

class ModelListener
{
public:
    ModelListener() : model(0) {}
    
    virtual ~ModelListener() {}

    void bind(Model* m)
    {
        model = m;
    }

    virtual void updateSpeedFromModel(uint8_t speed) {}
    virtual void updateFuelFromModel(uint8_t fuel) {}
    virtual void updateTotalFuelFromModel(uint8_t total_fuel) {}
    virtual void updateRpmFromModel(uint16_t rpm) {}
    virtual void updateTopFromModel(uint32_t t_op) {}
    virtual void updateDopFromModel(uint8_t d_op) {}
    virtual void updateFdopFromModel(uint8_t fd_op) {}
    virtual void updateAvgFuelFromModel(uint8_t avg_fuel) {}
    virtual void updateFavgFuelFromModel(uint8_t favg_fuel) {}
    virtual void updateDriveModeFromModel(uint8_t drive_mode) {}
    virtual void updatePoDistFromModel(uint16_t po_dist) {}
    virtual void updatePoTimeFromModel(uint8_t po_time) {}
    virtual void updatePointFromModel(uint16_t point) {}
    virtual void updateRealPointFromModel(uint8_t real_point) {}
    virtual void updateOpHourFromModel(uint8_t op_hour) {}
    virtual void updateOpMinuteFromModel(uint8_t op_minute) {}
    virtual void updateOpSecondFromModel(uint8_t op_second) {}

    virtual void tick() {}

protected:
    Model* model;
};

#endif // MODELLISTENER_HPP
