#include "../src/window/Window.hpp"

int main()
{
    engine::Window win(1920, 1080, "test");
    while (!win.should_close())
    {
        win.swap_buffers();
        win.poll_events();
    }
    return 0;
}
