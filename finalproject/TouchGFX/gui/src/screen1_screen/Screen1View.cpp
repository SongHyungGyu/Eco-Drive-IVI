#include <gui/screen1_screen/Screen1View.hpp>
#include "screen_sync.h"

// 틱 확인용 라이브러리"
/*
#include "stm32h7xx_hal.h" // HAL 함수 라이브러리
#include <cstdio> //printf 라이브러리
static uint32_t lastTick = 0;
*/

Screen1View::Screen1View()
{

}

void Screen1View::setupScreen()
{
    Screen1ViewBase::setupScreen();

    screen1_ready_flag_set();

    screen2_ready_flag_clear();
    screen3_ready_flag_clear();
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

void Screen1View::updateSpeed(uint8_t speed)
{
  speedValue = speed;
}

void Screen1View::updateRpm(uint16_t rpm)
{
  rpmValue = rpm;
}

void Screen1View::updateTop(uint32_t t_op)
{
  t_opValue = t_op;
}

void Screen1View::updateDop(uint8_t d_op)
{
  d_opValue = d_op;
}

void Screen1View::updateFdop(uint8_t fd_op)
{
  fd_opValue = fd_op;
}

void Screen1View::updateAvgFuel(uint8_t avg_fuel)
{
  avg_fuelValue = avg_fuel;
}

void Screen1View::updateFavgFuel(uint8_t favg_fuel)
{
  favg_fuelValue = favg_fuel;
}

void Screen1View::updateRealPoint(uint8_t real_point)
{
  real_pointValue = real_point;
}

void Screen1View::updateOpHour(uint8_t op_hour)
{
  op_hourValue = op_hour;
}

void Screen1View::updateOpMinute(uint8_t op_minute)
{
  op_minuteValue = op_minute;
}

void Screen1View::updateOpSecond(uint8_t op_second)
{
  op_secondValue = op_second;
}

void Screen1View::tick()
{
    Unicode::snprintf(textArea1Buffer, TEXTAREA1_SIZE, "%d", static_cast<int>(speedValue));
    textArea1.invalidate();

    Unicode::snprintf(textArea2Buffer, TEXTAREA2_SIZE, "%d", static_cast<int>(rpmValue));
    textArea2.invalidate();

    /*Unicode::snprintf(textArea3Buffer, TEXTAREA3_SIZE, "%d", static_cast<int>(t_opValue));
    textArea3.invalidate();*/

    Unicode::snprintf(textArea4Buffer, TEXTAREA4_SIZE, "%d", static_cast<int>(d_opValue));
    textArea4.invalidate();

    Unicode::snprintf(textArea5Buffer, TEXTAREA5_SIZE, "%d", static_cast<int>(avg_fuelValue));
    textArea5.invalidate();

    Unicode::snprintf(textArea6Buffer, TEXTAREA6_SIZE, "%d", static_cast<int>(real_pointValue));
    textArea6.invalidate();

    Unicode::snprintf(textArea7Buffer, TEXTAREA7_SIZE, "%d", static_cast<int>(op_hourValue));
    textArea7.invalidate();

    Unicode::snprintf(textArea8Buffer, TEXTAREA8_SIZE, "%d", static_cast<int>(op_minuteValue));
    textArea8.invalidate();

    Unicode::snprintf(textArea9Buffer, TEXTAREA9_SIZE, "%d", static_cast<int>(op_secondValue));
    textArea9.invalidate();

    Unicode::snprintf(textArea11Buffer, TEXTAREA11_SIZE, "%d", static_cast<int>(favg_fuelValue));
    textArea11.invalidate();

    Unicode::snprintf(textArea12Buffer, TEXTAREA12_SIZE, "%d", static_cast<int>(fd_opValue));
    textArea12.invalidate();

    // 틱 확인용 코드
    /*
    uint32_t now = HAL_GetTick();  // 1ms 타이머 기준
    printf("Tick interval: %lu ms\r\n", now - lastTick);
    lastTick = now;
    */
}
