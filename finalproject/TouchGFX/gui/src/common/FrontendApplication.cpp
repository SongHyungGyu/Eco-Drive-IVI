#include <gui/common/FrontendApplication.hpp>
#include <gui/screen2_screen/Screen2View.hpp>
#include <gui/screen2_screen/Screen2Presenter.hpp>

static FrontendApplication* frontendAppInstance = nullptr;

FrontendApplication::FrontendApplication(Model& m, FrontendHeap& heap)
    : FrontendApplicationBase(m, heap)
{
  frontendAppInstance = this;
}


// C에서 접근할 수 있는 함수
extern "C" FrontendApplication* touchgfx_getInstance()
{
    return frontendAppInstance;
}
