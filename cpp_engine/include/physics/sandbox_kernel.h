#ifndef SANDBOX_KERNEL_H
#define SANDBOX_KERNEL_H

#include <godot_cpp/classes/node2d.hpp>
#include <vector> // 【新增】：引入 C++ 标准动态数组

namespace godot {

class SandboxKernel : public Node2D {
    GDCLASS(SandboxKernel, Node2D)

private:
    double speed;

    // 【1. 定义数据的极简形态】：不需要复杂的节点，一个粒子就是坐标+速度
    struct Particle {
        godot::Vector2 position;
        godot::Vector2 velocity;
    };

    // 【2. 兵营】：用来存放 10,000 个粒子的数组
    std::vector<Particle> particles;

protected:
    static void _bind_methods();

public:
    SandboxKernel();
    ~SandboxKernel();

    void test_bridge();
    void set_speed(double p_speed);
    double get_speed() const;

    // 【3. 新增生命周期】：
    // _ready 在游戏刚开始时运行一次（用来生成粒子）
    // _draw 用来告诉底层的显卡怎么画出这些粒子
    virtual void _ready() override; 
    virtual void _process(double delta) override;
    virtual void _draw() override;
};

} // namespace godot

#endif // SANDBOX_KERNEL_H