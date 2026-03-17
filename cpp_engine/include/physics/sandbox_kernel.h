#ifndef SANDBOX_KERNEL_H
#define SANDBOX_KERNEL_H

#include <godot_cpp/classes/node2d.hpp>
namespace godot {

class SandboxKernel : public Node2D {
    // 这个宏是 Godot 的魔法，必须加，它负责生成反射代码
    GDCLASS(SandboxKernel, Node2D)

protected:
    // 绑定方法：告诉 Godot 哪些 C++ 函数可以被 GDScript/C# 调用
    static void _bind_methods();

public:
    SandboxKernel();
    ~SandboxKernel();

    // 我们的第一个测试函数
    void test_bridge();
};

} // namespace godot
#endif // SANDBOX_KERNEL_H