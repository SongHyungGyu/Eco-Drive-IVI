#ifndef SCREEN2VIEW_HPP
#define SCREEN2VIEW_HPP

#include <gui_generated/screen2_screen/Screen2ViewBase.hpp>
#include <gui/screen2_screen/Screen2Presenter.hpp>

class Screen2View : public Screen2ViewBase
{
public:
    Screen2View();
    virtual ~Screen2View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    void updateSpeed(uint8_t speed);
    void updateDriveMode(uint8_t drive_mode);
    void updatePoDist(uint16_t po_dist);
    void updatePoTime(uint8_t po_time);

    void tick();

protected:
};

#endif // SCREEN2VIEW_HPP
