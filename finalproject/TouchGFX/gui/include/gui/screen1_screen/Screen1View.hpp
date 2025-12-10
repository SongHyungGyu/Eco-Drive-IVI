

#ifndef SCREEN1VIEW_HPP
#define SCREEN1VIEW_HPP

#include <gui_generated/screen1_screen/Screen1ViewBase.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>

class Screen1View : public Screen1ViewBase
{
public:
    Screen1View();
    virtual ~Screen1View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    void updateSpeed(uint8_t speed);
    void updateRpm(uint16_t rpm);
    void updateTop(uint32_t t_op);
    void updateDop(uint8_t d_op);
    void updateFdop(uint8_t fd_op);
    void updateAvgFuel(uint8_t avg_fuel);
    void updateFavgFuel(uint8_t favg_fuel);
    void updateRealPoint(uint8_t real_point);
    void updateOpHour(uint8_t op_hour);
    void updateOpMinute(uint8_t op_minute);
    void updateOpSecond(uint8_t op_second);

    void tick();

protected:
};

#endif // SCREEN1VIEW_HPP
