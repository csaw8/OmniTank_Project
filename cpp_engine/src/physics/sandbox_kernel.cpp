#include "physics/sandbox_kernel.h"
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

void SandboxKernel::_bind_methods() {
    ClassDB::bind_method(D_METHOD("test_bridge"), &SandboxKernel::test_bridge);
}

SandboxKernel::SandboxKernel() {
    // 【非常重要】：必须加这一句！告诉 Godot 这个节点需要每帧执行 _process
    set_process(true); 
}

SandboxKernel::~SandboxKernel() {
}

void SandboxKernel::test_bridge() {
    // 之前测试连通性的代码
    String msg = String::utf8("[C++ Core] actived!");
    UtilityFunctions::print(msg);
}

// 【真正的生命力】：这个函数每秒会被 Godot 调用几十上百次 (delta 是两帧之间的时间差)
void SandboxKernel::_process(double delta) {
    // 逻辑：获取当前的旋转角度
    double current_rotation = get_rotation();
    
    // 加上旋转量：每秒旋转 2.0 弧度，delta 保证了转速不受电脑卡顿影响
    set_rotation(current_rotation + (2.0 * delta));
}

} // namespace godot