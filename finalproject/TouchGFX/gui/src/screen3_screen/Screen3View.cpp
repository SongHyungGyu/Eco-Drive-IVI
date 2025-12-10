#include <gui/screen3_screen/Screen3View.hpp>
#include "screen_sync.h"

Screen3View::Screen3View()
{

}

void Screen3View::setupScreen()
{
    Screen3ViewBase::setupScreen();
    screen3_ready_flag_set();
    screen1_ready_flag_clear();
}

void Screen3View::tearDownScreen()
{
    Screen3ViewBase::tearDownScreen();
}

void Screen3View::updateFuel(uint8_t fuel)
{
  fuelValue = fuel;
}

void Screen3View::updateTotalFuel(uint8_t total_fuel)
{
  total_fuelValue = total_fuel;
}

void Screen3View::updateDriveMode(uint8_t drive_mode)
{
  drive_modeValue = drive_mode;
}

void Screen3View::updatePoint(uint16_t point)
{
  pointValue = point;
}

void Screen3View::tick()
{
    dynamicGraph1.addDataPoint(fuelValue);  // 예: fuel 값을 점으로 추가
    dynamicGraph1.invalidate();

    Unicode::snprintf(textArea1Buffer, TEXTAREA1_SIZE, "%d", static_cast<int>(total_fuelValue));
    textArea1.invalidate();

    Unicode::snprintf(textArea2Buffer, TEXTAREA2_SIZE, "%d", static_cast<int>(pointValue));
        textArea2.invalidate();

    if ((drive_modeValue & 0b10) == 0b10)
            {
                // 색상 토글
                if (toggleState)
                {
                    box1.setColor(touchgfx::Color::getColorFromRGB(255, 0, 0));  // 빨간색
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
