#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

Model::Model() : modelListener(0)
{
  Model::modelInstance = this;
}

void Model::tick()
{
  if (modelListener != 0)
      {
          modelListener->tick();  // ✅ Presenter::tick() 호출!
      }
}

// speed
static uint8_t vehicleSpeed = 0;
Model* Model::modelInstance = nullptr;

void Model::setVehicleSpeed(uint8_t speed) {
    vehicleSpeed = speed;

    if (modelListener)
      modelListener->updateSpeedFromModel(speed);
}

uint8_t Model::getVehicleSpeed() const {
    return vehicleSpeed;
}

extern "C" void Model_setVehicleSpeed(uint8_t speed)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleSpeed(speed);
    }
}

// fuel
static uint8_t vehicleFuel = 0;

void Model::setVehicleFuel(uint8_t fuel) {
    vehicleFuel = fuel;

    if (modelListener)
      modelListener->updateFuelFromModel(fuel);
}

uint8_t Model::getVehicleFuel() const {
    return vehicleFuel;
}

extern "C" void Model_setVehicleFuel(uint8_t fuel)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleFuel(fuel);
    }
}

// total_fuel
static uint8_t vehicleTotalFuel = 0;

void Model::setVehicleTotalFuel(uint8_t total_fuel) {
    vehicleTotalFuel = total_fuel;

    if (modelListener)
      modelListener->updateTotalFuelFromModel(total_fuel);
}

uint8_t Model::getVehicleTotalFuel() const {
    return vehicleTotalFuel;
}

extern "C" void Model_setVehicleTotalFuel(uint8_t total_fuel)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleTotalFuel(total_fuel);
    }
}

// rpm
static uint16_t vehicleRpm = 0;

void Model::setVehicleRpm(uint16_t rpm) {
    vehicleRpm = rpm;

    if (modelListener)
      modelListener->updateRpmFromModel(rpm);
}

uint16_t Model::getVehicleRpm() const {
    return vehicleRpm;
}

extern "C" void Model_setVehicleRpm(uint16_t rpm)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleRpm(rpm);
    }
}

// t_op
static uint32_t vehicleTop = 0;

void Model::setVehicleTop(uint32_t t_op) {
    vehicleTop = t_op;

    if (modelListener)
      modelListener->updateTopFromModel(t_op);
}

uint32_t Model::getVehicleTop() const {
    return vehicleTop;
}

extern "C" void Model_setVehicleTop(uint32_t t_op)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleTop(t_op);
    }
}

// d_op
static uint8_t vehicleDop = 0;

void Model::setVehicleDop(uint8_t d_op) {
    vehicleDop = d_op;

    if (modelListener)
      modelListener->updateDopFromModel(d_op);
}

uint8_t Model::getVehicleDop() const {
    return vehicleDop;
}

extern "C" void Model_setVehicleDop(uint8_t d_op)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleDop(d_op);
    }
}

// fd_op
static uint8_t vehicleFdop = 0;

void Model::setVehicleFdop(uint8_t fd_op) {
    vehicleFdop = fd_op;

    if (modelListener)
      modelListener->updateFdopFromModel(fd_op);
}

uint8_t Model::getVehicleFdop() const {
    return vehicleFdop;
}

extern "C" void Model_setVehicleFdop(uint8_t fd_op)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleFdop(fd_op);
    }
}

// avg_fuel
static uint8_t vehicleAvgFuel = 0;

void Model::setVehicleAvgFuel(uint8_t avg_fuel) {
    vehicleAvgFuel = avg_fuel;

    if (modelListener)
      modelListener->updateAvgFuelFromModel(avg_fuel);
}

uint8_t Model::getVehicleAvgFuel() const {
    return vehicleAvgFuel;
}

extern "C" void Model_setVehicleAvgFuel(uint8_t avg_fuel)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleAvgFuel(avg_fuel);
    }
}

// favg_fuel
static uint8_t vehicleFavgFuel = 0;

void Model::setVehicleFavgFuel(uint8_t favg_fuel) {
    vehicleFavgFuel = favg_fuel;

    if (modelListener)
      modelListener->updateFavgFuelFromModel(favg_fuel);
}

