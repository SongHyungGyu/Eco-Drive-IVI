#include <gui/screen1_screen/Screen1View.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>

Screen1Presenter::Screen1Presenter(Screen1View& v)
    : view(v)
{

}

void Screen1Presenter::activate()
{

}

void Screen1Presenter::deactivate()
{

}

void Screen1Presenter::updateSpeedFromModel(uint8_t speed)
{
    view.updateSpeed(speed);  // View에 전달
}

void Screen1Presenter::updateRpmFromModel(uint16_t rpm)
{
    view.updateRpm(rpm);  // View에 전달
}

void Screen1Presenter::updateTopFromModel(uint32_t t_op)
{
    view.updateTop(t_op);  // View에 전달
}

void Screen1Presenter::updateDopFromModel(uint8_t d_op)
{
    view.updateDop(d_op);  // View에 전달
}

void Screen1Presenter::updateFdopFromModel(uint8_t fd_op)
{
    view.updateFdop(fd_op);  // View에 전달
}

void Screen1Presenter::updateAvgFuelFromModel(uint8_t avg_fuel)
{
    view.updateAvgFuel(avg_fuel);  // View에 전달
}

void Screen1Presenter::updateFavgFuelFromModel(uint8_t favg_fuel)
{
    view.updateFavgFuel(favg_fuel);  // View에 전달
}

void Screen1Presenter::updateRealPointFromModel(uint8_t real_point)
{
    view.updateRealPoint(real_point);  // View에 전달
}

void Screen1Presenter::updateOpHourFromModel(uint8_t op_hour)
{
    view.updateOpHour(op_hour);  // View에 전달
}

void Screen1Presenter::updateOpMinuteFromModel(uint8_t op_minute)
{
    view.updateOpMinute(op_minute);  // View에 전달
}

void Screen1Presenter::updateOpSecondFromModel(uint8_t op_second)
{
    view.updateOpSecond(op_second);  // View에 전달
}

void Screen1Presenter::tick()
{
  view.tick();
}
