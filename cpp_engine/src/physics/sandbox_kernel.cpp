
#if defined(_MSC_VER)
#pragma execution_character_set("utf-8")
#endif

#include "physics/sandbox_kernel.h"

#include <godot_cpp/core/class_db.hpp>scons -c
#include <godot_cpp/variant/utility_functions.hpp>

namespace godot {

void SandboxKernel::_bind_methods() {
    // 【核心点 2】：如果还报错，我们给函数指针加上明确的命名空间
    ClassDB::bind_method(D_METHOD("test_bridge"), &godot::SandboxKernel::test_bridge);
}

SandboxKernel::SandboxKernel() {
}

SandboxKernel::~SandboxKernel() {
}

void SandboxKernel::test_bridge() {
    UtilityFunctions::print("u8[C++ Core] System Online!");
}

}