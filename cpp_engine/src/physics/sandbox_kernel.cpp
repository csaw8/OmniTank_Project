#include "physics/sandbox_kernel.h"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/vector2.hpp>
// 【新增】：画图所需的颜色和矩形库
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/rect2.hpp>

namespace godot {

void SandboxKernel::_bind_methods() {
    ClassDB::bind_method(D_METHOD("test_bridge"), &SandboxKernel::test_bridge);
    ClassDB::bind_method(D_METHOD("set_speed", "p_speed"), &SandboxKernel::set_speed);
    ClassDB::bind_method(D_METHOD("get_speed"), &SandboxKernel::get_speed);
    ClassDB::add_property("SandboxKernel", PropertyInfo(Variant::FLOAT, "speed"), "set_speed", "get_speed");
}

SandboxKernel::SandboxKernel() {
    speed = 5.0; // 这里的速度稍微调大一点作为粒子的基础速度
    set_process(true); 
}

SandboxKernel::~SandboxKernel() {}

void SandboxKernel::set_speed(double p_speed) { speed = p_speed; }
double SandboxKernel::get_speed() const { return speed; }
void SandboxKernel::test_bridge() {}

// 【核心 1：诞生时刻】
void SandboxKernel::_ready() {
    
    UtilityFunctions::print(String::utf8("[内核报告] 正在生成 10,000 个赛博粒子..."));
    // 瞬间生成 10,000 个粒子！
    int count = 10000;
    particles.reserve(count); // 预先分配内存，极大地提升性能

    for (int i = 0; i < count; i++) {
        Particle p;
        // 在 800x600 的屏幕范围内随机出生
        p.position = Vector2(UtilityFunctions::randf_range(0, 800), UtilityFunctions::randf_range(0, 600));
        // 给一个随机的运动方向 (-1 到 1 之间)
        p.velocity = Vector2(UtilityFunctions::randf_range(-1.0, 1.0), UtilityFunctions::randf_range(-1.0, 1.0)).normalized();
        particles.push_back(p);
    }
}

// 【核心 2：物理演算】
void SandboxKernel::_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) return;

    // 遍历这 10,000 个粒子，计算它们的新位置
    for (auto& p : particles) {
        p.position += p.velocity * speed * delta;

        // 简单的墙壁碰撞反弹逻辑 (假设窗口是 1152x648 左右)
        if (p.position.x < 0 || p.position.x > 1150) p.velocity.x *= -1;
        if (p.position.y < 0 || p.position.y > 640) p.velocity.y *= -1;
    }

    // 【极其重要】：计算完了，通知 Godot 引擎“我数据变了，请在这一帧重新画一下我！”
    queue_redraw(); 
}

// 【核心 3：底层渲染】
void SandboxKernel::_draw() {
    // 赛博水族箱的经典青色
    Color cyber_blue = Color(0.0, 1.0, 1.0, 0.8); 

    // 直接调用 Godot 的底层画笔，一次性把数组里的点全部画出来
    for (const auto& p : particles) {
        // 在每个粒子的坐标处，画一个 2x2 像素的小方块
        draw_rect(Rect2(p.position, Vector2(2, 2)), cyber_blue);
    }
}

} // namespace godot