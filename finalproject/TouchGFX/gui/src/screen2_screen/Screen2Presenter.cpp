#include <gui/screen2_screen/Screen2View.hpp>
#include <gui/screen2_screen/Screen2Presenter.hpp>

Screen2Presenter::Screen2Presenter(Screen2View& v)
    : view(v)
{

}

void Screen2Presenter::activate()
{

}

void Screen2Presenter::deactivate()
{

}

void Screen2Presenter::updateSpeedFromModel(uint8_t speed)
{
    view.updateSpeed(speed);  // View에 전달
}

void Screen2Presenter::updateDriveModeFromModel(uint8_t drive_mode)
{
    view.updateDriveMode(drive_mode);  // View에 전달
}

void Screen2Presenter::updatePoDistFromModel(uint16_t po_dist)
{
    view.updatePoDist(po_dist);  // View에 전달
}

void Screen2Presenter::updatePoTimeFromModel(uint8_t po_time)
{
    view.updatePoTime(po_time);  // View에 전달
}

void Screen2Presenter::tick()
{
  view.tick();
}