uint8_t Model::getVehicleFavgFuel() const {
    return vehicleFavgFuel;
}

extern "C" void Model_setVehicleFavgFuel(uint8_t favg_fuel)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleFavgFuel(favg_fuel);
    }
}

//drive mode
static uint8_t vehicleDriveMode = 0;

void Model::setVehicleDriveMode(uint8_t drive_mode) {
    vehicleDriveMode = drive_mode;

    if (modelListener)
      modelListener->updateDriveModeFromModel(drive_mode);
}

uint8_t Model::getVehicleDriveMode() const {
    return vehicleDriveMode;
}

extern "C" void Model_setVehicleDriveMode(uint8_t drive_mode)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleDriveMode(drive_mode);
    }
}

//po_dist
static uint16_t vehiclePoDist = 0;

void Model::setVehiclePoDist(uint16_t po_dist) {
    vehiclePoDist = po_dist;

    if (modelListener)
      modelListener->updatePoDistFromModel(po_dist);
}

uint16_t Model::getVehiclePoDist() const {
    return vehiclePoDist;
}

extern "C" void Model_setVehiclePoDist(uint16_t po_dist)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehiclePoDist(po_dist);
    }
}

//po_time
static uint8_t vehiclePoTime = 0;

void Model::setVehiclePoTime(uint8_t po_time) {
    vehiclePoTime = po_time;

    if (modelListener)
      modelListener->updatePoTimeFromModel(po_time);
}

uint8_t Model::getVehiclePoTime() const {
    return vehiclePoTime;
}

extern "C" void Model_setVehiclePoTime(uint8_t po_time)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehiclePoTime(po_time);
    }
}

//point
static uint16_t vehiclePoint = 0;

void Model::setVehiclePoint(uint16_t point) {
    vehiclePoint = point;

    if (modelListener)
      modelListener->updatePointFromModel(point);
}

uint16_t Model::getVehiclePoint() const {
    return vehiclePoint;
}

extern "C" void Model_setVehiclePoint(uint16_t point)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehiclePoint(point);
    }
}

//real_point
static uint8_t vehicleRealPoint = 0;

void Model::setVehicleRealPoint(uint8_t real_point) {
    vehicleRealPoint = real_point;

    if (modelListener)
      modelListener->updateRealPointFromModel(real_point);
}

uint8_t Model::getVehicleRealPoint() const {
    return vehicleRealPoint;
}

extern "C" void Model_setVehicleRealPoint(uint8_t real_point)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleRealPoint(real_point);
    }
}

//hour
static uint8_t vehicleOpHour = 0;

void Model::setVehicleOpHour(uint8_t op_hour) {
    vehicleOpHour = op_hour;

    if (modelListener)
      modelListener->updateOpHourFromModel(op_hour);
}

uint8_t Model::getVehicleOpHour() const {
    return vehicleOpHour;
}

extern "C" void Model_setVehicleOpHour(uint8_t op_hour)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleOpHour(op_hour);
    }
}

//minute
static uint8_t vehicleOpMinute = 0;

void Model::setVehicleOpMinute(uint8_t op_minute) {
    vehicleOpMinute = op_minute;

    if (modelListener)
      modelListener->updateOpMinuteFromModel(op_minute);
}

uint8_t Model::getVehicleOpMinute() const {
    return vehicleOpMinute;
}

extern "C" void Model_setVehicleOpMinute(uint8_t op_minute)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleOpMinute(op_minute);
    }
}

//second
static uint8_t vehicleOpSecond = 0;

void Model::setVehicleOpSecond(uint8_t op_second) {
    vehicleOpSecond = op_second;

    if (modelListener)
      modelListener->updateOpSecondFromModel(op_second);
}

uint8_t Model::getVehicleOpSecond() const {
    return vehicleOpSecond;
}

extern "C" void Model_setVehicleOpSecond(uint8_t op_second)
{
    if (Model::modelInstance != nullptr) {
      Model::modelInstance->setVehicleOpSecond(op_second);
    }
}
