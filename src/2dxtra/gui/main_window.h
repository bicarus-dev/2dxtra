#pragma once

namespace iidxtra::gui::main_window
{
    auto volume_control(const char* label, const char* id, int& percent, int maximum, int reset = 100) -> bool;
	auto render() -> void;
}