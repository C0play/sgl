#include "Input.hpp"

namespace engine
{

Input &Input::add_keyboard_cb(int key, int action, std::function<void(void)> fn)
{
    auto func = [reg_key = key, reg_action = action, fn](int key, int action) {
        if (key == reg_key and action == reg_action)
            fn();
    };
    callbacks.insert({key, func});
    return *this;
}

const std::unordered_map<int, std::function<void(int, int)>> &Input::get_callbacks() const
{
    return callbacks;
}

} // namespace engine
