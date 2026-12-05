#include "platform.h"
#include <iostream>
#include <windows.h>
#include <shellapi.h>


bool openProgram(const std::string& name) {
    HINSTANCE shellExecute = ShellExecuteA(nullptr, "open", name.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    INT_PTR result = reinterpret_cast<INT_PTR>(shellExecute);
    return result > 32;
}