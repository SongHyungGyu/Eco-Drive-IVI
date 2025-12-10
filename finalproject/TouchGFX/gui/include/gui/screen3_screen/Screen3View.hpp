#ifndef SCREEN3VIEW_HPP
#define SCREEN3VIEW_HPP

#include <gui_generated/screen3_screen/Screen3ViewBase.hpp>
#include <gui/screen3_screen/Screen3Presenter.hpp>

class Screen3View : public Screen3ViewBase
{
public:
    Screen3View();
    virtual ~Screen3View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    void updateFuel(uint8_t fuel);
    void updateTotalFuel(uint8_t total_fuel);
    void updateDriveMode(uint8_t drive_mode);
    void updatePoint(uint16_t point);


    void tick();
protected:
};

#endif // SCREEN3VIEW_HPP
