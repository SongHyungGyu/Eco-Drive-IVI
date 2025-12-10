#include <gui/screen2_screen/Screen2View.hpp>
#include <string.h>
#include "screen_sync.h"

// bool toggleState;

Screen2View::Screen2View()
{

}

void Screen2View::setupScreen()
{
    Screen2ViewBase::setupScreen();
    buttonWithLabel1.setPosition(350, 230, 120, 25);
    screen2_ready_flag_set();
    screen1_ready_flag_clear();
}

void Screen2View::tearDownScreen()
{
    Screen2ViewBase::tearDownScreen();
}

void Screen2View::updateSpeed(uint8_t speed)
{
  speedValue = speed;
}

void Screen2View::updateDriveMode(uint8_t drive_mode)
{
  drive_modeValue = drive_mode;
}

void Screen2View::updatePoDist(uint16_t po_dist)
{
  po_distValue = po_dist;
}

void Screen2View::updatePoTime(uint8_t po_time)
{
  po_timeValue = po_time;
}

void Screen2View::tick()
{
    dynamicGraph1.addDataPoint(speedValue);  // 예: fuel 값을 점으로 추가
    dynamicGraph1.invalidate();

    Unicode::snprintf(textArea1Buffer, TEXTAREA1_SIZE, "%d", static_cast<int>(speedValue));
    textArea1.invalidate();

    Unicode::snprintf(textArea2Buffer, TEXTAREA2_SIZE, "%d", static_cast<int>(po_distValue));
    textArea2.invalidate();

    Unicode::snprintf(textArea3Buffer, TEXTAREA3_SIZE, "%d", static_cast<int>(po_timeValue));
    textArea3.invalidate();

    if ((drive_modeValue & 0b01) == 1)
        {
            // 색상 토글
            if (toggleState)
            {
                box1.setColor(touchgfx::Color::getColorFromRGB(0, 0, 255));  // 빨간색
            }
            else
            {
                box1.setColor(touchgfx::Color::getColorFromRGB(0, 0, 0));    // 검정색
            }

            toggleState = !toggleState;  // 토글 상태 반전
            box1.invalidate();           // 박스 색상 다시 그림
        }
    else{
      box1.setColor(touchgfx::Color::getColorFromRGB(0, 0, 0));
      box1.invalidate();
    }
}
