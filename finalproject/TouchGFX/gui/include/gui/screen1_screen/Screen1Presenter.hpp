#ifndef SCREEN1PRESENTER_HPP
#define SCREEN1PRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class Screen1View;

class Screen1Presenter : public touchgfx::Presenter, public ModelListener
{
public:
    Screen1Presenter(Screen1View& v);

    /**
     * The activate function is called automatically when this screen is "switched in"
     * (ie. made active). Initialization logic can be placed here.
     */
    virtual void activate();

    /**
     * The deactivate function is called automatically when this screen is "switched out"
     * (ie. made inactive). Teardown functionality can be placed here.
     */
    virtual void deactivate();

    virtual ~Screen1Presenter() {}

    void updateSpeedFromModel(uint8_t speed) override;
    void updateRpmFromModel(uint16_t rpm) override;
    void updateTopFromModel(uint32_t t_op) override;
    void updateDopFromModel(uint8_t d_op) override;
    void updateFdopFromModel(uint8_t fd_op) override;
    void updateAvgFuelFromModel(uint8_t avg_fuel) override;
    void updateFavgFuelFromModel(uint8_t favg_fuel) override;
    void updateRealPointFromModel(uint8_t real_point) override;
    void updateOpHourFromModel(uint8_t op_hour) override;
    void updateOpMinuteFromModel(uint8_t op_minute) override;
    void updateOpSecondFromModel(uint8_t op_second) override;

    virtual void tick();

private:
    Screen1Presenter();

    Screen1View& view;
};

#endif // SCREEN1PRESENTER_HPP
