#ifndef SANDBOX_KERNEL_H
#define SANDBOX_KERNEL_H

#include <godot_cpp/classes/node2d.hpp>

namespace godot {

class SandboxKernel : public Node2D {
    GDCLASS(SandboxKernel, Node2D)

protected:
    static void _bind_methods();

public:
    SandboxKernel();
    ~SandboxKernel();

    void test_bridge();
    
    // 【核心新增】：声明 _process 函数。override 表示我们要重写父类 Node2D 的方法
    virtual void _process(double delta) override; 
};

} // namespace godot
#endif // SANDBOX_KERNEL_H