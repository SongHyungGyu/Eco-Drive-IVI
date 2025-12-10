#include <gui/screen3_screen/Screen3View.hpp>
#include <gui/screen3_screen/Screen3Presenter.hpp>

Screen3Presenter::Screen3Presenter(Screen3View& v)
    : view(v)
{

}

void Screen3Presenter::activate()
{

}

void Screen3Presenter::deactivate()
{

}

void Screen3Presenter::updateFuelFromModel(uint8_t fuel)
{
    view.updateFuel(fuel);  // View에 전달
}

void Screen3Presenter::updateTotalFuelFromModel(uint8_t total_fuel)
{
    view.updateTotalFuel(total_fuel);
}

void Screen3Presenter::updatePointFromModel(uint16_t point)
{
    view.updatePoint(point);  // View에 전달
}

void Screen3Presenter::updateDriveModeFromModel(uint8_t drive_mode)
{
    view.updateDriveMode(drive_mode);  // View에 전달
}

void Screen3Presenter::tick()
{
    view.tick();  // ✅ View에 매 프레임마다 전달
}
